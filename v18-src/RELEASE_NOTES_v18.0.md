Hellzgate CYD Firmware v18.0 (subtle-dim background, hardware-test build)

**This is a hardware-test build. Nothing has been flashed to a device yet.** Your v16.1 and v17.0 bins and releases are unchanged, so you can flash back if needed.

## What's in v18 (from v17.0)
- **Four characters (Character menu):** Punk (default), The Leprechaun (the original v17 sprite, unchanged), Evil Leprechaun, and Night Raven. The Night Raven label is confirmed in the menu, the firmware and the renders, with zero "Night Crow" anywhere.
- **Hell's Gate circuit-board background, subtle-dim:** palette `255*(c/255)^0.90*0.60` (gamma 0.90 x 0.60). Mean luminance 9.3 / 255 and max 84.8 / 255, down from 17.5 / 148.1 in the previous dim build. The pure black void is preserved at 69.9%, so the colored numbers, menu text and hotspot data pop; the HELLZGATE C5 wordmark and traces stay faintly visible.
- **Deep Sleep intact:** menu item, "To wake, tap 3 times" bubble, backlight off, triple-tap wake.
- **Color order verified in the compiled bins:** 2.8" ILI9341 uses TFT_RGB (MADCTL 0x40/0x80/0xA0, 0x08 clear); 3.2" ST7789 uses TFT_BGR (MADCTL 0x08/0x68/0xC8, 0x08 set).
- Hamburger menu: Colors >, Refresh, Reset, Rotate, Calibrate Touch, Deep Sleep, Character >; battery icon; screen dimmer.

## Which bin goes on which board
Flash the merged image at offset **0x0** (4 MB flash, DIO, chip ESP32). No zip is shipped: each board has its own individual bin.
- 2.8" CYD (ESP32-2432S028R, ILI9341): Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin (4,128,768 bytes)
  SHA-256 56de0bffbd39ceca7460add3e0a1e83de600dc991367e13377f80ae38d2ffad2
- 3.2" ESP32-E (ST7789, 240x320, resistive touch): Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin (4,128,768 bytes)
  SHA-256 d86d860fc6996cc0a7646746f706f1323bf29bf0cc65d37387d097357c3786c9

## Renders (decoded from the compiled-in assets, not photos)
- render_v18_menu_characters.png: hamburger menu + Character select with all four characters
- render_v18_rgb_bg_subtle_2p8_ILI9341.png: 2.8" hotspot data screen, all four characters on the subtle-dim PCB
- render_v18_rgb_bg_subtle_3p2_ST7789.png: 3.2" hotspot data screen, all four characters on the subtle-dim PCB

## Flashing
Same as v16.1/v17.0: merged image at offset 0x0. See v18-src/FLASHING_GUIDE_v18.txt. If a flash is interrupted, use 115200 baud and hold BOOT while starting.
