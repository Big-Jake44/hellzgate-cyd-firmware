#!/usr/bin/env python3
# Compares the host-rendered firmware screens (out/fw_*.raw, RGB565) with the v10 mockup natives (RGB888 -> RGB565).
import numpy as np, os, sys, json
from PIL import Image, ImageDraw
D = os.path.dirname(os.path.abspath(__file__)); R = '/workspace/cyd-v19/renders/v10_native/'
def load_raw(p):
    with open(p, 'rb') as f:
        W, H = map(int, f.readline().split()); a = np.frombuffer(f.read(), dtype='<u2').reshape(H, W)
    return a
def to565(img):
    a = np.asarray(img.convert('RGB')).astype(np.uint32)
    return (((a[..., 0] & 0xF8) << 8) | ((a[..., 1] & 0xFC) << 3) | (a[..., 2] >> 3)).astype(np.uint16)
def rgb(a):
    a = a.astype(np.uint32); r = (a >> 11) & 31; g = (a >> 5) & 63; b = a & 31
    return np.stack([(r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)], -1).astype(np.uint8)
res = {}; worst = 0
for c in ('punk', 'original_leprechaun', 'evil_leprechaun', 'night_raven'):
    for o in ('landscape', 'portrait'):
        for t in ('pink', 'green', 'red', 'purple'):
            fw = load_raw(f'{D}/out/fw_{c}_{o}_{t}.raw')
            mk = to565(Image.open(f'{R}v19_v10_{c}_{o}_{t}_native.png'))
            d = fw != mk; n = int(d.sum())
            ys, xs = np.nonzero(d)
            res[f'{c}/{o}/{t}'] = (n, (int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())) if n else None)
            worst = max(worst, n)
            if n or t in ('pink',):
                pass
            sc = 3; H, W = fw.shape
            canvas = Image.new('RGB', (W * sc * 3 + 40, H * sc + 30), (20, 20, 20)); dr = ImageDraw.Draw(canvas)
            diffimg = rgb(fw) // 4; diffimg[d] = (255, 0, 255)
            for k, (im, lab) in enumerate(((rgb(fw), 'firmware (host render)'), (rgb(mk), 'v10 mockup'), (diffimg, f'diff: {n} px'))):
                canvas.paste(Image.fromarray(im).resize((W * sc, H * sc), Image.NEAREST), (k * (W * sc + 20), 30))
                dr.text((k * (W * sc + 20) + 4, 8), lab, fill=(230, 230, 230))
            canvas.save(f'{D}/out/cmp_{c}_{o}_{t}.png')
for k, v in res.items(): print(k, v)
json.dump(res, open(f'{D}/out/compare_results.json', 'w'), indent=1)
print('max differing pixels:', worst)
