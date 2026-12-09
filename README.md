# Hellzgate CYD Display Firmware v13

ESP32 firmware for the Hellzgate CYD display, built for the Cheap Yellow Display **ESP32-2432S028R (2USB variant)**, a 320x240 TFT with XPT2046 resistive touch.

> Display driver: this build is compiled with the TFT_eSPI **ILI9341_2** driver, with inversion off. That is the driver this display build uses on this board.

## Features

- Joins the Hellzgate Wi-Fi access point (`hellzgate`) as a station and shows the status from the AP (nodes 1-9).
- Animated leprechaun sprite: 120x120, 13 expressions, a three-leaf shamrock on the hat. It can be dragged, and its position is saved.
- Hamburger menu with color options and **Calibrate Touch**, a four-corner calibration saved to NVS and to the SD card (`/cyd_touch_cal.txt`).
- Evil-twin detection alerts flash for 15 seconds at most, then rest 5 minutes between flashes while the condition persists. Flock-only alerts rest 2.5 minutes. The cycle resets when the condition clears.
- MAC/OUI device logging to the SD card.

## Changes in v13

- While connected, the all-channel Wi-Fi scan interval is backed off from 8 seconds to 45 seconds. A scan never runs during a status fetch or a rejoin, and a scan is aborted after 10 seconds. This fixes the lockups and the "unavailable" fallback page.
- Non-blocking HTTP with 2.5 second timeouts, and non-blocking reconnect.
- A 20 second task watchdog restarts the board automatically if it hangs.
- More reliable touch: a pressure check, the median of 5 samples, and a larger hamburger hit area.
- A larger, redrawn leprechaun.

## Flashing

File: `Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v13_merged_0x0.bin`

This is a merged image (bootloader, partition table, app, and SPIFFS). Flash it at offset **0x0** on a **4 MB** flash.

**Recommended: esptool.py**

Install it with:

```
pip install esptool
```

Then flash:

```
esptool.py --chip esp32 --port COMx write_flash 0x0 Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v13_merged_0x0.bin
```

Replace `COMx` with your port, for example `/dev/ttyUSB0` on Linux or macOS.

**Alternative for Windows: Espressif Flash Download Tool (GUI)**

1. Choose ESP32.
2. Add the bin at address `0x0`.
3. Select the COM port.
4. Click Start.

**SHA-256:** `229e22f736399030ae877c5295122349f576961b73db730c7a2a51bcb4d67be6`

## Note

Not tested on hardware by the builder.
