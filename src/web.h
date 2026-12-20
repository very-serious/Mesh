#pragma once
// WiFi hotspot, captive portal and the JSON API behind the chat page.
#include <Arduino.h>

namespace Web {
  void    begin();
  void    loop();
  uint8_t clients();   // phones connected to the hotspot
  String  ssid();
}
