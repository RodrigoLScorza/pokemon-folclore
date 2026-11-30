#!/usr/bin/env python3
"""Gera os map.json dos mapas novos do Pokémon: Folclore (Ato 1) e registra o grupo de mapas.

Os scripts (falas e cenas) ficam escritos à mão em data/maps/<Mapa>/scripts.inc.
"""
import json, glob, re, os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def obj(gfx, x, y, script, move='MOVEMENT_TYPE_FACE_DOWN', flag='0', local_id=None, rx=0, ry=0, elev=3):
    o = {}
    if local_id:
        o['local_id'] = local_id
    o.update({'graphics_id': gfx, 'x': x, 'y': y, 'elevation': elev, 'movement_type': move,
              'movement_range_x': rx, 'movement_range_y': ry, 'trainer_type': 'TRAINER_TYPE_NONE',
              'trainer_sight_or_berry_tree_id': '0', 'script': script, 'flag': flag})
    return o


def warp(x, y, dest, wid, elev=0):
    return {'x': x, 'y': y, 'elevation': elev, 'dest_map': dest, 'dest_warp_id': str(wid)}


def sign(x, y, script, elev=0):
    return {'type': 'sign', 'x': x, 'y': y, 'elevation': elev, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': script}


def coord(x, y, var, value, script):
    return {'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': var, 'var_value': str(value), 'script': script}


def conn(mapid, direction, offset):
    return {'map': mapid, 'offset': offset, 'direction': direction}


def mapjson(name, mid, layout, music, mapsec, mtype, objects, warps, bgs=(), conns=None, coords=(),
            weather='WEATHER_SUNNY', show_name=True, running=True, cycling=False, escaping=False):
    indoor = mtype == 'MAP_TYPE_INDOOR'
    return {
        'id': mid, 'name': name, 'layout': layout, 'music': music, 'region': 'REGION_HOENN',
        'region_map_section': mapsec, 'requires_flash': False,
        'weather': 'WEATHER_NONE' if indoor else weather, 'map_type': mtype,
        'allow_cycling': cycling, 'allow_escaping': escaping, 'allow_running': running,
        'show_map_name': show_name and not indoor, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL',
        'connections': conns, 'object_events': list(objects), 'warp_events': list(warps),
        'coord_events': list(coords), 'bg_events': list(bgs),
    }


MAPS = []


def add(m):
    MAPS.append(m)


A = 'MAP_FOLCLORE_VILA_AURORA'
C1 = 'MAP_FOLCLORE_CASA_1F'
C2 = 'MAP_FOLCLORE_CASA_2F'
CC = 'MAP_FOLCLORE_CASA_CIDA'
R1 = 'MAP_FOLCLORE_ROTA_1'
IPE = 'MAP_FOLCLORE_CIDADE_IPE'
SC = 'MAP_FOLCLORE_SCORZA_1F'
PC = 'MAP_FOLCLORE_CIDADE_IPE_POKEMON_CENTER_1F'
MART = 'MAP_FOLCLORE_CIDADE_IPE_MART'
R2 = 'MAP_FOLCLORE_ROTA_2'
R3 = 'MAP_FOLCLORE_ROTA_3'
VM = 'MAP_FOLCLORE_VILA_MARE'
VMPC = 'MAP_FOLCLORE_VILA_MARE_POKEMON_CENTER_1F'
GYM2 = 'MAP_FOLCLORE_VILA_MARE_GYM'
R4 = 'MAP_FOLCLORE_ROTA_4'
R5 = 'MAP_FOLCLORE_ROTA_5'
PQ = 'MAP_FOLCLORE_PEQUIZAL'
PQPC = 'MAP_FOLCLORE_PEQUIZAL_POKEMON_CENTER_1F'
PQMART = 'MAP_FOLCLORE_PEQUIZAL_MART'
GYM3 = 'MAP_FOLCLORE_PEQUIZAL_GYM'
R6 = 'MAP_FOLCLORE_ROTA_6'
GRUTA = 'MAP_FOLCLORE_GRUTA_SUMIDOURO'
R7 = 'MAP_FOLCLORE_ROTA_7'
TUPA = 'MAP_FOLCLORE_CIDADE_TUPA'
TUPAPC = 'MAP_FOLCLORE_CIDADE_TUPA_POKEMON_CENTER_1F'
TUPAMART = 'MAP_FOLCLORE_CIDADE_TUPA_MART'
GYM4 = 'MAP_FOLCLORE_CIDADE_TUPA_GYM'
R8 = 'MAP_FOLCLORE_ROTA_8'
USINA = 'MAP_FOLCLORE_USINA'
R9 = 'MAP_FOLCLORE_ROTA_9'
CAND = 'MAP_FOLCLORE_VILA_CANDEIA'
CANDPC = 'MAP_FOLCLORE_VILA_CANDEIA_POKEMON_CENTER_1F'
CANDMART = 'MAP_FOLCLORE_VILA_CANDEIA_MART'
GYM5 = 'MAP_FOLCLORE_VILA_CANDEIA_GYM'
R10 = 'MAP_FOLCLORE_ROTA_10'
R11 = 'MAP_FOLCLORE_ROTA_11'
BRASA = 'MAP_FOLCLORE_BRASA_ALTA'
BRASAPC = 'MAP_FOLCLORE_BRASA_ALTA_POKEMON_CENTER_1F'
BRASAMART = 'MAP_FOLCLORE_BRASA_ALTA_MART'
GYM6 = 'MAP_FOLCLORE_BRASA_ALTA_GYM'
R12 = 'MAP_FOLCLORE_ROTA_12'
BRASAMONTE = 'MAP_FOLCLORE_MONTE_BRASA'
R13 = 'MAP_FOLCLORE_ROTA_13'
ITA = 'MAP_FOLCLORE_ITAPUA'
ITAPC = 'MAP_FOLCLORE_ITAPUA_POKEMON_CENTER_1F'
GYM7 = 'MAP_FOLCLORE_ITAPUA_GYM'
R14 = 'MAP_FOLCLORE_ROTA_14'
CAVMAP = 'MAP_FOLCLORE_CAVERNA_MAPINGUARI'
R15 = 'MAP_FOLCLORE_ROTA_15'
JACI = 'MAP_FOLCLORE_CIDADE_JACI'
JACIPC = 'MAP_FOLCLORE_CIDADE_JACI_POKEMON_CENTER_1F'
JACIMART = 'MAP_FOLCLORE_CIDADE_JACI_MART'
GYM8 = 'MAP_FOLCLORE_CIDADE_JACI_GYM'
R16 = 'MAP_FOLCLORE_ROTA_16'
SANT = 'MAP_FOLCLORE_SANTUARIO'
R17 = 'MAP_FOLCLORE_ROTA_17'
PLAN = 'MAP_FOLCLORE_PLANALTO'
PLANPC = 'MAP_FOLCLORE_PLANALTO_POKEMON_CENTER_1F'
LIGA = 'MAP_FOLCLORE_LIGA'

# Casa do protagonista ---------------------------------------------------------
add(mapjson('FolcloreCasa2F', C2, 'LAYOUT_FOLCLORE_CASA_2F', 'MUS_LITTLEROOT', 'MAPSEC_LITTLEROOT_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NORMAN', 1, 2, 'FolcloreCasa2F_EventScript_Pai', flag='FLAG_HIDE_FOLCLORE_PAI_2F', local_id='LOCALID_FOLCLORE_PAI_2F')],
            [warp(1, 1, C1, 2)],
            [sign(7, 2, 'FolcloreCasa2F_EventScript_PC'), sign(8, 2, 'FolcloreCasa2F_EventScript_PC'), sign(6, 2, 'FolcloreCasa2F_EventScript_TV')],
            running=False))
add(mapjson('FolcloreCasa1F', C1, 'LAYOUT_FOLCLORE_CASA_1F', 'MUS_LITTLEROOT', 'MAPSEC_LITTLEROOT_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NORMAN', 3, 5, 'FolcloreCasa1F_EventScript_Pai', move='MOVEMENT_TYPE_FACE_DOWN', local_id='LOCALID_FOLCLORE_PAI_1F')],
            [warp(2, 8, A, 0), warp(3, 8, A, 0), warp(1, 2, C2, 0)],
            [sign(1, 5, 'FolcloreCasa1F_EventScript_TV')],
            running=False))
add(mapjson('FolcloreCasaCida', CC, 'LAYOUT_FOLCLORE_CASA_1F', 'MUS_LITTLEROOT', 'MAPSEC_LITTLEROOT_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_WOMAN_5', 7, 4, 'FolcloreCasaCida_EventScript_Cida', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_LITTLE_GIRL', 3, 6, 'FolcloreCasaCida_EventScript_Neta', move='MOVEMENT_TYPE_WANDER_AROUND', rx=1, ry=1)],
            [warp(2, 8, A, 1), warp(3, 8, A, 1)],
            running=False))

# Vila Aurora ----------------------------------------------------------------------
add(mapjson('FolcloreVilaAurora', A, 'LAYOUT_FOLCLORE_VILA_AURORA', 'MUS_LITTLEROOT', 'MAPSEC_LITTLEROOT_TOWN', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_MAN', 17, 15, 'FolcloreVilaAurora_EventScript_Contador', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_BOY_1', 10, 12, 'FolcloreVilaAurora_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=3, ry=1),
             obj('OBJ_EVENT_GFX_WOMAN_1', 21, 13, 'FolcloreVilaAurora_EventScript_Mulher', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_FAT_MAN', 10, 4, 'FolcloreVilaAurora_EventScript_Vizinho', move='MOVEMENT_TYPE_WANDER_UP_AND_DOWN', ry=2)],
            [warp(8, 9, C1, 0), warp(18, 9, CC, 0)],
            [sign(14, 10, 'FolcloreVilaAurora_EventScript_Placa'), sign(10, 9, 'FolcloreVilaAurora_EventScript_CaixaCasa'),
             sign(16, 9, 'FolcloreVilaAurora_EventScript_CaixaCida'), sign(6, 19, 'FolcloreVilaAurora_EventScript_PortaFechada'),
             sign(19, 19, 'FolcloreVilaAurora_EventScript_PortaFechada')],
            conns=[conn(R1, 'up', 0)]))

# Rota 1 ---------------------------------------------------------------------------
add(mapjson('FolcloreRota1', R1, 'LAYOUT_FOLCLORE_ROTA_1', 'MUS_ROUTE101', 'MAPSEC_ROUTE_101', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_YOUNGSTER', 11, 35, 'FolcloreRota1_EventScript_Garoto', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_LASS', 17, 23, 'FolcloreRota1_EventScript_Moca', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_BUG_CATCHER', 16, 13, 'FolcloreRota1_EventScript_Cacador', move='MOVEMENT_TYPE_FACE_DOWN')],
            [],
            [sign(11, 36, 'FolcloreRota1_EventScript_Placa')],
            conns=[conn(A, 'down', 0), conn(IPE, 'up', -4)]))

# Cidade Ipê -----------------------------------------------------------------------
add(mapjson('FolcloreCidadeIpe', IPE, 'LAYOUT_FOLCLORE_CIDADE_IPE', 'MUS_RUSTBORO', 'MAPSEC_RUSTBORO_CITY', 'MAP_TYPE_CITY',
            [obj('OBJ_EVENT_GFX_SCIENTIST_1', 19, 13, 'FolcloreCidadeIpe_EventScript_Funcionario', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_WOMAN_2', 26, 17, 'FolcloreCidadeIpe_EventScript_Moradora', move='MOVEMENT_TYPE_WANDER_AROUND', rx=1, ry=1),
             obj('OBJ_EVENT_GFX_OLD_WOMAN', 20, 22, 'FolcloreCidadeIpe_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_UP'),
             obj('OBJ_EVENT_GFX_BOY_2', 25, 14, 'FolcloreCidadeIpe_EventScript_Fa', move='MOVEMENT_TYPE_FACE_UP')],
            [warp(16, 11, SC, 0), warp(17, 11, SC, 1), warp(7, 11, PC, 0), warp(7, 18, MART, 0),
             warp(27, 12, 'MAP_FOLCLORE_CIDADE_IPE_GYM', 0)],
            [sign(15, 25, 'FolcloreCidadeIpe_EventScript_Placa'), sign(23, 12, 'FolcloreCidadeIpe_EventScript_PlacaGinasio'),
             sign(8, 24, 'FolcloreCidadeIpe_EventScript_PortaFechada'), sign(26, 23, 'FolcloreCidadeIpe_EventScript_PortaFechada')],
            conns=[conn(R1, 'down', 4), conn(R2, 'right', 6)],
            coords=[coord(32, 14, 'VAR_TEMP_0', 0, 'FolcloreCidadeIpe_EventScript_SemInsignia'),
                    coord(32, 15, 'VAR_TEMP_0', 0, 'FolcloreCidadeIpe_EventScript_SemInsignia')]))

add(mapjson('FolcloreScorza1F', SC, 'LAYOUT_FOLCLORE_SCORZA_1F', 'MUS_BIRCH_LAB', 'MAPSEC_RUSTBORO_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_WOMAN_2', 7, 5, 'FolcloreScorza1F_EventScript_Jacira', local_id='LOCALID_FOLCLORE_JACIRA'),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 6, 6, 'FolcloreScorza1F_EventScript_Jacira', flag='FLAG_SYS_POKEMON_GET', local_id='LOCALID_FOLCLORE_BOLA_1'),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 7, 6, 'FolcloreScorza1F_EventScript_Jacira', flag='FLAG_SYS_POKEMON_GET', local_id='LOCALID_FOLCLORE_BOLA_2'),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 8, 6, 'FolcloreScorza1F_EventScript_Jacira', flag='FLAG_SYS_POKEMON_GET', local_id='LOCALID_FOLCLORE_BOLA_3'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 2, 9, 'FolcloreScorza1F_EventScript_Cientista1', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 14, 8, 'FolcloreScorza1F_EventScript_Cientista2', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_WOMAN_1', 10, 10, 'FolcloreScorza1F_EventScript_Recepcao', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(7, 12, IPE, 0), warp(8, 12, IPE, 1)],
            [sign(2, 6, 'FolcloreScorza1F_EventScript_Maquina'), sign(12, 6, 'FolcloreScorza1F_EventScript_Estante'),
             sign(13, 6, 'FolcloreScorza1F_EventScript_Estante')],
            running=False))

add(mapjson('FolcloreCidadeIpe_PokemonCenter_1F', PC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_RUSTBORO_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolcloreCidadeIpe_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_IPE_NURSE'),
             obj('OBJ_EVENT_GFX_GENTLEMAN', 10, 6, 'FolcloreCidadeIpe_PokemonCenter_1F_EventScript_Senhor', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(7, 8, IPE, 2, 3), warp(6, 8, IPE, 2, 3)],
            running=False))

add(mapjson('FolcloreCidadeIpe_Mart', MART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_RUSTBORO_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolcloreCidadeIpe_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, IPE, 3), warp(4, 7, IPE, 3)],
            running=False))




# Rota 2 -----------------------------------------------------------------------------
add(mapjson('FolcloreRota2', R2, 'LAYOUT_FOLCLORE_ROTA_2', 'MUS_ROUTE104', 'MAPSEC_ROUTE_102', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_WALLY', 5, 8, 'FolcloreRota2_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_LEFT',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_ROTA2', local_id='LOCALID_FOLCLORE_CAIO'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 9, 7, 'FolcloreRota2_EventScript_Assistente', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_BUG_CATCHER', 24, 9, 'FolcloreRota2_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_LEFT_AND_RIGHT', rx=2)],
            [],
            [sign(37, 7, 'FolcloreRota2_EventScript_Placa')],
            conns=[conn(IPE, 'left', -6), conn('MAP_FOLCLORE_MATA_FECHADA', 'right', 0)],
            coords=[coord(3, 8, 'VAR_FOLCLORE_CAIO', 0, 'FolcloreRota2_EventScript_Caio'),
                    coord(3, 9, 'VAR_FOLCLORE_CAIO', 0, 'FolcloreRota2_EventScript_Caio')]))

# Rota 3 (praia) --------------------------------------------------------------------
add(mapjson('FolcloreRota3', R3, 'LAYOUT_FOLCLORE_ROTA_3', 'MUS_ROUTE110', 'MAPSEC_ROUTE_103', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_FISHERMAN', 20, 9, 'FolcloreRota3_EventScript_Pescador', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_BOY_2', 12, 19, 'FolcloreRota3_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=2)],
            [],
            [sign(13, 4, 'FolcloreRota3_EventScript_Placa')],
            conns=[conn(VM, 'down', 0), conn('MAP_FOLCLORE_MATA_FECHADA', 'up', 0)]))

# Vila Maré -------------------------------------------------------------------------
add(mapjson('FolcloreVilaMare', VM, 'LAYOUT_FOLCLORE_VILA_MARE', 'MUS_DEWFORD', 'MAPSEC_DEWFORD_TOWN', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 13, 12, 'FolcloreVilaMare_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_FISHERMAN', 23, 12, 'FolcloreVilaMare_EventScript_Pescador', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_WOMAN_1', 9, 9, 'FolcloreVilaMare_EventScript_Mulher', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_SAILOR', 14, 23, 'FolcloreVilaMare_EventScript_Mangue', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_BADGE01_GET'),
             obj('OBJ_EVENT_GFX_SAILOR', 15, 23, 'FolcloreVilaMare_EventScript_Mangue', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_BADGE01_GET')],
            [warp(5, 7, VMPC, 0), warp(11, 21, GYM2, 0)],
            [sign(12, 9, 'FolcloreVilaMare_EventScript_Placa'), sign(14, 21, 'FolcloreVilaMare_EventScript_PlacaGinasio'),
             sign(17, 7, 'FolcloreVilaMare_EventScript_PortaFechada'),
             sign(5, 15, 'FolcloreVilaMare_EventScript_PortaFechada'), sign(16, 17, 'FolcloreVilaMare_EventScript_PortaFechada')],
            conns=[conn(R3, 'up', 0), conn(R4, 'down', 0)]))

add(mapjson('FolcloreVilaMare_PokemonCenter_1F', VMPC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_DEWFORD_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolcloreVilaMare_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_MARE_NURSE'),
             obj('OBJ_EVENT_GFX_SAILOR', 10, 6, 'FolcloreVilaMare_PokemonCenter_1F_EventScript_Marinheiro', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(7, 8, VM, 0, 3), warp(6, 8, VM, 0, 3)],
            running=False))


def trainer(gfx, x, y, script, move, sight):
    o = obj(gfx, x, y, script, move=move)
    o['trainer_type'] = 'TRAINER_TYPE_NORMAL'
    o['trainer_sight_or_berry_tree_id'] = str(sight)
    return o


add(mapjson('FolcloreVilaMare_Gym', GYM2, 'LAYOUT_FOLCLORE_GINASIO_MARE', 'MUS_GYM', 'MAPSEC_DEWFORD_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_SWIMMER_F', 5, 2, 'FolcloreVilaMare_Gym_EventScript_Janaina'),
             trainer('OBJ_EVENT_GFX_TUBER_F', 2, 11, 'FolcloreVilaMare_Gym_EventScript_Boia1', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_SAILOR', 9, 8, 'FolcloreVilaMare_Gym_EventScript_Marujo', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_TUBER_M', 3, 5, 'FolcloreVilaMare_Gym_EventScript_Boia2', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
             obj('OBJ_EVENT_GFX_MAN_2', 4, 14, 'FolcloreVilaMare_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 16, VM, 1), warp(6, 16, VM, 1)],
            [sign(2, 14, 'FolcloreVilaMare_Gym_EventScript_Estatua'), sign(8, 14, 'FolcloreVilaMare_Gym_EventScript_Estatua')],
            running=False))

add(mapjson('FolcloreRota4', R4, 'LAYOUT_FOLCLORE_ROTA_4', 'MUS_ROUTE110', 'MAPSEC_ROUTE_104', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_SPECIES(SUICUNE)', 19, 11, 'FolcloreRota4_EventScript_IaraFala', move='MOVEMENT_TYPE_FACE_LEFT',
                 flag='FLAG_FOLCLORE_IARA_ROTA4', local_id='LOCALID_FOLCLORE_IARA'),
             obj('OBJ_EVENT_GFX_FISHERMAN', 13, 16, 'FolcloreRota4_EventScript_Pescador', move='MOVEMENT_TYPE_FACE_UP'),
             obj('OBJ_EVENT_GFX_HIKER', 14, 27, 'FolcloreRota4_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_FOLCLORE_IARA_ROTA4')],
            [],
            [sign(13, 3, 'FolcloreRota4_EventScript_Placa')],
            conns=[conn(VM, 'up', 0), conn(R5, 'down', 0)],
            coords=[coord(x, 12, 'VAR_FOLCLORE_IARA', 0, 'FolcloreRota4_EventScript_Iara') for x in range(12, 21)]))


add(mapjson('FolcloreRota5', R5, 'LAYOUT_FOLCLORE_ROTA_5', 'MUS_ROUTE113', 'MAPSEC_ROUTE_105', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_BUG_CATCHER', 12, 16, 'FolcloreRota5_EventScript_Treinador1', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
             trainer('OBJ_EVENT_GFX_LASS', 19, 20, 'FolcloreRota5_EventScript_Treinador2', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             obj('OBJ_EVENT_GFX_HIKER', 16, 8, 'FolcloreRota5_EventScript_Viajante', move='MOVEMENT_TYPE_FACE_DOWN')],
            [], [sign(13, 2, 'FolcloreRota5_EventScript_Placa')],
            conns=[conn(R4, 'up', 0), conn(PQ, 'down', 0)]))

add(mapjson('FolclorePequizal', PQ, 'LAYOUT_FOLCLORE_PEQUIZAL', 'MUS_FALLARBOR', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_MAN', 12, 11, 'FolclorePequizal_EventScript_Contador', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_WOMAN_5', 18, 13, 'FolclorePequizal_EventScript_Mulher', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_BUG_CATCHER', 6, 9, 'FolclorePequizal_EventScript_Menino', move='MOVEMENT_TYPE_FACE_UP'),
             obj('OBJ_EVENT_GFX_POLICEMAN', 14, 25, 'FolclorePequizal_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_BADGE03_GET'),
             obj('OBJ_EVENT_GFX_POLICEMAN', 15, 25, 'FolclorePequizal_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_BADGE03_GET')],
            [warp(7, 7, GYM3, 0), warp(22, 7, PQPC, 0), warp(25, 18, PQMART, 0)],
            [sign(13, 10, 'FolclorePequizal_EventScript_Placa'), sign(3, 7, 'FolclorePequizal_EventScript_PlacaGinasio'),
             sign(9, 19, 'FolclorePequizal_EventScript_PortaFechada'), sign(19, 19, 'FolclorePequizal_EventScript_PortaFechada')],
            conns=[conn(R5, 'up', 0), conn(R6, 'down', 0)]))

add(mapjson('FolclorePequizal_PokemonCenter_1F', PQPC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolclorePequizal_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_PEQUIZAL_NURSE')],
            [warp(7, 8, PQ, 1, 3), warp(6, 8, PQ, 1, 3)], running=False))

add(mapjson('FolclorePequizal_Mart', PQMART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolclorePequizal_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, PQ, 2), warp(4, 7, PQ, 2)], running=False))

add(mapjson('FolclorePequizal_Gym', GYM3, 'LAYOUT_FOLCLORE_GINASIO_PEQUIZAL', 'MUS_GYM', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_EXPERT_M', 5, 2, 'FolclorePequizal_Gym_EventScript_Tiao'),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 3, 17, 'FolclorePequizal_Gym_EventScript_Ze', 'MOVEMENT_TYPE_FACE_RIGHT', 5),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 8, 13, 'FolclorePequizal_Gym_EventScript_Bentinho', 'MOVEMENT_TYPE_FACE_LEFT', 6),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 3, 9, 'FolclorePequizal_Gym_EventScript_Juca', 'MOVEMENT_TYPE_FACE_RIGHT', 6),
             obj('OBJ_EVENT_GFX_MAN_2', 7, 18, 'FolclorePequizal_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 19, PQ, 0), warp(6, 19, PQ, 0)], running=False))

add(mapjson('FolcloreRota6', R6, 'LAYOUT_FOLCLORE_ROTA_6', 'MUS_ROUTE113', 'MAPSEC_ROUTE_106', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_NINJA_BOY', 15, 7, 'FolcloreRota6_EventScript_CaiporaFala', move='MOVEMENT_TYPE_FACE_UP',
                 flag='FLAG_HIDE_FOLCLORE_CAIPORA', local_id='LOCALID_FOLCLORE_CAIPORA'),
             dict(trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 7, 15, 'FolcloreRota6_EventScript_Recruta1', 'MOVEMENT_TYPE_FACE_RIGHT', 4), flag='FLAG_FOLCLORE_ACAMPAMENTO_OK'),
             dict(trainer('OBJ_EVENT_GFX_AQUA_MEMBER_F', 13, 18, 'FolcloreRota6_EventScript_Recruta2', 'MOVEMENT_TYPE_FACE_LEFT', 4), flag='FLAG_FOLCLORE_ACAMPAMENTO_OK'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_F', 9, 22, 'FolcloreRota6_EventScript_Chefe', move='MOVEMENT_TYPE_FACE_UP',
                 flag='FLAG_FOLCLORE_ACAMPAMENTO_OK', local_id='LOCALID_FOLCLORE_CHEFE_CS'),
             obj('OBJ_EVENT_GFX_HIKER', 23, 26, 'FolcloreRota6_EventScript_Gruta', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_FOLCLORE_ACAMPAMENTO_OK'),
             trainer('OBJ_EVENT_GFX_PICNICKER', 24, 10, 'FolcloreRota6_EventScript_Treinadora', 'MOVEMENT_TYPE_FACE_DOWN', 3)],
            [warp(23, 25, GRUTA, 0)], [sign(13, 3, 'FolcloreRota6_EventScript_Placa')],
            conns=[conn(PQ, 'up', 0)],
            coords=[coord(14, 5, 'VAR_FOLCLORE_CORPO_SECO', 0, 'FolcloreRota6_EventScript_Caipora'),
                    coord(15, 5, 'VAR_FOLCLORE_CORPO_SECO', 0, 'FolcloreRota6_EventScript_Caipora')]))

# Ato 3: Gruta do Sumidouro, Rota 7 e Cidade Tupã ------------------------------------
add(mapjson('FolcloreGrutaSumidouro', GRUTA, 'LAYOUT_FOLCLORE_GRUTA_SUMIDOURO', 'MUS_CAVE_OF_ORIGIN', 'MAPSEC_GRANITE_CAVE', 'MAP_TYPE_UNDERGROUND',
            [trainer('OBJ_EVENT_GFX_HIKER', 10, 6, 'FolcloreGrutaSumidouro_EventScript_Trilheiro', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_HIKER', 23, 9, 'FolcloreGrutaSumidouro_EventScript_Espeleologo', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 20, 16, 'FolcloreGrutaSumidouro_EventScript_Aventureira', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 11, 14, 'FolcloreGrutaSumidouro_EventScript_Item', flag='FLAG_ITEM_GRANITE_CAVE_1F_ESCAPE_ROPE'),
             obj('OBJ_EVENT_GFX_WALLY', 30, 22, 'FolcloreGrutaSumidouro_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_UP',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_GRUTA', local_id='LOCALID_FOLCLORE_CAIO_GRUTA')],
            [warp(6, 24, R6, 0), warp(30, 24, R7, 0)],
            [sign(4, 22, 'FolcloreGrutaSumidouro_EventScript_Placa')],
            coords=[coord(x, 20, 'VAR_FOLCLORE_CAIO', 1, 'FolcloreGrutaSumidouro_EventScript_Caio') for x in range(27, 33)],
            show_name=True, running=True, escaping=True))

add(mapjson('FolcloreRota7', R7, 'LAYOUT_FOLCLORE_ROTA_7', 'MUS_ROUTE110', 'MAPSEC_ROUTE_112', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_HIKER', 8, 30, 'FolcloreRota7_EventScript_Escalador', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_CAMPER', 17, 21, 'FolcloreRota7_EventScript_Campista', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 12, 8, 'FolcloreRota7_EventScript_Montanhista', 'MOVEMENT_TYPE_FACE_DOWN', 3),
             obj('OBJ_EVENT_GFX_OLD_MAN', 7, 17, 'FolcloreRota7_EventScript_Velho', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(17, 35, GRUTA, 1)], [sign(12, 2, 'FolcloreRota7_EventScript_Placa')],
            conns=[conn(TUPA, 'up', 0)], weather='WEATHER_SUNNY_CLOUDS'))

add(mapjson('FolcloreCidadeTupa', TUPA, 'LAYOUT_FOLCLORE_CIDADE_TUPA', 'MUS_RUSTBORO', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_CITY',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 12, 13, 'FolcloreCidadeTupa_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 20, 12, 'FolcloreCidadeTupa_EventScript_Cientista', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_YOUNGSTER', 6, 13, 'FolcloreCidadeTupa_EventScript_Menino', move='MOVEMENT_TYPE_FACE_UP'),
             obj('OBJ_EVENT_GFX_WORKER_M', 14, 2, 'FolcloreCidadeTupa_EventScript_Operario', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE04_GET'),
             obj('OBJ_EVENT_GFX_WORKER_M', 15, 2, 'FolcloreCidadeTupa_EventScript_Operario', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE04_GET')],
            [warp(7, 8, GYM4, 0), warp(23, 8, TUPAPC, 0), warp(25, 21, TUPAMART, 0)],
            [sign(13, 9, 'FolcloreCidadeTupa_EventScript_Placa'), sign(11, 8, 'FolcloreCidadeTupa_EventScript_PlacaGinasio'),
             sign(7, 21, 'FolcloreCidadeTupa_EventScript_PortaFechada'), sign(19, 21, 'FolcloreCidadeTupa_EventScript_PortaFechada')],
            conns=[conn(R7, 'down', 0), conn(R8, 'up', 0)], weather='WEATHER_SUNNY_CLOUDS'))

add(mapjson('FolcloreCidadeTupa_PokemonCenter_1F', TUPAPC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolcloreCidadeTupa_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_TUPA_NURSE')],
            [warp(7, 8, TUPA, 1, 3), warp(6, 8, TUPA, 1, 3)], running=False))

add(mapjson('FolcloreCidadeTupa_Mart', TUPAMART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolcloreCidadeTupa_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, TUPA, 2), warp(4, 7, TUPA, 2)], running=False))

add(mapjson('FolcloreCidadeTupa_Gym', GYM4, 'LAYOUT_FOLCLORE_GINASIO_TUPA', 'MUS_GYM', 'MAPSEC_MAUVILLE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MAN_3', 5, 2, 'FolcloreCidadeTupa_Gym_EventScript_Arua'),
             trainer('OBJ_EVENT_GFX_YOUNGSTER', 9, 18, 'FolcloreCidadeTupa_Gym_EventScript_Faisca', 'MOVEMENT_TYPE_FACE_LEFT', 5),
             trainer('OBJ_EVENT_GFX_YOUNGSTER', 1, 14, 'FolcloreCidadeTupa_Gym_EventScript_Volt', 'MOVEMENT_TYPE_FACE_RIGHT', 6),
             trainer('OBJ_EVENT_GFX_BLACK_BELT', 9, 10, 'FolcloreCidadeTupa_Gym_EventScript_Trovao', 'MOVEMENT_TYPE_FACE_LEFT', 6),
             obj('OBJ_EVENT_GFX_MAN_2', 7, 18, 'FolcloreCidadeTupa_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 19, TUPA, 0), warp(6, 19, TUPA, 0)], running=False))

# Ato 3 (parte 2): Rota 8, Usina, Rota 9 e Vila Candeia ----------------------------
add(mapjson('FolcloreRota8', R8, 'LAYOUT_FOLCLORE_ROTA_8', 'MUS_ROUTE119', 'MAPSEC_ROUTE_119', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_FISHERMAN', 16, 28, 'FolcloreRota8_EventScript_Pescador', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_BLACK_BELT', 24, 14, 'FolcloreRota8_EventScript_Lutador', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 10, 19, 'FolcloreRota8_EventScript_Tecnico', move='MOVEMENT_TYPE_FACE_UP',
                 flag='FLAG_FOLCLORE_USINA_OK'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_M', 14, 3, 'FolcloreRota8_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_USINA_OK'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_F', 15, 3, 'FolcloreRota8_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_USINA_OK')],
            [warp(8, 17, USINA, 0)],
            [sign(13, 36, 'FolcloreRota8_EventScript_Placa'), sign(11, 19, 'FolcloreRota8_EventScript_PlacaUsina')],
            conns=[conn(TUPA, 'down', 0), conn(R9, 'up', 0)], weather='WEATHER_RAIN'))

add(mapjson('FolcloreUsina', USINA, 'LAYOUT_FOLCLORE_USINA', 'MUS_AQUA_MAGMA_HIDEOUT', 'MAPSEC_NEW_MAUVILLE', 'MAP_TYPE_INDOOR',
            [trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 5, 12, 'FolcloreUsina_EventScript_Recruta1', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_F', 24, 12, 'FolcloreUsina_EventScript_Recruta2', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 15, 11, 'FolcloreUsina_EventScript_Recruta3', 'MOVEMENT_TYPE_FACE_DOWN', 3),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_F', 15, 17, 'FolcloreUsina_EventScript_Vania', move='MOVEMENT_TYPE_FACE_UP',
                 flag='FLAG_FOLCLORE_USINA_OK', local_id='LOCALID_FOLCLORE_VANIA_USINA'),
             obj('OBJ_EVENT_GFX_ARCHIE', 9, 17, 'FolcloreUsina_EventScript_Vania', move='MOVEMENT_TYPE_FACE_RIGHT',
                 flag='FLAG_HIDE_FOLCLORE_VAZ_USINA', local_id='LOCALID_FOLCLORE_VAZ_USINA'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 25, 7, 'FolcloreUsina_EventScript_Tecnico', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 4, 17, 'FolcloreUsina_EventScript_Item', flag='FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL')],
            [warp(14, 2, R8, 0), warp(15, 2, R8, 0)], [], running=True))

add(mapjson('FolcloreRota9', R9, 'LAYOUT_FOLCLORE_ROTA_9', 'MUS_ROUTE120', 'MAPSEC_ROUTE_120', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_HEX_MANIAC', 6, 24, 'FolcloreRota9_EventScript_Benzedeira', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
             trainer('OBJ_EVENT_GFX_CAMPER', 21, 22, 'FolcloreRota9_EventScript_Andarilho', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             trainer('OBJ_EVENT_GFX_PICNICKER', 15, 12, 'FolcloreRota9_EventScript_Viajante', 'MOVEMENT_TYPE_FACE_DOWN', 3),
             obj('OBJ_EVENT_GFX_OLD_MAN', 16, 31, 'FolcloreRota9_EventScript_Velho', move='MOVEMENT_TYPE_FACE_LEFT')],
            [], [sign(13, 37, 'FolcloreRota9_EventScript_Placa')],
            conns=[conn(R8, 'down', 0), conn(CAND, 'up', 0)], weather='WEATHER_FOG_HORIZONTAL'))

add(mapjson('FolcloreVilaCandeia', CAND, 'LAYOUT_FOLCLORE_VILA_CANDEIA', 'MUS_FALLARBOR', 'MAPSEC_FALLARBOR_TOWN', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 17, 13, 'FolcloreVilaCandeia_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_HEX_MANIAC', 8, 13, 'FolcloreVilaCandeia_EventScript_Rezadeira', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_LITTLE_BOY', 24, 12, 'FolcloreVilaCandeia_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=1, ry=1),
             obj('OBJ_EVENT_GFX_MAN_2', 14, 2, 'FolcloreVilaCandeia_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE05_GET'),
             obj('OBJ_EVENT_GFX_MAN_2', 15, 2, 'FolcloreVilaCandeia_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE05_GET')],
            [warp(6, 8, GYM5, 0), warp(22, 8, CANDPC, 0), warp(21, 18, CANDMART, 0)],
            [sign(13, 21, 'FolcloreVilaCandeia_EventScript_Placa'), sign(10, 9, 'FolcloreVilaCandeia_EventScript_PlacaGinasio'),
             sign(5, 18, 'FolcloreCidadeTupa_EventScript_PortaFechada'), sign(10, 20, 'FolcloreCidadeTupa_EventScript_PortaFechada')],
            conns=[conn(R9, 'down', 0), conn(R10, 'up', 0)]))

add(mapjson('FolcloreVilaCandeia_PokemonCenter_1F', CANDPC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_FALLARBOR_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolcloreVilaCandeia_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_CANDEIA_NURSE')],
            [warp(7, 8, CAND, 1, 3), warp(6, 8, CAND, 1, 3)], running=False))

add(mapjson('FolcloreVilaCandeia_Mart', CANDMART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_FALLARBOR_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolcloreVilaCandeia_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, CAND, 2), warp(4, 7, CAND, 2)], running=False))

add(mapjson('FolcloreVilaCandeia_Gym', GYM5, 'LAYOUT_FOLCLORE_GINASIO_CANDEIA', 'MUS_GYM', 'MAPSEC_FALLARBOR_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 5, 2, 'FolcloreVilaCandeia_Gym_EventScript_Lurdes'),
             trainer('OBJ_EVENT_GFX_HEX_MANIAC', 1, 18, 'FolcloreVilaCandeia_Gym_EventScript_Rezadeira', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_HEX_MANIAC', 9, 11, 'FolcloreVilaCandeia_Gym_EventScript_Benzedeira', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_PSYCHIC_M', 1, 7, 'FolcloreVilaCandeia_Gym_EventScript_Vidente', 'MOVEMENT_TYPE_FACE_RIGHT', 5),
             obj('OBJ_EVENT_GFX_MAN_2', 7, 18, 'FolcloreVilaCandeia_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 19, CAND, 0), warp(6, 19, CAND, 0)], running=False))

# Ato 3/4: Rota 10, Rota 11 e Brasa Alta ---------------------------------------------
PASSADO = 'FLAG_HIDE_FOLCLORE_PASSADO'
add(mapjson('FolcloreRota10', R10, 'LAYOUT_FOLCLORE_ROTA_10', 'MUS_ROUTE120', 'MAPSEC_ROUTE_114', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_CAMPER', 7, 8, 'FolcloreRota10_EventScript_Vaqueiro', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 18, 34, 'FolcloreRota10_EventScript_Roceira', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             obj('OBJ_EVENT_GFX_SPECIES(RAPIDASH)', 9, 38, 'FolcloreRota10_EventScript_Mula', move='MOVEMENT_TYPE_WANDER_AROUND', rx=3, ry=1,
                 flag='FLAG_HIDE_FOLCLORE_MULA', local_id='LOCALID_FOLCLORE_MULA'),
             obj('OBJ_EVENT_GFX_SPECIES(CELEBI)', 14, 24, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag=PASSADO, local_id='LOCALID_FOLCLORE_CELEBI_R10'),
             obj('OBJ_EVENT_GFX_MAN_1', 15, 24, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_UP',
                 flag=PASSADO, local_id='LOCALID_FOLCLORE_PAI_JOVEM'),
             obj('OBJ_EVENT_GFX_SPECIES(MOLTRES)', 14, 22, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag=PASSADO, local_id='LOCALID_FOLCLORE_BOITATA_R10'),
             obj('OBJ_EVENT_GFX_HIKER', 13, 21, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag=PASSADO, local_id='LOCALID_FOLCLORE_CACADOR_1'),
             obj('OBJ_EVENT_GFX_HIKER', 16, 21, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag=PASSADO, local_id='LOCALID_FOLCLORE_CACADOR_2')],
            [], [sign(13, 40, 'FolcloreRota10_EventScript_Placa'), sign(12, 14, 'FolcloreRota10_EventScript_PlacaPonte')],
            coords=[coord(x, 26, 'VAR_FOLCLORE_CELEBI', v, 'FolcloreRota10_EventScript_Celebi') for x in (14, 15) for v in (0, 1)],
            conns=[conn(CAND, 'down', 0), conn(R11, 'up', 0)]))

add(mapjson('FolcloreRota11', R11, 'LAYOUT_FOLCLORE_ROTA_11', 'MUS_ROUTE113', 'MAPSEC_ROUTE_112', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_CAMPER', 9, 26, 'FolcloreRota11_EventScript_Cortador', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_FISHERMAN', 18, 15, 'FolcloreRota11_EventScript_Boiadeiro', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             trainer('OBJ_EVENT_GFX_PICNICKER', 16, 11, 'FolcloreRota11_EventScript_Moca', 'MOVEMENT_TYPE_FACE_DOWN', 3),
             obj('OBJ_EVENT_GFX_OLD_MAN', 9, 31, 'FolcloreRota11_EventScript_Velho', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [], [sign(13, 36, 'FolcloreRota11_EventScript_Placa')],
            conns=[conn(R10, 'down', 0), conn(BRASA, 'up', 0)]))

add(mapjson('FolcloreBrasaAlta', BRASA, 'LAYOUT_FOLCLORE_BRASA_ALTA', 'MUS_OLDALE', 'MAPSEC_LAVARIDGE_TOWN', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_MAN', 10, 13, 'FolcloreBrasaAlta_EventScript_Contador', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_WOMAN_2', 9, 18, 'FolcloreBrasaAlta_EventScript_Banhista', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_FAT_MAN', 18, 12, 'FolcloreBrasaAlta_EventScript_Vendedor', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_POLICEMAN', 14, 2, 'FolcloreBrasaAlta_EventScript_Bombeiro', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE06_GET'),
             obj('OBJ_EVENT_GFX_POLICEMAN', 15, 2, 'FolcloreBrasaAlta_EventScript_Bombeiro', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE06_GET')],
            [warp(6, 8, GYM6, 0), warp(21, 8, BRASAPC, 0), warp(26, 8, BRASAMART, 0)],
            [sign(13, 12, 'FolcloreBrasaAlta_EventScript_Placa'), sign(9, 8, 'FolcloreBrasaAlta_EventScript_PlacaGinasio'),
             sign(20, 20, 'FolcloreCidadeTupa_EventScript_PortaFechada'), sign(25, 20, 'FolcloreCidadeTupa_EventScript_PortaFechada')],
            conns=[conn(R11, 'down', 0), conn(R12, 'up', 0)]))

add(mapjson('FolcloreBrasaAlta_PokemonCenter_1F', BRASAPC, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_LAVARIDGE_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 7, 2, 'FolcloreBrasaAlta_PokemonCenter_1F_EventScript_Nurse', local_id='LOCALID_FOLCLORE_BRASA_NURSE')],
            [warp(7, 8, BRASA, 1, 3), warp(6, 8, BRASA, 1, 3)], running=False))

add(mapjson('FolcloreBrasaAlta_Mart', BRASAMART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_LAVARIDGE_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolcloreBrasaAlta_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, BRASA, 2), warp(4, 7, BRASA, 2)], running=False))

add(mapjson('FolcloreBrasaAlta_Gym', GYM6, 'LAYOUT_FOLCLORE_GINASIO_BRASA', 'MUS_GYM', 'MAPSEC_LAVARIDGE_TOWN', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MAN_3', 5, 2, 'FolcloreBrasaAlta_Gym_EventScript_Malasartes'),
             trainer('OBJ_EVENT_GFX_HIKER', 8, 17, 'FolcloreBrasaAlta_Gym_EventScript_Foguista', 'MOVEMENT_TYPE_FACE_LEFT', 6),
             trainer('OBJ_EVENT_GFX_BLACK_BELT', 4, 13, 'FolcloreBrasaAlta_Gym_EventScript_Ferreiro', 'MOVEMENT_TYPE_FACE_RIGHT', 6),
             trainer('OBJ_EVENT_GFX_CAMPER', 7, 9, 'FolcloreBrasaAlta_Gym_EventScript_Malabarista', 'MOVEMENT_TYPE_FACE_LEFT', 6),
             obj('OBJ_EVENT_GFX_MAN_2', 7, 18, 'FolcloreBrasaAlta_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 19, BRASA, 0), warp(6, 19, BRASA, 0)], running=False))

# Atos 4 e 5: do Monte Brasa até a Liga -------------------------------------------
def pc(mapname, mapid, city, nurse):
    add(mapjson(mapname, mapid, 'LAYOUT_POKEMON_CENTER_1F', 'MUS_POKE_CENTER', 'MAPSEC_EVER_GRANDE_CITY', 'MAP_TYPE_INDOOR',
                [obj('OBJ_EVENT_GFX_NURSE', 7, 2, mapname + '_EventScript_Nurse', local_id=nurse)],
                [warp(7, 8, city, 1, 3), warp(6, 8, city, 1, 3)], running=False))


def gymmap(mapname, mapid, layout, city, leader_gfx, trainers):
    objs = [obj(leader_gfx, 5, 2, mapname + '_EventScript_Lider')]
    for (gfx, x, y, name, mv, sight) in trainers:
        objs.append(trainer(gfx, x, y, mapname + '_EventScript_' + name, mv, sight))
    objs.append(obj('OBJ_EVENT_GFX_MAN_2', 7, 20 if 'JACI' in layout else 18, mapname + '_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN'))
    add(mapjson(mapname, mapid, layout, 'MUS_GYM', 'MAPSEC_EVER_GRANDE_CITY', 'MAP_TYPE_INDOOR', objs,
                [warp(5, 19 if 'JACI' not in layout else 21, city, 0), warp(6, 19 if 'JACI' not in layout else 21, city, 0)], running=False))


add(mapjson('FolcloreRota12', R12, 'LAYOUT_FOLCLORE_ROTA_12', 'MUS_ROUTE113', 'MAPSEC_ROUTE_111', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_PICNICKER', 8, 24, 'FolcloreRota12_EventScript_Vaqueira', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_HIKER', 20, 6, 'FolcloreRota12_EventScript_Sertanejo', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_M', 14, 16, 'FolcloreRota12_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_BOITATA_OK'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_F', 15, 16, 'FolcloreRota12_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_BOITATA_OK'),
             obj('OBJ_EVENT_GFX_WALLY', 14, 7, 'FolcloreRota12_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_R12', local_id='LOCALID_FOLCLORE_CAIO_R12')],
            [warp(22, 30, BRASAMONTE, 0)], [sign(13, 40, 'FolcloreRota12_EventScript_Placa')],
            coords=[coord(x, 10, 'VAR_FOLCLORE_CAIO', 2, 'FolcloreRota12_EventScript_Caio') for x in (14, 15)],
            conns=[conn(BRASA, 'down', 0), conn(R13, 'up', 0)], weather='WEATHER_DROUGHT'))

add(mapjson('FolcloreMonteBrasa', BRASAMONTE, 'LAYOUT_FOLCLORE_MONTE_BRASA', 'MUS_AQUA_MAGMA_HIDEOUT', 'MAPSEC_MT_CHIMNEY', 'MAP_TYPE_UNDERGROUND',
            [trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 5, 8, 'FolcloreMonteBrasa_EventScript_Recruta1', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_F', 25, 8, 'FolcloreMonteBrasa_EventScript_Recruta2', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 16, 14, 'FolcloreMonteBrasa_EventScript_Recruta3', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             dict(trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 15, 5, 'FolcloreMonteBrasa_EventScript_Roque', 'MOVEMENT_TYPE_FACE_DOWN', 2),
                  flag='FLAG_FOLCLORE_BOITATA_OK', local_id='LOCALID_FOLCLORE_ROQUE'),
             obj('OBJ_EVENT_GFX_SPECIES(MOLTRES)', 15, 2, 'FolcloreMonteBrasa_EventScript_Boitata', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_FOLCLORE_BOITATA_OK', local_id='LOCALID_FOLCLORE_BOITATA')],
            [warp(15, 25, R12, 0), warp(16, 25, R12, 0)], [], running=True, escaping=True))

add(mapjson('FolcloreRota13', R13, 'LAYOUT_FOLCLORE_ROTA_13', 'MUS_ROUTE113', 'MAPSEC_ROUTE_111', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_SWIMMER_M', 14, 26, 'FolcloreRota13_EventScript_Surfista', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 22, 16, 'FolcloreRota13_EventScript_Pescadora', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_HIKER', 10, 12, 'FolcloreRota13_EventScript_Andarilho', 'MOVEMENT_TYPE_FACE_DOWN', 4)],
            [], [sign(13, 36, 'FolcloreRota13_EventScript_Placa')],
            conns=[conn(R12, 'down', 0), conn(ITA, 'up', 0)], weather='WEATHER_SANDSTORM'))

add(mapjson('FolcloreItapua', ITA, 'LAYOUT_FOLCLORE_ITAPUA', 'MUS_DEWFORD', 'MAPSEC_MOSSDEEP_CITY', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_MAN', 12, 12, 'FolcloreItapua_EventScript_Contador', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_WOMAN_2', 22, 12, 'FolcloreItapua_EventScript_Moca', move='MOVEMENT_TYPE_WANDER_AROUND', rx=1, ry=1),
             obj('OBJ_EVENT_GFX_POLICEMAN', 14, 2, 'FolcloreItapua_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE07_GET'),
             obj('OBJ_EVENT_GFX_POLICEMAN', 15, 2, 'FolcloreItapua_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE07_GET')],
            [warp(5, 7, ITAPC, 0), warp(21, 8, GYM7, 0)],
            [sign(13, 21, 'FolcloreItapua_EventScript_Placa'), sign(17, 8, 'FolcloreItapua_EventScript_PlacaGinasio'),
             sign(6, 18, 'FolcloreItapua_EventScript_PortaFechada'), sign(21, 19, 'FolcloreItapua_EventScript_PortaFechada')],
            conns=[conn(R13, 'down', 0), conn(R14, 'up', 0)]))
pc('FolcloreItapua_PokemonCenter_1F', ITAPC, ITA, 'LOCALID_FOLCLORE_ITAPUA_NURSE')
gymmap('FolcloreItapua_Gym', GYM7, 'LAYOUT_FOLCLORE_GINASIO_CANDEIA', ITA, 'OBJ_EVENT_GFX_HIKER',
       [('OBJ_EVENT_GFX_HIKER', 1, 18, 'Mineiro', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
        ('OBJ_EVENT_GFX_PICNICKER', 9, 11, 'Escultora', 'MOVEMENT_TYPE_FACE_LEFT', 4),
        ('OBJ_EVENT_GFX_BLACK_BELT', 1, 7, 'Pedreiro', 'MOVEMENT_TYPE_FACE_RIGHT', 5)])

add(mapjson('FolcloreRota14', R14, 'LAYOUT_FOLCLORE_ROTA_14', 'MUS_ROUTE110', 'MAPSEC_ROUTE_112', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_HIKER', 18, 20, 'FolcloreRota14_EventScript_Alpinista', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_BLACK_BELT', 6, 16, 'FolcloreRota14_EventScript_Carateca', 'MOVEMENT_TYPE_FACE_DOWN', 4)],
            [warp(12, 5, CAVMAP, 0)], [sign(13, 36, 'FolcloreRota14_EventScript_Placa')],
            conns=[conn(ITA, 'down', 0)]))

add(mapjson('FolcloreCavernaMapinguari', CAVMAP, 'LAYOUT_FOLCLORE_CAVERNA_MAPINGUARI', 'MUS_VICTORY_ROAD', 'MAPSEC_VICTORY_ROAD', 'MAP_TYPE_UNDERGROUND',
            [trainer('OBJ_EVENT_GFX_HIKER', 6, 12, 'FolcloreCavernaMapinguari_EventScript_Trilheiro', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 25, 13, 'FolcloreCavernaMapinguari_EventScript_Espeleologa', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             obj('OBJ_EVENT_GFX_SPECIES(URSALUNA)', 24, 19, 'FolcloreCavernaMapinguari_EventScript_Mapinguari', move='MOVEMENT_TYPE_FACE_LEFT',
                 flag='FLAG_FOLCLORE_MAPINGUARI_OK', local_id='LOCALID_FOLCLORE_MAPINGUARI')],
            [warp(6, 24, R14, 0), warp(29, 24, R15, 0)], [],
            coords=[coord(22, y, 'VAR_TEMP_1', 0, 'FolcloreCavernaMapinguari_EventScript_Bloqueio') for y in (18, 19, 20, 21)],
            running=True, escaping=True))

add(mapjson('FolcloreRota15', R15, 'LAYOUT_FOLCLORE_ROTA_15', 'MUS_ROUTE119', 'MAPSEC_ROUTE_119', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_PICNICKER', 8, 22, 'FolcloreRota15_EventScript_Ranger', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_FISHERMAN', 18, 8, 'FolcloreRota15_EventScript_Pescador', 'MOVEMENT_TYPE_FACE_LEFT', 4)],
            [warp(18, 34, CAVMAP, 1)], [sign(13, 2, 'FolcloreRota15_EventScript_Placa')],
            conns=[conn(JACI, 'up', 0)]))

add(mapjson('FolcloreCidadeJaci', JACI, 'LAYOUT_FOLCLORE_CIDADE_JACI', 'MUS_FORTREE', 'MAPSEC_FORTREE_CITY', 'MAP_TYPE_CITY',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 12, 16, 'FolcloreCidadeJaci_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_LITTLE_BOY', 18, 16, 'FolcloreCidadeJaci_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_POLICEMAN', 14, 2, 'FolcloreCidadeJaci_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE08_GET'),
             obj('OBJ_EVENT_GFX_POLICEMAN', 15, 2, 'FolcloreCidadeJaci_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_BADGE08_GET'),
             obj('OBJ_EVENT_GFX_WALLY', 15, 5, 'FolcloreCidadeJaci_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_JACI', local_id='LOCALID_FOLCLORE_CAIO_JACI')],
            [warp(6, 11, JACIPC, 0), warp(22, 11, GYM8, 0), warp(6, 20, JACIMART, 0)],
            [sign(13, 23, 'FolcloreCidadeJaci_EventScript_Placa'), sign(18, 12, 'FolcloreCidadeJaci_EventScript_PlacaGinasio')],
            coords=[coord(x, 8, 'VAR_FOLCLORE_CAIO', 3, 'FolcloreCidadeJaci_EventScript_Caio') for x in (14, 15)],
            conns=[conn(R15, 'down', 0), conn(R16, 'up', 0)]))
pc('FolcloreCidadeJaci_PokemonCenter_1F', JACIPC, JACI, 'LOCALID_FOLCLORE_JACI_NURSE')
add(mapjson('FolcloreCidadeJaci_Mart', JACIMART, 'LAYOUT_MART', 'MUS_POKE_MART', 'MAPSEC_FORTREE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_MART_EMPLOYEE', 1, 3, 'FolcloreCidadeJaci_Mart_EventScript_Clerk', move='MOVEMENT_TYPE_FACE_RIGHT')],
            [warp(3, 7, JACI, 2), warp(4, 7, JACI, 2)], running=False))
gymmap('FolcloreCidadeJaci_Gym', GYM8, 'LAYOUT_FOLCLORE_GINASIO_JACI', JACI, 'OBJ_EVENT_GFX_MAN_3',
       [('OBJ_EVENT_GFX_BLACK_BELT', 10, 19, 'Domadora', 'MOVEMENT_TYPE_FACE_LEFT', 5),
        ('OBJ_EVENT_GFX_HIKER', 1, 15, 'Cacador', 'MOVEMENT_TYPE_FACE_RIGHT', 6),
        ('OBJ_EVENT_GFX_BLACK_BELT', 10, 7, 'Lanceiro', 'MOVEMENT_TYPE_FACE_LEFT', 6)])

add(mapjson('FolcloreRota16', R16, 'LAYOUT_FOLCLORE_ROTA_16', 'MUS_ROUTE119', 'MAPSEC_ROUTE_119', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 14, 32, 'FolcloreRota16_EventScript_Recruta1', 'MOVEMENT_TYPE_FACE_DOWN', 5),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_F', 15, 20, 'FolcloreRota16_EventScript_Recruta2', 'MOVEMENT_TYPE_FACE_DOWN', 5),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 14, 8, 'FolcloreRota16_EventScript_Recruta3', 'MOVEMENT_TYPE_FACE_DOWN', 5)],
            [], [sign(13, 40, 'FolcloreRota16_EventScript_Placa')],
            conns=[conn(JACI, 'down', 0), conn(SANT, 'up', 0)], weather='WEATHER_RAIN'))

add(mapjson('FolcloreSantuario', SANT, 'LAYOUT_FOLCLORE_SANTUARIO', 'MUS_AQUA_MAGMA_HIDEOUT', 'MAPSEC_ROUTE_120', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_AQUA_MEMBER_M', 7, 24, 'FolcloreSantuario_EventScript_Recruta1', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             trainer('OBJ_EVENT_GFX_AQUA_MEMBER_F', 24, 16, 'FolcloreSantuario_EventScript_Recruta2', 'MOVEMENT_TYPE_FACE_DOWN', 4),
             obj('OBJ_EVENT_GFX_ARCHIE', 12, 9, 'FolcloreSantuario_EventScript_Vaz', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_FOLCLORE_SANTUARIO_OK', local_id='LOCALID_FOLCLORE_VAZ'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_F', 13, 9, 'FolcloreSantuario_EventScript_Vaz', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_FOLCLORE_SANTUARIO_OK', local_id='LOCALID_FOLCLORE_VANIA'),
             obj('OBJ_EVENT_GFX_SPECIES(SUICUNE)', 13, 6, 'FolcloreSantuario_EventScript_Vaz', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_FOLCLORE_SANTUARIO_OK', local_id='LOCALID_FOLCLORE_IARA'),
             obj('OBJ_EVENT_GFX_SPECIES(CELEBI)', 12, 7, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_HIDE_FOLCLORE_PASSADO', local_id='LOCALID_FOLCLORE_CELEBI_SANT'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_M', 14, 2, 'FolcloreSantuario_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_SANTUARIO_OK'),
             obj('OBJ_EVENT_GFX_AQUA_MEMBER_M', 15, 2, 'FolcloreSantuario_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_FOLCLORE_SANTUARIO_OK')],
            [], [], conns=[conn(R16, 'down', 0), conn(R17, 'up', 0)], weather='WEATHER_FOG_HORIZONTAL'))

add(mapjson('FolcloreRota17', R17, 'LAYOUT_FOLCLORE_ROTA_17', 'MUS_VICTORY_ROAD', 'MAPSEC_ROUTE_128', 'MAP_TYPE_ROUTE',
            [trainer('OBJ_EVENT_GFX_COOLTRAINER_M', 8, 18, 'FolcloreRota17_EventScript_Veterano', 'MOVEMENT_TYPE_FACE_RIGHT', 4),
             trainer('OBJ_EVENT_GFX_COOLTRAINER_F', 18, 26, 'FolcloreRota17_EventScript_Veterana', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_COOLTRAINER_M', 15, 30, 'FolcloreRota17_EventScript_Mestre', 'MOVEMENT_TYPE_FACE_DOWN', 3),
             obj('OBJ_EVENT_GFX_WALLY', 14, 3, 'FolcloreRota17_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_DOWN',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_R17', local_id='LOCALID_FOLCLORE_CAIO_R17')],
            [], [sign(13, 36, 'FolcloreRota17_EventScript_Placa')],
            coords=[coord(x, 6, 'VAR_FOLCLORE_CAIO', 4, 'FolcloreRota17_EventScript_Caio') for x in (14, 15)],
            conns=[conn(SANT, 'down', 0), conn(PLAN, 'up', 0)]))

add(mapjson('FolclorePlanalto', PLAN, 'LAYOUT_FOLCLORE_PLANALTO', 'MUS_EVER_GRANDE', 'MAPSEC_EVER_GRANDE_CITY', 'MAP_TYPE_CITY',
            [obj('OBJ_EVENT_GFX_POLICEMAN', 13, 9, 'FolclorePlanalto_EventScript_Guarda', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(15, 7, LIGA, 0), warp(22, 14, PLANPC, 0)],
            [sign(13, 18, 'FolclorePlanalto_EventScript_Placa')],
            conns=[conn(R17, 'down', 0)]))
pc('FolclorePlanalto_PokemonCenter_1F', PLANPC, PLAN, 'LOCALID_FOLCLORE_PLANALTO_NURSE')

add(mapjson('FolcloreLiga', LIGA, 'LAYOUT_FOLCLORE_LIGA', 'MUS_VICTORY_ROAD', 'MAPSEC_EVER_GRANDE_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_NURSE', 2, 37, 'FolcloreLiga_EventScript_Enfermeira', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_SIDNEY', 5, 32, 'FolcloreLiga_EventScript_Saci', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_DEFEATED_ELITE_4_SIDNEY', local_id='LOCALID_FOLCLORE_ELITE_1'),
             obj('OBJ_EVENT_GFX_PHOEBE', 5, 25, 'FolcloreLiga_EventScript_Cuca', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_DEFEATED_ELITE_4_PHOEBE', local_id='LOCALID_FOLCLORE_ELITE_2'),
             obj('OBJ_EVENT_GFX_GLACIA', 5, 18, 'FolcloreLiga_EventScript_Boto', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_DEFEATED_ELITE_4_GLACIA', local_id='LOCALID_FOLCLORE_ELITE_3'),
             obj('OBJ_EVENT_GFX_DRAKE', 5, 11, 'FolcloreLiga_EventScript_Negrinho', move='MOVEMENT_TYPE_FACE_DOWN', flag='FLAG_DEFEATED_ELITE_4_DRAKE', local_id='LOCALID_FOLCLORE_ELITE_4'),
             obj('OBJ_EVENT_GFX_LASS', 5, 2, 'FolcloreLiga_EventScript_Campea', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 39, PLAN, 0), warp(6, 39, PLAN, 0)], [], running=False))

# Mata Fechada (no lugar do tabuleiro da Trilha) ---------------------------------------
add(mapjson('FolcloreMataFechada', 'MAP_FOLCLORE_MATA_FECHADA', 'LAYOUT_FOLCLORE_MATA_FECHADA', 'MUS_PETALBURG_WOODS', 'MAPSEC_PETALBURG_WOODS', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_NINJA_BOY', 19, 15, 'FolcloreMataFechada_EventScript_Curupira', move='MOVEMENT_TYPE_FACE_DOWN'),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 11, 12, 'FolcloreMataFechada_EventScript_Menino', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             trainer('OBJ_EVENT_GFX_CAMPER', 33, 12, 'FolcloreMataFechada_EventScript_Campista', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 25, 21, 'FolcloreMataFechada_EventScript_Moca', 'MOVEMENT_TYPE_FACE_LEFT', 3),
             obj('OBJ_EVENT_GFX_ITEM_BALL', 4, 14, 'FolcloreMataFechada_EventScript_Item', flag='FLAG_ITEM_PETALBURG_WOODS_GREAT_BALL')],
            [], [sign(1, 10, 'FolcloreMataFechada_EventScript_Placa')],
            conns=[conn(R2, 'left', 0), conn(R3, 'down', 0)]))

# Pendências e pós-jogo ------------------------------------------------------------
LAGOA = 'MAP_FOLCLORE_LAGOA_ESCURA'
ILHAG = 'MAP_FOLCLORE_ILHA_GRANDE'
ILHAS = 'MAP_FOLCLORE_ILHA_SACI'
LAB = 'MAP_FOLCLORE_LABORATORIO'
GYM1 = 'MAP_FOLCLORE_CIDADE_IPE_GYM'

add(mapjson('FolcloreCidadeIpe_Gym', GYM1, 'LAYOUT_FOLCLORE_GINASIO_IPE', 'MUS_GYM', 'MAPSEC_RUSTBORO_CITY', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_WOMAN_5', 5, 2, 'FolcloreCidadeIpe_Gym_EventScript_Lider'),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 9, 15, 'FolcloreCidadeIpe_Gym_EventScript_Bia', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_YOUNGSTER', 2, 11, 'FolcloreCidadeIpe_Gym_EventScript_Joca', 'MOVEMENT_TYPE_FACE_RIGHT', 5),
             trainer('OBJ_EVENT_GFX_BUG_CATCHER', 8, 6, 'FolcloreCidadeIpe_Gym_EventScript_Beto', 'MOVEMENT_TYPE_FACE_LEFT', 5),
             obj('OBJ_EVENT_GFX_MAN_2', 7, 16, 'FolcloreCidadeIpe_Gym_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 17, IPE, 4), warp(6, 17, IPE, 4)], running=False))

add(mapjson('FolcloreLagoaEscura', LAGOA, 'LAYOUT_FOLCLORE_LAGOA_ESCURA', 'MUS_ROUTE120', 'MAPSEC_ROUTE_120', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_OLD_MAN', 18, 6, 'FolcloreLagoaEscura_EventScript_Contador', move='MOVEMENT_TYPE_FACE_LEFT'),
             trainer('OBJ_EVENT_GFX_HEX_MANIAC', 6, 18, 'FolcloreLagoaEscura_EventScript_Bruxa', 'MOVEMENT_TYPE_FACE_RIGHT', 4)],
            [], [sign(18, 12, 'FolcloreLagoaEscura_EventScript_Placa')],
            conns=[conn(R9, 'right', -14)], weather='WEATHER_FOG_HORIZONTAL'))

add(mapjson('FolcloreIlhaGrande', ILHAG, 'LAYOUT_FOLCLORE_ILHA_GRANDE', 'MUS_ROUTE104', 'MAPSEC_ROUTE_131', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_SAILOR', 14, 20, 'FolcloreIlhaGrande_EventScript_Barqueiro', move='MOVEMENT_TYPE_FACE_UP'),
             trainer('OBJ_EVENT_GFX_SWIMMER_M', 22, 12, 'FolcloreIlhaGrande_EventScript_Mergulhador', 'MOVEMENT_TYPE_FACE_LEFT', 4),
             trainer('OBJ_EVENT_GFX_PICNICKER', 6, 18, 'FolcloreIlhaGrande_EventScript_Banhista', 'MOVEMENT_TYPE_FACE_RIGHT', 4)],
            [], []))

add(mapjson('FolcloreIlhaSaci', ILHAS, 'LAYOUT_FOLCLORE_ILHA_SACI', 'MUS_ROUTE119', 'MAPSEC_ROUTE_131', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_SAILOR', 14, 22, 'FolcloreIlhaSaci_EventScript_Barqueiro', move='MOVEMENT_TYPE_FACE_UP'),
             obj('OBJ_EVENT_GFX_NINJA_BOY', 7, 13, 'FolcloreIlhaSaci_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1)],
            [], []))

add(mapjson('FolcloreLaboratorio', LAB, 'LAYOUT_FOLCLORE_LABORATORIO', 'MUS_ABANDONED_SHIP', 'MAPSEC_NEW_MAUVILLE', 'MAP_TYPE_INDOOR',
            [obj('OBJ_EVENT_GFX_SCIENTIST_1', 4, 5, 'FolcloreLaboratorio_EventScript_Pesquisador', move='MOVEMENT_TYPE_FACE_DOWN')],
            [warp(5, 2, USINA, 2), warp(6, 2, USINA, 2)],
            [sign(4, 10, 'FolcloreLaboratorio_EventScript_Diario1'), sign(13, 7, 'FolcloreLaboratorio_EventScript_Diario2'),
             sign(20, 16, 'FolcloreLaboratorio_EventScript_Diario3'), sign(23, 8, 'FolcloreLaboratorio_EventScript_Diario4')]))

# (mapa, x, y, grupo): altares das Lendas de Pindorama; a posição é ajustada para a casa
# livre mais próxima (fora das trilhas) quando o lugar pedido estiver ocupado.
ALTARES = [('FolcloreRota2', 12, 4, 0), ('FolcloreMonteBrasa', 17, 2, 1), ('FolcloreCidadeIpe', 9, 5, 2),
           ('FolcloreRota6', 8, 9, 3), ('FolcloreCidadeTupa', 27, 14, 4), ('FolcloreRota9', 10, 16, 5),
           ('FolcloreVilaCandeia', 18, 6, 6), ('FolcloreLagoaEscura', 9, 6, 7), ('FolcloreItapua', 24, 21, 8),
           ('FolcloreCidadeJaci', 26, 21, 9), ('FolcloreIlhaGrande', 15, 8, 10), ('FolcloreIlhaSaci', 13, 8, 11),
           ('FolclorePlanalto', 6, 8, 12), ('FolcloreLaboratorio', 24, 4, 13)]
EXTRAS = {
    'FolcloreRota3': dict(objects=[('OBJ_EVENT_GFX_SAILOR', 20, 12, 'FolcloreRota3_EventScript_Barqueiro')]),
    'FolclorePlanalto': dict(objects=[('OBJ_EVENT_GFX_SAILOR', 7, 18, 'FolclorePlanalto_EventScript_Barqueiro'),
                                      ('OBJ_EVENT_GFX_EXPERT_M', 24, 18, 'FolclorePlanalto_EventScript_Torre')]),
    'FolcloreScorza1F': dict(objects=[('OBJ_EVENT_GFX_SCIENTIST_2', 12, 4, 'FolcloreScorza1F_EventScript_Lendas')]),
}


def _blocks(layout_id):
    import struct
    for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts']:
        if l.get('id') == layout_id:
            raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
            return list(struct.unpack('<%dH' % (len(raw) // 2), raw)), l['width'], l['height']


def _free_spot(m, x, y):
    b, w, h = _blocks(m['layout'])
    busy = {(o['x'], o['y']) for o in m['object_events'] + m['warp_events'] + m.get('bg_events', []) + m.get('coord_events', [])}
    best = None
    for r in range(0, 12):
        for dy in range(-r, r + 1):
            for dx in range(-r, r + 1):
                if max(abs(dx), abs(dy)) != r:
                    continue
                xx, yy = x + dx, y + dy
                if not (1 <= xx < w - 1 and 1 <= yy < h - 1) or (xx, yy) in busy:
                    continue
                v = b[yy * w + xx]
                if (v >> 10) & 3 or 0x1D0 <= (v & 0x3FF) <= 0x1E2 or (v & 0x3FF) == 0x170:
                    continue
                return xx, yy
    return x, y


def apply_posjogo():
    by = {m['name']: m for m in MAPS}
    for name, x, y, grupo in ALTARES:
        m = by[name]
        xx, yy = _free_spot(m, x, y)
        m['object_events'].append(obj('OBJ_EVENT_GFX_DEOXYS_TRIANGLE', xx, yy, 'Folclore_EventScript_Altar%d' % grupo, move='MOVEMENT_TYPE_FACE_DOWN'))
    for name, extra in EXTRAS.items():
        m = by[name]
        for gfx, x, y, script in extra['objects']:
            xx, yy = _free_spot(m, x, y)
            m['object_events'].append(obj(gfx, xx, yy, script, move='MOVEMENT_TYPE_FACE_DOWN'))
    # Rota 9: desvio para a Lagoa Escura
    by['FolcloreRota9']['connections'].append(conn(LAGOA, 'left', 14))
    # Usina: escada para o Laboratório Abandonado, guardada até o fim da Liga
    u = by['FolcloreUsina']
    u['warp_events'].append(warp(8, 15, LAB, 0))
    u['object_events'].append(obj('OBJ_EVENT_GFX_SCIENTIST_1', 8, 16, 'FolcloreUsina_EventScript_Lacrado', move='MOVEMENT_TYPE_FACE_DOWN',
                                  flag='FLAG_SYS_GAME_CLEAR'))
    # Rota 2: 1ª viagem do Celebi
    r2 = by['FolcloreRota2']
    r2['object_events'].append(obj('OBJ_EVENT_GFX_SPECIES(CELEBI)', 33, 8, 'FolcloreRota10_EventScript_Nada', move='MOVEMENT_TYPE_FACE_LEFT',
                                   flag='FLAG_HIDE_FOLCLORE_PASSADO', local_id='LOCALID_FOLCLORE_CELEBI_R2'))
    r2['coord_events'] += [coord(30, y, 'VAR_FOLCLORE_CELEBI', 0, 'FolcloreRota2_EventScript_Celebi') for y in (8, 9)]


# Itens espalhados pelos mapas (bolinhas de item). Cada uma usa uma flag de item do
# Emerald que o Folclore não usa; a posição vai para uma casa livre e alcançável.
ITENS_POR_MAPA = {
    'FolcloreRota1': ['POTION', 'POKE_BALL'], 'FolcloreRota2': ['POTION', 'ANTIDOTE'],
    'FolcloreMataFechada': ['REPEL', 'POKE_BALL'], 'FolcloreRota3': ['SUPER_POTION', 'PARALYZE_HEAL'],
    'FolcloreRota4': ['GREAT_BALL', 'ETHER'], 'FolcloreRota5': ['SUPER_POTION', 'REVIVE'],
    'FolcloreRota6': ['GREAT_BALL', 'X_ATTACK'], 'FolcloreGrutaSumidouro': ['ESCAPE_ROPE', 'RARE_CANDY'],
    'FolcloreRota7': ['SUPER_REPEL', 'ETHER'], 'FolcloreRota8': ['HYPER_POTION', 'GREAT_BALL'],
    'FolcloreRota9': ['REVIVE', 'ULTRA_BALL'], 'FolcloreLagoaEscura': ['RARE_CANDY', 'ELIXIR'],
    'FolcloreRota10': ['HYPER_POTION', 'ULTRA_BALL'], 'FolcloreRota11': ['FULL_HEAL', 'PP_UP'],
    'FolcloreRota12': ['ULTRA_BALL', 'REVIVE'], 'FolcloreMonteBrasa': ['RARE_CANDY', 'FIRE_STONE'],
    'FolcloreRota13': ['MAX_REPEL', 'HYPER_POTION'], 'FolcloreRota14': ['FULL_RESTORE', 'ULTRA_BALL'],
    'FolcloreCavernaMapinguari': ['RARE_CANDY', 'MAX_ETHER'], 'FolcloreRota15': ['MAX_POTION', 'REVIVE'],
    'FolcloreRota16': ['FULL_RESTORE', 'MAX_REVIVE'], 'FolcloreSantuario': ['PP_UP', 'RARE_CANDY'],
    'FolcloreRota17': ['MAX_REVIVE', 'FULL_RESTORE'], 'FolcloreIlhaGrande': ['RARE_CANDY', 'MAX_ELIXIR'],
    'FolcloreIlhaSaci': ['PP_MAX', 'RARE_CANDY'],
}


def _reachable(m):
    from collections import deque
    b, w, h = _blocks(m['layout'])
    ok = lambda x, y: 0 <= x < w and 0 <= y < h and not (b[y * w + x] >> 10) & 3 and (b[y * w + x] & 0x3FF) != 0x170
    start = [(x, y) for x in range(w) for y in (0, h - 1) if ok(x, y)] + [(x, y) for y in range(h) for x in (0, w - 1) if ok(x, y)]
    start += [(wp['x'], wp['y']) for wp in m['warp_events']]
    start += [(o['x'], o['y'] - 1) for o in m['object_events'] if 'SAILOR' in o['graphics_id'] and ok(o['x'], o['y'] - 1)]
    seen = set(start)
    q = deque(start)
    while q:
        x, y = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n not in seen and ok(*n):
                seen.add(n); q.append(n)
    return seen


def apply_itens():
    flags_h = open(os.path.join(ROOT, 'include/constants/flags.h')).read()
    livres = re.findall(r'#define (FLAG_ITEM_[A-Z0-9_]+)\s+0x', flags_h)
    usados = set()
    for m in MAPS:
        for o in m['object_events']:
            usados.add(o.get('flag'))
    for f in glob.glob(os.path.join(ROOT, 'data/maps/Folclore*/scripts.inc')):
        usados |= set(re.findall(r'FLAG_ITEM_[A-Z0-9_]+', open(f).read()))
    livres = [f for f in livres if f not in usados]
    by = {m['name']: m for m in MAPS}
    for name, itens in ITENS_POR_MAPA.items():
        m = by[name]
        _, w, h = _blocks(m['layout'])
        alc = _reachable(m)
        busy = {(o['x'], o['y']) for o in m['object_events'] + m['warp_events'] + m.get('bg_events', []) + m.get('coord_events', [])}
        b, _, _ = _blocks(m['layout'])
        cand = [p for p in sorted(alc) if p not in busy and 1 <= p[0] < w - 1 and 1 <= p[1] < h - 1
                and not 0x1D0 <= (b[p[1] * w + p[0]] & 0x3FF) <= 0x1E2]
        for k, item in enumerate(itens):
            alvo = (w // 3, h // 3) if k == 0 else (2 * w // 3, 2 * h // 3)
            cand.sort(key=lambda p: abs(p[0] - alvo[0]) + abs(p[1] - alvo[1]))
            x, y = cand.pop(0)
            busy.add((x, y))
            m['object_events'].append(obj('OBJ_EVENT_GFX_ITEM_BALL', x, y, 'Folclore_EventScript_Item_' + item, flag=livres.pop(0)))


def main():
    apply_posjogo()
    apply_itens()
    names = []
    for m in MAPS:
        d = os.path.join(ROOT, 'data/maps', m['name'])
        os.makedirs(d, exist_ok=True)
        json.dump(m, open(os.path.join(d, 'map.json'), 'w'), indent=2, ensure_ascii=False)
        open(os.path.join(d, 'map.json'), 'a').write('\n')
        names.append(m['name'])
    g = os.path.join(ROOT, 'data/maps/map_groups.json')
    data = json.load(open(g))
    if 'gMapGroup_Folclore' not in data['group_order']:
        data['group_order'].append('gMapGroup_Folclore')
    data['gMapGroup_Folclore'] = names
    json.dump(data, open(g, 'w'), indent=2, ensure_ascii=False)
    open(g, 'a').write('\n')
    print('mapas:', ', '.join(names))


if __name__ == '__main__':
    main()
