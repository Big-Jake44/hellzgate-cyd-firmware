# Hellzgate CYD firmware v18 planning notes (follows v17.0)

Filed Dec 10, 2026 from Big's call. These are notes only: no build or code changes have started. Don't build until Big says so.

## 1. Characters
- **Punk (new default).** Based on Big's reference image (chat attachment 25e65c08...812c.png):
  - a front-facing punk skeleton, about 104 px inside the 120x120 character slot at x 140, y 99;
  - a thin, narrow mohawk, so the skull dome shows on both sides;
  - the mohawk and the eye-socket glow both follow the selected menu color (default neon green, 0x3FE2);
  - a bone-white skull with eye sockets and teeth, a black studded jacket with a chain, and a thin outline so it reads on a dark screen;
  - flat pixel art, with no pipe and no cracks.
  - Renders: /workspace/cyd-punk/punk_exact_*.png
- **Original Leprechaun (kept; confirmed by Big, Dec 10).** One of the three character options. It keeps the v17 sprite's appearance and behavior unchanged: the HZ stays white and the eyes green, except under HZ Red, where both turn red. Don't remove or replace him; Evil Leprechaun is an extra option, not a replacement.
- **Evil Leprechaun (new).** Our own clean 120 px redraw in the original's style. The full plan is below.
- **Character menu item.** Picks one of three: Punk (default), Original Leprechaun or Evil Leprechaun. The choice is saved the same way the color setting is.

### Evil Leprechaun plan (planning only, nothing built)
- **Goal.** A clean redraw of the existing v17 leprechaun (leprechaun_sprite.h) that matches its art style, proportions and look exactly. It is our own art. Nothing comes from Big's Dec 10 marketplace screen grab, which is watermarked; that image is not used.
- **Footprint.** 120x120 at x 140, y 99, the same slot and frame count (13) as the current sprite.
- **Clean on dark.** No background, no background glow or halo, no shamrocks, no watermark.
- **Hat and HZ logo.** The hat reads **HZ**, two letters only, copied exactly from the old sprite. (Big tried "VHZ" briefly on Dec 10, then rejected it.) Source: LEP_HZ_MASK in leprechaun_sprite.h.
  - **Old version.** Slanted, slashed brush-style "HZ" in white on the green crown face.
    - 31x23 px, 221 px total, at sprite x 44-74, y 15-37 (screen x 184-214, y 114-136).
    - Strokes are 2-3 px wide.
    - It sits above the gold hat band. The band is about 8 px tall and too short to hold the logo at this size.
    - "A TO Z" is dropped.
  - **Final (Big, Dec 10, 10:56 PM): use the ORIGINAL HZ exactly.** Same brush-slash letters, same 31x23 size, same crown placement (sprite x 44-74, y 15-37) as LEP_HZ_MASK. No cleanup, no resize, no shadow. Big rejected the cleaned-up 22x15 version. Its color follows the theme color (all 7).
    - Render: /workspace/cyd-punk/evil-leprechaun/evil_lep_origHZ_*.png
  - **Hat band.** The gold hat band and its buckle stay as on the old sprite.
- **Beard and coat.** Same orange beard as the old sprite. Green coat with the belt buckle removed.
- **Eyes.** Same eyes and the same 1.4 s pulse as v17. The 2 px glow around the eyes at full brightness is part of the old look and is kept; only the background glow is removed. Confirm with Big.
- **Color follow (all 7 colors).** Decided by Big on Dec 10. The HZ on the hat and the eyes follow whichever menu color is selected, the same way Punk's mohawk and eyes do.
  - The colors are Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red (0xF804) and White.
  - This changes v17, where the HZ was white and the eyes green in every theme except HZ Red.
  - The eye highlight is a lighter tint of the selected color. The HZ has no shadow (original style).
  - Under White, both the HZ and the eyes are white.
- **Mockups to make when asked.**
  - Old vs redrawn side by side at 4x.
  - A strip showing the redraw in all 7 menu colors.
  - A full 320x240 screen on the board background.

- **Evil Leprechaun v2 changes (Dec 10; mockup only, nothing built).** Mockups: /workspace/cyd-punk/evil-leprechaun/evil_lep_v2_144.png, orig_vs_evil_v2_x4.png, evil_lep_v2_7colors_x3.png, evil_lep_v2_fullscreen_x3.png, and /workspace/cyd-punk/fullpages/page_3_evil_leprechaun_144_x3.png. Generator: build_evil_lep_v2.py in the same folder.
  - **Size.** 144x144 instead of 120x120, at x 118, y 94 on the 320x240 screen (it ends at y 237). It is redrawn from the v17 frame 0 layout at 1.2x, with the lines to stretch picked so 1 px outlines stay 1 px, and the face, mouth, hat shading and coat are redrawn natively at 144. It is not a plain nearest-neighbor upscale. About 18 palette colors plus 2 eye-glow tints, so about 20 colors.
  - **HZ.** The original LEP_HZ_MASK brush-slash HZ, kept exactly and scaled proportionally with clean edges (37x28 px at sprite x 53-89, y 18-45), on the crown. No cleanup, no shadow. It follows the selected menu color.
  - **Eyes.** Narrowed, angled glowing slits with a 2 px brighter core, in the selected color (neon green #38FC10 by default). Soft 1-2 px glow around the eyes only; no background glow, halo or shamrocks.
  - **Face.** Hard V brows 3 px thick that slant down toward the nose, a deeper brow ridge, a darker cast shadow under the hat brim, hollow cheeks (dark wedges under the cheekbones), and a long, narrow hooked nose with a hooked tip.
  - **Mouth.** A wide, downturned snarl with a very dark red interior, bared upper teeth, two long pointed upper fangs and a few small lower teeth.
  - **Beard.** Same orange beard, but with dark curls on the mustache, dark and light streaks, and about 14 stray thick tufts at the edges.
  - **Hat and shading.** Hat and coat greens are one step darker with an extra deep shadow tone, so there is more contrast. The gold band is aged and the band buckle stays. Skin is a bit darker with a brown shadow tone.
  - **Coat.** No belt, strap or buckle anywhere (Big's rule: it looks like a straitjacket). The coat is continuous, with fold lines, a deeper shadow toward the bottom, ragged torn bottom edge and notched shoulders, a few tears and a small stitched brown patch.
  - **Unchanged.** The original v17 proportions, hat shape, face shape and pixel style with 1 px outlines.

### Evil Leprechaun v4 (ALTERNATE option, Big, Dec 10, 11:14 PM)
- **Status.** An alternate option only. Evil Leprechaun v2 with the fangs remains the approved version. Mockups only, nothing built.
- **Reference.** Big's mood reference is for mood only. v4 is redrawn entirely by hand in our own v17-derived pixel style at 144x144 (nothing traced or copied). Generator: /workspace/cyd-punk/evil-leprechaun/build_evil_lep_v4.py.
- **Ears.** Long, pointed ears swept back and outward, with pink inner shading, instead of the round ears.
- **Face.** Heavy ginger-brown brows, deep forehead wrinkles, crow's-feet and eye bags around small, narrowed glowing eyes in the theme color (lighter core pixel, 1-2 px glow on the eyes only). A bulbous pinkish nose. A closed-mouth, cold, sly scowl with no fangs.
- **Mustache and beard.** A pale, wiry handlebar mustache with curled tips (cream/grey ramp) over a pointed ginger beard that tapers to a point, plus stringy ginger side hair. It replaces the big round orange beard.
- **Hat.** Still a tall crown but slumped: it leans to the right with a dented top and a bent right side. The brim tips curl up. The band is dull pewter with a round metal stud instead of the gold band and buckle. The original HZ (LEP_HZ_MASK, scaled proportionally, 37x28 px at sprite x 58-94, y 18-45) stays on the crown in the theme color.
- **Body.** v17 body proportions and the v17 green coat, clean (not torn), with no chest belt. No background glow.
- **Color follow.** Only the HZ and the eyes (and the 1-2 px eye glow) recolor with the 7 menu colors. Everything else keeps its colors. 22 colors in the neon green version (20 palette colors plus 2 eye-glow tints).
- **Mockups.** /workspace/cyd-punk/evil-leprechaun/evil_lep_v4_144.png, evil_lep_v4_x4.png, evil_lep_v4_7colors_x3.png, evil_v2_vs_v4_x4.png, and the full screen /workspace/cyd-punk/fullpages/screen_evil_leprechaun_v4_x3_v2.png (slot shifted to x 130, y 87 so the brim tip does not cover the LOST column text).

### Evil Leprechaun v4b (Big, Dec 10, 11:21 PM)
- **Status.** A revision of the v4 alternate. v2 with the fangs stays approved, and v4 is still the alternate. v4b is concept art only (PNG mockups); nothing is built.
- **Fidelity first.** v4b is converted from a painted lit-3D source (/workspace/cyd-punk/evil-leprechaun/evil_lep_v4b_source.jpg) that keeps the lighting, shading depth, color values, proportions and tilted hat of the approved painted v2 source. Only the v4 features changed. The pixel sprite does not redraw or restylize the source; it only simplifies noise, crisps edges and removes orphan pixels.
- **Ears.** Reduced a lot: the ears are now small pointed tips that stick out only a little past the hair at the sides of the head (a small fraction of the v4 span), still swept back with pink inner shading.
- **Features kept from v4.** Wrinkled squint with a closed scowl (no fangs), heavy brows, small narrowed glowing eyes, cream handlebar mustache with curled tips, pointed ginger beard with its painted shading, a slumped hat tilted to the right with a dent and a dull pewter band with a round stud, and the v17 green coat with no belt (clean, not torn).
- **HZ.** The original LEP_HZ_MASK shapes, scaled proportionally (37x28 px at sprite x 54-90, y 12-38), neon green by default, in a 3-tone lit ramp (lighter upper-left rim, darker lower-right rim). Readable at 1x.
- **Eyes.** Narrow glowing slits in the theme color with a lighter core and a 1-2 px glow on the eyes only (no background glow). The HZ, the eyes and the eye glow are the only parts that recolor with the 7 menu colors.
- **Clean pass.** Pipeline: separate the figure from black, remove the painted HZ and the painted eye glow, median plus gaussian smoothing, tight crop, Lanczos resize to a 140 px bust (144x144 canvas), per-material ordered ramps with colors sampled from the source (k-means per green, warm skin/beard/ear, cream and pewter material group, no dither), a majority filter and small-blob merge, orphan pixel removal, silhouette spur removal and a 1 px outline. There are 0 one-pixel spurs on the silhouette. 29 colors in total, including the outline, the theme ramp (base, core, dim, rim-light) and 2 eye-glow tints.
- **Tightened to Punk standard.** Compared at 4x next to Punk (evil_v4b_vs_punk_x4.png). Edges, the ramps, and the beard and mustache were tightened until there were no isolated off-ramp pixels, specks or 1 px spurs.
- **Red variant.** The same sprite with the HZ, the eyes and the eye glow recolored to HZ Red #FF0020 (0xF804), with red ramps of the same depth as the green ones. Everything else is identical.
- **Files.** Sprite evil_lep_v4b_144.png and evil_lep_v4b_x4.png; red evil_lep_v4b_red_144.png and evil_lep_v4b_red_x4.png; evil_lep_v4b_7colors_x3.png; evil_v4_vs_v4b_x4.png; evil_v4b_green_vs_red_x4.png; evil_v4b_vs_punk_x4.png; evil_v4b_source_vs_pixel.png (all in /workspace/cyd-punk/evil-leprechaun/). Generator: build_evil_lep_v4b.py. Full screens in /workspace/cyd-punk/fullpages/: screen_evil_leprechaun_v4b_x3.png and screen_evil_leprechaun_v4b_red_x3.png (plus the 1x files), on the brightened board bg_hellsgate_v6_silk_lowerleft_320x240.png, slot x 130, y 87 and bubble at x 246, y 94 so nothing covers the LOST column, battery, hamburger or footer.

### Character size (Big, Dec 10, 10:57 PM)
- Big approved bigger sprites where it adds detail. Detail matters more than keeping the fixed 120 px footprint.
- Proposed slot: 144x144 at x 118, y 94, replacing 120x120 at x 140, y 99. It stays clear of the node list (ends at about x 90), the battery (x 279-304, y 183-195) and the hamburger tap zone (x>=264, y>=200).
- Punk, Evil Leprechaun and Night Raven are drawn natively at 144. The Original Leprechaun stays at its v17 120 px size, centered in the slot.
- Memory: a 144x144 4bpp frame is about 10 KB, compared with about 7 KB at 120.

## 2. Circuit board background option
- Instead of plain black, offer a faint Hell's Gate circuit board background based on Big's real HELLZGATE C5 board (CAD render /workspace/hellzgate-repo-logos/fullgate-core-board-cad.jpg):
  - black background with faint silver traces;
  - the board's own silkscreen in dim gray;
  - darkened behind the menu text and the character so they stay readable.
- Mockups: /workspace/cyd-punk/bg_hellsgate_v4_320x240.png and hellsgate_mockup_v6_x3.png

## 3. Battery indicator
- **Design:** a horizontal battery outline with the nub on the right. It has a 1 px neon green rim (0x3FE2, shown on screen as #38FC10), a 1 px black outer outline, and a black interior that fills with neon green from left to right.
- **Size and placement:** 26x13 px including the nub, at x 279-304, y 183-195. It is centered over the hamburger button, just above it with a 4 px gap, and never overlaps its 56x40 tap area (x>=264, y>=200) or the character. It is always on screen.
- **Fill:** changes in 5% steps (20 steps), matching the dimmer's 5% steps.
- **USB with no battery:** if the device is on USB power with no battery installed in the case, show 100% full.
- The battery level is also shown in the System menu.
- Mockups: /workspace/cyd-punk/battery_small_levels_v6_x5.png (20/50/90%) and hellsgate_mockup_v6_x3.png
- **Still open:** whether to show a percentage number, and how it should look when low or charging.

## 4. Menu items
- **Menu border (Big, Dec 10).** When the hamburger menu is open, its popup border is silver instead of white.
  - Proposed silver: RGB (176,180,184), which is RGB565 0xB5B7. Confirm it on the device.
  - It has to be clearly different from the black menu fill, from the White theme's white text, and from the faint, dim silver traces on the board background. A mid-bright silver works: clearly brighter than the traces and clearly grayer than white.
  - It stays silver in every menu color, and it applies to the Colors, Character and System popups too.
- **Menu text color (Big, Dec 10).** All menu text, including headers, rows, sub-menus and System readouts, is drawn in the selected theme color, any of the 7. This is the same color-following as Punk and Evil Leprechaun. The border stays silver, so it remains distinct from both the text and the background. Under White, the text is white and the border is silver.
- **Color follow.** The selected menu color, any of the 7 including HZ Red (0xF804), drives Punk's mohawk and eye glow, and Evil Leprechaun's HZ hat logo and eyes. Original Leprechaun keeps its v17 behavior.
- Keep from v17: Colors (7 colors plus Back), Refresh, Reset, Rotate and Calibrate Touch.
- New: **Character** (Punk, Original Leprechaun or Evil Leprechaun).
- New: **System** sub-menu, which shows:
  - the firmware version that's running;
  - the battery level;
  - Wi-Fi connection status to the Hellzgate access point, with signal strength. Big said "dBi", but a live signal reading is usually in dBm, so confirm which he means.

## 5. Screen dimmer (as in v17)
- "-  NN%  +" in the menu's top strip, left of the X.
- 5% steps, from a 20% minimum to 100% maximum, and the setting is saved.


### Night Raven hair change (Big, Dec 10, 11:01 PM)
- The short slicked-back hair is replaced with long black hair: straight, flowing past the shoulders, windswept strands, subtle blue-grey sheen. It must not use the film's wet, stringy look.
- Everything else stays the same: pale gaunt face, horizontal feathered eye mask, black leather coat, detailed raven, dark rainy mood. Only his eyes and the raven's eye follow the theme color.
- Render files: night_raven_v2_longhair_*.


### Night Raven v3 style (Big, Dec 10, 11:11 PM)
- Night Raven is restyled to Punk's lit 3D shading: a painted source portrait (night-raven/night_raven_v3_source.jpg) is separated from its black background, downscaled with Lanczos and quantized to lit shading ramps with no dithering. Script: night-raven/build_night_raven_v3.py.
- His features are unchanged: long black hair, pale gaunt face, horizontal feathered eye mask, black leather coat, raven on his shoulder, dark rainy mood.
- Only his eyes and the raven's eye follow the theme color (all 7). The eye highlight is a lighter tint of the theme color.
- Cleanup: before downscaling, the source is denoised and simplified (median plus Gaussian filter) to suppress the coat's rain scratches and the fine hair texture. Shading uses smooth, ordered ramps per material (8 dark steps, 6 skin steps, 4 beak steps), with no dithering or scattered single-pixel noise, and orphan pixels are cleaned up after quantizing. Edges of the long hair and raven feathers are crisp, with clean hair strand clumps. The face is a tidy pale face with a smooth skin ramp and a clean mask edge, and the eyes are 2-3 px bright. The coat is neater black leather with clear lapels and clean highlight bands and no scratch texture. There is a consistent 1 px dark outline plus a faint cool rim light on the dark hair edges. The sprite is 132 px tall including the outline and uses 21 colors.
- Files: night-raven/night_raven_v3_144.png (+_x4), night_raven_v3_7colors_x3.png, night_raven_v2_vs_v3_x4.png, fullpages/screen_night_raven_v3.png (+_x3).
- Feather tint sample: night-raven/night_raven_v3_feather_tint_7colors_x3.png tints only the feather highlights and rim light on the raven and the feathered mask 45% toward each of the 7 theme colors, along with the eyes. The base blacks stay black.

### Night Raven: APPROVED version (Big, Dec 10, 11:13 PM)
- The approved final Night Raven is the cleaned-up v3: a pixel sprite made with Punk's lit-3D pipeline from a painted source, with smooth simplified shading, crisp hair and feather edges, a tidy pale face, a neat leather coat and long black hair. Files: night-raven/night_raven_v3_144.png and build_night_raven_v3.py.
- This replaces the earlier flat long-hair version (night_raven_v2_longhair_*) and v1, which are kept only for reference.
- Theme color: his eyes and the raven's eye follow all 7 menu colors. His feathers may also shift with the theme, like the accent features on the other characters (Punk's mohawk, the leprechauns' HZ), as a tint on the feather highlights and rim light of the raven and the feathered mask, while the base black stays black. This is open, to be confirmed once Big sees a sample.


### Evil Leprechaun clean lit-3D restyle (Big, Dec 10, 11:16 PM)
- This is the same approved Evil Leprechaun design (fangs, slit glowing eyes, angry brows, wild beard, torn coat, HZ on crown), restyled through Punk's clean lit-3D pipeline from a painted source (evil-leprechaun/evil_lep_clean_source.jpg). The pipeline separates the figure from the black background, smooths and simplifies it first (median filters plus a light blur), crops the bust, downscales with Lanczos to 134 px tall (136 with the outline), quantizes to ordered per-material ramps with no dithering, removes orphan pixels and adds a consistent 1 px dark outline.
- The exact original HZ is restored on top: the LEP_HZ_MASK shape, scaled proportionally to 37x28 like v2, centered on the crown front (sprite x 52-88, y 8-35), in the theme color, with no shadow. The painted HZ was removed first.
- Eyes: glowing slit eyes redrawn in the theme color with a lighter core, angled down toward the nose. Fangs are kept clearly readable at 1x.
- Ears: the painted source added pointed ears. They were KEPT, because they suit the meaner look and are part of the painted source. If Big wants the approved v2 ear shape instead, they can be rounded back.
- Palette: 28 colors in the neon green version, including the outline and the eye core. Only the HZ and the eyes (plus their lighter core) change across the 7 theme colors.
- Complete screen: fullpages/screen_evil_leprechaun_clean.png (+_x3) on the brightened Hell's Gate board with the HELLZGATE C5 lettering at the lower left. Slot 144x144 at (118, 87), bubble "I'm the|evil one" at (222, 86). No sprite pixel covers UI text, and the hat stays clear of the bubble.
- Files: evil-leprechaun/evil_lep_clean_144.png, evil_lep_clean_x4.png, evil_lep_clean_7colors_x3.png, evil_v2_vs_clean_x4.png, build_evil_lep_clean.py.
- Status: a restyle of the approved design, for Big to review. Mockups only, nothing built in firmware.

### v18 hamburger menu (Big, Dec 10, 11:31 PM)
- **Status: mockup only.** Concept-art PNGs, nothing built in firmware, nothing flashed. Folder: /workspace/cyd-punk/menu-v18/ (script render_menu_v18.py, which reuses fullpages/render_cyd_screen.py; overview script overview_menu_v18.py).
- **Panel.** Right-side popup over the normal v17 dashboard on the brightened Hell's Gate board: x 116-315, y 22-236 (200x215 px), black fill, 1 px theme-green border (#38FC10), 26 px header strip (y 22-47) with a green separator line at y 48.
- **Header strip (kept from v17).** Title in TFT_eSPI font 2 at the left ("MENU", "< Character", "< Colors"). The v17 dimmer "-  100%  +" (20x20 boxes at x 219-238 and 267-286) and the 20x20 X close box (x 292-311, y 25-44) are on the right. The panel covers the hamburger corner, so the header X is the close control, as in v17. The panel was widened to 200 px so "< Character" in font 2 fits beside the dimmer.
- **Top-level menu, in order:** Colors >, Refresh, Reset, Rotate, Calibrate Touch, Character >. Colors and Character have a right chevron.
  - 6 rows, 30 px pitch, rows start at y 51. Row text is GLCD font 1 at native size (not the v17 6/5 scaling), vertically centered, left inset 10 px. Dim green dividers between rows.
  - Tap zones (x 117-314): Colors y 50-78, Refresh y 80-108, Reset y 110-138, Rotate y 140-168, Calibrate Touch y 170-198, Character y 200-228.
- **Character submenu.** Header "< Character"; tapping the header title area (x 117-216, y 23-47) goes back. 4 rows, 45 px pitch, each with a radio box, a 30x30 thumbnail portrait (head/bust crop of the approved sprite, Lanczos downscale, hard alpha, 1 px dark outline) and the name in font 1. The selected row has a filled radio, a dark green row fill and a green bar on the left.
  - Character list: **Punk (default)**, with a green "DEFAULT" tag; **The Leprechaun** (original, v17 sprite); **Evil Leprechaun** (v4b, small ears); **Night Raven** (approved v3), with a silver "NEW" tag marking it as new in v18. Night Raven as a 4th option goes beyond the three characters in section 1 and needs Big's confirmation.
  - Tap zones (x 117-314): Punk y 50-93, The Leprechaun y 95-138, Evil Leprechaun y 140-183, Night Raven y 185-228.
- **Colors submenu (bonus).** Header "< Colors" (header tap goes back), 7 color rows with a radio box and a 16x11 swatch in a silver outline: Neon Green 38FC10 (selected), Neon Orange FF5E00, Neon Pink FF2BD6, Neon Purple BF00FF, Neon Blue 00B7FF, HZ Red FF0020, White; then a "< Back" row as in v17. 8 rows, 23 px pitch. Tap zones (x 117-314): rows y 49-71, 72-94, 95-117, 118-140, 141-163, 164-186, 187-209, < Back y 210-232.
- **Header buttons tap zones:** dimmer minus x 219-238, plus x 267-286, X x 292-311, all y 25-44 (same as v17 boxes).
- **Border color open question.** Section 4 records Big's earlier decision that the open menu border is silver (about RGB 176,180,184). This request asked for a 1 px theme-green border, so the mockups use green. Swap to silver if the earlier decision still stands.
- **Screens:** menu_closed (Punk dashboard), menu_open, menu_character (Punk selected), menu_character_evil_selected, dashboard_evil_leprechaun_v4b (menu closed, Evil v4b at slot 130,87, bubble 246,94; pixel-identical to fullpages/screen_evil_leprechaun_v4b.png), menu_colors; each at 1x and x3. Overview: menu_overview_x2.png.

#### Battery position revision (Big, Dec 10, 11:37 PM)
- **Request:** move the battery icon closer to the hamburger menu icon. Everything else stays as-is. Mockup only, nothing built or flashed.
- **Old position:** the battery (26x13 px including the nub and 1 px black outline) was at x 279-304, y 183-195, above the hamburger and about 12 px left of center over it. The hamburger button is at x 292-315, y 221-236. The vertical gap between the battery's bottom outline (y 195) and the hamburger's top edge (y 221) was 25 px.
- **New position:** the battery is at x 263-288, y 222-234, on the same row as the hamburger and to its **left**, shifted 16 px left and 39 px down. It is vertically centered on the hamburger (battery center y 228, hamburger center y 228.5). The horizontal gap between the battery's right outline (x 288, the nub side) and the hamburger's left edge (x 292) is **3 px**.
- **Clearances:** the right side of the hamburger has only 4 px to the screen edge, so the battery went on the left. On the Evil Leprechaun v4b dashboard, the coat's right edge reaches x 261, leaving a 1 px gap before the battery at x 263. The footer text ends at x 182. The new spot is inside the menu panel (x 116-315, y 22-236), so the battery stays hidden while the menu is open, as before.
- **Cleanup:** the old battery was pasted from the v6 page by comparing against a different background, which left a few stray darkened background pixels around it (x 278-305, y 182-196). Those pixels were restored to the board background along with the old battery.
- **Changed screens:** menu_closed and dashboard_evil_leprechaun_v4b, the two screens where the battery is visible. menu_open, menu_character, menu_character_evil_selected and menu_colors are pixel-identical to the originals because the panel covers the battery. A pixel diff shows 444 changed pixels per screen, all inside the old battery area (x 278-305, y 182-196) and the new battery area (x 263-288, y 222-234).
- **New files** (in /workspace/cyd-punk/menu-v18/; originals kept unchanged): menu_closed_v2.png (+_v2_x3), dashboard_evil_leprechaun_v4b_v2.png (+_v2_x3), menu_overview_x2_v2.png. Unchanged copies with the _v2 suffix were also written for menu_open, menu_character, menu_character_evil_selected and menu_colors (1x and x3). Before/after corner crops at x8: battery_before_after_menu_closed_x8.png and battery_before_after_dashboard_evil_leprechaun_v4b_x8.png. Diff map: battery_diff_menu_closed_x3.png. The overview was made with overview_menu_v18_battery_v2.py. The renders were edited directly from the existing PNGs, so render_menu_v18.py and its font-2 fix are unchanged.


## v18 firmware build (Dec 10, 11:38 PM)
- **Status.** Built on Big's go-ahead (call, Dec 10, 11:38 PM). Compiled for both screens, merged for offset 0x0. **NOT flashed, NOT tested on hardware.** No existing bin (v14/v15/v16/v16.1/v17) was overwritten or deleted; only new v18 files were written.
- **Base.** v16.1 with the v17 menu plan carried forward: the v17 sketch (/workspace/cyd-leprechaun-v17/Hellzgate_CYD_Display_leprechaun_v17/, itself v16.1 + the v17 menu cleanup, dimmer, both-screen board_config.h) copied to /workspace/cyd-v18/Hellzgate_CYD_Display_leprechaun_v18/ and patched (tools/patch_ino_v18.py, tools/patch_touch_v18.py).
- **Hamburger menu (matches /workspace/cyd-punk/menu-v18/ mockups).** Right-side panel 200x215 at x 116-315, y 22-236 (portrait x 36-235, y 101-315), black fill, 1 px border, 26 px header: title in TFT_eSPI font 2 at (124,27) ("MENU", "< Character", "< Colors"), v17 dimmer boxes "-" x 219-238 and "+" x 267-286 with "NN%" between them, X close x 292-311 (all y 25-44). Separator y 48. Row text is GLCD font 1 native size, theme color; dividers 45 % theme, selected row 22 % theme fill + 2 px theme bar.
  - **Top level, in order:** Colors >, Refresh, Reset, Rotate, Calibrate Touch, **Deep Sleep**, Character >. Seven rows at a **26 px pitch** (rows start y 51; tap zones x 117-314: Colors y 50-75, Refresh 76-101, Reset 102-127, Rotate 128-153, Calibrate Touch 154-179, Deep Sleep 180-205, Character 206-235). Deviation: the mockup has 6 rows at 30 px; Deep Sleep needed a 7th row, so the pitch was tightened to 26 px to keep the panel size.
  - **Character submenu:** 4 rows x 45 px (zones y 50-93, 95-138, 140-183, 185-228), radio box, 30x30 thumbnail (the mockup thumbs thumb_*.png), name; green "DEFAULT" tag on Punk, silver "NEW" tag on Night Raven. Tapping the header title (x 117-216, y 23-47) goes back.
  - **Colors submenu:** 8 rows x 23 px (zones y 49-71 ... < Back 210-232), radio box, 16x11 swatch with a silver outline, name. Header title goes back too, and the "< Back" row stays.
  - **Border color:** theme color (as in the mockups), compile switch HZ_MENU_BORDER_SILVER=1 gives silver 0xB5B7 (Big's earlier silver note). Still for Big to pick.
  - **Removed:** no Spam / Evil Twin reaction options (none in code since v17; the detection alerts themselves are unchanged). There was no Power Off item in v17 code; v18 has none, only **Deep Sleep**.
- **Characters** (v18_sprites.h, generated by tools/gen_v18_sprites.py; saved in NVS key "chr" exactly like the color key "fg", default Punk; Reset restores Punk).
  - **Punk (DEFAULT):** /workspace/cyd-punk/fullpages/punk_144.png, 144x144 slot at (118,87), bubble "I'm the / punk" at (198,86). Content 120x127, 28 palette colors; the mohawk and eye pixels (5 palette entries) follow the theme color.
  - **The Leprechaun (original):** the v17 sprite (leprechaun_sprite.h) **unchanged**, 120x120, 13 frames, eye pulse, drag, v17 HZ/eye rule (white HZ + green eyes, red under HZ Red). Note: the no-belt PNG (fullpages/original_leprechaun_nobelt_120.png) was NOT used, because Big asked for the v17 sprite unchanged.
  - **Evil Leprechaun:** **evil_lep_v4b_144.png (green main version), 144x144**, slot (130,87), bubble "I'm the / evil one" at (246,94). No 120 px small-ears version exists (the *_120.png files in evil-leprechaun/ are the older pre-v2 round-ear art), so the 144 px v4b small-ears sprite was used. Content 121x140, 29 colors; the HZ, eyes and eye glow (6 entries) follow the theme; under HZ Red it matches evil_lep_v4b_red_144.png within 1 level per channel.
  - **Night Raven (NEW): PENDING Big's keep-or-drop call.** night-raven/night_raven_v3_144.png, slot (132,87), bubble "I'm the / night raven" at (222,86). Content 135x132, 21 colors; only the eyes follow the theme (feather tint still undecided, not built).
  - Punk, Evil and Night Raven are static sprites in fixed slots (no drag, no animation frames, no eye pulse); mood labels for them sit at (4,221) in landscape. In portrait they are pinned bottom-left at (0,176), the node table shows 7 rows and the footer moves to (146,270)/(146,281).
- **Battery icon (Battery position revision).** 26x13 px including the nub and 1 px black outline at **x 263-288, y 222-234**, directly left of the hamburger (x 292-315, y 221-236), 3 px gap, vertically centred. Body rim x 264-284 / y 223-233, nub x 284-287 / y 226-230, fill track x 266-282 / y 225-231 in 5 % steps, rim + fill in the theme color. Portrait: same offset from the portrait hamburger (x 182-207, y 301-313). Neither board has a known battery-sense pin, so it shows 100 % (USB, no battery: full, per section 3) unless HZ_BAT_ADC_PIN is defined.
- **HZ Red.** Verified from v15/v16.1 source: NEON[] entry {"HZ Red", 0xFF, 0x00, 0x20} = RGB565 0xF804, HZ_RED_INDEX 5. In v18 it is **Colors submenu row 6 of 8 (index 5)**: Neon Green 0, Neon Orange 1, Neon Pink 2, Neon Purple 3, Neon Blue 4, **HZ Red 5**, White 6, < Back 7. In the top-level menu Colors comes before Calibrate Touch, as in the original v15 order (HZ Red was the last color before Calibrate Touch there). Saved color indexes unchanged.
- **Screen dimmer (v17, unchanged logic).** "-" / "+" in the header, 5 % steps, 20 % min, 100 % max, LEDC PWM on the backlight pin (CYD IO21, ESP32-E IO27), saved in NVS "bl".
- **Font-2 wide-glyph bug.** It is in the Python mockup renderer only (fullpages/render_cyd_screen.py). The firmware uses TFT_eSPI 2.5.43, whose font-2 drawChar uses (width+6)/8 bytes per row, so M, W, #, %, &, @ and _ render correctly ("MENU", "100%", "< Character"). Menu rows, the "To wake," bubble and the dimmer use GLCD font 1, which has no such issue. No firmware fix was needed.

### Deep Sleep and triple-tap wake (v18 firmware)
- **Menu item:** "Deep Sleep" (never "Power Off"), top-level row 6 of 7, after Calibrate Touch and before Character.
- **On tap:** the menu closes and the screen redraws, then the active character's own speech bubble (same style and position: Punk (198,86), Evil (246,94), Night Raven (222,86), Leprechaun above his hat) shows **"To wake," / "tap 3 times"** (GLCD font 1, 66 px wide, fits the 68 px bubble). It is held for **3 s (SLEEP_BUBBLE_MS = 3000)**, and touches are read and ignored during that time, so a stray tap cannot cancel it.
- **Sleep entry:** the XPT2046 is put in power-down with PENIRQ enabled (PD1:PD0 = 00: control byte 0xD0 on the CYD's bit-banged bus; TFT_eSPI getTouchRawZ(), which ends with 0xC0, on the ESP32-E shared bus). The sniffer stops and SD is unmounted. The backlight goes off (LEDC 0, pin driven off and gpio-held through sleep), the panel gets DISPOFF + SLPIN, and touch CS is held high. Then ext0 wake on **T_IRQ = GPIO36, level LOW** (HZ_T_IRQ in board_config.h, 36 on both boards) and esp_deep_sleep_start().
- **Wake:** the first tap only wakes the chip, briefly, with the display still off. hzWakeGate() runs first in setup() when esp_sleep_get_wakeup_cause() is EXT0. It waits for tap 1's release, then needs **two more distinct taps within 1.5 s** (each LOW for at least 30 ms and separated by a release). Taps 2 and 3 confirm, and it boots normally into the UI (holds released, backlight on). With fewer taps it waits for the finger to lift and goes straight back to deep sleep. No button hold or reset is used to wake; a reset or power cycle still cold-boots normally.
- **Safety check:** before sleeping, T_IRQ must read idle-HIGH for 150 ms. If it doesn't (pin low or floating), sleep is cancelled with the bubble "Sleep off: / no wake pin", so the board never sleeps without a working wake path.
- **Hardware risk:** the v16.1/v17 E32R32P port notes that IO36 has no pull-up on that board and PENIRQ was never used there. Without a pull-up the wake may not work, or may be spurious (a spurious wake just goes back to sleep). The CYD 2.8" reads PENIRQ fine in v13+. Test on both boards.

### Build
- **Toolchain:** arduino-cli, esp32:esp32 core 2.0.17, TFT_eSPI 2.5.43, esptool.py 4.5.1. FQBN esp32:esp32:esp32:FlashSize=4M,PartitionScheme=default, same as v16.1/v17. The setup header is passed with -include; the TFT_eSPI library folder is not modified. Script: /workspace/cyd-v18/build_v18.sh (both targets). The sketch has 0 warnings; only the library's usual TFT_eSPI warnings remain.
- **Merge** (as v16.1/v17): 0x1000 bootloader, 0x8000 partitions, 0xe000 boot_app0, 0x10000 app, 0x290000 SPIFFS (/workspace/cyd-react/spiffs.bin, the OUI table), flash mode/freq/size keep. The first 64 KB and the SPIFFS area are byte-identical to v17.
- **App size:** CYD 1,086,297 bytes (82 %), ESP32-E 1,088,693 bytes (83 %) of 1,310,720.
- **Bins** (/workspace/cyd-v18/build-v18/, 4,128,768 bytes each):
  - 2.8" CYD: Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin, sha256 2d913474082c1d399f7c7130f68d57942e308e75e5b5d9799d374efa6ecd43d3
  - 3.2" ESP32-E: Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin, sha256 72e7d09db75a18b1c3edd2eb0fb9a49724fcd88eb512cbb00d4918495a4570f0
- **Host tests:** /workspace/cyd-v18/sim/touch_sim_v18.c checks every tap zone of all 3 menu levels, the dimmer, X and back in landscape and portrait: SIM PASSED. A sprite decode check rebuilt all 3 sprites from v18_sprites.h, with max error 4/255 per channel (RGB565 rounding) and an exact alpha match.
- **Repo:** https://github.com/Big-Jake44/hellzgate-cyd-firmware (folder v18-src/, README.md v18 section).
- **Pushed (Dec 11, 12:0x AM):** main of Big-Jake44/hellzgate-cyd-firmware, via the GitHub connector (no git/gh login on the box), in 3 commits, no force push:
  - 68ff5cc306c94cac3225c860f6fd385b002bfc97 (sketch, build script, tools, sim, notes, README.md v18 section): https://github.com/Big-Jake44/hellzgate-cyd-firmware/commit/68ff5cc306c94cac3225c860f6fd385b002bfc97
  - f497b2f8c59733037c134f1b478aaae141bed8db (v18_sprites.h)
  - 0dcd27732b68a9d5fd3d8a035bfba363e0626c1f (leprechaun_sprite.h, the unchanged v17 sprite)
  - Source: https://github.com/Big-Jake44/hellzgate-cyd-firmware/tree/main/v18-src
- **Bins NOT in the repo yet:** the connector only takes text files, so the two 4 MB merged bins could not be committed. They are staged in /workspace/cyd-v18/upload-v18/ (bins, SHA256SUMS.txt, FLASHING_GUIDE.txt) for a web upload to the repo root or a v18 release, the way v16.1 and v17 went up.
