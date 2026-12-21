// touch_logic.h  --  v18.1 (based on v18 / v17).
// v18.1 (menu restructure, Dec 11 3 PM): top level = Appearance >, Display >, Refresh (full reset), System >.
//        Appearance > : Colors >, Character >.   Display > : Rotate, Screen Timeout >, Deep Sleep, Calibrate Touch.
//        Back (header title) goes one level up: Colors / Character -> Appearance, Screen Timeout -> Display,
//        Appearance / Display / System -> top. A tap outside the popup closes the menu (TL_EV_CLOSE_MENU).
//        Popup size/position unchanged (200x215).
//
// v17: two-level menu. Top level (5 rows, 21 px): Colors >, Refresh, Reset, Rotate, Calibrate Touch.
//      Colors submenu (8 rows, 13 px): 7 colors (5 neon, HZ Red, White) + "< Back".
//      Brightness -/+ boxes live in the popup header strip, left of the X box (no extra menu row).
//      New events: TL_EV_BRIGHT_DOWN / TL_EV_BRIGHT_UP. The popup size (142x138) and position are unchanged.
//
// (history) Plain C-compatible code with no Arduino calls, so the exact same
// logic is compiled into the firmware and into the host-side simulation (touch_sim.c).
//
// v16.1: 9 menu rows (7 colors incl. WHITE = row 6, Rotate = 7, Calibrate Touch = 8); popup 138 px tall,
// moved up 12 px (landscape (6,94), portrait (96,147)) so its bottom edge is unchanged.
// v16 changes (from v15):
//   * 8 menu rows: 0..4 neon colors, 5 HZ Red, 6 Rotate (new), 7 Calibrate Touch.
//   * Sticky menu: the popup gets a 27 px header strip with a 20x20 X box in its upper-right
//     corner. With the menu open a release is evaluated as:
//         X box               -> TL_EV_CLOSE_MENU   (the ONLY way the menu closes by touch)
//         popup body row 0..8 -> TL_EV_PICK_ROW     (the sketch applies it and keeps the menu open)
//         anything else       -> TL_EV_NONE         (outside, header beside the X, hamburger)
//   * Geometry depends on the orientation, so the popup / X / hamburger positions are runtime
//     variables (tl_geo), set by tl_setLayout(portrait). The old TL_POP_X / TL_POP_Y /
//     TL_HAM_HIT_X / TL_HAM_HIT_Y names still exist as macros that read those variables.
//   * Rotation helpers: rotate step -> TFT_eSPI setRotation() value, and the touch remap from
//     landscape-calibrated ("canonical") coordinates to UI coordinates of the current step.
#ifndef TOUCH_LOGIC_H
#define TOUCH_LOGIC_H
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

// ---- rotation -------------------------------------------------------------------------
// Rotate step rot: 0 landscape (0 deg), 1 portrait (90 deg CW), 2 landscape flipped (180),
// 3 portrait flipped (270). Each tap of "Rotate" does rot = (rot + 1) % 4.
// TFT_eSPI value per step: (1 + rot) & 3  ->  1, 2, 3, 0   (v15 used setRotation(1)).
//
// HARDWARE FALLBACK: if on your panel the picture turns COUNTER-clockwise when you tap Rotate,
// build with   #define HZ_ROTATE_CCW_PANEL 1   (top of the .ino, before this header is included).
// The table then becomes {1, 0, 3, 2}. Nothing else changes: the touch remap below is defined
// by where the content physically ends up (90 deg CW per step), not by the driver value.
#ifndef HZ_ROTATE_CCW_PANEL
#define HZ_ROTATE_CCW_PANEL 0
#endif
static inline uint8_t tl_tftRotation(int rot) {
#if HZ_ROTATE_CCW_PANEL
  static const uint8_t map[4] = {1, 0, 3, 2};
#else
  static const uint8_t map[4] = {1, 2, 3, 0};
#endif
  return map[rot & 3];
}
static inline bool tl_isPortrait(int rot) { return (rot & 1) != 0; }

// Canonical landscape touch (x 0..319, y 0..239; this is where the calibration applies)
// -> UI coordinates of the current step (ROTATION_PLAN.txt section 4).
static inline void tl_canonToUi(int rot, int x, int y, int* X, int* Y) {
  switch (rot & 3) {
    case 0:  *X = x;       *Y = y;       break;   // 320x240
    case 1:  *X = y;       *Y = 319 - x; break;   // 240x320
    case 2:  *X = 319 - x; *Y = 239 - y; break;   // 320x240
    default: *X = 239 - y; *Y = x;       break;   // 240x320
  }
}
// inverse (used by the host simulation to synthesize taps)
static inline void tl_uiToCanon(int rot, int X, int Y, int* x, int* y) {
  switch (rot & 3) {
    case 0:  *x = X;       *y = Y;       break;
    case 1:  *x = 319 - Y; *y = X;       break;
    case 2:  *x = 319 - X; *y = 239 - Y; break;
    default: *x = Y;       *y = 239 - X; break;
  }
}

// ---- screen geometry shared with the sketch ----------------------------------------------
/* v18 popup (mockups /workspace/cyd-punk/menu-v18/): 200x215 right-side panel, 26 px header strip
   (title + "-  NN%  +" dimmer + X), separator line, then the rows of the current level.
   Landscape x 116-315, y 22-236; portrait x 36-235, y 101-315. */
#define TL_POP_W 200
#define TL_POP_HDR 26                  /* header strip; separator at popY + 26 */
#define TL_POP_H 216                   /* v19.1: +1 px so 6 character rows fit */
#define TL_LVL_TOP 0
#define TL_LVL_COLORS 1
#define TL_LVL_CHAR 2                  /* v18: Character submenu */
#define TL_LVL_TIMEOUT 3               /* v18.1: Screen Timeout submenu */
#define TL_LVL_SYS 4                   /* v18.1: System info submenu */
#define TL_LVL_APPEAR 5                /* v18.1 restructure: Appearance submenu (Colors >, Character >) */
#define TL_LVL_DISPLAY 6               /* v18.1 restructure: Display submenu (Rotate, Screen Timeout >, Deep Sleep, Calibrate Touch) */
#define TL_TOP_ITEMS 4                 /* v18.1 restructure: Appearance >, Display >, Refresh, System > */
#define TL_TOP_ROW_H 46                /* 4 rows x 46 px = 184 px (mockup 01_main_menu) */
#define TL_APP_ITEMS 2                 /* Colors >, Character > */
#define TL_APP_ROW_H 46
#define TL_DSP_ITEMS 4                 /* Rotate, Screen Timeout >, Deep Sleep, Calibrate Touch */
#define TL_DSP_ROW_H 46
#define TL_COL_ITEMS 8                 /* 7 colors + Back */
#define TL_COL_ROW_H 23
#define TL_CHR_ITEMS 6                 /* Punk, The Leprechaun, Evil Leprechaun, Night Raven, Evil Santa, Evil Grinch (v19.1) */
#define TL_CHR_ROW_H 31                /* v19.1: 6 rows x 31 px = 186 px so all fit the 216 px popup; 30 px thumbs fit */
#define TL_TMO_ITEMS 5                 /* v18.1: 15 s, 30 s, 60 s, 120 s, Never */
#define TL_TMO_ROW_H 30
#define TL_SYS_ITEMS 3                 /* v18.1: Firmware, Battery, Board */
#define TL_SYS_ROW_H 30
#define TL_ROW_APPEAR 0                /* top level rows (v18.1 restructure) */
#define TL_ROW_DISPLAY 1
#define TL_ROW_REFRESH 2               /* v18.1: Refresh = full reset (the Reset row is gone) */
#define TL_ROW_SYS 3                   /* System > */
#define TL_APP_ROW_COLORS 0            /* Appearance submenu rows */
#define TL_APP_ROW_CHAR 1
#define TL_DSP_ROW_ROTATE 0            /* Display submenu rows */
#define TL_DSP_ROW_TIMEOUT 1
#define TL_DSP_ROW_SLEEP 2             /* Deep Sleep */
#define TL_DSP_ROW_CAL 3
#define TL_ROW_BACK 7                  /* Colors submenu: rows 0..6 = colors, 7 = Back */
static int tl_menuLevel = TL_LVL_TOP;
static inline int tl_levelItems(int l) { return l == TL_LVL_COLORS ? TL_COL_ITEMS : l == TL_LVL_CHAR ? TL_CHR_ITEMS : l == TL_LVL_TIMEOUT ? TL_TMO_ITEMS : l == TL_LVL_SYS ? TL_SYS_ITEMS : l == TL_LVL_APPEAR ? TL_APP_ITEMS : l == TL_LVL_DISPLAY ? TL_DSP_ITEMS : TL_TOP_ITEMS; }
static inline int tl_levelRowH(int l) { return l == TL_LVL_COLORS ? TL_COL_ROW_H : l == TL_LVL_CHAR ? TL_CHR_ROW_H : l == TL_LVL_TIMEOUT ? TL_TMO_ROW_H : l == TL_LVL_SYS ? TL_SYS_ROW_H : l == TL_LVL_APPEAR ? TL_APP_ROW_H : l == TL_LVL_DISPLAY ? TL_DSP_ROW_H : TL_TOP_ROW_H; }
/* one level up (header "< ..." back) */
static inline int tl_parentLevel(int l) { return (l == TL_LVL_COLORS || l == TL_LVL_CHAR) ? TL_LVL_APPEAR : l == TL_LVL_TIMEOUT ? TL_LVL_DISPLAY : TL_LVL_TOP; }
#define TL_POP_ITEMS (tl_levelItems(tl_menuLevel))
#define TL_POP_ROW_H (tl_levelRowH(tl_menuLevel))
#define TL_ROWS_DY (tl_menuLevel == TL_LVL_COLORS ? 2 : 3)   /* first row starts this far below the separator */
/* header boxes, all 20x20 at popY + 3: minus popX+103, plus popX+151, X popX+176 (landscape 219 / 267 / 292, y 25) */
#define TL_BTN_SIZE 20
#define TL_BMINUS_DX 103
#define TL_BPLUS_DX 151
#define TL_X_SIZE 20
#define TL_X_INSET 3
#define TL_HAM_HIT_W 56
#define TL_HAM_HIT_H 40
#define TL_BACK_W 100                  /* submenu header title area (popX+1 .. popX+100) = back */

typedef struct { int sw, sh, popX, popY, hamHitX, hamHitY; } TlGeo;
static TlGeo tl_geo = {320, 240, 116, 22, 320 - TL_HAM_HIT_W, 240 - TL_HAM_HIT_H};

static inline void tl_setLayout(bool portrait) {
  if (portrait) { tl_geo.sw = 240; tl_geo.sh = 320; tl_geo.popX = 36;  tl_geo.popY = 101; }
  else          { tl_geo.sw = 320; tl_geo.sh = 240; tl_geo.popX = 116; tl_geo.popY = 22; }
  tl_geo.hamHitX = tl_geo.sw - TL_HAM_HIT_W;    /* bottom-right corner, 56x40 */
  tl_geo.hamHitY = tl_geo.sh - TL_HAM_HIT_H;
}
#define TL_POP_X (tl_geo.popX)
#define TL_POP_Y (tl_geo.popY)
#define TL_POP_SEP_Y (tl_geo.popY + TL_POP_HDR)
#define TL_X_X (tl_geo.popX + TL_POP_W - 4 - TL_X_SIZE)
#define TL_X_Y (tl_geo.popY + TL_X_INSET)
#define TL_HAM_HIT_X (tl_geo.hamHitX)
#define TL_HAM_HIT_Y (tl_geo.hamHitY)

#define TL_RELEASE_MS 45u              /* no pressed sample for this long = finger lifted */
#define TL_OPEN_GRACE_MS 250u          /* new presses right after the menu opened are bounce */
#define TL_LONG_CAL_MS 2500u           /* hold the hamburger corner: start calibration directly */

static inline bool tl_inHamburger(int x, int y) { return x >= TL_HAM_HIT_X && y >= TL_HAM_HIT_Y; }
static inline bool tl_inCloseX(int x, int y) {
  return x >= TL_X_X && x < TL_X_X + TL_X_SIZE && y >= TL_X_Y && y < TL_X_Y + TL_X_SIZE;
}
#define TL_BMINUS_X (tl_geo.popX + TL_BMINUS_DX)
#define TL_BPLUS_X (tl_geo.popX + TL_BPLUS_DX)
#define TL_BTN_Y TL_X_Y
static inline bool tl_inBox(int x, int y, int bx, int by) {
  return x >= bx && x < bx + TL_BTN_SIZE && y >= by && y < by + TL_BTN_SIZE;
}
static inline bool tl_inBrightMinus(int x, int y) { return tl_inBox(x, y, TL_BMINUS_X, TL_BTN_Y); }
static inline bool tl_inBrightPlus(int x, int y) { return tl_inBox(x, y, TL_BPLUS_X, TL_BTN_Y); }
static inline bool tl_inBack(int x, int y) {
  return tl_menuLevel != TL_LVL_TOP && x > TL_POP_X && x <= TL_POP_X + TL_BACK_W && y > TL_POP_Y && y < TL_POP_SEP_Y;
}
static inline bool tl_inPopup(int x, int y) {
  return x >= TL_POP_X && x < TL_POP_X + TL_POP_W && y >= TL_POP_Y && y < TL_POP_Y + TL_POP_H;
}
static inline int tl_rowTop(int row) { return TL_POP_SEP_Y + TL_ROWS_DY + row * TL_POP_ROW_H; }

static inline int tl_popupRow(int x, int y) {
  if (x <= TL_POP_X || x >= TL_POP_X + TL_POP_W - 1) return -1;
  if (y <= TL_POP_SEP_Y || y >= TL_POP_Y + TL_POP_H - 1) return -1;
  int i = y - (tl_rowTop(0) - 1);
  i = (i < 0) ? 0 : i / TL_POP_ROW_H;
  if (i >= TL_POP_ITEMS) return -1;   /* v18.1 restructure: empty space below a short list (Appearance 2 rows, System 3) is not a row */
  return i;
}

static inline long tl_mapAxis(long raw, long r0, long r1, int s0, int s1) {
  if (r1 == r0) return s0;
  return (long)s0 + (raw - r0) * (long)(s1 - s0) / (r1 - r0);
}
static inline long tl_clampL(long v, long lo, long hi) { return v < lo ? lo : (v > hi ? hi : v); }
#ifndef HZ_TOUCH_RAW_X0   /* v17: per-board values come from board_config.h; these are the CYD numbers */
#define HZ_TOUCH_RAW_X0 200
#define HZ_TOUCH_RAW_X1 3700
#define HZ_TOUCH_RAW_Y0 240
#define HZ_TOUCH_RAW_Y1 3800
#endif
static inline void tl_mapRawDefault(int rx, int ry, int* sx, int* sy) {
  *sx = (int)tl_clampL(tl_mapAxis(ry, HZ_TOUCH_RAW_X0, HZ_TOUCH_RAW_X1, 0, 320), 0, 319);
  *sy = (int)tl_clampL(tl_mapAxis(rx, HZ_TOUCH_RAW_Y0, HZ_TOUCH_RAW_Y1, 0, 240), 0, 239);
}

// ---- rounded speech-bubble corners ----
static inline int tl_cornerInset(int row, int h, int r) {
  int rr = (row < r) ? row : ((row >= h - r) ? (h - 1 - row) : r);
  if (rr >= r) return 0;
  double dy = r - (rr + 0.5);
  double dx = sqrt((double)r * r - dy * dy);
  int ins = (int)ceil(r - dx - 0.5);
  return ins < 0 ? 0 : ins;
}

// ---- touch state machine (all coordinates are UI coordinates of the current step) ----
typedef enum { TL_EV_NONE, TL_EV_OPEN_MENU, TL_EV_PICK_ROW, TL_EV_CLOSE_MENU,
               TL_EV_DRAG_START, TL_EV_DRAG_MOVE, TL_EV_DRAG_END, TL_EV_LONG_CAL,
               TL_EV_BRIGHT_DOWN, TL_EV_BRIGHT_UP, TL_EV_BACK } TlEv;
typedef struct { TlEv ev; int row; int x; int y; } TlOut;
typedef enum { TL_A_NONE, TL_A_IGNORE, TL_A_MENU, TL_A_DRAG, TL_A_OPENED, TL_A_PENDING } TlAct;

typedef struct {
  bool (*hitSprite)(int, int);
  bool pressed;
  TlAct act;
  uint32_t pressMs, lastDownMs, menuOpenedAt;
  bool longFired;
  bool graceAtPress;
  int n;
  int px[8], py[8];
} TlTouch;

static inline void tl_reset(TlTouch* s) { s->pressed = false; s->act = TL_A_NONE; s->n = 0; }
static inline void tl_init(TlTouch* s, bool (*hs)(int, int)) {
  s->hitSprite = hs; s->pressed = false; s->act = TL_A_NONE; s->pressMs = s->lastDownMs = 0;
  s->longFired = false; s->n = 0;
  s->menuOpenedAt = (uint32_t)0 - TL_OPEN_GRACE_MS;   /* "long ago" */
}
static inline void tl_push(TlTouch* s, int x, int y) { s->px[s->n & 7] = x; s->py[s->n & 7] = y; s->n++; }
static inline int tl_median8(const int* v, int n) {
  int t[8] = {0};
  for (int i = 0; i < n; i++) t[i] = v[i];
  for (int i = 1; i < n; i++) { int k = t[i], j = i - 1; while (j >= 0 && t[j] > k) { t[j + 1] = t[j]; j--; } t[j + 1] = k; }
  return t[n / 2];
}
static inline void tl_median(const TlTouch* s, int* x, int* y) {
  int c = s->n < 8 ? s->n : 8;
  if (c == 0) { *x = *y = 0; return; }
  int skip = (s->n >= 5 && s->n <= 8) ? 2 : 0;
  *x = tl_median8(s->px + skip, c - skip); *y = tl_median8(s->py + skip, c - skip);
}

static inline void tl_decide(TlTouch* s, uint32_t now, TlOut* o) {
  int mx, my; tl_median(s, &mx, &my);
  o->x = mx; o->y = my;
  if (tl_inHamburger(mx, my)) { s->act = TL_A_OPENED; s->menuOpenedAt = now; o->ev = TL_EV_OPEN_MENU; }
  else if (s->hitSprite && s->hitSprite(mx, my)) { s->act = TL_A_DRAG; o->ev = TL_EV_DRAG_START; }
  else s->act = TL_A_IGNORE;
}

static inline TlOut tl_step(TlTouch* s, bool down, int x, int y, uint32_t now, bool menuOpen) {
  TlOut o; o.ev = TL_EV_NONE; o.row = -1; o.x = x; o.y = y;
  if (down) {
    s->lastDownMs = now;
    if (!s->pressed) {
      s->pressed = true; s->pressMs = now; s->n = 0; s->longFired = false;
      s->graceAtPress = (now - s->menuOpenedAt < TL_OPEN_GRACE_MS);
      tl_push(s, x, y);
      s->act = menuOpen ? TL_A_MENU : TL_A_PENDING;
      return o;
    }
    tl_push(s, x, y);
    if (s->act == TL_A_PENDING && (s->n >= 5 || now - s->pressMs >= 40)) { tl_decide(s, now, &o); return o; }
    if (s->act == TL_A_DRAG) o.ev = TL_EV_DRAG_MOVE;
    else if (s->act == TL_A_OPENED && !s->longFired && now - s->pressMs >= TL_LONG_CAL_MS && tl_inHamburger(x, y)) {
      s->longFired = true; o.ev = TL_EV_LONG_CAL;
    }
    return o;
  }
  if (!s->pressed) return o;
  if (now - s->lastDownMs < TL_RELEASE_MS) return o;
  s->pressed = false;
  TlAct a = s->act; s->act = TL_A_NONE;
  tl_median(s, &o.x, &o.y);
  if (a == TL_A_PENDING) {
    s->act = TL_A_PENDING; tl_decide(s, now, &o);
    a = s->act; s->act = TL_A_NONE;
    if (a == TL_A_OPENED) s->menuOpenedAt = now;
    if (a == TL_A_DRAG) o.ev = TL_EV_NONE;
    return o;
  }
  if (a == TL_A_OPENED) { s->menuOpenedAt = now; return o; }
  if (a == TL_A_DRAG) { o.ev = TL_EV_DRAG_END; return o; }
  if (a == TL_A_MENU && menuOpen) {
    if (s->graceAtPress && tl_inHamburger(o.x, o.y)) return o;   /* bounce of the opening touch */
    if (!tl_inPopup(o.x, o.y)) { o.ev = TL_EV_CLOSE_MENU; return o; }   /* v18.1: tap outside the popup = close (like the X) */
    if (tl_inCloseX(o.x, o.y)) { o.ev = TL_EV_CLOSE_MENU; return o; }   /* the only close */
    if (tl_inBrightMinus(o.x, o.y)) { o.ev = TL_EV_BRIGHT_DOWN; return o; }   /* v17 dimmer */
    if (tl_inBrightPlus(o.x, o.y)) { o.ev = TL_EV_BRIGHT_UP; return o; }
    if (tl_inBack(o.x, o.y)) { o.ev = TL_EV_BACK; return o; }   /* v18: submenu header title = back */
    int row = tl_popupRow(o.x, o.y);
    if (row >= 0) { o.ev = TL_EV_PICK_ROW; o.row = row; }
    /* else: outside, header strip beside the X, or the hamburger -> nothing, menu stays open */
  }
  return o;
}

#endif
