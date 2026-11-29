"""Aprende, de mapas do Emerald, qual metatile usar para cada vizinhança
andável/bloqueada, e pinta uma máscara nova com esses tiles (cavernas, serras)."""
import os, struct, json, random
from collections import Counter, defaultdict
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def _layout(lid):
    d = json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))
    for l in d['layouts']:
        if l['id'] == lid:
            return l


def _blocks(lid):
    l = _layout(lid)
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    return list(struct.unpack('<%dH' % (len(raw) // 2), raw)), l['width'], l['height']


def _key(mask, w, h, x, y, r):
    k = []
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            xx, yy = x + dx, y + dy
            k.append(1 if (0 <= xx < w and 0 <= yy < h and mask[yy * w + xx]) else 0)
    return tuple(k)


class Learner:
    def __init__(self, layouts, walkable=None):
        self.t = {2: defaultdict(Counter), 1: defaultdict(Counter)}
        self.walk = Counter(); self.block = Counter()
        for lid in layouts:
            b, w, h = _blocks(lid)
            mask = [walkable(v) if walkable else ((v >> 10) & 3) == 0 for v in b]
            for y in range(h):
                for x in range(w):
                    v = b[y * w + x]
                    for r in (2, 1):
                        self.t[r][(mask[y * w + x],) + _key(mask, w, h, x, y, r)][v] += 1
                    (self.walk if mask[y * w + x] else self.block)[v] += 1

    def paint(self, mask, w, h, seed=1, deny=()):
        rnd = random.Random(seed)
        out = []
        for y in range(h):
            for x in range(w):
                me = mask[y * w + x]
                v = None
                for r in (2, 1):
                    c = self.t[r].get((me,) + _key(mask, w, h, x, y, r))
                    if c:
                        c = Counter({m: n for m, n in c.items() if (m & 0x3FF) not in deny})
                    if c and sum(c.values()) >= (2 if r == 2 else 1):
                        top = c.most_common(3)
                        best = top[0][1]
                        # pequenas variações entre os tiles mais comuns para não ficar repetitivo
                        opts = [m for m, n in top if n * 3 >= best]
                        v = rnd.choice(opts)
                        break
                if v is None:
                    v = [m for m, n in (self.walk if me else self.block).most_common() if (m & 0x3FF) not in deny][0]
                out.append(v)
        return out
