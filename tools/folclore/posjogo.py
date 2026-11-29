"""Pokémon: Folclore — pendências e pós-jogo (Lendas de Pindorama).

Rodar da raiz do projeto, DEPOIS de build_maps.py e make_events.py:
    python3 tools/folclore/posjogo.py
"""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ato45
from ato45 import S, SCRIPTS, TEAMS, gba_text, header, npc, sign, trainer, team, gym, path

SCRIPTS.clear()
TEAMS.clear()


def pos(mapname, script):
    m = json.load(open(path('data/maps', mapname, 'map.json')))
    for o in m['object_events']:
        if o['script'] == script:
            return o['x'], o['y']
    raise KeyError(script)


# ---------------------------------------------------------------- altares
ALTAR = ['''@ Pokémon: Folclore — altares das Lendas de Pindorama (pós-jogo).
@ VAR_0x8004 = grupo do lugar (ver include/folclore_lendas.h).

Folclore_EventScript_Altar::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Folclore_EventScript_AltarAntes
Folclore_EventScript_AltarLiberado::
	special Folclore_ProximaLenda
	goto_if_eq VAR_RESULT, 1, Folclore_EventScript_AltarVazio
	goto_if_eq VAR_RESULT, 2, Folclore_EventScript_AltarHora
	goto_if_eq VAR_RESULT, 3, Folclore_EventScript_AltarPaginas
	bufferspeciesname STR_VAR_1, VAR_0x8005
	msgbox Folclore_Text_AltarAparece, MSGBOX_DEFAULT
	closemessage
	special Folclore_PrepararLenda
	playmoncry VAR_0x8005, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

Folclore_EventScript_AltarAntes::
	msgbox Folclore_Text_AltarAntes, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarVazio::
	msgbox Folclore_Text_AltarVazio, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarHora::
	msgbox Folclore_Text_AltarHora, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarPaginas::
	msgbox Folclore_Text_AltarPaginas, MSGBOX_DEFAULT
	release
	end
''']
for g in range(16):
    ALTAR.append('Folclore_EventScript_Altar%d::\n\tsetvar VAR_0x8004, %d\n\tgoto Folclore_EventScript_Altar\n' % (g, g))
ALTAR.append(gba_text('Folclore_Text_AltarAntes', 'Uma pedra antiga, cheia de desenhos. Dá pra sentir uma presença forte aqui...|Talvez ela só apareça para um campeão.'))
ALTAR.append(gba_text('Folclore_Text_AltarAparece', 'A pedra brilha e o ar fica pesado...|{STR_VAR_1} apareceu!'))
ALTAR.append(gba_text('Folclore_Text_AltarVazio', 'A pedra está quieta. As lendas deste lugar já estão com você.'))
ALTAR.append(gba_text('Folclore_Text_AltarHora', 'A pedra está fria. Dizem que aqui as lendas só aparecem nas noites de sexta-feira.'))
ALTAR.append(gba_text('Folclore_Text_AltarPaginas', 'Ainda falta registrar mais Pokémon. A cada 25 espécies capturadas, uma nova lenda aparece.'))

# ---------------------------------------------------------------- ginásio da Iracema
gym('FolcloreCidadeIpe_Gym', 'BRAWLY_1', 'FLAG_DEFEATED_DEWFORD_GYM', 'FLAG_BADGE02_GET', 2, 'ITEM_TM_BULK_UP', 'FLAG_RECEIVED_TM_BULK_UP',
    'Eu sou IRACEMA, líder do ginásio da CIDADE IPÊ!|Meus Pokémon voam com o vento do mar desde que eu era pequena.|Quer a insígnia? Então mostre que aguenta uma rajada!',
    'Que vento forte o seu! Você me derrubou.', 'INSÍGNIA BRISA da IRACEMA',
    'Com a INSÍGNIA BRISA, os Pokémon até o nível 30 te obedecem.|E leve também esta MÁQUINA TÉCNICA.',
    'É o FORTALECER. Ele aumenta o Ataque e a Defesa de quem usa.|Agora a SCORZA libera o seu estágio de campo. Boa viagem!',
    'Os ventos de Pindorama vão te levar longe.',
    'E aí, {PLAYER}! Pronto para o primeiro ginásio?|A IRACEMA treina Pokémon VOADORES. ELÉTRICO e PEDRA vão bem contra eles!',
    [('Bia', 'JOCELYN', 'Meus pássaros voam mais rápido que você!', 'Caí do galho!', 'Siga pelas pontas das colunas.'),
     ('Joca', 'TAKAO', 'O vento está a meu favor!', 'Mudou o vento...', 'A IRACEMA nunca perdeu uma rajada.'),
     ('Beto', 'BRENDEN', 'Último antes da líder! Voa, voa!', 'Pousei...', 'Boa sorte com a IRACEMA!')])
SCRIPTS['FolcloreCidadeIpe_Gym'][0] = SCRIPTS['FolcloreCidadeIpe_Gym'][0].replace(
    'FolcloreCidadeIpe_Gym_MapScripts::', '@ Pokémon: Folclore — ginásio 1 (Voador), líder Iracema, na Cidade Ipê.\n\nFolcloreCidadeIpe_Gym_MapScripts::')

# ---------------------------------------------------------------- Rota 2: 1ª viagem do Celebi
CELEBI1 = '''
FolcloreRota2_OnTransition:
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	end

@ 1ª viagem do Celebi: um brilho leva o jogador ao passado da mata.
FolcloreRota2_EventScript_Celebi::
	lockall
	clearflag FLAG_HIDE_FOLCLORE_PASSADO
	addobject LOCALID_FOLCLORE_CELEBI_R2
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox FolcloreRota2_Text_CelebiBrilho, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_FOLCLORE_CELEBI_R2
	msgbox FolcloreRota2_Text_CelebiVisao, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_WHITE
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	msgbox FolcloreRota2_Text_CelebiVolta, MSGBOX_DEFAULT
	setvar VAR_FOLCLORE_CELEBI, 1
	releaseall
	end
''' + gba_text('FolcloreRota2_Text_CelebiBrilho', 'Um brilho verde passa voando entre as árvores...|Uma criaturinha olha pra você e some num clarão!') + \
    gba_text('FolcloreRota2_Text_CelebiVisao', 'Por um instante, você vê a mata de outro tempo: homens derrubando árvores...|...e um menino de pés virados pra trás espantando todos com um assobio. É o CURUPIRA!') + \
    gba_text('FolcloreRota2_Text_CelebiVolta', 'O brilho some. Tudo voltou ao normal.|Que visão foi aquela? Melhor contar pra DRA. JACIRA depois...')


def patch_rota2():
    p = path('data/maps/FolcloreRota2/scripts.inc')
    s = open(p).read()
    if 'FolcloreRota2_EventScript_Celebi::' in s:
        return
    s = s.replace('FolcloreRota2_MapScripts::\n\t.byte 0\n',
                  'FolcloreRota2_MapScripts::\n\tmap_script MAP_SCRIPT_ON_TRANSITION, FolcloreRota2_OnTransition\n\t.byte 0\n', 1)
    s += CELEBI1
    open(p, 'w').write(s)


# ---------------------------------------------------------------- barcos, torre, lendas da Scorza
def barco(mapname, label, pergunta, destino, x, y, so_campeao=False):
    lines = ['%s_EventScript_%s::' % (mapname, label), '\tlock', '\tfaceplayer']
    if so_campeao:
        lines.append('\tgoto_if_unset FLAG_SYS_GAME_CLEAR, %s_EventScript_%sFechado' % (mapname, label))
    lines += ['\tmsgbox %s_Text_%s, MSGBOX_YESNO' % (mapname, label),
              '\tgoto_if_eq VAR_RESULT, NO, %s_EventScript_%sNao' % (mapname, label),
              '\tcloseMessage'.replace('closeMessage', 'closemessage'),
              '\twarp %s, %d, %d' % (destino, x, y), '\twaitstate', '\trelease', '\tend', '',
              '%s_EventScript_%sNao::' % (mapname, label), '\trelease', '\tend', '']
    if so_campeao:
        lines += ['%s_EventScript_%sFechado::' % (mapname, label), '\tmsgbox %s_Text_%sFechado, MSGBOX_DEFAULT' % (mapname, label),
                  '\trelease', '\tend', '']
        S(mapname, gba_text('%s_Text_%sFechado' % (mapname, label), 'O mar até lá é bravo demais. Só levo campeões da LIGA!'))
    S(mapname, '\n'.join(lines))
    S(mapname, gba_text('%s_Text_%s' % (mapname, label), pergunta))


bx, by_ = pos('FolcloreIlhaGrande', 'FolcloreIlhaGrande_EventScript_Barqueiro')
rx, ry = pos('FolcloreRota3', 'FolcloreRota3_EventScript_Barqueiro')
sx, sy = pos('FolcloreIlhaSaci', 'FolcloreIlhaSaci_EventScript_Barqueiro')
px, py = pos('FolclorePlanalto', 'FolclorePlanalto_EventScript_Barqueiro')

EXTRA_ROTA3 = []
barco('FolcloreRota3', 'Barqueiro', 'Quer ir pra ILHA GRANDE? Lá tem praia, mergulho e Pokémon de água raros!',
      'MAP_FOLCLORE_ILHA_GRANDE', bx, by_ - 1)
barco('FolclorePlanalto', 'Barqueiro', 'Quer ir pra ILHA DO SACI? Lá venta tanto que até o redemoinho tem dono!',
      'MAP_FOLCLORE_ILHA_SACI', sx, sy - 1, so_campeao=True)

M = 'FolcloreIlhaGrande'
header(M, 'Ilha Grande (área opcional): praias e Pokémon de água; Kyogre e Lugia depois da Liga.')
barco(M, 'Barqueiro', 'Quer voltar pra ROTA 3?', 'MAP_FOLCLORE_ROTA_3', rx, ry + 1)
trainer(M, 'Mergulhador', 'PARKER', 'Mergulhei até o fundo e achei um treinador!', 'Afoguei a vitória.', 'Nas tempestades, dizem que algo enorme nada perto da ilha.')
trainer(M, 'Banhista', 'GEORGE', 'Sol, mar e batalha!', 'Torrei no sol.', 'Que lugar lindo, né?')
team('PARKER', 'MARINHO', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer', [('Lanturn', 46), ('Corsola', 46), ('Mantine', 47)])
team('GEORGE', 'LARA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Pelipper', 46), ('Vaporeon', 47)])

M = 'FolcloreIlhaSaci'
header(M, 'Ilha do Saci (pós-jogo): o redemoinho, Tornadus, Landorus e Enamorus.')
barco(M, 'Barqueiro', 'Quer voltar pro PLANALTO DAS LENDAS?', 'MAP_FOLCLORE_PLANALTO', px, py + 1)
npc(M, 'Menino', 'Você viu um redemoinho passar? Era o SACI! Ele roubou meu chapéu e saiu rindo!|Dizem que três forças do vento moram nesta ilha.')

M = 'FolclorePlanalto'
S(M, '''FolclorePlanalto_EventScript_Torre::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FolclorePlanalto_EventScript_TorreFechada
	msgbox FolclorePlanalto_Text_Torre, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolclorePlanalto_EventScript_TorreNao
	closemessage
	special StartFolcloreTowerDungeon
	waitstate
	goto_if_eq VAR_RESULT, FALSE, FolclorePlanalto_EventScript_TorreNao
	msgbox FolclorePlanalto_Text_TorreTopo, MSGBOX_DEFAULT
	setvar VAR_0x8004, 14
	goto Folclore_EventScript_AltarLiberado

FolclorePlanalto_EventScript_TorreFechada::
	msgbox FolclorePlanalto_Text_TorreFechada, MSGBOX_DEFAULT
FolclorePlanalto_EventScript_TorreNao::
	release
	end
''')
S(M, gba_text(M + '_Text_Torre', 'Sou o guardião da TORRE DO TEMPO. São 20 andares que mudam a cada visita.|No topo, as eras do passado mostram uma lenda. Quer subir?'))
S(M, gba_text(M + '_Text_TorreTopo', 'Você chegou ao topo da TORRE DO TEMPO! Uma era do passado se abre diante de você...'))
S(M, gba_text(M + '_Text_TorreFechada', 'A TORRE DO TEMPO só abre para o campeão da LIGA.'))

M = 'FolcloreScorza1F'
S(M, '''FolcloreScorza1F_EventScript_Lendas::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FolcloreScorza1F_EventScript_LendasAntes
	msgbox FolcloreScorza1F_Text_Lendas, MSGBOX_DEFAULT
	setvar VAR_0x8004, 15
	goto Folclore_EventScript_AltarLiberado

FolcloreScorza1F_EventScript_LendasAntes::
	msgbox FolcloreScorza1F_Text_LendasAntes, MSGBOX_DEFAULT
	release
	end
''')
S(M, gba_text(M + '_Text_Lendas', 'Campeão! Eu cuido do CADERNO DE LENDAS da SCORZA.|Cada lugar de Pindorama tem uma pedra antiga onde as lendas aparecem.|E a cada 25 espécies que você registrar, eu abro o caminho de uma ilha secreta. Vamos ver...'))
S(M, gba_text(M + '_Text_LendasAntes', 'Estou montando o CADERNO DE LENDAS da SCORZA. Volte quando for campeão da LIGA!'))

M = 'FolcloreUsina'
npc(M, 'Lacrado', 'Esta escada desce pra uma parte da usina que ninguém conhece.|Está lacrada. Só a SCORZA pode abrir, depois que a LIGA tiver um novo campeão.')

M = 'FolcloreLaboratorio'
header(M, 'Laboratório Abandonado (pós-jogo): o projeto secreto do Doutor Vaz.')
npc(M, 'Pesquisador', 'A SCORZA me mandou estudar este lugar. Era o laboratório secreto do DOUTOR VAZ.|Leia os diários. O que ele fez aqui é assustador.')
sign(M, 'Diario1', 'DIÁRIO DO DR. VAZ, PÁGINA 1|Consegui um fio de cabelo do MEW tirado do cofre da SCORZA. Eles nem perceberam.')
sign(M, 'Diario2', 'DIÁRIO DO DR. VAZ, PÁGINA 2|O clone cresce rápido demais. É forte, mas não tem alma. Como o CORPO-SECO da lenda.')
sign(M, 'Diario3', 'DIÁRIO DO DR. VAZ, PÁGINA 3|Ele quebrou o tanque. Nem o céu nem a terra o aceitam. Vou chamar meu grupo de CORPO-SECO.')
sign(M, 'Diario4', 'DIÁRIO DO DR. VAZ, PÁGINA 4|Se o MEW original o encontrar, talvez ele se acalme. Talvez...')

M = 'FolcloreLagoaEscura'
header(M, 'Lagoa Escura (área opcional): Darkrai e Cresselia nas noites de sexta, depois da Liga.')
sign(M, 'Placa', 'LAGOA ESCURA|Leste: ROTA 9')
npc(M, 'Contador', 'Senta que eu conto do LOBISOMEM. Na sexta de lua cheia, o sétimo filho vira bicho...|E nessas noites a lagoa fica preta como piche. Tem quem veja um pesadelo andando sobre a água.')
trainer(M, 'Bruxa', 'CHARLIE', 'Hi hi hi! A lagoa é minha!', 'Minha poção desandou!', 'Volte numa sexta à noite... se tiver coragem.')
team('CHARLIE', 'DINA', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious', [('Haunter', 28), ('Misdreavus', 29), ('Mightyena', 29)])

ENCOUNTERS = [('MAP_FOLCLORE_LAGOA_ESCURA', 'BIOME_VALE', 26, 32), ('MAP_FOLCLORE_ILHA_GRANDE', 'BIOME_LITORAL', 45, 55),
              ('MAP_FOLCLORE_ILHA_SACI', 'BIOME_MATA', 55, 62), ('MAP_FOLCLORE_PLANALTO', 'BIOME_CAMPO', 55, 65)]


def main():
    open(path('data/scripts/folclore_lendas.inc'), 'w').write('\n'.join(ALTAR))
    ev = open(path('data/event_scripts.s')).read()
    if 'folclore_lendas.inc' not in ev:
        ev = ev.replace('\t.include "data/maps/FolcloreBrasaAlta_Gym/scripts.inc"\n',
                        '\t.include "data/maps/FolcloreBrasaAlta_Gym/scripts.inc"\n\t.include "data/scripts/folclore_lendas.inc"\n')
        open(path('data/event_scripts.s'), 'w').write(ev)
    # mapas que já tinham scripts: acrescenta no fim
    for name in ['FolcloreRota3', 'FolclorePlanalto', 'FolcloreScorza1F', 'FolcloreUsina']:
        p = path('data/maps', name, 'scripts.inc')
        s = open(p).read()
        marker = '@ --- pós-jogo ---\n'
        if marker in s:
            s = s[:s.index(marker)]
        s += marker + '\n'.join(SCRIPTS.pop(name))
        open(p, 'w').write(s)
    ato45.write_scripts()
    ato45.write_teams()
    patch_rota2()
    ato45.ENCOUNTERS[:] = ENCOUNTERS
    p = path('src/folclore_encounters.c'); s = open(p).read()
    anchor = '    { MAP_KEY(MAP_FOLCLORE_ROTA_11), BIOME_CANAVIAL, 28, 34 },\n'
    add = ''.join('    { MAP_KEY(%s), %s, %d, %d },\n' % e for e in ENCOUNTERS if e[0] not in s)
    s = s.replace(anchor, anchor + add); open(p, 'w').write(s)
    import copy
    p = path('src/data/wild_encounters.json'); d = json.load(open(p))
    grp = [g for g in d['wild_encounter_groups'] if any(e.get('map') == 'MAP_FOLCLORE_ROTA_6' for e in g['encounters'])][0]
    base = [e for e in grp['encounters'] if e.get('map') == 'MAP_FOLCLORE_ROTA_6'][0]
    for mp, *_ in ENCOUNTERS[:3]:
        if any(e.get('map') == mp for e in grp['encounters']):
            continue
        e = copy.deepcopy(base); e['map'] = mp
        e['base_label'] = 'gFolclore' + ''.join(w.capitalize() for w in mp[len('MAP_FOLCLORE_'):].split('_'))
        grp['encounters'].append(e)
    json.dump(d, open(p, 'w'), indent=2, ensure_ascii=False); open(p, 'a').write('\n')
    print('ok')


if __name__ == '__main__':
    main()
