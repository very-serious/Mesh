#!/usr/bin/env bash
# Builds both board versions and writes single-file "factory" images
# (bootloader + partition table + app, flashed at address 0x0) into
# installer/firmware/, ready for the web installer.
set -euo pipefail
cd "$(dirname "$0")/.."

ESPTOOL="${ESPTOOL:-$HOME/.platformio/packages/tool-esptool/esptool}"
BOOT_APP0="$HOME/.platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin"
VERSION=$(grep -oP '#define FW_VERSION\s+"\K[^"]+' src/config.h)
mkdir -p installer/firmware

for v in v11 v10; do
  pio run -e "tracker_$v"
  B=".pio/build/tracker_$v"
  "$ESPTOOL" --chip esp32s3 merge-bin -o "installer/firmware/meshchat-$v.bin" \
    --flash-mode dio --flash-freq 80m --flash-size 8MB \
    0x0 "$B/bootloader.bin" 0x8000 "$B/partitions.bin" 0xe000 "$BOOT_APP0" 0x10000 "$B/firmware.bin"
done

# keep the manifests' version in step with the firmware
for v in v11 v10; do
  sed -i -E "s/\"version\": \"[^\"]*\"/\"version\": \"$VERSION\"/" "installer/manifest-$v.json"
done
ls -l installer/firmware
echo "Firmware $VERSION ready in installer/"
