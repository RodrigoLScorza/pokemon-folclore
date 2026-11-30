"""Atos 4 e 5 do Pokémon: Folclore — do Monte Brasa até a Liga e o final.

Gera os scripts.inc dos mapas novos, os times dos treinadores, os encontros e o
resto das ligações (flags, pontos de cura, includes). Os mapas (desenho) ficam em
build_maps.py e os eventos (pessoas, portas, conexões) em make_events.py.
Rodar da raiz do projeto: python3 tools/folclore/ato45.py
"""
import json, os, re, copy

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def path(*p):
    return os.path.join(ROOT, *p)


# ---------------------------------------------------------------- textos
def gba_text(label, text):
    """Quebra um texto em linhas de até 30 caracteres no formato .string do GBA.
    Parágrafos separados por '|' viram \\p (nova caixa)."""
    out = [label + ':']
    paras = text.split('|')
    for pi, para in enumerate(paras):
        words = para.strip().split()
        lines, cur = [], ''
        for w in words:
            if len(cur) + len(w) + (1 if cur else 0) > 30:
                lines.append(cur); cur = w
            else:
                cur = (cur + ' ' + w) if cur else w
        if cur:
            lines.append(cur)
        for li, line in enumerate(lines):
            last_line = li == len(lines) - 1
            last_para = pi == len(paras) - 1
            if last_line:
                end = '$' if last_para else '\\p'
            else:
                end = '\\n' if li == 0 else '\\l'
            out.append('\t.string "%s%s"' % (line.replace('"', '\\"'), end))
    return '\n'.join(out) + '\n'


# ---------------------------------------------------------------- times
TEAMS = []   # (id, nome, classe, pic, gênero, música, [(espécie, nível)], itens, iv)


def team(tid, name, cls, pic, gender, music, mons, items=None, iv=10):
    TEAMS.append((tid, name, cls, pic, gender, music, mons, items, iv))


def write_teams():
    p = path('src/data/trainers.party')
    s = open(p).read()
    for tid, name, cls, pic, gender, music, mons, items, iv in TEAMS:
        hdr = "=== TRAINER_%s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\n" % (tid, name, cls, pic, gender, music)
        if items:
            hdr += "Items: %s\n" % items
        hdr += "Double Battle: No\nAI: Basic Trainer\n"
        body = ''.join("\n%s\nLevel: %d\nIVs: %d HP / %d Atk / %d Def / %d SpA / %d SpD / %d Spe\n" % (sp, lv, iv, iv, iv, iv, iv, iv) for sp, lv in mons)
        m = re.search(r"=== TRAINER_%s ===\n.*?(?=\n=== )" % tid, s, re.S)
        assert m, tid
        s = s[:m.start()] + hdr + body.rstrip('\n') + '\n' + s[m.end():]
    open(p, 'w').write(s)


# ---------------------------------------------------------------- scripts
SCRIPTS = {}   # nome do mapa -> lista de pedaços


def S(mapname, text):
    SCRIPTS.setdefault(mapname, []).append(text)


def header(mapname, comment, on_transition=None, frame=None):
    lines = ['@ Pokémon: Folclore — ' + comment, '', mapname + '_MapScripts::']
    if on_transition:
        lines.append('\tmap_script MAP_SCRIPT_ON_TRANSITION, %s_OnTransition' % mapname)
    lines.append('\t.byte 0\n')
    if on_transition:
        lines.append('%s_OnTransition:\n%s\tend\n' % (mapname, on_transition))
    S(mapname, '\n'.join(lines))


def npc(mapname, name, text):
    S(mapname, '%s_EventScript_%s::\n\tmsgbox %s_Text_%s, MSGBOX_NPC\n\tend\n' % (mapname, name, mapname, name))
    S(mapname, gba_text('%s_Text_%s' % (mapname, name), text))


def sign(mapname, name, text):
    S(mapname, '%s_EventScript_%s::\n\tmsgbox %s_Text_%s, MSGBOX_SIGN\n\tend\n' % (mapname, name, mapname, name))
    S(mapname, gba_text('%s_Text_%s' % (mapname, name), text))


def trainer(mapname, name, tid, intro, defeat, after):
    S(mapname, ('%(m)s_EventScript_%(n)s::\n'
                '\ttrainerbattle_single TRAINER_%(t)s, %(m)s_Text_%(n)sIntro, %(m)s_Text_%(n)sDerrota\n'
                '\tmsgbox %(m)s_Text_%(n)sDepois, MSGBOX_AUTOCLOSE\n\tend\n') % dict(m=mapname, n=name, t=tid))
    S(mapname, gba_text('%s_Text_%sIntro' % (mapname, name), intro))
    S(mapname, gba_text('%s_Text_%sDerrota' % (mapname, name), defeat))
    S(mapname, gba_text('%s_Text_%sDepois' % (mapname, name), after))


def caio(mapname, tid, local, flag, var_next, intro, defeat, after):
    S(mapname, ('%(m)s_EventScript_Caio::\n'
                '\tlockall\n'
                '\tapplymovement %(l)s, Common_Movement_ExclamationMark\n'
                '\tplayse SE_PIN\n'
                '\twaitmovement 0\n'
                '\tmsgbox %(m)s_Text_CaioIntro, MSGBOX_DEFAULT\n'
                '\tclosemessage\n'
                '\ttrainerbattle_no_intro TRAINER_%(t)s, %(m)s_Text_CaioDerrota\n'
                '\tmsgbox %(m)s_Text_CaioDepois, MSGBOX_DEFAULT\n'
                '\tclosemessage\n'
                '\tfadescreen FADE_TO_BLACK\n'
                '\tremoveobject %(l)s\n'
                '\tsetflag %(f)s\n'
                '\tsetvar VAR_FOLCLORE_CAIO, %(v)d\n'
                '\taddvar VAR_FOLCLORE_PROGRESS, 1\n'
                '\tfadescreen FADE_FROM_BLACK\n'
                '\treleaseall\n\tend\n\n'
                '%(m)s_EventScript_CaioFala::\n\tmsgbox %(m)s_Text_CaioIntro, MSGBOX_NPC\n\tend\n')
      % dict(m=mapname, t=tid, l=local, f=flag, v=var_next))
    S(mapname, gba_text(mapname + '_Text_CaioIntro', intro))
    S(mapname, gba_text(mapname + '_Text_CaioDerrota', defeat))
    S(mapname, gba_text(mapname + '_Text_CaioDepois', after))


def gym(mapname, leader_tid, defeated_flag, badge_flag, badge_num, tm, tm_flag, intro, defeat, badge_name, info, tm_text, after, guide, gym_trainers):
    S(mapname, ('%(m)s_MapScripts::\n\t.byte 0\n\n'
                '%(m)s_EventScript_Lider::\n'
                '\ttrainerbattle_single TRAINER_%(t)s, %(m)s_Text_LiderIntro, %(m)s_Text_LiderDerrota, %(m)s_EventScript_LiderVencido, NO_MUSIC\n'
                '\tgoto_if_unset %(tf)s, %(m)s_EventScript_DarTM\n'
                '\tmsgbox %(m)s_Text_LiderDepois, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                '%(m)s_EventScript_LiderVencido::\n'
                '\tmessage %(m)s_Text_RecebeuInsignia\n\twaitmessage\n'
                '\tcall Common_EventScript_PlayGymBadgeFanfare\n'
                '\tmsgbox %(m)s_Text_InsigniaInfo, MSGBOX_DEFAULT\n'
                '\tsetflag %(df)s\n\tsetflag %(bf)s\n\taddvar VAR_FOLCLORE_PROGRESS, 1\n'
                '\tsetvar VAR_0x8008, %(bn)d\n\tcall Common_EventScript_SetGymTrainers\n'
                '\tgiveitem %(tm)s\n\tsetflag %(tf)s\n'
                '\tmsgbox %(m)s_Text_ExplicaTM, MSGBOX_DEFAULT\n\trelease\n\tend\n\n'
                '%(m)s_EventScript_DarTM::\n\tgiveitem %(tm)s\n'
                '\tgoto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull\n'
                '\tsetflag %(tf)s\n\tmsgbox %(m)s_Text_ExplicaTM, MSGBOX_DEFAULT\n\trelease\n\tend\n')
      % dict(m=mapname, t=leader_tid, df=defeated_flag, bf=badge_flag, bn=badge_num, tm=tm, tf=tm_flag))
    S(mapname, gba_text(mapname + '_Text_LiderIntro', intro))
    S(mapname, gba_text(mapname + '_Text_LiderDerrota', defeat))
    S(mapname, gba_text(mapname + '_Text_RecebeuInsignia', '{PLAYER} recebeu a ' + badge_name + '.'))
    S(mapname, gba_text(mapname + '_Text_InsigniaInfo', info))
    S(mapname, gba_text(mapname + '_Text_ExplicaTM', tm_text))
    S(mapname, gba_text(mapname + '_Text_LiderDepois', after))
    npc(mapname, 'Guia', guide)
    for name, tid, intro, d, a in gym_trainers:
        trainer(mapname, name, tid, intro, d, a)


def pc_and_mart(city, heal, nurse_local, mart_items=None):
    src = open(path('data/maps/FolclorePequizal_PokemonCenter_1F/scripts.inc')).read()
    src = src.replace('FolclorePequizal_PokemonCenter_1F', city + '_PokemonCenter_1F')
    src = src.replace('HEAL_LOCATION_FOLCLORE_PEQUIZAL', heal).replace('LOCALID_FOLCLORE_PEQUIZAL_NURSE', nurse_local)
    src = src.replace('do Pequizal', '')
    SCRIPTS[city + '_PokemonCenter_1F'] = [src]
    if mart_items:
        items = ''.join('\t.2byte %s\n' % i for i in mart_items)
        SCRIPTS[city + '_Mart'] = ['''@ Pokémon: Folclore — loja.

%(c)s_Mart_MapScripts::
	.byte 0

%(c)s_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart %(c)s_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
%(c)s_Mart_Pokemart:
%(i)s	pokemartlistend
''' % dict(c=city, i=items)]


# ================================================================ Monte Brasa / Rota 12
header('FolcloreBrasaAlta_Bombeiros', 'x')  # placeholder (não usado)
SCRIPTS.pop('FolcloreBrasaAlta_Bombeiros')

M = 'FolcloreRota12'
header(M, 'Rota 12: caatinga. O Monte Brasa fica ao lado; terceira batalha contra o Caio.')
sign(M, 'Placa', 'ROTA 12 - CAATINGA|Sul: BRASA ALTA. Ao leste: MONTE BRASA.')
npc(M, 'Bloqueio', 'Daqui ninguém passa! O chefe está acordando a serpente de fogo lá no vulcão!')
trainer(M, 'Vaqueira', 'SAWYER_1', 'Na caatinga só sobrevive quem é forte!', 'Murchei...', 'O MONTE BRASA está roncando desde ontem.')
trainer(M, 'Sertanejo', 'GABRIELLE_1', 'Sol de rachar e batalha pra esquentar!', 'Que calor de derrota!', 'Tem gente de roupa escura subindo o vulcão.')
caio(M, 'MAY_ROUTE_119_TREECKO', 'LOCALID_FOLCLORE_CAIO_R12', 'FLAG_HIDE_FOLCLORE_CAIO_R12', 3,
     'CAIO: {PLAYER}! Você acalmou o BOITATÁ?! Todo mundo está falando disso!|Mas a batalha de hoje é minha. Eu treinei na caatinga inteirinha!',
     'Ainda não foi dessa vez...',
     'CAIO: Tá bom, tá bom. Você é o melhor estagiário da SCORZA.|Mas eu vou chegar na LIGA antes de você! Te vejo em ITAPUÃ!')
team('MAY_ROUTE_119_TREECKO', 'CAIO', 'Rival', 'Wally', 'Male', 'Male', [('Cyndaquil', 41), ('Furret', 38), ('Pidgeot', 39), ('Raichu', 39), ('Lucario', 40)], 'Hyper Potion', 16)
team('SAWYER_1', 'JUREMA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Cacturne', 38), ('Sandslash', 38), ('Maractus', 39)])
team('GABRIELLE_1', 'SEVERINO', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Krokorok', 39), ('Hippowdon', 40)])

M = 'FolcloreMonteBrasa'
header(M, 'Monte Brasa: dentro do vulcão. O Corpo-Seco acorda o Boitatá à força.')
trainer(M, 'Recruta1', 'GRUNT_MAGMA_HIDEOUT_2', 'Calor nenhum segura o CORPO-SECO!', 'Derreti...', 'O chefe ROQUE está lá em cima, perto da cratera.')
trainer(M, 'Recruta2', 'GRUNT_MAGMA_HIDEOUT_3', 'Mais um passo e você vira churrasco!', 'Ai, queimou!', 'A máquina da usina está ligada no ninho do BOITATÁ!')
trainer(M, 'Recruta3', 'GRUNT_MAGMA_HIDEOUT_4', 'Você de novo? Some daqui!', 'Sumi eu...', 'O DOUTOR VAZ vai ficar furioso.')
trainer(M, 'Roque', 'TABITHA_MT_CHIMNEY', 'ROQUE: A máquina já está acordando a serpente. Quando ela sair, vai pra dentro da nossa jaula!|Você não vai atrapalhar!',
        'Não acredito...', 'ROQUE: Tarde demais. O BOITATÁ acordou furioso!')
S(M, '''FolcloreMonteBrasa_EventScript_Boitata::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_TABITHA_MT_CHIMNEY, FolcloreMonteBrasa_EventScript_BoitataPreso
	msgbox FolcloreMonteBrasa_Text_BoitataAcorda, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_MOLTRES, 73
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_BOITATA
	removeobject LOCALID_FOLCLORE_ROQUE
	setflag FLAG_FOLCLORE_BOITATA_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreMonteBrasa_Text_BoitataDepois, MSGBOX_DEFAULT
	release
	end

FolcloreMonteBrasa_EventScript_BoitataPreso::
	msgbox FolcloreMonteBrasa_Text_BoitataPreso, MSGBOX_DEFAULT
	release
	end
''')
S(M, gba_text(M + '_Text_BoitataPreso', 'Uma serpente de fogo se debate presa nos cabos da máquina... O homem ao lado não deixa ninguém chegar perto.'))
S(M, gba_text(M + '_Text_BoitataAcorda', 'O BOITATÁ está solto e furioso! Os olhos de fogo encaram você...|É preciso acalmar a serpente!'))
S(M, gba_text(M + '_Text_BoitataDepois', 'O vulcão ficou em silêncio. A fumaça baixou.|O CORPO-SECO fugiu e a cratera voltou a ficar calma.'))
team('GRUNT_MAGMA_HIDEOUT_2', 'RECRUTA', 'Team Aqua', 'Aqua Grunt M', 'Male', 'Aqua', [('Houndour', 37), ('Golbat', 38), ('Magmar', 38)])
team('GRUNT_MAGMA_HIDEOUT_3', 'RECRUTA', 'Team Aqua', 'Aqua Grunt F', 'Female', 'Aqua', [('Mightyena', 38), ('Weezing', 39)])
team('GRUNT_MAGMA_HIDEOUT_4', 'RECRUTA', 'Team Aqua', 'Aqua Grunt M', 'Male', 'Aqua', [('Crobat', 39), ('Muk', 39), ('Sharpedo', 40)])
team('TABITHA_MT_CHIMNEY', 'ROQUE', 'Aqua Admin', 'Aqua Admin M', 'Male', 'Aqua', [('Camerupt', 41), ('Crobat', 41), ('Weezing', 42), ('Mightyena', 43)], 'Hyper Potion', 18)

# ================================================================ Rota 13 / Itapuã
M = 'FolcloreRota13'
header(M, 'Rota 13: dunas com tempestade de areia, até Itapuã.')
sign(M, 'Placa', 'ROTA 13 - DUNAS|Norte: ITAPUÃ')
trainer(M, 'Surfista', 'MARCEL', 'Areia no olho e batalha no coração!', 'Levei um caldo!', 'Em ITAPUÃ o líder usa Pokémon de pedra.')
trainer(M, 'Pescadora', 'ALBERTO', 'A tempestade de areia não me para!', 'Parou, sim...', 'Pokémon de PEDRA e TERRA não sentem a areia.')
trainer(M, 'Andarilho', 'ED', 'Atravessei o deserto todo atrás de um desafio!', 'Achei e perdi.', 'Bebe água! Aqui o sol não perdoa.')
team('MARCEL', 'BRUNO', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer', [('Sandslash', 40), ('Golduck', 41)])
team('ALBERTO', 'TIANA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Flygon', 41), ('Cacturne', 41)])
team('ED', 'NONATO', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Hippowdon', 41), ('Krookodile', 42)])

M = 'FolcloreItapua'
header(M, 'Itapuã: cidade das pedras na praia; ginásio 7 (Pedra, Bento).', on_transition='\tsetflag FLAG_VISITED_MOSSDEEP_CITY\n')
sign(M, 'Placa', 'ITAPUÃ|Onde as pedras contam histórias.')
sign(M, 'PlacaGinasio', 'GINÁSIO POKÉMON DE ITAPUÃ|Líder: BENTO, firme como pedra!')
sign(M, 'PortaFechada', 'A porta está trancada.')
npc(M, 'Contador', 'Senta que eu conto do MAPINGUARI.|Um bicho enorme, peludo, com a boca na barriga. Vive na caverna da montanha, a caminho da CIDADE JACI.|Ele não deixa ninguém passar. Só quem é forte de verdade.')
npc(M, 'Guarda', 'O caminho pra montanha é perigoso. Só passa quem tiver a insígnia do BENTO!')
npc(M, 'Moca', 'As ruínas de ITAPUÃ têm desenhos antigos de gigantes de pedra. Ninguém sabe o que significam.')
gym('FolcloreItapua_Gym', 'TATE_AND_LIZA_1', 'FLAG_DEFEATED_MOSSDEEP_GYM', 'FLAG_BADGE07_GET', 7, 'ITEM_TM_ROCK_TOMB', 'FLAG_RECEIVED_TM_CALM_MIND',
    'Sou o BENTO. Quarenta anos quebrando pedra nesta praia.|Meus Pokémon são duros como rocha. Se você quiser passar, vai ter que rachar a gente!',
    'Rachou mesmo! Que força!', 'INSÍGNIA ROCHEDO do BENTO',
    'Com a INSÍGNIA ROCHEDO, os Pokémon até o nível 80 te obedecem.|E leva isto também.',
    'É a TUMBA DE PEDRAS. Acerta o alvo e ainda deixa ele mais lento.|Na caverna da montanha mora o MAPINGUARI. Com essa insígnia, ele vai te respeitar.',
    'A pedra aguenta tudo. Seja como ela.',
    'E aí, {PLAYER}! O BENTO usa Pokémon de PEDRA.|ÁGUA, PLANTA, LUTA e AÇO quebram essas rochas!',
    [('Mineiro', 'DECLAN', 'Pedra que rola não cria musgo! Nem eu!', 'Rolei...', 'O BENTO nunca recua.'),
     ('Escultora', 'ZANDER', 'Esculpo estátuas. E derrotas!', 'Quebrou a estátua!', 'Siga pelos corredores escuros.'),
     ('Pedreiro', 'LEAH', 'Último antes do mestre! Segura essa!', 'Desabei!', 'Boa sorte com o BENTO.')])
team('DECLAN', 'TONICO', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Golem', 43), ('Rhydon', 43)], iv=14)
team('ZANDER', 'MARTA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Probopass', 43), ('Armaldo', 44)], iv=14)
team('LEAH', 'JUCA', 'Black Belt', 'Black Belt', 'Male', 'Intense', [('Gigalith', 44), ('Kabutops', 44), ('Sudowoodo', 45)], iv=14)
team('TATE_AND_LIZA_1', 'BENTO', 'Leader', 'Hiker', 'Male', 'Male', [('Crustle', 44), ('Omastar', 45), ('Rampardos', 46), ('Tyranitar', 48)], 'Full Restore / Hyper Potion', 22)
pc_and_mart('FolcloreItapua', 'HEAL_LOCATION_FOLCLORE_ITAPUA', 'LOCALID_FOLCLORE_ITAPUA_NURSE')

# ================================================================ Rota 14 / Caverna / Rota 15
M = 'FolcloreRota14'
header(M, 'Rota 14: subida da montanha até a Caverna do Mapinguari.')
sign(M, 'Placa', 'ROTA 14 - MONTANHA|Sul: ITAPUÃ')
trainer(M, 'Alpinista', 'DAISY', 'Quanto mais alto, mais forte!', 'Despenquei!', 'A caverna lá em cima tem um dono. E ele é grande.')
trainer(M, 'Carateca', 'ROSE_1', 'Treino na montanha desde criança! Hya!', 'Que golpe!', 'Dizem que o MAPINGUARI dorme de dia e caça de noite.')
team('DAISY', 'LEO', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Golem', 45), ('Steelix', 46)])
team('ROSE_1', 'YARA', 'Battle Girl', 'Battle Girl', 'Female', 'Intense', [('Hitmonlee', 45), ('Medicham', 46), ('Lucario', 46)])

M = 'FolcloreCavernaMapinguari'
header(M, 'Caverna do Mapinguari: o gigante da mata bloqueia a passagem para a Cidade Jaci.')
trainer(M, 'Trilheiro', 'FELIX', 'Você ouviu esse ronco? Não fui eu!', 'Foi meu Pokémon...', 'O ronco vem do fundo da caverna.')
trainer(M, 'Espeleologa', 'VIOLET', 'Mapeio cada canto desta caverna!', 'Me perdi no mapa.', 'Tem pegadas gigantes perto da saída leste.')
S(M, '''FolcloreCavernaMapinguari_EventScript_Bloqueio::
	goto_if_set FLAG_FOLCLORE_MAPINGUARI_OK, FolcloreCavernaMapinguari_EventScript_Fim
	lockall
	playmoncry SPECIES_URSALUNA, CRY_MODE_ENCOUNTER
	msgbox FolcloreCavernaMapinguari_Text_Ronco, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_URSALUNA, 87
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_MAPINGUARI
	setflag FLAG_FOLCLORE_MAPINGUARI_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreCavernaMapinguari_Text_Passou, MSGBOX_DEFAULT
	releaseall
FolcloreCavernaMapinguari_EventScript_Fim::
	end

FolcloreCavernaMapinguari_EventScript_Mapinguari::
	lock
	call FolcloreCavernaMapinguari_EventScript_Bloqueio
	release
	end
''')
S(M, gba_text(M + '_Text_Ronco', 'Um ronco enorme faz a caverna tremer...|O MAPINGUARI se levanta e fecha a passagem!'))
S(M, gba_text(M + '_Text_Passou', 'O gigante da mata voltou pra escuridão. O caminho está livre!'))
team('FELIX', 'DITO', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Graveler', 45), ('Excadrill', 46)])
team('VIOLET', 'SOFIA', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Crobat', 46), ('Sableye', 46)])

M = 'FolcloreRota15'
header(M, 'Rota 15: descida da montanha até a Cidade Jaci.')
sign(M, 'Placa', 'ROTA 15 - DESCIDA DO RIO|Norte: CIDADE JACI')
trainer(M, 'Ranger', 'CHIP', 'Protejo esta mata! Mostre seu valor!', 'A mata está bem servida.', 'JACI é a cidade da lua. De noite ela brilha.')
trainer(M, 'Pescador', 'FOSTER', 'O rio desce a montanha e eu desço junto!', 'Afundei!', 'O líder de JACI cria dragões. Leve gelo!')
team('CHIP', 'IARACI', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Tropius', 47), ('Leafeon', 47), ('Decidueye', 48)])
team('FOSTER', 'ZÉ PESCA', 'Fisherman', 'Fisherman', 'Male', 'Hiker', [('Gyarados', 47), ('Whiscash', 48)])

# ================================================================ Cidade Jaci
M = 'FolcloreCidadeJaci'
header(M, 'Cidade Jaci: cidade da lua; ginásio 8 (Dragão, Cauã).', on_transition='\tsetflag FLAG_VISITED_FORTREE_CITY\n')
sign(M, 'Placa', 'CIDADE JACI|A cidade onde a lua mora.')
sign(M, 'PlacaGinasio', 'GINÁSIO POKÉMON DE JACI|Líder: CAUÃ, o domador de dragões!')
npc(M, 'Contadora', 'Senta, que eu te conto da COBRA GRANDE.|Uma serpente tão grande que, quando se mexe, o rio muda de lugar.|E JACI, a lua, e GUARACI, o sol, brigam no céu desde o começo do mundo...|Depois da LIGA, quem sabe você não vê algum deles?')
npc(M, 'Guarda', 'O rio pro SANTUÁRIO DA IARA está cheio de barcos estranhos.|Só deixo passar quem tem as oito insígnias!')
npc(M, 'Menino', 'Meu sonho é ter um dragão igual aos do CAUÃ!')
caio(M, 'MAY_LILYCOVE_TREECKO', 'LOCALID_FOLCLORE_CAIO_JACI', 'FLAG_HIDE_FOLCLORE_CAIO_JACI', 4,
     'CAIO: {PLAYER}! Escuta: a DRA. JACIRA descobriu quem é o espião do CORPO-SECO na SCORZA!|Era o OTÁVIO, do laboratório. Ele passava tudo pro DOUTOR VAZ!|O VAZ está indo pro SANTUÁRIO DA IARA. Mas antes... uma batalha, pra ver se você está pronto!',
     'Você está pronto. Mais que eu.',
     'CAIO: Vai lá. Eu cuido do pessoal da cidade.|E depois a gente se encontra no caminho da LIGA!')
team('MAY_LILYCOVE_TREECKO', 'CAIO', 'Rival', 'Wally', 'Male', 'Male', [('Cyndaquil', 51), ('Furret', 48), ('Pidgeot', 49), ('Raichu', 49), ('Lucario', 50), ('Gardevoir', 50)], 'Full Restore', 20)
gym('FolcloreCidadeJaci_Gym', 'JUAN_1', 'FLAG_DEFEATED_SOOTOPOLIS_GYM', 'FLAG_BADGE08_GET', 8, 'ITEM_TM_DRAGON_CLAW', 'FLAG_RECEIVED_TM_WATER_PULSE',
    'Sou o CAUÃ. Meu avô me ensinou a ouvir a COBRA GRANDE no rio.|Meus dragões são o último muro antes da LIGA. Mostre que você merece passar!',
    'Os dragões se curvam pra você.', 'INSÍGNIA LUA do CAUÃ',
    'Com a INSÍGNIA LUA, todos os Pokémon te obedecem. Agora você pode ir pra LIGA!|Leva isto também.',
    'É a GARRA DE DRAGÃO. Um golpe forte e certeiro.|E corre: o CORPO-SECO bloqueou o rio do SANTUÁRIO. A IARA corre perigo!',
    'Que a lua ilumine seu caminho.',
    'E aí, {PLAYER}! O CAUÃ usa DRAGÕES.|GELO, FADA e o próprio DRAGÃO são o caminho!',
    [('Domadora', 'GABBY_AND_TY_1', 'Meu dragão cospe fogo e eu cuspo desafio!', 'Fiquei sem fôlego!', 'O CAUÃ treina na beira do rio.'),
     ('Cacador', 'LOLA_1', 'Já vi a COBRA GRANDE no rio. Nada me assusta!', 'Isso assustou.', 'Gelo, gelo, gelo!'),
     ('Lanceiro', 'AUSTINA', 'O último guardião antes do CAUÃ!', 'Quebrou a lança!', 'Vai, o mestre te espera.')])
team('GABBY_AND_TY_1', 'MAIRA', 'Dragon Tamer', 'Dragon Tamer', 'Female', 'Intense', [('Altaria', 49), ('Flygon', 50)], iv=16)
team('LOLA_1', 'RAONI', 'Dragon Tamer', 'Dragon Tamer', 'Male', 'Intense', [('Dragonair', 50), ('Haxorus', 50)], iv=16)
team('AUSTINA', 'PERI', 'Dragon Tamer', 'Dragon Tamer', 'Male', 'Intense', [('Shelgon', 50), ('Gabite', 51), ('Noivern', 51)], iv=16)
team('JUAN_1', 'CAUÃ', 'Leader', 'Dragon Tamer', 'Male', 'Male', [('Kingdra', 51), ('Goodra', 52), ('Salamence', 52), ('Garchomp', 54)], 'Full Restore / Full Restore', 24)
pc_and_mart('FolcloreCidadeJaci', 'HEAL_LOCATION_FOLCLORE_JACI', 'LOCALID_FOLCLORE_JACI_NURSE',
            ['ITEM_ULTRA_BALL', 'ITEM_GREAT_BALL', 'ITEM_HYPER_POTION', 'ITEM_MAX_POTION', 'ITEM_FULL_RESTORE', 'ITEM_REVIVE',
             'ITEM_FULL_HEAL', 'ITEM_MAX_REPEL', 'ITEM_ESCAPE_ROPE'] + ['ITEM_%s' % x for x in '''FIRE_STONE WATER_STONE THUNDER_STONE LEAF_STONE MOON_STONE SUN_STONE SHINY_STONE DUSK_STONE DAWN_STONE ICE_STONE LINKING_CORD KINGS_ROCK METAL_COAT DRAGON_SCALE UPGRADE DUBIOUS_DISC PROTECTOR ELECTIRIZER MAGMARIZER REAPER_CLOTH PRISM_SCALE SACHET WHIPPED_DREAM DEEP_SEA_TOOTH DEEP_SEA_SCALE OVAL_STONE RAZOR_CLAW RAZOR_FANG'''.split()])

# ================================================================ Rota 16 / Santuário
M = 'FolcloreRota16'
header(M, 'Rota 16: rio até o Santuário da Iara, bloqueado pelos barcos do Corpo-Seco.')
sign(M, 'Placa', 'ROTA 16 - RIO DA IARA|Sul: CIDADE JACI')
trainer(M, 'Recruta1', 'GRUNT_SEAFLOOR_CAVERN_1', 'O rio é do CORPO-SECO agora!', 'Afundei o barco!', 'O DOUTOR VAZ já está no santuário.')
trainer(M, 'Recruta2', 'GRUNT_SEAFLOOR_CAVERN_2', 'Ninguém chega perto da IARA!', 'Chegou...', 'A máquina está carregada com a energia da usina.')
trainer(M, 'Recruta3', 'GRUNT_SEAFLOOR_CAVERN_3', 'Último barco! Você não passa!', 'Passou...', 'Vai, então. O chefe acaba com você.')
team('GRUNT_SEAFLOOR_CAVERN_1', 'RECRUTA', 'Team Aqua', 'Aqua Grunt M', 'Male', 'Aqua', [('Sharpedo', 50), ('Crobat', 50)])
team('GRUNT_SEAFLOOR_CAVERN_2', 'RECRUTA', 'Team Aqua', 'Aqua Grunt F', 'Female', 'Aqua', [('Mightyena', 50), ('Swalot', 51)])
team('GRUNT_SEAFLOOR_CAVERN_3', 'RECRUTA', 'Team Aqua', 'Aqua Grunt M', 'Male', 'Aqua', [('Muk', 51), ('Weezing', 51), ('Toxicroak', 51)])

M = 'FolcloreSantuario'
header(M, 'Santuário da Iara: ataque final do Corpo-Seco, Doutor Vaz, Iara e a 3ª viagem do Celebi.',
       on_transition='\tsetflag FLAG_HIDE_FOLCLORE_PASSADO\n')
trainer(M, 'Recruta1', 'GRUNT_SEAFLOOR_CAVERN_4', 'Você não vai estragar o grande dia do chefe!', 'Estraguei eu...', 'O altar fica no alto. O chefe está lá.')
trainer(M, 'Recruta2', 'GRUNT_SEAFLOOR_CAVERN_5', 'A IARA vai ser nossa!', 'Não vai...', 'O chefe trouxe a jaula da usina.')
S(M, '''FolcloreSantuario_EventScript_Vaz::
	lockall
	goto_if_set FLAG_FOLCLORE_SANTUARIO_OK, FolcloreSantuario_EventScript_Fim
	msgbox FolcloreSantuario_Text_VaniaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_TABITHA_MOSSDEEP, FolcloreSantuario_Text_VaniaDerrota
	msgbox FolcloreSantuario_Text_VazIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ARCHIE, FolcloreSantuario_Text_VazDerrota
	msgbox FolcloreSantuario_Text_VazDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_VAZ
	removeobject LOCALID_FOLCLORE_VANIA
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreSantuario_Text_IaraLivre, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SUICUNE, 98
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_IARA
	fadescreen FADE_FROM_BLACK
	clearflag FLAG_HIDE_FOLCLORE_PASSADO
	addobject LOCALID_FOLCLORE_CELEBI_SANT
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox FolcloreSantuario_Text_CelebiChega, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	msgbox FolcloreSantuario_Text_Passado, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_WHITE
	msgbox FolcloreSantuario_Text_CelebiVolta, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_CELEBI, 98
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CELEBI_SANT
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	setflag FLAG_FOLCLORE_SANTUARIO_OK
	setvar VAR_FOLCLORE_CELEBI, 3
	addvar VAR_FOLCLORE_PROGRESS, 2
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreSantuario_Text_Fim, MSGBOX_DEFAULT
FolcloreSantuario_EventScript_Fim::
	releaseall
	end
''')
for k, v in [
    ('VaniaIntro', 'VÂNIA: Chegou tarde, estagiário! A IARA já está presa na jaula!|Desta vez eu não perco!'),
    ('VaniaDerrota', 'Três vezes... não é possível!'),
    ('VazIntro', 'DOUTOR VAZ: Então você chegou até aqui.|A SCORZA me jogou fora. Agora, com CELEBI, IARA e BOITATÁ, eu controlaria o tempo, as águas e o fogo.|Pindorama inteira ia ter que me ouvir!|Você me tirou o BOITATÁ. Não vai tirar a IARA!'),
    ('VazDerrota', 'Impossível... vencido por um estagiário!'),
    ('VazDepois', 'DOUTOR VAZ: ...O OTÁVIO foi descoberto, a máquina quebrou, meus recrutas fugiram.|Talvez... a mata não fosse minha pra controlar.|Fique com a IARA, garoto. Ela escolheu você.'),
    ('IaraLivre', 'A jaula se abre. A IARA, livre, encara você com olhos de água...'),
    ('CelebiChega', 'Um brilho verde enche o santuário. É o CELEBI!|Ele toca a sua mão...'),
    ('Passado', 'Você está na mata de muitos anos atrás. Ela está queimada e vazia.|O CURUPIRA, com os pés virados pra trás, planta semente por semente.|Você ajuda. Uma árvore, duas, cem... A mata volta a ficar verde.'),
    ('CelebiVolta', 'O brilho some e você volta ao santuário. A floresta ao redor está mais viva que nunca.|O CELEBI quer ver se você é forte o bastante pra viajar com ele!'),
    ('Fim', 'O CORPO-SECO acabou. CELEBI, IARA e BOITATÁ estão a salvo.|O caminho pro PLANALTO DAS LENDAS está livre. A LIGA espera por você!')]:
    S(M, gba_text(M + '_Text_' + k, v))
npc(M, 'Bloqueio', 'Ninguém sai! Ordem do DOUTOR VAZ!')
team('GRUNT_SEAFLOOR_CAVERN_4', 'RECRUTA', 'Team Aqua', 'Aqua Grunt M', 'Male', 'Aqua', [('Sharpedo', 52), ('Crobat', 52), ('Drapion', 52)])
team('GRUNT_SEAFLOOR_CAVERN_5', 'RECRUTA', 'Team Aqua', 'Aqua Grunt F', 'Female', 'Aqua', [('Honchkrow', 52), ('Skuntank', 53)])
team('TABITHA_MOSSDEEP', 'VÂNIA', 'Aqua Admin', 'Aqua Admin F', 'Female', 'Aqua', [('Mightyena', 52), ('Crobat', 53), ('Muk', 53), ('Sharpedo', 54)], 'Full Restore', 22)
team('ARCHIE', 'DOUTOR VAZ', 'Aqua Leader', 'Aqua Leader Archie', 'Male', 'Aqua', [('Honchkrow', 54), ('Weavile', 54), ('Drapion', 55), ('Hydreigon', 56), ('Kingambit', 57)], 'Full Restore / Full Restore', 26)

# ================================================================ Rota 17 / Planalto / Liga
M = 'FolcloreRota17'
header(M, 'Rota 17: campos altos até o Planalto das Lendas; última batalha contra o Caio.')
sign(M, 'Placa', 'ROTA 17 - CAMPOS ALTOS|Norte: PLANALTO DAS LENDAS')
trainer(M, 'Veterano', 'GWEN', 'Só os melhores chegam até aqui!', 'Você é dos melhores.', 'A LIGA tem quatro mestres e um campeão.')
trainer(M, 'Veterana', 'RICKY_1', 'Treinei dez anos pra chegar na LIGA!', 'Mais dez, então...', 'Leve muitas poções. Lá dentro não tem descanso.')
trainer(M, 'Mestre', 'SIMON', 'Um último teste antes do PLANALTO!', 'Aprovado!', 'Vai, campeão. Quer dizer... futuro campeão!')
caio(M, 'BRENDAN_LILYCOVE_TREECKO', 'LOCALID_FOLCLORE_CAIO_R17', 'FLAG_HIDE_FOLCLORE_CAIO_R17', 5,
     'CAIO: {PLAYER}! Te esperei. Desde o primeiro dia na SCORZA, você está sempre um passo na frente.|Esta é a última vez antes da LIGA. Com tudo!',
     'Valeu, {PLAYER}. De verdade.',
     'CAIO: Vai lá e ganha essa LIGA. Pela SCORZA, por Pindorama...|E por mim, que vou estar torcendo!')
team('BRENDAN_LILYCOVE_TREECKO', 'CAIO', 'Rival', 'Wally', 'Male', 'Male', [('Cyndaquil', 57), ('Furret', 54), ('Pidgeot', 55), ('Raichu', 55), ('Lucario', 56), ('Gardevoir', 56)], 'Full Restore / Full Restore', 24)
team('GWEN', 'ARTUR', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool', [('Arcanine', 54), ('Starmie', 54), ('Breloom', 55)])
team('RICKY_1', 'LUÍSA', 'Cooltrainer', 'Cooltrainer F', 'Female', 'Cool', [('Gardevoir', 54), ('Milotic', 55), ('Togekiss', 55)])
team('SIMON', 'GERALDO', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool', [('Metagross', 55), ('Salamence', 55), ('Gyarados', 56)])

M = 'FolclorePlanalto'
header(M, 'Planalto das Lendas: a sede da Liga.', on_transition='\tsetflag FLAG_VISITED_EVER_GRANDE_CITY\n')
sign(M, 'Placa', 'PLANALTO DAS LENDAS|Sede da LIGA POKÉMON de Pindorama.')
npc(M, 'Guarda', 'Só entra na LIGA quem tem as oito insígnias de Pindorama.|...Você tem! Pode passar. Boa sorte!')

pc_and_mart('FolclorePlanalto', 'HEAL_LOCATION_FOLCLORE_PLANALTO', 'LOCALID_FOLCLORE_PLANALTO_NURSE')

M = 'FolcloreLiga'
header(M, 'Liga de Pindorama: quatro mestres e a campeã, um salão depois do outro.')
liga_members = [
    ('Saci', 'SIDNEY', 'FLAG_DEFEATED_ELITE_4_SIDNEY', 'LOCALID_FOLCLORE_ELITE_1',
     'Sou o JOCA, primeiro da LIGA. Meus Pokémon SOMBRIOS são travessos como o SACI.|Num redemoinho de vento, eles somem... e aparecem atrás de você!', 'Fui pego no redemoinho!'),
    ('Cuca', 'PHOEBE', 'FLAG_DEFEATED_ELITE_4_PHOEBE', 'LOCALID_FOLCLORE_ELITE_2',
     'Sou a DONA CUCA. Meus Pokémon VENENOSOS fazem qualquer um dormir de medo...|Dorme, nenê, que a CUCA vem pegar!', 'Ai, perdi o sono!'),
    ('Boto', 'GLACIA', 'FLAG_DEFEATED_ELITE_4_GLACIA', 'LOCALID_FOLCLORE_ELITE_3',
     'Sou o BOTO, de chapéu branco. Meus Pokémon de ÁGUA encantam quem chega perto do rio.|Vamos ver se você resiste!', 'Que encanto de batalha!'),
    ('Negrinho', 'DRAKE', 'FLAG_DEFEATED_ELITE_4_DRAKE', 'LOCALID_FOLCLORE_ELITE_4',
     'Sou o PASTOR, guardião do campo. Meus Pokémon de LUTA nunca desistem, como o NEGRINHO DO PASTOREIO.|Último da LIGA antes da campeã!', 'Você mereceu passar.'),
]
S(M, '''FolcloreLiga_EventScript_Enfermeira::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_Enfermeira, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	release
	end
''')
S(M, gba_text(M + '_Text_Enfermeira', 'Bem-vindo à LIGA! Vou cuidar dos seus Pokémon antes do desafio.|Depois daqui, não tem volta!'))
for name, tid, flag, local, intro, defeat in liga_members:
    S(M, ('FolcloreLiga_EventScript_%(n)s::\n'
          '\tlock\n\tfaceplayer\n'
          '\tmsgbox FolcloreLiga_Text_%(n)sIntro, MSGBOX_DEFAULT\n\tclosemessage\n'
          '\ttrainerbattle_no_intro TRAINER_%(t)s, FolcloreLiga_Text_%(n)sDerrota\n'
          '\tfadescreen FADE_TO_BLACK\n\tremoveobject %(l)s\n\tsetflag %(f)s\n\tfadescreen FADE_FROM_BLACK\n'
          '\trelease\n\tend\n') % dict(n=name, t=tid, f=flag, l=local))
    S(M, gba_text('FolcloreLiga_Text_%sIntro' % name, intro))
    S(M, gba_text('FolcloreLiga_Text_%sDerrota' % name, defeat))
S(M, '''FolcloreLiga_EventScript_Campea::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_CampeaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_WALLACE, FolcloreLiga_Text_CampeaDerrota
	msgbox FolcloreLiga_Text_CampeaDepois, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_HIDE_FOLCLORE_PAI_2F
	setvar VAR_FOLCLORE_INTRO, 2
	setrespawn HEAL_LOCATION_FOLCLORE_CASA
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	warp MAP_FOLCLORE_CASA_2F, 5, 5
	waitstate
	release
	end
''')
for k, v in [
    ('CampeaIntro', 'Sou a ARACI, campeã de Pindorama.|Fiquei sabendo de tudo: a usina, o vulcão, o santuário... Você protegeu as três lendas.|Agora mostra que também é o treinador mais forte da região!'),
    ('CampeaDerrota', 'Que batalha! Pindorama tem um novo campeão!'),
    ('CampeaDepois', 'ARACI: Parabéns, {PLAYER}! Você é o novo campeão de Pindorama!|Agora vá pra casa descansar. Você merece.')]:
    S(M, gba_text(M + '_Text_' + k, v))
team('SIDNEY', 'JOCA', 'Elite Four', 'Elite Four Sidney', 'Male', 'Elite Four', [('Honchkrow', 58), ('Zoroark', 58), ('Absol', 59), ('Bisharp', 59), ('Tyranitar', 60)], 'Full Restore / Full Restore', 26)
team('PHOEBE', 'CUCA', 'Elite Four', 'Elite Four Phoebe', 'Female', 'Elite Four', [('Toxicroak', 58), ('Crobat', 59), ('Roserade', 59), ('Toxapex', 59), ('Gengar', 60)], 'Full Restore / Full Restore', 26)
team('GLACIA', 'BOTO', 'Elite Four', 'Elite Four Glacia', 'Female', 'Elite Four', [('Lapras', 59), ('Starmie', 59), ('Vaporeon', 60), ('Gyarados', 60), ('Milotic', 61)], 'Full Restore / Full Restore', 26)
team('DRAKE', 'PASTOR', 'Elite Four', 'Elite Four Drake', 'Male', 'Elite Four', [('Hitmonchan', 59), ('Conkeldurr', 60), ('Machamp', 60), ('Lucario', 61), ('Gallade', 61)], 'Full Restore / Full Restore', 26)
team('WALLACE', 'ARACI', 'Champion', 'Champion Wallace', 'Female', 'Female', [('Gardevoir', 62), ('Volcarona', 62), ('Lapras', 63), ('Hydreigon', 63), ('Togekiss', 64), ('Dragonite', 65)], 'Full Restore / Full Restore / Full Restore', 31)


# ================================================================ final na casa
CASA2F_FINAL = '''
FolcloreCasa2F_EventScript_Final::
	lockall
	delay 30
	playse SE_EXIT
	delay 20
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVem
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox FolcloreCasa2F_Text_Final, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_PAI_2F, FolcloreCasa2F_Movement_PaiVai
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FOLCLORE_PAI_2F
	setflag FLAG_HIDE_FOLCLORE_PAI_2F
	setvar VAR_FOLCLORE_INTRO, 3
	msgbox FolcloreCasa2F_Text_Fim, MSGBOX_DEFAULT
	releaseall
	end
''' + gba_text('FolcloreCasa2F_Text_Final', 'Acorda! A SCORZA ligou!|Disseram que querem te contratar. E não é mais como estagiário!|...Campeão de Pindorama, hein? Eu sabia. O BOITATÁ também sabia.|Desce, que o café está na mesa.') + \
    gba_text('FolcloreCasa2F_Text_Fim', 'FIM da história principal de POKÉMON: FOLCLORE.|Obrigado por jogar! As lendas de Pindorama ainda esperam por você...')


def patch_casa2f():
    p = path('data/maps/FolcloreCasa2F/scripts.inc')
    s = open(p).read()
    if 'FolcloreCasa2F_EventScript_Final' in s:
        return
    s = s.replace('\tmap_script_2 VAR_FOLCLORE_INTRO, 0, FolcloreCasa2F_EventScript_Intro\n',
                  '\tmap_script_2 VAR_FOLCLORE_INTRO, 0, FolcloreCasa2F_EventScript_Intro\n'
                  '\tmap_script_2 VAR_FOLCLORE_INTRO, 2, FolcloreCasa2F_EventScript_Final\n')
    s += CASA2F_FINAL
    open(p, 'w').write(s)


# ================================================================ resto das ligações
FLAGS = {0x2B: 'FLAG_FOLCLORE_BOITATA_OK', 0x2C: 'FLAG_HIDE_FOLCLORE_CAIO_R12', 0x2D: 'FLAG_FOLCLORE_MAPINGUARI_OK',
         0x2E: 'FLAG_HIDE_FOLCLORE_CAIO_JACI', 0x2F: 'FLAG_FOLCLORE_SANTUARIO_OK', 0x30: 'FLAG_HIDE_FOLCLORE_CAIO_R17'}
HEALS = [('HEAL_LOCATION_FOLCLORE_ITAPUA', 'MAP_FOLCLORE_ITAPUA', 5, 8, 'LOCALID_FOLCLORE_ITAPUA_NURSE', 'MAP_FOLCLORE_ITAPUA_POKEMON_CENTER_1F'),
         ('HEAL_LOCATION_FOLCLORE_JACI', 'MAP_FOLCLORE_CIDADE_JACI', 6, 12, 'LOCALID_FOLCLORE_JACI_NURSE', 'MAP_FOLCLORE_CIDADE_JACI_POKEMON_CENTER_1F'),
         ('HEAL_LOCATION_FOLCLORE_PLANALTO', 'MAP_FOLCLORE_PLANALTO', 22, 15, 'LOCALID_FOLCLORE_PLANALTO_NURSE', 'MAP_FOLCLORE_PLANALTO_POKEMON_CENTER_1F')]
ENCOUNTERS = [('MAP_FOLCLORE_ROTA_12', 'BIOME_CERRADO', 31, 37), ('MAP_FOLCLORE_MONTE_BRASA', 'BIOME_CANAVIAL', 33, 39),
              ('MAP_FOLCLORE_ROTA_13', 'BIOME_LITORAL', 33, 39), ('MAP_FOLCLORE_ROTA_14', 'BIOME_SERRA', 37, 43),
              ('MAP_FOLCLORE_CAVERNA_MAPINGUARI', 'BIOME_CAVERNA', 38, 44), ('MAP_FOLCLORE_ROTA_15', 'BIOME_MATA', 40, 46),
              ('MAP_FOLCLORE_ROTA_16', 'BIOME_MATA', 42, 48), ('MAP_FOLCLORE_SANTUARIO', 'BIOME_MATA', 44, 50),
              ('MAP_FOLCLORE_ROTA_17', 'BIOME_CAMPO', 46, 52)]


def patch_misc():
    p = path('include/constants/flags.h'); s = open(p).read()
    for n, name in FLAGS.items():
        s = re.sub(r'#define FLAG_UNUSED_0x%03X\s+0x%X // Unused Flag' % (n, n), '#define %s    0x%X // Folclore' % (name, n), s)
    open(p, 'w').write(s)
    p = path('src/data/heal_locations.json'); d = json.load(open(p))
    for hid, mp, x, y, npcid, rmap in HEALS:
        if not any(h['id'] == hid for h in d['heal_locations']):
            d['heal_locations'].append({'id': hid, 'map': mp, 'x': x, 'y': y, 'respawn_map': rmap, 'respawn_npc': npcid})
    json.dump(d, open(p, 'w'), indent=2, ensure_ascii=False); open(p, 'a').write('\n')
    p = path('src/folclore_encounters.c'); s = open(p).read()
    anchor = '    { MAP_KEY(MAP_FOLCLORE_ROTA_11), BIOME_CANAVIAL, 28, 34 },\n'
    add = ''.join('    { MAP_KEY(%s), %s, %d, %d },\n' % e for e in ENCOUNTERS if e[0] not in s)
    s = s.replace(anchor, anchor + add); open(p, 'w').write(s)
    p = path('src/data/wild_encounters.json'); d = json.load(open(p))
    grp = [g for g in d['wild_encounter_groups'] if any(e.get('map') == 'MAP_FOLCLORE_ROTA_6' for e in g['encounters'])][0]
    base = [e for e in grp['encounters'] if e.get('map') == 'MAP_FOLCLORE_ROTA_6'][0]
    for mp, *_ in ENCOUNTERS:
        if any(e.get('map') == mp for e in grp['encounters']):
            continue
        e = copy.deepcopy(base); e['map'] = mp
        e['base_label'] = 'gFolclore' + ''.join(w.capitalize() for w in mp[len('MAP_FOLCLORE_'):].split('_'))
        if 'CAVERNA' in mp or 'MONTE' in mp:
            e['land_mons']['encounter_rate'] = 10
        grp['encounters'].append(e)
    json.dump(d, open(p, 'w'), indent=2, ensure_ascii=False); open(p, 'a').write('\n')
    p = path('src/folclore_specials.c'); s = open(p).read()
    if 'MAY_ROUTE_119_TREECKO' not in s:
        s = s.replace('    case TRAINER_MAY_ROUTE_110_TREECKO:\n',
                      '    case TRAINER_MAY_ROUTE_110_TREECKO:\n    case TRAINER_MAY_ROUTE_119_TREECKO:\n'
                      '    case TRAINER_MAY_LILYCOVE_TREECKO:\n    case TRAINER_BRENDAN_LILYCOVE_TREECKO:\n')
        open(p, 'w').write(s)


def write_scripts():
    p = path('data/event_scripts.s'); ev = open(p).read()
    inc = ''
    for name, parts in SCRIPTS.items():
        d = path('data/maps', name)
        os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'scripts.inc'), 'w').write('\n'.join(parts))
        line = '\t.include "data/maps/%s/scripts.inc"\n' % name
        if line not in ev:
            inc += line
    anchor = '\t.include "data/maps/FolcloreBrasaAlta_Gym/scripts.inc"\n'
    ev = ev.replace(anchor, anchor + inc)
    open(p, 'w').write(ev)


if __name__ == '__main__':
    write_scripts()
    write_teams()
    patch_casa2f()
    patch_misc()
    print('ok', len(SCRIPTS), 'scripts,', len(TEAMS), 'times')
