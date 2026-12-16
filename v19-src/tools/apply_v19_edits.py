import re, sys
P = '/workspace/cyd-v19/src/Hellzgate_CYD_Display_v19/Hellzgate_CYD_Display_v19.ino'
src = open('/workspace/cyd-v18_1/src/Hellzgate_CYD_Display_leprechaun_v18_1/Hellzgate_CYD_Display_leprechaun_v18_1.ino').read()
t = src
def rep(old, new, count=1):
    global t
    n = t.count(old)
    assert n == count, (n, old[:80])
    t = t.replace(old, new)
def cut(start, end, new, incl_end=True):
    """replace text from start marker to end marker (end included)"""
    global t
    a = t.index(start); b = t.index(end, a)
    if incl_end: b += len(end)
    assert t.count(start) == 1, start[:60]
    t = t[:a] + new + t[b:]

HDR = '''// ============================================================================
// Hellzgate_CYD_Display_v19.ino  v19  --  BUILD FOR HARDWARE TEST, NOT TESTED ON HARDWARE
// v19 changes (from v18.1, Dec 16 2026; spec = V19_NOTES.md "v19 Plans" + the v10 mockup in /workspace/cyd-v19/renders):
//   * Status screen drawing moved to v19_draw.h (also compiled by the host render test /workspace/cyd-v19/hosttest).
//     Every text line is a "slot" with inline colors: labels COL_SILVER, values/content (title too) COL_FG, REC always
//     Neon Green. Each changed slot is recomposed in one pass (background + character + divider + 1 px black text
//     outline + text) and pushed row by row: no clear, no flash; the v18.1 320x16 row sprite is gone (10 KB RAM back).
//   * No speech bubble for any character (the Deep Sleep "To wake, tap 3 times" notice still uses the bubble box).
//   * Bold "HELLZGATE C5" title (font 2 drawn with a 1 px horizontal double strike).
//   * Background: same v18 circuit-board pixels, palette x0.55 plus a subtle per-theme tint (v19_bg_pal.h, generated
//     from the mockup math by tools/gen_v19_bg_pal.py), circularly shifted so the Hellzgate C5 art is clear of the
//     character: landscape +150 px right, portrait +98 px right / 137 px up.
//   * Labels ALL CAPS, full words, silver: UPTIME, AP, FAN, MODE, RUN, RUNTIME, ROWS, GPS, SATELLITES, SD, SAVED, ERROR,
//     TOTAL SEEN, UNIQUE, IDENTIFIABLE, BLE, CLIENTS, 2.4G, 5G, ID, STATE, RECORDS, LOST, NODES UP, SOURCE.
//     Landscape RUN row is one line; portrait splits it into "RUN <name> REC" and "RUNTIME <t> ROWS <n>".
//   * Character bottom-left at native 1:1 in both orientations (portrait no longer 2/3 scale); the leprechaun is
//     pinned there too (no drag in v19). Node table (ID / STATE / RECORDS / LOST, up to 9 rows) on the right,
//     NODES UP + SOURCE just under it. The empty landscape second-column heading is gone.
//   * Per-character default theme: Punk Neon Pink, Leprechaun Neon Green, Evil Leprechaun HZ Red, Night Raven Neon
//     Purple. Picking a character applies (and saves) its theme; Colors still overrides it afterwards (saved, kept
//     across reboots until another character is picked). First boot of v19 applies the saved character's default
//     once (NVS "v19th"). Refresh = Punk + Neon Pink.
//   * Mood label (PHONE / LAPTOP / SPAM / ...) right-aligned under the footer (landscape y 188, portrait y 225).
'''
assert t.startswith('// ============================================================================\n// Hellzgate_CYD_Display.ino  v18.1')
t = HDR + t[len('// ============================================================================\n'):]
rep('#define HZ_FW_VERSION "v18.1"', '#define HZ_FW_VERSION "v19"')

# background functions -> v19_draw.h
cut('static inline int bgSrcRow(int sy, bool portrait)', 'void drawBgFull() { drawBgRect(0, 0, tft.width(), tft.height()); }',
    '// v19: bgSrcRow / bgPixel / drawBgRectTx / drawBgRect / drawBgFull live in v19_draw.h (shifted + dimmed + tinted).')
rep('''uint16_t v18Pal[256];           // palette of the active v18 sprite in RGB565, theme applied (buildV18Palette)
bool v18Drawn = false;
''', '')
rep('bool menuOpen = false;\n', '''bool menuOpen = false;

const uint16_t COL_SILVER = 0xB5B7;  // RGB 176,180,184 (duller than white 0xFFFF): menu chrome + v19 info labels
#include "v19_draw.h"                // v19: background, characters, slot text compositor, screen builders
''')
# theme
cut('int eyeLevelDrawn = -1;\n// v18: theme entries', '  v18Drawn = false;\n}\n', '// v19: eyeLevelDrawn, hzClamp255, buildV18Palette -> v19_draw.h\n')
cut('void applyColor() {', '  buildV18Palette();\n}\n', '''void applyColor() {
  // v19: one place rebuilds every theme-derived color (COL_FG, leprechaun HZ/eyes, v18 sprite palette, tinted
  // background palette). Callers redraw the whole screen afterwards, so nothing keeps an old theme color.
  v19ApplyTheme();
}
''')
cut('void drawBattery() {', '  if (fw > 0) tft.fillRect(x + 3, y + 3, fw, 7, COL_FG);\n}\n', '''void drawBattery() {
  batteryIconPct = batteryPct();
  v19DrawBatteryIcon(HAM_X, HAM_Y, batteryIconPct);   // unchanged v18 icon (v19_draw.h)
}
''')
cut('  drawBgRect(HAM_X - 2, HAM_Y - 1, HAM_W + 4, HAM_H + 2);   // v18-bg', '  drawBattery();\n', '''  v19DrawHamburger(HAM_X, HAM_Y, HAM_W, HAM_H);
  drawBattery();
''')
rep('const uint16_t COL_SILVER = 0xB5B7;  // RGB 176,180,184 (duller than white 0xFFFF)\nvoid drawCloseX()', 'void drawCloseX()')
# sprite position
cut('void clampSpritePos() {', '    spriteX = TL_HAM_HIT_X - HZ_HAM_CLEAR_GAP - SPRITE_PX;\n}\n', '''void clampSpritePos() {
  // v19: the leprechaun is pinned bottom-left in both orientations (content column 15 at x 0, last row on the
  // bottom row), like the other characters. No drag.
  spriteX = v19LepX(); spriteY = v19LepY();
}
''')
rep('bool lepDrawn = false;\nvoid applyLayout()', 'void applyLayout()')
rep('''void clearScreen() {
  drawBgFull();                 // v18-bg: circuit board instead of fillScreen(COL_BG)''', '''void clearScreen() {
  for (int i = 0; i < V19_MAX; i++) v19ClearSlot(v19Cur[i]);   // v19: no text slots on a cleared screen
  v19Hline = -1;
  drawBgFull();                 // v18-bg: circuit board instead of fillScreen(COL_BG)''')
cut('bool hitSprite(int x, int y) {', '  return x >= left && x <= right && y >= top && y <= bottom;\n}\n', '''bool hitSprite(int x, int y) {
  (void)x; (void)y;
  return false;                  // v19: every character is pinned bottom-left, so nothing can be dragged
}
''')
rep('  colorIndex = 0;                 prefs.putUChar("fg", 0);',
    '  colorIndex = V19_CHAR_THEME[CHAR_PUNK]; prefs.putUChar("fg", (uint8_t)colorIndex);   // v19: Punk -> Neon Pink')
rep('''          charIndex = o.row;
          prefs.putUChar("chr", (uint8_t)charIndex);''', '''          charIndex = o.row;
          prefs.putUChar("chr", (uint8_t)charIndex);
          colorIndex = V19_CHAR_THEME[charIndex];     // v19: the character's own theme (Colors can override after)
          prefs.putUChar("fg", (uint8_t)colorIndex);''')
# leprechaun drawing -> v19_draw.h
cut('int lastLepFrame = 0, lastLepX = 0, lastLepY = 0;\n', 'static inline bool inEyeBox(int px, int py) {\n  return px >= LEP_EYE_BOX_X && px < LEP_EYE_BOX_X + LEP_EYE_BOX_W &&\n         py >= LEP_EYE_BOX_Y && py < LEP_EYE_BOX_Y + LEP_EYE_BOX_H;\n}\n',
    '// v19: lastLep*, lepIdx, lepIsHz, inEyeBox, scaled565, drawEyeBox and the blit live in v19_draw.h.\n')
cut('static inline uint16_t scaled565(const uint8_t* rgb, int level) {', '  lastLepFrame = frameIndex; lastLepX = x; lastLepY = y;\n  lepDrawn = true;\n}\n', '''void drawLeprechaun(int frameIndex, int x, int y, int scale) {
  (void)scale;   // always 1 since v13
  v19DrawLeprechaun(frameIndex, x, y, eyePulseLevelNow());
}
''')
# v18 character + leprechaun placement, no bubbles
cut('// v18: 144x144 slot. Landscape: per-character slot.', '  if (mood != MOOD_IDLE && millis() <= moodUntil) tft.print(moodLabel);\n}\n\nvoid queueAir', '''// v19: mood label = text slot V19_MOOD, right-aligned under the footer (theme color, outlined).
static void v19UpdateMood() {
  const bool on = mood != MOOD_IDLE && millis() <= moodUntil && moodLabel && moodLabel[0];
  V19Slot ns; v19ClearSlot(ns);
  if (on) { char b[40]; snprintf(b, sizeof b, V19V "%s", moodLabel); v19SetRight(ns, tft.width(), isPortrait() ? 225 : 188, b); }
  int x0, y0, x1, y1;
  if (v19UpdateSlot(V19_MOOD, ns, true, x0, y0, x1, y1)) {
    if (x1 >= HAM_X - 31 && y1 >= HAM_Y - 1 && y0 <= HAM_Y + HAM_H + 1) drawColorButton();
  }
}
// Deep Sleep notice position: above the character, left side, never above the divider.
void charBoxPos(int& bx, int& by, int& ubx, int& uby) {
  int w, h; v19CharRect(bx, by, w, h);
  if (charIndex == CHAR_LEP) by = v19LepY() + 11;   // first content row of the leprechaun
  ubx = 4; uby = by - BUBBLE_H - 2;
  const int minY = (v19Hline >= 0 ? v19Hline : 40) + 4;
  if (uby < minY) uby = minY;
}
// v19: Punk / Evil / Night Raven at native 1:1 in the bottom-left corner, no speech bubble. The status screens
// compose the sprite together with the text (v19ComposeRect), so this only blits it after a plain clearScreen().
void drawV18Character() {
  if (!v18Drawn && charSprite(charIndex)) { v19DrawV18Sprite(); v18Drawn = true; }
  v19UpdateMood();
}

void drawCharacter() {
  if (menuOpen || calibrating) return;
  if (charIndex != CHAR_LEP) { drawV18Character(); return; }
  // v19: pinned bottom-left in both orientations (clampSpritePos), no bubble, no drag.
  const int x = spriteX, y = spriteY, scale = 1;
  int frameIndex = leprechaunFrameIndex();
  int hop = 0;   // hop by moving the sprite up, so the top of the hat stays visible
  if (frameIndex == 5 || frameIndex == 9) hop = 2;
  if (frameIndex == 6) hop = 4;
  const int sprTop = y - hop * scale;
  if (hop > 0) drawBgRect(x + LEP_COL0, sprTop + LEP_H * scale, LEP_COL1 - LEP_COL0 + 1, hop * scale);   // (off screen at the bottom edge)
  drawLeprechaun(frameIndex, x, sprTop, scale);
  v19UpdateMood();
}

void queueAir''', incl_end=True)
exec(open('/workspace/cyd-v19/tools/stage2.py').read())
open(P, 'w').write(t)
print('edits ok')
