// AUTO-GENERATED from web/index.html by scripts/embed_page.py - edit that file instead.
#pragma once
#include <Arduino.h>

static const char INDEX_HTML[] PROGMEM = R"MESHHTML(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#18212a">
<title>MeshChat</title>
<style>
:root{--bg:#0e1318;--panel:#18212a;--panel2:#222d38;--line:#2c3a48;--txt:#e8eef3;--dim:#8d9daa;--acc:#36b3a3;--acc2:#1d6a61;--warn:#e9b949;--bad:#e5645b}
*{box-sizing:border-box}
[hidden]{display:none!important}
html,body{margin:0;height:100%;background:var(--bg);color:var(--txt);font:16px/1.4 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;-webkit-text-size-adjust:100%}
body{display:flex;flex-direction:column;height:100vh;height:100dvh}
header{padding:10px 14px 8px;background:var(--panel)}
.top{display:flex;justify-content:space-between;align-items:center;gap:8px}
.top b{font-size:18px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.chips{display:flex;gap:6px;flex-wrap:wrap;margin-top:6px}
.chip{font-size:12px;padding:3px 9px;border-radius:99px;background:var(--panel2);color:var(--dim);white-space:nowrap}
.chip.ok{color:#9be3d8}.chip.warn{color:var(--warn)}.chip.bad{color:#ff9a92}
nav{display:flex;background:var(--panel);border-bottom:1px solid var(--line)}
nav button{flex:1;background:none;border:0;color:var(--dim);font:inherit;padding:10px 0 8px;border-bottom:3px solid transparent}
nav button.on{color:var(--txt);border-color:var(--acc)}
main{flex:1;min-height:0;position:relative}
section{position:absolute;inset:0;overflow:auto;padding:12px;-webkit-overflow-scrolling:touch}
#tChat{display:flex;flex-direction:column;padding:0;overflow:hidden}
#msgs{flex:1;overflow:auto;padding:12px;display:flex;flex-direction:column;gap:8px}
.empty{color:var(--dim);text-align:center;margin:auto;max-width:290px}
.m{max-width:84%;padding:7px 11px 5px;border-radius:16px;background:var(--panel2);align-self:flex-start;overflow-wrap:anywhere;white-space:pre-wrap}
.m.mine{align-self:flex-end;background:var(--acc2)}
.m .who{font-size:12px;color:#9be3d8;font-weight:600;white-space:normal}
.m.mine .who{display:none}
.m .meta{font-size:11px;color:var(--dim);margin-top:2px;text-align:right;white-space:normal}
.m.mine .meta{color:#bfe3de}
.m.failed{outline:1px solid var(--bad)}
#cnt{font-size:11px;color:var(--dim);padding:0 18px;background:var(--panel);text-align:right;min-height:0}
form#f{display:flex;gap:8px;padding:8px 10px calc(8px + env(safe-area-inset-bottom));background:var(--panel)}
#txt{flex:1;min-width:0;font:inherit;padding:10px 14px;border-radius:22px;border:1px solid var(--line);background:var(--bg);color:var(--txt)}
button.p{background:var(--acc);color:#04211d;border:0;border-radius:22px;padding:10px 18px;font:inherit;font-weight:600}
button.p:disabled{opacity:.45}
button.q{background:var(--panel2);color:var(--txt)}
canvas{width:100%;display:block;background:var(--panel);border-radius:14px}
.card{background:var(--panel);border-radius:14px;padding:12px 14px;margin-top:12px}
.card:first-child{margin-top:0}
.card h3{margin:0 0 2px;font-size:16px;display:flex;justify-content:space-between;gap:8px}
.card h3 span{font-weight:400;font-size:13px;color:var(--dim)}
.card .d{font-size:15px}.card .s{font-size:13px;color:var(--dim);margin-top:3px}
.card a{color:var(--acc);font-size:15px;display:inline-block;margin-top:8px;text-decoration:none;font-weight:600}
.dot{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:6px;vertical-align:0}
label{display:block;font-size:14px;color:var(--dim);margin:14px 0 4px}
input.f{width:100%;font:inherit;padding:10px 12px;border-radius:10px;border:1px solid var(--line);background:var(--bg);color:var(--txt)}
label.cb{display:flex;gap:8px;align-items:center;color:var(--txt);margin-top:10px}
.row{display:flex;gap:8px;margin-top:12px;flex-wrap:wrap}
.note{font-size:13px;color:var(--dim);margin:6px 0 0}
.warnbox{background:#3a3014;color:#f3d98a;border-radius:10px;padding:10px 12px;font-size:14px;margin-top:10px}
.okbox{background:#123832;color:#b9eee5;border-radius:10px;padding:10px 12px;font-size:14px;margin-top:10px}
#banner{position:fixed;left:10px;right:10px;top:10px;background:#7d2b26;color:#fff;padding:10px 12px;border-radius:12px;font-size:14px;z-index:5;box-shadow:0 4px 18px rgba(0,0,0,.4)}
#toast{position:fixed;left:50%;bottom:84px;transform:translateX(-50%);background:#33414f;color:#fff;padding:9px 14px;border-radius:12px;font-size:14px;z-index:6;max-width:90%;text-align:center}
#ov{position:fixed;inset:0;background:rgba(0,0,0,.72);display:flex;align-items:center;justify-content:center;z-index:9;padding:20px}
#ov .box{background:var(--panel);border-radius:18px;padding:20px;width:100%;max-width:360px}
#ov b{font-size:19px}
table.st{width:100%;font-size:14px;color:var(--dim);border-collapse:collapse;margin-top:6px}
table.st td{padding:4px 0;border-bottom:1px solid var(--line)}
table.st td:last-child{text-align:right;color:var(--txt)}
</style>
</head>
<body>
<header>
  <div class="top"><b id="hName">MeshChat</b><span class="chip" id="hPhones">connecting…</span></div>
  <div class="chips"><span class="chip" id="cGps">GPS</span><span class="chip" id="cMesh">LoRa</span><span class="chip" id="cBatt"></span></div>
</header>
<nav>
  <button data-t="tChat" class="on">Chat</button>
  <button data-t="tMap">Map</button>
  <button data-t="tSet">Settings</button>
</nav>
<main>
  <section id="tChat">
    <div id="msgs"><div class="empty" id="empty">No messages yet.<br><br>Say hello! Anyone connected to any of the trackers will see it.</div></div>
    <div id="cnt"></div>
    <form id="f" autocomplete="off">
      <input id="txt" placeholder="Message everyone" enterkeyhint="send" autocomplete="off">
      <button class="p" id="send">Send</button>
    </form>
  </section>

  <section id="tMap" hidden>
    <canvas id="radar" aria-label="Map of trackers"></canvas>
    <div id="nodeList"></div>
    <p class="note">The map shows where each tracker is compared to the one you're connected to. North is up. Positions update every 20 seconds to 2 minutes.</p>
  </section>

  <section id="tSet" hidden>
    <div class="card">
      <h3>You</h3>
      <label for="sNick">Your name in the chat</label>
      <input class="f" id="sNick" maxlength="16" autocomplete="off">
      <div class="row"><button class="p" id="saveNick">Save my name</button></div>
    </div>

    <div class="card">
      <h3>This tracker</h3>
      <label for="sName">Tracker name</label>
      <input class="f" id="sName" maxlength="12" autocomplete="off">
      <p class="note">Letters, numbers and dashes, up to 12. The WiFi name changes to match after a restart.</p>

      <label for="sPass">Group password</label>
      <input class="f" id="sPass" type="password" placeholder="Leave blank to keep the current one" autocomplete="off">
      <p class="note">Every tracker in your group needs exactly the same group password, or they can't understand each other. It scrambles messages so other people's radios can't read them.</p>
      <div id="defPass" class="warnbox" hidden>This tracker still uses the factory group password. That's fine for trying it out. For privacy, set your own on every tracker.</div>

      <label for="sWifi">Hotspot WiFi password</label>
      <input class="f" id="sWifi" type="password" placeholder="Leave blank to keep the current one" autocomplete="off">
      <label class="cb"><input type="checkbox" id="sOpen"> No password (anyone nearby can join)</label>
      <p class="note">At least 8 characters. Takes effect after a restart.</p>

      <div class="row"><button class="p" id="saveTr">Save tracker settings</button></div>
      <div id="trMsg" hidden></div>
    </div>

    <div class="card">
      <h3>Status</h3>
      <table class="st" id="stat"></table>
      <div class="row"><button class="p q" id="reboot">Restart tracker</button></div>
    </div>
  </section>
</main>

<div id="banner" hidden></div>
<div id="toast" hidden></div>
<div id="ov" hidden>
  <div class="box">
    <b>Hi! What should people call you?</b>
    <p class="note">This is shown next to your messages.</p>
    <input class="f" id="nickIn" maxlength="16" placeholder="Your name" autocomplete="off" style="margin-top:12px">
    <div class="row"><button class="p" id="nickOk">Start chatting</button></div>
  </div>
</div>

<script>
(function () {
  "use strict";
  var $ = function (id) { return document.getElementById(id); };
  var S = { boot: -1, rev: 0, msgs: new Map(), nodes: [], me: null, mine: new Set(), nick: "", fails: 0, fast: 0 };
  var mem = {};
  var store = {
    get: function (k) { try { var v = localStorage.getItem(k); return v === null ? (mem[k] || null) : v; } catch (e) { return mem[k] || null; } },
    set: function (k, v) { mem[k] = v; try { localStorage.setItem(k, v); } catch (e) {} }
  };
  var enc = new TextEncoder();
  var bytes = function (s) { return enc.encode(s).length; };
  var maxText = 200, maxNick = 16;

  S.nick = store.get("nick") || "";
  try { S.mine = new Set(JSON.parse(store.get("mine") || "[]")); } catch (e) {}

  function el(tag, cls, txt) {
    var e = document.createElement(tag);
    if (cls) e.className = cls;
    if (txt != null) e.textContent = txt;
    return e;
  }

  // ---------- small UI helpers ----------
  var toastT;
  function toast(msg) {
    var t = $("toast"); t.textContent = msg; t.hidden = false;
    clearTimeout(toastT); toastT = setTimeout(function () { t.hidden = true; }, 3500);
  }
  function banner(msg) { var b = $("banner"); b.textContent = msg; b.hidden = !msg; }
  function pad2(n) { return (n < 10 ? "0" : "") + n; }
  function fmtTime(t) { var d = new Date(t); return pad2(d.getHours()) + ":" + pad2(d.getMinutes()); }
  function fmtAge(ms) {
    var s = Math.round(ms / 1000);
    if (s < 10) return "just now";
    if (s < 60) return s + " s ago";
    var m = Math.round(s / 60);
    if (m < 60) return m + " min ago";
    return Math.round(m / 60) + " h ago";
  }
  function fmtDist(m) {
    if (m < 1000) return Math.round(m) + " m";
    return (m / 1000).toFixed(m < 10000 ? 1 : 0) + " km";
  }
  var COMPASS = ["N", "NE", "E", "SE", "S", "SW", "W", "NW"];
  function compass(b) { return COMPASS[Math.round(b / 45) % 8]; }
  var COLORS = ["#36b3a3", "#e9b949", "#e5645b", "#b48ef0", "#5cc96b", "#f08ec0", "#6fb7ff"];
  function colorFor(id) { return COLORS[parseInt(id.slice(-2), 16) % COLORS.length]; }

  function rad(d) { return d * Math.PI / 180; }
  function dist(a, b) {
    var R = 6371000, dLat = rad(b.lat - a.lat), dLon = rad(b.lon - a.lon);
    var x = Math.sin(dLat / 2) * Math.sin(dLat / 2) + Math.cos(rad(a.lat)) * Math.cos(rad(b.lat)) * Math.sin(dLon / 2) * Math.sin(dLon / 2);
    return 2 * R * Math.asin(Math.sqrt(x));
  }
  function bearing(a, b) {
    var y = Math.sin(rad(b.lon - a.lon)) * Math.cos(rad(b.lat));
    var x = Math.cos(rad(a.lat)) * Math.sin(rad(b.lat)) - Math.sin(rad(a.lat)) * Math.cos(rad(b.lat)) * Math.cos(rad(b.lon - a.lon));
    return (Math.atan2(y, x) * 180 / Math.PI + 360) % 360;
  }
  function nodeName(id) {
    for (var i = 0; i < S.nodes.length; i++) if (S.nodes[i].id === id && S.nodes[i].name) return S.nodes[i].name;
    return "tracker " + id.slice(-4);
  }
  function mapsLink(n) {
    var q = n.lat + "," + n.lon, label = encodeURIComponent(n.name || "Tracker"), ua = navigator.userAgent;
    if (/iPhone|iPad|iPod/.test(ua) || (/Macintosh/.test(ua) && "ontouchend" in document)) return "https://maps.apple.com/?ll=" + q + "&q=" + label;
    if (/Android/.test(ua)) return "geo:" + q + "?q=" + q + "(" + label + ")";
    return "https://www.openstreetmap.org/?mlat=" + n.lat + "&mlon=" + n.lon + "#map=16/" + n.lat + "/" + n.lon;
  }

  // ---------- tabs ----------
  var tabs = document.querySelectorAll("nav button");
  Array.prototype.forEach.call(tabs, function (b) {
    b.addEventListener("click", function () {
      Array.prototype.forEach.call(tabs, function (x) { x.classList.toggle("on", x === b); });
      Array.prototype.forEach.call(document.querySelectorAll("main section"), function (s) { s.hidden = s.id !== b.dataset.t; });
      if (b.dataset.t === "tMap") drawMap();
      if (b.dataset.t === "tChat") scrollEnd();
      if (b.dataset.t === "tSet") fillSettings(true);
    });
  });

  // ---------- chat ----------
  var STATUS = ["", "waiting to send…", "sent", "✓ another tracker got it", "not sent, please try again"];
  function scrollEnd() { var b = $("msgs"); b.scrollTop = b.scrollHeight; }

  function renderMsgs(newOnes) {
    var box = $("msgs");
    var atEnd = box.scrollHeight - box.scrollTop - box.clientHeight < 80;
    newOnes.sort(function (a, b) { return a.n - b.n; });
    newOnes.forEach(function (m) {
      m.el = el("div", "m");
      m.el.appendChild(el("div", "who"));
      m.el.appendChild(el("div", "body"));
      m.el.appendChild(el("div", "meta"));
      box.appendChild(m.el);
    });
    S.msgs.forEach(function (m) {
      var mine = S.mine.has(m.k);
      m.el.classList.toggle("mine", mine);
      m.el.classList.toggle("failed", m.loc && m.st === 4);
      var via = m.loc ? "" : nodeName(m.src);
      m.el.children[0].textContent = m.nick + (via && via !== m.nick ? " · via " + via : "");
      m.el.children[1].textContent = m.text;
      var meta = fmtTime(m.t);
      if (m.loc && m.st) meta += " · " + STATUS[m.st];
      m.el.children[2].textContent = meta;
    });
    // keep the page light: drop the oldest beyond 200
    if (S.msgs.size > 200) {
      var sorted = Array.from(S.msgs.values()).sort(function (a, b) { return a.n - b.n; });
      sorted.slice(0, S.msgs.size - 200).forEach(function (m) { m.el.remove(); S.msgs.delete(m.k); });
    }
    $("empty").hidden = S.msgs.size > 0;
    if (newOnes.length && (atEnd || newOnes.some(function (m) { return S.mine.has(m.k); }))) scrollEnd();
  }

  function updCnt() {
    var n = bytes($("txt").value);
    $("cnt").textContent = n > maxText - 40 ? (n > maxText ? "Too long by " + (n - maxText) : (maxText - n) + " characters left") : "";
    $("send").disabled = n > maxText;
  }
  $("txt").addEventListener("input", updCnt);

  $("f").addEventListener("submit", function (e) {
    e.preventDefault();
    var t = $("txt").value.trim();
    if (!t) return;
    if (!S.nick) { openNick(); return; }
    if (bytes(t) > maxText) { toast("That message is too long"); return; }
    $("send").disabled = true;
    fetch("/api/send", { method: "POST", body: new URLSearchParams({ nick: S.nick, text: t }) })
      .then(function (r) { return r.json(); })
      .then(function (j) {
        if (j.ok) {
          S.mine.add(j.k);
          var arr = Array.from(S.mine).slice(-300);
          store.set("mine", JSON.stringify(arr));
          $("txt").value = "";
          updCnt();
          S.fast = 8;
          pollNow();
        } else toast(j.err || "Couldn't send that");
      })
      .catch(function () { toast("Couldn't reach the tracker"); })
      .then(function () { $("send").disabled = false; $("txt").focus(); });
  });

  // ---------- nickname ----------
  function openNick() { $("ov").hidden = false; $("nickIn").value = S.nick; setTimeout(function () { $("nickIn").focus(); }, 50); }
  function saveNick(v) {
    v = (v || "").trim();
    if (!v) { toast("Please type a name"); return false; }
    if (bytes(v) > maxNick) { toast("That name is a bit long"); return false; }
    S.nick = v; store.set("nick", v); $("sNick").value = v;
    return true;
  }
  $("nickOk").addEventListener("click", function () { if (saveNick($("nickIn").value)) { $("ov").hidden = true; $("txt").focus(); } });
  $("nickIn").addEventListener("keydown", function (e) { if (e.key === "Enter") $("nickOk").click(); });
  $("saveNick").addEventListener("click", function () { if (saveNick($("sNick").value)) toast("Saved"); });

  // ---------- header ----------
  function renderHeader() {
    var me = S.me;
    $("hName").textContent = me.name;
    $("hPhones").textContent = me.phones + (me.phones === 1 ? " phone connected" : " phones connected");
    var g = $("cGps");
    if (!me.gps) { g.textContent = "GPS not responding"; g.className = "chip bad"; }
    else if (me.fix) { g.textContent = "GPS ✓ " + me.sats + " satellites"; g.className = "chip ok"; }
    else { g.textContent = "GPS searching…"; g.className = "chip warn"; }
    var others = S.nodes.filter(function (n) { return !n.me && n.age < 15 * 60000; }).length;
    var c = $("cMesh");
    if (!me.radio) { c.textContent = "LoRa radio error"; c.className = "chip bad"; }
    else { c.textContent = others + (others === 1 ? " other tracker" : " other trackers"); c.className = "chip " + (others ? "ok" : "warn"); }
    $("cBatt").textContent = me.batt === 255 ? "USB power" : "Battery " + me.batt + "%";
    $("cBatt").className = "chip" + (me.batt !== 255 && me.batt < 20 ? " warn" : "");
  }

  // ---------- map ----------
  function drawMap() {
    var cv = $("radar");
    if ($("tMap").hidden || !cv.clientWidth) return;
    var w = cv.clientWidth, h = Math.round(Math.min(w, Math.max(260, window.innerHeight * 0.5)));
    var dpr = window.devicePixelRatio || 1;
    cv.style.height = h + "px"; cv.width = w * dpr; cv.height = h * dpr;
    var c = cv.getContext("2d");
    c.setTransform(dpr, 0, 0, dpr, 0, 0);
    c.clearRect(0, 0, w, h);
    var cx = w / 2, cy = h / 2;

    var me = S.nodes.filter(function (n) { return n.me; })[0];
    var fixed = S.nodes.filter(function (n) { return n.fix; });
    var center = me && me.fix ? me : fixed[0];
    if (!center) {
      c.fillStyle = "#8d9daa"; c.textAlign = "center";
      c.font = "600 16px sans-serif"; c.fillText("Waiting for a GPS fix…", cx, cy - 8);
      c.font = "13px sans-serif"; c.fillText("Works best outside with a clear view of the sky.", cx, cy + 16);
      c.fillText("The first fix can take a few minutes.", cx, cy + 34);
      renderNodeList(null);
      return;
    }
    var pts = fixed.map(function (n) { return { n: n, d: n === center ? 0 : dist(center, n), b: n === center ? 0 : bearing(center, n) }; });
    var maxD = Math.max.apply(null, pts.map(function (p) { return p.d; }).concat([30]));
    var steps = [10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000];
    var step = steps.filter(function (s) { return maxD / s <= 3; })[0] || 500000;
    var rings = Math.max(1, Math.ceil(maxD / step));
    var R = Math.min(w, h) / 2 - 30, scale = R / (rings * step);

    c.strokeStyle = "#2c3a48"; c.lineWidth = 1;
    c.beginPath(); c.moveTo(cx, cy - R - 8); c.lineTo(cx, cy + R + 8); c.moveTo(cx - R - 8, cy); c.lineTo(cx + R + 8, cy); c.stroke();
    c.fillStyle = "#6f8090"; c.font = "11px sans-serif"; c.textAlign = "left";
    for (var i = 1; i <= rings; i++) {
      var rr = i * step * scale;
      c.beginPath(); c.arc(cx, cy, rr, 0, Math.PI * 2); c.stroke();
      c.fillText(fmtDist(i * step), cx + rr * 0.71 + 3, cy - rr * 0.71 - 3);   // label on the NE diagonal
    }
    c.fillStyle = "#e8eef3"; c.font = "bold 13px sans-serif"; c.textAlign = "center";
    c.fillText("N", cx, cy - R - 13);

    pts.sort(function (a, b) { return (a.n === center) - (b.n === center); });
    pts.forEach(function (p) {
      var a = rad(p.b), x = cx + Math.sin(a) * p.d * scale, y = cy - Math.cos(a) * p.d * scale;
      var stale = !p.n.me && p.n.age > 10 * 60000;
      var col = p.n.me ? "#6fb7ff" : stale ? "#6f8090" : colorFor(p.n.id);
      if (p.n.spd > 2) {   // heading arrow when moving
        var ca = rad(p.n.crs);
        c.strokeStyle = col; c.lineWidth = 2;
        c.beginPath(); c.moveTo(x, y); c.lineTo(x + Math.sin(ca) * 20, y - Math.cos(ca) * 20); c.stroke();
      }
      c.fillStyle = col;
      c.beginPath(); c.arc(x, y, p.n.me ? 8 : 7, 0, Math.PI * 2); c.fill();
      c.lineWidth = 2; c.strokeStyle = "#0e1318"; c.stroke();
      var label = (p.n.me ? "You · " : "") + (p.n.name || p.n.id.slice(-4));
      if (p.n !== center) label += " · " + fmtDist(p.d);
      c.font = "600 12px sans-serif"; c.textAlign = x > w * 0.7 ? "right" : x < w * 0.3 ? "left" : "center";
      c.fillStyle = "#0e1318"; c.fillText(label, x + 1, y + 23);
      c.fillStyle = stale ? "#8d9daa" : "#e8eef3"; c.fillText(label, x, y + 22);
    });
    renderNodeList(center);
  }

  function renderNodeList(center) {
    var box = $("nodeList");
    box.textContent = "";
    var list = S.nodes.slice().sort(function (a, b) { return (b.me - a.me) || (a.age - b.age); });
    if (list.length < 2) {
      var hint = el("div", "card");
      hint.appendChild(el("div", "s", "No other trackers heard yet. Switch the others on. Each one sends its position when it starts up and then every couple of minutes."));
      box.appendChild(hint);
    }
    list.forEach(function (n) {
      var card = el("div", "card");
      var h = el("h3");
      var nm = el("div");
      var dot = el("span", "dot"); dot.style.background = n.me ? "#6fb7ff" : colorFor(n.id);
      nm.appendChild(dot); nm.appendChild(document.createTextNode((n.name || "tracker " + n.id.slice(-4)) + (n.me ? " (connected)" : "")));
      h.appendChild(nm);
      h.appendChild(el("span", null, n.batt === 255 ? "USB" : "🔋 " + n.batt + "%"));
      card.appendChild(h);

      var d;
      if (!n.fix) d = "No GPS fix yet";
      else if (center && n !== center) {
        var bb = bearing(center, n);
        d = fmtDist(dist(center, n)) + " " + compass(bb) + " (" + Math.round(bb) + "°)";
      } else d = "Centre of the map";
      if (n.fix && n.spd > 2) d += " · moving " + n.spd + " km/h";
      card.appendChild(el("div", "d", d));

      var s = [];
      if (!n.me) {
        s.push("heard " + fmtAge(n.age));
        s.push(n.hops ? "via " + n.hops + (n.hops === 1 ? " relay" : " relays") : "direct, signal " + n.rssi + " dBm");
      }
      s.push(n.phones + (n.phones === 1 ? " phone" : " phones"));
      s.push(n.sats + " satellites");
      card.appendChild(el("div", "s", s.join(" · ")));
      if (n.fix) {
        card.appendChild(el("div", "s", n.lat + ", " + n.lon + (n.alt ? " · " + n.alt + " m altitude" : "")));
        var a = el("a", null, "Open in Maps app ›"); a.href = mapsLink(n); a.target = "_blank"; a.rel = "noopener";
        card.appendChild(a);
      }
      box.appendChild(card);
    });
  }
  window.addEventListener("resize", drawMap);

  // ---------- settings ----------
  var nameDirty = false;
  $("sName").addEventListener("input", function () { nameDirty = true; });
  function fillSettings(force) {
    if (!S.me) return;
    if ((force || !nameDirty) && document.activeElement !== $("sName")) { $("sName").value = S.me.name; nameDirty = false; }
    $("sNick").value = $("sNick").value || S.nick;
    $("defPass").hidden = !S.me.defPass;
    if (force) $("sOpen").checked = !S.me.wifiLocked;
  }
  function renderStatus() {
    var me = S.me, t = $("stat");
    var rows = [
      ["WiFi name", me.ssid],
      ["Tracker ID", me.id],
      ["Battery", me.batt === 255 ? "USB power" : me.batt + "% (" + me.volts + " V)"],
      ["Phones connected", me.phones],
      ["LoRa messages heard / sent", me.rx + " / " + me.tx],
      ["Airtime used (of legal limit)", me.air + "%"],
      ["Waiting to send", me.queue],
      ["Firmware", me.fw]
    ];
    t.textContent = "";
    rows.forEach(function (r) { var tr = el("tr"); tr.appendChild(el("td", null, r[0])); tr.appendChild(el("td", null, String(r[1]))); t.appendChild(tr); });
  }
  function showTrMsg(text, ok) { var m = $("trMsg"); m.className = ok ? "okbox" : "warnbox"; m.textContent = text; m.hidden = false; }

  $("saveTr").addEventListener("click", function () {
    var p = new URLSearchParams();
    var name = $("sName").value.trim();
    if (S.me && name && name !== S.me.name) p.append("name", name);
    var pass = $("sPass").value;
    if (pass) p.append("pass", pass);
    var wifi = $("sWifi").value;
    if ($("sOpen").checked) { if (S.me && S.me.wifiLocked) p.append("wifipass", ""); }
    else if (wifi) p.append("wifipass", wifi);
    else if (S.me && !S.me.wifiLocked) { showTrMsg("Type a WiFi password (8+ characters), or tick 'No password'.", false); return; }
    if (!p.toString()) { showTrMsg("Nothing changed.", true); return; }
    fetch("/api/settings", { method: "POST", body: p })
      .then(function (r) { return r.json(); })
      .then(function (j) {
        if (!j.ok) { showTrMsg(j.err || "Couldn't save", false); return; }
        $("sPass").value = ""; $("sWifi").value = ""; nameDirty = false;
        showTrMsg(j.reboot ? "Saved. Press 'Restart tracker' below to apply the new WiFi name or password. You'll need to reconnect to the WiFi afterwards." : "Saved.", true);
        pollNow();
      })
      .catch(function () { showTrMsg("Couldn't reach the tracker", false); });
  });

  $("reboot").addEventListener("click", function () {
    fetch("/api/reboot", { method: "POST" }).catch(function () {});
    banner("Restarting… In about 20 seconds, reconnect to the tracker's WiFi and reopen this page.");
    S.restarting = true;
  });

  // ---------- polling ----------
  var timer = null, busy = false;
  function schedule(ms) { clearTimeout(timer); timer = setTimeout(poll, ms); }
  function pollNow() { schedule(0); }

  function poll() {
    if (busy) return;
    busy = true;
    var delay = 2000;
    var ctl = window.AbortController ? new AbortController() : null;
    var to = setTimeout(function () { if (ctl) ctl.abort(); }, 5000);
    fetch("/api/poll?since=" + S.rev + "&boot=" + S.boot, { cache: "no-store", signal: ctl ? ctl.signal : undefined })
      .then(function (r) { if (!r.ok) throw new Error(r.status); return r.json(); })
      .then(function (j) {
        if (j.boot !== S.boot) {   // first load, or the tracker restarted
          S.boot = j.boot;
          S.msgs.forEach(function (m) { m.el.remove(); });
          S.msgs.clear();
        }
        S.rev = j.rev; S.me = j.me; S.nodes = j.nodes;
        maxText = j.me.maxText || maxText; maxNick = j.me.maxNick || maxNick;
        var now = Date.now(), fresh = [];
        j.msgs.forEach(function (m) {
          var old = S.msgs.get(m.k);
          if (old) { old.st = m.st; }
          else { m.t = now - m.age; S.msgs.set(m.k, m); fresh.push(m); }
        });
        renderMsgs(fresh);
        renderHeader();
        drawMap();
        fillSettings(false);
        renderStatus();
        S.fails = 0; S.restarting = false; banner("");
        if (S.fast > 0) { S.fast--; delay = 700; }
      })
      .catch(function () {
        S.fails++;
        if (S.fails >= 2 && !S.restarting)
          banner("Can't reach the tracker. Check your phone is still connected to its WiFi" + (S.me ? " (" + S.me.ssid + ")." : "."));
        delay = 3000;
      })
      .then(function () { clearTimeout(to); busy = false; schedule(delay); });
  }

  $("sNick").value = S.nick;
  if (!S.nick) openNick();
  poll();
})();
</script>
</body>
</html>
)MESHHTML";
