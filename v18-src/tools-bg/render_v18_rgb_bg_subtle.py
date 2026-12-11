#!/usr/bin/env python3
# render_v18_rgb_bg.py -- decodes the REAL compiled-in assets of /workspace/cyd-v18/src-v18-rgb-bg/ (v18_bg.h, v18_sprites.h,
# leprechaun_sprite.h, NEON[] in the .ino) and renders what the panel shows (RGB565 -> 8 bit, panel colour order correct).
import re, sys, glob, hashlib
from PIL import Image, ImageDraw, ImageFont
SRC = '/workspace/cyd-v18/src-v18-rgb-bg-subtle/Hellzgate_CYD_Display_leprechaun_v18/'
OUT = '/workspace/cyd-v18/upload-v18-rgb-bg-subtle/'
S = 2
def rd(f): return open(SRC + f).read()
def nums(txt): return [int(x, 0) for x in re.findall(r'0x[0-9A-Fa-f]+|\d+', txt)]
def arr(txt, name):
    m = re.search(name + r'[^=]*=\s*\{(.*?)\n?\};', txt, re.S)
    return m.group(1)
def c565(c): 
    r = (c >> 11) & 31; g = (c >> 5) & 63; b = c & 31
    return ((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2))
def to565(r, g, b): return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
# ---- background
bg = rd('v18_bg.h')
PAL = nums(arr(bg, r'V18_BG_PAL\[256\] PROGMEM'))
IDX = nums(arr(bg, r'V18_BG_IDX\[V18_BG_W \* V18_BG_H\] PROGMEM'))
assert len(PAL) == 256 and len(IDX) == 76800
def bg_image():
    im = Image.new('RGB', (320, 240))
    im.putdata([c565(PAL[i]) for i in IDX]); return im
# ---- NEON
ino = glob.glob(SRC + '*.ino')[0]; ino = open(ino).read()
NEON = [(m[0], int(m[1], 16), int(m[2], 16), int(m[3], 16)) for m in re.findall(r'\{"([A-Za-z ]+)",\s*0x([0-9A-Fa-f]{2}),\s*0x([0-9A-Fa-f]{2}),\s*0x([0-9A-Fa-f]{2})\}', ino.split('const NeonChoice NEON[]')[1].split('};')[0])]
assert len(NEON) == 7, NEON
LABELS = re.search(r'COLOR_LABELS\[7\] = \{(.*?)\}', ino).group(1)
LABELS = re.findall(r'"([^"]+)"', LABELS)
# ---- v18 sprites (Punk)
sp = rd('v18_sprites.h')
def sprite(prefix):
    pal = nums(arr(sp, prefix + r'_PAL\[\d+\]').replace('// 0 = transparent', ''))
    pal = [pal[i:i + 8] for i in range(0, len(pal), 8)]
    idx = nums(arr(sp, prefix + r'_IDX\[\d+\] PROGMEM'))
    x0, y0, w, h, npal = nums(re.search(prefix + r'_SPR = \{([^}]*)\}', sp).group(1))[:5]
    assert len(idx) == w * h and len(pal) == npal
    return dict(pal=pal, idx=idx, x0=x0, y0=y0, w=w, h=h)
PUNK = sprite('PUNK')
def v18pal(spr, t):
    out = []
    for (r, g, b, theme, ar, ag, ab, k) in spr['pal']:
        if theme:
            cl = lambda v: max(0, min(255, v))
            r = cl(ar + int(k * t[1] / 256)); g = cl(ag + int(k * t[2] / 256)); b = cl(ab + int(k * t[3] / 256))
        out.append(c565(to565(r, g, b)))
    return out
# ---- original leprechaun
lp = rd('leprechaun_sprite.h')
LEP_PAL = nums(arr(lp, r'LEP_PAL\[16\]'))
LEP_HZ = [nums(m) for m in re.findall(r'\{((?:0x[0-9A-F]{2},? ?){15})\}', arr(lp, r'LEP_HZ_MASK\[120\]\[15\]'))]
assert len(LEP_HZ) == 120
fr = lp.split('LEP_FRAMES[13][7200]')[1]
frame0 = nums(re.search(r'\{\s*\{(.*?)\}', fr, re.S).group(1)); assert len(frame0) == 7200, len(frame0)
def lepidx(px, py_):
    i = py_ * 120 + px; b = frame0[i >> 1]; return (b & 15) if (i & 1) else (b >> 4)
EYE, EYEHI = (90, 255, 41), (231, 255, 165)
def draw_char_punk(layer, t):
    pal = v18pal(PUNK, t); px = layer.load()
    bx, by = 118, 87
    for y in range(PUNK['h']):
        for x in range(PUNK['w']):
            k = PUNK['idx'][y * PUNK['w'] + x]
            if k: px[bx + PUNK['x0'] + x, by + PUNK['y0'] + y] = pal[k] + (255,)
    return (198, 86, "I'm the", "punk")
def draw_char_lep(layer, t, hzred=False):
    px = layer.load(); x0, y0 = 140, 99
    eye = (255, 0, 33) if hzred else EYE; eyehi = (255, 71, 95) if hzred else EYEHI
    hzc = c565(0xF804) if hzred else (255, 255, 255)
    inbox = lambda x, y: 43 <= x < 77 and 53 <= y < 62
    for y in range(7, 120):
        for x in range(15, 105):
            k = lepidx(x, y)
            if inbox(x, y): continue
            if LEP_HZ[y][x >> 3] & (0x80 >> (x & 7)): px[x0 + x, y0 + y] = hzc + (255,)
            elif k: px[x0 + x, y0 + y] = c565(LEP_PAL[k]) + (255,)
    HALO = [0, 156, 120, 0, 73, 54, 0, 0, 10]   # eye box at full pulse (level 32): same maths as drawEyeBox()
    for y in range(53, 62):
        for x in range(43, 77):
            k = lepidx(x, y)
            if k == 7: c = eye
            elif k == 8: c = eyehi
            else:
                if LEP_HZ[y][x >> 3] & (0x80 >> (x & 7)): c = hzc
                elif k == 0: c = None
                else: c = c565(LEP_PAL[k])
                best = 99
                for dy in range(-2, 3):
                    for dx in range(-2, 3):
                        qx, qy = x + dx, y + dy
                        if 0 <= qx < 120 and 0 <= qy < 120 and lepidx(qx, qy) in (7, 8): best = min(best, dx * dx + dy * dy)
                if best <= 8 and HALO[best]:
                    a = HALO[best]; base = c if c else None
                    if base is None: base = px_bg[(x0 + x, y0 + y)]
                    c = tuple(min(255, base[i] + ((eye[i] * a) >> 8)) for i in range(3))
                elif c is None: continue
            px[x0 + x, y0 + y] = tuple(c) + (255,)
    return (166, 79, "I'm the", "leprechaun")
def rounded(layer, x, y, w, h, fill, ink):
    d = ImageDraw.Draw(layer); d.rounded_rectangle((x, y, x + w - 1, y + h - 1), radius=5, fill=fill + (255,), outline=ink + (255,))
def bubble_shape(layer, bx, by):
    fill, ink = c565(0xFCA5), c565(0x0841); W, H = 68, 29
    rounded(layer, bx, by, W, 24, fill, ink)
    d = ImageDraw.Draw(layer); cx = bx + W // 2
    d.polygon([(cx - 4, by + 23), (cx + 4, by + 23), (cx, by + H - 1)], fill=fill + (255,))
    d.line([(cx - 4, by + 23), (cx, by + H - 1)], fill=ink + (255,)); d.line([(cx + 4, by + 23), (cx, by + H - 1)], fill=ink + (255,))
    return ink
MONO = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf'; MONOB = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf'
SANS = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'; SANSB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def F(p, s): return ImageFont.truetype(p, s)
def ui_text(d, fg):
    f1 = F(MONO, 10 * S); f2 = F(MONOB, 13 * S)
    t = lambda x, y, s, f=f1: d.text((x * S, y * S), s, font=f, fill=fg)
    t(4, 1, "HELLZGATE C5", f2); t(110, 4, "up 0:12:04  AP on  fan off  WiFi")
    rows = ["RUN  wardrive  REC 0:12:04  120 rec", "GPS  fix  40.2451,-75.6496  8 sats", "SD   ok  rows 120  saved 120  err 0",
            "SEEN total 40  unique 22  ident 18", "     AP 12  BLE 0  CLI 10  2.4G 12  5G 0"]
    for i, r in enumerate(rows): t(4, 22 + i * 10, r)
    d.line((0, 80 * S, 320 * S, 80 * S), fill=fg, width=S)
    t(4, 86, "ID ST    RECORDS LOST"); t(164, 86, "ID ST    RECORDS LOST")
    for i in range(1, 10): t(4, 96 + (i - 1) * 10, "%d up       %d        0" % (i, 9 + i))
    t(4, 226, "nodes up 9/9  src /api/status")
def panel(which, t, hzred=False):
    global px_bg
    base = bg_image(); px_bg = base.load()
    big = base.resize((320 * S, 240 * S), Image.NEAREST); d = ImageDraw.Draw(big)
    ui_text(d, t[1:])
    layer = Image.new('RGBA', (320, 240), (0, 0, 0, 0))
    if which == 'punk': bub = draw_char_punk(layer, t)
    else: bub = draw_char_lep(layer, t, hzred)
    ink = bubble_shape(layer, bub[0], bub[1])
    # battery + hamburger (drawBattery / drawColorButton, landscape)
    fg = (t[1], t[2], t[3]); ld = ImageDraw.Draw(layer); HX, HY = 292, 221
    bx, by = HX - 3 - 26, HY + 1
    ld.rectangle((bx, by, bx + 25, by + 12), fill=(0, 0, 0, 255))
    ld.rectangle((bx + 1, by + 1, bx + 21, by + 11), outline=fg + (255,)); ld.rectangle((bx + 21, by + 4, bx + 24, by + 8), outline=fg + (255,))
    ld.rectangle((bx + 22, by + 5, bx + 23, by + 7), fill=(0, 0, 0, 255)); ld.rectangle((bx + 3, by + 3, bx + 3 + 16, by + 9), fill=fg + (255,))
    ld.rounded_rectangle((HX, HY, HX + 23, HY + 15), radius=2, outline=fg + (255,))
    for i in range(3): ld.rectangle((HX + 5, HY + 3 + i * 4, HX + 18, HY + 4 + i * 4), fill=fg + (255,))
    big.paste(layer.resize((320 * S, 240 * S), Image.NEAREST), (0, 0), layer.resize((320 * S, 240 * S), Image.NEAREST))
    d = ImageDraw.Draw(big); fb = F(MONOB, 8 * S)
    d.text(((bub[0] + 34) * S, (bub[1] + 7) * S), bub[2], font=fb, fill=ink, anchor='mm'); d.text(((bub[0] + 34) * S, (bub[1] + 16) * S), bub[3], font=fb, fill=ink, anchor='mm')
    return big
def mini_punk(t):
    layer = Image.new('RGBA', (320, 240), (0, 0, 0, 0)); draw_char_punk(layer, t)
    return layer.crop((118 + PUNK['x0'], 87 + PUNK['y0'], 118 + PUNK['x0'] + PUNK['w'], 87 + PUNK['y0'] + PUNK['h']))
def render(board_label, setup_note, binname, out):
    sha = hashlib.sha256(open(binname, 'rb').read()).hexdigest()
    W, H = 2 * 640 + 3 * 24, 76 + 22 + 480 + 28 + 40 + 270
    im = Image.new('RGB', (W, H), (14, 14, 16)); d = ImageDraw.Draw(im)
    green = (57, 255, 20)
    d.text((24, 12), board_label, font=F(SANSB, 30), fill=green)
    d.text((24, 52), "v18 RGB+BG SUBTLE build  |  sha256 " + sha[:8] + "...  |  " + setup_note + "  |  subtle bg 255*(c/255)^0.9*0.6 | lum mean 9.3 max 84.8 | 69.9% black", font=F(SANS, 16), fill=(200, 200, 200))
    y0 = 92
    t_green = NEON[0]
    for i, (which, cap) in enumerate((('punk', "MAIN  -  Punk (default), Neon Green: mohawk + eyes follow the menu color"), ('lep', "ORIGINAL LEPRECHAUN  -  ginger beard, orange bubble, green eyes"))):
        x = 24 + i * (640 + 24)
        d.text((x, y0), cap, font=F(SANSB, 15), fill=(235, 235, 235))
        p = panel(which, t_green); im.paste(p, (x, y0 + 24)); d.rectangle((x - 1, y0 + 23, x + 640, y0 + 24 + 480), outline=(90, 90, 90))
    ys = y0 + 24 + 480 + 22
    d.text((24, ys), "7-color palette from NEON[] (the Punk mohawk + eyes shown in each color, decoded from v18_sprites.h)", font=F(SANSB, 16), fill=(235, 235, 235))
    sw = (W - 48 - 6 * 12) // 7
    for k, (nm, r, g, b) in enumerate(NEON):
        x = 24 + k * (sw + 12); yy = ys + 28
        mp = mini_punk(NEON[k]); mp = mp.resize((mp.width * 3 // 4, mp.height * 3 // 4), Image.NEAREST)
        cell = Image.new('RGB', (sw, 100), (0, 0, 0)); cell.paste(Image.new('RGB', (sw, 100), (0, 0, 0)))
        d.rectangle((x, yy, x + sw, yy + 100), fill=(8, 10, 8), outline=(70, 70, 70))
        im.paste(mp.convert('RGB'), (x + (sw - mp.width) // 2, yy + 4), mp)
        d.rectangle((x, yy + 104, x + sw, yy + 146), fill=(r, g, b))
        lum = 0.2126 * r + 0.7152 * g + 0.0722 * b; ink = (0, 0, 0) if lum > 110 else (255, 255, 255)
        d.text((x + sw // 2, yy + 118), LABELS[k], font=F(SANSB, 15), fill=ink, anchor='mm')
        d.text((x + sw // 2, yy + 136), "#%02X%02X%02X" % (r, g, b), font=F(MONO, 13), fill=ink, anchor='mm')
        d.text((x + sw // 2, yy + 160), "%s  (RGB565 0x%04X)" % ("index %d" % k, to565(r, g, b)), font=F(SANS, 12), fill=(170, 170, 170), anchor='mm')
    d.text((24, H - 62), "Orange = FF5E00, Blue = 00B7FF, HZ Red = FF0020, Purple = BF00FF.  Panels are 320x240 landscape at 2x; both boards share the same pixel layout.", font=F(SANS, 14), fill=(170, 170, 170))
    d.text((24, H - 38), "Decoded from compiled-in v18_bg.h / v18_sprites.h / leprechaun_sprite.h / NEON[] in src-v18-rgb-bg-subtle. Not flashed. Colors shown are the true RGB565 values (panel order correct).", font=F(SANS, 14), fill=(170, 170, 170))
    im.save(out); print(out, im.size, sha[:8])

# ---- dim build: 4-character 2x2 layout
EVIL = sprite('EVIL'); RAVEN = sprite('RAVEN')
def draw_v18(layer, spr, t, bx, by, bub, txt):
    pal = v18pal(spr, t); px = layer.load()
    for y in range(spr['h']):
        for x in range(spr['w']):
            k = spr['idx'][y * spr['w'] + x]
            if k: px[bx + spr['x0'] + x, by + spr['y0'] + y] = pal[k] + (255,)
    return (bub[0], bub[1], "I'm the", txt)
def panel4(which, t):
    global px_bg
    base = bg_image(); px_bg = base.load()
    big = base.resize((320 * S, 240 * S), Image.NEAREST); d = ImageDraw.Draw(big)
    ui_text(d, t[1:])
    layer = Image.new('RGBA', (320, 240), (0, 0, 0, 0))
    if which == 'punk': bub = draw_char_punk(layer, t)
    elif which == 'lep': bub = draw_char_lep(layer, t)
    elif which == 'evil': bub = draw_v18(layer, EVIL, t, 130, 87, (246, 94), "evil one")
    else: bub = draw_v18(layer, RAVEN, t, 132, 87, (222, 86), "night raven")
    ink = bubble_shape(layer, bub[0], bub[1])
    fg = (t[1], t[2], t[3]); ld = ImageDraw.Draw(layer); HX, HY = 292, 221
    bx, by = HX - 3 - 26, HY + 1
    ld.rectangle((bx, by, bx + 25, by + 12), fill=(0, 0, 0, 255))
    ld.rectangle((bx + 1, by + 1, bx + 21, by + 11), outline=fg + (255,)); ld.rectangle((bx + 21, by + 4, bx + 24, by + 8), outline=fg + (255,))
    ld.rectangle((bx + 22, by + 5, bx + 23, by + 7), fill=(0, 0, 0, 255)); ld.rectangle((bx + 3, by + 3, bx + 3 + 16, by + 9), fill=fg + (255,))
    ld.rounded_rectangle((HX, HY, HX + 23, HY + 15), radius=2, outline=fg + (255,))
    for i in range(3): ld.rectangle((HX + 5, HY + 3 + i * 4, HX + 18, HY + 4 + i * 4), fill=fg + (255,))
    L = layer.resize((320 * S, 240 * S), Image.NEAREST); big.paste(L, (0, 0), L)
    d = ImageDraw.Draw(big); fb = F(MONOB, 8 * S)
    d.text(((bub[0] + 34) * S, (bub[1] + 7) * S), bub[2], font=fb, fill=ink, anchor='mm'); d.text(((bub[0] + 34) * S, (bub[1] + 16) * S), bub[3], font=fb, fill=ink, anchor='mm')
    return big
def render4(board_label, setup_note, binname, out):
    sha = hashlib.sha256(open(binname, 'rb').read()).hexdigest()
    W = 2 * 640 + 3 * 24
    PH = 480
    top = 92
    H = top + 2 * (22 + PH + 18) + 22 + 28 + 180 + 70
    im = Image.new('RGB', (W, H), (14, 14, 16)); d = ImageDraw.Draw(im)
    d.text((24, 12), board_label, font=F(SANSB, 30), fill=(57, 255, 20))
    d.text((24, 52), "v18 RGB+BG SUBTLE build  |  sha256 " + sha[:8] + "...  |  " + setup_note + "  |  subtle bg 255*(c/255)^0.9*0.6 | lum mean 9.3 max 84.8 | 69.9% black", font=F(SANS, 16), fill=(200, 200, 200))
    t = NEON[0]
    cells = [('punk', "1  PUNK (DEFAULT)  -  mohawk + eyes follow the menu color (Neon Green)"),
             ('lep', "2  ORIGINAL LEPRECHAUN  -  ginger beard, orange bubble, green eyes"),
             ('evil', "3  EVIL LEPRECHAUN  -  green ears, hat HZ + eyes follow the menu color"),
             ('raven', "4  NIGHT RAVEN (NEW)  -  eyes follow the menu color")]
    for i, (which, cap) in enumerate(cells):
        x = 24 + (i % 2) * (640 + 24); y = top + (i // 2) * (22 + PH + 18)
        d.text((x, y), cap, font=F(SANSB, 15), fill=(235, 235, 235))
        p = panel4(which, t); im.paste(p, (x, y + 22)); d.rectangle((x - 1, y + 21, x + 640, y + 22 + PH), outline=(90, 90, 90))
    ys = top + 2 * (22 + PH + 18) + 4
    d.text((24, ys), "7-color palette from NEON[] (the Punk mohawk + eyes shown in each color, decoded from v18_sprites.h)", font=F(SANSB, 16), fill=(235, 235, 235))
    sw = (W - 48 - 6 * 12) // 7
    for k, (nm, r, g, b) in enumerate(NEON):
        x = 24 + k * (sw + 12); yy = ys + 28
        mp = mini_punk(NEON[k]); mp = mp.resize((mp.width * 3 // 4, mp.height * 3 // 4), Image.NEAREST)
        d.rectangle((x, yy, x + sw, yy + 100), fill=(8, 10, 8), outline=(70, 70, 70))
        im.paste(mp.convert('RGB'), (x + (sw - mp.width) // 2, yy + 4), mp)
        d.rectangle((x, yy + 104, x + sw, yy + 146), fill=(r, g, b))
        lum = 0.2126 * r + 0.7152 * g + 0.0722 * b; ink = (0, 0, 0) if lum > 110 else (255, 255, 255)
        d.text((x + sw // 2, yy + 118), LABELS[k], font=F(SANSB, 15), fill=ink, anchor='mm')
        d.text((x + sw // 2, yy + 136), "#%02X%02X%02X" % (r, g, b), font=F(MONO, 13), fill=ink, anchor='mm')
        d.text((x + sw // 2, yy + 160), "%s  (RGB565 0x%04X)" % ("index %d" % k, to565(r, g, b)), font=F(SANS, 12), fill=(170, 170, 170), anchor='mm')
    d.text((24, H - 50), "Orange = FF5E00, Blue = 00B7FF, HZ Red = FF0020, Purple = BF00FF.  Panels are 320x240 landscape at 2x; both boards share the same pixel layout.", font=F(SANS, 14), fill=(170, 170, 170))
    d.text((24, H - 28), "Decoded from compiled-in v18_bg.h / v18_sprites.h / leprechaun_sprite.h / NEON[] in src-v18-rgb-bg-subtle. Not flashed. Colors shown are the true RGB565 values (panel order correct).", font=F(SANS, 14), fill=(170, 170, 170))
    im.save(out); print(out, im.size, sha[:8])
if __name__ == '__main__':
    U = OUT
    render4('2.8" CYD \u2014 ILI9341 (TFT_RGB)', 'MADCTL color-order bit 0x08 CLEAR = RGB', U + 'Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin', U + 'render_v18_rgb_bg_subtle_2p8_ILI9341.png')
    render4('3.2" ESP32-E \u2014 ST7789 (TFT_BGR)', 'MADCTL color-order bit 0x08 SET = BGR', U + 'Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v18_merged_0x0.bin', U + 'render_v18_rgb_bg_subtle_3p2_ST7789.png')
