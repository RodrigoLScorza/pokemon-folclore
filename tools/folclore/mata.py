"""Pokémon: Folclore — Mata Fechada (rota de verdade entre a Rota 2 e a Rota 3).
Rodar depois de build_maps.py e make_events.py:  python3 tools/folclore/mata.py"""
import os, sys, json, copy
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ato45
from ato45 import S, SCRIPTS, TEAMS, gba_text, header, npc, sign, trainer, team, path

SCRIPTS.clear(); TEAMS.clear()
M = 'FolcloreMataFechada'
header(M, 'Mata Fechada: trilha pela mata entre a Rota 2 e a Rota 3, com muito mato alto.',
       on_transition='\tsetflag FLAG_FOLCLORE_TRILHA_OK\n')
sign(M, 'Placa', 'MATA FECHADA|Leste: ROTA 2. Sul: ROTA 3.')
npc(M, 'Curupira', 'Psiu! Você não me viu, tá?|Sou o guardião desta mata. Meus pés virados pra trás confundem quem vem derrubar árvore.|Mas você veio em paz. Siga a trilha e respeite os bichos do mato!')
trainer(M, 'Menino', 'LYLE', 'Peguei um monte de inseto no mato! Quer ver?', 'Meus insetos fugiram!', 'O mato alto daqui é cheio de Pokémon.')
trainer(M, 'Campista', 'JAMES_1', 'Acampar na mata é o melhor treino!', 'Desmontei a barraca...', 'Dizem que um menino de pés virados vive por aqui.')
trainer(M, 'Moca', 'JOSE', 'Me perdi na mata, mas achei uma batalha!', 'Ainda perdida...', 'A saída pra praia fica pro sul.')
S(M, '%s_EventScript_Item::\n\tfinditem ITEM_GREAT_BALL\n\tend\n' % M)
team('LYLE', 'TICO', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', [('Caterpie', 6), ('Weedle', 6), ('Venonat', 7)])
team('JAMES_1', 'RUI', 'Camper', 'Camper', 'Male', 'Male', [('Pidgey', 7), ('Oddish', 8)])
team('JOSE', 'NINA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Shroomish', 8), ('Pikachu', 8)])

if __name__ == '__main__':
    ato45.write_scripts()
    ato45.write_teams()
    p = path('src/folclore_encounters.c'); s = open(p).read()
    if 'MAP_FOLCLORE_MATA_FECHADA' not in s:
        s = s.replace('    { MAP_KEY(MAP_FOLCLORE_ROTA_2), BIOME_MATA, 3, 8 },\n',
                      '    { MAP_KEY(MAP_FOLCLORE_ROTA_2), BIOME_MATA, 3, 8 },\n    { MAP_KEY(MAP_FOLCLORE_MATA_FECHADA), BIOME_MATA, 4, 9 },\n')
        open(p, 'w').write(s)
    p = path('src/data/wild_encounters.json'); d = json.load(open(p))
    grp = [g for g in d['wild_encounter_groups'] if any(e.get('map') == 'MAP_FOLCLORE_ROTA_6' for e in g['encounters'])][0]
    if not any(e.get('map') == 'MAP_FOLCLORE_MATA_FECHADA' for e in grp['encounters']):
        e = copy.deepcopy([e for e in grp['encounters'] if e.get('map') == 'MAP_FOLCLORE_ROTA_2'][0])
        e['map'] = 'MAP_FOLCLORE_MATA_FECHADA'; e['base_label'] = 'gFolcloreMataFechada'
        grp['encounters'].append(e)
        json.dump(d, open(p, 'w'), indent=2, ensure_ascii=False); open(p, 'a').write('\n')
    print('ok')
