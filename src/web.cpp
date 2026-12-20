#include "web.h"
#include "config.h"
#include "store.h"
#include "settings.h"
#include "mesh.h"
#include "hw.h"
#include "web_page.h"

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ArduinoJson.h>

static WebServer server(80);
static DNSServer dns;
static const IPAddress AP_IP(192, 168, 4, 1);
static String   g_ssid;
static uint32_t g_rebootAt = 0;
static uint8_t  g_clients = 0;

static String hex8(uint32_t v) {
  char b[9];
  snprintf(b, sizeof(b), "%08X", (unsigned)v);
  return String(b);
}

// Cut a UTF-8 string to at most maxBytes without splitting a character,
// and replace control characters (newlines etc.) with spaces.
static String cleanText(const String& in, size_t maxBytes) {
  String s = in;
  s.trim();
  if (s.length() > maxBytes) {
    size_t n = maxBytes;
    while (n > 0 && ((uint8_t)s[n] & 0xC0) == 0x80) n--;
    s = s.substring(0, n);
  }
  for (size_t i = 0; i < s.length(); i++)
    if ((uint8_t)s[i] < 0x20) s.setCharAt(i, ' ');
  return s;
}

static void sendJson(int code, JsonDocument& doc) {
  String out;
  serializeJson(doc, out);
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", out);
}

static void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

static void handlePoll() {
  uint32_t since = strtoul(server.arg("since").c_str(), nullptr, 10);
  uint32_t boot = strtoul(server.arg("boot").c_str(), nullptr, 10);
  if (boot != Store::bootToken()) since = 0;   // tracker restarted: send everything
  uint32_t now = millis();

  JsonDocument doc;
  doc["boot"] = Store::bootToken();
  doc["rev"] = Store::rev();

  JsonObject me = doc["me"].to<JsonObject>();
  me["id"] = hex8(Mesh::myId());
  me["name"] = Settings::nodeName();
  me["ssid"] = g_ssid;
  me["fw"] = FW_VERSION;
  me["gps"] = Hw::gpsAlive();
  me["fix"] = Hw::gpsHasFix();
  me["sats"] = Hw::sats();
  me["batt"] = Hw::batteryPercent();
  me["volts"] = serialized(String(Hw::batteryVolts(), 2));
  me["phones"] = g_clients;
  me["radio"] = Mesh::radioOk();
  me["air"] = serialized(String(Mesh::airtimePct(), 1));
  me["queue"] = Mesh::queueLength();
  me["rx"] = Mesh::rxPackets();
  me["tx"] = Mesh::txPackets();
  me["defPass"] = Settings::passphraseIsDefault();
  me["wifiLocked"] = Settings::wifiPassword().length() > 0;
  me["maxText"] = MAX_TEXT_BYTES;
  me["maxNick"] = MAX_NICK_BYTES;

  JsonArray msgs = doc["msgs"].to<JsonArray>();
  ChatMsg* all = Store::messages();
  for (int i = 0; i < MSG_HISTORY; i++) {
    ChatMsg& m = all[i];
    if (!m.used || m.rev <= since) continue;
    JsonObject o = msgs.add<JsonObject>();
    o["k"] = hex8(m.src) + "-" + String(m.id);
    o["n"] = m.order;
    o["src"] = hex8(m.src);
    o["nick"] = m.nick;
    o["text"] = m.text;
    o["age"] = now - m.atMs;
    o["st"] = m.status;
    o["loc"] = m.local;
    if (!m.local) {
      o["rssi"] = m.rssi;
      o["snr"] = serialized(String(m.snr, 1));
      o["hops"] = m.hops;
    }
  }

  JsonArray nodes = doc["nodes"].to<JsonArray>();
  NodeInfo* ns = Store::nodes();
  for (int i = 0; i < MAX_NODES; i++) {
    NodeInfo& n = ns[i];
    if (!n.used) continue;
    JsonObject o = nodes.add<JsonObject>();
    o["id"] = hex8(n.id);
    o["name"] = n.name;
    o["me"] = (i == 0);
    o["fix"] = n.hasFix;
    if (n.hasFix) {
      o["lat"] = serialized(String(n.lat, 6));
      o["lon"] = serialized(String(n.lon, 6));
      o["alt"] = n.altM;
      o["spd"] = n.speedKmh;
      o["crs"] = n.courseDeg;
    }
    o["sats"] = n.sats;
    o["batt"] = n.battPct;
    o["phones"] = n.phones;
    o["age"] = (i == 0) ? 0 : now - n.lastHeardMs;
    if (i != 0) {
      o["rssi"] = n.rssi;
      o["snr"] = serialized(String(n.snr, 1));
      o["hops"] = n.hops;
    }
  }
  sendJson(200, doc);
}

static void handleSend() {
  JsonDocument res;
  String nick = cleanText(server.arg("nick"), MAX_NICK_BYTES);
  String text = cleanText(server.arg("text"), MAX_TEXT_BYTES);
  if (nick.length() == 0) nick = "Someone";
  String err;
  uint16_t id = 0;
  if (Mesh::sendChat(nick.c_str(), text.c_str(), err, &id)) {
    res["ok"] = true;
    res["k"] = hex8(Mesh::myId()) + "-" + String(id);
    sendJson(200, res);
  } else {
    res["ok"] = false;
    res["err"] = err;
    sendJson(400, res);
  }
}

static void handleSettings() {
  JsonDocument res;
  bool needReboot = false;
  String err;

  if (server.hasArg("name")) {
    String old = Settings::nodeName();
    if (!Settings::setNodeName(server.arg("name"))) err = "Tracker name needs letters or numbers";
    else if (Settings::nodeName() != old) { needReboot = true; Mesh::beaconNow(); }
  }
  if (server.hasArg("pass") && err.length() == 0) {
    if (!Settings::setPassphrase(server.arg("pass"))) err = "Group password must be 4 to 64 characters";
    else Mesh::rekey();
  }
  if (server.hasArg("wifipass") && err.length() == 0) {
    if (!Settings::setWifiPassword(server.arg("wifipass")))
      err = "WiFi password must be empty (open) or 8 to 63 characters";
    else needReboot = true;
  }
  res["ok"] = err.length() == 0;
  if (err.length()) res["err"] = err;
  res["reboot"] = needReboot;
  res["name"] = Settings::nodeName();
  sendJson(err.length() ? 400 : 200, res);
}

static void handleReboot() {
  JsonDocument res;
  res["ok"] = true;
  sendJson(200, res);
  g_rebootAt = millis() + 1500;
}

// Anything we don't know about: if it was meant for another website, send the
// browser to our page (this is what makes phones pop up the chat on joining).
static void handleNotFound() {
  String host = server.hostHeader();
  if (host.length() && host != AP_IP.toString()) {
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", "");
    return;
  }
  server.send(404, "text/plain", "Not found");
}

namespace Web {

void begin() {
  g_ssid = String(WIFI_SSID_PREFIX) + Settings::nodeName();
  String pass = Settings::wifiPassword();
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_IP, IPAddress(255, 255, 255, 0));
  bool ok = WiFi.softAP(g_ssid.c_str(), pass.length() ? pass.c_str() : nullptr,
                        WIFI_CHANNEL, 0, WIFI_MAX_CLIENTS);
  Serial.printf("[wifi] hotspot '%s' %s (%s)\n", g_ssid.c_str(), ok ? "up" : "FAILED",
                pass.length() ? "password" : "open");

  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", AP_IP);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/index.html", HTTP_GET, handleRoot);
  server.on("/api/poll", HTTP_GET, handlePoll);
  server.on("/api/send", HTTP_POST, handleSend);
  server.on("/api/settings", HTTP_POST, handleSettings);
  server.on("/api/reboot", HTTP_POST, handleReboot);
  server.on("/favicon.ico", HTTP_GET, []() { server.send(204); });
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  static uint32_t lastCount = 0;
  if (millis() - lastCount > 1000) {
    lastCount = millis();
    g_clients = WiFi.softAPgetStationNum();
  }
  if (g_rebootAt && (int32_t)(millis() - g_rebootAt) >= 0) ESP.restart();
}

uint8_t clients() { return g_clients; }
String  ssid()    { return g_ssid; }

} // namespace Web
