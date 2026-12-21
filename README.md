# Hellzgate CYD Display Firmware v19.1

<img src="photos/v19_1_evil_santa_portrait_red_native.png" alt="v19.1 portrait, Evil Santa Claus, HZ Red theme: 3-tone shaded dulled collar-gray HZ on the hat, red glowing eyes (render from the firmware drawing code, not a hardware photo)" width="240">
<img src="photos/v19_1_evil_santa_landscape_red_native.png" alt="v19.1 landscape, Evil Santa Claus, HZ Red theme, with NODES UP stacked above SOURCE (render from the firmware drawing code, not a hardware photo)" width="320">
<img src="photos/v19_1_punk_devil_horns_portrait_pink_native.png" alt="v19.1 portrait, Punk with raised skeletal devil-horns left arm, Neon Pink theme (render from the firmware drawing code, not a hardware photo)" width="240">
<img src="photos/v19_1_punk_devil_horns_landscape_pink_native.png" alt="v19.1 landscape, Punk with raised skeletal devil-horns left arm, Neon Pink theme (render from the firmware drawing code, not a hardware photo)" width="320">

<img src="photos/v19_1_evil_santa_hat_face_closeup_x6.png" alt="v19.1 Evil Santa hat and face close-up in all 7 themes; in HZ Red and White the HZ is a 3-tone dulled collar-gray (6x render)" width="900">

<img src="photos/v19_1_evil_grinch_portrait_green_native.png" alt="v19.1 portrait, Solo Evil Grinch, Neon Green theme (render from the firmware drawing code, not a hardware photo)" width="240">
<img src="photos/v19_1_evil_grinch_landscape_green_native.png" alt="v19.1 landscape, Solo Evil Grinch, Neon Green theme (render from the firmware drawing code, not a hardware photo)" width="320">
<img src="photos/v19_1_evil_santa_hzred_closeup_x8.png" alt="v19.1 Evil Santa close-up, HZ Red, 8x: 3-tone shaded HZ in the dulled whitish-gray of his collar fur, red glowing eyes (render)" width="460">

<img src="photos/v19_1_evil_grinch_themes_closeup_x6.png" alt="v19.1 Solo Evil Grinch close-up in all 7 themes: glowing eyes follow the theme color (6x render)" width="900">

<img src="photos/v19_1_punk_devil_horns_single_x8.png" alt="v19.1 Punk close-up, Neon Pink, 8x: raised left arm with skeletal devil-horns hand, joined to the jacket shoulder and triceps (render)" width="460">

*The v19.1 images are renders produced by the firmware's own drawing code (host render test), not hardware photos.*

**Latest version: v19.1** (December 21, 2026), updated with Solo Evil Grinch and the shaded Evil Santa HZ. Big tested the earlier v19.1 on hardware; this update has not been tested on hardware yet. Release: [Hellzgate CYD Firmware v19.1](https://github.com/Big-Jake44/hellzgate-cyd-firmware/releases/tag/v19.1). Source, build script and checksums: [v19.1-src/](v19.1-src/).

## Changes in v19.1

v19.1 builds on v19. One sketch builds both the 2.8" CYD (ILI9341_2) and the 3.2" ESP32-E (ST7789).

- **New 5th character: Evil Santa Claus.** Pick him in the Character menu. He has a red Santa hat with a bold, angled HellzGate-style `HZ`, and evil glowing eyes.
- **Evil Santa's theme:** picking him applies and saves Neon Blue. The Colors menu still overrides it afterwards.
- **Hat `HZ` and eyes follow the theme color** in Neon Green, Neon Orange, Neon Pink, Neon Purple and Neon Blue, with the `HZ` shaded in 3 tones of the theme color.
- **In HZ Red and White, the hat `HZ` is a 3-tone dulled whitish-gray** matched to his collar fur (highlight, mid-tone and shadow), so it looks like the fur instead of bright white. In HZ Red his eyes stay glowing HZ Red.
- **New 6th character: Solo Evil Grinch.** Pick him in the Character menu. He is a menacing dark-green shaggy Grinch bust with a razor-sharp grin and a tattered dark-red Santa coat with a fur collar. Picking him applies and saves Neon Green; the Colors menu still overrides it afterwards. His glowing eyes follow all 7 theme colors.
- **Character menu:** now lists 6 characters (6 rows of 31 px in a popup 1 px taller), each with its 30x30 thumbnail.
- **Punk throws the devil horns:** Punk's left arm (on the viewer's right) is raised high in his studded leather sleeve, with a shaded skeletal hand giving the rock-and-roll devil-horns sign (index and pinky up, thumb tucked across the curled fingers). Punk's body is scaled to 85% so the arm and hand are in proportion, and the raised arm joins his jacket solidly at the shoulder, armpit and triceps. His mohawk and eyes still follow all 7 themes.
- **Landscape footer stacked:** in landscape, `NODES UP 9/9` now sits above `SOURCE /api/status`, both right-aligned under the node table like portrait. This leaves room beside the character for Punk's raised arm. The landscape mood label moved down below the stacked `SOURCE` line.
- The version string is `v19.1`.

| Board | Bin | Size | SHA-256 |
|---|---|---|---|
| 2.8" CYD ESP32-2432S028R (ILI9341_2) | Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin | 4,128,768 bytes | 7db13598e58ef2a7cad6514538056dd0836d64e160282712bd81fa52b218e152 |
| 3.2" ESP32-E E32R32P (ST7789) | Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin | 4,128,768 bytes | 831ba400f3a10eb025edf08012d37cdde3e6cfdfdf3c1727130278f5f4da5dc0 |

Each bin is 4,128,768 bytes and is a single merged image (bootloader, partition table, app and SPIFFS). Flash it at offset **0x0** on a **4 MB** flash. The bins are attached individually to the [v19.1 release](https://github.com/Big-Jake44/hellzgate-cyd-firmware/releases/tag/v19.1); no zip is shipped.

**Flash v19.1** (on Windows use `py -m esptool`; replace `COM5` with your port):

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin
```

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin
```

Or put [Flash_Hellzgate_CYD_v19_1.ps1](Flash_Hellzgate_CYD_v19_1.ps1) in the same folder as the v19.1 bin(s) and run it in PowerShell. It picks the board (or asks if both bins are there) and flashes at 0x0, auto-detecting the COM port:

```
powershell -ExecutionPolicy Bypass -File .\Flash_Hellzgate_CYD_v19_1.ps1
```

Check a download with `Get-FileHash -Algorithm SHA256 <bin file>` and compare it with the table above or [v19.1-src/SHA256SUMS_v19_1.txt](v19.1-src/SHA256SUMS_v19_1.txt).

Known issues carried over (not fixed in v19.1): the brief "not connected" flash every few seconds, and the brief garbled full-screen glyph flash while connected.

---

## v19


<img src="photos/render_v19_punk_landscape_neon_pink_x3.png" alt="v19 landscape, Punk, Neon Pink theme (render from the firmware drawing code, not a hardware photo)" width="400">
<img src="photos/render_v19_original_leprechaun_landscape_neon_green_x3.png" alt="v19 landscape, Original Leprechaun, Neon Green theme (render from the firmware drawing code, not a hardware photo)" width="400">
<img src="photos/render_v19_evil_leprechaun_portrait_hz_red_x3.png" alt="v19 portrait, Evil Leprechaun, HZ Red theme (render from the firmware drawing code, not a hardware photo)" width="300">
<img src="photos/render_v19_night_raven_portrait_neon_purple_x3.png" alt="v19 portrait, Night Raven, Neon Purple theme (render from the firmware drawing code, not a hardware photo)" width="300">

*The four v19 images are renders produced by the firmware's own drawing code (host render test), not hardware photos. They are enlarged 3x.*

**v19** (December 16, 2026). Tested on hardware by Big. Release: [Hellzgate CYD Firmware v19](https://github.com/Big-Jake44/hellzgate-cyd-firmware/releases/tag/v19.0). Source, build script and notes: [v19-src/](v19-src/).

## Changes in v19

v19 builds on v18.1. One sketch builds both the 2.8" CYD (ILI9341_2) and the 3.2" ESP32-E (ST7789).

- **Speech bubble removed** for every character (Punk, Original Leprechaun, Evil Leprechaun, Night Raven). The Deep Sleep "To wake, tap 3 times" notice still uses the bubble box.
- **Bold title:** the "HELLZGATE C5" title at the top left is bold.
- **Dimmed background:** the same Hell's Gate circuit-board background, same colors, at 0.55 brightness with a subtle per-theme tint, so the text is easier to read. The info text keeps its brightness.
- **Text outline:** a slight 1 px black outline around the lettering so it stands out against the background.
- **Per-character themes:** picking a character applies and saves its theme: Punk Neon Pink, Original Leprechaun Neon Green, Evil Leprechaun HZ Red, Night Raven Neon Purple. The Colors menu still overrides it afterwards, and that choice is saved.
- **Silver ALL CAPS labels, theme-colored values:** the info row labels are silver, all caps and spelled out in full (ERR becomes ERROR; AP stays AP). Values stay in the theme color. New labels: MODE on the scan mode, RUNTIME before the session time, ROWS before the row count, SATELLITES before the number, and TOTAL SEEN.
- **REC always Neon Green** (RGB 0x39, 0xFF, 0x14) regardless of theme. STOP and the other values follow the theme.
- **RUN row:** one line in landscape. In portrait it splits into "RUN <name> REC/STOP" and "RUNTIME <time> ROWS <count>".
- **Full node table on the right:** ID / STATE / RECORDS / LOST, up to 9 rows, with NODES UP and SOURCE under it.
- **Character bottom-left at native 1:1** in both orientations (portrait is no longer 2/3 scale). The leprechaun is pinned there too, so it can no longer be dragged.
- **Both orientations:** all v19 screen changes work in portrait and landscape.
- Status screen drawing moved into `v19_draw.h`. Each changed line is recomposed in one pass (background, character, outline, text), so there is no clear and no flash on updates.

| Board | Bin | SHA-256 |
|---|---|---|
| 2.8" CYD ESP32-2432S028R (ILI9341) | Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin | 40080b71a5aedcbbece37787b93d736718b1802cfd684abd28ac41ca6fdabb76 |
| 3.2" ESP32-E E32R32P (ST7789) | Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin | c2df5220569d7214215d19e5bac547bef5754aac6dfc04101ff5328879d1bee9 |

Each bin is 4,128,768 bytes and is a single merged image (bootloader, partition table, app and SPIFFS). Flash it at offset **0x0** on a **4 MB** flash. The bins are attached individually to the [v19 release](https://github.com/Big-Jake44/hellzgate-cyd-firmware/releases/tag/v19.0); no zip is shipped.

**Flash v19** (on Windows use `py -m esptool`; replace `COM5` with your port):

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin
```

```
py -m esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_merged_0x0.bin
```

Known issues carried over (not fixed in v19): the brief "not connected" flash every few seconds, and the brief garbled full-screen glyph flash while connected.

---

## Earlier versions


<img src="photos/v16_master_mockup.png" alt="v16 main screen (v16 white-text mockup), HZ Red and default themes (rendered mockup, not a hardware photo)" width="400">
<img src="photos/v16_rotate_cycle.png" alt="v16 Rotate cycle: landscape, portrait, landscape flipped, portrait flipped (rendered mockup, not a hardware photo)" width="400">
<img src="photos/hellzgate_cyd_neon_green.jpg" alt="Hellzgate CYD on hardware, green theme (v15 and earlier)" width="400">

*The two v16 images are rendered mockups, not hardware photos. The green photo shows an earlier version on real hardware. The v16 mockups show the v16 white text; in v16.1 the text takes the color you pick in the menu.*

ESP32 firmware for the Hellzgate CYD display, built for the Cheap Yellow Display **ESP32-2432S028R (2USB variant)**, a 320x240 TFT with XPT2046 resistive touch.

> Display driver: this build is compiled with the TFT_eSPI **ILI9341_2** driver, with inversion off. That is the driver this display build uses on this board.

## Features

- Joins the Hellzgate Wi-Fi access point (`hellzgate`) as a station and shows the status from the AP (nodes 1-9).
- Animated leprechaun sprite: 120x120, 13 expressions, with the **HZ logo** on his hat and **pulsing eyes**. In landscape he can be dragged, and his position is saved.
- Text and lines on every screen use the color you pick in the menu (white is one of the options). HZ Red also themes the leprechaun's HZ logo and eyes.
- Hamburger menu with the color options, **Rotate** and **Calibrate Touch**. The menu stays open until you tap the **X** in its upper-right corner.
- **Rotate:** turns the screen 90° clockwise per tap, through all four orientations. The choice is saved.
- Calibrate Touch: a four-corner calibration saved to NVS and to the SD card (`/cyd_touch_cal.txt`).
- Evil-twin detection alerts flash for 15 seconds at most, then rest 5 minutes between flashes while the condition persists. Flock-only alerts rest 2.5 minutes. The cycle resets when the condition clears.
- MAC/OUI device logging to the SD card.

## Changes in v18 (hardware-test build, not tested on hardware yet)

Source, build script and notes: [v18-src/](v18-src/) (see [v18-src/README_v18.md](v18-src/README_v18.md)). One sketch builds both the 2.8" CYD (ILI9341_2) and the 3.2" ESP32-E (ST7789). Flash the merged image for your board at **0x0**.

- **New hamburger menu:** right-side panel with the dimmer "-  NN%  +" and the X in its header. Top level: Colors >, Refresh, Reset, Rotate, Calibrate Touch, Deep Sleep, Character >.
- **Character menu:** Punk (default; mohawk and eyes follow the menu color), The Leprechaun (v17 sprite, unchanged), Evil Leprechaun (small ears; HZ and eyes follow the color), Night Raven (NEW, pending a keep-or-drop decision). The choice is saved.
- **Colors menu:** Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red (0xF804), White, < Back.
- **Battery icon** directly left of the hamburger button.
- **Deep Sleep:** the character shows "To wake, tap 3 times" for 3 seconds, then the screen goes dark. Tap the screen three times to wake it: the first tap wakes the chip with the screen still off, and two more taps within 1.5 s bring the UI back.
- **Hell's Gate circuit-board background (subtle-dim):** palette gamma 0.90 x 0.60, mean luminance 9.3 / 255, max 84.8 / 255 (down from 17.5 / 148.1), pure black void kept at 69.9%. Color order: TFT_RGB on the 2.8" ILI9341, TFT_BGR on the 3.2" ST7789. Renders: [menu + Character select](photos/render_v18_menu_characters.png), [2.8"](photos/render_v18_rgb_bg_subtle_2p8_ILI9341.png), [3.2"](photos/render_v18_rgb_bg_subtle_3p2_ST7789.png).
- Screen dimmer (5% steps, 20-100%), Refresh, Reset, Rotate and Calibrate Touch as in v17. No spam or evil-twin menu options.

| Board | Bin | SHA-256 |
|---|---|---|
| 2.8" CYD ESP32-2432S028R | Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin | 56de0bffbd39ceca7460add3e0a1e83de600dc991367e13377f80ae38d2ffad2 |
| 3.2" ESP32-E E32R32P | Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin | d86d860fc6996cc0a7646746f706f1323bf29bf0cc65d37387d097357c3786c9 |

## Changes in v16.1

- **Font follows the menu color.** In v16 the text and lines were forced white in every theme. Now the header, status and GPS lines, node table, divider, footer, hamburger button, menu frame, X, the Rotate and Calibrate Touch labels and the calibration screens all use the color selected in the menu: Neon Green gives green text, Neon Orange orange, and so on, and HZ Red gives HZ Red text.
- **White is now one of the menu colors** (new row, after HZ Red), no longer the forced default. The default after a fresh flash is Neon Green.
- Menu order: Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red, White, Rotate, Calibrate Touch (9 rows; the popup is 12 px taller and keeps the same bottom edge). Saved color choices still map to the same colors.
- Unchanged from v16: the leprechaun, the HZ and eye colors (green pulsing eyes, red in HZ Red), the menu staying open until the X is tapped, Rotate turning 90 deg clockwise per tap, and the portrait layout.
- Not tested on hardware yet.

## Changes in v16

- **New hat:** the leprechaun's hat sits 10 px lower (the brim is just above his ears), and the shamrock is replaced by the **HZ logo**.
- **Theme colors on the leprechaun:**
  - **HZ Red:** red HZ (RGB565 `0xF804`) and red eyes.
  - **Every other color:** white HZ and green eyes.
- **Pulsing eyes:** in every theme the eyes glow bright, dim to about 45%, and glow again in a smooth loop of about 1.4 seconds. A soft halo shows at the bright point. Only the small eye area is redrawn, so the screen doesn't flicker.
- **Lower speech bubble:** the bubble sits just above the hat. Its size, text and rounded style are unchanged.
- **White UI:** the header, status and GPS lines, node table, divider, footer and hamburger button are white in every theme. The menu labels keep their own colors.
- **Sticky menu:** picking a color or Rotate applies it and leaves the menu open. The menu closes only when you tap the **X** box in its upper-right corner. Tapping outside the menu does nothing. **Calibrate Touch** closes the menu, because calibration uses the full screen.
- **Rotate:** a new menu row between HZ Red and Calibrate Touch (v16 order; see v16.1 for the current menu). Each tap turns the screen 90° clockwise: landscape, portrait, landscape flipped, portrait flipped, then back to landscape. Each screen saves its own orientation, so it comes back the same way after a reboot.
- **Portrait layout:** all the info is at the top: the header, status lines and nodes 1-9. The leprechaun is pinned to the bottom, with a two-line footer and the hamburger beside him, and the menu pops up from the bottom. Landscape keeps the v15 layout.
- **Touch follows the rotation.** Calibrate Touch always runs in landscape, and the screen then returns to your saved orientation. One calibration works for every orientation.
- Menu order: Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red, Rotate, Calibrate Touch. Saved color choices still map to the same colors.
- Networking, the status fetch, device sniffing and SD logging are unchanged from v15.
- Not tested on hardware yet. If Rotate turns the picture counter-clockwise on your panel, see the note under Flashing.

## Flashing

**Latest: v19** (see [Changes in v19](#changes-in-v19) at the top for the v19 bins and flash commands)

**v16.1** (older version)

File: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v16.1_merged_0x0.bin` (4,128,768 bytes)

**SHA-256:** `f1083d38fa40eff80d5d4a220f985836784ed6974f82ca8827558b2f4f7d58b8`

This is a single merged image containing the bootloader, partition table, app and SPIFFS. Flash it at offset **0x0** on a **4 MB** flash, the same way as before.

**Older versions, still available**

- v16: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v16_merged_0x0.bin` (4,128,768 bytes). SHA-256: `c77bfbeb03238a212c56892b25b25c1f5e9bacc71c558d599ec494287fe62946`
- v15: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v15_merged_0x0.bin` (4,128,768 bytes). SHA-256: `b3ecff4d50f1b46efe0de12f4e936003321e21267cbb776a0bb8714f218faab4`
- v14: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v14_merged_0x0.bin` (4,128,768 bytes). SHA-256: `ad8c9b37940071894b71838665754c2956e8565d8f1c46d25ce1d3817319b531`

All of them are flashed at offset **0x0** with the same steps. To flash an older one, use its file name in place of the v16.1 one.

**Recommended: esptool.py**

Install it with:

```
pip install esptool
```

Optional: erase the flash first. This also clears the saved color, sprite position, rotation and calibration.

```
esptool.py --chip esp32 --port <PORT> erase_flash
```

Then flash:

```
esptool.py --chip esp32 --port <PORT> --baud 921600 write_flash 0x0 Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v16.1_merged_0x0.bin
```

Replace `<PORT>` with your port, for example `COM5` on Windows or `/dev/ttyUSB0` on Linux or macOS.

**Alternative for Windows: Espressif Flash Download Tool (GUI)**

1. Choose **ESP32**.
2. Add the one v16.1 bin file at address `0x0`.
3. Set SPI SPEED to **40 MHz** and SPI MODE to **DIO**.
4. Select the COM port.
5. Click Start.

**If Rotate turns the wrong way:** each tap is meant to turn the picture clockwise. If it turns counter-clockwise on your panel, the source has a one-line switch, `#define HZ_ROTATE_CCW_PANEL 1`, which needs a rebuild. Touch follows the switch automatically.

## Changelog

### v16.1

- The font color now follows the selected menu color (neon green, orange, pink, purple, blue, HZ Red). It is no longer forced white.
- White is now one of the menu color options instead of the forced default.
- Menu is 9 rows: 7 colors, Rotate, Calibrate Touch. Saved color choices are unchanged.
- Everything else is unchanged from v16.
- Not tested on hardware yet.

### v16

- Leprechaun hat lowered 10 px, with the HZ logo in place of the shamrock.
- HZ Red theme: red HZ (`0xF804`) and red eyes. Other themes: white HZ and green eyes.
- Eyes pulse with a smooth glow and dim cycle of about 1.4 seconds in every theme.
- Speech bubble moved down to just above the hat.
- White text and lines throughout the UI. The theme now colors the leprechaun.
- The menu stays open after a selection and closes only with the X in its upper-right corner. Calibrate Touch closes it.
- New Rotate option: 90° clockwise per tap through four orientations, saved across reboots, with a portrait layout that keeps the leprechaun and menu at the bottom.
- Touch remapped for each orientation. Calibration runs in landscape.
- Not tested on hardware yet.

### v15

- New neon red color option, HZ Red (RGB565 `0xF804`), in the hamburger color menu right after Neon Blue and before Calibrate Touch. The menu now has 7 rows.
- Saved color choices still map to the same colors.
- Includes everything from v14.
- Not tested on hardware yet.

### v14

- Hamburger menu rows now respond to taps (fixed swapped X/Y in the default touch mapping, present since v9).
- Holding the hamburger for 2.5 seconds opens Calibrate Touch.
- Leprechaun speech bubble corners rounded (radius 5).

### v13

- While connected, the all-channel Wi-Fi scan interval is backed off from 8 seconds to 45 seconds. A scan never runs during a status fetch or a rejoin, and a scan is aborted after 10 seconds. This fixes the lockups and the "unavailable" fallback page.
- Non-blocking HTTP with 2.5 second timeouts, running in its own task, and non-blocking reconnect.
- A 20 second task watchdog restarts the board automatically if it hangs.
- More reliable touch: a pressure check, the median of 5 samples, and a larger hamburger hit area.
- A larger, redrawn 120x120 leprechaun with a three-leaf shamrock.

## Planned

- **v15:** add a neon red color option named **HZ Red** to the menu colors. **Built** in v15.
- **v16:** HZ hat, pulsing eyes, white UI, sticky menu and Rotate. **Built** in v16.
- **v16.1:** font follows the menu color, White added as a menu option. **Built** in v16.1.
- **Later:** adapt the firmware to other screen sizes. The target size is still to be decided.

## Note

Not tested on hardware by the builder. Any preview images of this firmware are mockups, not photos of the real display.
