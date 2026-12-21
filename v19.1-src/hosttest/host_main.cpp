// Host render test for Hellzgate CYD v19: runs the firmware's own v19_draw.h on a fake framebuffer.
#include "Arduino.h"
#include "fake_tft.h"
FakeTFT tft;
#include "../src/Hellzgate_CYD_Display_v19_1/leprechaun_sprite.h"
#include "../src/Hellzgate_CYD_Display_v19_1/v18_sprites.h"
#include "../src/Hellzgate_CYD_Display_v19_1/v19_santa_sprite.h"   // v19.1
#include "../src/Hellzgate_CYD_Display_v19_1/v18_bg.h"
#include "/home/box/Arduino/libraries/TFT_eSPI/Fonts/glcdfont.c"
#include "/home/box/Arduino/libraries/TFT_eSPI/Fonts/Font16.c"
#include "ino_defs.h"          // extracted verbatim from the .ino by run.sh (NEON[], CHAR_*, charSprite, colors)
#include "../src/Hellzgate_CYD_Display_v19_1/v19_draw.h"
#include <string>

static V19Status sample(int variant) {
  V19Status st; memset(&st, 0, sizeof st);
  st.uptime = 754 + variant * 3; st.hotspot = true; st.fan = false; st.wifiBle = true;
  st.haveSession = true; strcpy(st.name, "wardrive1"); st.running = variant != 2; st.seconds = 750 + variant * 3; st.records = 1234 + variant * 57;
  st.haveGnss = true; st.fix = variant != 3; strcpy(st.lat, "40.24"); strcpy(st.lon, "-75.65"); st.sats = 9;
  st.haveCard = true; st.mounted = true; st.rows = 1234 + variant * 57; st.saved = 1200; st.errors = 0; st.freeMb = 29;
  st.haveCounts = true; st.total = 321 + variant; st.unique = 210; st.ident = 88; st.ap = 120; st.ble = 80; st.client = 10; st.g24 = 90; st.g5 = 30;
  st.haveNodes = true; st.nNodes = 9; st.up = 9; st.shown = 9;
  for (int n = 0; n < 9; n++) { st.node[n].id = n + 1; strcpy(st.node[n].state, "up"); st.node[n].records = 1000 * (n + 1) + (n == 4 ? variant * 11 : 0); st.node[n].lost = n; }
  if (variant == 2) { strcpy(st.node[7].state, "down"); st.up = 8; }
  return st;
}
static void chrome(bool P) { const int hx = P ? 211 : 292, hy = P ? 300 : 221; v19DrawHamburger(hx, hy, 24, 16); v19DrawBatteryIcon(hx, hy, 100); }
static void full(int c, int theme, bool P, int variant) {
  tft.setSize(P ? 240 : 320, P ? 320 : 240);
  charIndex = c; colorIndex = theme; v19ApplyTheme();
  for (int i = 0; i < V19_MAX; i++) v19ClearSlot(v19Cur[i]);
  V19Status st = sample(variant);
  int hl = v19BuildDashboard(st);
  v19CommitFull(hl, true);
  chrome(P);
  if (c == CHAR_LEP) v19DrawLeprechaun(0, v19LepX(), v19LepY(), 32);
}
int main(int argc, char** argv) {
  const char* out = argc > 1 ? argv[1] : "out";
  const char* names[4] = { "punk", "original_leprechaun", "evil_leprechaun", "night_raven" };
  const int themes[4] = { 2, 0, 5, 3 }; const char* tn[4] = { "pink", "green", "red", "purple" };
  char p[256]; int bad = 0;
  for (int c = 0; c < 4; c++) for (int o = 0; o < 2; o++) for (int t = 0; t < 4; t++) {
    full(c, themes[t], o == 1, 0);
    snprintf(p, sizeof p, "%s/fw_%s_%s_%s.raw", out, names[c], o ? "portrait" : "landscape", tn[t]); tft.save(p);
  }
  // incremental path: draw variant 0, then update slots to variant v; must equal a fresh full draw of variant v
  for (int c = 0; c < 4; c++) for (int o = 0; o < 2; o++) for (int v = 1; v <= 3; v++) {
    const bool P = o == 1;
    full(c, V19_CHAR_THEME[c], P, 0);
    V19Status st = sample(v);
    int hl = v19BuildDashboard(st);
    if (hl != v19Hline) { printf("hline moved\n"); bad++; }
    for (int i = 0; i < V19_MAX; i++) { int a, b, cc, d; v19UpdateSlot(i, v19New[i], true, a, b, cc, d); }
    std::vector<uint16_t> inc = tft.fb;
    full(c, V19_CHAR_THEME[c], P, v);
    long diff = 0; for (size_t k = 0; k < inc.size(); k++) diff += inc[k] != tft.fb[k];
    printf("incremental %s %s v%d: %ld px differ from a full redraw\n", names[c], P ? "portrait" : "landscape", v, diff);
    if (diff) bad++;
    if (v == 2) { snprintf(p, sizeof p, "%s/fw_%s_%s_variant2.raw", out, names[c], P ? "portrait" : "landscape"); tft.save(p); }
  }
  // v19.1: Evil Santa Claus in every theme color, both orientations
  for (int o = 0; o < 2; o++) for (int th = 0; th < 7; th++) {
    const char* tn7[7] = { "green", "orange", "pink", "purple", "blue", "red", "white" };
    full(CHAR_SANTA, th, o == 1, 0);
    snprintf(p, sizeof p, "%s/fw_evil_santa_%s_%s.raw", out, o ? "portrait" : "landscape", tn7[th]); tft.save(p);
  }
  // status screen + mood label
  for (int o = 0; o < 2; o++) {
    tft.setSize(o ? 240 : 320, o ? 320 : 240); charIndex = CHAR_RAVEN; colorIndex = 3; v19ApplyTheme();
    for (int i = 0; i < V19_MAX; i++) v19ClearSlot(v19Cur[i]);
    v19BuildMessage("ERROR: cannot join hellzgate\nHotspot off? Hold M1 BOOT ~1 s.\nRetrying...");
    v19CommitFull(-1, true); chrome(o);
    snprintf(p, sizeof p, "%s/fw_status_%s.raw", out, o ? "portrait" : "landscape"); tft.save(p);
    full(CHAR_EVIL, 5, o, 0);
    V19Slot ns; v19ClearSlot(ns); v19SetRight(ns, tft.width(), o ? 225 : 197, V19V "EVIL TWIN");
    int a, b, cc, d; v19UpdateSlot(V19_MOOD, ns, true, a, b, cc, d);
    snprintf(p, sizeof p, "%s/fw_mood_%s.raw", out, o ? "portrait" : "landscape"); tft.save(p);
  }
  printf("host test done, %d failures\n", bad);
  return bad ? 1 : 0;
}
