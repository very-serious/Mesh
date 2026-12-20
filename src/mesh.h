#pragma once
// LoRa mesh: radio driver, packet format, encryption, relaying, airtime budget
// and position beacons.
#include <Arduino.h>

namespace Mesh {
  bool     begin();            // false if the radio failed to start
  void     loop();
  uint32_t myId();

  // Queue a chat message typed on this hotspot. Fills err on failure.
  bool     sendChat(const char* nick, const char* text, String& err, uint16_t* idOut);
  void     beaconNow();        // send our position as soon as airtime allows
  void     rekey();            // call after the group passphrase changes

  bool     radioOk();
  float    airtimePct();       // % of the hourly duty-cycle budget used
  uint8_t  queueLength();
  uint32_t rxPackets();
  uint32_t txPackets();
  int16_t  lastRssi();
  float    lastSnr();
}
