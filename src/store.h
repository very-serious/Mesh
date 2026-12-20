#pragma once
// In-RAM chat history and table of trackers we've heard.
#include <Arduino.h>
#include "config.h"

enum MsgStatus : uint8_t {
  MS_RX = 0,      // received from another tracker
  MS_QUEUED,      // typed here, waiting for airtime
  MS_SENT,        // transmitted over LoRa
  MS_HEARD,       // we heard another tracker repeat it -> it got out
  MS_FAILED       // dropped (queue full / airtime budget)
};

struct ChatMsg {
  bool     used;
  uint32_t order;   // insertion order (for sorting in the UI)
  uint32_t rev;     // last-changed revision (for incremental polling)
  uint32_t src;     // node that originated it
  uint16_t id;      // per-node packet id
  char     nick[MAX_NICK_BYTES + 1];
  char     text[MAX_TEXT_BYTES + 1];
  uint32_t atMs;    // millis() when stored
  int16_t  rssi;
  float    snr;
  uint8_t  hops;
  uint8_t  status;  // MsgStatus
  bool     local;   // typed by someone on this tracker's hotspot
};

struct NodeInfo {
  bool     used;
  uint32_t id;
  char     name[MAX_NAME_BYTES + 1];
  bool     hasFix;
  double   lat, lon;
  int16_t  altM;
  uint8_t  sats;
  uint8_t  battPct;   // 255 = unknown
  uint8_t  phones;    // devices connected to its hotspot
  uint8_t  speedKmh;
  uint16_t courseDeg;
  uint32_t lastHeardMs;
  int16_t  rssi;
  float    snr;
  uint8_t  hops;
};

namespace Store {
  void      begin(uint32_t myId);
  uint32_t  bootToken();
  uint32_t  rev();

  ChatMsg*  addMessage(uint32_t src, uint16_t id, const char* nick, const char* text,
                       bool local, uint8_t status, int16_t rssi, float snr, uint8_t hops);
  void      setStatus(uint32_t src, uint16_t id, uint8_t status);
  ChatMsg*  latestMessage();
  ChatMsg*  messages();            // array of MSG_HISTORY entries

  NodeInfo* upsertNode(uint32_t id);   // finds or creates (evicting the oldest)
  NodeInfo* nodes();                   // array of MAX_NODES entries, [0] is this node
  NodeInfo* self();
  uint8_t   activeNodeCount(uint32_t withinMs);  // excludes self
}
