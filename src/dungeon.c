#include "global.h"
#include "battle_util.h"
#include "dungeon.h"
#include "fpmath.h"
#include "move.h"
#include "pokemon.h"
#include "random.h"
#include "constants/items.h"

// Pokémon: Folclore — motor das dungeons. Veja include/dungeon.h.

EWRAM_DATA struct Dungeon gDungeonData = {0};

static const s8 sDirX[DUNGEON_DIR_COUNT] = { 0,  1, 1, 1, 0, -1, -1, -1 };
static const s8 sDirY[DUNGEON_DIR_COUNT] = { -1, -1, 0, 1, 1,  1,  0, -1 };

s8 Dungeon_DirX(u8 dir)
{
    return sDirX[dir % DUNGEON_DIR_COUNT];
}

s8 Dungeon_DirY(u8 dir)
{
    return sDirY[dir % DUNGEON_DIR_COUNT];
}

static u8 GetTeam(const struct DungeonActor *actor)
{
    return (actor->side == DUNGEON_SIDE_ENEMY) ? 1 : 0;
}

static s32 ChebyshevDistance(s32 x1, s32 y1, s32 x2, s32 y2)
{
    s32 dx = abs(x1 - x2);
    s32 dy = abs(y1 - y2);
    return (dx > dy) ? dx : dy;
}

static s32 ManhattanDistance(s32 x1, s32 y1, s32 x2, s32 y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

static void AddEvent(struct Dungeon *dungeon, u8 type, u8 actor, u8 target, u16 value, u16 value2)
{
    struct DungeonEvent *event;

    if (dungeon->eventCount >= DUNGEON_MAX_EVENTS)
        return;
    event = &dungeon->events[dungeon->eventCount++];
    event->type = type;
    event->actor = actor;
    event->target = target;
    event->value = value;
    event->value2 = value2;
    event->effectiveness = DUNGEON_EFFECT_NORMAL;
}

void Dungeon_LoadFloor(struct Dungeon *dungeon, const char *const *rows, u8 height)
{
    u32 x, y;
    u32 width = 0;

    memset(dungeon, 0, sizeof(*dungeon));
    if (height > DUNGEON_MAX_HEIGHT)
        height = DUNGEON_MAX_HEIGHT;
    if (height > 0)
    {
        while (rows[0][width] != '\0' && width < DUNGEON_MAX_WIDTH)
            width++;
    }
    dungeon->width = width;
    dungeon->height = height;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            switch (rows[y][x])
            {
            case '.':
                dungeon->tiles[y][x] = DUNGEON_TILE_FLOOR;
                break;
            case '>':
                dungeon->tiles[y][x] = DUNGEON_TILE_STAIRS;
                break;
            default:
                dungeon->tiles[y][x] = DUNGEON_TILE_WALL;
                break;
            }
        }
    }
    dungeon->playerId = DUNGEON_MAX_ACTORS;
}

u8 Dungeon_GetTile(const struct Dungeon *dungeon, s8 x, s8 y)
{
    if (x < 0 || y < 0 || x >= dungeon->width || y >= dungeon->height)
        return DUNGEON_TILE_WALL;
    return dungeon->tiles[y][x];
}

static bool32 IsWalkable(const struct Dungeon *dungeon, s8 x, s8 y)
{
    return Dungeon_GetTile(dungeon, x, y) != DUNGEON_TILE_WALL;
}

u8 Dungeon_GetActorAt(const struct Dungeon *dungeon, s8 x, s8 y)
{
    u32 i;

    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *actor = &dungeon->actors[i];
        if (actor->active && actor->x == x && actor->y == y)
            return i;
    }
    return DUNGEON_MAX_ACTORS;
}

// Só a geometria: a casa de destino não é parede e, na diagonal, nenhuma das
// duas casas laterais é parede (não dá para "cortar a quina" de uma parede).
// Vale para andar e para atacar.
bool32 Dungeon_CanStep(const struct Dungeon *dungeon, s8 x, s8 y, u8 dir)
{
    s8 dx = Dungeon_DirX(dir);
    s8 dy = Dungeon_DirY(dir);

    if (!IsWalkable(dungeon, x + dx, y + dy))
        return FALSE;
    if (dx != 0 && dy != 0)
    {
        if (!IsWalkable(dungeon, x + dx, y) || !IsWalkable(dungeon, x, y + dy))
            return FALSE;
    }
    return TRUE;
}

u8 Dungeon_AddActor(struct Dungeon *dungeon, const struct DungeonActor *actor)
{
    u32 i;

    if (!IsWalkable(dungeon, actor->x, actor->y)
     || Dungeon_GetActorAt(dungeon, actor->x, actor->y) != DUNGEON_MAX_ACTORS)
        return DUNGEON_MAX_ACTORS;

    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (!dungeon->actors[i].active)
        {
            dungeon->actors[i] = *actor;
            dungeon->actors[i].active = TRUE;
            if (actor->side == DUNGEON_SIDE_PLAYER && dungeon->playerId == DUNGEON_MAX_ACTORS)
                dungeon->playerId = i;
            return i;
        }
    }
    return DUNGEON_MAX_ACTORS;
}

static void FillActorFromMon(struct DungeonActor *actor, struct Pokemon *mon)
{
    u32 i;

    actor->species = GetMonData(mon, MON_DATA_SPECIES);
    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
        actor->moves[i] = GetMonData(mon, MON_DATA_MOVE1 + i);
    actor->hp = GetMonData(mon, MON_DATA_HP);
    actor->maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    actor->attack = GetMonData(mon, MON_DATA_ATK);
    actor->defense = GetMonData(mon, MON_DATA_DEF);
    actor->spAttack = GetMonData(mon, MON_DATA_SPATK);
    actor->spDefense = GetMonData(mon, MON_DATA_SPDEF);
    actor->speed = GetMonData(mon, MON_DATA_SPEED);
    actor->level = GetMonData(mon, MON_DATA_LEVEL);
    actor->types[0] = GetSpeciesType(actor->species, 0);
    actor->types[1] = GetSpeciesType(actor->species, 1);
}

u8 Dungeon_AddActorFromMon(struct Dungeon *dungeon, struct Pokemon *mon, u8 side, s8 x, s8 y)
{
    struct DungeonActor actor = {0};

    FillActorFromMon(&actor, mon);
    actor.x = x;
    actor.y = y;
    actor.facing = DUNGEON_DIR_SOUTH;
    actor.side = side;
    return Dungeon_AddActor(dungeon, &actor);
}

void Dungeon_ReplaceActorFromMon(struct Dungeon *dungeon, u8 actorId, struct Pokemon *mon)
{
    if (actorId >= DUNGEON_MAX_ACTORS)
        return;
    FillActorFromMon(&dungeon->actors[actorId], mon);
}

bool32 Dungeon_SwapControl(struct Dungeon *dungeon, u8 newPlayerId)
{
    u8 oldPlayerId = dungeon->playerId;
    struct DungeonActor *newPlayer;

    if (newPlayerId >= DUNGEON_MAX_ACTORS || newPlayerId == oldPlayerId)
        return FALSE;
    newPlayer = &dungeon->actors[newPlayerId];
    if (!newPlayer->active || newPlayer->side != DUNGEON_SIDE_ALLY)
        return FALSE;
    if (oldPlayerId < DUNGEON_MAX_ACTORS)
        dungeon->actors[oldPlayerId].side = DUNGEON_SIDE_ALLY;
    newPlayer->side = DUNGEON_SIDE_PLAYER;
    dungeon->playerId = newPlayerId;
    return TRUE;
}

// Fórmula de dano da geração 3: nível, poder do golpe, ataque e defesa (físico ou
// especial pela categoria do golpe), bônus de mesmo tipo (1,5x) e eficácia de tipo.
// Por enquanto sem variação aleatória, crítico, clima ou habilidades.
u32 Dungeon_CalcDamage(const struct DungeonActor *attacker, const struct DungeonActor *defender, u16 move)
{
    u32 power = GetMovePower(move);
    enum DamageCategory category = GetMoveCategory(move);
    enum Type moveType = GetMoveType(move);
    u32 attack, defense, damage;
    uq4_12_t modifier = UQ_4_12(1.0);

    if (move == MOVE_NONE || power == 0 || category == DAMAGE_CATEGORY_STATUS)
        return 0;

    if (category == DAMAGE_CATEGORY_SPECIAL)
    {
        attack = attacker->spAttack;
        defense = defender->spDefense;
    }
    else
    {
        attack = attacker->attack;
        defense = defender->defense;
    }
    if (defense == 0)
        defense = 1;

    damage = ((2 * attacker->level) / 5 + 2) * power * attack / defense / 50 + 2;

    if (moveType == attacker->types[0] || moveType == attacker->types[1])
        damage = damage * 3 / 2;

    modifier = uq4_12_multiply(modifier, GetTypeModifier(moveType, defender->types[0]));
    if (defender->types[1] != defender->types[0])
        modifier = uq4_12_multiply(modifier, GetTypeModifier(moveType, defender->types[1]));

    if (modifier == 0)
        return 0;
    damage = (damage * modifier) >> UQ_4_12_SHIFT;
    return (damage == 0) ? 1 : damage;
}

u32 Dungeon_CalcCatchOdds(const struct DungeonActor *target, u16 ballItem)
{
    u32 maxHp = (target->maxHp == 0) ? 1 : target->maxHp;
    u32 hp = (target->hp > maxHp) ? maxHp : target->hp;
    u32 ballMultiplier; // em décimos
    u32 odds;

    switch (ballItem)
    {
    case ITEM_MASTER_BALL: return 255;
    case ITEM_ULTRA_BALL:  ballMultiplier = 20; break;
    case ITEM_GREAT_BALL:  ballMultiplier = 15; break;
    default:               ballMultiplier = 10; break;
    }
    odds = (3 * maxHp - 2 * hp) * gSpeciesInfo[target->species].catchRate * ballMultiplier / (3 * maxHp * 10);
    if (odds > 255)
        odds = 255;
    if (odds == 0)
        odds = 1;
    return odds;
}

u8 Dungeon_GetEffectiveness(const struct DungeonActor *defender, u16 move)
{
    enum Type moveType = GetMoveType(move);
    uq4_12_t modifier = UQ_4_12(1.0);

    if (move == MOVE_NONE || GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
        return DUNGEON_EFFECT_NORMAL;
    modifier = uq4_12_multiply(modifier, GetTypeModifier(moveType, defender->types[0]));
    if (defender->types[1] != defender->types[0])
        modifier = uq4_12_multiply(modifier, GetTypeModifier(moveType, defender->types[1]));
    if (modifier == 0)
        return DUNGEON_EFFECT_IMMUNE;
    if (modifier > UQ_4_12(1.0))
        return DUNGEON_EFFECT_SUPER;
    if (modifier < UQ_4_12(1.0))
        return DUNGEON_EFFECT_NOT_VERY;
    return DUNGEON_EFFECT_NORMAL;
}

u32 Dungeon_CalcExpYield(const struct DungeonActor *defeated)
{
    u32 exp = gSpeciesInfo[defeated->species].expYield * defeated->level / 7;
    return (exp == 0) ? 1 : exp;
}

static void Faint(struct Dungeon *dungeon, u8 actorId, u8 attackerId)
{
    dungeon->actors[actorId].active = FALSE;
    AddEvent(dungeon, DUNGEON_EVENT_FAINTED, actorId, attackerId, 0, 0);
}

static void DoMove(struct Dungeon *dungeon, u8 actorId, u8 dir)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    s8 nx = actor->x + Dungeon_DirX(dir);
    s8 ny = actor->y + Dungeon_DirY(dir);

    actor->facing = dir;
    if (!Dungeon_CanStep(dungeon, actor->x, actor->y, dir)
     || Dungeon_GetActorAt(dungeon, nx, ny) != DUNGEON_MAX_ACTORS)
    {
        AddEvent(dungeon, DUNGEON_EVENT_BLOCKED, actorId, actorId, 0, 0);
        return;
    }
    actor->x = nx;
    actor->y = ny;
    AddEvent(dungeon, DUNGEON_EVENT_MOVED, actorId, actorId, nx, ny);
}

static void DoAttack(struct Dungeon *dungeon, u8 actorId, u8 dir, u8 moveSlot)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u16 move = actor->moves[moveSlot % DUNGEON_MAX_MOVES];
    u8 targetId = DUNGEON_MAX_ACTORS;
    u32 damage;

    actor->facing = dir;
    if (Dungeon_CanStep(dungeon, actor->x, actor->y, dir))
        targetId = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));

    // Golpes só acertam o time adversário: o jogador não machuca o parceiro.
    if (targetId == DUNGEON_MAX_ACTORS || GetTeam(&dungeon->actors[targetId]) == GetTeam(actor))
    {
        AddEvent(dungeon, DUNGEON_EVENT_MISSED, actorId, actorId, 0, move);
        return;
    }

    damage = Dungeon_CalcDamage(actor, &dungeon->actors[targetId], move);
    if (damage >= dungeon->actors[targetId].hp)
        dungeon->actors[targetId].hp = 0;
    else
        dungeon->actors[targetId].hp -= damage;
    AddEvent(dungeon, DUNGEON_EVENT_ATTACK, actorId, targetId, damage, move);
    if (dungeon->eventCount > 0 && dungeon->events[dungeon->eventCount - 1].type == DUNGEON_EVENT_ATTACK)
        dungeon->events[dungeon->eventCount - 1].effectiveness = Dungeon_GetEffectiveness(&dungeon->actors[targetId], move);

    if (dungeon->actors[targetId].hp == 0)
        Faint(dungeon, targetId, actorId);
}

static void DoThrowBall(struct Dungeon *dungeon, u8 actorId, u8 dir, u16 ballItem)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 targetId = DUNGEON_MAX_ACTORS;
    u32 odds;

    actor->facing = dir;
    if (Dungeon_CanStep(dungeon, actor->x, actor->y, dir))
        targetId = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));
    if (targetId == DUNGEON_MAX_ACTORS || dungeon->actors[targetId].side != DUNGEON_SIDE_ENEMY)
    {
        AddEvent(dungeon, DUNGEON_EVENT_BALL_MISSED, actorId, actorId, 0, ballItem);
        return;
    }

    odds = Dungeon_CalcCatchOdds(&dungeon->actors[targetId], ballItem);
    if (odds >= 255 || (Random() % 255) < odds)
    {
        dungeon->actors[targetId].active = FALSE;
        AddEvent(dungeon, DUNGEON_EVENT_CAUGHT, actorId, targetId, 0, ballItem);
    }
    else
    {
        AddEvent(dungeon, DUNGEON_EVENT_BALL_FAILED, actorId, targetId, 0, ballItem);
    }
}

// Direção de um ator inimigo adjacente que dá para atacar, ou DUNGEON_DIR_COUNT.
static u8 FindAdjacentFoe(const struct Dungeon *dungeon, u8 actorId)
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    u32 dir;

    for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
    {
        u8 other;
        if (!Dungeon_CanStep(dungeon, actor->x, actor->y, dir))
            continue;
        other = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));
        if (other != DUNGEON_MAX_ACTORS && GetTeam(&dungeon->actors[other]) != GetTeam(actor))
            return dir;
    }
    return DUNGEON_DIR_COUNT;
}

static u8 ChooseBestMove(const struct Dungeon *dungeon, u8 actorId, u8 targetId)
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    u32 i, best = 0, bestDamage = 0;

    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        u32 damage = Dungeon_CalcDamage(actor, &dungeon->actors[targetId], actor->moves[i]);
        if (damage > bestDamage)
        {
            bestDamage = damage;
            best = i;
        }
    }
    return best;
}

// Busca de caminho: distância (em passos, com diagonais) de cada casa até o alvo,
// contornando paredes e outros atores. Limitada a DUNGEON_PATH_MAX_STEPS passos.
#define DUNGEON_PATH_MAX_STEPS 16
#define PATH_UNREACHABLE 0xFF

EWRAM_DATA static u8 sPathDist[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH] = {0};
EWRAM_DATA static u16 sPathQueue[DUNGEON_MAX_HEIGHT * DUNGEON_MAX_WIDTH] = {0};

static void BuildPathMap(const struct Dungeon *dungeon, u8 moverId, s8 tx, s8 ty)
{
    u32 head = 0, tail = 0;

    memset(sPathDist, PATH_UNREACHABLE, sizeof(sPathDist));
    sPathDist[ty][tx] = 0;
    sPathQueue[tail++] = ty * DUNGEON_MAX_WIDTH + tx;
    while (head < tail)
    {
        u16 cell = sPathQueue[head++];
        s8 x = cell % DUNGEON_MAX_WIDTH;
        s8 y = cell / DUNGEON_MAX_WIDTH;
        u8 d = sPathDist[y][x];
        u32 dir;

        if (d >= DUNGEON_PATH_MAX_STEPS)
            continue;
        for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
        {
            s8 nx = x + Dungeon_DirX(dir);
            s8 ny = y + Dungeon_DirY(dir);
            u8 occupant;

            if (!Dungeon_CanStep(dungeon, x, y, dir) || sPathDist[ny][nx] != PATH_UNREACHABLE)
                continue;
            occupant = Dungeon_GetActorAt(dungeon, nx, ny);
            if (occupant != DUNGEON_MAX_ACTORS && occupant != moverId)
                continue;
            sPathDist[ny][nx] = d + 1;
            sPathQueue[tail++] = ny * DUNGEON_MAX_WIDTH + nx;
        }
    }
}

// Um passo pelo menor caminho até (tx, ty). Em empate, prefere a casa mais perto
// do alvo em linha reta. Devolve FALSE se ficou parado.
static bool32 StepToward(struct Dungeon *dungeon, u8 actorId, s8 tx, s8 ty)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 bestDist;
    s32 bestMan = 0;
    u8 bestDir = DUNGEON_DIR_COUNT;
    u32 dir;

    BuildPathMap(dungeon, actorId, tx, ty);
    bestDist = sPathDist[actor->y][actor->x];
    for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
    {
        s8 nx = actor->x + Dungeon_DirX(dir);
        s8 ny = actor->y + Dungeon_DirY(dir);
        s32 man;

        if (!Dungeon_CanStep(dungeon, actor->x, actor->y, dir)
         || Dungeon_GetActorAt(dungeon, nx, ny) != DUNGEON_MAX_ACTORS
         || sPathDist[ny][nx] == PATH_UNREACHABLE)
            continue;
        man = ManhattanDistance(nx, ny, tx, ty);
        if (sPathDist[ny][nx] < bestDist || (sPathDist[ny][nx] == bestDist && bestDir != DUNGEON_DIR_COUNT && man < bestMan))
        {
            bestDist = sPathDist[ny][nx];
            bestMan = man;
            bestDir = dir;
        }
    }
    if (bestDir == DUNGEON_DIR_COUNT)
        return FALSE;
    DoMove(dungeon, actorId, bestDir);
    return TRUE;
}

static void RunAllyAI(struct Dungeon *dungeon, u8 actorId)
{
    struct DungeonActor *player;
    u8 dir = FindAdjacentFoe(dungeon, actorId);

    if (dir != DUNGEON_DIR_COUNT)
    {
        struct DungeonActor *actor = &dungeon->actors[actorId];
        u8 targetId = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));
        DoAttack(dungeon, actorId, dir, ChooseBestMove(dungeon, actorId, targetId));
        return;
    }

    // Segue o jogador, ficando colado nele.
    if (dungeon->playerId >= DUNGEON_MAX_ACTORS || !dungeon->actors[dungeon->playerId].active)
        return;
    player = &dungeon->actors[dungeon->playerId];
    if (ChebyshevDistance(dungeon->actors[actorId].x, dungeon->actors[actorId].y, player->x, player->y) > 1)
        StepToward(dungeon, actorId, player->x, player->y);
}

static void RunEnemyAI(struct Dungeon *dungeon, u8 actorId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 dir = FindAdjacentFoe(dungeon, actorId);
    u32 i;
    u8 targetId = DUNGEON_MAX_ACTORS;
    s32 targetDist = DUNGEON_SIGHT_RANGE + 1;

    if (dir != DUNGEON_DIR_COUNT)
    {
        targetId = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));
        DoAttack(dungeon, actorId, dir, ChooseBestMove(dungeon, actorId, targetId));
        return;
    }

    // Persegue o adversário mais perto dentro do alcance de visão.
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *other = &dungeon->actors[i];
        s32 dist;
        if (!other->active || GetTeam(other) == GetTeam(actor))
            continue;
        dist = ChebyshevDistance(actor->x, actor->y, other->x, other->y);
        if (dist < targetDist)
        {
            targetDist = dist;
            targetId = i;
        }
    }
    if (targetId != DUNGEON_MAX_ACTORS)
        StepToward(dungeon, actorId, dungeon->actors[targetId].x, dungeon->actors[targetId].y);
}

enum DungeonOutcome Dungeon_DoTurn(struct Dungeon *dungeon, const struct DungeonAction *playerAction)
{
    u8 playerId = dungeon->playerId;
    struct DungeonActor *player;
    u32 i;

    dungeon->eventCount = 0;
    if (playerId >= DUNGEON_MAX_ACTORS || !dungeon->actors[playerId].active)
        return DUNGEON_OUTCOME_DEFEATED;
    player = &dungeon->actors[playerId];
    dungeon->turn++;

    switch (playerAction->type)
    {
    case DUNGEON_ACTION_MOVE:
        DoMove(dungeon, playerId, playerAction->dir);
        if (Dungeon_GetTile(dungeon, player->x, player->y) == DUNGEON_TILE_STAIRS)
        {
            AddEvent(dungeon, DUNGEON_EVENT_STAIRS, playerId, playerId, 0, 0);
            return DUNGEON_OUTCOME_STAIRS;
        }
        break;
    case DUNGEON_ACTION_ATTACK:
        DoAttack(dungeon, playerId, playerAction->dir, playerAction->moveSlot);
        break;
    case DUNGEON_ACTION_THROW_BALL:
        DoThrowBall(dungeon, playerId, playerAction->dir, playerAction->item);
        break;
    case DUNGEON_ACTION_WAIT:
    default:
        break;
    }

    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (i != playerId && dungeon->actors[i].active && dungeon->actors[i].side == DUNGEON_SIDE_ALLY)
            RunAllyAI(dungeon, i);
    }
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (dungeon->actors[i].active && dungeon->actors[i].side == DUNGEON_SIDE_ENEMY)
        {
            RunEnemyAI(dungeon, i);
            if (!player->active)
                return DUNGEON_OUTCOME_DEFEATED;
        }
    }
    return DUNGEON_OUTCOME_CONTINUE;
}
