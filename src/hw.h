#pragma once
// Board power rails, GNSS receiver, battery gauge, LED and button.
#include <Arduino.h>

namespace Hw {
  void     begin();
  void     loop();
  uint32_t nodeId();        // unique per board, from the last 4 bytes of the MAC

  // GNSS
  bool     gpsAlive();      // NMEA data is arriving from the UC6580
  bool     gpsHasFix();
  double   lat();
  double   lon();
  int16_t  altM();
  uint8_t  sats();
  uint8_t  speedKmh();
  uint16_t courseDeg();

  // Battery: 255 = unknown / running on USB without a battery
  uint8_t  batteryPercent();
  float    batteryVolts();

  void     ledPulse(uint16_t ms);
  bool     buttonPressed();   // true once per short press
}
