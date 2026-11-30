"""Pokémon: Folclore — curva de níveis.

Selvagens: faixa por mapa, subindo de um ginásio para o outro.
Treinadores: o time é deslocado (mantendo a diferença entre os Pokémon) para o
Pokémon mais forte ficar perto do topo da faixa do mapa. O modo Difícil ainda soma
+2 em batalha contra treinadores.
Rodar da raiz:  python3 tools/folclore/niveis.py
"""
import os, re, glob
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

# Ases dos ginásios (sem o +2): 15, 18, 24, 29, 36, 42, 48, 54; Liga 58 a 65.
FAIXAS = {
    'ROTA_1': (3, 7),
    'ROTA_2': (11, 15), 'MATA_FECHADA': (12, 16), 'ROTA_3': (13, 17),
    'ROTA_4': (16, 20), 'ROTA_5': (18, 22),
    'ROTA_6': (21, 25), 'GRUTA_SUMIDOURO': (22, 26), 'ROTA_7': (24, 28),
    'ROTA_8': (27, 31), 'ROTA_9': (29, 33), 'LAGOA_ESCURA': (30, 34),
    'ROTA_10': (33, 37), 'ROTA_11': (35, 39),
    'ROTA_12': (38, 42), 'MONTE_BRASA': (39, 43), 'ROTA_13': (41, 45),
    'ROTA_14': (44, 48), 'CAVERNA_MAPINGUARI': (45, 49), 'ROTA_15': (47, 51),
    'ROTA_16': (50, 54), 'SANTUARIO': (51, 55), 'ROTA_17': (53, 57),
    'ILHA_GRANDE': (55, 62), 'ILHA_SACI': (60, 66), 'PLANALTO': (58, 66),
}
# Mapas sem mato: usam a faixa do lugar mais próximo na história.
MAPA_PARA_FAIXA = {
    'FolcloreUsina': 'ROTA_8', 'FolcloreCidadeJaci': 'ROTA_15', 'FolcloreLaboratorio': 'ILHA_SACI',
}
# Treinadores que ficam acima da faixa (rival e chefes do Corpo-Seco): topo + bônus.
ESPECIAIS = {
    'MAY_ROUTE_103_TREECKO': 2, 'MAY_ROUTE_103_TORCHIC': 2, 'MAY_ROUTE_103_MUDKIP': 2,
    'MAY_ROUTE_110_TREECKO': 3, 'MAY_ROUTE_119_TREECKO': 3, 'MAY_LILYCOVE_TREECKO': 3, 'BRENDAN_LILYCOVE_TREECKO': 3,
    'SHELLY_WEATHER_INSTITUTE': 3, 'SHELLY_SEAFLOOR_CAVERN': 3, 'TABITHA_MOSSDEEP': 3, 'TABITHA_MT_CHIMNEY': 3, 'ARCHIE': 5,
}
FIXOS = {'BRAWLY_1', 'ROXANNE_1', 'WATTSON_1', 'FLANNERY_1', 'WINONA_1', 'NORMAN_1', 'TATE_AND_LIZA_1', 'JUAN_1',
         'SIDNEY', 'PHOEBE', 'GLACIA', 'DRAKE', 'WALLACE'}
LIDER_DO_GINASIO = {'FolcloreCidadeIpe_Gym': 'BRAWLY_1', 'FolcloreVilaMare_Gym': 'ROXANNE_1', 'FolclorePequizal_Gym': 'WATTSON_1',
                    'FolcloreCidadeTupa_Gym': 'FLANNERY_1', 'FolcloreVilaCandeia_Gym': 'WINONA_1', 'FolcloreBrasaAlta_Gym': 'NORMAN_1',
                    'FolcloreItapua_Gym': 'TATE_AND_LIZA_1', 'FolcloreCidadeJaci_Gym': 'JUAN_1'}


def key_of(mapname):
    if mapname in MAPA_PARA_FAIXA:
        return MAPA_PARA_FAIXA[mapname]
    k = re.sub(r'(?<!^)(?=[A-Z])|(?<=[a-z])(?=\d)', '_', mapname[len('Folclore'):]).upper()
    return k if k in FAIXAS else None


def main():
    party_p = os.path.join(ROOT, 'src/data/trainers.party')
    party = open(party_p).read()

    def levels(tid):
        m = re.search(r'=== TRAINER_%s ===\n(.*?)(?=\n=== |\Z)' % tid, party, re.S)
        return [int(x) for x in re.findall(r'^Level: (\d+)', m.group(1), re.M)] if m else []

    def set_top(tid, top):
        nonlocal party
        m = re.search(r'=== TRAINER_%s ===\n(.*?)(?=\n=== |\Z)' % tid, party, re.S)
        lv = [int(x) for x in re.findall(r'^Level: (\d+)', m.group(1), re.M)]
        if not lv:
            return
        delta = top - max(lv)
        block = re.sub(r'^Level: (\d+)', lambda mm: 'Level: %d' % max(2, min(100, int(mm.group(1)) + delta)), m.group(1), flags=re.M)
        party = party[:m.start(1)] + block + party[m.end(1):]

    mudou = []
    for f in sorted(glob.glob(os.path.join(ROOT, 'data/maps/Folclore*/scripts.inc'))):
        mapname = os.path.basename(os.path.dirname(f))
        tids = []
        for t in re.findall(r'trainerbattle_\w+ TRAINER_([A-Z0-9_]+)', open(f).read()):
            if t not in tids:
                tids.append(t)
        if mapname in LIDER_DO_GINASIO:
            ace = max(levels(LIDER_DO_GINASIO[mapname]))
            for t in tids:
                if t not in FIXOS:
                    set_top(t, ace - 3); mudou.append((mapname, t, ace - 3))
            continue
        k = key_of(mapname)
        if not k:
            continue
        lo, hi = FAIXAS[k]
        for t in tids:
            if t in FIXOS:
                continue
            top = hi - 1 + ESPECIAIS.get(t, 0)
            set_top(t, top); mudou.append((mapname, t, top))
    open(party_p, 'w').write(party)

    enc_p = os.path.join(ROOT, 'src/folclore_encounters.c')
    s = open(enc_p).read()
    for k, (lo, hi) in FAIXAS.items():
        s = re.sub(r'(\{ MAP_KEY\(MAP_FOLCLORE_%s\), BIOME_\w+, )\d+, \d+( \})' % k, r'\g<1>%d, %d\2' % (lo, hi), s)
    open(enc_p, 'w').write(s)
    for m in mudou:
        print(*m)


if __name__ == '__main__':
    main()
