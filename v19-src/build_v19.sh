#!/bin/bash
# build_v19.sh -- Hellzgate CYD v19 for both screens (same toolchain, flags, partition scheme and merge map as v18.1).
#   ./build_v19.sh cyd28     -> 2.8" CYD ESP32-2432S028R (ILI9341_2)
#   ./build_v19.sh e32r32p   -> 3.2" ESP32-32E E32R32P (ST7789)
#   ./build_v19.sh           -> both
# Toolchain: arduino-cli, esp32:esp32 2.0.17, TFT_eSPI 2.5.43, esptool 4.5.1 (same as v18.1).
# FQBN esp32:esp32:esp32:FlashSize=4M,PartitionScheme=default (app 0x10000 1.25 MB, SPIFFS 0x290000 = OUI table).
# Merge: 0x1000 bootloader, 0x8000 partitions, 0xe000 boot_app0, 0x10000 app, 0x290000 SPIFFS. No zip is made.
set -eo pipefail
D=$(cd "$(dirname "$0")" && pwd)
S=$D/src/Hellzgate_CYD_Display_v19
B=$D/fw-build
U=$D/upload-v19
[ -n "$SPIFFS" ] || SPIFFS=/workspace/cyd-react/spiffs.bin
[ -n "$ESPTOOL" ] || ESPTOOL="python3 $HOME/.arduino15/packages/esp32/tools/esptool_py/4.5.1/esptool.py"
BOOTAPP0=$HOME/.arduino15/packages/esp32/hardware/esp32/2.0.17/tools/partitions/boot_app0.bin
mkdir -p "$B" "$U"
one() {
  local BOARD=$1 SETUP DEF NAME
  if [ "$BOARD" = cyd28 ]; then SETUP=$S/User_Setup_CYD28.h; DEF="-DHZ_BOARD_CYD28=1"; NAME=Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin
  else SETUP=$S/User_Setup_E32R32P.h; DEF="-DHZ_BOARD_ESP32E_3P2=1"; NAME=Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin; fi
  local FLAGS="$DEF -DUSER_SETUP_LOADED=1 -include $SETUP"
  local W=$B/work_$BOARD
  arduino-cli compile --fqbn esp32:esp32:esp32:FlashSize=4M,PartitionScheme=default --warnings all \
    --build-path "$W" --build-property "compiler.cpp.extra_flags=$FLAGS" --build-property "compiler.c.extra_flags=$FLAGS" "$S" 2>&1 | tee "$B/build_$BOARD.log"
  local I=$W/Hellzgate_CYD_Display_v19.ino
  cp "$I.bin" "$B/app_only_$BOARD.bin"
  $ESPTOOL --chip esp32 merge_bin -o "$B/$NAME" --flash_mode keep --flash_freq keep --flash_size keep \
    0x1000 "$I.bootloader.bin" 0x8000 "$I.partitions.bin" 0xe000 "$BOOTAPP0" 0x10000 "$I.bin" 0x290000 "$SPIFFS" 2>&1 | tee -a "$B/build_$BOARD.log"
  cp "$B/$NAME" "$U/$NAME"
}
if [ -n "$1" ]; then one "$1"; else one cyd28; one e32r32p; fi
cd "$U" && sha256sum *_v19_merged_0x0.bin > SHA256SUMS.txt && cat SHA256SUMS.txt
