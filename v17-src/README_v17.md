# v17 source (work in progress, NOT tested on hardware, no release yet)

One sketch for both screens:
- 2.8" CYD ESP32-2432S028R (ILI9341_2): `./build_v17.sh cyd28`
- 3.2" ESP32-32E E32R32P (ST7789 240x320): `./build_v17.sh e32r32p`

Per-board values (pins, backlight PWM, touch raw defaults, panel options, leprechaun position) are all in
`Hellzgate_CYD_Display_leprechaun_v17/board_config.h`. Requires esp32 Arduino core 2.0.17 and TFT_eSPI 2.5.43
(the setup header is passed with -include; the TFT_eSPI library folder is not modified).

v17 changes: two-level hamburger menu (Colors >, Refresh, Reset, Rotate, Calibrate Touch; Colors submenu with
the 7 colors + Back), screen dimmer (- NN% + in the menu header, 5 % steps, 20-100 %, saved), leprechaun default
moved left and kept clear of the hamburger, eye pulse 1400 -> 1800 ms.
