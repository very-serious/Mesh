#pragma once
// ---------------------------------------------------------------------------
//  MeshChat Hotspot - settings you might want to change.
//  Every tracker in your group must use the SAME radio settings and the SAME
//  MESH_PASSPHRASE, otherwise they will not understand each other.
// ---------------------------------------------------------------------------

#define FW_VERSION        "0.1.0"

// ---- Group secret ---------------------------------------------------------
// Messages and positions are encrypted over LoRa with a key derived from this.
// This is only the factory default: it can be changed from the Settings tab
// on the tracker's own web page (it must match on every tracker in a group).
#define MESH_PASSPHRASE   "meshchat-default"

// ---- WiFi hotspot -----------------------------------------------------------
// SSID becomes "MeshChat-<node name>". Leave the password empty ("") for an
// open hotspot anyone can join, or set 8+ characters to require a password.
// (Also changeable later from the Settings tab.)
#define WIFI_SSID_PREFIX  "MeshChat-"
#define WIFI_PASSWORD     ""
#define WIFI_CHANNEL      6
#define WIFI_MAX_CLIENTS  8      // ESP32 limit is 10

// ---- LoRa radio -------------------------------------------------------------
// Defaults are for the UK/EU 869.4-869.65 MHz sub-band, which allows up to
// 500 mW ERP and a 10% duty cycle. If you move to another part of the 868 MHz
// band the duty cycle limit is usually 1% - change LORA_DUTY_CYCLE_PCT too.
// For the US/AU 915 MHz band use e.g. 915.0 MHz and set duty cycle to 100.
#define LORA_FREQ_MHZ        869.525
#define LORA_BW_KHZ          250.0
#define LORA_SF              10      // 7 = fast/short range ... 12 = slow/long range
#define LORA_CR              5       // coding rate 4/5
#define LORA_TX_POWER_DBM    22      // SX1262 max is 22 dBm (~160 mW)
#define LORA_PREAMBLE        12
#define LORA_SYNC_WORD       0x12    // Semtech "private network" value (Meshtastic uses 0x2B)
#define LORA_DUTY_CYCLE_PCT  10      // legal airtime budget per rolling hour

// ---- Mesh behaviour ---------------------------------------------------------
#define MESH_MAX_HOPS        3       // how many times a packet may be relayed
#define MESH_RELAY_ENABLED   1       // 1 = this node repeats packets for others

// ---- Position beacons ("live location") -------------------------------------
#define BEACON_MOVING_MS     20000UL   // when moving, beacon at most this often
#define BEACON_MOVE_METRES   25.0      // ...and only if moved at least this far
#define BEACON_IDLE_MS       120000UL  // otherwise beacon this often (keep-alive)
#define BEACON_NOFIX_MS      180000UL  // beacon this often while GPS has no fix

// ---- Chat -------------------------------------------------------------------
#define MAX_NICK_BYTES       16
#define MAX_TEXT_BYTES       200     // keeps one message inside one LoRa packet
#define MAX_NAME_BYTES       12      // node name shown on map / in SSID
#define MSG_HISTORY          60      // messages kept in RAM per tracker
#define MAX_NODES            16

// ---- Display ----------------------------------------------------------------
#define DISPLAY_ENABLED      1
#define DISPLAY_TIMEOUT_MS   120000UL  // backlight off after 2 min idle (0 = never)
