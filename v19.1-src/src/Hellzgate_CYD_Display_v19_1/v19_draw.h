// ============================================================================================================
// v19_draw.h -- Hellzgate CYD v19 screen drawing. Shared by the firmware (.ino) and the host render test
// (/workspace/cyd-v19/hosttest), so the test exercises this exact code. Spec: the v10 mockup
// (/workspace/cyd-v19/renders/v19lib_v10.py and the libs it imports).
// Needs, defined before this header: tft (TFT_eSPI or host fake), COL_FG, COL_BG, COL_SILVER, NEON[], colorIndex,
// charIndex, CHAR_* enum, HZ_RED_INDEX, charSprite(), lepHzColor, eyeRGB[], eyeHiRGB[] and the sprite/bg headers.
// ============================================================================================================
#pragma once
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "v19_bg_pal.h"

// ---- per-character default theme (NEON[] index): Punk Neon Pink, Leprechaun Neon Green, Evil HZ Red, Raven Neon Purple, Evil Santa Neon Blue
static const uint8_t V19_CHAR_THEME[6] = { 2, 0, 5, 3, 4, 0 };   // v19.1: Evil Santa -> Neon Blue (frost/ice), Evil Grinch -> Neon Green
static const uint16_t V19_REC_GREEN = 0x3FE2;   // color565(0x39,0xFF,0x14): REC is always Neon Green
static const uint16_t V19_OUTLINE = 0x0000;     // 1 px black text outline (8-neighbour ring)

// ---- background: v18_bg.h pixels, dimmed x0.55 + theme tint (v19_bg_pal.h), circularly shifted per orientation ----
uint16_t v19BgPal[256];
static inline void v19BuildBgPal(int theme) {
  if (theme < 0 || theme > 6) theme = 0;
  for (int i = 0; i < 256; i++) v19BgPal[i] = pgm_read_word(&V19_BG_PAL[theme][i]);
}
static inline int v19Wrap(int a, int m) { a %= m; return a < 0 ? a + m : a; }
static inline bool v19Portrait() { return tft.width() < tft.height(); }
static inline int bgSrcRow(int sy, bool portrait) { return portrait ? (sy < 80 ? 79 - sy : sy - 80) : sy; }
// source row of the (shifted) background for screen row y
static inline const uint8_t* v19BgRow(int y, bool portrait, int H) {
  const int dy = portrait ? V19_BG_SHIFT_PY : V19_BG_SHIFT_LY;
  return V18_BG_IDX + bgSrcRow(v19Wrap(y - dy, H), portrait) * V18_BG_W;
}
static inline int v19BgCol(int x, bool portrait, int W) { return v19Wrap(x - (portrait ? V19_BG_SHIFT_PX : V19_BG_SHIFT_LX), W); }
static inline uint16_t bgPixel(int x, int y) {          // background color at screen pixel (x, y), current rotation
  const int W = tft.width(), H = tft.height();
  const bool p = W < H;
  if (x < 0) x = 0;
  if (x > W - 1) x = W - 1;
  if (y < 0) y = 0;
  if (y > H - 1) y = H - 1;
  return v19BgPal[pgm_read_byte(v19BgRow(y, p, H) + v19BgCol(x, p, W))];
}
// Same as drawBgRect() but for callers that already hold tft.startWrite().
static void drawBgRectTx(int x, int y, int w, int h) {
  const int W = tft.width(), H = tft.height();
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  const bool portrait = W < H;
  static uint16_t lineBuf[V18_BG_W];
  tft.setAddrWindow(x, y, w, h);
  for (int yy = y; yy < y + h; yy++) {
    const uint8_t* src = v19BgRow(yy, portrait, H);
    int xs = v19BgCol(x, portrait, W);
    for (int i = 0; i < w; i++) { lineBuf[i] = v19BgPal[pgm_read_byte(src + xs)]; if (++xs == W) xs = 0; }
    tft.pushColors(lineBuf, (uint32_t)w, true);
  }
}
void drawBgRect(int x, int y, int w, int h) {   // restore the circuit board behind a screen rectangle
  tft.startWrite();
  drawBgRectTx(x, y, w, h);
  tft.endWrite();
}
void drawBgFull() { drawBgRect(0, 0, tft.width(), tft.height()); }

// ---- v18 characters (Punk / Evil / Raven): native 1:1, bottom-left corner in both orientations ----------------
// The generated sprites are already cropped to their content, so the array's top-left goes to (0, H - h).
uint16_t v18Pal[256];           // palette of the active v18 sprite in RGB565, theme applied (buildV18Palette)
bool v18Drawn = false;
static inline int hzClamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }
void buildV18Palette() {
  const HzSprite* s = charSprite(charIndex);
  if (!s) return;
  const NeonChoice& t = NEON[colorIndex];
  for (int i = 0; i < s->npal; i++) {
    const HzPalEnt& e = s->pal[i];
    int r = e.r, g = e.g, b = e.b;
    if (e.theme) {
      // Evil Santa's hat "HZ" is 3-tone shaded: index 116 = highlight, 10 = mid, 117 = shadow.
      // HZ Red (5) and White (6): dulled whitish-gray collar-fur ramp, palette idx 22 / 24 / 21.
      // His glowing eyes stay the theme color (HZ Red on HZ Red). Other themes: shaded ramp of the theme color.
      if (charIndex == CHAR_SANTA && (colorIndex == 5 || colorIndex == 6) && (i == 10 || i == 116 || i == 117)) {
        if (i == 116)     { r = 205; g = 194; b = 188; }   // highlight: collar fur idx 22
        else if (i == 10) { r = 188; g = 176; b = 169; }   // mid:       collar fur idx 24
        else              { r = 156; g = 147; b = 142; }   // shadow:    collar fur idx 21
      }
      else {
        const NeonChoice& tc = t;
        r = hzClamp255(e.ar + (e.k256 * tc.r) / 256);
        g = hzClamp255(e.ag + (e.k256 * tc.g) / 256);
        b = hzClamp255(e.ab + (e.k256 * tc.b) / 256);
      }
    }
    v18Pal[i] = tft.color565(r, g, b);
  }
  v18Drawn = false;
}
// screen rect of the active character (v18 sprite or the leprechaun's 120x120 box incl. its hop)
static inline int v19LepX() { return -LEP_COL0; }               // leprechaun content (cols 15..104) starts at x 0
static inline int v19LepY() { return tft.height() - LEP_H; }    // last content row (119) on the bottom row
void v19CharRect(int& x, int& y, int& w, int& h) {
  const HzSprite* s = charSprite(charIndex);
  if (s) { x = 0; y = tft.height() - s->h; w = s->w; h = s->h; return; }
  x = 0; y = v19LepY() + LEP_ROW0 - 4; w = LEP_COL1 - LEP_COL0 + 1; h = tft.height() - y;   // hop up to 4 px
}
int v18CharPixel(int x, int y) {
  const HzSprite* s = charSprite(charIndex);
  if (!s) return -1;
  const int sy = y - (tft.height() - s->h);
  if (x < 0 || sy < 0 || x >= s->w || sy >= s->h) return -1;
  int key = pgm_read_byte(&s->idx[sy * s->w + x]);
  return key > 0 ? (int)v18Pal[key] : -1;
}
// row runs of one palette index (index 0 = transparent: whatever is on screen stays)
void v19DrawV18Sprite() {
  const HzSprite* s = charSprite(charIndex);
  if (!s) return;
  const int by = tft.height() - s->h;
  tft.startWrite();
  for (int py = 0; py < s->h; py++) {
    const uint8_t* row = s->idx + py * s->w;
    int runStart = 0, runKey = -1;
    for (int px = 0; px <= s->w; px++) {
      int key = (px < s->w) ? pgm_read_byte(&row[px]) : -1;
      if (key != runKey) {
        if (runKey > 0) tft.fillRect(runStart, by + py, px - runStart, 1, v18Pal[runKey]);
        runStart = px; runKey = key;
      }
    }
  }
  tft.endWrite();
}

// ---- leprechaun (v16/v17 drawing, unchanged apart from the v19 background) ----------------------------------
int eyeLevelDrawn = -1;
int lastLepFrame = 0, lastLepX = 0, lastLepY = 0;
bool lepDrawn = false;
static inline uint8_t lepIdx(const uint8_t* data, int px, int py) {
  int i = py * LEP_W + px;
  uint8_t packed = data[i >> 1];
  return (i & 1) ? (packed & 0x0F) : (packed >> 4);
}
static inline bool lepIsHz(int px, int py) { return (LEP_HZ_MASK[py][px >> 3] & (0x80 >> (px & 7))) != 0; }
static inline bool inEyeBox(int px, int py) {
  return px >= LEP_EYE_BOX_X && px < LEP_EYE_BOX_X + LEP_EYE_BOX_W && py >= LEP_EYE_BOX_Y && py < LEP_EYE_BOX_Y + LEP_EYE_BOX_H;
}
static inline uint16_t scaled565(const uint8_t* rgb, int level) {
  int f = 115 + (141 * level) / 32;   // 0.45 .. 1.0 in 1/256
  return tft.color565((rgb[0] * f) >> 8, (rgb[1] * f) >> 8, (rgb[2] * f) >> 8);
}
void drawEyeBox(int frameIndex, int x, int y, int level) {
  static const uint8_t HALO_A[9] = {0, 156, 120, 0, 73, 54, 0, 0, 10};
  const uint8_t* data = LEP_FRAMES[frameIndex];
  const uint16_t eyeC = scaled565(eyeRGB, level), eyeHiC = scaled565(eyeHiRGB, level);
  tft.startWrite();
  tft.setAddrWindow(x + LEP_EYE_BOX_X, y + LEP_EYE_BOX_Y, LEP_EYE_BOX_W, LEP_EYE_BOX_H);
  for (int py = LEP_EYE_BOX_Y; py < LEP_EYE_BOX_Y + LEP_EYE_BOX_H; py++) {
    for (int px = LEP_EYE_BOX_X; px < LEP_EYE_BOX_X + LEP_EYE_BOX_W; px++) {
      uint8_t idx = lepIdx(data, px, py);
      uint16_t c;
      if (idx == LEP_EYE_IDX) c = eyeC;
      else if (idx == LEP_EYE_HI_IDX) c = eyeHiC;
      else {
        c = lepIsHz(px, py) ? lepHzColor : (idx == 0 ? bgPixel(x + px, y + py) : LEP_PAL[idx]);
        if (level > 0) {
          int best = 99;
          for (int dy = -2; dy <= 2; dy++) {
            int qy = py + dy; if (qy < 0 || qy >= LEP_H) continue;
            for (int dx = -2; dx <= 2; dx++) {
              int qx = px + dx; if (qx < 0 || qx >= LEP_W) continue;
              uint8_t q = lepIdx(data, qx, qy);
              if (q == LEP_EYE_IDX || q == LEP_EYE_HI_IDX) { int d2 = dx * dx + dy * dy; if (d2 < best) best = d2; }
            }
          }
          if (best <= 8 && HALO_A[best]) {
            int a = (HALO_A[best] * level) / 32;
            int r = ((c >> 11) & 31) << 3, g = ((c >> 5) & 63) << 2, b = (c & 31) << 3;
            r += (eyeRGB[0] * a) >> 8; g += (eyeRGB[1] * a) >> 8; b += (eyeRGB[2] * a) >> 8;
            c = tft.color565(r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
          }
        }
      }
      tft.pushColor(c);
    }
  }
  tft.endWrite();
}
void v19DrawLeprechaun(int frameIndex, int x, int y, int level) {
  const uint8_t* data = LEP_FRAMES[frameIndex];
  tft.startWrite();
  for (int py = LEP_ROW0; py <= LEP_ROW1; py++) {
    int runStart = LEP_COL0;
    int runKey = -1;   // -1 none, 0..15 palette, 16 HZ, 17 skip (eye box)
    for (int px = LEP_COL0; px <= LEP_COL1 + 1; px++) {
      int key = -1;
      if (px <= LEP_COL1) {
        if (inEyeBox(px, py)) key = 17;
        else if (lepIsHz(px, py)) key = 16;
        else key = lepIdx(data, px, py);
      }
      if (key != runKey) {
        if (runKey == 0) drawBgRectTx(x + runStart, y + py, px - runStart, 1);   // index 0 = background
        else if (runKey > 0 && runKey != 17)
          tft.fillRect(x + runStart, y + py, px - runStart, 1, runKey == 16 ? lepHzColor : LEP_PAL[runKey]);
        runStart = px;
        runKey = key;
      }
    }
  }
  tft.endWrite();
  drawEyeBox(frameIndex, x, y, level);
  eyeLevelDrawn = level;
  lastLepFrame = frameIndex; lastLepX = x; lastLepY = y;
  lepDrawn = true;
}

// ---- theme: COL_FG, leprechaun HZ/eyes, v18 sprite palette and the tinted background palette ----------------
// Every cached theme color is rebuilt here; callers then do a full redraw (redrawLastScreen / redrawWithMenu).
void v19ApplyTheme() {
  COL_BG = TFT_BLACK;
  COL_FG = tft.color565(NEON[colorIndex].r, NEON[colorIndex].g, NEON[colorIndex].b);
  bool hzRed = (colorIndex == HZ_RED_INDEX);
  lepHzColor = hzRed ? 0xF804 : 0xFFFF;
  if (hzRed) { eyeRGB[0] = 255; eyeRGB[1] = 0;   eyeRGB[2] = 33;  eyeHiRGB[0] = 255; eyeHiRGB[1] = 71;  eyeHiRGB[2] = 95; }
  else       { eyeRGB[0] = 90;  eyeRGB[1] = 255; eyeRGB[2] = 41;  eyeHiRGB[0] = 231; eyeHiRGB[1] = 255; eyeHiRGB[2] = 165; }
  eyeLevelDrawn = -1;
  buildV18Palette();
  v19BuildBgPal(colorIndex);
}

// ---- chrome (unchanged v18 battery + hamburger, theme color) ---------------------------------------------
void v19DrawBatteryIcon(int hamX, int hamY, int pct) {
  const int x = hamX - 3 - 26, y = hamY + 1;
  tft.fillRect(x, y, 26, 13, TFT_BLACK);
  tft.drawRect(x + 1, y + 1, 21, 11, COL_FG);
  tft.drawRect(x + 21, y + 4, 4, 5, COL_FG);
  tft.fillRect(x + 22, y + 5, 2, 3, TFT_BLACK);
  int fw = (17 * pct + 50) / 100;
  if (fw > 0) tft.fillRect(x + 3, y + 3, fw, 7, COL_FG);
}
void v19DrawHamburger(int hamX, int hamY, int w, int h) {
  drawBgRect(hamX - 2, hamY - 1, w + 4, h + 2);
  tft.drawRoundRect(hamX, hamY, w, h, 2, COL_FG);
  for (int i = 0; i < 3; i++) tft.fillRect(hamX + 5, hamY + 3 + i * 4, w - 10, 2, COL_FG);
}

// ---- rich text slots: label (silver) / value (theme) / REC (always green), 1 px black outline ----------------
// A slot string carries its colors inline: \x01 = label from here on, \x02 = value, \x03 = REC green.
#define V19L "\x01"
#define V19V "\x02"
#define V19R "\x03"
enum { V19K_NONE = 0, V19K_L = 1, V19K_V = 2, V19K_R = 3 };
struct V19Slot { char s[96]; int16_t x, y; uint8_t font, adv, sp, bold; };
enum { V19_TITLE = 0, V19_TOP = 1, V19_ROW0 = 2,            // ROW0..ROW0+5: RUN, RUN line 2 (portrait), GPS, SD, SEEN, counts
       V19_HDR = V19_ROW0 + 6, V19_NODE0 = V19_HDR + 1,       // node table header + 9 rows
       V19_FOOT1 = V19_NODE0 + 9, V19_FOOT2, V19_MSG0,         // footer; status-screen message lines
       V19_MOOD = V19_MSG0 + 8, V19_MAX };
const int V19_NODE_ROWS = 9;
V19Slot v19Cur[V19_MAX];         // what is on screen
V19Slot v19New[V19_MAX];         // built by the screen builders
int v19Hline = -1;               // divider row in the theme color (-1 = none)

static inline int v19FontH(uint8_t f) { return f == 2 ? 16 : 8; }
static inline int v19Adv(const V19Slot& t, uint8_t c) {
  if (c == ' ' && t.sp) return t.sp;
  if (t.adv) return t.adv;
  if (t.font == 2) return (c >= 32 && c < 128) ? pgm_read_byte(&widtbl_f16[c - 32]) : 0;
  return 6;
}
static int v19Width(const V19Slot& t) {
  int w = 0;
  for (const char* p = t.s; *p; p++) { uint8_t c = (uint8_t)*p; if (c >= 4) w += v19Adv(t, c); }
  return w;
}
static int v19Vis(const char* s) { int n = 0; for (; *s; s++) if ((uint8_t)*s >= 4) n++; return n; }
static void v19ClearSlot(V19Slot& t) { t.s[0] = 0; t.x = t.y = 0; t.font = 1; t.adv = t.sp = t.bold = 0; }
static void v19Set(V19Slot& t, int x, int y, uint8_t font, uint8_t adv, uint8_t sp, uint8_t bold, const char* s) {
  size_t n = strlen(s); if (n > sizeof(t.s) - 1) n = sizeof(t.s) - 1;
  memcpy(t.s, s, n); t.s[n] = 0;
  t.x = x; t.y = y; t.font = font; t.adv = adv; t.sp = sp; t.bold = bold;
}
// right-aligned font-1 slot (mockup right(): last glyph's right edge at W - margin - 1)
static void v19SetRight(V19Slot& t, int W, int y, const char* s) { v19Set(t, W - 4 - 6 * v19Vis(s) + 1, y, 1, 0, 0, 0, s); }
static bool v19SlotEq(const V19Slot& a, const V19Slot& b) {
  return a.x == b.x && a.y == b.y && a.font == b.font && a.adv == b.adv && a.sp == b.sp && a.bold == b.bold && strcmp(a.s, b.s) == 0;
}
// pixel extent incl. bold column and the outline ring (inclusive); false when empty
static bool v19Extent(const V19Slot& t, int& x0, int& y0, int& x1, int& y1) {
  if (!t.s[0]) return false;
  x0 = t.x - 1; y0 = t.y - 1; x1 = t.x + v19Width(t) + t.bold + 1; y1 = t.y + v19FontH(t.font);
  return true;
}

// glyph mask of screen row y for columns xa .. xa+n-1 (kind per pixel; off-screen pixels stay 0)
static void v19MaskRow(const V19Slot* S, int y, int xa, int n, uint8_t* m) {
  memset(m, 0, n);
  const int W = tft.width(), H = tft.height();
  if (y < 0 || y >= H) return;
  for (int i = 0; i < V19_MAX; i++) {
    const V19Slot& t = S[i];
    if (!t.s[0]) continue;
    const int r = y - t.y;
    if (r < 0 || r >= v19FontH(t.font)) continue;
    int cx = t.x; uint8_t k = V19K_V;
    for (const char* p = t.s; *p; p++) {
      const uint8_t c = (uint8_t)*p;
      if (c < 4) { k = c; continue; }
      const int a = v19Adv(t, c);
      if (cx > xa + n) break;
      if (cx + 18 >= xa) {
        for (int g = 0; g < 16; g++) {
          bool on = false;
          if (t.font == 2) {
            if (c < 32 || c >= 128) break;
            const int wdt = pgm_read_byte(&widtbl_f16[c - 32]);
            if (g >= wdt) break;
            const uint8_t* d = (const uint8_t*)chrtbl_f16[c - 32];
            const int bpr = (wdt + 6) / 8;
            on = (pgm_read_byte(&d[r * bpr + (g >> 3)]) & (0x80 >> (g & 7))) != 0;
          } else {
            if (g >= 5) break;
            on = (pgm_read_byte(&font[c * 5 + g]) >> r) & 1;
          }
          if (!on) continue;
          for (int b = 0; b <= t.bold; b++) {
            const int X = cx + g + b;
            if (X >= 0 && X < W && X >= xa && X < xa + n) m[X - xa] = k;
          }
        }
      }
      cx += a;
    }
  }
}

// Paint screen rect (x, y, w, h) from scratch in one pass: background, character (chr && v18 sprite), divider,
// text outline, text. One setAddrWindow + one pushColors per row, nothing is cleared first (no flash).
void v19ComposeRect(int x, int y, int w, int h, bool chr) {
  const int W = tft.width(), H = tft.height();
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  const bool portrait = W < H;
  static uint8_t mA[V18_BG_W + 2], mB[V18_BG_W + 2], mC[V18_BG_W + 2];
  static uint16_t line[V18_BG_W];
  uint8_t *mp = mA, *mc = mB, *mn = mC;
  const int xa = x - 1, n = w + 2;
  v19MaskRow(v19Cur, y - 1, xa, n, mp);
  v19MaskRow(v19Cur, y, xa, n, mc);
  const HzSprite* s = (chr && charIndex != CHAR_LEP) ? charSprite(charIndex) : nullptr;
  const int cy0 = s ? H - s->h : 0;
  tft.startWrite();
  tft.setAddrWindow(x, y, w, h);
  for (int yy = y; yy < y + h; yy++) {
    v19MaskRow(v19Cur, yy + 1, xa, n, mn);
    const uint8_t* bgRow = v19BgRow(yy, portrait, H);
    int xs = v19BgCol(x, portrait, W);
    const uint8_t* srow = (s && yy >= cy0 && yy < cy0 + s->h) ? s->idx + (yy - cy0) * s->w : nullptr;
    for (int i = 0; i < w; i++) {
      const int X = x + i, j = i + 1;
      const uint8_t k = mc[j];
      uint16_t c;
      if (k) c = (k == V19K_L) ? COL_SILVER : (k == V19K_R ? V19_REC_GREEN : COL_FG);
      else if (mp[j - 1] | mp[j] | mp[j + 1] | mc[j - 1] | mc[j + 1] | mn[j - 1] | mn[j] | mn[j + 1]) c = V19_OUTLINE;
      else if (yy == v19Hline) c = COL_FG;
      else {
        const int key = (srow && X < s->w) ? pgm_read_byte(&srow[X]) : 0;
        c = key ? v18Pal[key] : v19BgPal[pgm_read_byte(bgRow + xs)];
      }
      line[i] = c;
      if (++xs == W) xs = 0;
    }
    tft.pushColors(line, (uint32_t)w, true);
    uint8_t* t = mp; mp = mc; mc = mn; mn = t;
  }
  tft.endWrite();
}

// Full screen from v19New (slots + divider).
void v19CommitFull(int hline, bool chr) {
  memcpy(v19Cur, v19New, sizeof(v19Cur));
  v19Hline = hline;
  v19ComposeRect(0, 0, tft.width(), tft.height(), chr);
}
// Repaint one slot if it changed (old and new extents). Returns true and the repainted rect when it did.
bool v19UpdateSlot(int i, const V19Slot& ns, bool chr, int& rx0, int& ry0, int& rx1, int& ry1) {
  if (v19SlotEq(v19Cur[i], ns)) return false;
  int a0, b0, a1, b1, c0, d0, c1, d1;
  const bool ho = v19Extent(v19Cur[i], a0, b0, a1, b1), hn = v19Extent(ns, c0, d0, c1, d1);
  v19Cur[i] = ns;
  if (!ho && !hn) return false;
  if (!ho) { a0 = c0; b0 = d0; a1 = c1; b1 = d1; }
  else if (hn) { if (c0 < a0) a0 = c0; if (d0 < b0) b0 = d0; if (c1 > a1) a1 = c1; if (d1 > b1) b1 = d1; }
  v19ComposeRect(a0, b0, a1 - a0 + 1, b1 - b0 + 1, chr);
  rx0 = a0; ry0 = b0; rx1 = a1; ry1 = b1;
  return true;
}

// ---- screen builders ---------------------------------------------------------------------------------------
struct V19Node { long id; char state[8]; long records, lost; };
struct V19Status {
  long uptime; bool hotspot, fan, wifiBle;
  bool haveSession; char name[16]; bool running; long seconds, records;
  bool haveGnss; bool fix; char lat[20], lon[20]; long sats;
  bool haveCard; bool mounted; long rows, saved, errors, freeMb;
  bool haveCounts; long total, unique, ident, ap, ble, client, g24, g5;
  bool haveNodes; int nNodes, up, shown; V19Node node[9];
};
static void v19Secs(char* b, size_t n, long s) {
  if (s < 0) s = 0;
  if (s > 35999999L) s = 35999999L;   // 9999:59:59
  snprintf(b, n, "%ld:%02d:%02d", s / 3600, (int)((s / 60) % 60), (int)(s % 60));
}
static void v19ClearNew(bool keepMood) {
  for (int i = 0; i < V19_MAX; i++) { if (keepMood && i == V19_MOOD) { v19New[i] = v19Cur[i]; continue; } v19ClearSlot(v19New[i]); }
}

// v10 layout. Returns the divider row.
int v19BuildDashboard(const V19Status& st) {
  const int W = tft.width();
  const bool P = tft.width() < tft.height();
  V19Slot* S = v19New;
  v19ClearNew(true);
  char b[96], t1[24];
  v19Set(S[V19_TITLE], 4, 0, 2, 0, 0, 1, V19V "HELLZGATE C5");                           // bold, theme color
  v19Secs(t1, sizeof t1, st.uptime);
  if (!P) {
    snprintf(b, sizeof b, V19L "UPTIME" V19V " %s " V19L "AP" V19V " %s " V19L "FAN" V19V " %s " V19L "MODE" V19V " %s",
             t1, st.hotspot ? "on" : "off", st.fan ? "on" : "off", st.wifiBle ? "WiFi+BLE" : "WiFi");
    v19Set(S[V19_TOP], 98, 4, 1, 5, 5, 0, b);                                            // 5 px glyphs and spaces
  } else {
    snprintf(b, sizeof b, V19L "UPTIME" V19V " %s " V19L "AP" V19V " %s " V19L "FAN" V19V " %s " V19L "MODE " V19V "%s",
             t1, st.hotspot ? "on" : "off", st.fan ? "on" : "off", st.wifiBle ? "WiFi+BLE" : "WiFi");
    v19Set(S[V19_TOP], 2, 17, 1, 6, 4, 0, b);                                            // 4 px spaces
  }
  int y = P ? 28 : 20;
  auto row = [&](int slot, const char* s) {
    const int n = v19Vis(s);
    const uint8_t adv = (P && 4 + 6 * (n - 1) + 5 + 1 > 240) ? 5 : 6;
    v19Set(S[slot], 4, y, 1, adv, 0, 0, s);
  };
  if (st.haveSession) {
    v19Secs(t1, sizeof t1, st.seconds);
    const char* rs = st.running ? V19R "REC" : V19V "STOP";
    if (!P) {
      snprintf(b, sizeof b, V19L "RUN" V19V " %s %s" V19V " " V19L "RUNTIME" V19V " %s " V19L "ROWS" V19V " %ld", st.name, rs, t1, st.records);
      row(V19_ROW0, b);
    } else {
      snprintf(b, sizeof b, V19L "RUN" V19V " %s %s", st.name, rs);
      row(V19_ROW0, b);
      y += 10;
      snprintf(b, sizeof b, V19L "RUNTIME" V19V " %s " V19L "ROWS" V19V " %ld", t1, st.records);
      row(V19_ROW0 + 1, b);
    }
  } else if (P) y += 10;
  y += 10;
  if (st.haveGnss) {
    if (st.fix) snprintf(b, sizeof b, V19L "GPS" V19V " fix %s,%s " V19L "SATELLITES" V19V " %ld", st.lat, st.lon, st.sats);
    else snprintf(b, sizeof b, V19L "GPS" V19V " searching " V19L "SATELLITES" V19V " %ld", st.sats);
    row(V19_ROW0 + 2, b);
  }
  y += 10;
  if (st.haveCard) {
    snprintf(b, sizeof b, V19L "SD" V19V " %s " V19L "ROWS" V19V " %ld " V19L "SAVED" V19V " %ld " V19L "ERROR" V19V " %ld %ldMB",
             st.mounted ? "ok" : "NONE", st.rows, st.saved, st.errors, st.freeMb);
    row(V19_ROW0 + 3, b);
  }
  y += 10;
  if (st.haveCounts) {
    snprintf(b, sizeof b, V19L "TOTAL SEEN" V19V " %ld " V19L "UNIQUE" V19V " %ld " V19L "IDENTIFIABLE" V19V " %ld", st.total, st.unique, st.ident);
    row(V19_ROW0 + 4, b);
    y += 10;
    snprintf(b, sizeof b, "%s" V19L "AP" V19V " %ld " V19L "BLE" V19V " %ld " V19L "CLIENTS" V19V " %ld " V19L "2.4G" V19V " %ld " V19L "5G" V19V " %ld",
             P ? "" : V19V "  ", st.ap, st.ble, st.client, st.g24, st.g5);
    row(V19_ROW0 + 5, b);
  }
  y += 12;
  const int hline = y;
  const int hy = y + 4;
  if (st.haveNodes) {
    const int tx = W - 8 - (21 * 6 - 1);                                                    // table right edge at W - 9
    v19Set(S[V19_HDR], tx, hy, 1, 0, 0, 0, V19L "ID STATE  RECORDS LOST");
    for (int n = 0; n < st.shown && n < V19_NODE_ROWS; n++) {
      char up[8]; int k = 0;
      for (; k < 6 && st.node[n].state[k]; k++) { char c = st.node[n].state[k]; up[k] = (c >= 'a' && c <= 'z') ? c - 32 : c; }
      up[k] = 0;
      snprintf(b, sizeof b, V19V "%2ld %-6s%8ld%5ld", st.node[n].id, up, st.node[n].records, st.node[n].lost);
      v19Set(S[V19_NODE0 + n], tx, hy + 10 + n * 9, 1, 0, 0, 0, b);
    }
    if (st.nNodes == 0) v19SetRight(S[V19_NODE0], W, hy + 10, V19V "nothing has reported yet");
    if (!P) {
      // v19.1: landscape stacks NODES UP above SOURCE, both right-aligned under the node table (same as portrait),
      // freeing the left side beside the character for Punk's raised arm.
      snprintf(b, sizeof b, V19L "NODES UP" V19V " %d/%d", st.up, st.nNodes);
      v19SetRight(S[V19_FOOT1], W, hy + 10 + 8 * 9 + 7 + 8, b);                           // just under the table
      v19SetRight(S[V19_FOOT2], W, hy + 10 + 8 * 9 + 7 + 8 + 11, V19L "SOURCE" V19V " /api/status");
    } else {
      snprintf(b, sizeof b, V19L "NODES UP" V19V " %d/%d", st.up, st.nNodes);
      v19SetRight(S[V19_FOOT1], W, 200, b);
      v19SetRight(S[V19_FOOT2], W, 211, V19L "SOURCE" V19V " /api/status");
    }
  }
  return hline;
}

// Status screen (joining / errors): bold title + font-2 message lines, word-wrapped, all in the theme color.
void v19BuildMessage(const char* msg) {
  const int W = tft.width();
  v19ClearNew(true);
  v19Set(v19New[V19_TITLE], 4, 4, 2, 0, 0, 1, V19V "HELLZGATE CYD");
  int slot = V19_MSG0, y = 28;
  char cur[80]; int cl = 0, cw = 0;
  auto flush = [&]() {
    cur[cl] = 0;
    if (slot < V19_MSG0 + 8 && cl) { char b[82]; snprintf(b, sizeof b, V19V "%s", cur); v19Set(v19New[slot++], 4, y, 2, 0, 0, 0, b); }
    y += 16; cl = 0; cw = 0;
  };
  const char* p = msg;
  while (*p) {
    if (*p == '\n') { flush(); p++; continue; }
    const char* e = p; int ww = 0;                                    // next word incl. its trailing spaces
    while (*e && *e != '\n' && *e != ' ') { uint8_t c = (uint8_t)*e; ww += (c >= 32 && c < 128) ? pgm_read_byte(&widtbl_f16[c - 32]) : 0; e++; }
    while (*e == ' ') { ww += pgm_read_byte(&widtbl_f16[0]); e++; }
    if (cl && cw + ww > W - 8) flush();
    while (p < e && cl < 78) { cur[cl++] = *p++; }
    p = e; cw += ww;
  }
  if (cl) flush();
}
