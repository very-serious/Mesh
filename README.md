# MeshChat Hotspot2

Firmware for the **Heltec Wireless Tracker** (ESP32-S3 + SX1262 LoRa + UC6580 GNSS + 0.96" TFT).
Each tracker becomes a WiFi hotspot with a captive-portal chat page. Chat messages and live GPS
positions travel between trackers over LoRa (encrypted, relayed up to 3 hops). Phones need no app
and no internet.

**Status: v0.1.0 has not been tested on real hardware yet.** Both board versions compile cleanly, the
web page has been tested in a phone-sized browser against a mock tracker, and the installer page loads
and starts the USB connection in Chrome.

## Try it today (fastest)

The installer works straight from your own computer, because Chrome treats `localhost` as secure:

```
cd installer
python3 -m http.server 8000
```

Open <http://localhost:8000> in **Chrome or Edge**, plug a tracker in by USB-C, press the Install button
for your board version (V1.1 or V1.0, printed on the PCB), and repeat for each tracker.

## Giving the installer to someone else

Web Serial only works on an `https://` page (or localhost), so host the `installer/` folder somewhere
static:

- **GitHub Pages (live):** <https://very-serious.github.io/Mesh/>. Pages publishes this branch as-is, and
  the root `index.html` forwards to `installer/`. Any push to `main` updates the site.
- **Netlify Drop / Cloudflare Pages:** drag the `installer/` folder in.

The page also has a **Meshtastic for V1.0** button (Meshtastic's own flasher doesn't offer V1.0 boards).
That image is Meshtastic 2.8.3.65961e2 built unchanged with its `heltec-wireless-tracker-V1-0` target,
plus Meshtastic's official `mt-esp32s3-ota.bin`. It is GPL-3.0 (`installer/firmware/meshtastic/LICENSE.txt`).

The page explains everything in plain English: cable, aerials, board version, installing, joining the
WiFi, and the Settings tab.

## Building from source

Needs [PlatformIO](https://platformio.org/) (`pip install platformio`).

```
pio run -e tracker_v11 -t upload      # or tracker_v10
pio device monitor                    # serial log at 115200
./scripts/make_release.sh             # rebuild both images into installer/firmware/
python3 tools/mock_server.py          # preview the chat page at http://localhost:8080, no hardware needed
```

`web/index.html` is the chat page. `scripts/embed_page.py` turns it into `src/web_page.h` before every
build, so edit the HTML, not the header.

## Code map

| File | What it does |
|---|---|
| `src/config.h` | Settings you'd tune: radio frequency/SF/power, duty cycle, beacon timing, limits |
| `src/board.h` | Pin map; V1.0 vs V1.1 differences (Vext polarity, backlight pin, GPS enable) |
| `src/mesh.cpp` | SX1262 driver, packet format, AES-CTR, de-dup + flood relay, TX queue, airtime budget, position beacons |
| `src/web.cpp` | WiFi AP, DNS catch-all, captive-portal redirects, JSON API (`/api/poll`, `/api/send`, `/api/settings`, `/api/reboot`) |
| `src/store.cpp` | In-RAM chat history (60 msgs) and node table (16 nodes) with revision numbers for incremental polling |
| `src/settings.cpp` | NVS-stored node name, group passphrase, hotspot password |
| `src/hw.cpp` | Power rails, GNSS (TinyGPS++), battery ADC, LED, USER button |
| `src/display.cpp` | Status screen on the ST7735 TFT |
| `web/index.html` | Chat / Map / Settings page (polls every 2 s, no external resources) |
| `installer/` | ESP Web Tools installer: page, manifests, merged images flashed at 0x0, vendored library |

## Radio and packets

- Default: **869.525 MHz, BW 250 kHz, SF10, CR 4/5, 22 dBm, sync word 0x12.** That sits in the UK/EU
  869.40–869.65 MHz sub-band, which allows 500 mW ERP and a 10 % duty cycle. The firmware tracks airtime
  over a rolling hour and holds its own packets past 100 % of the budget and drops relays past 70 %.
  Outside the UK/EU, change `LORA_FREQ_MHZ` and `LORA_DUTY_CYCLE_PCT` in `config.h`.
- Packet: 10-byte clear header `magic 0xC7 | ver<<4|type | ttl | hopStart | src(4) | id(2)`, then
  AES-128-CTR body (key = SHA-256 of the group passphrase; nonce = src, id, type) starting with the check
  bytes `"mc"`. Types: 1 = chat (`nickLen, nick, text`), 2 = position (`PosPayload` in `mesh.cpp`).
- Relaying: a node repeats each new packet once after 150–1300 ms (strong signal waits longer) and
  cancels if it hears someone else repeat it first. Hearing your own message repeated marks it
  "✓ another tracker got it" in the chat.
- Position beacons: every 20 s when moving 25 m+, every 2 min when still, every 3 min without a fix.
  The USER button sends one immediately.

## First things to check on hardware

1. **Serial log** shows `[lora] up: ...` and `[wifi] hotspot ... up`. A radio init error code points at
   pins or the TCXO voltage.
2. **TFT:** uses Adafruit's `INITR_MINI160x80_PLUGIN` (inverted, BGR, offsets 26/1) to match Heltec's
   driver. If colours are inverted or the image is shifted, adjust in `display.cpp`.
3. **GPS:** `GPS: no data` means no NMEA arriving (check Vext / GPS enable for your board version).
4. **Two trackers side by side:** messages should show "sent", then "✓ another tracker got it".
5. **On battery with no computer attached:** confirm it still responds normally. The firmware logs
   to USB serial, and the USB-CDC behaviour with no host attached hasn't been verified yet.
6. **Listen-before-talk** uses a fixed -100 dBm channel threshold in `mesh.cpp`. If a node never
   sends (queue keeps growing), the local noise floor may be above that.

## Known limits (it's a concept)

- Encryption keeps casual listeners out but isn't audited: no message authentication or replay
  protection. The header (sender ID, packet ID) is in clear.
- Anyone on a tracker's hotspot can open Settings (no admin password).
- Text only, max 200 bytes per message. No delivery receipts beyond the relay echo.
- Map is a "radar" view (distance and bearing), not map tiles, because there's no internet. Each card has an
  "Open in Maps app" link for phones with offline maps.

Third-party: RadioLib (MIT), TinyGPS++ (LGPL-2.1), ArduinoJson (MIT), Adafruit GFX/ST7735 (BSD),
ESP Web Tools (Apache-2.0, vendored in `installer/lib/esp-web-tools/`).
