# Turns web/index.html into src/web_page.h so the page is built into the firmware.
# Runs automatically before every PlatformIO build; can also be run by hand:
#   python3 scripts/embed_page.py
import os

try:
    Import("env")  # noqa: F821  (provided by PlatformIO)
    ROOT = env["PROJECT_DIR"]  # noqa: F821
except NameError:
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

src = os.path.join(ROOT, "web", "index.html")
dst = os.path.join(ROOT, "src", "web_page.h")

with open(src, "r", encoding="utf-8") as f:
    html = f.read()

DELIM = "MESHHTML"
if ")" + DELIM + '"' in html:
    raise SystemExit("index.html contains the raw-string delimiter, pick another")

out = (
    "// AUTO-GENERATED from web/index.html by scripts/embed_page.py - edit that file instead.\n"
    "#pragma once\n#include <Arduino.h>\n\n"
    'static const char INDEX_HTML[] PROGMEM = R"' + DELIM + "(" + html + ")" + DELIM + '";\n'
)

old = None
if os.path.exists(dst):
    with open(dst, "r", encoding="utf-8") as f:
        old = f.read()
if old != out:
    with open(dst, "w", encoding="utf-8") as f:
        f.write(out)
    print("embed_page: updated src/web_page.h (%d bytes of HTML)" % len(html.encode("utf-8")))
