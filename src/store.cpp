#include "store.h"
#include <esp_random.h>

static ChatMsg  g_msgs[MSG_HISTORY];
static NodeInfo g_nodes[MAX_NODES];
static uint32_t g_rev = 1;
static uint32_t g_order = 0;
static uint32_t g_boot = 0;

static void copyStr(char* dst, size_t cap, const char* src) {
  size_t n = strnlen(src, cap - 1);
  memcpy(dst, src, n);
  dst[n] = 0;
}

namespace Store {

void begin(uint32_t myId) {
  memset(g_msgs, 0, sizeof(g_msgs));
  memset(g_nodes, 0, sizeof(g_nodes));
  g_boot = esp_random();
  g_nodes[0].used = true;
  g_nodes[0].id = myId;
  g_nodes[0].battPct = 255;
}

uint32_t bootToken() { return g_boot; }
uint32_t rev() { return g_rev; }

ChatMsg* addMessage(uint32_t src, uint16_t id, const char* nick, const char* text,
                    bool local, uint8_t status, int16_t rssi, float snr, uint8_t hops) {
  ChatMsg& m = g_msgs[g_order % MSG_HISTORY];
  memset(&m, 0, sizeof(m));
  m.used = true;
  m.order = ++g_order;
  m.rev = ++g_rev;
  m.src = src;
  m.id = id;
  copyStr(m.nick, sizeof(m.nick), nick);
  copyStr(m.text, sizeof(m.text), text);
  m.atMs = millis();
  m.rssi = rssi;
  m.snr = snr;
  m.hops = hops;
  m.status = status;
  m.local = local;
  return &m;
}

void setStatus(uint32_t src, uint16_t id, uint8_t status) {
  for (auto& m : g_msgs) {
    if (m.used && m.src == src && m.id == id) {
      // never downgrade "heard" back to "sent"
      if (m.status == MS_HEARD && status == MS_SENT) return;
      if (m.status != status) {
        m.status = status;
        m.rev = ++g_rev;
      }
      return;
    }
  }
}

ChatMsg* latestMessage() {
  if (g_order == 0) return nullptr;
  return &g_msgs[(g_order - 1) % MSG_HISTORY];
}

ChatMsg* messages() { return g_msgs; }

NodeInfo* upsertNode(uint32_t id) {
  for (auto& n : g_nodes)
    if (n.used && n.id == id) return &n;
  // free slot?
  for (int i = 1; i < MAX_NODES; i++) {
    if (!g_nodes[i].used) {
      memset(&g_nodes[i], 0, sizeof(NodeInfo));
      g_nodes[i].used = true;
      g_nodes[i].id = id;
      g_nodes[i].battPct = 255;
      return &g_nodes[i];
    }
  }
  // evict the one heard longest ago (never slot 0 = us)
  int oldest = 1;
  for (int i = 2; i < MAX_NODES; i++)
    if (millis() - g_nodes[i].lastHeardMs > millis() - g_nodes[oldest].lastHeardMs) oldest = i;
  memset(&g_nodes[oldest], 0, sizeof(NodeInfo));
  g_nodes[oldest].used = true;
  g_nodes[oldest].id = id;
  g_nodes[oldest].battPct = 255;
  return &g_nodes[oldest];
}

NodeInfo* nodes() { return g_nodes; }
NodeInfo* self() { return &g_nodes[0]; }

uint8_t activeNodeCount(uint32_t withinMs) {
  uint8_t c = 0;
  uint32_t now = millis();
  for (int i = 1; i < MAX_NODES; i++)
    if (g_nodes[i].used && now - g_nodes[i].lastHeardMs < withinMs) c++;
  return c;
}

} // namespace Store
