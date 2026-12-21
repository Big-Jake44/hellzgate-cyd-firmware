// board_config.h -- compile-time board switch for the Hellzgate display firmware.
// v17: ALL per-board values live here (pins, panel options, touch raw defaults, backlight PWM, UI placement).
//      Both panels are 240x320 (landscape 320x240), so the menu, dimmer boxes, Colors submenu and leprechaun
//      positions are the same numbers on both boards; they are still defined per board below so a future
//      panel with another size only needs a new branch here.
//   default (nothing defined)  -> HZ_BOARD_ESP32E_3P2 : LCDwiki/Hosyond 3.2" ESP32-32E (E32R32P), ST7789, shared-bus touch
//   -DHZ_BOARD_CYD28=1          -> original 2.8" CYD ESP32-2432S028R (ILI9341_2, bit-banged XPT2046 on its own pins)
// The matching TFT_eSPI setup is User_Setup_E32R32P.h / User_Setup_CYD28.h (passed with -include, see build_esp32e.sh).
#ifndef HZ_BOARD_CONFIG_H
#define HZ_BOARD_CONFIG_H

#if defined(HZ_BOARD_CYD28) && defined(HZ_BOARD_ESP32E_3P2)
#error "define only one of HZ_BOARD_CYD28 / HZ_BOARD_ESP32E_3P2"
#endif
#if !defined(HZ_BOARD_CYD28) && !defined(HZ_BOARD_ESP32E_3P2)
#define HZ_BOARD_ESP32E_3P2 1
#endif

#if defined(HZ_BOARD_CYD28)
  // ---- 2.8" CYD ESP32-2432S028R (unchanged from v16.1) -------------------------------------------
  #define HZ_BOARD_NAME            "CYD 2.8 ESP32-2432S028R"
  #define BL_PIN                   21
  #define HZ_TOUCH_SHARED_BUS      0      // XPT2046 on its own pins, bit-banged
  #define HZ_T_CLK                 25
  #define HZ_T_MOSI                32
  #define HZ_T_MISO                39
  #define HZ_T_CS                  33
  #define HZ_T_IRQ                 36
  #define HZ_SD_SCK                18
  #define HZ_SD_MISO               19
  #define HZ_SD_MOSI               23
  #define HZ_SD_CS                 5
  #define HZ_PANEL_RUNTIME_OPTS    0      // colour order / inversion are fixed at build time
  #define HZ_DEF_INVERT            0
  #define HZ_DEF_BGR               0
  #define HZ_AUTOCAL_FIRST_BOOT    0
  #define HZ_HAS_BOOT_CHECK        0
  #define HZ_PARK_UNUSED_PINS      0
  #define HZ_BL_PWM_FREQ           5000   // CYD backlight: IO21 drives the LED transistor; LEDC PWM is the usual CYD dimming method
  #define HZ_BOARD_SHORT           "2.8in ILI9341"   // v18.1: System menu. No battery-sense pin on this board (IO34 = LDR) -> battery N/A
#else
  // ---- LCDwiki / Hosyond 3.2" ESP32-32E "E32R32P" ------------------------------------------------
  #define HZ_BOARD_NAME            "ESP32-32E 3.2 E32R32P"
  #define BL_PIN                   27     // LCD_BL, high = on (BSS138); the CYD uses 21
  #define HZ_TOUCH_SHARED_BUS      1      // XPT2046 shares MOSI13/MISO12/SCLK14 with the LCD -> TFT_eSPI touch API
  #define HZ_T_CLK                 14     // (shared, informational only)
  #define HZ_T_MOSI                13
  #define HZ_T_MISO                12
  #define HZ_T_CS                  33     // same pin as the CYD
  #define HZ_T_IRQ                 36     // same pin as the CYD (not used as pen-down on this board)
  #define HZ_SD_SCK                18     // identical to the CYD
  #define HZ_SD_MISO               19
  #define HZ_SD_MOSI               23
  #define HZ_SD_CS                 5
  #define HZ_PANEL_RUNTIME_OPTS    1      // invert + BGR can be flipped with the BOOT key (stored in NVS)
  #define HZ_DEF_INVERT            1      // 2026-12-09: Big's real-board test: inversion OFF gave reversed colours -> ON (vendor init sends INVON)
  #define HZ_DEF_BGR               1      // v18-rgb-bg 2026-12-11: flipped to BGR (was 0/RGB since 2026-12-09); must match TFT_RGB_ORDER TFT_BGR in User_Setup_E32R32P.h
  #define HZ_AUTOCAL_FIRST_BOOT    1      // raw touch->screen mapping of this panel is unknown: calibrate on first boot
  #define HZ_HAS_BOOT_CHECK        1      // hold BOOT (IO0) 3 s while running -> "display check" screen
  #define HZ_PARK_UNUSED_PINS      1      // RGB LED off (IO22/16/17 high), audio amplifier off (IO4 high)
  #define HZ_BOOT_PIN              0
  #define HZ_LED_R                 22
  #define HZ_LED_G                 16
  #define HZ_LED_B                 17
  #define HZ_AMP_EN_N              4
  #define HZ_BL_PWM_FREQ           5000   // E32R32P backlight: IO27 -> BSS138 low-side switch (PWM-capable; frequency not specified by vendor)
  #define HZ_BOARD_SHORT           "3.2in ST7789"    // v18.1: System menu
  #define HZ_BAT_ADC_PIN           34     // v18.1: BAT_ADC = IO34 (LCDwiki E32R32P demo doc pin table), R2/R3 1:2 divider (user manual 3.15)
#endif

// ---- v17: values shared by both boards unless a branch above overrides them ----------------------
#ifndef HZ_SCREEN_W
#define HZ_SCREEN_W              320    // landscape width  (both panels are 240x320 native)
#define HZ_SCREEN_H              240    // landscape height
#endif
#ifndef HZ_BL_PWM_CH
#define HZ_BL_PWM_CH             7      // LEDC channel for the backlight (nothing else in the sketch uses LEDC)
#endif
#ifndef HZ_BL_PWM_FREQ
#define HZ_BL_PWM_FREQ           5000   // Hz
#endif
#ifndef HZ_BL_PWM_BITS
#define HZ_BL_PWM_BITS           10     // duty 0..1023
#endif
#ifndef HZ_BL_ACTIVE_HIGH
#define HZ_BL_ACTIVE_HIGH        1      // both boards: HIGH = backlight on
#endif
#define HZ_BL_MIN_PCT            20     // dimmer limits (Big, Dec 9 2026)
#define HZ_BL_MAX_PCT            100
#define HZ_BL_STEP_PCT           5
// Leprechaun (landscape). v17: default moved left from x=198 so the 120 px sprite ends at x=259, clear of the
// 56x40 hamburger hit zone (x>=264, y>=200). clampSpritePos() also keeps a dragged sprite out of that zone.
#ifndef HZ_SPRITE_DEFAULT_X
#define HZ_SPRITE_DEFAULT_X      140
#define HZ_SPRITE_DEFAULT_Y      99
#endif
#define HZ_HAM_CLEAR_GAP         4      // px kept between the sprite and the hamburger hit zone
// Raw XPT2046 range used only when no calibration is saved (tl_mapRawDefault). CYD values are measured (v14);
// the E32R32P has no published range, so it uses the same numbers and runs the calibration wizard on first boot.
#ifndef HZ_TOUCH_RAW_X0
#define HZ_TOUCH_RAW_X0          200
#define HZ_TOUCH_RAW_X1          3700
#define HZ_TOUCH_RAW_Y0          240
#define HZ_TOUCH_RAW_Y1          3800
#endif

#endif
