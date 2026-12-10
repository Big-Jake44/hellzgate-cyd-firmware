// ============================================================================
// Hellzgate_CYD_Display.ino  v17  --  DRAFT, NOT TESTED ON HARDWARE
// One sketch for BOTH screens: 2.8" CYD ESP32-2432S028R (ILI9341_2, -DHZ_BOARD_CYD28=1) and 3.2" ESP32-32E
// E32R32P (ST7789, default). Per-board values: board_config.h. Build: build_v17.sh (both targets).
// v17 changes (from v16.1, Dec 10 2026):
//   * Menu cleanup: top level is exactly Colors >, Refresh, Reset, Rotate, Calibrate Touch (drawColorMenu()).
//     Colors opens a submenu (Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red, White, < Back).
//     Refresh closes the menu, repaints the screen and fetches /api/status right away (menuRefresh()).
//     Reset needs a second tap within 3 s and restores color, rotation, leprechaun position and brightness
//     defaults; touch calibration and the panel colour options are kept (menuReset()).
//     No spam / evil-twin menu options (there were none in code; the detection alerts are unchanged).
//   * Screen dimmer: "-  NN%  +" boxes in the menu's header strip, left of the X, on both levels.
//     5 % steps, 20..100 %, LEDC PWM on the board's backlight pin, saved in NVS key "bl" (setBrightness()).
//   * Leprechaun default moved left (x 198 -> 140) and kept out of the hamburger corner (clampSpritePos()).
//   * Eye pulse slowed a little: 1400 ms -> 1800 ms cycle (EYE_PULSE_MS).
// ----------------------------------------------------------------------------
// (v16.1 header follows)
// ESP32-32E 3.2" (LCDwiki/Hosyond E32R32P, ST7789P3 240x320, shared-bus XPT2046) PORT of v16.1.
//   Board switch: board_config.h (default = E32R32P; -DHZ_BOARD_CYD28=1 builds the original 2.8" CYD again).
//   TFT_eSPI setup: User_Setup_E32R32P.h (ST7789, BGR, backlight IO27, TOUCH_CS 33) / User_Setup_CYD28.h.
//   Port changes are marked "ESP32E:" below; see ESP32E_PORT_NOTES.md.
// v16.1 changes (from v16):
//   * The UI font color now follows the color selected in the hamburger menu (it was forced to
//     TFT_WHITE in every theme). Neon green -> green text, orange -> orange, ..., HZ Red -> HZ red text.
//     Header, status/GPS lines, node table, divider, footer, hamburger, menu frame, X, Rotate /
//     Calibrate labels and the calibration screens all use COL_FG, which applyColor() now sets from
//     the selected NEON[] entry.
//   * WHITE added as a seventh selectable color (menu row 6, saved color index 6; indices 0..5 unchanged).
//     It is no longer the forced default (the default is still neon green). The menu has 9 rows now
//     (7 colors, Rotate, Calibrate Touch) and the popup is 12 px taller, anchored at the same bottom edge.
//   * Leprechaun drawing, HZ/eye colors, eye pulse and the Rotate / portrait / sticky-menu behavior are unchanged.
// v16 changes (from v15):
//   * Leprechaun sprite regenerated (leprechaun_sprite.h): the whole hat is 10 px lower (brim just
//     above the ears, slightly over the eyebrows) and the shamrock is replaced by the HZ logo
//     (221-pixel mask), 3 px further down on the crown. HZ and eyes are recolored at runtime:
//       HZ Red theme (color index 5): HZ 0xF804, red eyes (255,0,33) / highlight (255,71,95)
//       every other theme:            HZ white,  green eyes (90,255,41) / highlight (231,255,165)
//   * Eye pulse: smooth cosine glow -> dim -> glow, 1.4 s cycle, dim = 45 % brightness, bright adds
//     a 2 px halo. Only the 34x9 eye box is repainted (every 40 ms, only when the level changed).
//   * Speech bubble lower (tail tip 3 px above the crown, as in the approved mockup); the sprite blit
//     is clipped to the rows/columns that can hold art, so it never paints black over the bubble.
//   * (v16, superseded in v16.1: the UI is no longer forced white) White UI: header, status/GPS lines, node table, divider, footer, hamburger, menu frame and
//     calibration screens are white in every theme. The theme drives the leprechaun's HZ/eyes and
//     the menu's selection marker; menu labels keep their own colors.
//   * Menu: 8 rows (5 neon colors, HZ Red, Rotate, Calibrate Touch) under a 27 px header with a
//     20x20 X box in the upper-right. The menu stays open after a color or Rotate tap and closes
//     only via the X (Calibrate Touch is full-screen, so it closes the menu, per MENU_PLAN.txt).
//   * Rotate: each tap turns the screen 90 deg clockwise (landscape, portrait, landscape flipped,
//     portrait flipped), saved in NVS key "rot". Portrait reflows: info on top, leprechaun pinned
//     to the bottom-left, 2-line footer + hamburger beside him, popup rising from the bottom.
//   * Touch is remapped per orientation from the landscape-calibrated coordinates (touch_logic.h).
//     Calibrate Touch always runs in landscape (step 0) and the orientation is restored afterwards.
//   * Networking, /api/status fetch, device sniffing and SD logging are unchanged from v15.
// v15 changes (from v14):
//   * New selectable color "HZ Red" (neon red, RGB 255,0,32 = RGB565 0xF804) added as the
//     sixth color, appended after Neon Blue so saved color indices 0..4 are unchanged.
//     The menu is now 7 rows (6 colors + Calibrate Touch, still last); popup moved up
//     12 px (touch_logic.h) so it still fits the 320x240 screen. Nothing else changed.
// v14 changes (from v13):
//   * Menu taps: the default raw->screen touch mapping had X and Y swapped (see
//     touch_logic.h), so taps on the left-hand popup were evaluated as "outside" and
//     closed the menu. Fixed; touch state machine moved to touch_logic.h (host-tested),
//     rows are picked before any close logic, row flash feedback, serial touch debug,
//     hold the hamburger 2.5 s to start Calibrate Touch directly.
//   * Speech bubble has rounded corners (radius 5), same size/colors/text/tail.
// v13 changes (from v12):
//   * Stability: HTTP runs in its own task with 2.5 s connect/read timeouts, Wi-Fi
//     (re)join is a non-blocking state machine, all-channel scans only every 45 s
//     while joined (and never during an HTTP fetch or a join), seen-MAC cache so
//     repeat packets skip the SPIFFS OUI lookup and SD writes, fallback page text
//     is temporary (status keeps being polled and the normal screen comes back),
//     and a 20 s task watchdog restarts the board if the loop or fetch task hangs.
//   * Touch: Z-pressure check + median of 5 samples, release debounce, menu taps
//     act on release, bigger hamburger hit area that wins over the sprite.
//   * 120x120 leprechaun drawn natively, real three-leaf shamrock, row-run drawing.
// CYD ESP32-2432S028R (2USB variant, ST7789 320x240), landscape.
// Core: esp32:esp32 2.0.17, TFT_eSPI 2.5.43 (same User_Setup.h as the
// existing /workspace/cyd-hellzgate build: ST7789, MISO 12, MOSI 13, SCLK 14,
// CS 15, DC 2, RST -1, BL 21). Touch (XPT2046) is not used.
//
// What it does:
//   1. Joins the HellzGate master's hotspot as a Wi-Fi station
//      (SSID "hellzgate", password "hellzgate"), with reconnect logic.
//   2. Polls GET http://192.168.4.1/api/status (JSON).
//   3. Draws session / GNSS / SD card / seen-device counts / per-node table.
//   4. If /api/status fails or does not look like the expected JSON, falls
//      back to GET http://192.168.4.1/ and shows the stripped page text, the
//      same way the earlier hellzgate_cyd.ino did.
//
// ENDPOINT + FIELDS SOURCE (confirmed for the OPEN-SOURCE ESP-NOW BETA only):
//   github.com/Hellz0wnzJ00/hellzgate-espnow-cluster, firmware/main/web.c
//   (commit 9716f7c, 2026-12-05): routes "/", "/api/status" (GET, JSON),
//   and POST-only /api/start /api/stop /api/hotspot /api/scan /api/fan.
//   Keys parsed below are copied from build_status()/put_node() in web.c.
//   The production FullGate firmware is NOT published; if your C5 runs
//   production/beta-tester firmware, its API may differ -> see ADJUST lines.
//
// NOTE: /api/status does NOT list individual networks (no SSID/BSSID/channel/
// RSSI per network). Those only go to the SD card CSV (WigleWifi-1.6:
// MAC,SSID,AuthMode,FirstSeen,Channel,Frequency,RSSI,...) and serial output.
// So this display shows counts and node health, not a live AP list.
//
// Hotspot: in the tested FullGate builds the hotspot is OFF after boot.
// Hold M1's (master's) BOOT button ~1 s after it has booted to turn it on.
// ============================================================================
#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <Preferences.h>
#include <SPIFFS.h>
#include <SD.h>
#include <FS.h>
#include <esp_wifi.h>
#include <esp_task_wdt.h>
// Set to 1 if tapping Rotate turns the picture COUNTER-clockwise on your panel (see touch_logic.h).
#define HZ_ROTATE_CCW_PANEL 0
#include "board_config.h"   // ESP32E: board switch + pin table (v17: included first so touch_logic.h sees it)
#include "leprechaun_sprite.h"
#include "touch_logic.h"

// ---- ADJUST: hotspot credentials (defaults from Kconfig HG_WEB_SSID/PASS) ---
const char* WIFI_SSID = "hellzgate";
const char* WIFI_PASS = "hellzgate";
// ---- ADJUST: master address and JSON route (from web.c in the open beta) ----
const char* STATUS_URL = "http://192.168.4.1/api/status";
const char* PAGE_URL   = "http://192.168.4.1/";   // fallback: stripped HTML

// ESP32E: BL_PIN comes from board_config.h (CYD 21, E32R32P 27)
const unsigned long FETCH_INTERVAL_MS = 3000;   // web page itself polls every 2 s
const unsigned long WIFI_TIMEOUT_MS   = 15000;  // one join attempt (non-blocking)
const unsigned long WIFI_RETRY_MS     = 5000;
const uint16_t      HTTP_CONNECT_MS   = 2500;
const uint16_t      HTTP_READ_MS      = 2500;
const int           STATUS_FAILS_FOR_FALLBACK = 2;   // ~6 s of failed /api/status
const unsigned long PAGE_RETRY_MS     = 10000;  // fallback page at most every 10 s
const unsigned long SCAN_INTERVAL_UP_MS  = 45000; // all-channel scan while joined
const unsigned long SCAN_INTERVAL_OFF_MS = 8000;  // while not joined
const unsigned long SCAN_MAX_MS       = 10000;  // give up on a scan that never finishes
const int           WDT_TIMEOUT_S     = 20;
const int           MAX_NODES_SHOWN   = 28;     // 2 columns x 14 rows

TFT_eSPI tft = TFT_eSPI();

enum Mood { MOOD_IDLE, MOOD_CURIOUS, MOOD_EXCITED, MOOD_ALARM, MOOD_DEFEND };
struct ScanAp { String ssid; uint8_t bssid[6]; };


// Background stays black. Text color is one of seven presets (HZ Red added in v15, WHITE in v16.1),
// chosen from the touchscreen color menu. Default is neon green.
uint16_t COL_BG = 0x0000;
uint16_t COL_FG = 0x3FE2;

// XPT2046 touch pins. CYD: own SPI pins, bit-banged. E32R32P: shares the LCD bus (13/12/14), so the shared-bus
// build never touches T_CLK/T_MOSI/T_MISO and reads the controller through TFT_eSPI (TOUCH_CS in the setup file).
static const int T_CLK = HZ_T_CLK, T_MOSI = HZ_T_MOSI, T_MISO = HZ_T_MISO, T_CS = HZ_T_CS, T_IRQ = HZ_T_IRQ;
SPIClass sdSPI(HSPI);
Preferences prefs;

// ESP32E: panel options. The ST7789P3 IPS panel of the E32R32P is BGR and (measured by a third party on real hardware)
// does not want inversion; the vendor's own init code says the opposite for inversion (INVON). Since that cannot be
// settled without the board, both are stored in NVS and can be flipped with the BOOT-key "display check" (below).
bool hzInv = HZ_DEF_INVERT;
bool hzBgr = HZ_DEF_BGR;

// tft.setRotation() plus (E32R32P) the MADCTL colour-order bit chosen at runtime. The base values are what
// TFT_eSPI's ST7789_Rotation.h writes: 0 -> 0x00, 1 -> MX|MV, 2 -> MX|MY, 3 -> MV|MY (no CGRAM offsets on 240x320).
static void hzSetRotation(uint8_t r) {
  tft.setRotation(r);
#if HZ_PANEL_RUNTIME_OPTS
  static const uint8_t madBase[4] = {0x00, 0x60, 0xC0, 0xA0};
  tft.writecommand(0x36);
  tft.writedata((uint8_t)(madBase[r & 3] | (hzBgr ? 0x08 : 0x00)));
#endif
}

// Right after tft.init(): CYD keeps the v16.1 behaviour (invertDisplay(false)); E32R32P applies the stored option.
// (TFT_eSPI's ST7789 init always sends INVON, so this INVOFF/INVON call is what decides.)
static void hzApplyPanelOptions() {
#if HZ_PANEL_RUNTIME_OPTS
  hzInv = prefs.getBool("dinv", HZ_DEF_INVERT);
  hzBgr = prefs.getBool("dbgr", HZ_DEF_BGR);
  tft.invertDisplay(hzInv);
#else
  tft.invertDisplay(false);  // normal RGB565: black stays black, sprite colors stay as stored
#endif
}

#if HZ_PARK_UNUSED_PINS
// E32R32P: RGB LED is common anode (low = on) and the audio amplifier enable is active low: park both off.
static void hzParkUnusedPins() {
  pinMode(HZ_LED_R, OUTPUT); digitalWrite(HZ_LED_R, HIGH);
  pinMode(HZ_LED_G, OUTPUT); digitalWrite(HZ_LED_G, HIGH);
  pinMode(HZ_LED_B, OUTPUT); digitalWrite(HZ_LED_B, HIGH);
  pinMode(HZ_AMP_EN_N, OUTPUT); digitalWrite(HZ_AMP_EN_N, HIGH);
}
#endif

struct NeonChoice { const char* name; uint8_t r, g, b; };
const NeonChoice NEON[] = {
  {"NEON GREEN",  0x39, 0xFF, 0x14},
  {"NEON ORANGE", 0xFF, 0x5E, 0x00},
  {"NEON PINK",   0xFF, 0x2B, 0xD6},
  {"NEON PURPLE", 0xBF, 0x00, 0xFF},
  {"NEON BLUE",   0x00, 0xB7, 0xFF},
  {"HZ Red",      0xFF, 0x00, 0x20},   // appended: index 5, RGB565 0xF804
  {"WHITE",       0xFF, 0xFF, 0xFF},   // v16.1: appended: index 6, one selectable color (not forced)
};
const int NEON_COUNT = 7;
const int HZ_RED_INDEX = 5;
int colorIndex = 0;

// v16: rotate step 0..3 (see touch_logic.h), saved in NVS key "rot"
uint8_t rot = 0;
bool isPortrait() { return tl_isPortrait(rot); }

// v16: leprechaun runtime colors (set by applyColor)
uint16_t lepHzColor = 0xFFFF;
uint8_t eyeRGB[3] = {90, 255, 41};       // main eye color (palette index 7)
uint8_t eyeHiRGB[3] = {231, 255, 165};   // eye highlight (palette index 8)

bool menuOpen = false;

// Leprechaun position. Default is the lower-right, above the hamburger button.
const int16_t SPRITE_DEFAULT_X = HZ_SPRITE_DEFAULT_X;   // v17: 140 (was 198), see board_config.h
const int16_t SPRITE_DEFAULT_Y = HZ_SPRITE_DEFAULT_Y;   // bottom edge at y=219
int16_t spriteX = SPRITE_DEFAULT_X;
int16_t spriteY = SPRITE_DEFAULT_Y;
int16_t landSX = SPRITE_DEFAULT_X;   // v16: landscape position (NVS "sx"/"sy"); portrait is pinned
int16_t landSY = SPRITE_DEFAULT_Y;
bool draggingSprite = false;
int dragDX = 0;
int dragDY = 0;
const int SPRITE_PX = 120;      // 120x120 sprite drawn at scale 1
// v16: bubble lowered (v15: 34). Tail tip = sprite y + 8 = 3 px above the crown (row 11), the
// spot in the approved mockup. The firmware bubble is 29 px tall vs 27 px in the mockup art, so
// the body moved 14 px in firmware terms to land the tail where the 16 px mockup move put it.
const int BUBBLE_ABOVE = 20;
const int BUBBLE_W = 68;
const int BUBBLE_H = 29;
const int TEXT_SCALE_NUM = 6;
const int TEXT_SCALE_DEN = 5;

enum ShownKind { SHOWN_NONE, SHOWN_JSON, SHOWN_FALLBACK, SHOWN_STATUS };
ShownKind shownKind = SHOWN_NONE;
String shownText = "";

unsigned long lastFetch = 0;
unsigned long lastOkMs  = 0;
String lastShown = "";

// ----------------------------------------------------------------------------
// Tiny JSON helpers (no library needed). They only handle the flat
// "key":value shapes that web.c prints. Scope searches with [from,to) so
// duplicate key names in different objects ("records", "errors") don't clash.
// ----------------------------------------------------------------------------
int jFind(const String& j, const char* key, int from, int to) {
  String pat = String("\"") + key + "\":";
  int i = j.indexOf(pat, from);
  if (i < 0 || (to >= 0 && i >= to)) return -1;
  return i + pat.length();
}

// index just past the matching } or ] for the bracket at j[start]
int jEnd(const String& j, int start) {
  int depth = 0; bool inStr = false;
  for (int i = start; i < (int)j.length(); i++) {
    char c = j[i];
    if (inStr) { if (c == '\\') i++; else if (c == '"') inStr = false; continue; }
    if (c == '"') inStr = true;
    else if (c == '{' || c == '[') depth++;
    else if (c == '}' || c == ']') { if (--depth == 0) return i + 1; }
  }
  return -1;
}

// scope of an object/array value: sets from/to, returns false if missing
bool jScope(const String& j, const char* key, int& from, int& to, int pf = 0, int pt = -1) {
  int v = jFind(j, key, pf, pt);
  if (v < 0 || (j[v] != '{' && j[v] != '[')) return false;
  int e = jEnd(j, v);
  if (e < 0) return false;
  from = v; to = e;
  return true;
}

String jRaw(const String& j, const char* key, int from = 0, int to = -1) {
  int v = jFind(j, key, from, to);
  if (v < 0) return "";
  if (j[v] == '"') {
    String out;
    for (int i = v + 1; i < (int)j.length(); i++) {
      char c = j[i];
      if (c == '\\' && i + 1 < (int)j.length()) { out += j[++i]; continue; }
      if (c == '"') break;
      out += c;
    }
    return out;
  }
  int e = v;
  while (e < (int)j.length() && j[e] != ',' && j[e] != '}' && j[e] != ']') e++;
  String s = j.substring(v, e); s.trim();
  return s;   // number, 0/1, or null
}
long jNum(const String& j, const char* key, int from = 0, int to = -1) {
  return jRaw(j, key, from, to).toInt();
}

// ----------------------------------------------------------------------------
// Fallback text view (same logic as the existing hellzgate_cyd.ino)
// ----------------------------------------------------------------------------
String stripHtml(const String& in) {
  String out; out.reserve(in.length());
  bool inTag = false, inSkip = false;
  for (size_t i = 0; i < in.length(); i++) {
    char c = in[i];
    if (inTag) { if (c == '>') { inTag = false; out += ' '; } continue; }
    if (c == '<') {
      String t = in.substring(i + 1, i + 8); t.toLowerCase();
      if (t.startsWith("script") || t.startsWith("style")) inSkip = true;
      else if (t.startsWith("/script") || t.startsWith("/style")) inSkip = false;
      inTag = true; continue;
    }
    if (inSkip) continue;
    out += c;
  }
  out.replace("&nbsp;", " "); out.replace("&lt;", "<"); out.replace("&gt;", ">");
  out.replace("&quot;", "\""); out.replace("&#39;", "'"); out.replace("&amp;", "&");
  String res; res.reserve(out.length()); bool prev = true;
  for (size_t i = 0; i < out.length(); i++) {
    char c = out[i];
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { if (!prev) res += ' '; prev = true; }
    else { res += c; prev = false; }
  }
  res.trim();
  return res;
}


// ----------------------------------------------------------------------------
// Touch (XPT2046) and color menu
// ----------------------------------------------------------------------------
#if !HZ_TOUCH_SHARED_BUS
uint16_t touchRead(uint8_t cmd) {
  // Bit-banged so the hardware SPI buses stay free for the display and the SD card.
  digitalWrite(T_CS, LOW);
  for (int i = 7; i >= 0; i--) {
    digitalWrite(T_CLK, LOW);
    digitalWrite(T_MOSI, (cmd >> i) & 1);
    delayMicroseconds(1);
    digitalWrite(T_CLK, HIGH);
    delayMicroseconds(1);
  }
  uint16_t v = 0;
  for (int i = 0; i < 16; i++) {
    digitalWrite(T_CLK, LOW);
    delayMicroseconds(1);
    digitalWrite(T_CLK, HIGH);
    v = (uint16_t)((v << 1) | (digitalRead(T_MISO) ? 1 : 0));
    delayMicroseconds(1);
  }
  digitalWrite(T_CS, HIGH);
  return v >> 3;
}
#endif   // !HZ_TOUCH_SHARED_BUS

// v13: pressure (Z1/Z2) decides whether the screen is touched, then the median of
// five X/Y conversions is used. v12 took one sample and re-checked T_IRQ right after
// the conversions; PENIRQ can read high around a conversion, so real taps were dropped.
const int TOUCH_Z_MIN = 200;
const int TOUCH_SAMPLES = 5;

static uint16_t median5(uint16_t* v) {
  for (int i = 1; i < TOUCH_SAMPLES; i++) {
    uint16_t k = v[i]; int j = i - 1;
    while (j >= 0 && v[j] > k) { v[j + 1] = v[j]; j--; }
    v[j + 1] = k;
  }
  return v[TOUCH_SAMPLES / 2];
}

// ESP32E: four tiny primitives so readTouchRaw() below is the same code on both boards.
#if HZ_TOUCH_SHARED_BUS
// Shared bus: TFT_eSPI arbitrates it (CS_H on the LCD, SPI_MODE0 at SPI_TOUCH_FREQUENCY, T_CS low).
// getTouchRawZ() = 0xFFF + Z1 - Z2, the same value the bit-banged touchPressure() computes.
int touchPressure() { return (int)tft.getTouchRawZ(); }
static inline void hzTouchPowerDown() {}      // getTouchRawZ() already ends with a PD=00 (PENIRQ on) control byte
static inline void hzTouchDiscard() {}        // getTouchRaw() itself drops three conversions per axis
static inline void hzTouchSample(uint16_t& x, uint16_t& y) { tft.getTouchRaw(&x, &y); }   // 0xD0 = X, 0x90 = Y (same as 0xD1 / 0x91)
#else
int touchPressure() {
  int z1 = touchRead(0xB1);
  int z2 = touchRead(0xC1);
  return z1 + 4095 - z2;
}
static inline void hzTouchPowerDown() { touchRead(0xD0); }   // power down with PENIRQ enabled
static inline void hzTouchDiscard()   { touchRead(0xD1); }   // first conversion after switching inputs is noisy
static inline void hzTouchSample(uint16_t& x, uint16_t& y) { x = touchRead(0xD1); y = touchRead(0x91); }
#endif

bool readTouchRaw(uint16_t& rx, uint16_t& ry) {
#if HZ_TOUCH_SHARED_BUS
  bool irqLow = false;   // ESP32E: IO36 is input-only with no pull-up on this board; pressure alone decides
#else
  bool irqLow = digitalRead(T_IRQ) == LOW;
#endif
  int z = touchPressure();
  if (z < TOUCH_Z_MIN && !(irqLow && z >= TOUCH_Z_MIN / 3)) {
    hzTouchPowerDown();
    return false;
  }
  uint16_t xs[TOUCH_SAMPLES], ys[TOUCH_SAMPLES];
  hzTouchDiscard();    // first conversion after switching inputs is noisy; discard
  for (int i = 0; i < TOUCH_SAMPLES; i++) hzTouchSample(xs[i], ys[i]);
  int z2 = touchPressure();
  hzTouchPowerDown();
  if (z2 < TOUCH_Z_MIN / 2) return false;   // finger lifted during the read
  uint16_t mx = median5(xs), my = median5(ys);
  if (xs[TOUCH_SAMPLES - 2] - xs[1] > 250 || ys[TOUCH_SAMPLES - 2] - ys[1] > 250) return false;  // noisy edge of a press
  if (mx < 40 || mx > 4060 || my < 40 || my > 4060) return false;
  rx = mx;
  ry = my;
  return true;
}

bool touchCalOk = false;
bool touchCalSwap = false;
long touchCalX0 = 200, touchCalX1 = 3700;
long touchCalY0 = 240, touchCalY1 = 3800;
int touchCalSX0 = 0, touchCalSX1 = 320;
int touchCalSY0 = 0, touchCalSY1 = 240;

long mapTouchAxis(long raw, long raw0, long raw1, int scr0, int scr1) {
  if (raw1 == raw0) return scr0;
  return (long)scr0 + (raw - raw0) * (long)(scr1 - scr0) / (raw1 - raw0);
}

uint16_t lastRawX = 0, lastRawY = 0;
bool readTouch(int& sx, int& sy) {
  uint16_t rx, ry;
  if (!readTouchRaw(rx, ry)) return false;
  lastRawX = rx; lastRawY = ry;
  long x, y;
  if (touchCalOk) {
    long ax = touchCalSwap ? (long)ry : (long)rx;
    long ay = touchCalSwap ? (long)rx : (long)ry;
    x = mapTouchAxis(ax, touchCalX0, touchCalX1, touchCalSX0, touchCalSX1);
    y = mapTouchAxis(ay, touchCalY0, touchCalY1, touchCalSY0, touchCalSY1);
  } else {
    // v14: landscape rotation 1 on the CYD swaps the axes (screen X <- 0x90 reading,
    // screen Y <- 0xD0 reading). v9..v13 did not swap here, which broke every tap away
    // from the bottom-right corner until a calibration was saved.
    int dx, dy;
    tl_mapRawDefault(rx, ry, &dx, &dy);
    x = dx; y = dy;
  }
  if (x < 0) x = 0; if (x > 319) x = 319;
  if (y < 0) y = 0; if (y > 239) y = 239;
  // v16: (x,y) are canonical landscape coordinates (calibration applies here); convert them
  // to UI coordinates of the current rotate step.
  int ux, uy;
  tl_canonToUi(rot, (int)x, (int)y, &ux, &uy);
  sx = ux;
  sy = uy;
  return true;
}

int eyeLevelDrawn = -1;
void applyColor() {
  // v16.1: the UI font/line color is the selected menu color (white is just one of the choices).
  // The theme also recolors the leprechaun's HZ and eyes (unchanged from v16).
  COL_BG = TFT_BLACK;
  COL_FG = tft.color565(NEON[colorIndex].r, NEON[colorIndex].g, NEON[colorIndex].b);
  bool hzRed = (colorIndex == HZ_RED_INDEX);
  lepHzColor = hzRed ? 0xF804 : 0xFFFF;
  if (hzRed) { eyeRGB[0] = 255; eyeRGB[1] = 0;   eyeRGB[2] = 33;  eyeHiRGB[0] = 255; eyeHiRGB[1] = 71;  eyeHiRGB[2] = 95; }
  else       { eyeRGB[0] = 90;  eyeRGB[1] = 255; eyeRGB[2] = 41;  eyeHiRGB[0] = 231; eyeHiRGB[1] = 255; eyeHiRGB[2] = 165; }
  eyeLevelDrawn = -1;   // repaint the eyes on the next pulse tick
}

// Hamburger sits where the COLOR button was. The popup opens in the lower-left,
// below nodes 1-9 and left of the leprechaun's lower-right area.
int HAM_X = 292, HAM_Y = 221;          // v16: landscape; portrait (211,300). Set by applyLayout().
const int HAM_W = 24, HAM_H = 16;
// One column, labels drawn from font 1 at 6/5 so they are only a hair larger.
// Existing v9 one-column color list, plus HZ Red, plus Calibrate Touch as the last (seventh) row.
// v16: popup position depends on the orientation -> macros reading touch_logic.h's tl_geo.
#define POP_X TL_POP_X
#define POP_Y TL_POP_Y
const int POP_W = TL_POP_W, POP_H = TL_POP_H;
#define POP_ROW_H TL_POP_ROW_H     // v17: depends on the menu level (tl_menuLevel)
bool calibrating = false;
extern bool sdOk;

void drawColorButton() {
  if (menuOpen || calibrating) return;
  tft.fillRect(HAM_X - 2, HAM_Y - 1, HAM_W + 4, HAM_H + 2, COL_BG);
  tft.drawRoundRect(HAM_X, HAM_Y, HAM_W, HAM_H, 2, COL_FG);
  for (int i = 0; i < 3; i++) {
    tft.fillRect(HAM_X + 5, HAM_Y + 3 + i * 4, HAM_W - 10, 2, COL_FG);
  }
}

void drawFont1Scaled(const char* text, int x, int y, uint16_t color) {
  for (const char* p = text; *p; p++) {
    uint8_t c = (uint8_t)*p;
    for (int col = 0; col < 5; col++) {
      uint8_t bits = pgm_read_byte(&font[c * 5 + col]);
      for (int row = 0; row < 8; row++) {
        if ((bits & (1 << row)) == 0) continue;
        int x0 = x + (col * TEXT_SCALE_NUM) / TEXT_SCALE_DEN;
        int x1 = x + ((col + 1) * TEXT_SCALE_NUM) / TEXT_SCALE_DEN;
        int y0 = y + (row * TEXT_SCALE_NUM) / TEXT_SCALE_DEN;
        int y1 = y + ((row + 1) * TEXT_SCALE_NUM) / TEXT_SCALE_DEN;
        if (x1 <= x0) x1 = x0 + 1;
        if (y1 <= y0) y1 = y0 + 1;
        tft.fillRect(x0, y0, x1 - x0, y1 - y0, color);
      }
    }
    x += (6 * TEXT_SCALE_NUM + TEXT_SCALE_DEN - 1) / TEXT_SCALE_DEN;
  }
}

// v16 popup (MENU_PLAN.txt): 142x138 (v16.1) = 27 px header strip with the X box + separator +
// 9 rows. Landscape (6,94), portrait (96,147). The X box (20x20) is the only way to close it.
void drawCloseX() {
  const int bx = TL_X_X, by = TL_X_Y;
  tft.drawRect(bx, by, TL_X_SIZE, TL_X_SIZE, COL_FG);
  for (int k = 4; k < 16; k++) {
    tft.fillRect(bx + k, by + k, 2, 1, COL_FG);
    tft.fillRect(bx + k, by + 19 - k, 2, 1, COL_FG);
  }
}

// ---- v17 screen dimmer ------------------------------------------------------------------------
// LEDC PWM on BL_PIN (CYD IO21, E32R32P IO27; board_config.h). Attached after tft.init(), because TFT_eSPI's init
// does pinMode/digitalWrite on TFT_BL. Saved in NVS key "bl" (percent).
uint8_t blPct = HZ_BL_MAX_PCT;
static uint8_t hzClampBright(int p) {
  if (p < HZ_BL_MIN_PCT) p = HZ_BL_MIN_PCT;
  if (p > HZ_BL_MAX_PCT) p = HZ_BL_MAX_PCT;
  p = ((p + HZ_BL_STEP_PCT / 2) / HZ_BL_STEP_PCT) * HZ_BL_STEP_PCT;   // snap to 5 % steps
  return (uint8_t)p;
}
void applyBacklight() {
  const uint32_t maxDuty = (1u << HZ_BL_PWM_BITS) - 1;
  uint32_t duty = (blPct >= 100) ? (1u << HZ_BL_PWM_BITS) : (maxDuty * blPct + 50) / 100;   // 2^bits = fully on
  if (!HZ_BL_ACTIVE_HIGH) duty = (1u << HZ_BL_PWM_BITS) - duty;
  ledcWrite(HZ_BL_PWM_CH, duty);
}
void backlightBegin() {
  ledcSetup(HZ_BL_PWM_CH, HZ_BL_PWM_FREQ, HZ_BL_PWM_BITS);
  ledcAttachPin(BL_PIN, HZ_BL_PWM_CH);
  blPct = hzClampBright(prefs.getUChar("bl", HZ_BL_MAX_PCT));
  applyBacklight();
}
void drawBrightnessCtl();
void setBrightness(int pct, bool save) {
  uint8_t p = hzClampBright(pct);
  if (p == blPct) return;
  blPct = p;
  applyBacklight();
  if (save) prefs.putUChar("bl", blPct);
  if (menuOpen) drawBrightnessCtl();
}

// v17: header strip = [-] NN% [+]  ...  [X]. Same 20x20 boxes as the X (touch_logic.h TL_BMINUS_X / TL_BPLUS_X).
void drawBrightnessCtl() {
  const int by = TL_BTN_Y, mx = TL_BMINUS_X, px = TL_BPLUS_X, S = TL_BTN_SIZE;
  tft.fillRect(mx, by, px + S - mx, S, COL_BG);
  tft.drawRect(mx, by, S, S, COL_FG);
  tft.fillRect(mx + 5, by + 9, S - 10, 2, COL_FG);                  // minus
  tft.drawRect(px, by, S, S, COL_FG);
  tft.fillRect(px + 5, by + 9, S - 10, 2, COL_FG);                  // plus
  tft.fillRect(px + 9, by + 5, 2, S - 10, COL_FG);
  char b[8]; snprintf(b, sizeof b, "%u%%", (unsigned)blPct);
  int len = (int)strlen(b), w = len * ((6 * TEXT_SCALE_NUM + TEXT_SCALE_DEN - 1) / TEXT_SCALE_DEN);
  int cx = (mx + S + px) / 2;
  drawFont1Scaled(b, cx - w / 2, by + 5, COL_FG);
}

// ---- v17 menu ----------------------------------------------------------------------------------
const char* const TOP_LABELS[TL_TOP_ITEMS] = { "Colors  >", "Refresh", "Reset", "Rotate", "Calibrate Touch" };
bool resetArmed = false;            // Reset needs a second tap within RESET_CONFIRM_MS
unsigned long resetArmedAt = 0;
const unsigned long RESET_CONFIRM_MS = 3000;

const char* menuLabel(int row) {
  if (tl_menuLevel == TL_LVL_COLORS) return row < NEON_COUNT ? NEON[row].name : "<  Back";
  if (row == TL_ROW_RESET && resetArmed) return "Tap again: Reset";
  return (row >= 0 && row < TL_TOP_ITEMS) ? TOP_LABELS[row] : "";
}
uint16_t menuRowColor(int row) {
  if (tl_menuLevel == TL_LVL_COLORS && row < NEON_COUNT) return tft.color565(NEON[row].r, NEON[row].g, NEON[row].b);
  return COL_FG;
}
static inline int rowTextY(int row) { return tl_rowTop(row) + (POP_ROW_H - 10) / 2 + 1; }

void drawMenuRow(int row) {
  int y = tl_rowTop(row);
  tft.fillRect(POP_X + 1, y, POP_W - 2, POP_ROW_H, COL_BG);
  uint16_t c = menuRowColor(row);
  if (tl_menuLevel == TL_LVL_COLORS && row == colorIndex) tft.fillRect(POP_X + 3, rowTextY(row) + 1, 5, 8, c);   // current color
  drawFont1Scaled(menuLabel(row), POP_X + 11, rowTextY(row), c);
}

void drawColorMenu() {
  menuOpen = true;
  tft.fillRect(POP_X, POP_Y, POP_W, POP_H, COL_BG);
  tft.drawRect(POP_X, POP_Y, POP_W, POP_H, COL_FG);
  tft.drawFastHLine(POP_X, TL_POP_SEP_Y, POP_W, COL_FG);
  drawCloseX();
  drawBrightnessCtl();
  for (int i = 0; i < TL_POP_ITEMS; i++) drawMenuRow(i);
}

bool hitHamburger(int x, int y) { return tl_inHamburger(x, y); }

// v14: brief inverse flash of the picked row, then the action runs.
void flashRow(int row) {
  int y = tl_rowTop(row);
  uint16_t c = menuRowColor(row);
  tft.fillRect(POP_X + 1, y, POP_W - 2, POP_ROW_H, c);
  drawFont1Scaled(menuLabel(row), POP_X + 11, rowTextY(row), COL_BG);
  delay(140);
}

void redrawLastScreen();

void clampSpritePos() {
  // v16: portrait pins the leprechaun to the very bottom-left (feet on the last row), no drag.
  if (isPortrait()) { spriteX = 0; spriteY = tft.height() - SPRITE_PX; return; }
  // Keep the wider speech bubble on screen, not just the sprite.
  int overhang = (BUBBLE_W - SPRITE_PX + 1) / 2;
  if (overhang < 0) overhang = 0;
  if (spriteX < overhang) spriteX = overhang;
  if (spriteX > tft.width() - SPRITE_PX - overhang) spriteX = tft.width() - SPRITE_PX - overhang;
  if (spriteY < BUBBLE_ABOVE) spriteY = BUBBLE_ABOVE;
  if (spriteY > tft.height() - SPRITE_PX) spriteY = tft.height() - SPRITE_PX;
  // v17: never cover the hamburger. If the sprite reaches down into the hamburger's rows, keep its right
  // edge left of the hamburger hit zone (applies to old saved positions too, e.g. the v16 default x=198).
  if (spriteY + SPRITE_PX > TL_HAM_HIT_Y && spriteX + SPRITE_PX > TL_HAM_HIT_X - HZ_HAM_CLEAR_GAP)
    spriteX = TL_HAM_HIT_X - HZ_HAM_CLEAR_GAP - SPRITE_PX;
}

// v16: one place that applies the rotate step: TFT rotation, touch/menu geometry, hamburger
// and sprite position. Landscape steps use the v15 layout; portrait steps the bottom-pinned one.
bool lepDrawn = false;
void applyLayout() {
  hzSetRotation(tl_tftRotation(rot));
  tl_setLayout(isPortrait());
  lepDrawn = false;
  if (isPortrait()) {
    HAM_X = 211; HAM_Y = 300;
    clampSpritePos();
  } else {
    HAM_X = 292; HAM_Y = 221;
    spriteX = landSX; spriteY = landSY;
    clampSpritePos();
    landSX = spriteX; landSY = spriteY;
  }
}

void clearScreen() {
  tft.fillScreen(COL_BG);
  lepDrawn = false;
}

bool hitSprite(int x, int y) {
  if (isPortrait()) return false;         // v16: pinned in portrait, no drag
  if (hitHamburger(x, y)) return false;   // hamburger wins in its corner
  int overhang = (BUBBLE_W - SPRITE_PX + 1) / 2;
  if (overhang < 0) overhang = 0;
  int left = spriteX - overhang - 2;
  int right = spriteX + SPRITE_PX + overhang + 2;
  int top = spriteY - BUBBLE_ABOVE - 1;
  int bottom = spriteY + SPRITE_PX;
  return x >= left && x <= right && y >= top && y <= bottom;
}


int calStep = 0;          // 1..4 corners, 5 result message
bool calWaitRelease = false;
bool calCollecting = false;
uint32_t calSumX = 0, calSumY = 0;
uint16_t calSamples = 0;
uint16_t calRawX[4], calRawY[4];
unsigned long calResultAt = 0;
const int CAL_MARGIN = 18;
const int CAL_TX[4] = { CAL_MARGIN, 319 - CAL_MARGIN, 319 - CAL_MARGIN, CAL_MARGIN };
const int CAL_TY[4] = { CAL_MARGIN, CAL_MARGIN, 239 - CAL_MARGIN, 239 - CAL_MARGIN };
const char* CAL_MSG[4] = {
  "Tap the top-left corner",
  "Tap the top-right corner",
  "Tap the bottom-right corner",
  "Tap the bottom-left corner"
};

void drawCross(int x, int y) {
  tft.drawLine(x - 8, y, x + 8, y, COL_FG);
  tft.drawLine(x, y - 8, x, y + 8, COL_FG);
  tft.drawCircle(x, y, 5, COL_FG);
}

void drawCalPrompt(const char* msg) {
  clearScreen();
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(COL_FG, COL_BG);
  tft.drawString(msg, 160, 108);
  tft.setTextDatum(TL_DATUM);
  if (calStep >= 1 && calStep <= 4) drawCross(CAL_TX[calStep - 1], CAL_TY[calStep - 1]);
}

void saveTouchCalibration() {
  prefs.putBool("calok", true);
  prefs.putBool("calswap", touchCalSwap);
  prefs.putLong("cx0", touchCalX0);
  prefs.putLong("cx1", touchCalX1);
  prefs.putLong("cy0", touchCalY0);
  prefs.putLong("cy1", touchCalY1);
  prefs.putShort("cxt0", touchCalSX0);
  prefs.putShort("cxt1", touchCalSX1);
  prefs.putShort("cyt0", touchCalSY0);
  prefs.putShort("cyt1", touchCalSY1);
  if (sdOk) {
    File f = SD.open("/cyd_touch_cal.txt", FILE_WRITE);
    if (f) {
      f.printf("ok=1\nswap=%d\nx0=%ld\nx1=%ld\ny0=%ld\ny1=%ld\nsx0=%d\nsx1=%d\nsy0=%d\nsy1=%d\n",
               touchCalSwap ? 1 : 0, touchCalX0, touchCalX1, touchCalY0, touchCalY1,
               touchCalSX0, touchCalSX1, touchCalSY0, touchCalSY1);
      f.close();
    }
  }
}

bool computeTouchCalibration() {
  long leftX, rightX, topY, botY;
  long horizRx = labs(((long)calRawX[1] + calRawX[2]) / 2 - ((long)calRawX[0] + calRawX[3]) / 2);
  long horizRy = labs(((long)calRawY[1] + calRawY[2]) / 2 - ((long)calRawY[0] + calRawY[3]) / 2);
  touchCalSwap = horizRy > horizRx;
  if (!touchCalSwap) {
    leftX = ((long)calRawX[0] + calRawX[3]) / 2;
    rightX = ((long)calRawX[1] + calRawX[2]) / 2;
    topY = ((long)calRawY[0] + calRawY[1]) / 2;
    botY = ((long)calRawY[2] + calRawY[3]) / 2;
  } else {
    leftX = ((long)calRawY[0] + calRawY[3]) / 2;
    rightX = ((long)calRawY[1] + calRawY[2]) / 2;
    topY = ((long)calRawX[0] + calRawX[1]) / 2;
    botY = ((long)calRawX[2] + calRawX[3]) / 2;
  }
  if (labs(rightX - leftX) < 200 || labs(botY - topY) < 200) return false;
  touchCalX0 = leftX;
  touchCalX1 = rightX;
  touchCalY0 = topY;
  touchCalY1 = botY;
  touchCalSX0 = CAL_TX[0];
  touchCalSX1 = CAL_TX[1];
  touchCalSY0 = CAL_TY[0];
  touchCalSY1 = CAL_TY[2];
  touchCalOk = true;
  return true;
}

// v16: calibration always runs in landscape step 0 (setRotation(1), the same value in both the
// normal and the HZ_ROTATE_CCW_PANEL table). The raw->screen calibration is stored in those
// canonical landscape coordinates, so it stays valid for every orientation (the per-step remap
// is applied on top in readTouch). This is the safer choice: one set of corner targets, no
// inverse-mapped crosshairs that could be wrong if a panel rotates the other way. The saved
// orientation is restored when calibration ends. Calibration closes the menu (MENU_PLAN 5).
void startTouchCalibration() {
  calibrating = true;
  menuOpen = false;
  tl_menuLevel = TL_LVL_TOP;
  resetArmed = false;
  hzSetRotation(1);
  calStep = 1;
  calWaitRelease = true;
  calCollecting = false;
  calSumX = calSumY = 0;
  calSamples = 0;
  drawCalPrompt(CAL_MSG[0]);
}

// ESP32E: the raw XPT2046 -> screen mapping of this panel is not published, so with no saved calibration the wizard starts by
// itself at boot. If nobody taps for 3 minutes it gives up (nothing saved) and the normal screen comes back.
bool calAuto = false;
unsigned long calAutoAt = 0;

void finishCalibration(bool ok) {
  calAuto = false;
  calStep = 5;
  calResultAt = millis();
  drawCalPrompt(ok ? "Touch calibrated" : "Calibration failed");
}

void serviceCalibration() {
  if (!calibrating) return;
  if (calAuto && calStep != 5 && millis() - calAutoAt > 180000UL) {
    calAuto = false; calibrating = false; calStep = 0; calCollecting = false;
    applyLayout(); clearScreen(); redrawLastScreen();
    return;
  }
  if (calStep == 5) {
    if (millis() - calResultAt >= 1800) {
      calibrating = false;
      calStep = 0;
      applyLayout();      // v16: back to the saved orientation
      clearScreen();
      redrawLastScreen();
    }
    return;
  }
  uint16_t rx, ry;
  bool down = readTouchRaw(rx, ry);
  static unsigned long calLastDown = 0;
  static uint8_t calSkip = 0;
  if (down) calLastDown = millis();
  // v14: a pressed sample missing for under 60 ms is a dropout, not a release.
  if (!down && calCollecting && millis() - calLastDown < 60) return;
  if (calWaitRelease) {
    if (!down) { calWaitRelease = false; calSkip = 0; }
    return;
  }
  if (down) {
    if (!calCollecting) calSkip = 0;
    calCollecting = true;
    if (calSkip < 2) { calSkip++; return; }   // first two samples of a press are the noisy onset
    if (calSamples < 1000) {
      calSumX += rx;
      calSumY += ry;
      calSamples++;
    }
    return;
  }
  if (!calCollecting) return;
  calCollecting = false;
  if (calSamples < 3) {
    calSumX = calSumY = 0;
    calSamples = 0;
    Serial.println("CAL: tap too short, tap the target again");
    return;
  }
  Serial.printf("CAL: corner %d raw %lu,%lu (%u samples)\n", calStep, (unsigned long)(calSumX / calSamples), (unsigned long)(calSumY / calSamples), (unsigned)calSamples);
  int idx = calStep - 1;
  calRawX[idx] = (uint16_t)(calSumX / calSamples);
  calRawY[idx] = (uint16_t)(calSumY / calSamples);
  calSumX = calSumY = 0;
  calSamples = 0;
  if (calStep < 4) {
    calStep++;
    calWaitRelease = false;
    drawCalPrompt(CAL_MSG[calStep - 1]);
    return;
  }
  bool ok = computeTouchCalibration();
  if (ok) saveTouchCalibration();
  finishCalibration(ok);
}

// v14 touch handling: the state machine lives in touch_logic.h (also run by the host
// simulation touch_sim.cpp). The hamburger opens on press and that press is then ignored
// until fully released; menu rows act on release using the median position of the
// press, BEFORE any close logic; only a touch clearly outside the popup closes it.
TlTouch touchSM;
bool dragMoved = false;
// v16: full redraw of the current screen with the (sticky) menu drawn on top again.
void redrawWithMenu() {
  menuOpen = false;
  redrawLastScreen();
  drawColorMenu();
}
void requestFetchNow();
// v17: Refresh = close the menu, repaint everything, ask the master for a fresh /api/status now.
void menuRefresh() {
  menuOpen = false;
  tl_menuLevel = TL_LVL_TOP;
  lepDrawn = false;
  clearScreen();
  redrawLastScreen();
  requestFetchNow();
}
// v17: Reset (after the confirm tap) = factory display settings. Keeps the touch calibration and panel options.
void menuReset() {
  colorIndex = 0;                 prefs.putUChar("fg", 0);
  rot = 0;                        prefs.putUChar("rot", 0);
  landSX = SPRITE_DEFAULT_X; landSY = SPRITE_DEFAULT_Y;
  prefs.putShort("sx", landSX);   prefs.putShort("sy", landSY);
  setBrightness(HZ_BL_MAX_PCT, true);
  applyLayout();
  applyColor();
  tl_reset(&touchSM);
  tl_menuLevel = TL_LVL_TOP;
  redrawWithMenu();
}
void disarmReset() {
  if (!resetArmed) return;
  resetArmed = false;
  if (menuOpen && tl_menuLevel == TL_LVL_TOP) drawMenuRow(TL_ROW_RESET);
}
bool touchDebug = true;

bool hitSpriteForSM(int x, int y) { return hitSprite(x, y); }

void handleTouch() {
  static bool smInit = false;
  if (!smInit) { tl_init(&touchSM, hitSpriteForSM); smInit = true; }
  if (calibrating) { tl_reset(&touchSM); draggingSprite = false; return; }
  int x = 0, y = 0;
  bool down = readTouch(x, y);
  TlOut o = tl_step(&touchSM, down, x, y, millis(), menuOpen);
  switch (o.ev) {
    case TL_EV_OPEN_MENU:
      if (touchDebug) Serial.printf("TOUCH open-menu raw=%u,%u map=%d,%d\n", lastRawX, lastRawY, o.x, o.y);
      tl_menuLevel = TL_LVL_TOP;
      resetArmed = false;
      drawColorMenu();
      break;
    case TL_EV_DRAG_START:
      draggingSprite = true;
      dragMoved = false;
      dragDX = o.x - spriteX;
      dragDY = o.y - spriteY;
      if (touchDebug) Serial.printf("TOUCH drag-start raw=%u,%u map=%d,%d\n", lastRawX, lastRawY, o.x, o.y);
      break;
    case TL_EV_DRAG_MOVE: {
      int ox = spriteX, oy = spriteY;
      spriteX = o.x - dragDX;
      spriteY = o.y - dragDY;
      clampSpritePos();
      if (spriteX != ox || spriteY != oy) { dragMoved = true; redrawLastScreen(); }
      break;
    }
    case TL_EV_DRAG_END:
      draggingSprite = false;
      if (dragMoved && !isPortrait()) {
        landSX = spriteX; landSY = spriteY;
        prefs.putShort("sx", spriteX);
        prefs.putShort("sy", spriteY);
      }
      break;
    case TL_EV_PICK_ROW: {
      // v17: two levels, sticky menu. Colors / Rotate / brightness keep the menu open; Refresh and
      // Calibrate Touch close it; the X closes it.
      if (touchDebug) Serial.printf("TOUCH pick lvl=%d row=%d at ui=%d,%d rot=%d\n", tl_menuLevel, o.row, o.x, o.y, rot);
      flashRow(o.row);
      if (tl_menuLevel == TL_LVL_COLORS) {
        if (o.row == TL_ROW_BACK) { tl_menuLevel = TL_LVL_TOP; drawColorMenu(); }
        else if (o.row >= 0 && o.row < NEON_COUNT) {
          colorIndex = o.row;
          applyColor();
          prefs.putUChar("fg", (uint8_t)colorIndex);   // saved immediately
          redrawWithMenu();                            // stays in the Colors submenu
        }
        break;
      }
      if (o.row != TL_ROW_RESET) resetArmed = false;
      if (o.row == TL_ROW_COLORS) { tl_menuLevel = TL_LVL_COLORS; drawColorMenu(); }
      else if (o.row == TL_ROW_REFRESH) menuRefresh();
      else if (o.row == TL_ROW_RESET) {
        if (resetArmed && millis() - resetArmedAt <= RESET_CONFIRM_MS) { resetArmed = false; menuReset(); }
        else { resetArmed = true; resetArmedAt = millis(); drawMenuRow(TL_ROW_RESET); }
      }
      else if (o.row == TL_ROW_CAL) { tl_menuLevel = TL_LVL_TOP; startTouchCalibration(); }
      else if (o.row == TL_ROW_ROTATE) {
        rot = (uint8_t)((rot + 1) % 4);
        prefs.putUChar("rot", rot);
        applyLayout();
        tl_reset(&touchSM);
        redrawWithMenu();
      } else drawMenuRow(o.row);   // nothing to do: undo the flash
      break;
    }
    case TL_EV_BRIGHT_DOWN:
    case TL_EV_BRIGHT_UP:
      setBrightness((int)blPct + (o.ev == TL_EV_BRIGHT_UP ? HZ_BL_STEP_PCT : -HZ_BL_STEP_PCT), true);
      if (touchDebug) Serial.printf("TOUCH brightness %u%%\n", (unsigned)blPct);
      break;
    case TL_EV_CLOSE_MENU:
      // v16: only the X box in the popup's upper-right corner produces this event.
      if (touchDebug) Serial.printf("TOUCH close-menu (X) at ui=%d,%d\n", o.x, o.y);
      menuOpen = false;
      tl_menuLevel = TL_LVL_TOP;   // v17: next open starts at the top level
      resetArmed = false;
      redrawLastScreen();
      break;
    case TL_EV_LONG_CAL:
      if (touchDebug) Serial.println("TOUCH long-press hamburger -> calibrate");
      startTouchCalibration();
      break;
    default:
      break;
  }
}


// ----------------------------------------------------------------------------
// Nearby devices: Wi-Fi scan + passive Wi-Fi frames, OUI lookup, SD log, character
// The Hellzgate master does not send individual MACs over /api/status.
// This display scans nearby Wi-Fi itself and logs to its own SD card.
// The OUI table is in SPIFFS, included in the merged image at 0x290000.
// ----------------------------------------------------------------------------
static const int SD_SCK = HZ_SD_SCK, SD_MISO = HZ_SD_MISO, SD_MOSI = HZ_SD_MOSI, SD_CS = HZ_SD_CS;   // same on both boards

bool spiffsOk = false;
bool sdOk = false;
uint32_t ouiCount = 0;
uint32_t ouiNamesOff = 0;
File ouiFile;

// v13: seen-MAC cache keeps the Flock flag, so a repeat packet costs one memcmp
// scan instead of a SPIFFS binary search + Strings. When full it overwrites the
// oldest entry (v12 stopped storing at 180, so every packet from a new MAC after
// that was "new" again: SPIFFS lookup, SD append, serial print and a sprite redraw).
const int SEEN_MAX = 256;
struct SeenMac { uint8_t mac[6]; uint8_t flock; };
SeenMac seenTab[SEEN_MAX];
int seenCount = 0;
int seenNext = 0;
uint8_t sdFailCount = 0;

Mood mood = MOOD_IDLE;
int moodPri = 0;
unsigned long moodUntil = 0;
unsigned long frameAt = 0;
int frame = 0;
const char* moodLabel = "";

volatile uint16_t deauthCount = 0;
volatile uint16_t beaconFrames = 0;
uint8_t beaconOui[40][6];
volatile uint8_t beaconUnique = 0;
portMUX_TYPE sniffMux = portMUX_INITIALIZER_UNLOCKED;
bool sniffOn = false;

unsigned long lastScanKick = 0;
bool wifiScanBusy = false;

struct AirMac { uint8_t mac[6]; int8_t rssi; uint8_t kind; };
AirMac airQ[24];
volatile uint8_t airCount = 0;

int findSeen(const uint8_t* mac) {
  for (int i = 0; i < seenCount; i++) {
    if (memcmp(seenTab[i].mac, mac, 6) == 0) return i;
  }
  return -1;
}

void addSeen(const uint8_t* mac, bool flock) {
  memcpy(seenTab[seenNext].mac, mac, 6);
  seenTab[seenNext].flock = flock ? 1 : 0;
  seenNext = (seenNext + 1) % SEEN_MAX;
  if (seenCount < SEEN_MAX) seenCount++;
}

bool flockName(const String& name) {
  if (name.length() < 5) return false;
  return (name[0] == 'f' || name[0] == 'F') && (name[1] == 'l' || name[1] == 'L') &&
         (name[2] == 'o' || name[2] == 'O') && (name[3] == 'c' || name[3] == 'C') &&
         (name[4] == 'k' || name[4] == 'K');
}

String macString(const uint8_t* mac) {
  char b[18];
  snprintf(b, sizeof b, "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(b);
}

bool ouiLookup(const uint8_t* mac, String& vendor) {
  vendor = "";
  if (!spiffsOk || ouiCount == 0) return false;
  uint32_t key = ((uint32_t)mac[0] << 16) | ((uint32_t)mac[1] << 8) | mac[2];
  uint32_t lo = 0, hi = ouiCount;
  while (lo < hi) {
    uint32_t mid = (lo + hi) / 2;
    if (!ouiFile.seek(12 + mid * 7)) return false;
    uint8_t rec[7];
    if (ouiFile.read(rec, 7) != 7) return false;
    uint32_t got = ((uint32_t)rec[0] << 16) | ((uint32_t)rec[1] << 8) | rec[2];
    if (got < key) lo = mid + 1;
    else hi = mid;
  }
  if (lo >= ouiCount) return false;
  if (!ouiFile.seek(12 + lo * 7)) return false;
  uint8_t rec[7];
  if (ouiFile.read(rec, 7) != 7) return false;
  uint32_t got = ((uint32_t)rec[0] << 16) | ((uint32_t)rec[1] << 8) | rec[2];
  if (got != key) return false;
  uint32_t noff = (uint32_t)rec[3] | ((uint32_t)rec[4] << 8) | ((uint32_t)rec[5] << 16) | ((uint32_t)rec[6] << 24);
  if (!ouiFile.seek(ouiNamesOff + noff)) return false;
  char buf[48];
  int n = 0;
  while (n < (int)sizeof(buf) - 1) {
    int c = ouiFile.read();
    if (c <= 0) break;
    buf[n++] = (char)c;
  }
  buf[n] = 0;
  vendor = String(buf);
  return vendor.length() > 0;
}

String lowerCopy(String s) {
  s.toLowerCase();
  return s;
}

bool containsWord(const String& hay, const char* needle) {
  return lowerCopy(hay).indexOf(needle) >= 0;
}

// Best-effort type from the IEEE vendor and, when present, the advertised name.
String deviceTypeFor(const uint8_t* mac, const String& vendor, const String& name) {
  String nm = lowerCopy(name);
  if ((mac[0] == 0xB4 && mac[1] == 0x1E && mac[2] == 0x52) ||
      nm.startsWith("flock-") || nm.startsWith("flock") ||
      containsWord(vendor, "flock safety")) {
    return "Flock Safety camera";
  }
  if (nm.indexOf("iphone") >= 0 || nm.indexOf("pixel") >= 0 || nm.indexOf("galaxy") >= 0) return "phone";
  if (nm.indexOf("macbook") >= 0 || nm.indexOf("laptop") >= 0) return "laptop";
  if (containsWord(vendor, "flock")) return "Flock Safety camera";
  if (containsWord(vendor, "apple")) return "Apple device";
  if (containsWord(vendor, "samsung") || containsWord(vendor, "xiaomi") ||
      containsWord(vendor, "google") || containsWord(vendor, "huawei") ||
      containsWord(vendor, "oneplus") || containsWord(vendor, "motorola") ||
      containsWord(vendor, "oppo") || containsWord(vendor, "vivo mobile")) return "phone maker";
  if (containsWord(vendor, "dell") || containsWord(vendor, "lenovo") ||
      containsWord(vendor, "hewlett") || containsWord(vendor, "intel") ||
      containsWord(vendor, "microsoft") || containsWord(vendor, "asustek") ||
      containsWord(vendor, "acer")) return "computer";
  if (containsWord(vendor, "cisco") || containsWord(vendor, "ubiquiti") ||
      containsWord(vendor, "tp-link") || containsWord(vendor, "netgear") ||
      containsWord(vendor, "aruba") || containsWord(vendor, "ruckus")) return "network gear";
  if (containsWord(vendor, "hikvision") || containsWord(vendor, "dahua") ||
      containsWord(vendor, "axis communications")) return "camera";
  if (containsWord(vendor, "espressif")) return "IoT device";
  if ((mac[0] & 0x02) && vendor.length() == 0) return "unknown randomized";
  if (vendor.length() == 0) return "unknown";
  return "other";
}

void csvEscape(String& s) {
  s.replace("\"", "'");
  s.replace(",", " ");
  s.replace("\n", " ");
  s.replace("\r", " ");
}

void logDevice(const uint8_t* mac, const String& name, const String& vendor, const String& type, int rssi, int channel, const char* source) {
  if (!sdOk) return;
  File f = SD.open("/cyd_devices.csv", FILE_APPEND);
  if (!f) {
    // Card pulled or failing: stop trying after 3 misses instead of retrying every device.
    if (++sdFailCount >= 3) sdOk = false;
    return;
  }
  sdFailCount = 0;
  String n = name, v = vendor, ty = type;
  csvEscape(n); csvEscape(v); csvEscape(ty);
  f.print(millis());
  f.print(',');
  f.print(macString(mac));
  f.print(',');
  f.print(n);
  f.print(',');
  f.print(v);
  f.print(',');
  f.print(ty);
  f.print(',');
  f.print(rssi);
  f.print(',');
  f.print(channel);
  f.print(',');
  f.println(source);
  f.close();
}

void drawCharacter();

void setMood(Mood m, int pri, const char* label, unsigned long holdMs) {
  if (millis() < moodUntil && pri < moodPri) return;
  if (m == mood && label == moodLabel && millis() < moodUntil) {
    // Same mood already showing: extend it, no full redraw.
    moodPri = pri;
    if (millis() + holdMs > moodUntil) moodUntil = millis() + holdMs;
    return;
  }
  mood = m;
  moodPri = pri;
  moodLabel = label;
  moodUntil = millis() + holdMs;
  frame = 0;
  frameAt = millis();
  drawCharacter();
}

void reactToType(const String& type) {
  if (type == "Flock Safety camera") return;
  else if (type == "phone" || type == "phone maker" || type == "Apple device") setMood(MOOD_CURIOUS, 1, "PHONE", 3500);
  else if (type == "laptop" || type == "computer") setMood(MOOD_CURIOUS, 1, "LAPTOP", 3500);
}

void noteFlockSeen();

void noteDevice(const uint8_t* mac, const String& name, int rssi, int channel, const char* source) {
  int si = findSeen(mac);
  if (si >= 0) {
    // Cheap path for MACs already seen: no SPIFFS lookup, no Strings.
    if (!seenTab[si].flock && name.length() && flockName(name)) seenTab[si].flock = 1;
    if (seenTab[si].flock) noteFlockSeen();
    return;
  }
  String vendor;
  ouiLookup(mac, vendor);
  String type = deviceTypeFor(mac, vendor, name);
  bool isFlock = type == "Flock Safety camera";
  addSeen(mac, isFlock);
  if (isFlock) noteFlockSeen();
  logDevice(mac, name, vendor, type, rssi, channel, source);
  if (type != "Flock Safety camera") reactToType(type);
  Serial.print(source);
  Serial.print(' ');
  Serial.print(macString(mac));
  Serial.print(' ');
  Serial.print(vendor);
  Serial.print(' ');
  Serial.println(type);
}

int leprechaunFrameIndex() {
  int f = frame % 3;
  if (mood == MOOD_CURIOUS) return 1 + f;
  if (mood == MOOD_EXCITED) return 4 + f;
  if (mood == MOOD_ALARM) return 7 + f;
  if (mood == MOOD_DEFEND) return 10 + f;
  return 0;
}

// v13: one fillRect per run of same-colored pixels in a row, inside one SPI transaction.
// v16: clipped to LEP_COL0..LEP_COL1 / LEP_ROW0..LEP_ROW1 (outside that every frame is black,
// so nothing is lost) so the blit never paints over the bubble tail or the portrait footer;
// HZ pixels come from LEP_HZ_MASK in lepHzColor; the eye box is skipped here and painted by
// drawEyeBox() right after (with the current pulse level and the glow halo).
int lastLepFrame = 0, lastLepX = 0, lastLepY = 0;

static inline uint8_t lepIdx(const uint8_t* data, int px, int py) {
  int i = py * LEP_W + px;
  uint8_t packed = data[i >> 1];
  return (i & 1) ? (packed & 0x0F) : (packed >> 4);
}
static inline bool lepIsHz(int px, int py) {
  return (LEP_HZ_MASK[py][px >> 3] & (0x80 >> (px & 7))) != 0;
}
static inline bool inEyeBox(int px, int py) {
  return px >= LEP_EYE_BOX_X && px < LEP_EYE_BOX_X + LEP_EYE_BOX_W &&
         py >= LEP_EYE_BOX_Y && py < LEP_EYE_BOX_Y + LEP_EYE_BOX_H;
}

// pulse level 0..32 (0 = dim 45 %, 32 = bright + halo) from a cosine (eased) cycle.
// v17: 1400 -> 1800 ms (Big: "slow it just a bit, not super slow").
const unsigned long EYE_PULSE_MS = 1800;
int eyePulseLevelNow() {
  float ph = (float)(millis() % EYE_PULSE_MS) / (float)EYE_PULSE_MS;
  float p = 0.5f + 0.5f * cosf(6.2831853f * ph);
  return (int)(p * 32.0f + 0.5f);
}
static inline uint16_t scaled565(const uint8_t* rgb, int level) {
  int f = 115 + (141 * level) / 32;   // 0.45 .. 1.0 in 1/256
  return tft.color565((rgb[0] * f) >> 8, (rgb[1] * f) >> 8, (rgb[2] * f) >> 8);
}

void drawEyeBox(int frameIndex, int x, int y, int level) {
  // Halo alpha (x256) by squared distance to the nearest eye pixel, = (1 - d/3)^1.1 * 0.95,
  // exactly the mockup's formula (d < 3, so at most 2 px out).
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
        c = lepIsHz(px, py) ? lepHzColor : LEP_PAL[idx];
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

void drawLeprechaun(int frameIndex, int x, int y, int scale) {
  (void)scale;   // always 1 since v13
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
        if (runKey >= 0 && runKey != 17) {
          tft.fillRect(x + runStart, y + py, px - runStart, 1, runKey == 16 ? lepHzColor : LEP_PAL[runKey]);
        }
        runStart = px;
        runKey = key;
      }
    }
  }
  tft.endWrite();
  int lvl = eyePulseLevelNow();
  drawEyeBox(frameIndex, x, y, lvl);
  eyeLevelDrawn = lvl;
  lastLepFrame = frameIndex; lastLepX = x; lastLepY = y;
  lepDrawn = true;
}

// v16: eye pulse on a 40 ms timer from loop(); repaints only the 34x9 eye box when the level
// changed, so there is no flicker and nothing blocks (the HTTP fetch runs in its own task).
// While the menu is open the eyes keep pulsing only if the popup does not cover them.
void serviceEyePulse() {
  static unsigned long last = 0;
  if (!lepDrawn || calibrating) return;
  if (millis() - last < 40) return;
  last = millis();
  int lvl = eyePulseLevelNow();
  if (lvl == eyeLevelDrawn) return;
  int ex = lastLepX + LEP_EYE_BOX_X, ey = lastLepY + LEP_EYE_BOX_Y;
  if (menuOpen) {
    bool overlap = ex < POP_X + POP_W && ex + LEP_EYE_BOX_W > POP_X &&
                   ey < POP_Y + POP_H && ey + LEP_EYE_BOX_H > POP_Y;
    if (overlap) return;
  }
  drawEyeBox(lastLepFrame, lastLepX, lastLepY, lvl);
  eyeLevelDrawn = lvl;
}

// v14: rounded corners (radius 5). Row spans come from tl_cornerInset(); the outline
// is every pixel of the shape that has a 4-neighbour outside it, so it is continuous
// around each curve, and pixels outside the curve are not touched (background shows).
void drawRoundedBox(int x, int y, int w, int h, int r, uint16_t fill, uint16_t ink) {
  int L[40], R[40];
  for (int i = 0; i < h; i++) { int ins = tl_cornerInset(i, h, r); L[i] = ins; R[i] = w - 1 - ins; }
  tft.startWrite();
  for (int i = 0; i < h; i++) {
    int up = i > 0 ? L[i - 1] : 1000, dn = i < h - 1 ? L[i + 1] : 1000;
    int upR = i > 0 ? R[i - 1] : -1000, dnR = i < h - 1 ? R[i + 1] : -1000;
    int le = L[i]; if (up - 1 > le) le = up - 1; if (dn - 1 > le) le = dn - 1; if (le > R[i]) le = R[i];
    int rs = R[i]; if (upR + 1 < rs) rs = upR + 1; if (dnR + 1 < rs) rs = dnR + 1; if (rs < L[i]) rs = L[i];
    tft.fillRect(x + L[i], y + i, R[i] - L[i] + 1, 1, fill);
    tft.fillRect(x + L[i], y + i, le - L[i] + 1, 1, ink);
    tft.fillRect(x + rs, y + i, R[i] - rs + 1, 1, ink);
  }
  tft.endWrite();
}

void drawSpeechBubble(int x, int y) {
  const uint16_t fill = 0xFCA5;
  const uint16_t ink = 0x0841;
  const int bodyH = 24;
  drawRoundedBox(x, y, BUBBLE_W, bodyH, 5, fill, ink);
  int cx = x + BUBBLE_W / 2;
  tft.fillTriangle(cx - 4, y + bodyH - 1, cx + 4, y + bodyH - 1, cx, y + BUBBLE_H - 1, fill);
  tft.drawLine(cx - 4, y + bodyH - 1, cx, y + BUBBLE_H - 1, ink);
  tft.drawLine(cx + 4, y + bodyH - 1, cx, y + BUBBLE_H - 1, ink);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(ink, fill);
  tft.drawString("I'm the", cx, y + 3);
  tft.drawString("leprechaun", cx, y + 12);
  tft.setTextDatum(TL_DATUM);
}

void drawCharacter() {
  if (menuOpen || calibrating) return;
  // Position: landscape is user-movable (drag); portrait is pinned bottom-left.
  const int x = spriteX, y = spriteY, scale = 1;
  int frameIndex = leprechaunFrameIndex();
  // Hop by moving the sprite up, so the top of the hat stays visible.
  int hop = 0;
  if (frameIndex == 5 || frameIndex == 9) hop = 2;
  if (frameIndex == 6) hop = 4;
  const int bubbleX = x + (LEP_W * scale - BUBBLE_W) / 2;
  const int bubbleY = y - BUBBLE_ABOVE;
  const int sprTop = y - hop * scale;
  const int sprBottom = y + LEP_H * scale;
  if (!isPortrait()) {
    // v15 landscape clearing around a draggable sprite (portrait is pinned, and these strips
    // would cut into the portrait footer text, so they are skipped there).
    int clearX = bubbleX - 2;
    int clearW = BUBBLE_W + 4;
    if (x - 2 < clearX) { clearW += clearX - (x - 2); clearX = x - 2; }
    if (x + LEP_W * scale + 2 > clearX + clearW) clearW = (x + LEP_W * scale + 2) - clearX;
    const int stripTop = bubbleY + BUBBLE_H - 5;
    if (sprTop > stripTop) tft.fillRect(clearX, stripTop, clearW, sprTop - stripTop, COL_BG);
    if (x > clearX) tft.fillRect(clearX, sprTop, x - clearX, sprBottom - sprTop, COL_BG);
    int rightX = x + LEP_W * scale;
    if (clearX + clearW > rightX) tft.fillRect(rightX, sprTop, clearX + clearW - rightX, sprBottom - sprTop, COL_BG);
  }
  if (hop > 0) tft.fillRect(x + LEP_COL0, sprTop + LEP_H * scale, LEP_COL1 - LEP_COL0 + 1, hop * scale, COL_BG);
  // mood label: landscape below the sprite left of the hamburger; portrait above the footer
  const int moodX = isPortrait() ? 106 : 204, moodY = isPortrait() ? 281 : 225;
  if (isPortrait()) tft.fillRect(104, 279, 78, 11, COL_BG);
  else tft.fillRect(198, 222, 62, 12, COL_BG);
  drawLeprechaun(frameIndex, x, sprTop, scale);
  drawSpeechBubble(bubbleX, bubbleY);   // after the sprite, so no blit can cover it
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextColor(COL_FG, COL_BG);
  tft.setCursor(moodX, moodY);
  if (mood != MOOD_IDLE && millis() <= moodUntil) tft.print(moodLabel);
}

void queueAir(const uint8_t* mac, int8_t rssi, uint8_t kind) {
  if (mac == nullptr || (mac[0] & 0x01)) return;  // ignore multicast/broadcast
  if (airCount >= 24) return;
  for (uint8_t i = 0; i < airCount; i++) {
    if (memcmp(airQ[i].mac, mac, 6) == 0) return;
  }
  memcpy(airQ[airCount].mac, mac, 6);
  airQ[airCount].rssi = rssi;
  airQ[airCount].kind = kind;
  airCount++;
}

void sniffCb(void* buf, wifi_promiscuous_pkt_type_t type) {
  if (buf == nullptr) return;
  if (type != WIFI_PKT_MGMT && type != WIFI_PKT_DATA) return;
  const wifi_promiscuous_pkt_t* pkt = (const wifi_promiscuous_pkt_t*)buf;
  const uint8_t* p = pkt->payload;
  if (pkt->rx_ctrl.sig_len < 24) return;
  uint8_t fc = p[0];
  uint8_t ftype = (fc >> 2) & 0x3;
  uint8_t subtype = (fc >> 4) & 0x0F;
  int8_t rssi = (int8_t)pkt->rx_ctrl.rssi;
  portENTER_CRITICAL_ISR(&sniffMux);
  if (type == WIFI_PKT_DATA && ftype == 2) {
    queueAir(p + 10, rssi, 2);  // transmitter address
  } else if (ftype == 0) {
    if (subtype == 12 || subtype == 10) {
      if (deauthCount < 1000) deauthCount++;
    } else if (subtype == 8) {
      if (beaconFrames < 2000) beaconFrames++;
      const uint8_t* bssid = p + 16;
      bool found = false;
      for (uint8_t i = 0; i < beaconUnique; i++) {
        if (memcmp(beaconOui[i], bssid, 6) == 0) { found = true; break; }
      }
      if (!found && beaconUnique < 40) {
        memcpy(beaconOui[beaconUnique], bssid, 6);
        beaconUnique++;
      }
      queueAir(bssid, rssi, 1);
    } else if (subtype == 4) {
      queueAir(p + 10, rssi, 3);  // probe request source
    }
  }
  portEXIT_CRITICAL_ISR(&sniffMux);
}

void startSniff() {
  wifi_promiscuous_filter_t filt;
  filt.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT | WIFI_PROMIS_FILTER_MASK_DATA;
  esp_wifi_set_promiscuous_filter(&filt);
  esp_wifi_set_promiscuous_rx_cb(&sniffCb);
  esp_wifi_set_promiscuous(true);
  sniffOn = true;
}

void stopSniff() {
  if (!sniffOn) return;
  esp_wifi_set_promiscuous(false);
  sniffOn = false;
}

unsigned long sniffWindow = 0;

void drainAir() {
  AirMac local[24];
  uint8_t n;
  portENTER_CRITICAL(&sniffMux);
  n = airCount;
  if (n > 24) n = 24;
  memcpy(local, airQ, n * sizeof(AirMac));
  airCount = 0;
  portEXIT_CRITICAL(&sniffMux);
  for (uint8_t i = 0; i < n; i++) {
    const char* src = local[i].kind == 3 ? "probe" : (local[i].kind == 2 ? "data" : "beacon");
    noteDevice(local[i].mac, "", local[i].rssi, 0, src);
  }
}

enum NetState { NET_WAIT, NET_JOINING, NET_UP };
NetState netState = NET_WAIT;
SemaphoreHandle_t radioLock = nullptr;   // all-channel scan and HTTP fetch never overlap
volatile bool httpActive = false;

void serviceSniff() {
  if (wifiScanBusy) return;
  if (netState == NET_JOINING) { stopSniff(); drainAir(); return; }
  if (!sniffOn) startSniff();
  drainAir();
  if (millis() - sniffWindow < 2000) return;
  uint16_t deauth, beacons;
  uint8_t unique;
  portENTER_CRITICAL(&sniffMux);
  deauth = deauthCount;
  beacons = beaconFrames;
  unique = beaconUnique;
  deauthCount = 0;
  beaconFrames = 0;
  beaconUnique = 0;
  portEXIT_CRITICAL(&sniffMux);
  sniffWindow = millis();
  if (deauth >= 6) setMood(MOOD_DEFEND, 5, "SPAM", 5000);
  else if (beacons >= 180 || unique >= 28) setMood(MOOD_DEFEND, 4, "SPAM", 5000);
}

bool evilTwinPresent = false;

void checkEvilTwin(ScanAp* aps, int n) {
  bool found = false;
  for (int i = 0; i < n && !found; i++) {
    if (aps[i].ssid.length() == 0) continue;
    for (int j = i + 1; j < n; j++) {
      if (aps[i].ssid == aps[j].ssid && memcmp(aps[i].bssid, aps[j].bssid, 6) != 0) {
        found = true;
        break;
      }
    }
  }
  evilTwinPresent = found;
}

void processWifiScan(int n) {
  if (n <= 0) { WiFi.scanDelete(); return; }
  static ScanAp aps[40];
  int cap = 40;
  int used = 0;
  for (int i = 0; i < n; i++) {
    uint8_t* b = WiFi.BSSID(i);
    if (!b) continue;
    String ssid = WiFi.SSID(i);
    noteDevice(b, ssid, WiFi.RSSI(i), WiFi.channel(i), "wifi");
    if (aps && used < cap) {
      aps[used].ssid = ssid;
      memcpy(aps[used].bssid, b, 6);
      used++;
    }
  }
  checkEvilTwin(aps, used);
  WiFi.scanDelete();
}

// v13 ROOT CAUSE FIX: v12 started an active all-channel scan every 8 s while joined
// to the hellzgate AP (~4 s off-channel each time at the 300 ms/channel default), so
// about half of all /api/status fetches went out while the radio was on other channels.
// They failed or timed out, the screen dropped to the fallback page, and the STA link
// itself could drop. The scan was also kicked while connectWiFi() was trying to join,
// which made the join fail every time, so only a reset (join before scans start) fixed it.
// Now: scans every 45 s while joined (8 s when not), 120 ms per channel, never during
// an HTTP fetch (radioLock) or a join, with a timeout on a scan that never completes.
unsigned long scanStartedAt = 0;

void finishScan() {
  wifiScanBusy = false;
  if (radioLock) xSemaphoreGive(radioLock);
  if (netState != NET_JOINING) startSniff();
}

void serviceScans() {
  if (wifiScanBusy) {
    int16_t done = WiFi.scanComplete();
    if (done == WIFI_SCAN_RUNNING) {
      if (millis() - scanStartedAt < SCAN_MAX_MS) return;
      Serial.println("scan timeout, dropping it");
      WiFi.scanDelete();
      finishScan();
      return;
    }
    if (done >= 0) processWifiScan(done);
    else WiFi.scanDelete();
    finishScan();
    return;
  }
  if (netState == NET_JOINING) return;
  unsigned long interval = (netState == NET_UP) ? SCAN_INTERVAL_UP_MS : SCAN_INTERVAL_OFF_MS;
  if (millis() - lastScanKick < interval) return;
  if (radioLock && xSemaphoreTake(radioLock, 0) != pdTRUE) return;   // HTTP fetch in progress
  lastScanKick = millis();
  stopSniff();
  if (WiFi.scanNetworks(true, true, false, 120) == WIFI_SCAN_FAILED) {
    WiFi.scanDelete();
    wifiScanBusy = false;
    if (radioLock) xSemaphoreGive(radioLock);
    startSniff();
    return;
  }
  wifiScanBusy = true;
  scanStartedAt = millis();
}


bool flockPresent = false;
unsigned long flockLastSeen = 0;
const unsigned long FLOCK_CLEAR_MS = 30000;
const unsigned long ALERT_FLASH_MS = 15000;
const unsigned long ALERT_REST_MS = 150000;       // flock-only rest stays 2.5 minutes
const unsigned long EVIL_TWIN_REST_MS = 300000;   // 5 minutes between evil-twin flashes
enum AlertPhase { ALERT_IDLE, ALERT_FLASH, ALERT_REST };
AlertPhase alertPhase = ALERT_IDLE;
unsigned long alertPhaseAt = 0;

void noteFlockSeen() {
  flockPresent = true;
  flockLastSeen = millis();
}

bool alertConditionPresent() {
  return evilTwinPresent || flockPresent;
}

void applyAlertMood() {
  if (evilTwinPresent) setMood(MOOD_ALARM, 4, "EVIL TWIN", ALERT_FLASH_MS);
  else if (flockPresent) setMood(MOOD_EXCITED, 3, "FLOCK", ALERT_FLASH_MS);
}

void clearAlertMood() {
  if (mood == MOOD_ALARM || mood == MOOD_EXCITED) {
    mood = MOOD_IDLE;
    moodPri = 0;
    moodLabel = "";
    moodUntil = 0;
    drawCharacter();
  }
}

void serviceAlertCycle() {
  if (flockPresent && millis() - flockLastSeen > FLOCK_CLEAR_MS) flockPresent = false;
  if (!alertConditionPresent()) {
    if (alertPhase == ALERT_FLASH) clearAlertMood();
    alertPhase = ALERT_IDLE;
    return;
  }
  if (alertPhase == ALERT_IDLE) {
    alertPhase = ALERT_FLASH;
    alertPhaseAt = millis();
    applyAlertMood();
    return;
  }
  if (alertPhase == ALERT_FLASH) {
    if (millis() - alertPhaseAt >= ALERT_FLASH_MS) {
      alertPhase = ALERT_REST;
      alertPhaseAt = millis();
      clearAlertMood();
      return;
    }
    // If the other alert takes over, or the mood was cleared by a redraw, keep the flash going.
    if (evilTwinPresent && mood != MOOD_ALARM && mood != MOOD_DEFEND) applyAlertMood();
    else if (!evilTwinPresent && flockPresent && mood != MOOD_EXCITED && mood != MOOD_DEFEND && mood != MOOD_ALARM) applyAlertMood();
    return;
  }
  unsigned long restMs = evilTwinPresent ? EVIL_TWIN_REST_MS : ALERT_REST_MS;
  if (alertPhase == ALERT_REST && millis() - alertPhaseAt >= restMs) {
    alertPhase = ALERT_FLASH;
    alertPhaseAt = millis();
    applyAlertMood();
  }
}

void serviceCharacter() {
  if (mood != MOOD_IDLE && millis() > moodUntil) {
    mood = MOOD_IDLE;
    moodPri = 0;
    moodLabel = "";
    drawCharacter();
    return;
  }
  if (mood != MOOD_IDLE && millis() - frameAt >= 280) {
    frameAt = millis();
    frame = (frame + 1) % 3;
    drawCharacter();
  }
}

void setupDevices() {
#if !HZ_TOUCH_SHARED_BUS
  pinMode(T_CLK, OUTPUT);
  pinMode(T_MOSI, OUTPUT);
  pinMode(T_MISO, INPUT);
  digitalWrite(T_CLK, LOW);
#endif   // on the E32R32P pins 12/13/14 belong to the LCD SPI bus and must not be touched

  spiffsOk = SPIFFS.begin(false);
  if (spiffsOk) {
    ouiFile = SPIFFS.open("/oui.bin", "r");
    if (ouiFile && ouiFile.size() > 12) {
      char mag[4];
      ouiFile.read((uint8_t*)mag, 4);
      if (memcmp(mag, "OUI1", 4) == 0) {
        uint8_t hdr[8];
        ouiFile.read(hdr, 8);
        ouiCount = (uint32_t)hdr[0] | ((uint32_t)hdr[1] << 8) | ((uint32_t)hdr[2] << 16) | ((uint32_t)hdr[3] << 24);
        ouiNamesOff = (uint32_t)hdr[4] | ((uint32_t)hdr[5] << 8) | ((uint32_t)hdr[6] << 16) | ((uint32_t)hdr[7] << 24);
      } else {
        ouiCount = 0;
      }
    }
  }

  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  sdOk = SD.begin(SD_CS, sdSPI, 4000000);
  if (sdOk && !SD.exists("/cyd_devices.csv")) {
    File f = SD.open("/cyd_devices.csv", FILE_WRITE);
    if (f) {
      f.println("seen_ms,mac,name,vendor,device_type,rssi,channel,source");
      f.close();
    }
  }

  startSniff();
  sniffWindow = millis();
  drawCharacter();
}

// ----------------------------------------------------------------------------
// Drawing (everything in COL_FG on COL_BG)
// ----------------------------------------------------------------------------
void drawStatus(const String& msg) {
  if (menuOpen || calibrating) { shownKind = SHOWN_STATUS; shownText = msg; return; }
  clearScreen();
  tft.setTextWrap(true, false);
  tft.setTextColor(COL_FG, COL_BG);
  tft.setTextFont(2); tft.setTextSize(1);
  tft.setCursor(4, 4);
  tft.println("HELLZGATE CYD");
  tft.setCursor(4, 28);
  tft.println(msg);
  shownKind = SHOWN_STATUS;
  shownText = msg;
  drawColorButton();
  drawCharacter();
}

// v16: portrait is 240 px wide (39 glyphs from x 4), so runs of spaces are collapsed there
// (leading indent kept at 2) and text is clipped, not wrapped.
String fitLine(const String& s) {
  if (!isPortrait()) return s;
  String out; out.reserve(s.length());
  int i = 0, lead = 0;
  while (i < (int)s.length() && s[i] == ' ') { i++; lead++; }
  for (int k = 0; k < lead && k < 2; k++) out += ' ';
  bool prevSpace = false;
  for (; i < (int)s.length(); i++) {
    char c = s[i];
    if (c == ' ') { if (!prevSpace) out += c; prevSpace = true; }
    else { out += c; prevSpace = false; }
  }
  return out;
}

void line(int y, const String& s) {
  tft.setCursor(4, y);
  tft.print(fitLine(s));
}

String secs(long s) {
  char b[16];
  snprintf(b, sizeof b, "%ld:%02ld:%02ld", s / 3600, (s / 60) % 60, s % 60);
  return b;
}

bool drawStatusJson(const String& j) {
  if (menuOpen || calibrating) {
    if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;
    shownKind = SHOWN_JSON; shownText = j; return true;
  }
  // sanity check: the open-beta document always has these
  // ADJUST: if your firmware uses other top-level keys, change this check
  if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;

  clearScreen();
  tft.setTextColor(COL_FG, COL_BG);
  tft.setTextWrap(false, false);
  const bool portrait = isPortrait();

  // title row (font 2, 16 px)
  tft.setTextFont(2); tft.setTextSize(1);
  line(0, "HELLZGATE C5");
  tft.setTextFont(1);   // 6x8 px glyphs, 53 chars per row
  String top = "up " + secs(jNum(j, "uptime_s")) +
               "  AP " + (jNum(j, "hotspot") ? "on" : "off") +
               "  fan " + (jNum(j, "fan") ? "on" : "off") +
               "  " + (jNum(j, "scan_mode") ? "WiFi+BLE" : "WiFi");
  if (!portrait) { tft.setCursor(110, 4); tft.print(top); }
  else {
    // portrait: no room beside the title at 240 px, so the uptime line gets its own row,
    // right-aligned, and everything below moves down 8 px.
    String pt = fitLine(top);
    tft.setCursor(236 - tft.textWidth(pt), 17); tft.print(pt);
  }

  int y = portrait ? 28 : 20, f, t;
  // session {name, running, on_card, seconds, records}
  if (jScope(j, "session", f, t)) {
    String nm = jRaw(j, "name", f, t); if (nm.length() == 0) nm = "-";
    line(y, "RUN  " + nm.substring(0, 14) + "  " +
            (jNum(j, "running", f, t) ? "REC " : "STOP") + "  " +
            secs(jNum(j, "seconds", f, t)) + "  " +
            String(jNum(j, "records", f, t)) + " rec");
  }
  y += 10;
  // gnss {fix, lat, lon, alt_m, accuracy_m (only with fix), sats, quality, age_ms}
  if (jScope(j, "gnss", f, t)) {
    if (jNum(j, "fix", f, t))
      line(y, "GPS  fix  " + jRaw(j, "lat", f, t) + "," + jRaw(j, "lon", f, t) +
              "  " + String(jNum(j, "sats", f, t)) + " sats");
    else
      line(y, "GPS  searching  " + String(jNum(j, "sats", f, t)) + " sats");
  }
  y += 10;
  // card {mounted, file, rows, saved, errors, free_mb}
  if (jScope(j, "card", f, t)) {
    line(y, String("SD   ") + (jNum(j, "mounted", f, t) ? "ok" : "NONE") +
            "  rows " + String(jNum(j, "rows", f, t)) +
            "  saved " + String(jNum(j, "saved", f, t)) +
            "  err " + String(jNum(j, "errors", f, t)) +
            "  " + String(jNum(j, "free_mb", f, t)) + "MB");
  }
  y += 10;
  // counts {scope, total, unique, identifiable, ap, ble, client, g2_4, g5, ...}
  if (jScope(j, "counts", f, t)) {
    line(y, "SEEN total " + String(jNum(j, "total", f, t)) +
            "  unique " + String(jNum(j, "unique", f, t)) +
            "  ident " + String(jNum(j, "identifiable", f, t)));
    y += 10;
    line(y, "     AP " + String(jNum(j, "ap", f, t)) +
            "  BLE " + String(jNum(j, "ble", f, t)) +
            "  CLI " + String(jNum(j, "client", f, t)) +
            "  2.4G " + String(jNum(j, "g2_4", f, t)) +
            "  5G " + String(jNum(j, "g5", f, t)));
  }
  y += 12;
  tft.drawFastHLine(0, y, tft.width(), COL_FG);
  y += 4;

  // nodes [{id, link, state, records, frames, lost, dupes, overflow, ...,
  //         restarts, last_seen_ms, scan_mode, scan_applied}]
  int nf, nt, up = 0, n = 0;
  if (!jScope(j, "nodes", nf, nt)) return true;
  int rowY0 = y + 10;
  tft.setCursor(4, y);   tft.print("ID ST    RECORDS LOST");
  if (!portrait) { tft.setCursor(164, y); tft.print("ID ST    RECORDS LOST"); }
  // portrait: one column, max 9 rows, so the table ends above the bubble (y 180)
  const int maxShown = portrait ? 9 : MAX_NODES_SHOWN;
  int p = nf + 1;
  while (p < nt) {
    int ob = j.indexOf('{', p);
    if (ob < 0 || ob >= nt) break;
    int oe = jEnd(j, ob);
    if (oe < 0) break;
    String st = jRaw(j, "state", ob, oe);
    if (st == "up") up++;
    if (n < maxShown) {
      char b[32];
      snprintf(b, sizeof b, "%2ld %-4s %8ld %4ld",
               jNum(j, "id", ob, oe) + 1, st.c_str(),
               jNum(j, "records", ob, oe), jNum(j, "lost", ob, oe));
      int col = n / 14, row = n % 14;
      tft.setCursor(4 + col * 160, rowY0 + row * 9);
      tft.print(b);
    }
    n++;
    p = oe;
  }
  if (n == 0) { tft.setCursor(4, rowY0); tft.print("nothing has reported yet"); }

  if (!portrait) {
    tft.setCursor(4, 231);
    tft.print("nodes up " + String(up) + "/" + String(n) + "   src /api/status");
  } else {
    // two short lines beside the pinned leprechaun, left of the hamburger
    tft.setCursor(106, 292); tft.print("nodes up " + String(up) + "/" + String(n));
    tft.setCursor(106, 303); tft.print("src /api/status");
  }
  tft.setTextWrap(true, false);
  shownKind = SHOWN_JSON;
  shownText = j;
  drawColorButton();
  drawCharacter();
  return true;
}

void drawFallbackText(const String& text) {
  if (menuOpen || calibrating) { shownKind = SHOWN_FALLBACK; shownText = text; return; }
  clearScreen();
  tft.setTextColor(COL_FG, COL_BG);
  tft.setTextFont(1); tft.setTextSize(1);
  tft.setTextWrap(true);
  tft.setCursor(0, 0);
  tft.println("[fallback: /api/status unavailable, page text]");
  tft.print(text);
  shownKind = SHOWN_FALLBACK;
  shownText = text;
  drawColorButton();
  drawCharacter();
}


void redrawLastScreen() {
  if (shownKind == SHOWN_JSON) drawStatusJson(shownText);
  else if (shownKind == SHOWN_FALLBACK) drawFallbackText(shownText);
  else if (shownKind == SHOWN_STATUS) drawStatus(shownText);
  else {
    clearScreen();
    drawColorButton();
  drawCharacter();
  }
}

// ----------------------------------------------------------------------------
// Networking
// ----------------------------------------------------------------------------
// v13: HTTP runs in its own task so a slow or dead master can never freeze the
// touch loop. connect/read timeouts are 2.5 s each (v12: 5 s default connect + 4 s
// read, twice per cycle because of the fallback request, all inside loop()).
bool httpGet(const char* url, String& body, int& code) {
  WiFiClient client;
  HTTPClient http;
  http.setConnectTimeout(HTTP_CONNECT_MS);
  http.setTimeout(HTTP_READ_MS);
  http.setReuse(false);
  if (!http.begin(client, url)) { code = -1; return false; }
  code = http.GET();
  bool ok = (code == HTTP_CODE_OK);
  if (ok) {
    int len = http.getSize();
    if (len > 65536) { ok = false; code = -10; }
    else body = http.getString();
  }
  http.end();
  return ok;
}

SemaphoreHandle_t fetchMux = nullptr;
TaskHandle_t fetchTaskHandle = nullptr;
volatile bool fetchWantPage = false;
bool fetchInFlight = false;
unsigned long fetchRequestedAt = 0;
bool fetchReady = false;      // guarded by fetchMux
bool fetchOk = false;
bool fetchWasPage = false;
int fetchCode = 0;
String fetchBody;

int statusFails = 0;
unsigned long lastPageFetch = 0;
unsigned long netAt = 0;
bool netShownError = false;

void fetchTask(void*) {
  esp_task_wdt_add(nullptr);
  for (;;) {
    esp_task_wdt_reset();
    if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(1000)) == 0) continue;
    bool page = fetchWantPage;
    String body;
    int code = -2;
    bool ok = false;
    if (WiFi.status() == WL_CONNECTED) {
      if (xSemaphoreTake(radioLock, pdMS_TO_TICKS(4000)) == pdTRUE) {
        httpActive = true;
        ok = httpGet(page ? PAGE_URL : STATUS_URL, body, code);
        httpActive = false;
        xSemaphoreGive(radioLock);
      } else {
        code = -3;   // radio busy scanning
      }
    }
    esp_task_wdt_reset();
    xSemaphoreTake(fetchMux, portMAX_DELAY);
    fetchOk = ok;
    fetchCode = code;
    fetchWasPage = page;
    fetchBody = body;
    fetchReady = true;
    xSemaphoreGive(fetchMux);
  }
}

void requestFetch(bool page) {
  if (fetchInFlight || fetchTaskHandle == nullptr) return;
  fetchWantPage = page;
  fetchInFlight = true;
  fetchRequestedAt = millis();
  xTaskNotifyGive(fetchTaskHandle);
}

// v17: Refresh menu entry -> next serviceFetch() pass fetches right away and the result is always redrawn.
void requestFetchNow() {
  lastFetch = millis() - FETCH_INTERVAL_MS;
  lastShown = "";
}

void serviceFetch() {
  bool have = false, ok = false, page = false;
  int code = 0;
  String body;
  xSemaphoreTake(fetchMux, portMAX_DELAY);
  if (fetchReady) {
    have = true; ok = fetchOk; page = fetchWasPage; code = fetchCode;
    body = fetchBody; fetchBody = "";
    fetchReady = false;
  }
  xSemaphoreGive(fetchMux);
  if (fetchInFlight && !have && millis() - fetchRequestedAt > 20000) fetchInFlight = false;  // lost request

  if (have) {
    fetchInFlight = false;
    if (!page) {
      if (ok && (body == lastShown && shownKind == SHOWN_JSON)) {
        statusFails = 0; lastOkMs = millis();       // unchanged
      } else if (ok && drawStatusJson(body)) {
        statusFails = 0; lastOkMs = millis();
        lastShown = body;
        Serial.println("status ok, " + String(body.length()) + " bytes");
      } else {
        statusFails++;
        Serial.println(ok ? "status JSON not in expected shape" : "status HTTP " + String(code));
        // Fallback only after repeated failures, and not more often than every 10 s.
        // /api/status keeps being polled, so the normal screen returns when it works.
        if (statusFails >= STATUS_FAILS_FOR_FALLBACK && millis() - lastPageFetch >= PAGE_RETRY_MS) {
          lastPageFetch = millis();
          requestFetch(true);
        }
      }
    } else if (statusFails > 0) {   // ignore a late page result if status already recovered
      if (ok) {
        String text = stripHtml(body);
        if (text.length() == 0) text = "(empty page)";
        if (text != lastShown) { drawFallbackText(text); lastShown = text; }
      } else if (shownKind != SHOWN_STATUS || lastShown.length()) {
        drawStatus("ERROR: HTTP " + String(code) + "\n" + String(STATUS_URL) + "\nretrying...");
        lastShown = "";
      }
    }
  }

  if (netState == NET_UP && !fetchInFlight && millis() - lastFetch >= FETCH_INTERVAL_MS) {
    lastFetch = millis();
    requestFetch(false);
  }
}

// v13: non-blocking join. v12's connectWiFi() blocked loop() for up to 16 s
// (15 s wait + 1 s delay) on every retry, with touch dead the whole time.
void startJoin() {
  stopSniff();
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  netState = NET_JOINING;
  netAt = millis();
  drawStatus("Joining " + String(WIFI_SSID) + " ...\n\nNo network? Hold M1 BOOT\n~1 s to enable hotspot.");
}

void serviceWiFi() {
  wl_status_t st = WiFi.status();
  if (netState == NET_UP) {
    if (st != WL_CONNECTED) {
      Serial.println("Wi-Fi lost");
      netState = NET_WAIT;
      netAt = millis();      // give auto-reconnect WIFI_RETRY_MS first
      netShownError = false;
      drawStatus("Lost " + String(WIFI_SSID) + ", rejoining ...");
      lastShown = "";
    }
    return;
  }
  if (st == WL_CONNECTED) {
    String ip = WiFi.localIP().toString();
    Serial.println("Connected, IP " + ip + " RSSI " + String(WiFi.RSSI()));
    drawStatus("Connected  " + ip + "\nRSSI " + String(WiFi.RSSI()) + " dBm");
    netState = NET_UP;
    lastShown = "";
    statusFails = 0;
    lastFetch = millis() - FETCH_INTERVAL_MS;   // fetch right away
    lastScanKick = millis();                     // first scan 45 s after joining
    if (!sniffOn && !wifiScanBusy) startSniff();
    return;
  }
  if (netState == NET_JOINING) {
    if (millis() - netAt < WIFI_TIMEOUT_MS) return;
    Serial.println("Failed to connect");
    WiFi.disconnect();
    netState = NET_WAIT;
    netAt = millis();
    drawStatus("ERROR: cannot join " + String(WIFI_SSID) +
               "\nHotspot off? Hold M1 BOOT ~1 s.\nRetrying...");
    startSniff();
    return;
  }
  // NET_WAIT
  if (wifiScanBusy) return;               // never begin a join during a scan
  if (millis() - netAt >= WIFI_RETRY_MS) startJoin();
}


void loadTouchCalibration() {
  if (prefs.getBool("calok", false)) {
    touchCalSwap = prefs.getBool("calswap", false);
    touchCalX0 = prefs.getLong("cx0", 200);
    touchCalX1 = prefs.getLong("cx1", 3700);
    touchCalY0 = prefs.getLong("cy0", 240);
    touchCalY1 = prefs.getLong("cy1", 3800);
    touchCalSX0 = prefs.getShort("cxt0", CAL_MARGIN);
    touchCalSX1 = prefs.getShort("cxt1", 319 - CAL_MARGIN);
    touchCalSY0 = prefs.getShort("cyt0", CAL_MARGIN);
    touchCalSY1 = prefs.getShort("cyt1", 239 - CAL_MARGIN);
    if (touchCalX0 != touchCalX1 && touchCalY0 != touchCalY1) touchCalOk = true;
    return;
  }
  if (!sdOk || !SD.exists("/cyd_touch_cal.txt")) return;
  File f = SD.open("/cyd_touch_cal.txt", FILE_READ);
  if (!f) return;
  bool ok = false;
  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    int eq = line.indexOf('=');
    if (eq < 0) continue;
    String k = line.substring(0, eq);
    String v = line.substring(eq + 1);
    if (k == "ok") ok = v.toInt() != 0;
    else if (k == "swap") touchCalSwap = v.toInt() != 0;
    else if (k == "x0") touchCalX0 = v.toInt();
    else if (k == "x1") touchCalX1 = v.toInt();
    else if (k == "y0") touchCalY0 = v.toInt();
    else if (k == "y1") touchCalY1 = v.toInt();
    else if (k == "sx0") touchCalSX0 = v.toInt();
    else if (k == "sx1") touchCalSX1 = v.toInt();
    else if (k == "sy0") touchCalSY0 = v.toInt();
    else if (k == "sy1") touchCalSY1 = v.toInt();
  }
  f.close();
  if (ok && touchCalX0 != touchCalX1 && touchCalY0 != touchCalY1) {
    touchCalOk = true;
    saveTouchCalibration();
  }
}

#if HZ_HAS_BOOT_CHECK
// ESP32E "display check": hold BOOT (IO0) for 3 s while the firmware runs. Six colour bars are drawn; a BOOT tap steps
// through the four combinations (invert off/on x BGR/RGB), a BOOT hold of 1.5 s saves the shown one in NVS and restarts.
// Right setting: the bars look like their names, BLACK is black and WHITE is white. Nothing is saved on timeout (2 min).
static void hzDrawCheck(bool inv, bool bgr) {
  hzInv = inv; hzBgr = bgr;
  tft.invertDisplay(inv);
  hzSetRotation(1);
  tft.fillScreen(TFT_BLACK);
  static const uint16_t cols[6] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE, TFT_BLACK, TFT_YELLOW};
  static const char* names[6] = {"RED", "GREEN", "BLUE", "WHITE", "BLACK", "YELLOW"};
  static const uint16_t ink[6] = {TFT_WHITE, TFT_BLACK, TFT_WHITE, TFT_BLACK, TFT_WHITE, TFT_BLACK};
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextDatum(TC_DATUM);
  for (int i = 0; i < 6; i++) {
    int x = i * 53;
    tft.fillRect(x, 0, 53, 150, cols[i]);
    if (i == 4) tft.drawRect(x, 0, 53, 150, TFT_WHITE);
    tft.setTextColor(ink[i]);
    tft.drawString(names[i], x + 26, 66);
  }
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  char line[64];
  snprintf(line, sizeof(line), "invert %s    colour order %s", inv ? "ON" : "OFF", bgr ? "BGR" : "RGB");
  tft.drawString(line, 160, 160);
  tft.drawString("Each bar must look like its name", 160, 184);
  tft.drawString("BOOT tap: next   BOOT hold 1.5 s: save", 160, 206);
  tft.setTextDatum(TL_DATUM);
}

static void runDisplayCheck() {
  calibrating = true;      // every other screen update is suppressed while this runs
  menuOpen = false;
  bool inv = hzInv, bgr = hzBgr;
  hzDrawCheck(inv, bgr);
  unsigned long t0 = millis();
  while (digitalRead(HZ_BOOT_PIN) == LOW) { esp_task_wdt_reset(); delay(10); }   // let go of the opening press
  for (;;) {
    esp_task_wdt_reset();
    if (digitalRead(HZ_BOOT_PIN) == LOW) {
      unsigned long d = millis();
      while (digitalRead(HZ_BOOT_PIN) == LOW && millis() - d < 1500) { esp_task_wdt_reset(); delay(10); }
      if (digitalRead(HZ_BOOT_PIN) == LOW) {                       // long press: save + restart
        prefs.putBool("dinv", inv);
        prefs.putBool("dbgr", bgr);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setTextDatum(TC_DATUM);
        tft.drawString("Saved. Restarting...        ", 160, 160);
        delay(900);
        ESP.restart();
      }
      int idx = ((inv ? 2 : 0) + (bgr ? 1 : 0) + 1) & 3;           // short press: next combination
      inv = (idx & 2) != 0;
      bgr = (idx & 1) != 0;
      hzDrawCheck(inv, bgr);
      t0 = millis();
      delay(60);
    }
    if (millis() - t0 > 120000UL) ESP.restart();                  // abandoned: back to the stored setting
    delay(10);
  }
}

static void serviceBootKey() {
  static unsigned long downAt = 0;
  if (digitalRead(HZ_BOOT_PIN) == LOW) {
    if (!downAt) downAt = millis();
    else if (millis() - downAt >= 3000) { downAt = 0; runDisplayCheck(); }
  } else {
    downAt = 0;
  }
}
#endif   // HZ_HAS_BOOT_CHECK

void setup() {
  Serial.begin(115200);
  // v13: task watchdog on the loop task (and the fetch task). If either stops
  // feeding it for 20 s the board panics and restarts instead of hanging.
  esp_task_wdt_init(WDT_TIMEOUT_S, true);
  esp_task_wdt_add(nullptr);
  pinMode(BL_PIN, OUTPUT);
  digitalWrite(BL_PIN, HZ_BL_ACTIVE_HIGH ? HIGH : LOW);   // full on until the PWM takes over after tft.init()
#if HZ_PARK_UNUSED_PINS
  hzParkUnusedPins();
#endif
#if HZ_HAS_BOOT_CHECK
  pinMode(HZ_BOOT_PIN, INPUT_PULLUP);
#endif
  tft.init();
  prefs.begin("cyd", false);   // ESP32E: opened before the first rotation call (panel options are stored here too)
  backlightBegin();            // v17: LEDC PWM on BL_PIN at the saved brightness (after tft.init())
  hzApplyPanelOptions();       // CYD: invertDisplay(false) as before; E32R32P: stored / default (off) + BGR
  hzSetRotation(1);            // landscape until the saved rotate step is read below
  pinMode(T_CS, OUTPUT);
  digitalWrite(T_CS, HIGH);
  pinMode(T_IRQ, INPUT);
  colorIndex = prefs.getUChar("fg", 0);
  if (colorIndex < 0 || colorIndex >= NEON_COUNT) colorIndex = 0;
  landSX = prefs.getShort("sx", SPRITE_DEFAULT_X);
  landSY = prefs.getShort("sy", SPRITE_DEFAULT_Y);
  rot = prefs.getUChar("rot", 0) & 3;   // v16: saved rotate step
  applyLayout();      // rotation, geometry, sprite position (clamped; old saves pulled on screen)
  applyColor();
  clearScreen();

  radioLock = xSemaphoreCreateMutex();
  fetchMux = xSemaphoreCreateMutex();
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  setupDevices();
  loadTouchCalibration();
#if HZ_AUTOCAL_FIRST_BOOT
  if (!touchCalOk) { calAuto = true; calAutoAt = millis(); startTouchCalibration(); }   // ESP32E: unknown panel mapping
#endif
  xTaskCreatePinnedToCore(fetchTask, "fetch", 8192, nullptr, 1, &fetchTaskHandle, 0);
  netState = NET_WAIT;
  netAt = millis() - WIFI_RETRY_MS;   // first join starts on the first loop pass
  lastFetch = millis();
  esp_task_wdt_reset();
}

void loop() {
  esp_task_wdt_reset();
#if HZ_HAS_BOOT_CHECK
  serviceBootKey();
#endif
  handleTouch();
  serviceWiFi();
  serviceScans();
  serviceSniff();
  serviceCalibration();
  serviceAlertCycle();
  serviceCharacter();
  serviceEyePulse();
  if (resetArmed && millis() - resetArmedAt > RESET_CONFIRM_MS) disarmReset();   // v17
  serviceFetch();
  handleTouch();
  delay(10);
}
