#!/usr/bin/env python3
"""Ferramentas de mapa do Pokémon: Folclore.

- render: desenha um layout (map.bin) em PNG, usando os tilesets do jogo.
- sheet:  desenha todos os metatiles de um par de tilesets, numerados, para escolher os blocos.

Formato do bloco no map.bin (u16): bits 0-9 = metatile, 10-11 = colisão, 12-15 = elevação.
"""
import json, os, re, struct, sys
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TS = os.path.join(ROOT, 'data', 'tilesets')


def snake(name):
    name = name.replace('gTileset_', '')
    s = re.sub(r'(?<!^)(?=[A-Z])', '_', name).lower()
    return s


def find_dir(name, kind):
    d = os.path.join(TS, kind, snake(name))
    if os.path.isdir(d):
        return d
    # nomes com números/FRLG
    for cand in os.listdir(os.path.join(TS, kind)):
        if cand.replace('_', '') == snake(name).replace('_', ''):
            return os.path.join(TS, kind, cand)
    raise SystemExit('tileset não encontrado: %s' % name)


def load_pal(path):
    lines = open(path).read().split()
    n = int(lines[2])
    vals = list(map(int, lines[3:3 + n * 3]))
    return [tuple(vals[i:i + 3]) for i in range(0, n * 3, 3)]


class Tileset:
    def __init__(self, primary, secondary):
        self.pd = find_dir(primary, 'primary')
        self.sd = find_dir(secondary, 'secondary')
        frlg = primary.endswith('Frlg') or 'frlg' in self.pd
        self.ntiles = 640 if frlg else 512
        self.nmeta = 640 if frlg else 512
        self.npals = 7 if frlg else 6
        self.tiles = self._tiles(self.pd) + [None] * 0
        pt = self._tiles(self.pd)
        pt += [bytes(64)] * (self.ntiles - len(pt))
        self.tiles = pt + self._tiles(self.sd)
        self.pals = []
        for i in range(13):
            src = self.pd if i < self.npals else self.sd
            p = os.path.join(src, 'palettes', '%02d.pal' % i)
            self.pals.append(load_pal(p) if os.path.exists(p) else [(255, 0, 255)] * 16)
        pm = open(os.path.join(self.pd, 'metatiles.bin'), 'rb').read()
        sm = open(os.path.join(self.sd, 'metatiles.bin'), 'rb').read()
        self.meta = [pm[i:i + 16] for i in range(0, len(pm), 16)]
        self.meta += [bytes(16)] * (self.nmeta - len(self.meta))
        self.meta += [sm[i:i + 16] for i in range(0, len(sm), 16)]
        pa = open(os.path.join(self.pd, 'metatile_attributes.bin'), 'rb').read()
        sa = open(os.path.join(self.sd, 'metatile_attributes.bin'), 'rb').read()
        asz = 4 if frlg else 2
        self.attr = [int.from_bytes(pa[i:i + asz], 'little') for i in range(0, len(pa), asz)]
        self.attr += [0] * (self.nmeta - len(self.attr))
        self.attr += [int.from_bytes(sa[i:i + asz], 'little') for i in range(0, len(sa), asz)]
        self.cache = {}

    def _tiles(self, d):
        im = Image.open(os.path.join(d, 'tiles.png'))
        w, h = im.size
        px = im.load()
        out = []
        for ty in range(h // 8):
            for tx in range(w // 8):
                out.append(bytes(px[tx * 8 + x, ty * 8 + y] & 15 for y in range(8) for x in range(8)))
        return out

    def metatile(self, mid):
        if mid in self.cache:
            return self.cache[mid]
        img = Image.new('RGB', (16, 16), (0, 0, 0))
        px = img.load()
        data = self.meta[mid] if mid < len(self.meta) else bytes(16)
        for layer in range(2):
            for q in range(4):
                e = struct.unpack_from('<H', data, (layer * 4 + q) * 2)[0]
                t, hf, vf, pal = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
                tile = self.tiles[t] if t < len(self.tiles) else bytes(64)
                pal = self.pals[pal] if pal < 13 else self.pals[0]
                ox, oy = (q & 1) * 8, (q >> 1) * 8
                for y in range(8):
                    for x in range(8):
                        c = tile[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                        if layer == 1 and c == 0:
                            continue
                        if layer == 0 and c == 0:
                            c = 0
                        px[ox + x, oy + y] = pal[c]
        self.cache[mid] = img
        return img


def layout_info(layout_id):
    for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts']:
        if l.get('id') == layout_id:
            return l
    raise SystemExit('layout não encontrado: ' + layout_id)


def render_blocks(ts, blocks, w, h, grid=False):
    img = Image.new('RGB', (w * 16, h * 16))
    d = ImageDraw.Draw(img)
    for y in range(h):
        for x in range(w):
            b = blocks[y * w + x]
            img.paste(ts.metatile(b & 0x3FF), (x * 16, y * 16))
            if grid and (b >> 10) & 3:
                d.rectangle([x * 16, y * 16, x * 16 + 15, y * 16 + 15], outline=(255, 0, 0))
    return img


def cmd_render(layout_id, out, grid=False):
    l = layout_info(layout_id)
    ts = Tileset(l['primary_tileset'], l['secondary_tileset'])
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    blocks = list(struct.unpack('<%dH' % (len(raw) // 2), raw))
    render_blocks(ts, blocks, l['width'], l['height'], grid).save(out)


def cmd_sheet(primary, secondary, out, which='both', cols=16, scale=2):
    ts = Tileset(primary, secondary)
    ids = []
    if which in ('both', 'primary'):
        ids += list(range(0, ts.nmeta))
    if which in ('both', 'secondary'):
        ids += list(range(ts.nmeta, len(ts.meta)))
    rows = (len(ids) + cols - 1) // cols
    cell = 16 * scale + 14
    img = Image.new('RGB', (cols * cell, rows * cell), (40, 40, 40))
    d = ImageDraw.Draw(img)
    for i, mid in enumerate(ids):
        x, y = (i % cols) * cell, (i // cols) * cell
        img.paste(ts.metatile(mid).resize((16 * scale, 16 * scale), Image.NEAREST), (x + 7, y + 1))
        d.text((x + 2, y + 16 * scale + 2), '%X' % mid, fill=(255, 255, 0))
    img.save(out)


if __name__ == '__main__':
    c = sys.argv[1]
    if c == 'render':
        cmd_render(sys.argv[2], sys.argv[3], '--grid' in sys.argv)
    elif c == 'sheet':
        cmd_sheet(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5] if len(sys.argv) > 5 else 'both')


def coords_overlay(img, scale=2):
    """Grade com coordenadas de bloco, para escolher recortes."""
    img = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
    d = ImageDraw.Draw(img)
    s = 16 * scale
    for x in range(0, img.width, s):
        d.line([x, 0, x, img.height], fill=(0, 0, 0) if (x // s) % 5 else (255, 0, 0))
    for y in range(0, img.height, s):
        d.line([0, y, img.width, y], fill=(0, 0, 0) if (y // s) % 5 else (255, 0, 0))
    for y in range(0, img.height, s):
        for x in range(0, img.width, s):
            if (x // s) % 5 == 0 and (y // s) % 5 == 0:
                d.text((x + 2, y + 2), '%d,%d' % (x // s, y // s), fill=(255, 255, 0))
    return img
