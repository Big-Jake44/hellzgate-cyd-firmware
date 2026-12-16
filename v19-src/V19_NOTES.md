# Hellzgate CYD Firmware — v19 Notes

Created: December 12, 2026

## Current baseline (v18.1)

- **Targets / Builds:** 2.8" ILI9341 and 3.2" ESP32-E ST7789 merged `.bin` firmware images (4,128,768 bytes each, staged in `/workspace/cyd-v18_1/upload-v18_1/`).
- **Characters & Theme:** Punk (default), Original Leprechaun, Evil Leprechaun, and Night Raven in the character menu, with the subtle-dim Hell's Gate PCB background.
- **Boot Splash Screen:** 10-second animated boot splash screen.
- **Menu & UI:**
  - Always-silver menu chrome (border, `X` button, and `"Menu"` title).
  - Reorganized `Appearance`, `Display`, and `System` submenus (including firmware version and numeric battery percentage).
  - NVS-saved brightness control with `+` / `-` buttons.
  - `Refresh` replacing `Reset`.
- **Fixes tracked in v18.1:**
  - Portrait mode 9-node cutoff fix.
  - 3.2" ST7789 dashboard flicker fix.

## v19 Plans

- Remove the speech bubble entirely for every character (Punk, Original Leprechaun, Evil Leprechaun, Night Raven). Decided Dec 16, 2026; replaces the earlier black/silver bubble restyle plan.
- Title text weight: make the "Hell's Gate C5" title text at the very top left of the screen bold (font weight change, not a color change).
- Dim the Hell's Gate PCB background further (added Dec 16, 2026): keep the same gray and silver colors, do NOT recolor or shift to a darker shade; just reduce the background's brightness/intensity, because at its current level it interferes with reading the text.
- Add a slight border/outline around all lettering and text (added Dec 16, 2026) so it stands out against the background.
- Info text brightness stays unchanged (added Dec 16, 2026): all information text pulled from the unit (sensor data, status readouts, node stats, etc.) keeps its current brightness. Only the background gets dimmed, never the info text.
- Main-screen info row labels in silver (added Dec 16, 2026): change only the label names of the info rows on the main screen (such as TIME, AP, ON, FAN, OFF) to the silver color. The values next to them stay in the existing theme color. All of these labels are rendered in ALL CAPITAL LETTERS (fully capitalized, e.g. TIME, AP, ON, FAN, OFF), regardless of how they appear now. No abbreviations for labels: every info row label is spelled out in full words (e.g. ERR becomes ERROR); the one exception is AP, which stays as AP (not spelled out as ACCESS POINT). Labels are still in all caps and silver, with values unchanged in the theme color.
- Scan mode label (added Dec 16, 2026): the top-row scan mode indicator (currently shown unlabeled as "WiFi" or "WiFi+BLE", from the master's scan_mode) gets the label MODE, in silver and all capital letters, matching the other info row labels. The value (WiFi or WiFi+BLE) stays in the theme color.
- RUN row record count (added Dec 16, 2026): relabel the small "rec" indicator at the end of the RUN row to ROWS, in silver all caps, and move it in front of the number instead of after it (e.g. ROWS 1234). On that row, REC means the session is recording live (STOP when it is not), the time is the session length, and ROWS is the count of CSV rows written this session (resets to 0 each new session). Values stay in the theme color.
- RUN row session time label (added Dec 16, 2026): the session-length time value on the RUN row (currently unlabeled, right after REC/STOP) gets the label RUNTIME, in silver all caps, placed in front of the time value (e.g. RUN wardrive1 REC RUNTIME 0:12:34 ROWS 1234). REC/STOP remains the recording status on that row. The top-row UPTIME label (device uptime since boot) is unchanged.
- RUN row layout by orientation (added Dec 16, 2026): in landscape the RUN row stays on one line. In portrait it is too long for 240 px, so split it across two lines: line 1 = RUN <session name> REC/STOP, line 2 = RUNTIME <time> ROWS <count>; rows below shift down one line in portrait.
- REC always green (added Dec 16, 2026): the REC status word on the RUN row is always drawn in green (Neon Green, RGB 0x39,0xFF,0x14) regardless of the active color theme, overriding the theme color for that word only. STOP and all other values keep following the theme color (in v18.1 every value, REC included, is drawn in the theme color COL_FG).
- GPS row satellites order (added Dec 16, 2026): swap the satellites item so the label comes first and the number after it (e.g. SATELLITES 9 instead of 9 sats), label in silver all caps, number in the theme color.
- Counts row label (added Dec 16, 2026): the "SEEN total" labels on the counts row become TOTAL SEEN (spelled S-E-E-N, per Big; replaces the earlier SCENE spelling), all caps, silver, same position and styling as before; the total count value after it stays in the theme color.
- Both orientations (added Dec 16, 2026): all v19 screen changes (speech bubble removal, bold title, dimmed background, silver all-caps full-word labels, theme-color values, unchanged info text brightness, text outline) must work correctly in both portrait and landscape orientations.

## Known Issues

- Recurring "not connected" flash (reported December 13, 2026): every few seconds the screen briefly flashes a "not connected" message, then returns to the stats screen, without a full reboot. Cause not yet determined; Big suspects but doubts a power issue. Leads from a read-only source check on Dec 13 (not confirmed): /api/status poll failures or AP link drops between the CYD and the master (3 s poll, 2.5 s timeout, fallback screen after 2 fails), possibly a slow master status handler (SD reads), hotspot toggling, or a master brownout. Quick test: watch whether the top-line uptime resets at each flash.
- Garbled-screen flash while connected (reported December 16, 2026; bug to fix in v19): while the CYD is connected to the Hell's Gate hotspot, every few seconds the display briefly flashes to a screen full of alphabet characters (a glyph/font glitch) and the image fills the entire screen. Separate from the "not connected" flash above, because this one happens while connected. Cause not yet investigated.
