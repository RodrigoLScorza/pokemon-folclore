#!/usr/bin/env python3
"""Desenha os mapas novos do Pokémon: Folclore (Ato 1).

Uso: python3 tools/folclore/build_maps.py [--render DIR]
Gera data/layouts/<Nome>/map.bin + border.bin e registra em layouts.json.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapbuild import Map, register_layout, W, B, GRASS, FLOWER, TALL, SIGN

LR = 'LAYOUT_LITTLEROOT_TOWN'
OD = 'LAYOUT_OLDALE_TOWN'
RB = 'LAYOUT_RUSTBORO_CITY'
H1 = 'LAYOUT_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F'
H2 = 'LAYOUT_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F'
M1 = 'LAYOUT_LITTLEROOT_TOWN_MAYS_HOUSE_1F'

MAPS = {}
ROOT_DIR = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def build(layout_id, name, primary, secondary):
    def deco(fn):
        MAPS[name] = (layout_id, primary, secondary, fn)
        return fn
    return deco


# Carimbos (recortes de arte do tileset) -------------------------------------
def big_house(m, x, y, mirror=False):
    """Sobrado 5x5 (porta em x+3,y+4; na versão espelhada, x+1,y+4)."""
    m.stamp(LR, 13 if mirror else 2, 4, 5, 5, x, y)


def small_house(m, x, y):
    """Casa térrea 4x4 (porta em x+1, y+3)."""
    m.stamp(OD, 4, 4, 4, 4, x, y)


def mailbox(m, x, y):
    m.set(x, y, SIGN)


# Vila Aurora -----------------------------------------------------------------
@build('LAYOUT_FOLCLORE_VILA_AURORA', 'FolcloreVilaAurora', 'gTileset_General', 'gTileset_Petalburg')
def vila_aurora():
    m = Map(26, 24)
    # moldura de mata
    m.forest(0, 0, 26, 2)
    m.forest(0, 22, 26, 2)
    m.forest(0, 0, 2, 24)
    m.forest(24, 0, 2, 24)
    # cantos mais fechados
    m.forest(2, 2, 2, 2); m.forest(22, 2, 2, 2)
    m.forest(2, 20, 4, 2); m.forest(20, 20, 4, 2)
    # saída norte para a Rota 1
    m.clear_trees(12, 0, 2, 4)
    m.path(12, 0, 2, 11)
    # praça central e calçadas até as casas
    m.path(6, 11, 14, 3)
    m.path(12, 14, 2, 4)
    m.path(8, 10, 1, 1)
    m.path(18, 10, 1, 1)
    m.path(6, 14, 1, 6)
    m.path(19, 14, 1, 6)
    m.paths_now()
    # casa do protagonista (porta em 8,9)
    big_house(m, 5, 5)
    mailbox(m, 10, 9)
    # casa da vizinha (Dona Cida) — sobrado espelhado, porta em 18,9
    big_house(m, 17, 5, mirror=True)
    mailbox(m, 16, 9)
    # casas térreas (portas em 6,19 e 19,19)
    small_house(m, 5, 16)
    small_house(m, 18, 16)
    # placa da vila e do contador de causos
    m.set(14, 10, SIGN)
    # canteiros
    for (x, y) in [(3, 10), (4, 11), (3, 12), (22, 10), (21, 11), (22, 12), (9, 16), (10, 17), (15, 16), (16, 17), (11, 19), (14, 19)]:
        m.set(x, y, FLOWER)
    # árvore solta perto da praça (sombra do contador)
    m.tree(15, 14)
    return m.finish()


# Casa do protagonista: térreo -----------------------------------------------
@build('LAYOUT_FOLCLORE_CASA_1F', 'FolcloreCasa1F', 'gTileset_Building', 'gTileset_BrendansMaysHouse')
def casa_1f():
    m = Map(11, 9, fill=W(0x201))
    # parede do fundo: escada à esquerda, janelas, cozinha à direita
    m.stamp(H1, 7, 0, 4, 4, 0, 0)     # escada (desce do quarto em 1,2)
    m.stamp(H1, 5, 0, 2, 3, 4, 0)     # janelas
    m.stamp(H1, 0, 0, 5, 3, 6, 0)     # cozinha
    m.rect(4, 3, 7, 1, W(0x205))      # sombra sob a parede
    # TV
    m.stamp(H1, 4, 3, 1, 2, 1, 4)
    # mesa de jantar com tapete
    m.stamp(H1, 1, 5, 6, 4, 5, 4)
    m.rect(6, 4, 3, 1, W(0x22E))      # borda de cima do tapete (sem a mesinha)
    # tapete da porta (saída em 2,8 e 3,8)
    m.stamp(H1, 8, 8, 2, 1, 2, 8)
    for y in range(4, 9):
        if (m.get(0, y) & 0x3FF) == 0x201:
            m.set(0, y, W(0x204))
    return m


# Casa do protagonista: quarto -----------------------------------------------
@build('LAYOUT_FOLCLORE_CASA_2F', 'FolcloreCasa2F', 'gTileset_Building', 'gTileset_BrendansMaysHouse')
def casa_2f():
    m = Map(9, 8, fill=W(0x201))
    m.stamp(H2, 6, 0, 3, 3, 0, 0)     # escada (desce em 1,1)
    m.stamp(H2, 2, 0, 2, 3, 3, 0)     # quadro na parede
    m.stamp(H2, 5, 0, 1, 3, 5, 0)     # relógio
    m.stamp(H2, 4, 0, 1, 3, 6, 0)     # TV e videogame
    m.stamp(H2, 0, 0, 2, 3, 7, 0)     # mesa com o PC
    m.stamp(H2, 0, 3, 3, 3, 6, 4)     # cama
    m.stamp(H2, 4, 3, 4, 4, 0, 3)     # tapete
    for y in range(3, 8):
        if (m.get(0, y) & 0x3FF) == 0x201:
            m.set(0, y, W(0x204))
    return m


# Rota 1 ----------------------------------------------------------------------
@build('LAYOUT_FOLCLORE_ROTA_1', 'FolcloreRota1', 'gTileset_General', 'gTileset_Rustboro')
def rota_1():
    m = Map(26, 40)
    m.forest(0, 0, 4, 40)
    m.forest(22, 0, 4, 40)
    # bosques que fecham o caminho e criam curvas
    m.forest(4, 0, 8, 2); m.forest(14, 0, 8, 2)
    m.forest(4, 30, 4, 6); m.forest(18, 22, 4, 6)
    m.forest(4, 14, 2, 4); m.forest(16, 8, 2, 2)
    # caminho em zigue-zague (entra em baixo em 12-13, sai em cima em 12-13)
    m.path(12, 34, 2, 6)
    m.path(8, 32, 6, 2)
    m.path(8, 24, 2, 8)
    m.path(8, 22, 8, 2)
    m.path(14, 14, 2, 8)
    m.path(12, 12, 4, 2)
    m.path(12, 0, 2, 12)
    m.paths_now()
    # mato alto (bioma de campo)
    m.rect(14, 30, 6, 6, TALL)
    m.rect(4, 22, 4, 6, TALL)
    m.rect(16, 14, 6, 6, TALL)
    m.rect(6, 4, 5, 6, TALL)
    m.rect(17, 3, 5, 4, TALL)
    # saliências para pular (atalho na volta)
    m.ledge(10, 28, 8)
    m.ledge(4, 12, 7)
    m.ledge(16, 11, 6)
    # placa da rota e flores
    m.set(11, 36, SIGN)
    for (x, y) in [(10, 18), (11, 19), (10, 20), (20, 37), (21, 38), (5, 38)]:
        m.set(x, y, FLOWER)
    m.tree(10, 16)
    return m.finish()


# Cidade Ipê -------------------------------------------------------------------
def calcada_house_gap(m, x, y, w, h):
    m.path(x, y, w, h, 'calcada')


@build('LAYOUT_FOLCLORE_CIDADE_IPE', 'FolcloreCidadeIpe', 'gTileset_General', 'gTileset_Rustboro')
def cidade_ipe():
    m = Map(34, 32)
    m.forest(0, 0, 34, 2); m.forest(0, 30, 34, 2)
    m.forest(0, 0, 2, 32); m.forest(32, 0, 2, 32)
    m.forest(2, 2, 2, 2); m.forest(30, 2, 2, 2); m.forest(2, 26, 4, 4); m.forest(28, 26, 4, 4)
    # entrada sul (Rota 1) e saída leste (Rota 2)
    m.clear_trees(16, 26, 2, 6)
    m.clear_trees(30, 14, 4, 2)
    # calçada da cidade
    m.path(4, 4, 26, 22, 'calcada')
    m.path(16, 26, 2, 6, 'calcada')
    m.path(30, 14, 4, 2, 'calcada')
    m.paths_now()
    # Sede da Scorza Corporation (portas em 16,12 e 17,12)
    m.stamp(RB, 7, 7, 10, 9, 12, 3)
    # Centro Pokémon (porta 7,11) e loja (porta 7,18)
    m.stamp(RB, 15, 35, 4, 4, 6, 8)
    m.stamp(RB, 15, 42, 4, 4, 6, 15)
    # Ginásio da Iracema (porta 27,12)
    m.stamp(RB, 24, 15, 6, 5, 24, 8)
    # casas (portas 26,23 e 8,24)
    m.stamp(RB, 31, 15, 5, 5, 24, 19)
    m.stamp(RB, 7, 34, 5, 5, 6, 20)
    # chafariz da praça
    m.stamp(RB, 27, 38, 3, 3, 16, 17)
    # postes
    for (x, y) in [(12, 14), (21, 14), (12, 20), (21, 20)]:
        m.stamp(RB, 19, 15, 1, 2, x, y)
    # placas: cidade e ginásio
    m.set(15, 25, SIGN)
    m.set(23, 12, SIGN)
    return m.finish()


# Sede da Scorza Corporation (laboratório) -----------------------------------
LAB = 'LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB'


@build('LAYOUT_FOLCLORE_SCORZA_1F', 'FolcloreScorza1F', 'gTileset_Building', 'gTileset_Lab')
def scorza_1f():
    m = Map(16, 13, fill=W(0x202))
    # parede do fundo, remontada: mesa com livros, estantes e o PC, painel
    m.stamp(LAB, 5, 0, 5, 3, 0, 0)      # bancada com livros (x0-4)
    m.stamp(LAB, 0, 0, 5, 3, 5, 0)      # estante, planta e computador (x5-9)
    for x in range(10, 16):              # parede lisa
        m.set(x, 0, B(0x208)); m.set(x, 1, B(0x20A)); m.set(x, 2, W(0x222))
    m.set(5, 2, W(0x222))
    # máquina de pesquisa (canto esquerdo)
    m.stamp(LAB, 10, 6, 3, 2, 1, 5)
    # estantes de arquivos (lado direito)
    m.stamp(LAB, 0, 5, 4, 3, 12, 4)
    # mesas de trabalho dos pesquisadores
    m.stamp(LAB, 0, 9, 3, 3, 1, 9)
    m.stamp(LAB, 10, 9, 3, 3, 13, 9)
    # vasos
    m.stamp(LAB, 2, 1, 1, 2, 11, 7)
    # tapete da porta (saída em 7,12 e 8,12)
    m.stamp(LAB, 6, 12, 2, 1, 7, 12)
    return m


# Rota 2 (bosque) ---------------------------------------------------------------
@build('LAYOUT_FOLCLORE_ROTA_2', 'FolcloreRota2', 'gTileset_General', 'gTileset_Rustboro')
def rota_2():
    m = Map(44, 18)
    m.forest(0, 0, 44, 6)
    m.forest(0, 14, 44, 4)
    m.forest(40, 6, 4, 8)
    m.forest(14, 6, 4, 2); m.forest(26, 12, 4, 2); m.forest(32, 6, 2, 2)
    # entrada da Trilha dos Pés Virados (mata fechada a leste)
    m.clear_trees(40, 8, 4, 2)
    m.path(0, 8, 12, 2)
    m.path(10, 10, 2, 2); m.path(10, 12, 10, 1)
    m.path(18, 8, 2, 4); m.path(18, 8, 12, 2)
    m.path(28, 10, 2, 2); m.path(28, 11, 16, 1)
    m.path(38, 8, 6, 2); m.path(38, 10, 2, 1)
    m.paths_now()
    m.rect(4, 10, 5, 4, TALL); m.rect(12, 6, 2, 6, TALL); m.rect(20, 6, 6, 2, TALL)
    m.rect(22, 10, 5, 2, TALL); m.rect(30, 12, 8, 2, TALL); m.rect(34, 6, 4, 4, TALL)
    m.set(37, 7, SIGN)
    for (x, y) in [(1, 11), (2, 12), (25, 9), (31, 9)]:
        m.set(x, y, FLOWER)
    return m.finish()


# Praia (tileset Dewford) --------------------------------------------------------
DW = 'LAYOUT_DEWFORD_TOWN'
SAND = W(0x124)


def praia_mar(m, x0):
    """Mar do lado direito, a partir da coluna x0 (borda de areia em x0)."""
    m.pattern(DW, 11, 8, 1, 1, x0, 0, 1, m.h)          # borda areia/mar
    m.pattern(DW, 12, 8, 1, 1, x0 + 1, 0, m.w - x0 - 1, m.h)


def praia_arvores(m, x, y, w, h):
    """Bosque de coqueiros: copa em todas as linhas e o tronco na última,
    para nenhuma árvore ficar cortada ao meio."""
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            m.set(xx, yy, 0x063A if yy == y + h - 1 else 0x0643)


@build('LAYOUT_FOLCLORE_ROTA_3', 'FolcloreRota3', 'gTileset_General', 'gTileset_Dewford')
def rota_3():
    m = Map(30, 28, fill=SAND)
    praia_arvores(m, 0, 0, 30, 3)
    praia_arvores(m, 0, 0, 4, 28)
    praia_arvores(m, 18, 0, 3, 8)
    m.rect(14, 0, 2, 3, SAND)                          # saída da Trilha
    praia_mar(m, 21)
    m.rect(5, 6, 5, 5, TALL); m.rect(10, 14, 6, 4, TALL); m.rect(4, 20, 6, 4, TALL); m.rect(16, 21, 4, 3, TALL)
    praia_arvores(m, 8, 11, 2, 2); praia_arvores(m, 16, 10, 3, 2)
    m.set(13, 4, SIGN)
    return m


@build('LAYOUT_FOLCLORE_VILA_MARE', 'FolcloreVilaMare', 'gTileset_General', 'gTileset_Dewford')
def vila_mare():
    m = Map(30, 26, fill=SAND)
    praia_arvores(m, 0, 0, 3, 26)
    praia_arvores(m, 0, 23, 22, 3)
    praia_arvores(m, 3, 0, 11, 2); praia_arvores(m, 16, 0, 5, 2)
    m.rect(14, 23, 2, 3, SAND)                         # saída sul (mangue)
    praia_mar(m, 21)
    m.stamp(DW, 11, 9, 3, 2, 21, 12)                   # píer
    m.stamp(DW, 1, 7, 4, 4, 4, 4)                      # Centro Pokémon (porta 5,7)
    m.stamp(DW, 1, 0, 5, 4, 15, 4)                     # casa do pescador (porta 17,7)
    m.stamp(DW, 7, 5, 4, 4, 4, 12)                     # casa (porta 5,15)
    m.stamp(DW, 16, 11, 4, 4, 15, 14)                  # casa (porta 16,17)
    m.stamp(DW, 5, 13, 6, 5, 8, 17)                    # ginásio da Janaína (porta 11,21)
    m.set(12, 9, SIGN); m.set(14, 21, SIGN)
    praia_arvores(m, 10, 11, 2, 2)
    return m


# Ginásio da Vila Maré (Janaína, Água) -------------------------------------------
GYMRB = 'LAYOUT_RUSTBORO_CITY_GYM'


@build('LAYOUT_FOLCLORE_GINASIO_MARE', 'FolcloreGinasioMare', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_mare():
    m = Map(11, 17, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)                  # palco da líder
    for y in range(4, 17):
        m.set(0, y, W(0x216))
    m.stamp(GYMRB, 2, 17, 1, 2, 2, 13)                 # estátuas
    m.stamp(GYMRB, 8, 17, 1, 2, 8, 13)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 16)                 # tapete (saída 5,16 e 6,16)
    return m


# Rota 4 (mangue) -------------------------------------------------------------------
@build('LAYOUT_FOLCLORE_ROTA_4', 'FolcloreRota4', 'gTileset_General', 'gTileset_Dewford')
def rota_4():
    m = Map(30, 30, fill=SAND)
    praia_arvores(m, 0, 0, 4, 30)
    praia_arvores(m, 4, 0, 10, 3); praia_arvores(m, 16, 0, 5, 3)
    praia_arvores(m, 4, 27, 10, 3); praia_arvores(m, 16, 27, 5, 3)
    praia_mar(m, 21)
    # braços de água do mangue entrando na areia
    m.pattern(DW, 12, 8, 1, 1, 14, 9, 7, 2)
    m.pattern(DW, 12, 8, 1, 1, 6, 18, 9, 2)
    m.rect(4, 4, 8, 4, TALL); m.rect(16, 13, 5, 4, TALL); m.rect(5, 21, 8, 4, TALL); m.rect(16, 21, 5, 4, TALL)
    praia_arvores(m, 8, 12, 4, 3); praia_arvores(m, 15, 4, 3, 2)
    m.set(13, 3, SIGN)
    return m


R116 = 'LAYOUT_ROUTE116'


def cave_mouth(m, x, y):
    """Paredão de pedra 7x4 com a boca de uma caverna (entrada em x+3, y+3)."""
    m.stamp(R116, 44, 5, 7, 4, x, y)


# Cerrado: Rota 5, Pequizal e Rota 6 (tileset Petalburg) ----------------------------
PB = 'LAYOUT_PETALBURG_CITY'


@build('LAYOUT_FOLCLORE_ROTA_5', 'FolcloreRota5', 'gTileset_General', 'gTileset_Petalburg')
def rota_5():
    m = Map(30, 32)
    m.forest(0, 0, 4, 32); m.forest(26, 0, 4, 32)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 10, 2)
    m.forest(4, 30, 10, 2); m.forest(16, 30, 10, 2)
    m.forest(4, 12, 6, 4); m.forest(18, 20, 8, 2); m.forest(20, 6, 2, 4)
    m.path(14, 0, 2, 8); m.path(10, 6, 6, 2); m.path(10, 6, 2, 12); m.path(10, 16, 10, 2)
    m.path(18, 16, 2, 8); m.path(14, 22, 6, 2); m.path(14, 22, 2, 10)
    m.paths_now()
    m.rect(16, 2, 8, 4, TALL); m.rect(4, 18, 6, 8, TALL); m.rect(20, 24, 6, 6, TALL); m.rect(12, 9, 6, 6, TALL)
    m.ledge(4, 10, 6); m.ledge(20, 14, 6)
    m.set(13, 2, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_PEQUIZAL', 'FolclorePequizal', 'gTileset_General', 'gTileset_Petalburg')
def pequizal():
    m = Map(32, 28)
    m.forest(0, 0, 32, 2); m.forest(0, 26, 32, 2); m.forest(0, 0, 2, 28); m.forest(30, 0, 2, 28)
    m.forest(2, 2, 2, 2); m.forest(28, 2, 2, 2); m.forest(2, 22, 4, 4)
    m.clear_trees(14, 0, 2, 2); m.clear_trees(14, 26, 2, 2)
    m.path(14, 0, 2, 28); m.path(4, 12, 24, 2); m.path(6, 8, 2, 4); m.path(22, 8, 2, 4)
    m.path(9, 20, 1, 2); m.path(19, 20, 1, 2)
    m.paths_now()
    m.stamp(PB, 12, 4, 6, 5, 4, 3)                      # ginásio do Tião (porta 7,7)
    m.stamp(PB, 19, 13, 4, 4, 21, 4)                    # Centro Pokémon (porta 22,7)
    m.stamp(PB, 24, 9, 4, 4, 24, 15)                    # loja (porta 25,18)
    m.stamp(PB, 9, 16, 4, 4, 8, 16)                     # casa (porta 9,19)
    m.stamp(PB, 19, 21, 4, 4, 18, 16)                   # casa (porta 19,19)
    m.set(13, 10, SIGN); m.set(3, 7, SIGN)
    for (x, y) in [(10, 9), (11, 10), (18, 9), (19, 10), (26, 22), (27, 23)]:
        m.set(x, y, FLOWER)
    m.tree(24, 22)
    return m.finish()


@build('LAYOUT_FOLCLORE_ROTA_6', 'FolcloreRota6', 'gTileset_General', 'gTileset_Petalburg')
def rota_6():
    m = Map(34, 34)
    m.forest(0, 0, 34, 2); m.forest(0, 32, 34, 2); m.forest(0, 0, 2, 34); m.forest(32, 0, 2, 34)
    m.clear_trees(14, 0, 2, 2)
    # trilha do cerrado até a gruta (sudeste)
    m.path(14, 0, 2, 10); m.path(14, 8, 16, 2); m.path(28, 8, 2, 20); m.path(22, 26, 8, 2)
    # acampamento do Corpo-Seco (oeste)
    m.path(4, 14, 12, 10); m.path(14, 10, 2, 4)
    m.paths_now()
    m.forest(2, 12, 2, 14); m.forest(4, 24, 12, 2); m.forest(16, 14, 2, 12)
    m.stamp(PB, 23, 22, 2, 2, 6, 16)                    # caixotes do acampamento
    m.stamp(PB, 23, 22, 2, 2, 11, 20)
    m.rect(18, 2, 12, 5, TALL); m.rect(4, 3, 9, 5, TALL); m.rect(20, 12, 7, 6, TALL); m.rect(18, 29, 14, 3, TALL)
    cave_mouth(m, 20, 22)                               # Gruta do Sumidouro (entrada 23,25)
    m.set(13, 3, SIGN)
    return m.finish()


# Ginásio do Pequizal (Tião, Inseto): colunas formam um labirinto -------------------
@build('LAYOUT_FOLCLORE_GINASIO_PEQUIZAL', 'FolcloreGinasioPequizal', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_pequizal():
    m = Map(11, 20, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 20):
        m.set(0, y, W(0x216))
    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    for x in (1, 2, 3, 4, 5, 6, 7, 8): coluna(x, 15)
    for x in (3, 4, 5, 6, 7, 8, 9, 10): coluna(x, 11)
    for x in (1, 2, 3, 4, 5, 6, 7, 8): coluna(x, 7)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 19)                  # tapete (saída 5,19 e 6,19)
    return m


# Ato 3: Gruta do Sumidouro, Rota 7 (subida da serra) e Cidade Tupã -------------------
CAVES = ['LAYOUT_GRANITE_CAVE_1F', 'LAYOUT_GRANITE_CAVE_B1F', 'LAYOUT_GRANITE_CAVE_B2F',
         'LAYOUT_ALTERING_CAVE', 'LAYOUT_ARTISAN_CAVE_B1F', 'LAYOUT_ARTISAN_CAVE_1F']
CAVE_DENY = {0x204, 0x206, 0x22F, 0x23C, 0x23D, 0x23E, 0x23F, 0xE8, 0x20E, 0x20F, 0x216, 0x217} | set(range(0x290, 0x2D0))
CAVE_EXIT = 0x3207   # tapete escuro de saída da caverna (anda e sai)


@build('LAYOUT_FOLCLORE_GRUTA_SUMIDOURO', 'FolcloreGrutaSumidouro', 'gTileset_General', 'gTileset_Cave')
def gruta_sumidouro():
    import autotile
    w, h = 36, 28
    mask = [0] * (w * h)

    def room(x, y, rw, rh):
        for yy in range(y, y + rh):
            for xx in range(x, x + rw):
                mask[yy * w + xx] = 1
    room(2, 20, 10, 5)     # entrada (vinda da Rota 6)
    room(4, 10, 3, 10)     # corredor para o norte
    room(4, 4, 14, 6)      # salão de cima
    room(17, 6, 6, 3)      # passagem para o leste
    room(22, 4, 4, 11)     # galeria do leste
    room(14, 10, 4, 8)     # poço do meio
    room(14, 15, 18, 4)    # corredor de baixo
    room(27, 19, 6, 6)     # saída (para a Rota 7)
    room(9, 13, 5, 3)      # bolsão escondido
    L = autotile.Learner(CAVES)
    m = Map(w, h)
    m.b = L.paint(mask, w, h, seed=7, deny=CAVE_DENY)
    m.set(6, 24, CAVE_EXIT)     # saída para a Rota 6
    m.set(30, 24, CAVE_EXIT)    # saída para a Rota 7
    return m


@build('LAYOUT_FOLCLORE_ROTA_7', 'FolcloreRota7', 'gTileset_General', 'gTileset_Mauville')
def rota_7():
    m = Map(28, 44)
    m.forest(0, 0, 4, 44); m.forest(24, 0, 4, 44)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2)
    m.forest(4, 40, 20, 4)
    # serra: a trilha sobe em zigue-zague
    m.path(14, 0, 2, 8); m.path(6, 6, 10, 2); m.path(6, 6, 2, 12); m.path(6, 16, 14, 2)
    m.path(18, 16, 2, 12); m.path(10, 26, 10, 2); m.path(10, 26, 2, 12); m.path(10, 36, 10, 2)
    m.paths_now()
    m.forest(9, 9, 8, 6); m.forest(4, 20, 12, 4); m.forest(21, 6, 3, 8)
    m.rect(16, 2, 7, 4, TALL); m.rect(9, 18, 8, 2, TALL); m.rect(13, 28, 10, 4, TALL); m.rect(4, 28, 5, 8, TALL)
    m.ledge(12, 24, 6); m.ledge(4, 26, 5)
    cave_mouth(m, 14, 32)        # saída da Gruta do Sumidouro (entrada 17,35)
    m.set(12, 2, SIGN)
    return m.finish()


MV = 'LAYOUT_MAUVILLE_CITY'


@build('LAYOUT_FOLCLORE_CIDADE_TUPA', 'FolcloreCidadeTupa', 'gTileset_General', 'gTileset_Mauville')
def cidade_tupa():
    m = Map(34, 30)
    m.forest(0, 0, 34, 2); m.forest(0, 28, 34, 2); m.forest(0, 0, 2, 30); m.forest(32, 0, 2, 30)
    m.forest(2, 2, 2, 2); m.forest(30, 2, 2, 2); m.forest(28, 24, 4, 4)
    m.clear_trees(14, 28, 2, 2); m.clear_trees(14, 0, 2, 2)
    m.path(14, 0, 2, 30); m.path(3, 11, 28, 2); m.path(7, 9, 2, 2); m.path(23, 9, 1, 2)
    m.path(7, 21, 1, 2); m.path(25, 21, 1, 2); m.path(19, 21, 1, 2)
    m.paths_now()
    m.stamp(MV, 5, 1, 6, 5, 4, 4)       # ginásio do Aruã (porta 7,8)
    m.stamp(MV, 21, 2, 4, 4, 22, 5)     # Centro Pokémon (porta 23,8)
    m.stamp(MV, 22, 11, 4, 4, 24, 18)   # loja (porta 25,21)
    m.stamp(MV, 18, 11, 4, 4, 6, 18)    # casa (porta 7,21)
    m.stamp(MV, 18, 11, 4, 4, 18, 18)   # casa (porta 19,21)
    m.set(13, 9, SIGN); m.set(11, 8, SIGN)
    for (x, y) in [(10, 14), (11, 15), (20, 14), (21, 15), (3, 24), (4, 25)]:
        m.set(x, y, FLOWER)
    return m.finish()


@build('LAYOUT_FOLCLORE_GINASIO_TUPA', 'FolcloreGinasioTupa', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_tupa():
    m = Map(11, 20, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 20):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # colunas em xadrez: o caminho serpenteia como um raio
    for x in (1, 2, 3, 4, 5, 6, 7, 8): coluna(x, 16)
    for x in (2, 3, 4, 5, 6, 7, 8, 9, 10): coluna(x, 12)
    for x in (1, 2, 3, 4, 5, 6, 7, 8): coluna(x, 8)
    for x in (3, 7): coluna(x, 5)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 19)
    return m


# Ato 3 (parte 2): Rota 8, Usina da Serra, Rota 9 e Vila Candeia -----------------------
@build('LAYOUT_FOLCLORE_ROTA_8', 'FolcloreRota8', 'gTileset_General', 'gTileset_Mauville')
def rota_8():
    m = Map(34, 40)
    m.forest(0, 0, 4, 40); m.forest(30, 0, 4, 40)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 14, 2); m.forest(4, 38, 10, 2); m.forest(16, 38, 14, 2)
    m.path(14, 0, 2, 40); m.path(8, 18, 8, 2); m.path(16, 26, 10, 2); m.path(24, 8, 2, 20); m.path(16, 8, 10, 2)
    m.paths_now()
    m.stamp(MV, 36, 11, 4, 4, 7, 14)       # Usina da Serra
    m.set(8, 17, W(0x2AC))                  # porta da usina
    m.forest(4, 4, 8, 8); m.forest(18, 12, 5, 12); m.forest(4, 24, 8, 4); m.forest(27, 30, 3, 8)
    m.rect(16, 2, 12, 5, TALL); m.rect(4, 30, 9, 7, TALL); m.rect(17, 29, 9, 6, TALL); m.rect(26, 10, 4, 12, TALL)
    m.ledge(4, 21, 9)
    m.set(13, 36, SIGN); m.set(11, 19, SIGN)
    return m.finish()


NM = 'LAYOUT_NEW_MAUVILLE_INSIDE'
USINA_EXIT = 0x3276   # porta de saída na parede de cima


@build('LAYOUT_FOLCLORE_USINA', 'FolcloreUsina', 'gTileset_General', 'gTileset_BikeShop')
def usina():
    import autotile
    w, h = 30, 22
    mask = [0] * (w * h)

    def room(x, y, rw, rh):
        for yy in range(y, y + rh):
            for xx in range(x, x + rw):
                mask[yy * w + xx] = 1
    room(12, 2, 6, 5)      # entrada
    room(3, 6, 24, 4)      # salão das turbinas
    room(3, 10, 4, 9)      # ala oeste
    room(23, 10, 4, 9)     # ala leste
    room(12, 10, 6, 5)     # sala de controle
    room(7, 15, 16, 4)     # gerador (onde está a máquina)
    L = autotile.Learner([NM])
    m = Map(w, h)
    m.b = L.paint(mask, w, h, seed=3, deny={0x22F, 0x2D7, 0x23E, 0x23F})
    m.set(14, 2, USINA_EXIT); m.set(15, 2, USINA_EXIT)
    m.set(8, 15, USINA_EXIT)        # escada escondida para o Laboratório Abandonado
    return m


@build('LAYOUT_FOLCLORE_ROTA_9', 'FolcloreRota9', 'gTileset_General', 'gTileset_Fallarbor')
def rota_9():
    m = Map(28, 40)
    m.forest(0, 0, 4, 40); m.forest(24, 0, 4, 40)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 38, 10, 2); m.forest(16, 38, 8, 2)
    # vale com neblina: a trilha se divide e volta a se juntar
    m.path(14, 30, 2, 10); m.path(6, 30, 10, 2); m.path(18, 30, 4, 2); m.path(6, 18, 2, 14); m.path(20, 18, 2, 14)
    m.path(6, 18, 16, 2); m.path(14, 0, 2, 20)
    m.clear_trees(0, 24, 6, 2); m.path(0, 24, 6, 2)      # desvio para a Lagoa Escura
    m.paths_now()
    m.forest(9, 21, 10, 8); m.forest(4, 4, 8, 10); m.forest(17, 6, 7, 9)
    m.rect(8, 32, 14, 5, TALL); m.rect(4, 20, 2, 10, TALL); m.rect(22, 20, 2, 10, TALL); m.rect(12, 3, 2, 12, TALL)
    m.set(13, 37, SIGN)
    return m.finish()


FB = 'LAYOUT_FALLARBOR_TOWN'


@build('LAYOUT_FOLCLORE_VILA_CANDEIA', 'FolcloreVilaCandeia', 'gTileset_General', 'gTileset_Fallarbor')
def vila_candeia():
    m = Map(30, 26)
    m.forest(0, 0, 30, 2); m.forest(0, 24, 30, 2); m.forest(0, 0, 2, 26); m.forest(28, 0, 2, 26)
    m.clear_trees(14, 24, 2, 2); m.clear_trees(14, 0, 2, 2)
    m.path(14, 0, 2, 26); m.path(3, 11, 24, 2); m.path(6, 9, 1, 2); m.path(22, 9, 1, 2)
    m.paths_now()
    m.stamp(FB, 6, 3, 5, 5, 4, 4)       # ginásio da Dona Lurdes (porta 6,8)
    m.stamp(FB, 13, 4, 4, 4, 21, 5)     # Centro Pokémon (porta 22,8)
    m.stamp(FB, 14, 12, 4, 4, 20, 15)   # loja (porta 21,18)
    m.stamp(FB, 0, 3, 4, 4, 4, 15)      # casa (porta 5,18)
    m.stamp(FB, 5, 14, 4, 4, 9, 17)     # casa com antena (porta 10,20)
    m.forest(24, 15, 4, 6); m.forest(2, 21, 3, 3)
    m.set(13, 21, SIGN); m.set(10, 9, SIGN)
    for (x, y) in [(17, 15), (18, 16), (12, 4), (13, 5), (25, 3), (3, 3)]:
        m.set(x, y, FLOWER)
    return m.finish()


@build('LAYOUT_FOLCLORE_GINASIO_CANDEIA', 'FolcloreGinasioCandeia', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_candeia():
    m = Map(11, 20, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 20):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # corredores estreitos, como as ruas escuras da vila
    for y in (5, 9, 13):
        for x in (2, 4, 6, 8, 10):
            coluna(x, y)
    for x in (1, 3, 5, 7, 9):
        coluna(x, 16)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 19)
    return m


# Ato 3/4: Rota 10 (ponte velha), Rota 11 (canavial) e Brasa Alta ------------------
R114 = 'LAYOUT_ROUTE114'


@build('LAYOUT_FOLCLORE_ROTA_10', 'FolcloreRota10', 'gTileset_General', 'gTileset_Fallarbor')
def rota_10():
    m = Map(28, 44)
    m.forest(0, 0, 4, 44); m.forest(24, 0, 4, 44)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 42, 10, 2); m.forest(16, 42, 8, 2)
    m.path(14, 0, 2, 16); m.path(14, 28, 2, 16); m.path(6, 34, 8, 2); m.path(16, 8, 6, 2)
    m.paths_now()
    m.stamp(R114, 14, 21, 12, 12, 8, 16)   # rio com a ponte velha (ponte em x13..16)
    m.forest(4, 16, 4, 12); m.forest(20, 16, 4, 12)
    m.rect(4, 4, 9, 8, TALL); m.rect(17, 11, 6, 4, TALL); m.rect(4, 37, 9, 4, TALL); m.rect(17, 30, 6, 10, TALL)
    m.forest(4, 28, 3, 5); m.forest(21, 2, 3, 5)
    m.set(13, 40, SIGN); m.set(12, 14, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_ROTA_11', 'FolcloreRota11', 'gTileset_General', 'gTileset_Lavaridge')
def rota_11():
    m = Map(28, 40)
    m.forest(0, 0, 4, 40); m.forest(24, 0, 4, 40)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 38, 10, 2); m.forest(16, 38, 8, 2)
    # canavial: muito mato alto com corredores
    m.path(14, 30, 2, 10); m.path(8, 30, 8, 2); m.path(8, 20, 2, 12); m.path(8, 20, 12, 2); m.path(18, 10, 2, 12)
    m.path(14, 10, 6, 2); m.path(14, 0, 2, 12)
    m.paths_now()
    m.rect(4, 2, 10, 8, TALL); m.rect(16, 2, 8, 8, TALL); m.rect(4, 10, 10, 10, TALL); m.rect(20, 12, 4, 18, TALL)
    m.rect(10, 22, 10, 8, TALL); m.rect(4, 22, 4, 16, TALL); m.rect(16, 32, 8, 6, TALL)
    m.ledge(10, 25, 6)
    m.set(13, 36, SIGN)
    return m.finish()


LV = 'LAYOUT_LAVARIDGE_TOWN'


@build('LAYOUT_FOLCLORE_BRASA_ALTA', 'FolcloreBrasaAlta', 'gTileset_General', 'gTileset_Lavaridge')
def brasa_alta():
    m = Map(32, 28)
    m.forest(0, 0, 32, 2); m.forest(0, 26, 32, 2); m.forest(0, 0, 2, 28); m.forest(30, 0, 2, 28)
    m.clear_trees(14, 26, 2, 2); m.clear_trees(14, 0, 2, 2)
    m.path(14, 0, 2, 28); m.path(3, 10, 26, 2); m.path(6, 9, 2, 1); m.path(21, 8, 1, 2); m.path(26, 8, 1, 2)
    m.paths_now()
    m.stamp(LV, 2, 11, 6, 5, 3, 4)       # ginásio do Malasartes (porta 6,8)
    m.stamp(LV, 8, 3, 4, 4, 20, 5)       # Centro Pokémon (porta 21,8)
    m.stamp(LV, 14, 2, 4, 4, 25, 5)      # loja (porta 26,8)
    m.stamp(LV, 2, 2, 6, 5, 4, 16)       # fonte termal
    m.stamp(LV, 11, 12, 4, 4, 19, 17)    # casa (porta 20,20)
    m.stamp(LV, 15, 12, 4, 4, 24, 17)    # casa (porta 25,20)
    m.set(13, 12, SIGN); m.set(9, 8, SIGN)
    for (x, y) in [(11, 14), (12, 15), (17, 14), (11, 22), (12, 23)]:
        m.set(x, y, FLOWER)
    return m.finish()


@build('LAYOUT_FOLCLORE_GINASIO_BRASA', 'FolcloreGinasioBrasa', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_brasa():
    m = Map(11, 20, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 20):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # duas fileiras de colunas com uma só passagem cada, alternando os lados
    for x in range(2, 11):
        coluna(x, 15)
    for x in range(1, 10):
        coluna(x, 11)
    for x in range(2, 11):
        coluna(x, 7)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 19)
    return m


# Atos 4 e 5: do Monte Brasa até a Liga --------------------------------------------
def cave_from_rooms(w, h, rooms, layouts, deny, seed):
    import autotile
    mask = [0] * (w * h)
    for (x, y, rw, rh) in rooms:
        for yy in range(y, y + rh):
            for xx in range(x, x + rw):
                mask[yy * w + xx] = 1
    m = Map(w, h)
    m.b = autotile.Learner(layouts).paint(mask, w, h, seed=seed, deny=deny)
    return m


VOLCAO = ['LAYOUT_FIERY_PATH', 'LAYOUT_MAGMA_HIDEOUT_1F']


@build('LAYOUT_FOLCLORE_MONTE_BRASA', 'FolcloreMonteBrasa', 'gTileset_General', 'gTileset_Lavaridge')
def monte_brasa():
    rooms = [(12, 22, 8, 4), (14, 15, 4, 7), (4, 13, 24, 3), (4, 5, 4, 8), (24, 5, 4, 8), (8, 4, 16, 3), (12, 1, 8, 4)]
    m = cave_from_rooms(32, 27, rooms, VOLCAO, set(), 5)
    for x in (15, 16):          # saída do vulcão (como no Caminho de Fogo)
        m.set(x, 24, 0x3308); m.set(x, 25, 0x3309); m.set(x, 26, 0x060E)
    return m


@build('LAYOUT_FOLCLORE_ROTA_12', 'FolcloreRota12', 'gTileset_General', 'gTileset_Lavaridge')
def rota_12():
    m = Map(30, 44)
    m.forest(0, 0, 4, 44); m.forest(26, 0, 4, 44)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 10, 2); m.forest(4, 42, 10, 2); m.forest(16, 42, 10, 2)
    m.path(14, 0, 2, 44); m.path(16, 32, 6, 2)
    m.paths_now()
    cave_mouth(m, 19, 27)                 # Monte Brasa (entrada 22,30)
    m.rect(4, 4, 8, 10, TALL); m.rect(18, 4, 8, 8, TALL); m.rect(4, 20, 8, 8, TALL); m.rect(4, 34, 8, 6, TALL)
    m.forest(18, 14, 8, 8); m.forest(8, 29, 4, 4)
    m.ledge(4, 17, 9)
    m.set(13, 40, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_ROTA_13', 'FolcloreRota13', 'gTileset_General', 'gTileset_Dewford')
def rota_13():
    m = Map(30, 40, fill=SAND)
    praia_arvores(m, 0, 0, 4, 40); praia_arvores(m, 26, 0, 4, 40)
    praia_arvores(m, 4, 0, 10, 2); praia_arvores(m, 16, 0, 10, 2); praia_arvores(m, 4, 38, 10, 2); praia_arvores(m, 16, 38, 10, 2)
    # dunas: bosques de coqueiros no meio da areia
    praia_arvores(m, 8, 6, 4, 4); praia_arvores(m, 18, 10, 6, 4); praia_arvores(m, 6, 18, 6, 4)
    praia_arvores(m, 16, 22, 4, 6); praia_arvores(m, 6, 30, 4, 4); praia_arvores(m, 20, 32, 4, 4)
    m.set(13, 36, SIGN)
    return m


@build('LAYOUT_FOLCLORE_ITAPUA', 'FolcloreItapua', 'gTileset_General', 'gTileset_Dewford')
def itapua():
    m = Map(30, 26, fill=SAND)
    praia_arvores(m, 0, 0, 3, 26); praia_arvores(m, 27, 0, 3, 26)
    praia_arvores(m, 3, 0, 11, 2); praia_arvores(m, 16, 0, 11, 2)
    praia_arvores(m, 3, 24, 11, 2); praia_arvores(m, 16, 24, 11, 2)
    m.stamp(DW, 1, 7, 4, 4, 4, 4)         # Centro Pokémon (porta 5,7)
    m.stamp(DW, 5, 13, 6, 5, 18, 4)       # ginásio do Bento (porta 21,8)
    m.stamp(DW, 1, 0, 5, 4, 4, 15)        # casa (porta 6,18)
    m.stamp(DW, 7, 5, 4, 4, 20, 16)       # casa (porta 21,19)
    praia_arvores(m, 10, 10, 2, 2); praia_arvores(m, 18, 11, 2, 2)
    m.set(13, 21, SIGN); m.set(17, 8, SIGN)
    return m


@build('LAYOUT_FOLCLORE_ROTA_14', 'FolcloreRota14', 'gTileset_General', 'gTileset_Dewford')
def rota_14():
    m = Map(28, 40)
    m.forest(0, 0, 4, 40); m.forest(24, 0, 4, 40)
    m.forest(4, 38, 10, 2); m.forest(16, 38, 8, 2); m.forest(4, 0, 20, 2)
    m.path(14, 8, 2, 32); m.path(6, 20, 8, 2); m.path(6, 10, 2, 12); m.path(6, 8, 10, 2)
    m.paths_now()
    cave_mouth(m, 9, 2)                   # Caverna do Mapinguari (entrada 12,5)
    m.path(12, 6, 2, 2)
    m.rect(17, 4, 7, 12, TALL); m.rect(8, 23, 6, 8, TALL); m.rect(17, 26, 7, 10, TALL)
    m.forest(8, 12, 6, 7); m.ledge(16, 18, 8)
    m.set(13, 36, SIGN)
    return m.finish()


GRANITO = ['LAYOUT_VICTORY_ROAD_1F', 'LAYOUT_GRANITE_CAVE_1F', 'LAYOUT_GRANITE_CAVE_B1F']


@build('LAYOUT_FOLCLORE_CAVERNA_MAPINGUARI', 'FolcloreCavernaMapinguari', 'gTileset_General', 'gTileset_Cave')
def caverna_mapinguari():
    rooms = [(3, 20, 8, 5), (5, 10, 3, 10), (5, 7, 22, 4), (24, 11, 3, 10), (14, 11, 4, 6), (18, 18, 12, 4), (26, 20, 6, 5)]
    m = cave_from_rooms(36, 27, rooms, GRANITO, CAVE_DENY, 9)
    m.set(6, 24, CAVE_EXIT); m.set(29, 24, CAVE_EXIT)
    return m


@build('LAYOUT_FOLCLORE_ROTA_15', 'FolcloreRota15', 'gTileset_General', 'gTileset_Fortree')
def rota_15():
    m = Map(28, 40)
    m.forest(0, 0, 4, 40); m.forest(24, 0, 4, 40)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 38, 20, 2)
    m.path(14, 0, 2, 30); m.path(14, 28, 6, 2); m.path(8, 14, 8, 2)
    m.paths_now()
    cave_mouth(m, 15, 31)                 # saída da Caverna do Mapinguari (entrada 18,34)
    m.path(17, 35, 4, 2); m.path(19, 28, 2, 9)
    m.rect(4, 4, 8, 8, TALL); m.rect(18, 4, 6, 10, TALL); m.rect(4, 18, 9, 10, TALL); m.rect(4, 31, 8, 6, TALL)
    m.forest(17, 16, 7, 8); m.ledge(4, 16, 4)
    m.set(13, 2, SIGN)
    return m.finish()


FT = 'LAYOUT_FORTREE_CITY'


@build('LAYOUT_FOLCLORE_CIDADE_JACI', 'FolcloreCidadeJaci', 'gTileset_General', 'gTileset_Fortree')
def cidade_jaci():
    m = Map(32, 28)
    m.forest(0, 0, 32, 2); m.forest(0, 26, 32, 2); m.forest(0, 0, 2, 28); m.forest(30, 0, 2, 28)
    m.clear_trees(14, 26, 2, 2); m.clear_trees(14, 0, 2, 2)
    m.path(14, 0, 2, 28); m.path(3, 13, 26, 2); m.path(6, 11, 1, 2); m.path(22, 11, 1, 2)
    m.paths_now()
    m.stamp(FT, 4, 3, 4, 4, 5, 8)         # Centro Pokémon (porta 6,11)
    m.stamp(FT, 19, 7, 6, 5, 19, 7)       # ginásio do Cauã (porta 22,11)
    m.stamp(FT, 3, 11, 4, 4, 5, 17)       # loja (porta 6,20)
    m.stamp(FT, 8, 1, 5, 6, 20, 17)       # casa na árvore
    m.stamp(FT, 8, 1, 5, 6, 4, 2)         # casa na árvore
    m.forest(24, 2, 6, 5); m.forest(9, 17, 4, 6)
    m.set(13, 23, SIGN); m.set(18, 12, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_GINASIO_JACI', 'FolcloreGinasioJaci', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_jaci():
    m = Map(11, 22, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 22):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # um corredor que serpenteia como a Cobra Grande
    for x in range(1, 10): coluna(x, 17)
    for x in range(2, 11): coluna(x, 13)
    for x in range(1, 10): coluna(x, 9)
    for x in range(2, 11): coluna(x, 5)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 21)
    return m


@build('LAYOUT_FOLCLORE_ROTA_16', 'FolcloreRota16', 'gTileset_General', 'gTileset_Fortree')
def rota_16():
    m = Map(28, 44)
    m.forest(0, 0, 4, 44); m.forest(24, 0, 4, 44)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 42, 10, 2); m.forest(16, 42, 8, 2)
    m.path(14, 0, 2, 44)
    m.paths_now()
    # o rio corre ao lado da trilha
    m.rect(17, 2, 7, 40, 0x1170)
    m.rect(4, 2, 7, 40, 0x1170)
    m.rect(11, 6, 3, 8, TALL); m.rect(16, 20, 1, 10, TALL); m.rect(11, 28, 3, 10, TALL)
    m.set(13, 40, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_SANTUARIO', 'FolcloreSantuario', 'gTileset_General', 'gTileset_Fortree')
def santuario():
    m = Map(34, 36)
    m.forest(0, 0, 34, 2); m.forest(0, 34, 34, 2); m.forest(0, 0, 3, 36); m.forest(31, 0, 3, 36)
    m.clear_trees(14, 34, 2, 2); m.clear_trees(14, 0, 2, 2)
    # floresta alagada: lagoas e bosques, com a trilha em zigue-zague até o altar
    m.path(14, 28, 2, 8); m.path(6, 28, 10, 2); m.path(6, 20, 2, 10); m.path(6, 20, 20, 2); m.path(24, 12, 2, 10)
    m.path(12, 12, 14, 2); m.path(12, 6, 2, 8); m.path(12, 6, 4, 2); m.path(14, 0, 2, 8)
    m.paths_now()
    WATER = 0x1170   # água (elevação 1, como nos lagos do Emerald)
    for (x, y, w, h) in [(3, 2, 8, 9), (17, 2, 14, 9), (9, 23, 13, 4), (17, 14, 6, 5), (3, 23, 3, 10), (26, 14, 5, 18), (17, 28, 8, 6)]:
        m.rect(x, y, w, h, WATER)
    m.forest(8, 14, 3, 5); m.forest(3, 13, 3, 6); m.forest(9, 30, 4, 4)
    m.rect(14, 15, 3, 4, TALL); m.rect(23, 23, 3, 4, TALL)
    return m.finish()


@build('LAYOUT_FOLCLORE_ROTA_17', 'FolcloreRota17', 'gTileset_General', 'gTileset_EverGrande')
def rota_17():
    m = Map(28, 40)
    m.forest(0, 0, 4, 40); m.forest(24, 0, 4, 40)
    m.forest(4, 0, 10, 2); m.forest(16, 0, 8, 2); m.forest(4, 38, 10, 2); m.forest(16, 38, 8, 2)
    m.path(14, 0, 2, 40); m.path(6, 18, 8, 2); m.path(16, 26, 6, 2)
    m.paths_now()
    m.rect(4, 3, 9, 13, TALL); m.rect(17, 3, 7, 20, TALL); m.rect(4, 22, 9, 14, TALL); m.rect(17, 29, 7, 8, TALL)
    m.ledge(17, 24, 7); m.ledge(4, 20, 2)
    m.set(13, 36, SIGN)
    return m.finish()


EG = 'LAYOUT_EVER_GRANDE_CITY'


@build('LAYOUT_FOLCLORE_PLANALTO', 'FolclorePlanalto', 'gTileset_General', 'gTileset_EverGrande')
def planalto():
    m = Map(30, 24)
    m.forest(0, 0, 30, 2); m.forest(0, 22, 30, 2); m.forest(0, 0, 2, 24); m.forest(28, 0, 2, 24)
    m.clear_trees(14, 22, 2, 2)
    m.path(14, 9, 2, 15); m.path(5, 15, 20, 2)
    m.paths_now()
    m.stamp(EG, 13, 0, 11, 7, 10, 2)      # sede da Liga (porta 15,7)
    m.stamp(EG, 26, 45, 4, 4, 21, 11)     # Centro Pokémon (porta 22,14)
    for (x, y) in [(5, 10), (6, 11), (24, 19), (25, 18), (5, 19), (6, 20)]:
        m.set(x, y, FLOWER)
    m.set(13, 18, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_LIGA', 'FolcloreLiga', 'gTileset_Building', 'gTileset_RustboroGym')
def liga():
    m = Map(11, 40, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 40):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # cinco salões separados por paredes de colunas; cada membro guarda a passagem
    for y in (31, 24, 17, 10):
        for x in range(1, 11):
            if x != 5:
                coluna(x, y)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 39)
    return m


# Pendências e pós-jogo ------------------------------------------------------------
@build('LAYOUT_FOLCLORE_GINASIO_IPE', 'FolcloreGinasioIpe', 'gTileset_Building', 'gTileset_RustboroGym')
def ginasio_ipe():
    m = Map(11, 18, fill=W(0x201))
    m.stamp(GYMRB, 0, 0, 11, 4, 0, 0)
    for y in range(4, 18):
        m.set(0, y, W(0x216))

    def coluna(x, y):
        m.stamp(GYMRB, 2, 17, 1, 2, x, y)
    # colunas como penas: duas fileiras abertas nas pontas
    for x in range(1, 9): coluna(x, 13)
    for x in range(3, 11): coluna(x, 8)
    m.stamp(GYMRB, 5, 19, 2, 1, 5, 17)
    return m


@build('LAYOUT_FOLCLORE_LAGOA_ESCURA', 'FolcloreLagoaEscura', 'gTileset_General', 'gTileset_Fallarbor')
def lagoa_escura():
    m = Map(28, 24)
    m.forest(0, 0, 28, 2); m.forest(0, 22, 28, 2); m.forest(0, 0, 2, 24); m.forest(26, 0, 2, 24)
    m.clear_trees(26, 10, 2, 2)
    m.path(16, 10, 12, 2); m.path(16, 4, 2, 16); m.path(4, 18, 14, 2); m.path(4, 4, 14, 2)
    m.paths_now()
    m.rect(5, 7, 9, 9, 0x1170)          # a lagoa escura
    m.rect(19, 3, 6, 6, TALL); m.rect(19, 13, 6, 7, TALL); m.rect(2, 2, 2, 20, TALL)
    m.set(18, 12, SIGN)
    return m.finish()


@build('LAYOUT_FOLCLORE_ILHA_GRANDE', 'FolcloreIlhaGrande', 'gTileset_General', 'gTileset_Dewford')
def ilha_grande():
    m = Map(30, 26, fill=SAND)
    m.rect(0, 0, 30, 3, 0x1170); m.rect(0, 23, 30, 3, 0x1170); m.rect(0, 0, 3, 26, 0x1170); m.rect(27, 0, 3, 26, 0x1170)
    praia_arvores(m, 5, 4, 6, 4); praia_arvores(m, 19, 5, 6, 5); praia_arvores(m, 8, 15, 4, 5)
    m.rect(14, 10, 4, 4, TALL); m.rect(20, 15, 5, 5, TALL); m.rect(4, 10, 4, 4, TALL)
    return m


@build('LAYOUT_FOLCLORE_ILHA_SACI', 'FolcloreIlhaSaci', 'gTileset_General', 'gTileset_Petalburg')
def ilha_saci():
    m = Map(30, 26)
    m.rect(0, 0, 30, 2, 0x1170); m.rect(0, 24, 30, 2, 0x1170); m.rect(0, 0, 2, 26, 0x1170); m.rect(28, 0, 2, 26, 0x1170)
    m.path(14, 4, 2, 19); m.path(5, 12, 20, 2)
    m.paths_now()
    m.forest(3, 3, 9, 7); m.forest(18, 3, 9, 7); m.forest(3, 16, 8, 6); m.forest(19, 16, 8, 6)
    m.rect(11, 15, 3, 7, TALL); m.rect(16, 15, 3, 7, TALL); m.rect(3, 10, 2, 2, TALL)
    return m.finish()


@build('LAYOUT_FOLCLORE_LABORATORIO', 'FolcloreLaboratorio', 'gTileset_General', 'gTileset_BikeShop')
def laboratorio():
    rooms = [(3, 2, 6, 5), (3, 7, 3, 10), (3, 15, 24, 4), (22, 2, 5, 13), (12, 6, 10, 4), (12, 10, 3, 5)]
    m = cave_from_rooms(30, 22, rooms, [NM], {0x22F, 0x2D7, 0x23E, 0x23F}, 11)
    m.set(5, 2, USINA_EXIT); m.set(6, 2, USINA_EXIT)
    return m


# Mata Fechada: trilha de verdade entre a Rota 2 e a Rota 3 (no lugar do tabuleiro)
@build('LAYOUT_FOLCLORE_MATA_FECHADA', 'FolcloreMataFechada', 'gTileset_General', 'gTileset_Petalburg')
def mata_fechada():
    m = Map(40, 28)
    m.forest(0, 0, 40, 28)
    # a trilha serpenteia pela mata; o mato alto cobre boa parte do caminho
    m.clear_trees(0, 8, 12, 2); m.clear_trees(10, 8, 2, 11); m.clear_trees(10, 17, 16, 2)
    m.clear_trees(24, 4, 2, 15); m.clear_trees(24, 4, 10, 2); m.clear_trees(32, 4, 2, 19)
    m.clear_trees(14, 21, 20, 2); m.clear_trees(14, 21, 2, 7)
    m.path(0, 8, 12, 2); m.path(24, 4, 10, 2); m.path(14, 21, 2, 7)
    m.paths_now()
    m.rect(10, 8, 2, 11, TALL); m.rect(10, 17, 16, 2, TALL); m.rect(24, 6, 2, 13, TALL)
    m.rect(32, 6, 2, 17, TALL); m.rect(16, 21, 18, 2, TALL)
    # clareiras com mais mato
    m.clear_trees(3, 11, 6, 5); m.rect(3, 11, 6, 5, TALL); m.clear_trees(8, 13, 2, 1)
    m.clear_trees(15, 7, 7, 8); m.rect(15, 7, 7, 8, TALL); m.clear_trees(18, 15, 2, 2); m.rect(18, 15, 2, 2, TALL)
    m.clear_trees(27, 9, 4, 9); m.rect(27, 9, 4, 9, TALL); m.clear_trees(26, 13, 1, 1)
    m.clear_trees(19, 24, 10, 3); m.rect(19, 24, 10, 3, TALL); m.clear_trees(19, 23, 2, 1)
    m.set(1, 10, SIGN)
    return m.finish()


def run(render_dir=None):
    for name, (lid, prim, sec, fn) in MAPS.items():
        m = fn()
        border = None
        if prim == 'gTileset_Building':  # interiores: a mesma borda preta dos mapas do Emerald
            import struct
            src = 'LittlerootTown_ProfessorBirchsLab' if sec == 'gTileset_Lab' else 'LittlerootTown_BrendansHouse_2F'
            border = list(struct.unpack('<4H', open(os.path.join(ROOT_DIR, 'data/layouts', src, 'border.bin'), 'rb').read()))
        if sec == 'gTileset_Cave':
            import struct
            border = list(struct.unpack('<4H', open(os.path.join(ROOT_DIR, 'data/layouts/GraniteCave_1F/border.bin'), 'rb').read()))
        m.save(name, border)
        register_layout(lid, name, m.w, m.h, prim, sec)
        if render_dir:
            import maptool
            from PIL import Image
            ts = maptool.Tileset(prim, sec)
            img = maptool.render_blocks(ts, m.b, m.w, m.h)
            maptool.coords_overlay(img, 2).save(os.path.join(render_dir, name + '.png'))
        print('ok', name, m.w, m.h)


if __name__ == '__main__':
    rd = sys.argv[sys.argv.index('--render') + 1] if '--render' in sys.argv else None
    run(rd)
