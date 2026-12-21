#!/bin/bash
# Builds and runs the host render test, then compares against the v10 mockup natives (compare.py).
set -eo pipefail
D=$(cd "$(dirname "$0")" && pwd)
INO=$D/../src/Hellzgate_CYD_Display_v19_1/Hellzgate_CYD_Display_v19_1.ino
python3 - "$INO" "$D/ino_defs.h" <<'PY'
import sys, re
t = open(sys.argv[1]).read()
def grab(a, b):
    i = t.index(a); j = t.index(b, i) + len(b); return t[i:j]
parts = [
  grab('uint16_t COL_BG = 0x0000;', 'uint16_t COL_FG = 0x3FE2;'),
  grab('struct NeonChoice {', 'int colorIndex = 0;'),
  grab('enum { CHAR_PUNK = 0', '};'),
  grab('int charIndex = CHAR_PUNK;', '\n'),
  grab('const HzSprite* charSprite(int c) {', '\n}'),
  grab('uint16_t lepHzColor = 0xFFFF;', '\n'),
  grab('uint8_t eyeRGB[3]', '\n'),
  grab('uint8_t eyeHiRGB[3]', '\n'),
  grab('const uint16_t COL_SILVER = 0xB5B7;', '\n'),
]
open(sys.argv[2], 'w').write('// extracted from the .ino by run.sh\n' + '\n'.join(parts) + '\n')
PY
mkdir -p "$D/out"
g++ -std=c++17 -O2 -Wall -Wno-unused-function -Wno-unused-variable -I"$D" -o "$D/v19_host" "$D/host_main.cpp"
"$D/v19_host" "$D/out"
python3 "$D/compare.py" || true   # v19.1: informational only
