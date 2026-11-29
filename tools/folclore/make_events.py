#!/usr/bin/env python3
"""Gera os map.json dos mapas novos do Pokémon: Folclore (Ato 1) e registra o grupo de mapas.

Os scripts (falas e cenas) ficam escritos à mão em data/maps/<Mapa>/scripts.inc.
"""
import json, os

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
             warp(27, 12, 'MAP_DEWFORD_TOWN_GYM', 0)],
            [sign(15, 25, 'FolcloreCidadeIpe_EventScript_Placa'), sign(23, 12, 'FolcloreCidadeIpe_EventScript_PlacaGinasio'),
             sign(8, 24, 'FolcloreCidadeIpe_EventScript_PortaFechada'), sign(26, 23, 'FolcloreCidadeIpe_EventScript_PortaFechada')],
            conns=[conn(R1, 'down', 4), conn(R2, 'right', 6)]))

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


def coord(x, y, var, value, script):
    return {'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': var, 'var_value': str(value), 'script': script}


# Rota 2 -----------------------------------------------------------------------------
add(mapjson('FolcloreRota2', R2, 'LAYOUT_FOLCLORE_ROTA_2', 'MUS_ROUTE104', 'MAPSEC_ROUTE_102', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_WALLY', 5, 8, 'FolcloreRota2_EventScript_CaioFala', move='MOVEMENT_TYPE_FACE_LEFT',
                 flag='FLAG_HIDE_FOLCLORE_CAIO_ROTA2', local_id='LOCALID_FOLCLORE_CAIO'),
             obj('OBJ_EVENT_GFX_SCIENTIST_1', 9, 7, 'FolcloreRota2_EventScript_Assistente', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_HIKER', 39, 8, 'FolcloreRota2_EventScript_Guia', move='MOVEMENT_TYPE_FACE_LEFT'),
             obj('OBJ_EVENT_GFX_BUG_CATCHER', 24, 9, 'FolcloreRota2_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_LEFT_AND_RIGHT', rx=2)],
            [],
            [sign(37, 7, 'FolcloreRota2_EventScript_Placa')],
            conns=[conn(IPE, 'left', -6)],
            coords=[coord(3, 8, 'VAR_FOLCLORE_CAIO', 0, 'FolcloreRota2_EventScript_Caio'),
                    coord(3, 9, 'VAR_FOLCLORE_CAIO', 0, 'FolcloreRota2_EventScript_Caio')]))

# Rota 3 (praia) --------------------------------------------------------------------
add(mapjson('FolcloreRota3', R3, 'LAYOUT_FOLCLORE_ROTA_3', 'MUS_ROUTE110', 'MAPSEC_ROUTE_103', 'MAP_TYPE_ROUTE',
            [obj('OBJ_EVENT_GFX_HIKER', 15, 3, 'FolcloreRota3_EventScript_Guia', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_FISHERMAN', 20, 9, 'FolcloreRota3_EventScript_Pescador', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_BOY_2', 12, 19, 'FolcloreRota3_EventScript_Menino', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=2)],
            [],
            [sign(13, 4, 'FolcloreRota3_EventScript_Placa')],
            conns=[conn(VM, 'down', 0)]))

# Vila Maré -------------------------------------------------------------------------
add(mapjson('FolcloreVilaMare', VM, 'LAYOUT_FOLCLORE_VILA_MARE', 'MUS_DEWFORD', 'MAPSEC_DEWFORD_TOWN', 'MAP_TYPE_TOWN',
            [obj('OBJ_EVENT_GFX_OLD_WOMAN', 13, 12, 'FolcloreVilaMare_EventScript_Contadora', move='MOVEMENT_TYPE_FACE_DOWN'),
             obj('OBJ_EVENT_GFX_FISHERMAN', 23, 12, 'FolcloreVilaMare_EventScript_Pescador', move='MOVEMENT_TYPE_FACE_RIGHT'),
             obj('OBJ_EVENT_GFX_WOMAN_1', 9, 9, 'FolcloreVilaMare_EventScript_Mulher', move='MOVEMENT_TYPE_WANDER_AROUND', rx=2, ry=1),
             obj('OBJ_EVENT_GFX_SAILOR', 14, 23, 'FolcloreVilaMare_EventScript_Mangue', move='MOVEMENT_TYPE_FACE_UP', flag='FLAG_BADGE01_GET')],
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
             obj('OBJ_EVENT_GFX_HIKER', 14, 27, 'FolcloreRota4_EventScript_Bloqueio', move='MOVEMENT_TYPE_FACE_UP')],
            [],
            [sign(13, 3, 'FolcloreRota4_EventScript_Placa')],
            conns=[conn(VM, 'up', 0)],
            coords=[coord(x, 12, 'VAR_FOLCLORE_IARA', 0, 'FolcloreRota4_EventScript_Iara') for x in range(12, 21)]))


def main():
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
