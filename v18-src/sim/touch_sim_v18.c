// touch_sim_v18.c -- host test of touch_logic.h v18 geometry (tap zones per menu level, header buttons, back)
#include <stdio.h>
#include "../Hellzgate_CYD_Display_leprechaun_v18/touch_logic.h"
static int fails = 0;
static bool noSprite(int x, int y) { (void)x; (void)y; return false; }
static TlOut tap(TlTouch* s, int x, int y, uint32_t* t, bool menuOpen) {
  TlOut o = {TL_EV_NONE, -1, 0, 0}, r;
  for (int i = 0; i < 6; i++) { r = tl_step(s, true, x, y, *t, menuOpen); if (r.ev != TL_EV_NONE) o = r; *t += 10; }
  for (int i = 0; i < 8; i++) { r = tl_step(s, false, 0, 0, *t, menuOpen); if (r.ev != TL_EV_NONE) o = r; *t += 10; }
  *t += 400; return o;
}
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)
int main(void) {
  TlTouch s; tl_init(&s, noSprite); uint32_t t = 1000;
  for (int portrait = 0; portrait < 2; portrait++) {
    tl_setLayout(portrait);
    int ox = TL_POP_X - 116, oy = TL_POP_Y - 22;   /* offset from the landscape mockup coordinates */
    TlOut o = tap(&s, tl_geo.sw - 10, tl_geo.sh - 10, &t, false);
    CHECK(o.ev == TL_EV_OPEN_MENU, "open p%d", portrait);
    /* top level: 7 rows, 26 px pitch, rows start y 51 (landscape) */
    tl_menuLevel = TL_LVL_TOP;
    for (int r = 0; r < 7; r++) {
      int y0 = 50 + r * 26, y1 = y0 + 24;
      o = tap(&s, 200 + ox, y0 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "top p%d row %d top edge y%d got ev%d row%d", portrait, r, y0, o.ev, o.row);
      o = tap(&s, 200 + ox, y1 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "top p%d row %d bottom edge y%d got row%d", portrait, r, y1, o.row);
    }
    o = tap(&s, 60 + 116 + ox, 30 + oy, &t, true); CHECK(o.ev == TL_EV_NONE, "top-level header title does nothing");
    o = tap(&s, 228 + ox, 34 + oy, &t, true); CHECK(o.ev == TL_EV_BRIGHT_DOWN, "minus");
    o = tap(&s, 276 + ox, 34 + oy, &t, true); CHECK(o.ev == TL_EV_BRIGHT_UP, "plus");
    o = tap(&s, 301 + ox, 34 + oy, &t, true); CHECK(o.ev == TL_EV_CLOSE_MENU, "X");
    /* Colors: notes zones 49-71, 72-94, ... < Back 210-232 */
    tl_menuLevel = TL_LVL_COLORS;
    for (int r = 0; r < 8; r++) {
      int y0 = 49 + r * 23, y1 = y0 + 22;
      o = tap(&s, 200 + ox, y0 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "colors p%d row %d y%d got %d", portrait, r, y0, o.row);
      o = tap(&s, 200 + ox, y1 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "colors p%d row %d y%d got %d", portrait, r, y1, o.row);
    }
    o = tap(&s, 150 + ox, 35 + oy, &t, true); CHECK(o.ev == TL_EV_BACK, "colors back");
    /* Character: notes zones 50-93, 95-138, 140-183, 185-228 */
    tl_menuLevel = TL_LVL_CHAR;
    for (int r = 0; r < 4; r++) {
      int y0 = 50 + r * 45, y1 = y0 + 43;
      o = tap(&s, 200 + ox, y0 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "char p%d row %d y%d got %d", portrait, r, y0, o.row);
      o = tap(&s, 200 + ox, y1 + oy, &t, true); CHECK(o.ev == TL_EV_PICK_ROW && o.row == r, "char p%d row %d y%d got %d", portrait, r, y1, o.row);
    }
    o = tap(&s, 150 + ox, 35 + oy, &t, true); CHECK(o.ev == TL_EV_BACK, "char back");
    o = tap(&s, 228 + ox, 34 + oy, &t, true); CHECK(o.ev == TL_EV_BRIGHT_DOWN, "char minus not back");
    o = tap(&s, 50 + ox, 120 + oy, &t, true); CHECK(o.ev == TL_EV_NONE, "outside panel: nothing (sticky menu)");
    tl_menuLevel = TL_LVL_TOP;
  }
  printf(fails ? "SIM FAILED (%d)\n" : "SIM PASSED\n", fails);
  return fails != 0;
}
