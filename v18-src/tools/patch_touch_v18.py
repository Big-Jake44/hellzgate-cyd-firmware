
import re
p='/workspace/cyd-v18/Hellzgate_CYD_Display_leprechaun_v18/touch_logic.h'
s=open(p).read()
a=s.index('#define TL_POP_W 142'); b=s.index('static inline long tl_mapAxis')
new = r'''/* v18 popup (mockups /workspace/cyd-punk/menu-v18/): 200x215 right-side panel, 26 px header strip
   (title + "-  NN%  +" dimmer + X), separator line, then the rows of the current level.
   Landscape x 116-315, y 22-236; portrait x 36-235, y 101-315. */
#define TL_POP_W 200
#define TL_POP_HDR 26                  /* header strip; separator at popY + 26 */
#define TL_POP_H 215
#define TL_LVL_TOP 0
#define TL_LVL_COLORS 1
#define TL_LVL_CHAR 2                  /* v18: Character submenu */
#define TL_TOP_ITEMS 7                 /* v18: Colors, Refresh, Reset, Rotate, Calibrate Touch, Deep Sleep, Character */
#define TL_TOP_ROW_H 26                /* v18: 7 rows x 26 px (mockup 6 x 30; Deep Sleep added -> tighter pitch) */
#define TL_COL_ITEMS 8                 /* 7 colors + Back */
#define TL_COL_ROW_H 23
#define TL_CHR_ITEMS 4                 /* Punk, The Leprechaun, Evil Leprechaun, Night Raven */
#define TL_CHR_ROW_H 45
#define TL_ROW_COLORS 0                /* top level rows */
#define TL_ROW_REFRESH 1
#define TL_ROW_RESET 2
#define TL_ROW_ROTATE 3
#define TL_ROW_CAL 4
#define TL_ROW_SLEEP 5                 /* v18: Deep Sleep (there is no Power Off item) */
#define TL_ROW_CHAR 6                  /* v18: Character > */
#define TL_ROW_BACK 7                  /* Colors submenu: rows 0..6 = colors, 7 = Back */
static int tl_menuLevel = TL_LVL_TOP;
#define TL_POP_ITEMS (tl_menuLevel == TL_LVL_COLORS ? TL_COL_ITEMS : (tl_menuLevel == TL_LVL_CHAR ? TL_CHR_ITEMS : TL_TOP_ITEMS))
#define TL_POP_ROW_H (tl_menuLevel == TL_LVL_COLORS ? TL_COL_ROW_H : (tl_menuLevel == TL_LVL_CHAR ? TL_CHR_ROW_H : TL_TOP_ROW_H))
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
static inline int tl_rowTop(int row) { return TL_POP_SEP_Y + TL_ROWS_DY + row * TL_POP_ROW_H; }

static inline int tl_popupRow(int x, int y) {
  if (x <= TL_POP_X || x >= TL_POP_X + TL_POP_W - 1) return -1;
  if (y <= TL_POP_SEP_Y || y >= TL_POP_Y + TL_POP_H - 1) return -1;
  int i = y - (tl_rowTop(0) - 1);
  i = (i < 0) ? 0 : i / TL_POP_ROW_H;
  if (i >= TL_POP_ITEMS) i = TL_POP_ITEMS - 1;
  return i;
}

'''
s=s[:a]+new+s[b:]
s=s.replace("TL_EV_BRIGHT_DOWN, TL_EV_BRIGHT_UP } TlEv;","TL_EV_BRIGHT_DOWN, TL_EV_BRIGHT_UP, TL_EV_BACK } TlEv;")
old="    if (tl_inBrightPlus(o.x, o.y)) { o.ev = TL_EV_BRIGHT_UP; return o; }\n"
assert old in s
s=s.replace(old, old+"    if (tl_inBack(o.x, o.y)) { o.ev = TL_EV_BACK; return o; }   /* v18: submenu header title = back */\n")
open(p,'w').write(s)
print('ok')
