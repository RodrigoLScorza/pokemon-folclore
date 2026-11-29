#include "global.h"
#include "dungeon.h"
#include "move.h"
#include "pokemon.h"
#include "constants/items.h"
#include "test/test.h"

// Testes do motor das dungeons. Rodar com: make check TESTS="(Dungeon)"

static const char *const sRoom[] =
{
    "#########",
    "#.......#",
    "#.......#",
    "#..#....#",
    "#.......#",
    "#......>#",
    "#########",
};

static const char *const sLongCorridor[] =
{
    "##############",
    "#............#",
    "##############",
};

static struct DungeonActor MakeActor(u8 side, s8 x, s8 y, u8 type, u16 move)
{
    struct DungeonActor actor =
    {
        .species = SPECIES_WOBBUFFET,
        .moves = { move, MOVE_NONE, MOVE_NONE, MOVE_NONE },
        .pp = { 35, 0, 0, 0 },
        .hp = 100,
        .maxHp = 100,
        .attack = 20,
        .defense = 20,
        .spAttack = 20,
        .spDefense = 20,
        .speed = 20,
        .level = 10,
        .types = { type, type },
        .x = x,
        .y = y,
        .facing = DUNGEON_DIR_SOUTH,
        .side = side,
    };
    return actor;
}

static struct DungeonAction Move(u8 dir)
{
    struct DungeonAction action = { .type = DUNGEON_ACTION_MOVE, .dir = dir };
    return action;
}

static struct DungeonAction Attack(u8 dir)
{
    struct DungeonAction action = { .type = DUNGEON_ACTION_ATTACK, .dir = dir, .moveSlot = 0 };
    return action;
}

static struct DungeonAction Wait(void)
{
    struct DungeonAction action = { .type = DUNGEON_ACTION_WAIT };
    return action;
}

// Andares dos testes usam sorteio fixo: sempre acerta, dano 100%, sem crítico.
static void LoadFloorFixed(const char *const *rows, u8 height)
{
    Dungeon_LoadFloor(gDungeon, rows, height);
    gDungeon->rollMode = DUNGEON_ROLLS_FIXED;
}

static void LoadRoom(void)
{
    LoadFloorFixed(sRoom, ARRAY_COUNT(sRoom));
}

TEST("(Dungeon) O andar é montado a partir do texto")
{
    LoadRoom();
    EXPECT_EQ(gDungeon->width, 9);
    EXPECT_EQ(gDungeon->height, 7);
    EXPECT_EQ(Dungeon_GetTile(gDungeon, 0, 0), DUNGEON_TILE_WALL);
    EXPECT_EQ(Dungeon_GetTile(gDungeon, 1, 1), DUNGEON_TILE_FLOOR);
    EXPECT_EQ(Dungeon_GetTile(gDungeon, 7, 5), DUNGEON_TILE_STAIRS);
    EXPECT_EQ(Dungeon_GetTile(gDungeon, -1, 3), DUNGEON_TILE_WALL);
}

TEST("(Dungeon) O jogador anda pelo chão e para na parede")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action;
    u8 id;

    LoadRoom();
    id = Dungeon_AddActor(gDungeon, &player);
    action = Move(DUNGEON_DIR_EAST);
    EXPECT_EQ(Dungeon_DoTurn(gDungeon, &action), DUNGEON_OUTCOME_CONTINUE);
    EXPECT_EQ(gDungeon->actors[id].x, 2);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_MOVED);

    action = Move(DUNGEON_DIR_NORTH);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[id].y, 1);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_BLOCKED);
}

TEST("(Dungeon) Não dá para cortar a quina de uma parede na diagonal")
{
    // Parede em (3,3). De (2,3) para (3,4) na diagonal, a lateral (3,3) é parede.
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 2, 3, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = Move(DUNGEON_DIR_SOUTHEAST);
    u8 id;

    LoadRoom();
    id = Dungeon_AddActor(gDungeon, &player);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[id].x, 2);
    EXPECT_EQ(gDungeon->actors[id].y, 3);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_BLOCKED);

    // Sem parede nas laterais, a diagonal funciona.
    action = Move(DUNGEON_DIR_SOUTHWEST);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[id].x, 1);
    EXPECT_EQ(gDungeon->actors[id].y, 4);
}

TEST("(Dungeon) Não dá para andar para uma casa ocupada")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ally = MakeActor(DUNGEON_SIDE_ALLY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = Move(DUNGEON_DIR_EAST);
    u8 id;

    LoadRoom();
    id = Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &ally);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[id].x, 1);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_BLOCKED);
}

TEST("(Dungeon) O dano segue a fórmula da geração 3 com bônus de mesmo tipo")
{
    struct DungeonActor attacker = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor defender = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);

    ASSUME(GetMovePower(MOVE_TACKLE) == 40);
    ASSUME(GetMoveCategory(MOVE_TACKLE) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMoveType(MOVE_TACKLE) == TYPE_NORMAL);
    // ((2*10/5 + 2) * 40 * 20 / 20) / 50 + 2 = 6; mesmo tipo: 6 * 1,5 = 9
    EXPECT_EQ(Dungeon_CalcDamage(&attacker, &defender, MOVE_TACKLE), 9);
}

TEST("(Dungeon) A eficácia de tipo multiplica o dano")
{
    struct DungeonActor water = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_WATER, MOVE_WATER_GUN);
    struct DungeonActor fire = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_FIRE, MOVE_EMBER);
    struct DungeonActor normal = MakeActor(DUNGEON_SIDE_PLAYER, 1, 2, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ghost = MakeActor(DUNGEON_SIDE_ENEMY, 2, 2, TYPE_GHOST, MOVE_TACKLE);

    ASSUME(GetMovePower(MOVE_WATER_GUN) == 40);
    ASSUME(GetMovePower(MOVE_EMBER) == 40);
    ASSUME(GetMoveCategory(MOVE_WATER_GUN) == DAMAGE_CATEGORY_SPECIAL);
    ASSUME(GetMoveCategory(MOVE_EMBER) == DAMAGE_CATEGORY_SPECIAL);
    EXPECT_EQ(Dungeon_CalcDamage(&water, &fire, MOVE_WATER_GUN), 18); // 9 * 2
    EXPECT_EQ(Dungeon_CalcDamage(&fire, &water, MOVE_EMBER), 4);      // 9 * 0,5
    EXPECT_EQ(Dungeon_CalcDamage(&normal, &ghost, MOVE_TACKLE), 0);   // Normal não acerta Fantasma
    EXPECT_EQ(Dungeon_CalcDamage(&normal, &ghost, MOVE_GROWL), 0);    // golpe de status
}

TEST("(Dungeon) O ataque do jogador tira HP e nocauteia o inimigo")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 enemyId;

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    enemy.hp = 12;
    enemyId = Dungeon_AddActor(gDungeon, &enemy);

    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
    EXPECT_EQ(gDungeon->events[0].target, enemyId);
    EXPECT_EQ(gDungeon->events[0].value, 9);
    EXPECT_EQ(gDungeon->actors[enemyId].hp, 3);

    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[enemyId].hp, 0);
    EXPECT(!gDungeon->actors[enemyId].active);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_FAINTED);
}

TEST("(Dungeon) O inimigo persegue o jogador quando o vê e ataca quando está ao lado")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 4, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction wait = Wait();
    u8 playerId, enemyId;

    LoadRoom();
    playerId = Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);

    Dungeon_DoTurn(gDungeon, &wait);
    EXPECT_EQ(gDungeon->actors[enemyId].x, 3);
    Dungeon_DoTurn(gDungeon, &wait);
    EXPECT_EQ(gDungeon->actors[enemyId].x, 2);
    EXPECT_EQ(gDungeon->actors[playerId].hp, 100);

    Dungeon_DoTurn(gDungeon, &wait);
    EXPECT_EQ(gDungeon->actors[enemyId].x, 2);
    EXPECT_EQ(gDungeon->actors[playerId].hp, 91);
}

TEST("(Dungeon) O inimigo fora do alcance de visão fica parado")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 12, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction wait = Wait();
    u8 enemyId;

    LoadFloorFixed(sLongCorridor, ARRAY_COUNT(sLongCorridor));
    Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &wait);
    EXPECT_EQ(gDungeon->actors[enemyId].x, 12);
}

TEST("(Dungeon) O parceiro segue o jogador e não é atingido por ele")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ally = MakeActor(DUNGEON_SIDE_ALLY, 1, 2, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = Move(DUNGEON_DIR_EAST);
    u8 allyId;

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    allyId = Dungeon_AddActor(gDungeon, &ally);

    Dungeon_DoTurn(gDungeon, &action); // jogador em (2,1); parceiro em (1,2), ainda colado
    Dungeon_DoTurn(gDungeon, &action); // jogador em (3,1); parceiro precisa andar
    EXPECT_EQ(gDungeon->actors[allyId].x, 2);

    action = Attack(DUNGEON_DIR_WEST); // o parceiro está colado à esquerda
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_MISSED);
    EXPECT_EQ(gDungeon->actors[allyId].hp, 100);
}

TEST("(Dungeon) Chegar à escada termina o andar")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 6, 5, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = Move(DUNGEON_DIR_EAST);

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    EXPECT_EQ(Dungeon_DoTurn(gDungeon, &action), DUNGEON_OUTCOME_STAIRS);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_STAIRS);
}

TEST("(Dungeon) O jogador nocauteado encerra a dungeon")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction wait = Wait();

    LoadRoom();
    player.hp = 5;
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    EXPECT_EQ(Dungeon_DoTurn(gDungeon, &wait), DUNGEON_OUTCOME_DEFEATED);
}

static const char *const sWallBetween[] =
{
    "#######",
    "#.....#",
    "#.###.#",
    "#.....#",
    "#######",
};

TEST("(Dungeon) O inimigo contorna a parede para chegar ao jogador")
{
    // Jogador em (3,1), inimigo em (3,3), parede no meio: precisa dar a volta.
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 3, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 3, 3, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction wait = Wait();
    u8 playerId, enemyId;
    u32 i;

    LoadFloorFixed(sWallBetween, ARRAY_COUNT(sWallBetween));
    playerId = Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);

    Dungeon_DoTurn(gDungeon, &wait); // (3,3) -> (2,3) ou (4,3): sai de trás da parede
    EXPECT_NE(gDungeon->actors[enemyId].x, 3);
    // Sem cortar quinas, a volta leva alguns passos; depois disso ele ataca.
    for (i = 0; i < 6; i++)
        Dungeon_DoTurn(gDungeon, &wait);
    EXPECT_LT(gDungeon->actors[playerId].hp, 100);
}

TEST("(Dungeon) A chance de captura segue a fórmula oficial")
{
    struct DungeonActor caterpie = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_BUG, MOVE_TACKLE);

    ASSUME(gSpeciesInfo[SPECIES_CATERPIE].catchRate == 255);
    caterpie.species = SPECIES_CATERPIE;
    caterpie.maxHp = 30;
    caterpie.hp = 30;
    // (3*30 - 2*30) * 255 / (3*30) = 85
    EXPECT_EQ(Dungeon_CalcCatchOdds(&caterpie, ITEM_POKE_BALL), 85);
    EXPECT_EQ(Dungeon_CalcCatchOdds(&caterpie, ITEM_GREAT_BALL), 127);
    EXPECT_EQ(Dungeon_CalcCatchOdds(&caterpie, ITEM_ULTRA_BALL), 170);
    EXPECT_EQ(Dungeon_CalcCatchOdds(&caterpie, ITEM_MASTER_BALL), 255);
    caterpie.hp = 1;
    // (90 - 2) * 255 / 90 = 249: com 1 HP fica quase certa
    EXPECT_EQ(Dungeon_CalcCatchOdds(&caterpie, ITEM_POKE_BALL), 249);
}

TEST("(Dungeon) A Master Ball captura o inimigo da frente")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_BUG, MOVE_TACKLE);
    struct DungeonAction action = { .type = DUNGEON_ACTION_THROW_BALL, .dir = DUNGEON_DIR_EAST, .item = ITEM_MASTER_BALL };
    u8 enemyId;

    LoadRoom();
    enemy.species = SPECIES_CATERPIE;
    Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_CAUGHT);
    EXPECT_EQ(gDungeon->events[0].target, enemyId);
    EXPECT_EQ(gDungeon->events[0].value2, ITEM_MASTER_BALL);
    EXPECT(!gDungeon->actors[enemyId].active);
    EXPECT_EQ(gDungeon->actors[enemyId].species, SPECIES_CATERPIE); // os dados ficam para a tela criar o Pokémon
    EXPECT_EQ(Dungeon_GetActorAt(gDungeon, 2, 1), DUNGEON_MAX_ACTORS);
}

TEST("(Dungeon) A bola jogada numa casa vazia se perde")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = { .type = DUNGEON_ACTION_THROW_BALL, .dir = DUNGEON_DIR_EAST, .item = ITEM_POKE_BALL };

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_BALL_MISSED);
}

TEST("(Dungeon) Não dá para capturar o parceiro")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ally = MakeActor(DUNGEON_SIDE_ALLY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction action = { .type = DUNGEON_ACTION_THROW_BALL, .dir = DUNGEON_DIR_EAST, .item = ITEM_MASTER_BALL };
    u8 allyId;

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    allyId = Dungeon_AddActor(gDungeon, &ally);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_BALL_MISSED);
    EXPECT(gDungeon->actors[allyId].active);
}

TEST("(Dungeon) Trocar com o parceiro passa o controle e o antigo vira parceiro")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ally = MakeActor(DUNGEON_SIDE_ALLY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 5, 4, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction move = Move(DUNGEON_DIR_SOUTH);
    u8 playerId, allyId, enemyId;

    LoadRoom();
    playerId = Dungeon_AddActor(gDungeon, &player);
    allyId = Dungeon_AddActor(gDungeon, &ally);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);

    EXPECT(!Dungeon_SwapControl(gDungeon, enemyId));   // inimigo não
    EXPECT(!Dungeon_SwapControl(gDungeon, playerId));  // ele mesmo não
    EXPECT(Dungeon_SwapControl(gDungeon, allyId));
    EXPECT_EQ(gDungeon->playerId, allyId);
    EXPECT_EQ(gDungeon->actors[allyId].side, DUNGEON_SIDE_PLAYER);
    EXPECT_EQ(gDungeon->actors[playerId].side, DUNGEON_SIDE_ALLY);

    // O novo jogador anda com o comando; o antigo segue como parceiro.
    Dungeon_DoTurn(gDungeon, &move);
    EXPECT_EQ(gDungeon->actors[allyId].y, 2);
}

TEST("(Dungeon) Trocar pelo Pokémon do time mantém a posição e troca os dados")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 3, 2, TYPE_NORMAL, MOVE_TACKLE);
    struct Pokemon mon;
    u8 playerId;

    LoadRoom();
    playerId = Dungeon_AddActor(gDungeon, &player);
    CreateRandomMon(&mon, SPECIES_SQUIRTLE, 12);
    Dungeon_ReplaceActorFromMon(gDungeon, playerId, &mon);

    EXPECT_EQ(gDungeon->actors[playerId].species, SPECIES_SQUIRTLE);
    EXPECT_EQ(gDungeon->actors[playerId].level, 12);
    EXPECT_EQ(gDungeon->actors[playerId].hp, GetMonData(&mon, MON_DATA_HP));
    EXPECT_EQ(gDungeon->actors[playerId].types[0], TYPE_WATER);
    EXPECT_EQ(gDungeon->actors[playerId].x, 3);
    EXPECT_EQ(gDungeon->actors[playerId].y, 2);
    EXPECT_EQ(gDungeon->actors[playerId].side, DUNGEON_SIDE_PLAYER);
    EXPECT_EQ(gDungeon->playerId, playerId);
}

TEST("(Dungeon) O ataque registra a eficácia do tipo")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_WATER, MOVE_WATER_GUN);
    struct DungeonActor fire = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_FIRE, MOVE_EMBER);
    struct DungeonActor grass = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_GRASS, MOVE_TACKLE);
    struct DungeonActor ghost = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_GHOST, MOVE_TACKLE);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);

    EXPECT_EQ(Dungeon_GetEffectiveness(&fire, MOVE_WATER_GUN), DUNGEON_EFFECT_SUPER);
    EXPECT_EQ(Dungeon_GetEffectiveness(&grass, MOVE_WATER_GUN), DUNGEON_EFFECT_NOT_VERY);
    EXPECT_EQ(Dungeon_GetEffectiveness(&ghost, MOVE_TACKLE), DUNGEON_EFFECT_IMMUNE);
    EXPECT_EQ(Dungeon_GetEffectiveness(&ghost, MOVE_GROWL), DUNGEON_EFFECT_NORMAL);

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &fire);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
    EXPECT_EQ(gDungeon->events[0].effectiveness, DUNGEON_EFFECT_SUPER);
}

TEST("(Dungeon) O nocaute registra quem derrotou, e o XP segue a fórmula")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_BUG, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 playerId, enemyId;

    ASSUME(gSpeciesInfo[SPECIES_CATERPIE].expYield == 39);
    LoadRoom();
    enemy.species = SPECIES_CATERPIE;
    enemy.level = 3;
    enemy.hp = 1;
    playerId = Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_FAINTED);
    EXPECT_EQ(gDungeon->events[1].actor, enemyId);
    EXPECT_EQ(gDungeon->events[1].target, playerId);
    EXPECT_EQ(Dungeon_CalcExpYield(&gDungeon->actors[enemyId]), 16); // 39 * 3 / 7
}

// ---------------------------------------------------------------------------
// PP, atributos e status

TEST("(Dungeon) Usar um golpe gasta PP, e sem PP o Pokémon usa Struggle")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 playerId;

    LoadRoom();
    player.pp[0] = 2;
    playerId = Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[playerId].pp[0], 1);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[playerId].pp[0], 0);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
    EXPECT_EQ(gDungeon->events[0].value2, MOVE_STRUGGLE);
}

TEST("(Dungeon) Growl baixa o Ataque do alvo, e o dano dele cai")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_BUG, MOVE_TACKLE);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 playerId, enemyId;

    LoadRoom();
    playerId = Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
    EXPECT(gDungeon->events[0].flags & DUNGEON_EVENT_FLAG_STATUS_MOVE);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_STAT_CHANGE);
    EXPECT_EQ(gDungeon->events[1].value, DUNGEON_STAT_ATK);
    EXPECT_EQ((s16)gDungeon->events[1].value2, -1);
    EXPECT_EQ(gDungeon->actors[enemyId].stages[DUNGEON_STAT_ATK], -1);
    // Tackle sem mesmo tipo: 6 de dano normalmente; com Ataque -1 (2/3): 20*2/3=13 -> 5
    EXPECT_EQ(Dungeon_CalcDamage(&gDungeon->actors[enemyId], &gDungeon->actors[playerId], MOVE_TACKLE), 5);
}

TEST("(Dungeon) O atributo para no limite de -6")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_BUG, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);

    LoadRoom();
    enemy.stages[DUNGEON_STAT_ATK] = -6;
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_STAT_LIMIT);
}

TEST("(Dungeon) Sand Attack baixa a pontaria e a chance de acerto cai")
{
    struct DungeonActor attacker = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor defender = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);

    ASSUME(GetMoveAccuracy(MOVE_TACKLE) == 100);
    EXPECT_EQ(Dungeon_CalcHitChance(&attacker, &defender, MOVE_TACKLE), 100);
    attacker.stages[DUNGEON_STAT_ACC] = -1;
    EXPECT_EQ(Dungeon_CalcHitChance(&attacker, &defender, MOVE_TACKLE), 75); // 100 * 3/4
    defender.stages[DUNGEON_STAT_EVASION] = 1;
    EXPECT_EQ(Dungeon_CalcHitChance(&attacker, &defender, MOVE_TACKLE), 60); // estágio -2: 3/5
}

TEST("(Dungeon) Poison Powder envenena, e o veneno tira 1/8 do HP no fim do turno")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_GRASS, MOVE_POISON_POWDER);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 enemyId;
    u32 i;
    bool32 sawPoisonDamage = FALSE;

    LoadRoom();
    enemyId = Dungeon_AddActor(gDungeon, &player) + 1;
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_STATUS);
    EXPECT_EQ(gDungeon->events[1].value, DUNGEON_STATUS_POISON);
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_POISON);
    for (i = 0; i < gDungeon->eventCount; i++)
    {
        if (gDungeon->events[i].type == DUNGEON_EVENT_STATUS_DAMAGE && gDungeon->events[i].target == enemyId)
        {
            sawPoisonDamage = TRUE;
            EXPECT_EQ(gDungeon->events[i].value, 12); // 100 / 8
        }
    }
    EXPECT(sawPoisonDamage);
    EXPECT_EQ(gDungeon->actors[enemyId].hp, 88);
}

TEST("(Dungeon) Pokémon Venenoso não se envenena")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_GRASS, MOVE_POISON_POWDER);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_POISON, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 enemyId;

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_NO_EFFECT);
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_NONE);
}

TEST("(Dungeon) Efeito com chance: Poison Sting envenena quando o sorteio deixa")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_POISON, MOVE_POISON_STING);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 enemyId;

    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_NONE); // modo fixo: chance nunca acontece

    gDungeon->rollMode = DUNGEON_ROLLS_FIXED_EFFECTS;
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_POISON);
}

TEST("(Dungeon) Sono impede de agir por alguns turnos e depois o Pokémon acorda")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_GRASS, MOVE_SLEEP_POWDER);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonAction sleep = Attack(DUNGEON_DIR_EAST);
    struct DungeonAction wait = Wait();
    u8 playerId, enemyId;

    LoadRoom();
    playerId = Dungeon_AddActor(gDungeon, &player);
    enemyId = Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &sleep);
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_SLEEP);
    EXPECT_EQ(gDungeon->actors[playerId].hp, 100); // turno 1: dormiu antes de agir (2 -> 1)

    Dungeon_DoTurn(gDungeon, &wait); // turno 2: ainda dorme (1 -> 0)
    EXPECT_EQ(gDungeon->actors[playerId].hp, 100);
    Dungeon_DoTurn(gDungeon, &wait); // turno 3: acorda e ataca
    EXPECT_EQ(gDungeon->actors[enemyId].status, DUNGEON_STATUS_NONE);
    EXPECT_LT(gDungeon->actors[playerId].hp, 100);
}

TEST("(Dungeon) Queimadura corta o dano de golpes físicos pela metade")
{
    struct DungeonActor attacker = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor defender = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);

    EXPECT_EQ(Dungeon_CalcDamage(&attacker, &defender, MOVE_TACKLE), 9);
    attacker.status = DUNGEON_STATUS_BURN;
    EXPECT_EQ(Dungeon_CalcDamage(&attacker, &defender, MOVE_TACKLE), 4); // 6 / 2 = 3; mesmo tipo: 4
}

TEST("(Dungeon) Absorb devolve metade do dano como HP")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_GRASS, MOVE_ABSORB);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 2, 1, TYPE_WATER, MOVE_GROWL);
    struct DungeonAction action = Attack(DUNGEON_DIR_EAST);
    u8 playerId;

    LoadRoom();
    player.hp = 50;
    playerId = Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_DoTurn(gDungeon, &action);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
    EXPECT_EQ(gDungeon->events[1].type, DUNGEON_EVENT_HEALED);
    EXPECT_EQ(gDungeon->events[1].value, gDungeon->events[0].value / 2);
    EXPECT_GT(gDungeon->actors[playerId].hp, 50);
}

// ---------------------------------------------------------------------------
// Batalha tática

TEST("(Dungeon) Alcance de movimento cresce com o nível, com bônus da Velocidade")
{
    struct DungeonActor actor = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    actor.level = 5;
    actor.species = SPECIES_SQUIRTLE;   // Velocidade 43: sem bônus
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 1);
    actor.species = SPECIES_TREECKO;    // 70: +1
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 2);
    actor.species = SPECIES_JOLTEON;    // 130: +2
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 3);
    actor.level = 40;
    actor.species = SPECIES_SQUIRTLE;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 3);
    actor.level = 100;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 5);
    actor.species = SPECIES_JOLTEON;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 7);
    actor.status = DUNGEON_STATUS_PARALYSIS;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 6);
    actor.status = DUNGEON_STATUS_NONE;
    actor.stages[DUNGEON_STAT_SPEED] = -4;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 5);
    actor.level = 5;
    actor.species = SPECIES_SQUIRTLE;
    EXPECT_EQ(Dungeon_GetMoveDistance(&actor), 1); // nunca menos que 1
}

TEST("(Dungeon) Alcance dos golpes: contato, à distância, área e em si")
{
    struct DungeonMoveRange range;
    Dungeon_GetMoveRange(MOVE_TACKLE, &range);
    EXPECT_EQ(range.kind, DUNGEON_RANGE_LINE);
    EXPECT_EQ(range.distance, 1);
    Dungeon_GetMoveRange(MOVE_WATER_GUN, &range);
    EXPECT_EQ(range.kind, DUNGEON_RANGE_LINE);
    EXPECT_EQ(range.distance, 3);
    Dungeon_GetMoveRange(MOVE_ROCK_THROW, &range);
    EXPECT_EQ(range.distance, 2);
    Dungeon_GetMoveRange(MOVE_SAND_ATTACK, &range);
    EXPECT_EQ(range.kind, DUNGEON_RANGE_LINE);
    EXPECT_EQ(range.distance, 2);
    Dungeon_GetMoveRange(MOVE_GROWL, &range);
    EXPECT_EQ(range.kind, DUNGEON_RANGE_AREA);
    Dungeon_GetMoveRange(MOVE_HARDEN, &range);
    EXPECT_EQ(range.kind, DUNGEON_RANGE_SELF);
}

TEST("(Dungeon) As casas alcançáveis passam por aliado, não por inimigo, e respeitam o limite")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor ally = MakeActor(DUNGEON_SIDE_ALLY, 2, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 1, 2, TYPE_NORMAL, MOVE_TACKLE);
    static u8 dist[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH];
    player.level = 20; // Wobbuffet nível 20: 2 casas
    LoadFloorFixed(sLongCorridor, ARRAY_COUNT(sLongCorridor));
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &ally);
    Dungeon_ComputeReach(gDungeon, 0, dist);
    EXPECT_EQ(dist[1][1], 0);
    EXPECT_EQ(dist[1][2], 1);   // casa do aliado: dá para passar
    EXPECT_EQ(dist[1][3], 2);   // passando pelo aliado
    EXPECT_EQ(dist[1][4], DUNGEON_UNREACHABLE);

    LoadRoom();
    player.x = 1; player.y = 1;
    enemy.x = 2; enemy.y = 1;
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_ComputeReach(gDungeon, 0, dist);
    EXPECT_EQ(dist[1][2], DUNGEON_UNREACHABLE); // inimigo bloqueia
    EXPECT_EQ(dist[2][2], 1);
    EXPECT_EQ(dist[1][3], 2);                   // contornando por baixo
}

TEST("(Dungeon) O caminho leva até a casa escolhida")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    u8 dirs[8];
    player.level = 20; // 2 casas
    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    EXPECT_EQ(Dungeon_GetPathTo(gDungeon, 0, 3, 1, dirs, 8), 2);
    EXPECT_EQ(dirs[0], DUNGEON_DIR_EAST);
    EXPECT_EQ(dirs[1], DUNGEON_DIR_EAST);
    EXPECT_EQ(Dungeon_GetPathTo(gDungeon, 0, 6, 1, dirs, 8), DUNGEON_UNREACHABLE);
}

TEST("(Dungeon) Golpe à distância acerta em linha e para no primeiro Pokémon")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_WATER, MOVE_WATER_GUN);
    struct DungeonActor near = MakeActor(DUNGEON_SIDE_ENEMY, 3, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor far = MakeActor(DUNGEON_SIDE_ENEMY, 4, 1, TYPE_NORMAL, MOVE_TACKLE);
    u8 dir;
    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &near);
    Dungeon_AddActor(gDungeon, &far);
    EXPECT(Dungeon_CanTarget(gDungeon, 0, 1, 1, MOVE_WATER_GUN, 1, &dir));
    EXPECT_EQ(dir, DUNGEON_DIR_EAST);
    EXPECT(!Dungeon_CanTarget(gDungeon, 0, 1, 1, MOVE_WATER_GUN, 2, NULL)); // atrás do primeiro
    EXPECT(!Dungeon_CanTarget(gDungeon, 0, 1, 1, MOVE_TACKLE, 1, NULL));    // contato: só colado
    EXPECT(Dungeon_MoveCoversCell(gDungeon, 0, MOVE_WATER_GUN, 2, 1));
    EXPECT(Dungeon_MoveCoversCell(gDungeon, 0, MOVE_WATER_GUN, 3, 1));
    EXPECT(!Dungeon_MoveCoversCell(gDungeon, 0, MOVE_WATER_GUN, 4, 1));

    Dungeon_ClearEvents(gDungeon);
    Dungeon_TacticsAttack(gDungeon, 0, 0, 1);
    EXPECT_LT(gDungeon->actors[1].hp, 100);
    EXPECT_EQ(gDungeon->actors[2].hp, 100);
    EXPECT_EQ(gDungeon->events[0].type, DUNGEON_EVENT_ATTACK);
}

TEST("(Dungeon) Golpe de área acerta todos os inimigos em volta")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 2, 2, TYPE_NORMAL, MOVE_GROWL);
    struct DungeonActor a = MakeActor(DUNGEON_SIDE_ENEMY, 3, 2, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor b = MakeActor(DUNGEON_SIDE_ENEMY, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &a);
    Dungeon_AddActor(gDungeon, &b);
    Dungeon_ClearEvents(gDungeon);
    Dungeon_TacticsAttack(gDungeon, 0, 0, 1);
    EXPECT_EQ(gDungeon->actors[1].stages[DUNGEON_STAT_ATK], -1);
    EXPECT_EQ(gDungeon->actors[2].stages[DUNGEON_STAT_ATK], -1);
}

TEST("(Dungeon) Começa o lado com o Pokémon mais rápido; empate é do jogador")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 5, 1, TYPE_NORMAL, MOVE_TACKLE);
    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    EXPECT(!Dungeon_EnemyStarts(gDungeon));
    gDungeon->actors[1].speed = 21;
    EXPECT(Dungeon_EnemyStarts(gDungeon));
}

TEST("(Dungeon) A IA do inimigo anda até onde alcança e ataca; sem alcance, se aproxima")
{
    struct DungeonActor player = MakeActor(DUNGEON_SIDE_PLAYER, 1, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonActor enemy = MakeActor(DUNGEON_SIDE_ENEMY, 3, 1, TYPE_NORMAL, MOVE_TACKLE);
    struct DungeonTacticsPlan plan;
    enemy.level = 20; // anda 2
    LoadRoom();
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_PlanEnemyUnit(gDungeon, 1, &plan);
    EXPECT_EQ(plan.targetId, 0);
    EXPECT_LE(max(abs(plan.x - 1), abs(plan.y - 1)), 1);   // colado no jogador
    EXPECT_LE(max(abs(plan.x - 3), abs(plan.y - 1)), 2);   // dentro do alcance de 2 casas

    LoadFloorFixed(sLongCorridor, ARRAY_COUNT(sLongCorridor));
    player.x = 1; enemy.x = 12;
    Dungeon_AddActor(gDungeon, &player);
    Dungeon_AddActor(gDungeon, &enemy);
    Dungeon_PlanEnemyUnit(gDungeon, 1, &plan);
    EXPECT_EQ(plan.targetId, DUNGEON_MAX_ACTORS);
    EXPECT_EQ(plan.x, 10);   // aproxima 2 casas
}
