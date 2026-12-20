#!/usr/bin/env python3
"""Preview the chat page on your computer without any hardware.

    python3 tools/mock_server.py      then open http://localhost:8080

Pretends to be a tracker that can hear two others, one of them moving.
"""
import json, math, os, random, threading, time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.path.join(ROOT, "web", "index.html")
lock = threading.Lock()
BOOT = random.randint(1, 2**31)
START = time.time()
state = {"rev": 1, "order": 0, "msgs": [], "name": "Base-Camp", "defPass": True, "wifiLocked": False}
ME = "A1B21A2B"


def now_ms():
    return int((time.time() - START) * 1000)


def add_msg(src, nick, text, local, st, age_ms=0, hops=0):
    state["order"] += 1
    state["rev"] += 1
    m = {"k": "%s-%d" % (src, state["order"]), "n": state["order"], "src": src, "nick": nick,
         "text": text, "at": now_ms() - age_ms, "st": st, "loc": local, "rev": state["rev"],
         "rssi": -97, "snr": "6.5", "hops": hops}
    state["msgs"].append(m)
    return m


def set_status(m, st):
    with lock:
        m["st"] = st
        state["rev"] += 1
        m["rev"] = state["rev"]


add_msg("C3D44C5D", "Gran", "Made it to the car park, heading up the hill now", False, 0, 600000)
add_msg(ME, "Sam", "Great! We're by the big oak tree", True, 3, 540000)
add_msg("E5F66E7F", "Jo", "Can see you on the map, about 10 min away 👋", False, 0, 120000, hops=1)


def nodes():
    t = time.time() - START
    base = (51.507300, -0.165700)
    moving = (base[0] - 0.0105 + 0.0004 * math.sin(t / 30), base[1] + 0.0021 + t * 0.000002)
    return [
        {"id": ME, "name": state["name"], "me": True, "fix": True, "lat": "%.6f" % base[0], "lon": "%.6f" % base[1],
         "alt": 31, "spd": 0, "crs": 0, "sats": 11, "batt": 84, "phones": 2, "age": 0},
        {"id": "C3D44C5D", "name": "Gran", "me": False, "fix": True, "lat": "51.510150", "lon": "-0.160900",
         "alt": 38, "spd": 0, "crs": 0, "sats": 9, "batt": 61, "phones": 1, "age": 14000, "rssi": -96, "snr": "7.2", "hops": 0},
        {"id": "E5F66E7F", "name": "Jo", "me": False, "fix": True, "lat": "%.6f" % moving[0], "lon": "%.6f" % moving[1],
         "alt": 22, "spd": 5, "crs": 350, "sats": 8, "batt": 37, "phones": 1, "age": 26000, "rssi": -118, "snr": "-9.5", "hops": 1},
    ]


class H(BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass

    def send(self, code, body, ctype="application/json"):
        data = body.encode() if isinstance(body, str) else body
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def form(self):
        n = int(self.headers.get("Content-Length") or 0)
        return {k: v[0] for k, v in parse_qs(self.rfile.read(n).decode(), keep_blank_values=True).items()}

    def do_GET(self):
        u = urlparse(self.path)
        if u.path in ("/", "/index.html"):
            with open(PAGE, "rb") as f:
                return self.send(200, f.read(), "text/html; charset=utf-8")
        if u.path == "/api/poll":
            q = parse_qs(u.query)
            since = int(q.get("since", ["0"])[0] or 0)
            if int(q.get("boot", ["0"])[0] or 0) != BOOT:
                since = 0
            with lock:
                msgs = [dict(m, age=now_ms() - m["at"]) for m in state["msgs"] if m["rev"] > since]
                me = {"id": ME, "name": state["name"], "ssid": "MeshChat-" + state["name"], "fw": "0.1.0", "gps": True,
                      "fix": True, "sats": 11, "batt": 84, "volts": "3.98", "phones": 2, "radio": True, "air": "1.4",
                      "queue": 0, "rx": 57, "tx": 31, "defPass": state["defPass"], "wifiLocked": state["wifiLocked"],
                      "maxText": 200, "maxNick": 16}
                body = {"boot": BOOT, "rev": state["rev"], "me": me, "msgs": msgs, "nodes": nodes()}
            return self.send(200, json.dumps(body))
        self.send(404, "not found", "text/plain")

    def do_POST(self):
        u = urlparse(self.path)
        f = self.form()
        if u.path == "/api/send":
            text = f.get("text", "").strip()
            if not text:
                return self.send(400, json.dumps({"ok": False, "err": "Message is empty"}))
            with lock:
                m = add_msg(ME, f.get("nick", "Someone"), text, True, 1)
            threading.Timer(1.0, set_status, (m, 2)).start()
            threading.Timer(3.0, set_status, (m, 3)).start()
            return self.send(200, json.dumps({"ok": True, "k": m["k"]}))
        if u.path == "/api/settings":
            reboot = False
            with lock:
                if "name" in f:
                    state["name"] = "".join(c for c in f["name"] if c.isalnum() or c in "-_")[:12] or state["name"]
                    reboot = True
                if "pass" in f:
                    state["defPass"] = False
                if "wifipass" in f:
                    state["wifiLocked"] = bool(f["wifipass"])
                    reboot = True
            return self.send(200, json.dumps({"ok": True, "reboot": reboot, "name": state["name"]}))
        if u.path == "/api/reboot":
            return self.send(200, json.dumps({"ok": True}))
        self.send(404, "not found", "text/plain")


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "8080"))
    print("Preview at http://localhost:%d" % port)
    ThreadingHTTPServer(("0.0.0.0", port), H).serve_forever()
