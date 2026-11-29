#!/usr/bin/env python3
"""Montador de mapas do Pokémon: Folclore.

Cada mapa é desenhado do zero em código: chão, caminhos, mato, árvores, saliências
e "carimbos" (casas, móveis, prédios) recortados dos tilesets do Emerald.
Valor do bloco: metatile | colisão << 10 | elevação << 12.
"""
import json, os, struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
_layouts = None


def layouts():
    global _layouts
    if _layouts is None:
        _layouts = {l['id']: l for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts'] if 'id' in l}
    return _layouts


def read_blocks(layout_id):
    l = layouts()[layout_id]
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    return l['width'], l['height'], list(struct.unpack('<%dH' % (len(raw) // 2), raw))


def W(m):  # andável, elevação 3
    return 0x3000 | m


def B(m):  # bloqueado
    return 0x0400 | m


# Tiles do tileset General (primário)
GRASS = W(0x001)
FLOWER = W(0x004)
TALL = W(0x00D)
SIGN = B(0x003)
PATH = {'tl': 0x1D0, 't': 0x1D1, 'tr': 0x1D2, 'l': 0x1D8, 'c': 0x1D9, 'r': 0x1DA, 'bl': 0x1E0, 'b': 0x1E1, 'br': 0x1E2}
# Calçada do tileset Rustboro (secundário), com bordas para o gramado
CALCADA = {'tl': 0x2E0, 't': 0x2E1, 'tr': 0x2E2, 'l': 0x2E8, 'c': 0x2BB, 'r': 0x2EA, 'bl': 0x2F0, 'b': 0x2F1, 'br': 0x2F2}
STYLES = {'terra': PATH, 'calcada': CALCADA}


class Map:
    def __init__(self, w, h, fill=GRASS, tree_parity=(0, 0)):
        self.w, self.h = w, h
        self.b = [fill] * (w * h)
        self.paths = {}
        self.trees = set()  # canto superior esquerdo de cada árvore 2x2
        self.px, self.py = tree_parity

    def get(self, x, y):
        return self.b[y * self.w + x]

    def set(self, x, y, v):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.b[y * self.w + x] = v

    def rect(self, x, y, w, h, v):
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                self.set(xx, yy, v)

    def path(self, x, y, w, h, style='terra'):
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                self.paths[(xx, yy)] = style

    def forest(self, x, y, w, h):
        """Árvores em blocos 2x2 cobrindo o retângulo (x, y, w, h), alinhadas à grade de árvores."""
        for yy in range(y, y + h, 2):
            for xx in range(x, x + w, 2):
                self.trees.add((xx, yy))

    def tree(self, x, y):
        self.trees.add((x, y))

    def clear_trees(self, x, y, w, h):
        self.trees = {(tx, ty) for (tx, ty) in self.trees
                      if not (tx + 1 >= x and tx < x + w and ty + 1 >= y and ty < y + h)}

    def stamp(self, layout_id, sx, sy, w, h, dx, dy, skip=None):
        lw, lh, src = read_blocks(layout_id)
        for yy in range(h):
            for xx in range(w):
                v = src[(sy + yy) * lw + sx + xx]
                if skip and (v & 0x3FF) in skip:
                    continue
                self.set(dx + xx, dy + yy, v)

    def pattern(self, layout_id, sx, sy, sw, sh, x, y, w, h):
        """Preenche o retângulo repetindo um recorte do tileset (árvores da praia, mar...)."""
        lw, lh, src = read_blocks(layout_id)
        for yy in range(h):
            for xx in range(w):
                self.set(x + xx, y + yy, src[(sy + yy % sh) * lw + sx + xx % sw])

    def ledge(self, x, y, n):
        self.set(x, y, B(0x0D5))
        for i in range(1, n - 1):
            self.set(x + i, y, B(0x087))
        self.set(x + n - 1, y, B(0x0D6))

    def paths_now(self):
        """Aplica os caminhos já desenhados (para que casas e placas fiquem por cima)."""
        self._finish_paths()
        self.paths = {}

    def _finish_paths(self):
        P = self.paths
        for (x, y), st in P.items():
            same = lambda a, b: P.get((a, b)) == st
            u, d, l, r = same(x, y - 1) or y == 0, same(x, y + 1) or y == self.h - 1, same(x - 1, y) or x == 0, same(x + 1, y) or x == self.w - 1
            key = ('t' if not u else 'b' if not d else '') + ('l' if not l else 'r' if not r else '')
            key = key or 'c'
            self.set(x, y, W(STYLES[st][key]))

    def _finish_trees(self):
        T = self.trees

        def has(x, y):
            if (x, y) in T:
                return True
            # fora do mapa conta como floresta
            return x < 0 or y < 0 or x >= self.w - 1 or y >= self.h - 1

        tops = []
        for (x, y) in T:
            up, down = has(x, y - 2), has(x, y + 2)
            left, right = has(x - 2, y), has(x + 2, y)
            self.set(x, y, B(0x1D4 if (up or left) else 0x1D6))
            self.set(x + 1, y, B(0x1D5 if (up or right) else 0x1D7))
            if down:
                self.set(x, y + 1, B(0x1DC))
                self.set(x + 1, y + 1, B(0x1DD))
            else:
                self.set(x, y + 1, B(0x1E4 if left else 0x1E6))
                self.set(x + 1, y + 1, B(0x1E5 if right else 0x1E7))
            if not up:
                tops.append((x, y - 1))
        for (x, y) in tops:
            if y < 0:
                continue
            for i, (g, t) in enumerate(((0x1CE, 0x1C6), (0x1CF, 0x1C7))):
                cur = self.get(x + i, y) & 0x3FF
                if cur == 0x001:
                    self.set(x + i, y, W(g))
                elif cur == 0x00D:
                    self.set(x + i, y, W(t))

    def finish(self):
        self._finish_paths()
        self._finish_trees()
        return self

    def save(self, name, border=None):
        d = os.path.join(ROOT, 'data/layouts', name)
        os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % len(self.b), *self.b))
        border = border or [B(0x1D4), B(0x1D5), B(0x1DC), B(0x1DD)]
        open(os.path.join(d, 'border.bin'), 'wb').write(struct.pack('<4H', *border))
        return d


def register_layout(layout_id, name, w, h, primary, secondary):
    path = os.path.join(ROOT, 'data/layouts/layouts.json')
    data = json.load(open(path))
    entry = {
        'id': layout_id, 'name': name + '_Layout', 'width': w, 'height': h,
        'primary_tileset': primary, 'secondary_tileset': secondary,
        'border_filepath': 'data/layouts/%s/border.bin' % name,
        'blockdata_filepath': 'data/layouts/%s/map.bin' % name,
        'layout_version': 'emerald',
    }
    for i, l in enumerate(data['layouts']):
        if l.get('id') == layout_id:
            data['layouts'][i] = entry
            break
    else:
        data['layouts'].append(entry)
    json.dump(data, open(path, 'w'), indent=2, ensure_ascii=False)
    open(path, 'a').write('\n')
    global _layouts
    _layouts = None
