// ============================================================================
// Hellzgate_CYD_Display_v19_1.ino  v19.1  --  adds Evil Santa Claus (5th character) + Evil Grinch (6th character)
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
// Hellzgate_CYD_Display.ino  v18.1  --  BUILD FOR HARDWARE TEST, NOT TESTED ON HARDWARE
// v18.1 changes (from v18.0 subtle-dim PCB background build, Dec 11 2026; V18.1_NOTES.md):
//   * Portrait: the 144 px v18 characters (Punk / Evil / Night Raven) are drawn at 2/3 scale (96x96 slot pinned at
//     (0,224)), speech bubble right of the slot at (100,226); the node table always shows all 9 rows (last row
//     y 166-173, 50 px above the slot). Landscape layout unchanged.
//   * Menu chrome always silver (COL_SILVER 0xB5B7 = RGB 176,180,184): border + header separator, X close, title.
//   * Reset removed from the menu; Refresh = full reset (color, rotation, character + leprechaun position,
//     brightness -> defaults, saved to NVS; touch calibration and panel options kept), then repaint + fetch.
//   * Flash fix: the 3 s /api/status poll no longer clears the screen. Only the first draw of the status screen
//     (jsonScreenReady == false) does clearScreen(); later polls diff each text line against a cache and repaint only
//     changed lines through one reused 320x16 TFT_eSprite (PCB background slice + text + character pixels on top,
//     one pushSprite per line). The character is never redrawn by a poll.
//   * System submenu: firmware version (HZ_FW_VERSION "v18.1"), numeric battery % (3.2in: ADC IO34, 1:2 divider;
//     2.8in: N/A, no sense pin), board.
//   * Dimmer -/+ in the menu header: 5 % steps, 20..100 %, NVS "bl" (v17 code kept, reset by Refresh).
//   * Screen Timeout submenu: 15 seconds / 30 seconds / 60 seconds / 120 seconds / Never (NVS "sto", default Never).
//     After the idle time with no touch the backlight goes off; the next touch only wakes it (that touch is dropped).
//   * Boot splash: red plasma Hellzgate logo v5 (splash_red_plasma.h, 320x240 256-color RGB565 LUT + 7-frame chasing
//     diamond dot strip) for 10 s, dots at 360 ms/frame. Portrait shows the centre 240 columns.
// ----------------------------------------------------------------------------
// Hellzgate_CYD_Display.ino  v18  --  (v18.0 header follows)
// v18 changes (from v17 = v16.1 + the v17 menu plan, Dec 10 2026):
//   * Hamburger menu redrawn after the v18 mockups (/workspace/cyd-punk/menu-v18): 200x215 right-side panel
//     (landscape x 116-315, y 22-236), 1 px border, 26 px header with the title (font 2), the v17 dimmer "-  NN%  +"
//     and the X close. Top level: Colors >, Refresh, Reset, Rotate, Calibrate Touch, Deep Sleep, Character >
//     (7 rows x 26 px; the mockup had 6 x 30 px before Deep Sleep was added). Spam / evil-twin options stay removed.
//   * Character submenu (4 rows x 45 px, radio + 30x30 thumbnail): Punk (DEFAULT), The Leprechaun (v17 sprite,
//     unchanged), Evil Leprechaun (v4b small ears, 144 px), Night Raven (v3, tagged NEW, pending Big's keep/drop).
//     Saved in NVS key "chr" like the color ("fg"). The header title ("< Character") goes back.
//   * Colors submenu (8 rows x 23 px, radio + swatch): Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue,
//     HZ Red (index 5, RGB 255,0,32 = 0xF804, as in v15), White, < Back. Saved indexes unchanged.
//   * v18 characters (v18_sprites.h, generated by tools/gen_v18_sprites.py): Punk slot (118,87) bubble (198,86),
//     Evil (130,87) bubble (246,94), Night Raven (132,87) bubble (222,86); theme pixels (Punk mohawk/eyes, Evil HZ +
//     eyes + glow, Raven eyes) follow the selected menu color.
//   * Battery icon 26x13 directly left of the hamburger: x 263-288, y 222-234 (3 px gap, vertically centred).
//   * Deep Sleep: bubble "To wake, / tap 3 times" for 3 s (touches ignored), backlight off, XPT2046 power-down with
//     PENIRQ on, ext0 wake on T_IRQ (GPIO36) LOW; the first tap wakes the chip briefly with the display off and two
//     more taps within 1.5 s confirm, otherwise it goes straight back to deep sleep (hzWakeGate()).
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
#include "v18_sprites.h"     // v18 characters + menu thumbnails (generated)
#include "v19_santa_sprite.h" // v19.1: Evil Santa Claus sprite + menu thumbnail (generated)
#include "v19_grinch_sprite.h" // v19.1: Evil Grinch (solo) sprite + menu thumbnail (generated)
#include "v18_bg.h"          // v18-bg: Hell's Gate circuit board background (generated, 256-color RGB565 LUT + 1 B/px)
#include "splash_red_plasma.h"   // v18.1: boot splash (red plasma Hellzgate logo v5)
#define HZ_FW_VERSION "v19.1"
#include <esp_sleep.h>
#include <driver/gpio.h>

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


// v18-bg: the screen background is the Hell's Gate circuit board (v18_bg.h, drawBgFull / drawBgRect). COL_BG stays
// black and is only used INSIDE the open menu panel (solid black like the mockups). Text color is one of seven presets (HZ Red added in v15, WHITE in v16.1),
// chosen from the touchscreen color menu. Default is neon green.
uint16_t COL_BG = 0x0000;
uint16_t COL_FG = 0x3FE2;

// ---- v18-bg: Hell's Gate circuit board background --------------------------------------------------------
// Source /workspace/cyd-punk/bg_hellsgate_v6_silk_lowerleft_320x240.png (the background of the menu-v18 mockups).
// Stored as V18_BG_PAL[256] RGB565 (native uint16 values, the same form fillRect() takes) + V18_BG_IDX[320*240].
// Landscape (320x240): 1:1. Portrait (240x320): image columns 0..239 (left part, keeps the lower-left silkscreen);
// screen rows 80..319 are image rows 0..239 and screen rows 0..79 mirror image rows 79..0 (traces stay continuous
// at the seam, no upside-down lettering), so no read ever leaves the array.
// Byte order: TFT_eSPI 2.5.43 pushColors(data, len, swap=true) sets _swapBytes and goes through
// pushSwapBytePixels() (DAT8TO32: high byte first on the wire), exactly like fillRect()/pushBlock(), which send
// (color<<8 | color>>8). So the native RGB565 values in lineBuf reach the panel in the same order as fillRect colors.
// v19: bgSrcRow / bgPixel / drawBgRectTx / drawBgRect / drawBgFull live in v19_draw.h (shifted + dimmed + tinted).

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
// v18: menu labels as in the mockups (NEON[].name is kept for compatibility)
const char* const COLOR_LABELS[7] = { "Neon Green", "Neon Orange", "Neon Pink", "Neon Purple", "Neon Blue", "HZ Red", "White" };

// ---- v18 characters ------------------------------------------------------------------------------
enum { CHAR_PUNK = 0, CHAR_LEP = 1, CHAR_EVIL = 2, CHAR_RAVEN = 3, CHAR_SANTA = 4, CHAR_GRINCH = 5, CHAR_COUNT = 6 };   // v19.1: + Evil Santa, + Evil Grinch
const char* const CHAR_NAMES[CHAR_COUNT] = { "Punk", "The Leprechaun", "Evil Leprechaun", "Night Raven", "Evil Santa", "Evil Grinch" };
const char* const CHAR_TAGS[CHAR_COUNT] = { "DEFAULT", nullptr, nullptr, "NEW", "NEW", "NEW" };   // NEW: Night Raven is PENDING Big's keep/drop call
const char* const CHAR_BUBBLE2[CHAR_COUNT] = { "punk", "leprechaun", "evil one", "night raven", "evil santa", "evil grinch" };
int charIndex = CHAR_PUNK;      // NVS "chr" (default Punk)
// landscape 144x144 slot (top-left) and speech bubble (top-left), from the approved full-screen mockups
const int16_t CHAR_SLOT_X[CHAR_COUNT] = { 118, 0, 130, 132, 0, 0 };
const int16_t CHAR_SLOT_Y[CHAR_COUNT] = { 87, 0, 87, 87, 0, 0 };
const int16_t CHAR_BUB_X[CHAR_COUNT]  = { 198, 0, 246, 222, 0, 0 };
const int16_t CHAR_BUB_Y[CHAR_COUNT]  = { 86, 0, 94, 86, 0, 0 };
const int V18_SLOT = 144;
const HzSprite* charSprite(int c) {
  return c == CHAR_PUNK ? &PUNK_SPR : (c == CHAR_EVIL ? &EVIL_SPR : (c == CHAR_RAVEN ? &RAVEN_SPR : (c == CHAR_SANTA ? &SANTA_SPR : (c == CHAR_GRINCH ? &GRINCH_SPR : nullptr))));
}

// v16: rotate step 0..3 (see touch_logic.h), saved in NVS key "rot"
uint8_t rot = 0;
bool isPortrait() { return tl_isPortrait(rot); }

// v16: leprechaun runtime colors (set by applyColor)
uint16_t lepHzColor = 0xFFFF;
uint8_t eyeRGB[3] = {90, 255, 41};       // main eye color (palette index 7)
uint8_t eyeHiRGB[3] = {231, 255, 165};   // eye highlight (palette index 8)

bool menuOpen = false;

const uint16_t COL_SILVER = 0xB5B7;  // RGB 176,180,184 (duller than white 0xFFFF): menu chrome + v19 info labels
#include "v19_draw.h"                // v19: background, characters, slot text compositor, screen builders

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

// v19: eyeLevelDrawn, hzClamp255, buildV18Palette -> v19_draw.h
void applyColor() {
  // v19: one place rebuilds every theme-derived color (COL_FG, leprechaun HZ/eyes, v18 sprite palette, tinted
  // background palette). Callers redraw the whole screen afterwards, so nothing keeps an old theme color.
  v19ApplyTheme();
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

// ---- v18 battery (V18_NOTES "Battery position revision") -------------------------------------------
// 26x13 px including the 1 px black outline and the nub, directly LEFT of the hamburger with a 3 px gap and
// vertically centred on it: landscape x 263-288, y 222-234 (hamburger x 292-315, y 221-236); portrait the same
// offset from the portrait hamburger (x 182-207, y 301-313). Rim 1 px in the theme color, black interior that
// fills left to right in 5 % steps (17 px fill track). Neither board has a known battery-sense pin, so the
// level is 100 % (USB, no battery: shown full, per the notes) unless HZ_BAT_ADC_PIN is defined.
#ifndef HZ_BAT_ADC_PIN
#define HZ_BAT_ADC_PIN -1
#endif
// v18.1: batteryPctExact() = numeric percent (System menu), -1 when the board has no sense pin.
int batteryMv = -1;
int batteryPctExact() {
#if HZ_BAT_ADC_PIN >= 0
  uint32_t acc = 0;
  for (int i = 0; i < 16; i++) acc += analogReadMilliVolts(HZ_BAT_ADC_PIN);
  int mv = (int)(acc / 16) * 2;                                 // 1:2 divider (R2/R3)
  batteryMv = mv;
  int p = (int)((long)(mv - 3300) * 100 / (4200 - 3300));
  if (p < 0) p = 0; if (p > 100) p = 100;
  return p;
#else
  return -1;
#endif
}
uint8_t batteryPct() {
  int p = batteryPctExact();
  if (p < 0) return 100;                                        // no sense pin: shown full (USB), per V18_NOTES
  return (uint8_t)((p / 5) * 5);
}
uint8_t batteryIconPct = 255;
void drawBattery() {
  batteryIconPct = batteryPct();
  v19DrawBatteryIcon(HAM_X, HAM_Y, batteryIconPct);   // unchanged v18 icon (v19_draw.h)
}

void drawColorButton() {
  if (menuOpen || calibrating) return;
  v19DrawHamburger(HAM_X, HAM_Y, HAM_W, HAM_H);
  drawBattery();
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
void drawCloseX() {                  // v18.1: always silver
  const int bx = TL_X_X, by = TL_X_Y;
  tft.drawRect(bx, by, TL_X_SIZE, TL_X_SIZE, COL_SILVER);
  for (int k = 4; k < 16; k++) {
    tft.fillRect(bx + k, by + k, 2, 1, COL_SILVER);
    tft.fillRect(bx + k, by + 19 - k, 2, 1, COL_SILVER);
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
void menuText(const char* s, int x, int y, uint16_t c) {
  tft.setTextFont(1); tft.setTextSize(1); tft.setTextDatum(TL_DATUM); tft.setTextColor(c);   // transparent background
  tft.drawString(s, x, y);
}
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
  int w = (int)strlen(b) * 6;                                        // v18: native GLCD font 1 (mockup)
  int cx = (mx + S + px) / 2;
  menuText(b, cx - w / 2, by + 6, COL_FG);
}

// ---- v18 menu (mockups /workspace/cyd-punk/menu-v18) ------------------------------------------------
#ifndef HZ_MENU_BORDER_SILVER
#define HZ_MENU_BORDER_SILVER 1     // v18.1: 1 = silver 0xB5B7 border (V18.1_NOTES "Always-silver menu chrome"); 0: theme color (v18)
#endif
static inline uint16_t menuBorderColor() { return HZ_MENU_BORDER_SILVER ? COL_SILVER : COL_FG; }
static inline uint16_t themeScaled(int f256) {
  return tft.color565((NEON[colorIndex].r * f256) >> 8, (NEON[colorIndex].g * f256) >> 8, (NEON[colorIndex].b * f256) >> 8);
}
#define COL_DIVIDER themeScaled(115)   // 45 % theme: row dividers
#define COL_SELROW  themeScaled(56)    // 22 % theme: selected row fill
const char* const TOP_LABELS[TL_TOP_ITEMS] = { "Appearance", "Display", "Refresh", "System" };
const char* const APP_LABELS[TL_APP_ITEMS] = { "Colors", "Character" };
const char* const DSP_LABELS[TL_DSP_ITEMS] = { "Rotate", "Screen Timeout", "Deep Sleep", "Calibrate Touch" };
// v18.1 Screen Timeout (NVS "sto", index into these tables; default Never)
const uint16_t TIMEOUT_SECS[TL_TMO_ITEMS] = { 15, 30, 60, 120, 0 };
const char* const TIMEOUT_LABELS[TL_TMO_ITEMS] = { "15 seconds", "30 seconds", "60 seconds", "120 seconds", "Never" };
const uint8_t TIMEOUT_DEFAULT = 4;
uint8_t timeoutIndex = TIMEOUT_DEFAULT;
const char* const SYS_LABELS[TL_SYS_ITEMS] = { "Firmware", "Battery", "Board" };

const char* menuTitle() {
  if (tl_menuLevel == TL_LVL_COLORS) return "< Colors";
  if (tl_menuLevel == TL_LVL_CHAR) return "< Character";
  if (tl_menuLevel == TL_LVL_TIMEOUT) return "< Timeout";
  if (tl_menuLevel == TL_LVL_SYS) return "< System";
  if (tl_menuLevel == TL_LVL_APPEAR) return "< Appear";
  if (tl_menuLevel == TL_LVL_DISPLAY) return "< Display";
  return "MENU";
}
const char* menuLabel(int row) {
  if (tl_menuLevel == TL_LVL_COLORS) return row < NEON_COUNT ? COLOR_LABELS[row] : "< Back";
  if (tl_menuLevel == TL_LVL_CHAR) return (row >= 0 && row < CHAR_COUNT) ? CHAR_NAMES[row] : "";
  if (tl_menuLevel == TL_LVL_TIMEOUT) return (row >= 0 && row < TL_TMO_ITEMS) ? TIMEOUT_LABELS[row] : "";
  if (tl_menuLevel == TL_LVL_SYS) return (row >= 0 && row < TL_SYS_ITEMS) ? SYS_LABELS[row] : "";
  if (tl_menuLevel == TL_LVL_APPEAR) return (row >= 0 && row < TL_APP_ITEMS) ? APP_LABELS[row] : "";
  if (tl_menuLevel == TL_LVL_DISPLAY) return (row >= 0 && row < TL_DSP_ITEMS) ? DSP_LABELS[row] : "";
  return (row >= 0 && row < TL_TOP_ITEMS) ? TOP_LABELS[row] : "";
}
// v18.1 restructure: menu item labels in TFT_eSPI font 2 (16 px tall, proportional). The header title stays font 2
// as before; the brightness "NN%" and the character tags stay font 1.
void menuLabelText(const char* s, int x, int y, uint16_t c) {
  tft.setTextFont(2); tft.setTextSize(1); tft.setTextDatum(TL_DATUM); tft.setTextColor(c);   // transparent background
  tft.drawString(s, x, y);
}
static void menuLabelPos(int row, int& x, int& y) {
  const int H = POP_ROW_H, t = tl_rowTop(row);
  if (tl_menuLevel == TL_LVL_COLORS) {
    x = POP_X + (row == TL_ROW_BACK ? 10 : 43);
    y = t + (H - 16) / 2;                                   // 23 px rows: y = t + 3
    if (row < NEON_COUNT) y = t + 5 + 5 - 8;                // centred on the 11 px swatch (swatch y+5 .. y+15)
  }
  else if (tl_menuLevel == TL_LVL_CHAR) { x = POP_X + 55; y = t + (H - 2 - 16) / 2; }
  else if (tl_menuLevel == TL_LVL_TIMEOUT) { x = POP_X + 24; y = t + (H - 2 - 16) / 2; }
  else { x = POP_X + 10; y = t + (H - 2 - 16) / 2; }        // top, Appearance, Display, System
}
static void drawChevron(int x, int y, uint16_t c) {           // 5x9 right chevron
  for (int i = 0; i < 5; i++) { tft.drawPixel(x + i, y + i, c); tft.drawPixel(x + i, y + 8 - i, c); }
}
static void drawRadio(int cx, int cy, bool on, uint16_t c) {   // 9x9 rounded box, filled 5x5 dot when selected
  tft.drawFastHLine(cx - 3, cy - 4, 7, c); tft.drawFastHLine(cx - 3, cy + 4, 7, c);
  tft.drawFastVLine(cx - 4, cy - 3, 7, c); tft.drawFastVLine(cx + 4, cy - 3, 7, c);
  if (on) {
    tft.fillRect(cx - 2, cy - 2, 5, 5, c);
    tft.drawPixel(cx - 2, cy - 2, TFT_BLACK); tft.drawPixel(cx + 2, cy - 2, TFT_BLACK);
    tft.drawPixel(cx - 2, cy + 2, TFT_BLACK); tft.drawPixel(cx + 2, cy + 2, TFT_BLACK);
  }
}
static void drawThumb(int i, int x, int y) {                   // 30x30, 0x0000 = transparent
  const uint16_t* t = (i == CHAR_SANTA) ? SANTA_THUMB : (i == CHAR_GRINCH ? GRINCH_THUMB : HZ_THUMBS[i]);   // v19.1
  tft.startWrite();
  for (int yy = 0; yy < 30; yy++)
    for (int xx = 0; xx < 30; xx++) { uint16_t v = pgm_read_word(&t[yy * 30 + xx]); if (v) tft.drawPixel(x + xx, y + yy, v); }
  tft.endWrite();
}

void drawMenuRow(int row) {
  const int PX = POP_X, PW = POP_W, H = POP_ROW_H, y = tl_rowTop(row);
  const uint16_t fg = COL_FG;
  int lx, ly; menuLabelPos(row, lx, ly);
  if (tl_menuLevel == TL_LVL_COLORS) {
    tft.fillRect(PX + 1, y, PW - 2, H - 1, COL_BG);
    if (row > 0) tft.drawFastHLine(PX + 1, y - 1, PW - 2, COL_DIVIDER);
    if (row < NEON_COUNT) {
      bool sel = (row == colorIndex);
      if (sel) { tft.fillRect(PX + 2, y, PW - 4, H - 1, COL_SELROW); tft.fillRect(PX + 2, y, 2, H - 1, fg); }
      drawRadio(PX + 11, y + H / 2 - 1, sel, fg);
      tft.fillRect(PX + 21, y + 5, 16, 11, tft.color565(NEON[row].r, NEON[row].g, NEON[row].b));
      tft.drawRect(PX + 21, y + 5, 16, 11, COL_SILVER);
    }
    menuLabelText(menuLabel(row), lx, ly, fg);
    return;
  }
  tft.fillRect(PX + 1, y - 1, PW - 2, H - 1, COL_BG);
  if (row > 0) tft.drawFastHLine(PX + 1, y - 2, PW - 2, COL_DIVIDER);
  if (tl_menuLevel == TL_LVL_CHAR) {
    bool sel = (row == charIndex);
    if (sel) { tft.fillRect(PX + 2, y - 1, PW - 4, H - 1, COL_SELROW); tft.fillRect(PX + 2, y - 1, 2, H - 1, fg); }
    drawRadio(PX + 11, y + H / 2 - 1, sel, fg);
    drawThumb(row, PX + 20, y + (H - 2 - 30) / 2);
    menuLabelText(menuLabel(row), lx, ly, fg);
    const char* tag = CHAR_TAGS[row];
    if (tag) {
      int tw = (int)strlen(tag) * 6 + 6, tx = PX + PW - 5 - tw, ty = y + (H - 2 - 11) / 2;
      uint16_t tc = (row == CHAR_PUNK || row == CHAR_SANTA || row == CHAR_GRINCH) ? fg : COL_SILVER;
      tft.drawRect(tx, ty, tw, 11, tc);
      menuText(tag, tx + 3, ty + 2, tc);
    }
    return;
  }
  if (tl_menuLevel == TL_LVL_TIMEOUT) {             // v18.1: radio list
    bool sel = (row == timeoutIndex);
    if (sel) { tft.fillRect(PX + 2, y - 1, PW - 4, H - 1, COL_SELROW); tft.fillRect(PX + 2, y - 1, 2, H - 1, fg); }
    drawRadio(PX + 11, y + H / 2 - 1, sel, fg);
    menuLabelText(menuLabel(row), lx, ly, fg);
    return;
  }
  menuLabelText(menuLabel(row), lx, ly, fg);
  if (tl_menuLevel == TL_LVL_SYS) {                 // v18.1: read-only info, value right-aligned
    char v[32];
    if (row == 0) snprintf(v, sizeof v, "%s", HZ_FW_VERSION);
    else if (row == 1) {
      int p = batteryPctExact();
      if (p < 0) snprintf(v, sizeof v, "N/A");
      else snprintf(v, sizeof v, "%d%%  %d.%02dV", p, batteryMv / 1000, (batteryMv % 1000) / 10);
    } else snprintf(v, sizeof v, "%s", HZ_BOARD_SHORT);
    menuLabelText(v, PX + PW - 10 - tft.textWidth(v, 2), ly, fg);
    return;
  }
  bool chev = false;
  if (tl_menuLevel == TL_LVL_TOP) chev = (row == TL_ROW_APPEAR || row == TL_ROW_DISPLAY || row == TL_ROW_SYS);
  else if (tl_menuLevel == TL_LVL_APPEAR) chev = true;
  else if (tl_menuLevel == TL_LVL_DISPLAY) chev = (row == TL_DSP_ROW_TIMEOUT);
  if (chev) drawChevron(PX + PW - 14, y + (H - 2 - 9) / 2, fg);
}

void drawColorMenu() {            // (name kept from v16/v17) draws the popup at the current level
  menuOpen = true;
  tft.fillRect(POP_X, POP_Y, POP_W, POP_H, COL_BG);
  tft.drawRect(POP_X, POP_Y, POP_W, POP_H, menuBorderColor());
  tft.drawFastHLine(POP_X, TL_POP_SEP_Y, POP_W, menuBorderColor());
  tft.setTextFont(2); tft.setTextSize(1); tft.setTextDatum(TL_DATUM); tft.setTextColor(COL_SILVER);   // v18.1: silver title
  tft.drawString(menuTitle(), POP_X + 8, POP_Y + (TL_POP_HDR - 16) / 2);   // TFT_eSPI font 2 (wide glyphs render correctly)
  drawCloseX();
  drawBrightnessCtl();
  for (int i = 0; i < TL_POP_ITEMS; i++) drawMenuRow(i);
}

bool hitHamburger(int x, int y) { return tl_inHamburger(x, y); }

// v14: brief inverse flash of the picked row, then the action runs.
void flashRow(int row) {
  int y = tl_rowTop(row), top = (tl_menuLevel == TL_LVL_COLORS) ? y : y - 1;
  tft.fillRect(POP_X + 1, top, POP_W - 2, POP_ROW_H - 1, COL_FG);
  int lx, ly; menuLabelPos(row, lx, ly);
  menuLabelText(menuLabel(row), lx, ly, COL_BG);
  delay(140);
}

void redrawLastScreen();

void clampSpritePos() {
  // v19: the leprechaun is pinned bottom-left in both orientations (content column 15 at x 0, last row on the
  // bottom row), like the other characters. No drag.
  spriteX = v19LepX(); spriteY = v19LepY();
}

// v16: one place that applies the rotate step: TFT rotation, touch/menu geometry, hamburger
// and sprite position. Landscape steps use the v15 layout; portrait steps the bottom-pinned one.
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

bool jsonScreenReady = false;   // v18.1: status screen fully drawn; 3 s polls then repaint only changed lines
void clearScreen() {
  for (int i = 0; i < V19_MAX; i++) v19ClearSlot(v19Cur[i]);   // v19: no text slots on a cleared screen
  v19Hline = -1;
  drawBgFull();                 // v18-bg: circuit board instead of fillScreen(COL_BG)
  lepDrawn = false;
  v18Drawn = false;
  jsonScreenReady = false;
}

bool hitSprite(int x, int y) {
  (void)x; (void)y;
  return false;                  // v19: every character is pinned bottom-left, so nothing can be dragged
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
  tft.setTextColor(COL_FG);   // v18-bg: transparent over the board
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
// v18.1: Refresh = the full reset (the separate Reset item is gone). Color, rotation, character + leprechaun
// position and brightness go back to their defaults and are saved to NVS. Touch calibration (calok/cx0..cyt1),
// the panel options (dinv/dbgr) and the Screen Timeout choice are NOT touched. Then the menu closes, the screen is
// repainted from scratch and /api/status is fetched right away (the old v17 Refresh behaviour).
void menuRefresh() {
  menuOpen = false;                                   // first, so setBrightness() does not repaint the header
  tl_menuLevel = TL_LVL_TOP;
  colorIndex = V19_CHAR_THEME[CHAR_PUNK]; prefs.putUChar("fg", (uint8_t)colorIndex);   // v19: Punk -> Neon Pink
  rot = 0;                        prefs.putUChar("rot", 0);
  landSX = SPRITE_DEFAULT_X; landSY = SPRITE_DEFAULT_Y;
  prefs.putShort("sx", landSX);   prefs.putShort("sy", landSY);
  setBrightness(HZ_BL_MAX_PCT, true);
  charIndex = CHAR_PUNK;          prefs.putUChar("chr", CHAR_PUNK);   // v18: default character
  draggingSprite = false;
  applyLayout();
  applyColor();
  tl_reset(&touchSM);
  lepDrawn = false;
  clearScreen();
  redrawLastScreen();
  requestFetchNow();
}
bool touchDebug = true;
// v18.1 Screen Timeout: backlight off after TIMEOUT_SECS[timeoutIndex] s without a touch (0 = Never).
bool screenOff = false;
bool wakeSwallow = false;          // the touch that woke the screen is dropped until the finger lifts
unsigned long lastActivityMs = 0;
unsigned long lastTouchDownMs = 0;
void screenTimeoutOff() {
  screenOff = true;
  ledcWrite(HZ_BL_PWM_CH, HZ_BL_ACTIVE_HIGH ? 0 : (1u << HZ_BL_PWM_BITS));
  Serial.println("SCREEN: timeout, backlight off");
}
void screenTimeoutWake() {
  screenOff = false;
  applyBacklight();                // saved dimmer level
  lastActivityMs = millis();
  Serial.println("SCREEN: wake on touch");
}
void serviceScreenTimeout() {
  if (calibrating) { lastActivityMs = millis(); return; }
  const uint16_t s = TIMEOUT_SECS[timeoutIndex < TL_TMO_ITEMS ? timeoutIndex : TIMEOUT_DEFAULT];
  if (screenOff || s == 0) return;
  if (millis() - lastActivityMs >= (unsigned long)s * 1000UL) screenTimeoutOff();
}

bool hitSpriteForSM(int x, int y) { return hitSprite(x, y); }

void menuDeepSleep();
void handleTouch() {
  static bool smInit = false;
  if (!smInit) { tl_init(&touchSM, hitSpriteForSM); smInit = true; }
  if (calibrating) { tl_reset(&touchSM); draggingSprite = false; return; }
  int x = 0, y = 0;
  bool down = readTouch(x, y);
  const unsigned long nowMs = millis();
  if (down) { lastActivityMs = nowMs; lastTouchDownMs = nowMs; }
  if (screenOff) {                                  // v18.1: any touch only wakes the backlight
    if (down) { screenTimeoutWake(); wakeSwallow = true; }
    tl_reset(&touchSM); draggingSprite = false;
    return;
  }
  if (wakeSwallow) {
    if (down || nowMs - lastTouchDownMs < 150) { tl_reset(&touchSM); return; }
    wakeSwallow = false;
  }
  TlOut o = tl_step(&touchSM, down, x, y, nowMs, menuOpen);
  switch (o.ev) {
    case TL_EV_OPEN_MENU:
      if (touchDebug) Serial.printf("TOUCH open-menu raw=%u,%u map=%d,%d\n", lastRawX, lastRawY, o.x, o.y);
      tl_menuLevel = TL_LVL_TOP;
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
        if (o.row == TL_ROW_BACK) { tl_menuLevel = tl_parentLevel(TL_LVL_COLORS); drawColorMenu(); }   // -> Appearance
        else if (o.row >= 0 && o.row < NEON_COUNT) {
          colorIndex = o.row;
          applyColor();
          prefs.putUChar("fg", (uint8_t)colorIndex);   // saved immediately
          redrawWithMenu();                            // stays in the Colors submenu
        }
        break;
      }
      if (tl_menuLevel == TL_LVL_CHAR) {             // v18 Character submenu: pick, save, stay in the submenu
        if (o.row >= 0 && o.row < CHAR_COUNT) {
          charIndex = o.row;
          prefs.putUChar("chr", (uint8_t)charIndex);
          colorIndex = V19_CHAR_THEME[charIndex];     // v19: the character's own theme (Colors can override after)
          prefs.putUChar("fg", (uint8_t)colorIndex);
          draggingSprite = false;
          applyLayout();
          applyColor();
          redrawWithMenu();
        }
        break;
      }
      if (tl_menuLevel == TL_LVL_TIMEOUT) {          // v18.1 Screen Timeout: pick, save, stay in the submenu
        if (o.row >= 0 && o.row < TL_TMO_ITEMS) {
          timeoutIndex = (uint8_t)o.row;
          prefs.putUChar("sto", timeoutIndex);
          lastActivityMs = millis();
          drawColorMenu();
        }
        break;
      }
      if (tl_menuLevel == TL_LVL_SYS) { drawMenuRow(o.row); break; }   // v18.1 System: read-only (re-reads battery)
      if (tl_menuLevel == TL_LVL_APPEAR) {           // v18.1 restructure: Colors > / Character >
        if (o.row == TL_APP_ROW_COLORS) { tl_menuLevel = TL_LVL_COLORS; drawColorMenu(); }
        else if (o.row == TL_APP_ROW_CHAR) { tl_menuLevel = TL_LVL_CHAR; drawColorMenu(); }
        else drawMenuRow(o.row);
        break;
      }
      if (tl_menuLevel == TL_LVL_DISPLAY) {          // v18.1 restructure: Rotate, Screen Timeout >, Deep Sleep, Calibrate Touch
        if (o.row == TL_DSP_ROW_TIMEOUT) { tl_menuLevel = TL_LVL_TIMEOUT; drawColorMenu(); }
        else if (o.row == TL_DSP_ROW_SLEEP) menuDeepSleep();
        else if (o.row == TL_DSP_ROW_CAL) { tl_menuLevel = TL_LVL_TOP; startTouchCalibration(); }
        else if (o.row == TL_DSP_ROW_ROTATE) {
          rot = (uint8_t)((rot + 1) % 4);
          prefs.putUChar("rot", rot);
          applyLayout();
          tl_reset(&touchSM);
          redrawWithMenu();                          // stays in the Display submenu
        } else drawMenuRow(o.row);
        break;
      }
      // top level: Appearance >, Display >, Refresh, System >
      if (o.row == TL_ROW_APPEAR) { tl_menuLevel = TL_LVL_APPEAR; drawColorMenu(); }
      else if (o.row == TL_ROW_DISPLAY) { tl_menuLevel = TL_LVL_DISPLAY; drawColorMenu(); }
      else if (o.row == TL_ROW_SYS) { tl_menuLevel = TL_LVL_SYS; drawColorMenu(); }
      else if (o.row == TL_ROW_REFRESH) menuRefresh();
      else drawMenuRow(o.row);   // nothing to do: undo the flash
      break;
    }
    case TL_EV_BRIGHT_DOWN:
    case TL_EV_BRIGHT_UP:
      setBrightness((int)blPct + (o.ev == TL_EV_BRIGHT_UP ? HZ_BL_STEP_PCT : -HZ_BL_STEP_PCT), true);
      if (touchDebug) Serial.printf("TOUCH brightness %u%%\n", (unsigned)blPct);
      break;
    case TL_EV_BACK:                                  // submenu header title = one level up (v18.1 restructure)
      tl_menuLevel = tl_parentLevel(tl_menuLevel);
      drawColorMenu();
      break;
    case TL_EV_CLOSE_MENU:
      // v16: only the X box in the popup's upper-right corner produces this event.
      if (touchDebug) Serial.printf("TOUCH close-menu (X) at ui=%d,%d\n", o.x, o.y);
      menuOpen = false;
      tl_menuLevel = TL_LVL_TOP;   // v17: next open starts at the top level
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
// v19: lastLep*, lepIdx, lepIsHz, inEyeBox, scaled565, drawEyeBox and the blit live in v19_draw.h.

// pulse level 0..32 (0 = dim 45 %, 32 = bright + halo) from a cosine (eased) cycle.
// v17: 1400 -> 1800 ms (Big: "slow it just a bit, not super slow").
const unsigned long EYE_PULSE_MS = 1800;
int eyePulseLevelNow() {
  float ph = (float)(millis() % EYE_PULSE_MS) / (float)EYE_PULSE_MS;
  float p = 0.5f + 0.5f * cosf(6.2831853f * ph);
  return (int)(p * 32.0f + 0.5f);
}
void drawLeprechaun(int frameIndex, int x, int y, int scale) {
  (void)scale;   // always 1 since v13
  v19DrawLeprechaun(frameIndex, x, y, eyePulseLevelNow());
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

void drawSpeechBubble(int x, int y, const char* l1, const char* l2) {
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
  tft.drawString(l1, cx, y + 3);
  tft.drawString(l2, cx, y + 12);
  tft.setTextDatum(TL_DATUM);
}

// v19: mood label = text slot V19_MOOD, right-aligned under the footer (theme color, outlined).
static void v19UpdateMood() {
  const bool on = mood != MOOD_IDLE && millis() <= moodUntil && moodLabel && moodLabel[0];
  V19Slot ns; v19ClearSlot(ns);
  if (on) { char b[40]; snprintf(b, sizeof b, V19V "%s", moodLabel); v19SetRight(ns, tft.width(), isPortrait() ? 225 : 197, b); }   // v19.1: landscape mood label moved below the stacked SOURCE line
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
  // v19: bold title + word-wrapped font-2 lines through the slot compositor (outlined, theme color), one pass.
  v19BuildMessage(msg.c_str());
  v19CommitFull(-1, true);
  v18Drawn = true; lepDrawn = false; jsonScreenReady = false;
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

// v18.1 flash fix kept in v19: only the first draw of the status screen (jsonScreenReady == false) paints the whole
// screen; later 3 s polls rebuild the slots and recompose only the slots whose text or position changed
// (v19UpdateSlot: background + character + outline + text in one pass, nothing cleared first).
static void v19CopyStr(char* d, size_t n, const String& s) { strncpy(d, s.c_str(), n - 1); d[n - 1] = 0; }
bool drawStatusJson(const String& j) {
  if (menuOpen || calibrating) {
    if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;
    shownKind = SHOWN_JSON; shownText = j; return true;
  }
  // sanity check: the open-beta document always has these
  // ADJUST: if your firmware uses other top-level keys, change this check
  if (jFind(j, "nodes", 0, -1) < 0 || jFind(j, "counts", 0, -1) < 0) return false;

  static V19Status st;
  memset(&st, 0, sizeof st);
  int f, t;
  st.uptime = jNum(j, "uptime_s");
  st.hotspot = jNum(j, "hotspot") != 0; st.fan = jNum(j, "fan") != 0; st.wifiBle = jNum(j, "scan_mode") != 0;
  // session {name, running, on_card, seconds, records}
  if ((st.haveSession = jScope(j, "session", f, t))) {
    String nm = jRaw(j, "name", f, t); if (nm.length() == 0) nm = "-";
    v19CopyStr(st.name, 15, nm.substring(0, 14));
    st.running = jNum(j, "running", f, t) != 0; st.seconds = jNum(j, "seconds", f, t); st.records = jNum(j, "records", f, t);
  }
  // gnss {fix, lat, lon, alt_m, accuracy_m (only with fix), sats, quality, age_ms}
  if ((st.haveGnss = jScope(j, "gnss", f, t))) {
    st.fix = jNum(j, "fix", f, t) != 0; st.sats = jNum(j, "sats", f, t);
    if (st.fix) { v19CopyStr(st.lat, sizeof st.lat, jRaw(j, "lat", f, t)); v19CopyStr(st.lon, sizeof st.lon, jRaw(j, "lon", f, t)); }
  }
  // card {mounted, file, rows, saved, errors, free_mb}
  if ((st.haveCard = jScope(j, "card", f, t))) {
    st.mounted = jNum(j, "mounted", f, t) != 0; st.rows = jNum(j, "rows", f, t); st.saved = jNum(j, "saved", f, t);
    st.errors = jNum(j, "errors", f, t); st.freeMb = jNum(j, "free_mb", f, t);
  }
  // counts {scope, total, unique, identifiable, ap, ble, client, g2_4, g5, ...}
  if ((st.haveCounts = jScope(j, "counts", f, t))) {
    st.total = jNum(j, "total", f, t); st.unique = jNum(j, "unique", f, t); st.ident = jNum(j, "identifiable", f, t);
    st.ap = jNum(j, "ap", f, t); st.ble = jNum(j, "ble", f, t); st.client = jNum(j, "client", f, t);
    st.g24 = jNum(j, "g2_4", f, t); st.g5 = jNum(j, "g5", f, t);
  }
  // nodes [{id, link, state, records, frames, lost, ...}] -- first 9 shown, all counted for NODES UP
  int nf, nt;
  if ((st.haveNodes = jScope(j, "nodes", nf, nt))) {
    int p = nf + 1;
    while (p < nt) {
      int ob = j.indexOf('{', p);
      if (ob < 0 || ob >= nt) break;
      int oe = jEnd(j, ob);
      if (oe < 0) break;
      String s = jRaw(j, "state", ob, oe);
      if (s == "up") st.up++;
      if (st.shown < V19_NODE_ROWS) {
        V19Node& nd = st.node[st.shown++];
        nd.id = jNum(j, "id", ob, oe) + 1;
        v19CopyStr(nd.state, sizeof nd.state, s);
        nd.records = jNum(j, "records", ob, oe); nd.lost = jNum(j, "lost", ob, oe);
      }
      st.nNodes++;
      p = oe;
    }
  }
  const int hline = v19BuildDashboard(st);

  if (!jsonScreenReady || hline != v19Hline) {
    // first entry: whole screen in one pass (background, character, divider, text), then hamburger/battery
    v19CommitFull(hline, true);
    v18Drawn = true; lepDrawn = false;
    jsonScreenReady = true;
    shownKind = SHOWN_JSON;
    shownText = j;
    drawColorButton();
    drawCharacter();
    return true;
  }
  // later polls: recompose only the changed slots. Character untouched unless a slot overlaps the leprechaun.
  bool lepHit = false, chromeHit = false;
  int cx, cy, cw, ch; v19CharRect(cx, cy, cw, ch);
  for (int i = 0; i < V19_MAX; i++) {
    if (i == V19_MOOD) continue;
    int x0, y0, x1, y1;
    if (!v19UpdateSlot(i, v19New[i], true, x0, y0, x1, y1)) continue;
    if (charIndex == CHAR_LEP && x0 < cx + cw && x1 >= cx && y0 < cy + ch && y1 >= cy) lepHit = true;
    if (x1 >= HAM_X - 31 && y1 >= HAM_Y - 1 && y0 <= HAM_Y + HAM_H + 1) chromeHit = true;
  }
  if (chromeHit) drawColorButton();
  if (lepHit) { lepDrawn = false; drawCharacter(); }
  shownKind = SHOWN_JSON;
  shownText = j;
  return true;
}

void drawFallbackText(const String& text) {
  if (menuOpen || calibrating) { shownKind = SHOWN_FALLBACK; shownText = text; return; }
  clearScreen();
  tft.setTextColor(COL_FG);   // v18-bg: transparent over the board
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
  jsonScreenReady = false;      // v18.1: rotation / theme / character / menu close / drag -> full redraw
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


// ---- v18 Deep Sleep + triple-tap wake ------------------------------------------------------------------
// Menu "Deep Sleep" (there is no Power Off item): close the menu, show the active character's speech bubble
// "To wake," / "tap 3 times" for 3 s (touches ignored), backlight off, panel DISPOFF + SLPIN, XPT2046 power-down
// with PENIRQ enabled (PD1:PD0 = 00), ext0 wake on T_IRQ (GPIO36, active LOW; board_config.h HZ_T_IRQ).
// Wake: the FIRST tap only wakes the chip (display stays off); hzWakeGate() then needs TWO more distinct taps
// (debounced, each separated by a release) within 1.5 s, else it goes straight back to deep sleep.
// No button hold or reset is used for waking (a reset/power cycle still cold-boots, as on any ESP32).
const unsigned long SLEEP_BUBBLE_MS = 3000;
const unsigned long WAKE_TAP_WINDOW_MS = 1500;
const unsigned long WAKE_DEBOUNCE_MS = 30;
RTC_DATA_ATTR uint32_t hzSleepCount = 0;

static void hzSleepHolds(bool on) {
  const gpio_num_t pins[2] = { (gpio_num_t)BL_PIN, (gpio_num_t)HZ_T_CS };
  for (int i = 0; i < 2; i++) { if (on) gpio_hold_en(pins[i]); else gpio_hold_dis(pins[i]); }
  if (on) gpio_deep_sleep_hold_en(); else gpio_deep_sleep_hold_dis();
}
static bool hzIrqStable(int level, unsigned long ms) {        // T_IRQ at 'level' for ms (5 ms samples)
  unsigned long t0 = millis();
  while (millis() - t0 < ms) { if (digitalRead(HZ_T_IRQ) != level) return false; delay(5); }
  return true;
}
static bool hzWaitIrq(int level, unsigned long timeoutMs) {   // wait until T_IRQ is at 'level' (debounced)
  unsigned long t0 = millis();
  while (millis() - t0 < timeoutMs) { if (digitalRead(HZ_T_IRQ) == level && hzIrqStable(level, WAKE_DEBOUNCE_MS)) return true; delay(5); }
  return false;
}
static void hzSleepNow() {
  pinMode(HZ_T_CS, OUTPUT); digitalWrite(HZ_T_CS, HIGH);
  pinMode(BL_PIN, OUTPUT); digitalWrite(BL_PIN, HZ_BL_ACTIVE_HIGH ? LOW : HIGH);   // backlight off
  hzSleepHolds(true);                                      // keep BL off and touch CS high through deep sleep
  esp_sleep_enable_ext0_wakeup((gpio_num_t)HZ_T_IRQ, 0);  // PENIRQ low = pen down
  hzSleepCount++;
  Serial.flush();
  esp_deep_sleep_start();
}
// Called first thing in setup(). Cold boots return at once; an ext0 wake needs taps 2 and 3 within 1.5 s.
static void hzWakeGate() {
  if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_EXT0) { hzSleepHolds(false); return; }
  pinMode(HZ_T_IRQ, INPUT);
  hzWaitIrq(HIGH, 1000);                                   // let go of the waking tap (tap 1)
  int taps = 0;
  unsigned long t0 = millis();
  while (millis() - t0 < WAKE_TAP_WINDOW_MS && taps < 2) {
    if (digitalRead(HZ_T_IRQ) == LOW && hzIrqStable(LOW, WAKE_DEBOUNCE_MS)) {
      taps++;                                              // a distinct press ...
      hzWaitIrq(HIGH, 800);                                // ... separated from the next one by a release
    }
    delay(5);
  }
  Serial.begin(115200);
  Serial.printf("WAKE ext0: %d extra tap(s) -> %s\n", taps, taps >= 2 ? "boot" : "back to sleep");
  if (taps >= 2) { hzSleepHolds(false); return; }         // confirmed: normal boot (setup turns the backlight on)
  hzWaitIrq(HIGH, 1000);                                   // do not re-wake on a finger that is still down
  hzSleepNow();
}
// Deep Sleep menu action.
void menuDeepSleep() {
  menuOpen = false;
  tl_menuLevel = TL_LVL_TOP;
  redrawLastScreen();                                      // menu closed, normal screen with the character
  int bx, by, ubx, uby;
  charBoxPos(bx, by, ubx, uby);                            // v19: above the bottom-left character
  drawSpeechBubble(ubx, uby, "To wake,", "tap 3 times");   // same bubble style + position as the character's own
  unsigned long t0 = millis();
  while (millis() - t0 < SLEEP_BUBBLE_MS) {               // 3 s, touches ignored (read and dropped)
    esp_task_wdt_reset();
    int x, y; (void)readTouch(x, y);
    delay(20);
  }
  // touch controller: power-down with PENIRQ enabled (PD1:PD0 = 00) so a tap pulls T_IRQ low
#if HZ_TOUCH_SHARED_BUS
  (void)tft.getTouchRawZ();                                // TFT_eSPI ends this read with control byte 0xC0 (PD = 00)
#else
  touchRead(0xD0);
#endif
  pinMode(HZ_T_IRQ, INPUT);
  hzWaitIrq(HIGH, 1000);
  if (!hzIrqStable(HIGH, 150)) {                           // T_IRQ low / floating with no finger: could never wake right
    Serial.println("SLEEP: T_IRQ not idle-high, deep sleep cancelled");
    drawSpeechBubble(ubx, uby, "Sleep off:", "no wake pin");
    unsigned long t1 = millis();
    while (millis() - t1 < 2000) { esp_task_wdt_reset(); delay(20); }
    tl_reset(&touchSM);
    redrawLastScreen();
    return;
  }
  stopSniff();
  if (sdOk) SD.end();
  ledcWrite(HZ_BL_PWM_CH, HZ_BL_ACTIVE_HIGH ? 0 : (1u << HZ_BL_PWM_BITS));   // backlight off
  ledcDetachPin(BL_PIN);
  tft.writecommand(0x28);                                  // DISPOFF
  delay(10);
  tft.writecommand(0x10);                                  // SLPIN
  delay(120);
  Serial.println("SLEEP: deep sleep, wake = tap 3 times");
  hzSleepNow();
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

// ---- v18.1 boot splash: red plasma Hellzgate logo v5, 10 s, chasing diamond dots at 360 ms/frame -------------------
// splash_red_plasma.h: SPLASH_PAL[256] native RGB565 (same values/byte order as V18_BG_PAL) + SPLASH_IDX[320*240] and
// SPLASH_DOTS[7][58*20] (the 7 frames of the v5 chat preview GIF, dot strip at (168,212)). Pixels go out exactly like
// drawBgRectTx(): native RGB565 in a line buffer, pushColors(buf, n, swap=true) -> high byte first, the same path the
// PCB background uses, so the per-board MADCTL colour order (CYD TFT_RGB, E32R32P BGR) keeps red red on both panels.
// Landscape: 1:1. Portrait (240x320): centre columns 40..279 at y 40, black bars above and below.
const unsigned long SPLASH_MS = 10000;
static void splashGeom(int& dx, int& dy, int& sx0, int& w) {
  if (tft.width() < tft.height()) { dx = 0; dy = (tft.height() - SPLASH_H) / 2; sx0 = (SPLASH_W - tft.width()) / 2; w = tft.width(); }
  else { dx = 0; dy = 0; sx0 = 0; w = SPLASH_W; }
}
static void splashDrawFull() {
  int dx, dy, sx0, w; splashGeom(dx, dy, sx0, w);
  if (dy > 0) { tft.fillRect(0, 0, tft.width(), dy, TFT_BLACK); tft.fillRect(0, dy + SPLASH_H, tft.width(), tft.height() - dy - SPLASH_H, TFT_BLACK); }
  static uint16_t lb[SPLASH_W];
  tft.startWrite();
  tft.setAddrWindow(dx, dy, w, SPLASH_H);
  for (int y = 0; y < SPLASH_H; y++) {
    const uint8_t* src = SPLASH_IDX + y * SPLASH_W + sx0;
    for (int i = 0; i < w; i++) lb[i] = pgm_read_word(&SPLASH_PAL[pgm_read_byte(&src[i])]);
    tft.pushColors(lb, (uint32_t)w, true);
  }
  tft.endWrite();
}
static void splashDrawDots(int fr) {
  int dx, dy, sx0, w; splashGeom(dx, dy, sx0, w);
  static uint16_t lb[SPLASH_DOT_W];
  const uint8_t* base = SPLASH_DOTS + fr * SPLASH_DOT_W * SPLASH_DOT_H;
  tft.startWrite();
  tft.setAddrWindow(dx + SPLASH_DOT_X - sx0, dy + SPLASH_DOT_Y, SPLASH_DOT_W, SPLASH_DOT_H);
  for (int y = 0; y < SPLASH_DOT_H; y++) {
    for (int i = 0; i < SPLASH_DOT_W; i++) lb[i] = pgm_read_word(&SPLASH_PAL[pgm_read_byte(&base[y * SPLASH_DOT_W + i])]);
    tft.pushColors(lb, (uint32_t)SPLASH_DOT_W, true);
  }
  tft.endWrite();
}
void runBootSplash() {
  splashDrawFull();
  const unsigned long t0 = millis();
  int fr = -1;
  while (millis() - t0 < SPLASH_MS) {
    esp_task_wdt_reset();
    int want = (int)(((millis() - t0) / SPLASH_DOT_MS) % SPLASH_DOT_FRAMES);
    if (want != fr) { fr = want; splashDrawDots(fr); }
    delay(10);
  }
}

// v18.1: battery icon follows the real level (3.2in ADC) -- checked every 30 s, repainted only when it changed.
void serviceBatteryIcon() {
#if HZ_BAT_ADC_PIN >= 0
  static unsigned long last = 0;
  if (millis() - last < 30000) return;
  last = millis();
  if (menuOpen || calibrating) return;
  if (batteryPct() != batteryIconPct) drawBattery();
#endif
}

void setup() {
  hzWakeGate();                // v18: after a Deep Sleep wake, boots only on taps 2 + 3 (else sleeps again)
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
  charIndex = prefs.getUChar("chr", CHAR_PUNK);              // v18: saved like the color
  if (charIndex < 0 || charIndex >= CHAR_COUNT) charIndex = CHAR_PUNK;
  colorIndex = prefs.getUChar("fg", 0);
  if (colorIndex < 0 || colorIndex >= NEON_COUNT) colorIndex = 0;
  if (!prefs.getBool("v19th", false)) {        // v19: first boot applies the saved character's default theme once
    colorIndex = V19_CHAR_THEME[charIndex];
    prefs.putUChar("fg", (uint8_t)colorIndex);
    prefs.putBool("v19th", true);
  }
  landSX = prefs.getShort("sx", SPRITE_DEFAULT_X);
  landSY = prefs.getShort("sy", SPRITE_DEFAULT_Y);
  rot = prefs.getUChar("rot", 0) & 3;   // v16: saved rotate step
  timeoutIndex = prefs.getUChar("sto", TIMEOUT_DEFAULT);       // v18.1 Screen Timeout
  if (timeoutIndex >= TL_TMO_ITEMS) timeoutIndex = TIMEOUT_DEFAULT;
  applyLayout();      // rotation, geometry, sprite position (clamped; old saves pulled on screen)
  applyColor();
  Serial.printf("Hellzgate CYD %s (%s)\n", HZ_FW_VERSION, HZ_BOARD_NAME);
  runBootSplash();    // v18.1: 10 s red plasma Hellzgate splash (saved rotation, saved brightness)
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
  lastActivityMs = millis();   // v18.1 Screen Timeout starts counting after boot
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
  serviceScreenTimeout();   // v18.1
  serviceBatteryIcon();     // v18.1
  serviceFetch();
  handleTouch();
  delay(10);
}
