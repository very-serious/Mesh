#include "mesh.h"
#include "board.h"
#include "config.h"
#include "store.h"
#include "settings.h"
#include "hw.h"

#include <RadioLib.h>
#include <SPI.h>
#include <esp_random.h>
#include <aes/esp_aes.h>   // ESP32 hardware AES (stable across ESP-IDF versions)
#include <mbedtls/md.h>

// ---------------------------------------------------------------------------
//  Packet format (all little-endian)
//
//  | magic | ver<<4|type | ttl | hopStart | src (4) | id (2) |  <- 10-byte header, clear
//  | 'm' 'c' | payload ...                                   |  <- AES-128-CTR encrypted
//
//  The header stays readable so any tracker can de-duplicate and relay without
//  re-encrypting. The two check bytes catch packets from other groups / keys.
// ---------------------------------------------------------------------------
#define PKT_MAGIC    0xC7
#define PKT_VERSION  1
#define PT_CHAT      1
#define PT_POS       2

struct __attribute__((packed)) PktHeader {
  uint8_t  magic;
  uint8_t  verType;
  uint8_t  ttl;
  uint8_t  hopStart;
  uint32_t src;
  uint16_t id;
};
static_assert(sizeof(PktHeader) == 10, "header must be 10 bytes");
#define TTL_OFFSET 2

struct __attribute__((packed)) PosPayload {
  int32_t  latE7;
  int32_t  lonE7;
  int16_t  altM;
  uint8_t  sats;
  uint8_t  battPct;
  uint8_t  phones;
  uint8_t  flags;      // bit0 = GPS fix valid
  uint8_t  speedKmh;
  uint8_t  courseHalfDeg;
  uint8_t  nameLen;    // followed by name bytes
};

#define MAX_PKT     255
#define TXQ_SIZE    10
#define SEEN_SIZE   64
#define QUEUE_GIVEUP_MS  (10UL * 60UL * 1000UL)

// ---------------------------------------------------------------------------
static SX1262 radio = new Module(PIN_LORA_CS, PIN_LORA_DIO1, PIN_LORA_RST, PIN_LORA_BUSY, SPI);
static volatile bool g_dio1 = false;
static void IRAM_ATTR onDio1() { g_dio1 = true; }

enum RadioState { RS_OFF, RS_RX, RS_TX };
static RadioState g_state = RS_OFF;
static uint32_t   g_txStartMs = 0, g_txTimeoutMs = 0;

struct TxItem {
  bool     used;
  uint8_t  buf[MAX_PKT];
  uint8_t  len;
  uint32_t notBefore;
  uint32_t queuedAt;
  uint32_t src;
  uint16_t id;
  uint8_t  type;
  bool     relay;
};
static TxItem g_txq[TXQ_SIZE];
static TxItem g_inFlight;          // metadata of the packet being transmitted

struct SeenEntry { uint32_t src; uint16_t id; };
static SeenEntry g_seen[SEEN_SIZE];
static uint8_t   g_seenPos = 0;

static uint32_t g_myId = 0;
static uint16_t g_nextId = 0;
static esp_aes_context g_aes;

static uint32_t g_rx = 0, g_tx = 0;
static int16_t  g_lastRssi = 0;
static float    g_lastSnr = 0;

// beacons
static uint32_t g_lastBeaconMs = 0;
static uint32_t g_firstBeaconAt = 0;
static bool     g_forceBeacon = false;
static bool     g_lastBeaconHadFix = false;
static double   g_lastBeaconLat = 0, g_lastBeaconLon = 0;

// ---------------------------------------------------------------------------
//  Duty cycle: airtime used in a rolling hour, in 1-minute buckets
// ---------------------------------------------------------------------------
static uint32_t g_bucketMs[60];
static uint32_t g_bucketMin[60];
static const uint32_t DUTY_BUDGET_MS = 3600UL * 1000UL * LORA_DUTY_CYCLE_PCT / 100UL;

static uint32_t airtimeUsedMs() {
  uint32_t nowMin = millis() / 60000UL, sum = 0;
  for (int i = 0; i < 60; i++)
    if (nowMin - g_bucketMin[i] < 60) sum += g_bucketMs[i];
  return sum;
}
static void spendAirtime(uint32_t ms) {
  uint32_t nowMin = millis() / 60000UL;
  int i = nowMin % 60;
  if (g_bucketMin[i] != nowMin) { g_bucketMin[i] = nowMin; g_bucketMs[i] = 0; }
  g_bucketMs[i] += ms;
}

// ---------------------------------------------------------------------------
//  Crypto
// ---------------------------------------------------------------------------
static void cryptoInit() {
  String pass = Settings::passphrase();
  uint8_t hash[32];
  mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),
             (const uint8_t*)pass.c_str(), pass.length(), hash);
  esp_aes_free(&g_aes);
  esp_aes_init(&g_aes);
  esp_aes_setkey(&g_aes, hash, 128);
}

// AES-CTR is symmetric: the same call encrypts and decrypts.
static void cryptBody(const PktHeader& h, const uint8_t* in, uint8_t* out, size_t len) {
  uint8_t nonce[16] = {0}, stream[16];
  size_t off = 0;
  memcpy(nonce, &h.src, 4);
  memcpy(nonce + 4, &h.id, 2);
  nonce[6] = h.verType;
  esp_aes_crypt_ctr(&g_aes, len, &off, nonce, stream, in, out);
}

// ---------------------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------------------
static bool wasSeen(uint32_t src, uint16_t id) {
  for (auto& s : g_seen)
    if (s.src == src && s.id == id) return true;
  return false;
}
static void markSeen(uint32_t src, uint16_t id) {
  g_seen[g_seenPos] = {src, id};
  g_seenPos = (g_seenPos + 1) % SEEN_SIZE;
}

static double distanceM(double lat1, double lon1, double lat2, double lon2) {
  const double R = 6371000.0, d2r = M_PI / 180.0;
  double dLat = (lat2 - lat1) * d2r, dLon = (lon2 - lon1) * d2r;
  double a = sin(dLat / 2) * sin(dLat / 2) +
             cos(lat1 * d2r) * cos(lat2 * d2r) * sin(dLon / 2) * sin(dLon / 2);
  return 2 * R * asin(sqrt(a));
}

static void startRx() {
  g_dio1 = false;
  int16_t st = radio.startReceive();
  if (st != RADIOLIB_ERR_NONE) Serial.printf("[lora] startReceive failed %d\n", st);
  g_state = RS_RX;
}

static int freeSlots() {
  int n = 0;
  for (auto& t : g_txq) if (!t.used) n++;
  return n;
}

static bool enqueue(const uint8_t* buf, uint8_t len, uint32_t delayMs,
                    uint32_t src, uint16_t id, uint8_t type, bool relay) {
  for (auto& t : g_txq) {
    if (t.used) continue;
    memcpy(t.buf, buf, len);
    t.len = len;
    t.notBefore = millis() + delayMs;
    t.queuedAt = millis();
    t.src = src;
    t.id = id;
    t.type = type;
    t.relay = relay;
    t.used = true;
    return true;
  }
  return false;
}

static void cancelRelay(uint32_t src, uint16_t id) {
  for (auto& t : g_txq)
    if (t.used && t.relay && t.src == src && t.id == id) {
      t.used = false;
      Serial.printf("[mesh] relay of %08X/%u not needed, someone else did it\n", (unsigned)src, id);
    }
}

// Build, encrypt and queue one of our own packets. Returns the packet id.
static bool queueOwn(uint8_t type, const uint8_t* payload, size_t plen, uint32_t delayMs, uint16_t* idOut) {
  if (sizeof(PktHeader) + 2 + plen > MAX_PKT) return false;
  PktHeader h;
  h.magic = PKT_MAGIC;
  h.verType = (PKT_VERSION << 4) | type;
  h.ttl = MESH_MAX_HOPS;
  h.hopStart = MESH_MAX_HOPS;
  h.src = g_myId;
  h.id = g_nextId++;

  uint8_t plain[MAX_PKT], pkt[MAX_PKT];
  plain[0] = 'm';
  plain[1] = 'c';
  memcpy(plain + 2, payload, plen);
  memcpy(pkt, &h, sizeof(h));
  cryptBody(h, plain, pkt + sizeof(h), plen + 2);

  if (!enqueue(pkt, sizeof(h) + plen + 2, delayMs, h.src, h.id, type, false)) return false;
  if (idOut) *idOut = h.id;
  return true;
}

// ---------------------------------------------------------------------------
//  Receive
// ---------------------------------------------------------------------------
static void handleRx() {
  uint8_t buf[MAX_PKT + 1];
  size_t len = radio.getPacketLength();
  if (len > MAX_PKT) len = MAX_PKT;
  int16_t st = radio.readData(buf, len);
  float rssi = radio.getRSSI();
  float snr = radio.getSNR();
  startRx();

  if (st != RADIOLIB_ERR_NONE) {
    if (st == RADIOLIB_ERR_CRC_MISMATCH) Serial.println("[lora] CRC error");
    return;
  }
  if (len < sizeof(PktHeader) + 2) return;

  PktHeader h;
  memcpy(&h, buf, sizeof(h));
  if (h.magic != PKT_MAGIC || (h.verType >> 4) != PKT_VERSION) return;
  if (h.hopStart > 7 || h.ttl > h.hopStart) return;
  uint8_t type = h.verType & 0x0F;
  uint8_t hops = h.hopStart - h.ttl;

  g_lastRssi = (int16_t)rssi;
  g_lastSnr = snr;
  Hw::ledPulse(40);

  // Our own packet coming back means another tracker received and repeated it.
  if (h.src == g_myId) {
    if (type == PT_CHAT) Store::setStatus(g_myId, h.id, MS_HEARD);
    return;
  }
  if (wasSeen(h.src, h.id)) {
    cancelRelay(h.src, h.id);   // someone else already repeated it
    return;
  }

  size_t bodyLen = len - sizeof(PktHeader);
  uint8_t plain[MAX_PKT + 1];
  cryptBody(h, buf + sizeof(PktHeader), plain, bodyLen);
  if (plain[0] != 'm' || plain[1] != 'c') return;   // other group / wrong passphrase
  markSeen(h.src, h.id);
  g_rx++;

  const uint8_t* p = plain + 2;
  size_t pl = bodyLen - 2;
  NodeInfo* n = Store::upsertNode(h.src);
  n->lastHeardMs = millis();
  n->hops = hops;
  if (hops == 0) { n->rssi = (int16_t)rssi; n->snr = snr; }

  if (type == PT_CHAT) {
    if (pl < 1) return;
    uint8_t nl = p[0];
    if (nl > MAX_NICK_BYTES || 1u + nl > pl) return;
    char nick[MAX_NICK_BYTES + 1], text[MAX_TEXT_BYTES + 1];
    memcpy(nick, p + 1, nl);
    nick[nl] = 0;
    size_t tl = min(pl - 1 - nl, (size_t)MAX_TEXT_BYTES);
    memcpy(text, p + 1 + nl, tl);
    text[tl] = 0;
    Store::addMessage(h.src, h.id, nick, text, false, MS_RX, (int16_t)rssi, snr, hops);
    Serial.printf("[mesh] chat from %08X '%s': %s (rssi %.0f snr %.1f hops %u)\n",
                  (unsigned)h.src, nick, text, rssi, snr, hops);
  } else if (type == PT_POS) {
    if (pl < sizeof(PosPayload)) return;
    PosPayload pos;
    memcpy(&pos, p, sizeof(pos));
    if (pos.nameLen > MAX_NAME_BYTES || sizeof(pos) + pos.nameLen > pl) return;
    memcpy(n->name, p + sizeof(pos), pos.nameLen);
    n->name[pos.nameLen] = 0;
    n->hasFix = pos.flags & 1;
    if (n->hasFix) {
      n->lat = pos.latE7 / 1e7;
      n->lon = pos.lonE7 / 1e7;
      n->altM = pos.altM;
      n->speedKmh = pos.speedKmh;
      n->courseDeg = pos.courseHalfDeg * 2;
    }
    n->sats = pos.sats;
    n->battPct = pos.battPct;
    n->phones = pos.phones;
    Serial.printf("[mesh] position from %s (%08X) fix=%d %.5f,%.5f\n",
                  n->name, (unsigned)h.src, n->hasFix, n->lat, n->lon);
  }

  // Repeat it for trackers that can't hear the sender directly. Nodes with a
  // strong signal (close to the sender) wait longer, so the furthest node tends
  // to relay first; everyone else cancels when they hear that relay.
  if (MESH_RELAY_ENABLED && h.ttl > 0) {
    buf[TTL_OFFSET] = h.ttl - 1;
    uint32_t wait = 150 + random(0, 400) + constrain((int)((snr + 20.0f) * 25.0f), 0, 750);
    enqueue(buf, len, wait, h.src, h.id, type, true);
  }
}

// ---------------------------------------------------------------------------
//  Transmit
// ---------------------------------------------------------------------------
static void tryTransmit() {
  uint32_t now = millis();
  int pick = -1;
  for (int i = 0; i < TXQ_SIZE; i++) {
    TxItem& t = g_txq[i];
    if (!t.used) continue;
    if (now - t.queuedAt > QUEUE_GIVEUP_MS) {      // stuck too long - give up
      if (t.type == PT_CHAT && !t.relay) Store::setStatus(t.src, t.id, MS_FAILED);
      t.used = false;
      continue;
    }
    if ((int32_t)(now - t.notBefore) < 0) continue;
    if (pick < 0 || (int32_t)(t.notBefore - g_txq[pick].notBefore) < 0) pick = i;
  }
  if (pick < 0) return;
  TxItem& t = g_txq[pick];

  uint32_t toaMs = radio.getTimeOnAir(t.len) / 1000 + 1;
  uint32_t used = airtimeUsedMs();
  // own packets may use the whole budget, relays only 70% of it
  uint32_t limit = t.relay ? DUTY_BUDGET_MS * 7 / 10 : DUTY_BUDGET_MS;
  if (used + toaMs > limit) {
    if (t.relay) { t.used = false; return; }       // drop relays when busy
    t.notBefore = now + 5000;                      // wait for budget
    return;
  }

  // Listen before talk: if the channel is loud, back off and retry.
  float chRssi = radio.getRSSI(false);
  if (chRssi > -100.0f) {
    t.notBefore = now + random(150, 900);
    return;
  }

  g_dio1 = false;
  int16_t st = radio.startTransmit(t.buf, t.len);
  if (st != RADIOLIB_ERR_NONE) {
    Serial.printf("[lora] startTransmit failed %d\n", st);
    t.notBefore = now + 1000;
    startRx();
    return;
  }
  g_state = RS_TX;
  g_txStartMs = now;
  g_txTimeoutMs = toaMs * 2 + 500;
  spendAirtime(toaMs);
  g_inFlight = t;
  t.used = false;
  Hw::ledPulse(toaMs);
}

static void onTxDone() {
  g_tx++;
  if (g_inFlight.type == PT_CHAT && !g_inFlight.relay)
    Store::setStatus(g_inFlight.src, g_inFlight.id, MS_SENT);
  Serial.printf("[lora] sent %s %08X/%u (%u bytes)\n", g_inFlight.relay ? "relay" : "own",
                (unsigned)g_inFlight.src, g_inFlight.id, g_inFlight.len);
}

// ---------------------------------------------------------------------------
//  Position beacons
// ---------------------------------------------------------------------------
static void sendBeacon() {
  NodeInfo* me = Store::self();
  String name = Settings::nodeName();
  uint8_t buf[sizeof(PosPayload) + MAX_NAME_BYTES];
  PosPayload pos = {};
  pos.flags = me->hasFix ? 1 : 0;
  if (me->hasFix) {
    pos.latE7 = (int32_t)lround(me->lat * 1e7);
    pos.lonE7 = (int32_t)lround(me->lon * 1e7);
    pos.altM = me->altM;
    pos.speedKmh = me->speedKmh;
    pos.courseHalfDeg = (uint8_t)(me->courseDeg / 2);
  }
  pos.sats = me->sats;
  pos.battPct = me->battPct;
  pos.phones = me->phones;
  pos.nameLen = (uint8_t)min((size_t)name.length(), (size_t)MAX_NAME_BYTES);
  memcpy(buf, &pos, sizeof(pos));
  memcpy(buf + sizeof(pos), name.c_str(), pos.nameLen);

  // only ever keep our newest position in the queue
  for (auto& t : g_txq)
    if (t.used && !t.relay && t.type == PT_POS) t.used = false;

  if (queueOwn(PT_POS, buf, sizeof(pos) + pos.nameLen, random(0, 300), nullptr)) {
    g_lastBeaconMs = millis();
    g_lastBeaconHadFix = me->hasFix;
    g_lastBeaconLat = me->lat;
    g_lastBeaconLon = me->lon;
  }
}

static void beaconLogic() {
  uint32_t now = millis();
  NodeInfo* me = Store::self();
  bool due = false;

  if (g_forceBeacon) {
    due = true;
  } else if (g_lastBeaconMs == 0) {
    due = (int32_t)(now - g_firstBeaconAt) >= 0;
  } else {
    uint32_t since = now - g_lastBeaconMs;
    if (!me->hasFix) {
      due = since > BEACON_NOFIX_MS;
    } else {
      double moved = g_lastBeaconHadFix
          ? distanceM(g_lastBeaconLat, g_lastBeaconLon, me->lat, me->lon) : 1e9;
      due = (since > BEACON_MOVING_MS && moved >= BEACON_MOVE_METRES) || since > BEACON_IDLE_MS;
    }
  }
  if (!due) return;
  g_forceBeacon = false;
  sendBeacon();
}

// ---------------------------------------------------------------------------
//  Public API
// ---------------------------------------------------------------------------
namespace Mesh {

bool begin() {
  g_myId = Hw::nodeId();
  g_nextId = (uint16_t)esp_random();   // random start so a reboot isn't mistaken for repeats
  g_firstBeaconAt = millis() + 5000 + random(0, 10000);
  esp_aes_init(&g_aes);
  cryptoInit();
  memset(g_txq, 0, sizeof(g_txq));
  memset(g_seen, 0, sizeof(g_seen));

  SPI.begin(PIN_LORA_SCK, PIN_LORA_MISO, PIN_LORA_MOSI, PIN_LORA_CS);
  int16_t st = radio.begin(LORA_FREQ_MHZ, LORA_BW_KHZ, LORA_SF, LORA_CR, LORA_SYNC_WORD,
                           LORA_TX_POWER_DBM, LORA_PREAMBLE, LORA_TCXO_V, false);
  if (st != RADIOLIB_ERR_NONE) {
    Serial.printf("[lora] radio init failed, code %d\n", st);
    g_state = RS_OFF;
    return false;
  }
  radio.setDio2AsRfSwitch(true);
  radio.setCurrentLimit(140);
  radio.setRxBoostedGainMode(true);
  radio.setDio1Action(onDio1);
  startRx();
  Serial.printf("[lora] up: %.3f MHz BW%.0f SF%d, node id %08X\n",
                LORA_FREQ_MHZ, LORA_BW_KHZ, LORA_SF, (unsigned)g_myId);
  return true;
}

void loop() {
  if (g_state == RS_OFF) return;

  if (g_dio1) {
    g_dio1 = false;
    if (g_state == RS_TX) {
      radio.finishTransmit();
      onTxDone();
      startRx();
    } else {
      handleRx();
    }
  }
  if (g_state == RS_TX && millis() - g_txStartMs > g_txTimeoutMs) {
    Serial.println("[lora] TX timeout");
    radio.finishTransmit();
    startRx();
  }
  if (g_state == RS_RX) tryTransmit();
  beaconLogic();
}

uint32_t myId() { return g_myId; }

bool sendChat(const char* nick, const char* text, String& err, uint16_t* idOut) {
  size_t nl = strnlen(nick, MAX_NICK_BYTES);
  size_t tl = strnlen(text, MAX_TEXT_BYTES);
  if (tl == 0) { err = "Message is empty"; return false; }
  if (g_state == RS_OFF) { err = "LoRa radio is not working on this tracker"; return false; }
  if (freeSlots() < 2) { err = "Radio is busy - try again in a few seconds"; return false; }

  uint8_t payload[1 + MAX_NICK_BYTES + MAX_TEXT_BYTES];
  payload[0] = (uint8_t)nl;
  memcpy(payload + 1, nick, nl);
  memcpy(payload + 1 + nl, text, tl);
  uint16_t id;
  if (!queueOwn(PT_CHAT, payload, 1 + nl + tl, random(0, 150), &id)) {
    err = "Could not queue message";
    return false;
  }
  Store::addMessage(g_myId, id, nick, text, true, MS_QUEUED, 0, 0, 0);
  if (idOut) *idOut = id;
  return true;
}

void rekey() {
  // drop anything still queued under the old key
  for (auto& t : g_txq) t.used = false;
  cryptoInit();
  g_forceBeacon = true;
}

void     beaconNow()   { g_forceBeacon = true; }
bool     radioOk()     { return g_state != RS_OFF; }
float    airtimePct()  { return airtimeUsedMs() * 100.0f / DUTY_BUDGET_MS; }
uint8_t  queueLength() { return TXQ_SIZE - freeSlots(); }
uint32_t rxPackets()   { return g_rx; }
uint32_t txPackets()   { return g_tx; }
int16_t  lastRssi()    { return g_lastRssi; }
float    lastSnr()     { return g_lastSnr; }

} // namespace Mesh
