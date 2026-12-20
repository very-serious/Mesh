#include "display.h"
#include "config.h"
#include "board.h"
#include "store.h"
#include "settings.h"
#include "mesh.h"
#include "hw.h"
#include "web.h"

#if DISPLAY_ENABLED
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

static SPIClass tftSPI(HSPI);
static Adafruit_ST7735 tft(&tftSPI, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);
static uint32_t g_wakeAt = 0;
static bool     g_lightOn = false;
static uint32_t g_lastDraw = 0;
static uint32_t g_lastMsgOrder = 0;

static const uint16_t C_BG = ST77XX_BLACK, C_TXT = ST77XX_WHITE,
                      C_ACC = 0x3D96 /* teal */, C_DIM = 0x8410, C_WARN = ST77XX_YELLOW;

static void backlight(bool on) {
  digitalWrite(PIN_TFT_BL, on ? HIGH : LOW);
  g_lightOn = on;
}

// The built-in font only has ASCII: show other characters as '?'
static String ascii(const char* s) {
  String out;
  for (const uint8_t* p = (const uint8_t*)s; *p; p++) {
    if (*p < 0x80) out += (char)*p;
    else if ((*p & 0xC0) != 0x80) out += '?';   // first byte of a multi-byte char
  }
  return out;
}

// Print one 26-column row, padded so old text is overwritten without flicker.
static void row(int y, const String& s, uint16_t color) {
  String t = s.substring(0, 26);
  while (t.length() < 26) t += ' ';
  tft.setCursor(2, y);
  tft.setTextColor(color, C_BG);
  tft.print(t);
}

static void draw() {
  NodeInfo* me = Store::self();
  char buf[64];

  String title = Settings::nodeName();
  uint8_t b = Hw::batteryPercent();
  String batt = (b == 255) ? "USB" : String(b) + "%";
  while (title.length() + batt.length() < 26) title += ' ';
  row(1, title + batt, C_ACC);

  row(12, Web::ssid(), C_TXT);
  snprintf(buf, sizeof(buf), "Phones %u  Trackers %u", Web::clients(), Store::activeNodeCount(15UL * 60UL * 1000UL));
  row(22, buf, C_TXT);

  if (!Hw::gpsAlive())       row(32, "GPS: no data", C_WARN);
  else if (me->hasFix)       { snprintf(buf, sizeof(buf), "GPS: fix, %u sats", me->sats); row(32, buf, C_TXT); }
  else                       { snprintf(buf, sizeof(buf), "GPS: searching (%u)", me->sats); row(32, buf, C_WARN); }

  if (!Mesh::radioOk()) row(42, "LoRa: RADIO ERROR", ST77XX_RED);
  else {
    snprintf(buf, sizeof(buf), "LoRa rx%lu tx%lu air%.0f%%", (unsigned long)Mesh::rxPackets(),
             (unsigned long)Mesh::txPackets(), Mesh::airtimePct());
    row(42, buf, C_DIM);
  }

  ChatMsg* m = Store::latestMessage();
  if (m) {
    String line = ascii(m->nick) + ": " + ascii(m->text);
    row(56, line.substring(0, 26), C_TXT);
    row(66, line.length() > 26 ? line.substring(26, 52) : String(""), C_TXT);
  } else {
    row(56, "Join the WiFi above,", C_DIM);
    row(66, "chat opens by itself.", C_DIM);
  }
}

namespace Display {

void begin() {
  pinMode(PIN_TFT_BL, OUTPUT);
  backlight(false);
  tftSPI.begin(PIN_TFT_SCLK, -1, PIN_TFT_MOSI, PIN_TFT_CS);
  // Heltec's panel: ST7735S, 132x162 memory, 80x160 visible, colour-inverted, BGR.
  tft.initR(INITR_MINI160x80_PLUGIN);
  tft.setRotation(1);
  tft.fillScreen(C_BG);
  tft.setTextWrap(false);
  tft.setTextSize(1);
  wake();
  draw();
}

void wake() {
  g_wakeAt = millis();
  if (!g_lightOn) backlight(true);
}

void loop() {
  uint32_t now = millis();
  ChatMsg* m = Store::latestMessage();
  if (m && m->order != g_lastMsgOrder) {
    g_lastMsgOrder = m->order;
    wake();
    g_lastDraw = 0;
  }
  if (DISPLAY_TIMEOUT_MS && g_lightOn && now - g_wakeAt > DISPLAY_TIMEOUT_MS) backlight(false);
  if (g_lightOn && now - g_lastDraw > 1000) {
    g_lastDraw = now;
    draw();
  }
}

} // namespace Display

#else
namespace Display { void begin() {} void loop() {} void wake() {} }
#endif
