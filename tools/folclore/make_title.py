#!/usr/bin/env python3
"""Gera a arte da tela inicial do Pokémon: Folclore a partir dos sprites do jogo.

- graphics/title_screen/rayquaza.png/.bin: Celebi colorido no centro, Iara (Suicune)
  e Boitatá (Moltres) em silhueta, com contorno na cor animada (índice 15 da
  paleta 14, que a tela inicial já faz pulsar).
- graphics/title_screen/rayquaza_and_clouds.pal: paleta 14 (as nuvens usam 2 e 12).
- graphics/title_screen/emerald_version.png: faixa "FOLCLORE".
- graphics/title_screen/press_start.png: primeira linha vira "APERTE START".

Rodar da raiz do projeto: python3 tools/folclore/make_title.py
"""
import struct
from PIL import Image, ImageDraw, ImageFont, ImageFilter

TS = 'graphics/title_screen/'
PK = 'graphics/pokemon/'

# ---------------------------------------------------------------- paleta 14
CLOUD_WHITE, CLOUD_GREEN = 2, 12
SIL_DARK, SIL_MID, SIL_LIGHT = 1, 3, 4
CELEBI_IDX = [5, 6, 7, 8, 9, 10, 11, 13, 14]
GLOW = 15

pal = [(0, 0, 0)] * 16
pal[0] = (189, 106, 8)
pal[CLOUD_WHITE] = (255, 255, 255)
pal[CLOUD_GREEN] = (180, 230, 172)
pal[SIL_DARK] = (16, 24, 64)
pal[SIL_MID] = (32, 44, 96)
pal[SIL_LIGHT] = (56, 76, 136)
pal[GLOW] = (248, 232, 96)


def front(name):
    im = Image.open(PK + name + '/anim_front.png')
    return im.crop((0, 0, 64, 64))


def silhouette(name, size, flip):
    """Silhueta em 3 tons de azul, redimensionada para `size` pixels, com contorno brilhante."""
    im = front(name)
    rgb = im.convert('RGB')
    small = Image.new('P', (64, 64), 0)
    for y in range(64):
        for x in range(64):
            if im.getpixel((x, y)) == 0:
                continue
            r, g, b = rgb.getpixel((x, y))
            lum = (r * 3 + g * 6 + b) / 10
            small.putpixel((x, y), SIL_DARK if lum < 90 else (SIL_MID if lum < 170 else SIL_LIGHT))
    out = small.resize((size, size), Image.NEAREST)
    W, H = out.size
    src = out.copy()
    for y in range(H):
        for x in range(W):
            if src.getpixel((x, y)) != 0:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if 0 <= nx < W and 0 <= ny < H and src.getpixel((nx, ny)) != 0:
                    out.putpixel((x, y), GLOW)
                    break
    if flip:
        out = out.transpose(Image.FLIP_LEFT_RIGHT)
    return out


def celebi():
    im = front('celebi')
    rgb = im.convert('RGB')
    colors = {}
    for y in range(64):
        for x in range(64):
            if im.getpixel((x, y)) != 0:
                c = rgb.getpixel((x, y))
                colors[c] = colors.get(c, 0) + 1
    # reduz para as 9 cores livres
    tmp = Image.new('RGB', (len(colors), 1))
    for i, c in enumerate(colors):
        tmp.putpixel((i, 0), c)
    q = tmp.quantize(colors=len(CELEBI_IDX), method=Image.Quantize.MEDIANCUT)
    qpal = q.getpalette()
    for i, idx in enumerate(CELEBI_IDX):
        pal[idx] = tuple(qpal[i * 3:i * 3 + 3])
    mapping = {c: CELEBI_IDX[q.getpixel((i, 0))] for i, c in enumerate(colors)}
    out = Image.new('P', (64, 64), 0)
    for y in range(64):
        for x in range(64):
            if im.getpixel((x, y)) != 0:
                out.putpixel((x, y), mapping[rgb.getpixel((x, y))])
    return out


def paste(canvas, img, ox, oy):
    for y in range(img.size[1]):
        for x in range(img.size[0]):
            v = img.getpixel((x, y))
            if v and 0 <= ox + x < 256 and 0 <= oy + y < 256:
                canvas.putpixel((ox + x, oy + y), v)


canvas = Image.new('P', (256, 256), 0)
paste(canvas, silhouette('moltres', 100, False), 142, 30)  # Boitatá, à direita
paste(canvas, silhouette('suicune', 100, True), -2, 52)    # Iara, à esquerda, olhando para o centro
paste(canvas, celebi(), 88, 80)                            # Celebi no centro, colorido

# ---------------------------------------------------------------- tiles + tilemap
tiles = [bytes(64)]
index = {tiles[0]: 0}
tilemap = []
for ty in range(32):
    for tx in range(32):
        data = bytes(canvas.getpixel((tx * 8 + x, ty * 8 + y)) for y in range(8) for x in range(8))
        if data not in index:
            index[data] = len(tiles)
            tiles.append(data)
        tilemap.append(index[data] | (14 << 12))
assert len(tiles) <= 512, len(tiles)
rows = (len(tiles) + 15) // 16
sheet = Image.new('P', (128, rows * 8), 0)
for i, t in enumerate(tiles):
    for y in range(8):
        for x in range(8):
            sheet.putpixel(((i % 16) * 8 + x, (i // 16) * 8 + y), t[y * 8 + x])
flat = [c for col in pal for c in col]
sheet.putpalette(flat + [0] * (768 - len(flat)))
sheet.save(TS + 'rayquaza.png')
open(TS + 'rayquaza.bin', 'wb').write(struct.pack('<%dH' % len(tilemap), *tilemap))
with open(TS + 'rayquaza_and_clouds.pal', 'w') as f:
    f.write('JASC-PAL\r\n0100\r\n16\r\n')
    for c in pal:
        f.write('%d %d %d\r\n' % c)
print('tiles:', len(tiles))

# ---------------------------------------------------------------- faixa FOLCLORE
bpal = [(0, 0, 0), (56, 24, 8), (248, 216, 96), (240, 168, 40), (208, 104, 16), (255, 248, 216)] + [(255, 0, 0)] * 10
font = ImageFont.truetype('/usr/share/fonts/truetype/google-fonts/Poppins-Bold.ttf', 23)
txt = Image.new('L', (128, 32), 0)
d = ImageDraw.Draw(txt)
bbox = d.textbbox((0, 0), 'FOLCLORE', font=font)
tw, th = bbox[2] - bbox[0], bbox[3] - bbox[1]
d.text(((128 - tw) // 2 - bbox[0], (32 - th) // 2 - bbox[1]), 'FOLCLORE', font=font, fill=255)
fill = txt.point(lambda v: 255 if v > 110 else 0)
outline = fill.filter(ImageFilter.MaxFilter(5))  # contorno de 2 pixels
banner = Image.new('P', (128, 32), 0)
ys = [y for y in range(32) for x in range(128) if fill.getpixel((x, y))]
top, bot = min(ys), max(ys)
for y in range(32):
    for x in range(128):
        if fill.getpixel((x, y)):
            t = (y - top) / max(1, bot - top)
            banner.putpixel((x, y), 5 if t < 0.15 else (2 if t < 0.45 else (3 if t < 0.75 else 4)))
        elif outline.getpixel((x, y)):
            banner.putpixel((x, y), 1)
bflat = [c for col in bpal for c in col]
banner.putpalette(bflat + [0] * (768 - len(bflat)))
banner.save(TS + 'emerald_version.png')

# ---------------------------------------------------------------- APERTE START
GLYPHS = {
    'A': ['.###.', '#...#', '#####', '#...#', '#...#'],
    'P': ['####.', '#...#', '####.', '#....', '#....'],
    'E': ['#####', '#....', '####.', '#....', '#####'],
    'R': ['####.', '#...#', '####.', '#..#.', '#...#'],
    'T': ['#####', '..#..', '..#..', '..#..', '..#..'],
    'S': ['.####', '#....', '.###.', '....#', '####.'],
}
ps = Image.open(TS + 'press_start.png')
ps_pal = ps.getpalette()
row = Image.new('P', (160, 8), 0)
text = 'APERTE START'
width = sum(4 if c == ' ' else 6 for c in text) - 1
x0 = (160 - width) // 2
shade = [5, 5, 4, 3, 3]
x = x0
inner = set()
for c in text:
    if c == ' ':
        x += 4
        continue
    for gy, line in enumerate(GLYPHS[c]):
        for gx, ch in enumerate(line):
            if ch == '#':
                row.putpixel((x + gx, 1 + gy), shade[gy])
                inner.add((x + gx, 1 + gy))
    x += 6
for (px, py) in list(inner):
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1):
            q = (px + dx, py + dy)
            if 0 <= q[0] < 160 and 0 <= q[1] < 8 and q not in inner and row.getpixel(q) == 0:
                row.putpixel(q, 1)
ps.paste(row, (0, 0))
ps.putpalette(ps_pal)
ps.save(TS + 'press_start.png')
print('ok')
