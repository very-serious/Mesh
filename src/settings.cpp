#include "settings.h"
#include "config.h"
#include <Preferences.h>

static Preferences prefs;
static String g_name, g_pass, g_wifiPass;

namespace Settings {

String sanitizeName(const String& in) {
  // letters, digits, '-' and '_' only, so it is safe inside a WiFi network name
  String out;
  for (size_t i = 0; i < in.length() && out.length() < MAX_NAME_BYTES; i++) {
    char c = in[i];
    if (isalnum((unsigned char)c) || c == '-' || c == '_') out += c;
    else if (c == ' ') out += '-';
  }
  return out;
}

void begin(uint32_t myId) {
  prefs.begin("meshchat", false);
  char def[16];
  snprintf(def, sizeof(def), "Node-%04X", (unsigned)(myId & 0xFFFF));
  g_name = sanitizeName(prefs.getString("name", def));
  if (g_name.length() == 0) g_name = def;
  g_pass = prefs.getString("pass", MESH_PASSPHRASE);
  if (g_pass.length() < 4) g_pass = MESH_PASSPHRASE;
  g_wifiPass = prefs.getString("wifipass", WIFI_PASSWORD);
  if (g_wifiPass.length() > 0 && g_wifiPass.length() < 8) g_wifiPass = "";
}

String nodeName() { return g_name; }

bool setNodeName(const String& n) {
  String s = sanitizeName(n);
  if (s.length() == 0) return false;
  g_name = s;
  prefs.putString("name", s);
  return true;
}

String passphrase() { return g_pass; }
bool passphraseIsDefault() { return g_pass == MESH_PASSPHRASE; }

bool setPassphrase(const String& p) {
  if (p.length() < 4 || p.length() > 64) return false;
  g_pass = p;
  prefs.putString("pass", p);
  return true;
}

String wifiPassword() { return g_wifiPass; }

bool setWifiPassword(const String& p) {
  if (p.length() != 0 && (p.length() < 8 || p.length() > 63)) return false;
  g_wifiPass = p;
  prefs.putString("wifipass", p);
  return true;
}

} // namespace Settings
