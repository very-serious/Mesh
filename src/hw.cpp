#include "hw.h"
#include "board.h"
#include <TinyGPSPlus.h>
#include <esp_mac.h>

static TinyGPSPlus gps;
static float    g_vbat = 0;
static uint32_t g_lastBattMs = 0;
static uint32_t g_ledOffAt = 0;
static bool     g_btnLast = false;
static uint32_t g_btnChangedMs = 0;
static bool     g_btnEvent = false;

static float readBatteryVolts() {
#if defined(PIN_ADC_CTRL)
  pinMode(PIN_ADC_CTRL, INPUT_PULLUP);   // switch the divider on (V1.1)
  delay(2);
#endif
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(PIN_VBAT);
#if defined(PIN_ADC_CTRL)
  pinMode(PIN_ADC_CTRL, INPUT_PULLDOWN); // and off again to save power
#endif
  return (mv / 8.0f) / 1000.0f * VBAT_MULTIPLIER;
}

namespace Hw {

uint32_t nodeId() {
  uint8_t mac[6];
  esp_efuse_mac_get_default(mac);
  return ((uint32_t)mac[2] << 24) | ((uint32_t)mac[3] << 16) | ((uint32_t)mac[4] << 8) | mac[5];
}

void begin() {
  // Power up the switched 3.3 V rail that feeds the GNSS, its LNA and the TFT
  pinMode(PIN_VEXT, OUTPUT);
  digitalWrite(PIN_VEXT, VEXT_ON);
#if defined(TRACKER_V10)
  pinMode(PIN_GPS_EN, OUTPUT);
  digitalWrite(PIN_GPS_EN, LOW);
  pinMode(PIN_TFT_VCTRL, OUTPUT);
  digitalWrite(PIN_TFT_VCTRL, LOW);
#endif
  pinMode(PIN_GPS_RESET, OUTPUT);
  digitalWrite(PIN_GPS_RESET, HIGH);     // release reset
  delay(50);

  Serial1.setRxBufferSize(1024);
  Serial1.begin(GPS_BAUD, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  analogReadResolution(12);
  analogSetPinAttenuation(PIN_VBAT, ADC_2_5db);
  g_vbat = readBatteryVolts();
  g_lastBattMs = millis();
}

void loop() {
  while (Serial1.available()) gps.encode(Serial1.read());

  uint32_t now = millis();
  if (now - g_lastBattMs > 10000) {
    g_lastBattMs = now;
    float v = readBatteryVolts();
    g_vbat = (g_vbat <= 0.1f) ? v : g_vbat * 0.8f + v * 0.2f;  // smooth
  }

  if (g_ledOffAt && (int32_t)(now - g_ledOffAt) >= 0) {
    digitalWrite(PIN_LED, LOW);
    g_ledOffAt = 0;
  }

  // debounced button, fires on release of a short press
  bool down = digitalRead(PIN_BUTTON) == LOW;
  if (down != g_btnLast && now - g_btnChangedMs > 30) {
    if (!down && now - g_btnChangedMs < 1500) g_btnEvent = true;
    g_btnLast = down;
    g_btnChangedMs = now;
  }
}

bool     gpsAlive()   { return gps.charsProcessed() > 200; }
bool     gpsHasFix()  { return gps.location.isValid() && gps.location.age() < 5000; }
double   lat()        { return gps.location.lat(); }
double   lon()        { return gps.location.lng(); }
int16_t  altM()       { return gps.altitude.isValid() ? (int16_t)gps.altitude.meters() : 0; }
uint8_t  sats()       { return gps.satellites.isValid() ? (uint8_t)min<uint32_t>(gps.satellites.value(), 255) : 0; }
uint8_t  speedKmh()   { return gps.speed.isValid() ? (uint8_t)min(gps.speed.kmph(), 255.0) : 0; }
uint16_t courseDeg()  { return gps.course.isValid() ? (uint16_t)gps.course.deg() % 360 : 0; }

float batteryVolts() { return g_vbat; }

uint8_t batteryPercent() {
  float v = g_vbat;
  if (v < 2.5f || v > 4.45f) return 255;   // no battery, or USB-only
  static const float tbl[][2] = {
    {4.20f, 100}, {4.10f, 90}, {4.00f, 80}, {3.90f, 65}, {3.80f, 50},
    {3.70f, 30},  {3.60f, 15}, {3.50f, 7},  {3.30f, 0}};
  if (v >= tbl[0][0]) return 100;
  for (size_t i = 1; i < sizeof(tbl) / sizeof(tbl[0]); i++) {
    if (v >= tbl[i][0]) {
      float f = (v - tbl[i][0]) / (tbl[i - 1][0] - tbl[i][0]);
      return (uint8_t)(tbl[i][1] + f * (tbl[i - 1][1] - tbl[i][1]));
    }
  }
  return 0;
}

void ledPulse(uint16_t ms) {
  digitalWrite(PIN_LED, HIGH);
  g_ledOffAt = millis() + ms;
  if (g_ledOffAt == 0) g_ledOffAt = 1;
}

bool buttonPressed() {
  bool e = g_btnEvent;
  g_btnEvent = false;
  return e;
}

} // namespace Hw
