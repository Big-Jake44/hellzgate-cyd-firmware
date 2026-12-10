#!/bin/bash
# build_v17.sh -- compile v17 for both screens without touching the TFT_eSPI library folder.
#   ./build_v17.sh cyd28     -> 2.8" CYD ESP32-2432S028R (ILI9341_2)
#   ./build_v17.sh e32r32p   -> 3.2" ESP32-32E E32R32P (ST7789)
#   ./build_v17.sh           -> both
set -eo pipefail
D=$(cd "$(dirname "$0")" && pwd)
S=$D/Hellzgate_CYD_Display_leprechaun_v17
B=$D/build-v17
mkdir -p "$B"
one() {
  local BOARD=$1 SETUP DEF
  if [ "$BOARD" = cyd28 ]; then SETUP=$S/User_Setup_CYD28.h; DEF="-DHZ_BOARD_CYD28=1"
  else SETUP=$S/User_Setup_E32R32P.h; DEF="-DHZ_BOARD_ESP32E_3P2=1"; fi
  local FLAGS="$DEF -DUSER_SETUP_LOADED=1 -include $SETUP"
  arduino-cli compile --fqbn esp32:esp32:esp32:FlashSize=4M,PartitionScheme=default --warnings all \
    --build-path "$B/work_$BOARD" --build-property "compiler.cpp.extra_flags=$FLAGS" --build-property "compiler.c.extra_flags=$FLAGS" "$S" 2>&1 | tee "$B/build_$BOARD.log"
}
if [ -n "$1" ]; then one "$1"; else one cyd28; one e32r32p; fi
