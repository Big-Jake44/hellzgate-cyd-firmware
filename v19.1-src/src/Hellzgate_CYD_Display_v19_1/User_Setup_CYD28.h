// (kept unchanged from /workspace/cyd-c5-display-research/deliver/User_Setup_ILI9341_2.h, plus the -include guard)
// TFT_eSPI setup for the original 2.8" CYD ESP32-2432S028R. Use with  -DHZ_BOARD_CYD28=1 -DUSER_SETUP_LOADED=1 -include <this file>
#ifndef USER_SETUP_LOADED
#define USER_SETUP_LOADED 1
#endif
// TFT_eSPI User_Setup.h for ESP32-2432S028R "CYD" 2USB variant (ILI9341_2, 240x320)
// Replace Documents\Arduino\libraries\TFT_eSPI\User_Setup.h with this file.
#define USER_SETUP_ID 3000
#define ILI9341_2_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1
#define TFT_BL   21
// v18-rgb-bg 2026-12-11: colour-order flip. Was: no TFT_RGB_ORDER (TFT_eSPI default = BGR, MADCTL bit 0x08 set).
// TFT_eSPI 2.5.43 ILI9341_Rotation.h writes TFT_MAD_COLOR_ORDER (ILI9341_2_DRIVER has no separate rotation file) -> now 0x08 clear.
#define TFT_RGB_ORDER TFT_RGB
#define TFT_BACKLIGHT_ON HIGH
#define LOAD_GLCD
#define LOAD_FONT2
// #define LOAD_FONT4   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT6   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT7   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
// #define LOAD_FONT8   // v18.1: unused (sketch uses fonts 1 and 2 only), dropped to keep app-partition headroom
#define LOAD_GFXFF
#define SMOOTH_FONT
#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000
