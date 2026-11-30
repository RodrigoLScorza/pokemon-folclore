"""Pokémon: Folclore — tradução automática (inglês -> português) do que sobrou do jogo base.

Usa o modelo Helsinki-NLP/opus-mt-tc-big-en-pt (MarianMT) e um cache em
tools/folclore/traducao_cache.json, para poder parar e continuar.
Nomes de golpes, Pokémon, habilidades e itens ficam como estão.

    python3 tools/folclore/traduzir.py coletar   # mostra quantos textos faltam
    python3 tools/folclore/traduzir.py traduzir SEGUNDOS
    python3 tools/folclore/traduzir.py aplicar
"""
import os, re, sys, json, glob, time, difflib, textwrap

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CACHE = os.path.join(ROOT, 'tools/folclore/traducao_cache.json')
P = lambda *a: os.path.join(ROOT, *a)

ALLOWED = set()
for line in open(P('charmap.txt'), encoding='utf-8'):
    m = re.match(r"^'(.)'\s*=", line)
    if m:
        ALLOWED.add(m.group(1))
ALLOWED |= set(' ')
TROCA = {'–': '-', '—': '-', '"': '“', '«': '“', '»': '”', '´': "'", '`': "'"}

PT_HINT = re.compile(r'ã|õ|ç|você|Você| de | não |Não | é |ê')
GLOSS_POS = [(r'\bBAG\b', 'MOCHILA'), (r'\bLv\.', 'Nv.'), (r'\bsaco\b', 'MOCHILA'), (r'\bSaco\b', 'MOCHILA'),
             (r'\b[OA] (\{PLAYER\})', r'\1'), (r'\b[OA] (\{STR_VAR_\d\})', r'\1'), (r'\bTreinador\b', 'TREINADOR'),
             (r'\bPokémon\b', 'POKéMON'), (r'\bPOKÉMON\b', 'POKéMON')]


def limpa(s):
    s = ''.join(TROCA.get(c, c) for c in s)
    return ''.join(c if (c in ALLOWED or c in '{}') else '' for c in s)


# ---------------------------------------------------------------- coleta
def coletar():
    jobs = {}   # chave -> texto em inglês (uma linha, sem quebras)
    # 1) Pokédex: descrição e categoria
    for f in sorted(glob.glob(P('src/data/pokemon/species_info/*.h'))):
        s = open(f, encoding='utf-8').read()
        for m in re.finditer(r'\.description = COMPOUND_STRING\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)', s):
            txt = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))).replace('\\n', ' ')
            if txt.strip() and not PT_HINT.search(txt):
                jobs['dex|' + txt] = txt
        for m in re.finditer(r'\.categoryName = _\("([^"]+)"\)', s):
            jobs['cat|' + m.group(1)] = m.group(1) + ' Pokémon'
    # 2) Descrições de itens
    s = open(P('src/data/items.h'), encoding='utf-8').read()
    for m in re.finditer(r'\.description = COMPOUND_STRING\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)', s):
        txt = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))).replace('\\n', ' ')
        if len(txt.split()) >= 2 and not PT_HINT.search(txt) and '?' not in txt[:3]:
            jobs['item|' + txt] = txt
    # 3) Frases de src/strings.c (só frases; rótulos curtos ficam no glossário manual)
    s = open(P('src/strings.c'), encoding='utf-8').read()
    for m in re.finditer(r'_\("((?:[^"\\]|\\.)*)"\)', s):
        txt = m.group(1)
        plain = re.sub(r'\\[nlp]', ' ', txt)
        if len(re.findall(r'[a-z]{2,}', re.sub(r'\{[^}]*\}', '', plain))) >= 3 and not PT_HINT.search(plain):
            jobs['str|' + txt] = re.sub(r'\s+', ' ', plain).strip()
    # 4) Textos dos arquivos data/text/*.inc
    for f in sorted(glob.glob(P('data/text/*.inc'))):
        for lab, body in parse_inc(open(f, encoding='utf-8').read()):
            plain = re.sub(r'\\[nlp]', ' ', body).rstrip('$')
            if len(re.findall(r'[a-z]{2,}', re.sub(r'\{[^}]*\}', '', plain))) >= 3 and not PT_HINT.search(plain):
                jobs['inc|' + body] = re.sub(r'\s+', ' ', plain).strip()
    return jobs


def parse_inc(s):
    out = []
    for m in re.finditer(r'^(\w+)::?\n((?:[ \t]*\.string "(?:[^"\\]|\\.)*"\n)+)', s, re.M):
        body = ''.join(re.findall(r'\.string "((?:[^"\\]|\\.)*)"', m.group(2)))
        out.append((m.group(1), body))
    return out


# ---------------------------------------------------------------- tradução
def mask(s):
    toks = []
    def rep(m):
        toks.append(m.group(0)); return 'X%dQ' % (len(toks) - 1)
    return re.sub(r'\{[^}]*\}', rep, s), toks


def unmask(s, toks):
    for i, t in enumerate(toks):
        s = re.sub(r'X\s*%d\s*Q' % i, lambda m: t, s)
    return s


def traduzir(segundos):
    from transformers import MarianMTModel, MarianTokenizer
    name = 'Helsinki-NLP/opus-mt-tc-big-en-pt'
    tok = MarianTokenizer.from_pretrained(name); model = MarianMTModel.from_pretrained(name)
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    jobs = [(k, v) for k, v in coletar().items() if k not in cache]
    print('faltam', len(jobs)); sys.stdout.flush()
    t0 = time.time()
    for i in range(0, len(jobs), 16):
        if time.time() - t0 > segundos:
            break
        batch = jobs[i:i + 16]
        ms = [mask(v) for _, v in batch]
        enc = tok(['>>por<< ' + m[0] for m in ms], return_tensors='pt', padding=True, truncation=True)
        out = model.generate(**enc, num_beams=2, max_new_tokens=256)
        for (k, v), o, m in zip(batch, tok.batch_decode(out, skip_special_tokens=True), ms):
            cache[k] = unmask(o, m[1])
        json.dump(cache, open(CACHE, 'w'), ensure_ascii=False, indent=0)
    print('cache', len(cache), 'restam', max(0, len(jobs) - (i + 16)))


# ---------------------------------------------------------------- aplicar
def pos(txt):
    for a, b in GLOSS_POS:
        txt = re.sub(a, b, txt)
    return limpa(txt).strip()


def wrap(txt, width, max_lines=None):
    lines = textwrap.wrap(txt, width, break_long_words=False, break_on_hyphens=False)
    if max_lines and len(lines) > max_lines:
        return None
    return lines


def fit_dex(txt, name):
    if name and name not in txt:
        words = re.findall(r"[\wéÉ'-]+", txt)
        best = difflib.get_close_matches(name, words, n=1, cutoff=0.6)
        if best:
            txt = txt.replace(best[0], name)
    sents = re.split(r'(?<=[.!?])\s+', txt)
    while sents:
        lines = wrap(' '.join(sents), 44, 4)
        if lines:
            return lines
        sents = sents[:-1]
    return None


def c_lit(lines, sep='\\n'):
    return '\n'.join('            "%s%s"' % (l.replace('"', '“'), sep if i < len(lines) - 1 else '') for i, l in enumerate(lines))


def aplicar():
    cache = json.load(open(CACHE))
    n = {'dex': 0, 'cat': 0, 'item': 0, 'str': 0, 'inc': 0}
    # Pokédex
    for f in sorted(glob.glob(P('src/data/pokemon/species_info/*.h'))):
        s = open(f, encoding='utf-8').read()
        names = [(m.start(), m.group(1)) for m in re.finditer(r'\.speciesName = _\("([^"]+)"\)', s)]
        def nome_antes(p):
            nm = None
            for q, x in names:
                if q < p:
                    nm = x
            return nm
        def rep_desc(m):
            txt = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))).replace('\\n', ' ')
            t = cache.get('dex|' + txt)
            if not t:
                return m.group(0)
            lines = fit_dex(pos(t), nome_antes(m.start()))
            if not lines:
                return m.group(0)
            n['dex'] += 1
            return '.description = COMPOUND_STRING(\n' + c_lit(lines) + ')'
        s = re.sub(r'\.description = COMPOUND_STRING\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)', rep_desc, s)
        def rep_cat(m):
            t = cache.get('cat|' + m.group(1))
            if not t:
                return m.group(0)
            t = re.sub(r'(?i)\bpok[ée]mon\b', '', pos(t)).replace(' de ', ' ').strip(' -')
            t = t[:1].upper() + t[1:]
            if not t or len(t) > 12:
                return m.group(0)
            n['cat'] += 1
            return '.categoryName = _("%s")' % t
        s = re.sub(r'\.categoryName = _\("([^"]+)"\)', rep_cat, s)
        open(f, 'w', encoding='utf-8').write(s)
    # Itens
    p = P('src/data/items.h'); s = open(p, encoding='utf-8').read()
    def rep_item(m):
        lits = re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))
        txt = ''.join(lits).replace('\\n', ' ')
        t = cache.get('item|' + txt)
        if not t:
            return m.group(0)
        width = max(len(l.replace('\\n', '')) for l in lits)
        for w in (width, width + 1, width + 2):
            lines = wrap(pos(t), w, 3)
            if lines:
                n['item'] += 1
                return '.description = COMPOUND_STRING(\n' + c_lit(lines) + ')'
        return m.group(0)
    s = re.sub(r'\.description = COMPOUND_STRING\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)', rep_item, s)
    open(p, 'w', encoding='utf-8').write(s)
    # strings.c
    p = P('src/strings.c'); s = open(p, encoding='utf-8').read()
    def rep_str(m):
        orig = m.group(1)
        t = cache.get('str|' + orig)
        if not t:
            return m.group(0)
        new = rewrap(orig, pos(t))
        if new is None:
            return m.group(0)
        n['str'] += 1
        return '_("%s")' % new
    s = re.sub(r'_\("((?:[^"\\]|\\.)*)"\)', rep_str, s)
    open(p, 'w', encoding='utf-8').write(s)
    # data/text
    for f in sorted(glob.glob(P('data/text/*.inc'))):
        s = open(f, encoding='utf-8').read()
        def rep_inc(m):
            body = ''.join(re.findall(r'\.string "((?:[^"\\]|\\.)*)"', m.group(2)))
            t = cache.get('inc|' + body)
            if not t:
                return m.group(0)
            new = rewrap(body.rstrip('$'), pos(t))
            if new is None:
                return m.group(0)
            n['inc'] += 1
            parts = re.split(r'(\\[nlp])', new + ('$' if body.endswith('$') else ''))
            out, cur = [], ''
            for x in parts:
                cur += x
                if x in ('\\n', '\\l', '\\p'):
                    out.append(cur); cur = ''
            if cur:
                out.append(cur)
            return m.group(1) + ''.join('\t.string "%s"\n' % o.replace('"', '“') for o in out)
        s = re.sub(r'^(\w+::?\n)((?:[ \t]*\.string "(?:[^"\\]|\\.)*"\n)+)', rep_inc, s, flags=re.M)
        open(f, 'w', encoding='utf-8').write(s)
    print(n)


def rewrap(orig, t):
    t = re.sub(r'\{[^}]*\}', lambda m: m.group(0).replace(' ', '\x01'), t)
    r = _rewrap(orig, t)
    return r.replace('\x01', ' ') if r else r


def _rewrap(orig, t):
    """Quebra a tradução do mesmo jeito que o original: largura da maior linha e
    caixas separadas por \\p (o número de caixas pode mudar)."""
    if not re.search(r'\\[nlp]', orig):
        return t if len(t) <= max(len(orig) + 8, 30) else None
    lines = re.split(r'\\[nlp]', orig)
    width = max(len(re.sub(r'\{[^}]*\}', 'XXXXXXX', l)) for l in lines)
    width = max(width, 24)
    words = t.split()
    out, line, nline = [], '', 0
    for w in words:
        vis = lambda x: len(re.sub(r'\{[^}]*\}', 'XXXXXXX', x))
        if line and vis(line + ' ' + w) > width:
            out.append(line); line = w
        else:
            line = (line + ' ' + w) if line else w
    if line:
        out.append(line)
    res = ''
    for i, l in enumerate(out):
        if i == 0:
            res = l
        else:
            res += ('\\n' if i % 2 == 1 else '\\p') + l
    return res


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'coletar':
        j = coletar()
        from collections import Counter
        print(Counter(k.split('|')[0] for k in j))
    elif cmd == 'traduzir':
        traduzir(int(sys.argv[2]))
    elif cmd == 'aplicar':
        aplicar()
