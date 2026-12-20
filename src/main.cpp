// MeshChat Hotspot
// Each Heltec Wireless Tracker becomes a WiFi hotspot with a chat page.
// Messages and live GPS positions travel between trackers over LoRa.

#include <Arduino.h>
#include "config.h"
#include "board.h"
#include "hw.h"
#include "store.h"
#include "settings.h"
#include "mesh.h"
#include "web.h"
#include "display.h"

static void updateSelf() {
  NodeInfo* me = Store::self();
  String name = Settings::nodeName();
  strlcpy(me->name, name.c_str(), sizeof(me->name));
  me->hasFix = Hw::gpsHasFix();
  if (me->hasFix) {
    me->lat = Hw::lat();
    me->lon = Hw::lon();
    me->altM = Hw::altM();
    me->speedKmh = Hw::speedKmh();
    me->courseDeg = Hw::courseDeg();
  }
  me->sats = Hw::sats();
  me->battPct = Hw::batteryPercent();
  me->phones = Web::clients();
  me->lastHeardMs = millis();
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.printf("\nMeshChat Hotspot %s (%s)\n", FW_VERSION,
#if defined(TRACKER_V10)
                "Tracker V1.0"
#else
                "Tracker V1.1"
#endif
  );

  Hw::begin();
  uint32_t id = Hw::nodeId();
  Store::begin(id);
  Settings::begin(id);
  updateSelf();
  Display::begin();
  if (!Mesh::begin()) Serial.println("!! LoRa radio did not start - check the antenna/board version");
  Web::begin();
}

void loop() {
  Hw::loop();
  Mesh::loop();
  Web::loop();

  static uint32_t lastSelf = 0;
  if (millis() - lastSelf > 1000) {
    lastSelf = millis();
    updateSelf();
  }

  // Short press on the USER button: wake the screen and send our position now
  if (Hw::buttonPressed()) {
    Display::wake();
    Mesh::beaconNow();
  }

  Display::loop();
  delay(1);
}
