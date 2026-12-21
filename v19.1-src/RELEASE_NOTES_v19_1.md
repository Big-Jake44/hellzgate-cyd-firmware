Hellzgate CYD Firmware v19.1

**Earlier v19.1 was tested on hardware by Big (December 21, 2026).** This updated v19.1 (Solo Evil Grinch + shaded Evil Santa HZ) has not been tested on hardware yet. Earlier bins and releases are unchanged, so you can flash back if needed.

## What's new in v19.1 (from v19)
- **New 5th character: Evil Santa Claus**, selectable in the Character menu. Red Santa hat with a bold, angled HellzGate-style HZ, and evil glowing eyes. Picking him applies and saves Neon Blue; the Colors menu still overrides it afterwards.
- **Hat HZ and eyes follow the theme color** in Neon Green, Neon Orange, Neon Pink, Neon Purple and Neon Blue, with the HZ shaded in 3 tones of the theme color. **In HZ Red and White, the hat HZ is a 3-tone dulled whitish-gray matched to his collar fur**; in HZ Red his eyes stay glowing HZ Red.
- **New 6th character: Solo Evil Grinch**, selectable in the Character menu (now 6 characters). Menacing dark-green shaggy Grinch bust with a razor-sharp grin and a tattered dark-red Santa coat with fur collar. Picking him applies and saves Neon Green; his glowing eyes follow all 7 theme colors.
- This v19.1 release replaces the earlier v19.1 bins (same filenames).
- **Punk throws the devil horns:** his left arm (viewer's right) is raised high in his studded leather sleeve, ending in a shaded skeletal hand giving the rock-and-roll devil-horns sign with the thumb tucked. Punk's body is scaled to 85% so the arm and hand are in proportion, and the raised arm joins his jacket solidly at the shoulder, armpit and triceps. His mohawk and eyes still follow all 7 themes.
- **Landscape footer stacked:** NODES UP 9/9 sits above SOURCE /api/status, both right-aligned under the node table like portrait. The landscape mood label moved below the stacked SOURCE line.
- Version string is v19.1.

## Which bin goes on which board
Flash the merged image at offset **0x0** (4 MB flash, DIO, chip ESP32). No zip is shipped: each board has its own individual bin.
- 2.8" CYD (ESP32-2432S028R, ILI9341_2): Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin (4,128,768 bytes)
  SHA-256 7db13598e58ef2a7cad6514538056dd0836d64e160282712bd81fa52b218e152
- 3.2" ESP32-E (ST7789, 240x320, resistive touch): Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin (4,128,768 bytes)
  SHA-256 831ba400f3a10eb025edf08012d37cdde3e6cfdfdf3c1727130278f5f4da5dc0

## Flashing
On Windows, from the folder with the bin:
```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 <bin file>
```
Replace COM5 with your port. If a flash is interrupted, use 115200 baud and hold BOOT while starting.
Or run Flash_Hellzgate_CYD_v19_1.ps1 from the folder with the bin(s).

## Renders (produced by the firmware's drawing code in the host render test, not photos)
- photos/v19_1_evil_santa_portrait_red_native.png: portrait, Evil Santa, HZ Red (3-tone shaded collar-gray HZ, red eyes)
- photos/v19_1_evil_santa_landscape_red_native.png: landscape, Evil Santa, HZ Red
- photos/v19_1_evil_santa_hat_face_closeup_x6.png: Evil Santa hat and face in all 7 themes
- photos/v19_1_evil_santa_hzred_closeup_x8.png: Evil Santa HZ Red close-up, 8x
- photos/v19_1_evil_grinch_portrait_green_native.png: portrait, Solo Evil Grinch, Neon Green
- photos/v19_1_evil_grinch_landscape_green_native.png: landscape, Solo Evil Grinch, Neon Green
- photos/v19_1_evil_grinch_themes_closeup_x6.png: Solo Evil Grinch glowing eyes in all 7 themes
- photos/v19_1_punk_devil_horns_portrait_pink_native.png: portrait, Punk devil horns, Neon Pink
- photos/v19_1_punk_devil_horns_landscape_pink_native.png: landscape, Punk devil horns, Neon Pink
- photos/v19_1_punk_devil_horns_single_x8.png: Punk devil horns close-up, 8x

## Known issues (carried over, not fixed in v19.1)
- The brief "not connected" flash every few seconds.
- The brief garbled full-screen glyph flash while connected.

Source and notes: [v19.1-src/](https://github.com/Big-Jake44/hellzgate-cyd-firmware/tree/main/v19.1-src)
