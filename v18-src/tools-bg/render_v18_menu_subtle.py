
import sys, re, importlib.util
sys.path.insert(0,'/workspace/cyd-v18/tools-bg')
spec = importlib.util.spec_from_file_location('R','/workspace/cyd-v18/tools-bg/render_v18_rgb_bg_subtle.py'); R = importlib.util.module_from_spec(spec); spec.loader.exec_module(R)
from PIL import Image, ImageDraw
S = R.S
t = R.NEON[0]; FG = (t[1],t[2],t[3])
sp = R.rd('v18_sprites.h')
th = sp.split('HZ_THUMBS[4][900]')[1]
blocks = re.findall(r'\{((?:0x[0-9A-Fa-f]{4},?\s*){900})\}', th)
assert len(blocks)==4
THUMBS = [R.nums(b) for b in blocks]
ino = R.rd('Hellzgate_CYD_Display_leprechaun_v18.ino')
names = re.search(r'CHAR_NAMES\[CHAR_COUNT\] = \{(.*?)\}', ino).group(1); NAMES = re.findall(r'"([^"]+)"', names)
print(NAMES)
SILVER = R.c565(0xB5B7)
def scaled(f): return tuple((v*f)>>8 for v in FG)
DIV, SEL = scaled(115), scaled(56)
PX, PY, PW, PH = 116, 22, 200, 215
def dash_base(which):
    R.px_bg = R.bg_image().load()
    base = R.bg_image(); layer = Image.new('RGBA',(320,240),(0,0,0,0))
    if which=='punk': bub = R.draw_char_punk(layer, t)
    else:
        spr = R.RAVEN
        bub = R.draw_v18(layer, spr, t, 132, 87, (222,86), 'night raven')
    big = base.resize((320*S,240*S), Image.NEAREST); d = ImageDraw.Draw(big); R.ui_text(d, FG)
    return big, layer, bub
def menu(which, level, selected):
    big, layer, bub = dash_base(which)
    ld = ImageDraw.Draw(layer)
    ink = R.bubble_shape(layer, bub[0], bub[1])
    # battery + hamburger
    HX, HY = 292, 221; bx, by = HX-3-26, HY+1
    ld.rectangle((bx,by,bx+25,by+12), fill=(0,0,0,255)); ld.rectangle((bx+1,by+1,bx+21,by+11), outline=FG+(255,)); ld.rectangle((bx+21,by+4,bx+24,by+8), outline=FG+(255,))
    ld.rectangle((bx+22,by+5,bx+23,by+7), fill=(0,0,0,255)); ld.rectangle((bx+3,by+3,bx+19,by+9), fill=FG+(255,))
    ld.rounded_rectangle((HX,HY,HX+23,HY+15), radius=2, outline=FG+(255,))
    for i in range(3): ld.rectangle((HX+5,HY+3+i*4,HX+18,HY+4+i*4), fill=FG+(255,))
    L = layer.resize((320*S,240*S), Image.NEAREST); big.paste(L,(0,0),L)
    d = ImageDraw.Draw(big); fb = R.F(R.MONOB, 8*S)
    d.text(((bub[0]+34)*S,(bub[1]+7)*S), bub[2], font=fb, fill=ink, anchor='mm'); d.text(((bub[0]+34)*S,(bub[1]+16)*S), bub[3], font=fb, fill=ink, anchor='mm')
    # popup (opaque black) drawn on 1x layer then scaled
    ly = Image.new('RGBA',(320,240),(0,0,0,0)); q = ImageDraw.Draw(ly)
    q.rectangle((PX,PY,PX+PW-1,PY+PH-1), fill=(0,0,0,255), outline=FG+(255,)); q.line((PX,PY+26,PX+PW-1,PY+26), fill=FG+(255,))
    xx = PX+PW-4-20; yy = PY+3
    q.rectangle((xx,yy,xx+19,yy+19), outline=FG+(255,))
    for k in range(4,16):
        q.rectangle((xx+k,yy+k,xx+k+1,yy+k), fill=FG+(255,)); q.rectangle((xx+k,yy+19-k,xx+k+1,yy+19-k), fill=FG+(255,))
    mx, px_ = PX+103, PX+151
    q.rectangle((mx,yy,mx+19,yy+19), outline=FG+(255,)); q.rectangle((mx+5,yy+9,mx+14,yy+10), fill=FG+(255,))
    q.rectangle((px_,yy,px_+19,yy+19), outline=FG+(255,)); q.rectangle((px_+5,yy+9,px_+14,yy+10), fill=FG+(255,)); q.rectangle((px_+9,yy+5,px_+10,yy+14), fill=FG+(255,))
    items = 4 if level=='char' else 7; H = 45 if level=='char' else 26
    top = lambda r: PY+26+3+r*H
    rows=[]
    for r in range(items):
        y = top(r)
        if level=='char':
            if r>0: q.line((PX+1,y-2,PX+PW-2,y-2), fill=DIV+(255,))
            if r==selected:
                q.rectangle((PX+2,y-1,PX+PW-3,y+H-3), fill=SEL+(255,)); q.rectangle((PX+2,y-1,PX+3,y+H-3), fill=FG+(255,))
            cx, cy = PX+11, y+H//2-1
            q.line((cx-3,cy-4,cx+3,cy-4), fill=FG+(255,)); q.line((cx-3,cy+4,cx+3,cy+4), fill=FG+(255,)); q.line((cx-4,cy-3,cx-4,cy+3), fill=FG+(255,)); q.line((cx+4,cy-3,cx+4,cy+3), fill=FG+(255,))
            if r==selected:
                q.rectangle((cx-2,cy-2,cx+2,cy+2), fill=FG+(255,))
                for (a,b) in ((-2,-2),(2,-2),(-2,2),(2,2)): q.point((cx+a,cy+b), fill=(0,0,0,255))
            tx, ty = PX+20, y+(H-2-30)//2
            for j in range(30):
                for i in range(30):
                    v = THUMBS[r][j*30+i]
                    if v: q.point((tx+i,ty+j), fill=R.c565(v)+(255,))
            rows.append((NAMES[r], PX+55, y+(H-2-8)//2))
            tag = [ 'DEFAULT', None, None, 'NEW'][r]
            if tag:
                tw = len(tag)*6+6; tx2 = PX+PW-5-tw; ty2 = y+(H-2-11)//2; tc = FG if r==0 else SILVER
                q.rectangle((tx2,ty2,tx2+tw-1,ty2+10), outline=tc+(255,)); rows.append((tag, tx2+3, ty2+2, tc))
        else:
            if r>0: q.line((PX+1,y-2,PX+PW-2,y-2), fill=DIV+(255,))
            rows.append((["Colors","Refresh","Reset","Rotate","Calibrate Touch","Deep Sleep","Character"][r], PX+10, y+(H-2-8)//2))
            if r in (0,6):
                cx2, cy2 = PX+PW-14, y+(H-2-9)//2
                for i in range(5): q.point((cx2+i,cy2+i), fill=FG+(255,)); q.point((cx2+i,cy2+8-i), fill=FG+(255,))
    L = ly.resize((320*S,240*S), Image.NEAREST); big.paste(L,(0,0),L)
    d = ImageDraw.Draw(big); f1 = R.F(R.MONO, 10*S); f2 = R.F(R.MONOB, 13*S)
    d.text(((PX+8)*S,(PY+5)*S), '< Character' if level=='char' else 'MENU', font=f2, fill=FG)
    d.text((((mx+20+px_)//2-12)*S,(yy+6)*S), '100%', font=f1, fill=FG, anchor='la')
    for r in rows:
        col = r[3] if len(r)>3 else FG
        d.text((r[1]*S, r[2]*S), r[0], font=f1, fill=col)
    return big
def cap(im, text, d):
    pass
A = menu('punk','top',None); B = menu('punk','char',0); C = menu('raven','char',3)
# crop of the Character list at 4x from B (2x -> upscale 2x more)
Z = B.crop((PX*S, (PY)*S, (PX+PW)*S, (PY+PH)*S)); pass
W = 2*640+3*24; Hh = 96+2*(24+480+24)+40
im = Image.new('RGB',(W,Hh),(14,14,16)); d = ImageDraw.Draw(im)
d.text((24,12),'Hellzgate CYD v18 - hamburger menu + Character select (subtle-dim PCB)', font=R.F(R.SANSB,28), fill=(57,255,20))
d.text((24,54),'Decoded from compiled-in v18_bg.h, v18_sprites.h (HZ_THUMBS) and NEON[]. Rows: Punk (DEFAULT), The Leprechaun, Evil Leprechaun, Night Raven (NEW). Not flashed.', font=R.F(R.SANS,14), fill=(190,190,190))
def put(x,y,img,label):
    d.text((x,y),label,font=R.F(R.SANSB,15),fill=(235,235,235)); im.paste(img,(x,y+24)); d.rectangle((x-1,y+23,x+img.width,y+24+img.height),outline=(90,90,90))
y0=90; x0=24; x1=24+640+24
put(x0,y0,A,'1  Hamburger menu (top level)')
put(x1,y0,B,'2  Character submenu - Punk (default) selected')
y1=y0+24+480+24
put(x0,y1,C,'3  Character submenu - Night Raven selected')
im.paste(Z,(x1+(640-Z.width)//2,y1+24+(480-Z.height)//2)); d.text((x1,y1),'4  Character list at 2x (radio + 30x30 thumbnail per row)',font=R.F(R.SANSB,15),fill=(235,235,235)); d.rectangle((x1-1,y1+23,x1+640,y1+24+480),outline=(90,90,90))
out='/workspace/cyd-v18/upload-v18-rgb-bg-subtle/render_v18_menu_characters.png'
im.save(out); print(out, im.size)
