# Hellzgate CYD Display Firmware v15

<img src="photos/hellzgate_cyd_neon_pink_menu_open.jpg" alt="Color menu open, pink theme" width="400">
<img src="photos/hellzgate_cyd_neon_green.jpg" alt="Hellzgate CYD on hardware, green theme" width="400">
<img src="photos/Hellzgate_v15_HZ_Red_selected_mockup.png" alt="v15 HZ Red theme with color menu open (rendered mockup, not a hardware photo)" width="400">
*Rendered mockup of v15 with HZ Red selected, not a hardware photo.*

ESP32 firmware for the Hellzgate CYD display, built for the Cheap Yellow Display **ESP32-2432S028R (2USB variant)**, a 320x240 TFT with XPT2046 resistive touch.

> Display driver: this build is compiled with the TFT_eSPI **ILI9341_2** driver, with inversion off. That is the driver this display build uses on this board.

## Features

- Joins the Hellzgate Wi-Fi access point (`hellzgate`) as a station and shows the status from the AP (nodes 1-9).
- Animated leprechaun sprite: 120x120, 13 expressions, a three-leaf shamrock on the hat. It can be dragged, and its position is saved.
- Hamburger menu with color options and **Calibrate Touch**, a four-corner calibration saved to NVS and to the SD card (`/cyd_touch_cal.txt`).
- Evil-twin detection alerts flash for 15 seconds at most, then rest 5 minutes between flashes while the condition persists. Flock-only alerts rest 2.5 minutes. The cycle resets when the condition clears.
- MAC/OUI device logging to the SD card.

## Changes in v15

- **HZ Red:** a new neon red color option (RGB565 `0xF804`) in the hamburger color menu, right after Neon Blue and before Calibrate Touch. The menu now has 7 rows.
- Saved color choices still map to the same colors.
- Everything from v14 is included: the menu-tap X/Y fix, holding the hamburger for 2.5 seconds to open Calibrate Touch, and the rounded speech bubble corners.
- Not tested on hardware yet.

## Changes in v14

- **Menu tap fix:** the hamburger menu rows now respond to taps. In v13 the menu opened, but tapping a row just closed it. The root cause was swapped X/Y in the default touch mapping, which had been there since v9.
- **Calibrate Touch shortcut:** holding the hamburger for 2.5 seconds opens Calibrate Touch.
- **Rounded speech bubble:** the leprechaun's speech bubble now has rounded corners (radius 5).

Carried over from v13:

- No hang when offline: scans run every 45 seconds while connected, HTTP runs in its own task, and a 20 second watchdog restarts the board if it hangs.
- Median-filtered touch.
- A larger 120x120 leprechaun with a three-leaf shamrock.

## Flashing

**Latest: v15**

File: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v15_merged_0x0.bin` (4,128,768 bytes)

**SHA-256:** `b3ecff4d50f1b46efe0de12f4e936003321e21267cbb776a0bb8714f218faab4`

The v14 bin is still available below. Both are flashed at offset **0x0** with the same steps; use the v15 file name in place of the v14 one.

**Also available: v14**

File: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v14_merged_0x0.bin` (4,128,768 bytes)

This is a single merged image (bootloader, partition table, app, and SPIFFS). Flash it at offset **0x0** on a **4 MB** flash.

**SHA-256:** `ad8c9b37940071894b71838665754c2956e8565d8f1c46d25ce1d3817319b531`

**Recommended: esptool.py**

Install it with:

```
pip install esptool
```

Optional: erase the flash first.

```
esptool.py --chip esp32 --port <PORT> erase_flash
```

Then flash:

```
esptool.py --chip esp32 --port <PORT> --baud 921600 write_flash 0x0 Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v14_merged_0x0.bin
```

Replace `<PORT>` with your port, for example `COM5` on Windows or `/dev/ttyUSB0` on Linux or macOS.

**Alternative for Windows: Espressif Flash Download Tool (GUI)**

1. Choose **ESP32**.
2. Add the one v14 bin file at address `0x0`.
3. Set SPI SPEED to **40 MHz** and SPI MODE to **DIO**.
4. Select the COM port.
5. Click Start.

## Changelog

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

## Note

Not tested on hardware by the builder. Any preview images of this firmware are mockups, not photos of the real display.
