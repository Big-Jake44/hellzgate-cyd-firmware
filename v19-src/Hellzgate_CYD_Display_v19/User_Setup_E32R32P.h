// TFT_eSPI setup for the LCDwiki / Hosyond "3.2inch ESP32-32E Display" (E32R32P, resistive touch)
// 240x320 ST7789P3 IPS, XPT2046 on the SAME SPI bus (13/12/14), touch CS 33, IRQ 36 (unused).
// Sources: LCDwiki board page + User Manual + ESP32-32E Demo Instructions (pin tables), ST7789P3_Init.txt;
//          colour order / inversion measured on real hardware by github.com/iamankushpandit/Gume (docs/boards/E32R32P.md).
// Two ways to use this file (both build the same code):
//   a) the build in this folder passes it with  -DUSER_SETUP_LOADED=1 -include <this file>  (the TFT_eSPI library is not touched)
//   b) or copy it over Arduino/libraries/TFT_eSPI/User_Setup.h.
#ifndef USER_SETUP_LOADED
#define USER_SETUP_LOADED 1
#endif
#define USER_SETUP_ID 3200

#define ST7789_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320
// No CGRAM_OFFSET: a 240x320 ST7789 panel uses the whole 240x320 GRAM (offsets are only for 135x240, 240x280, 170x320 ...).

// Colour order: BGR (v18-rgb-bg 2026-12-11 flip; was TFT_RGB since 2026-12-09 -> MADCTL bit 3 now SET).
#define TFT_RGB_ORDER TFT_BGR
// Inversion: ON. 2026-12-09: Big tested the real board with inversion off and the colours were reversed -> inversion ON, matching the
// vendor init (ST7789P3_Init.txt sends INVON 0x21). TFT_eSPI's ST7789 init sends INVON; the sketch re-applies the option right after
// tft.init() (see hzApplyPanelOptions() in the .ino). A runtime BOOT-key "display check" can flip both.

#define TFT_MISO 12   // shared by the LCD and the XPT2046 (and the HSPI-routed bus pins 12/13/14/15)
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15   // LCD chip select, active low
#define TFT_DC    2   // high = data, low = command
#define TFT_RST  -1   // LCD reset is tied to the ESP32 EN pin
#define TFT_BL   27   // backlight (BSS138 low side switch): HIGH = on
#define TFT_BACKLIGHT_ON HIGH

#define TOUCH_CS 33   // XPT2046 chip select (shared bus); T_IRQ is IO36 (input only, no pull-up on the board: not used)

#define LOAD_GLCD
#define LOAD_FONT2
// #define LOAD_FONT4   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT6   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT7   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT8   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
#define LOAD_GFXFF
#define SMOOTH_FONT

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000   // pixel read-back is not used by the firmware
#define SPI_TOUCH_FREQUENCY  2500000
