Hellzgate CYD Firmware v19

**Tested on hardware by Big (December 16, 2026): "V19 turned out as planned."** Earlier bins and releases are unchanged, so you can flash back if needed.

## What's new in v19 (from v18.1)
- **Speech bubble removed** for every character (Punk, Original Leprechaun, Evil Leprechaun, Night Raven). The Deep Sleep "To wake, tap 3 times" notice still uses the bubble box.
- **Bold title:** the "HELLZGATE C5" title at the top left is bold.
- **Dimmed background:** the same Hell's Gate circuit-board background, same colors, at 0.55 brightness with a subtle per-theme tint. The info text keeps its brightness.
- **Text outline:** a slight 1 px black outline around the lettering.
- **Per-character themes:** Punk Neon Pink, Original Leprechaun Neon Green, Evil Leprechaun HZ Red, Night Raven Neon Purple. Picking a character applies and saves its theme; the Colors menu still overrides it afterwards.
- **Silver ALL CAPS labels, theme-colored values:** labels are silver, all caps and spelled out in full (ERR becomes ERROR; AP stays AP). Values stay in the theme color. New labels: MODE, RUNTIME, ROWS, SATELLITES (label first), TOTAL SEEN.
- **REC always Neon Green** regardless of theme. STOP and the other values follow the theme.
- **RUN row:** one line in landscape; in portrait it splits into "RUN <name> REC/STOP" and "RUNTIME <time> ROWS <count>".
- **Full node table on the right:** ID / STATE / RECORDS / LOST, up to 9 rows, with NODES UP and SOURCE under it.
- **Character bottom-left at native 1:1** in both orientations. The leprechaun is pinned there too (no drag in v19).
- **Both orientations:** all changes work in portrait and landscape.

## Which bin goes on which board
Flash the merged image at offset **0x0** (4 MB flash, DIO, chip ESP32). No zip is shipped: each board has its own individual bin.
- 2.8" CYD (ESP32-2432S028R, ILI9341): Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin (4,128,768 bytes)
  SHA-256 40080b71a5aedcbbece37787b93d736718b1802cfd684abd28ac41ca6fdabb76
- 3.2" ESP32-E (ST7789, 240x320, resistive touch): Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin (4,128,768 bytes)
  SHA-256 c2df5220569d7214215d19e5bac547bef5754aac6dfc04101ff5328879d1bee9

## Flashing
On Windows, from the folder with the bin:
```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 <bin file>
```
Replace COM5 with your port. If a flash is interrupted, use 115200 baud and hold BOOT while starting.

## Renders (produced by the firmware's drawing code in the host render test, not photos)
- photos/render_v19_punk_landscape_neon_pink_x3.png: landscape, Punk, Neon Pink
- photos/render_v19_original_leprechaun_landscape_neon_green_x3.png: landscape, Original Leprechaun, Neon Green
- photos/render_v19_evil_leprechaun_portrait_hz_red_x3.png: portrait, Evil Leprechaun, HZ Red
- photos/render_v19_night_raven_portrait_neon_purple_x3.png: portrait, Night Raven, Neon Purple

## Known issues (carried over, not fixed in v19)
- The brief "not connected" flash every few seconds.
- The brief garbled full-screen glyph flash while connected.

Source and notes: [v19-src/](https://github.com/Big-Jake44/hellzgate-cyd-firmware/tree/main/v19-src)
