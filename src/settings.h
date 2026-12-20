#pragma once
// Persistent settings (stored in flash, survive reboots and re-flashing
// with the web installer unless the "erase" option is ticked).
#include <Arduino.h>

namespace Settings {
  void   begin(uint32_t myId);

  String nodeName();                        // e.g. "Node-1A2B" until renamed
  bool   setNodeName(const String& n);      // false if nothing valid left
  String sanitizeName(const String& in);

  String passphrase();                      // group secret for LoRa encryption
  bool   setPassphrase(const String& p);    // 4..64 chars
  bool   passphraseIsDefault();

  String wifiPassword();                    // "" = open hotspot
  bool   setWifiPassword(const String& p);  // "" or 8..63 chars
}
