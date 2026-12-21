Hellzgate CYD v19.1 source

Status: tested on hardware by Big, December 21, 2026.

## Files
- src/Hellzgate_CYD_Display_v19_1/: the sketch Hellzgate_CYD_Display_v19_1.ino, board_config.h, touch_logic.h, User_Setup_CYD28.h (2.8" ILI9341_2),
  User_Setup_E32R32P.h (3.2" ST7789), v19_draw.h (status screen drawing), v19_bg_pal.h (dimmed, tinted background palette),
  v19_santa_sprite.h (Evil Santa Claus sprite + menu thumbnail), v19_grinch_sprite.h (Solo Evil Grinch sprite + menu thumbnail), v18_sprites.h (Punk with the raised devil-horns arm, plus the other characters),
  and the unchanged assets leprechaun_sprite.h, splash_red_plasma.h, v18_bg.h.
- build_v19_1.sh: builds both boards with arduino-cli (esp32:esp32 2.0.17, TFT_eSPI 2.5.43) and writes merged 0x0 images to bins/. No zip is made.
  It expects the SPIFFS image at /workspace/cyd-react/spiffs.bin (override with SPIFFS=...).
- hosttest/: host render test that compiles the firmware's v19_draw.h against a fake TFT.
- SHA256SUMS_v19_1.txt: hashes of the two merged images.
- RELEASE_NOTES_v19_1.md: release notes.

## Bins (flash at 0x0, 4 MB, DIO)
- 2.8" CYD: Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin (4,128,768 bytes)
  sha256 7db13598e58ef2a7cad6514538056dd0836d64e160282712bd81fa52b218e152
- 3.2" ESP32-E: Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin (4,128,768 bytes)
  sha256 831ba400f3a10eb025edf08012d37cdde3e6cfdfdf3c1727130278f5f4da5dc0

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 <bin file>
```
