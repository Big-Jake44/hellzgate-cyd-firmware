# Hellzgate CYD v19 source

Status: tested on hardware by Big, December 16, 2026.

## Files
- Hellzgate_CYD_Display_v19/: the sketch Hellzgate_CYD_Display_v19.ino, board_config.h, touch_logic.h, User_Setup_CYD28.h (2.8" ILI9341),
  User_Setup_E32R32P.h (3.2" ST7789), v19_draw.h (status screen drawing), v19_bg_pal.h (dimmed, tinted background palette),
  and the v18.1 assets unchanged (leprechaun_sprite.h, splash_red_plasma.h, v18_bg.h, v18_sprites.h).
- build_v19.sh: builds both boards with arduino-cli (esp32:esp32 2.0.17, TFT_eSPI 2.5.43) and writes merged 0x0 images. No zip is made.
- tools/: apply_v19_edits.py and stage2.py (the scripted edits on top of v18.1), gen_v19_bg_pal.py (generates v19_bg_pal.h).
- hosttest/: host render test that compiles the firmware's v19_draw.h against a fake TFT and compares with the v10 mockup renders.
- SHA256SUMS_v19.txt: hashes of the two merged images.
- RELEASE_NOTES_v19.md: release notes.
- V19_NOTES.md, V19_BUILD_NOTES.md: design and build notes. They were written before the hardware test, so they still say "not tested on hardware".

## Bins (flash at 0x0, 4 MB, DIO)
- 2.8" CYD: Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin
  sha256 40080b71a5aedcbbece37787b93d736718b1802cfd684abd28ac41ca6fdabb76
- 3.2" ESP32-E: Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin
  sha256 c2df5220569d7214215d19e5bac547bef5754aac6dfc04101ff5328879d1bee9

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 <bin file>
```
