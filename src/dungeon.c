#include "global.h"
#include "folclore_lendas.h"
#include "battle_util.h"
#include "dungeon.h"
#include "fpmath.h"
#include "move.h"
#include "pokemon.h"
#include "random.h"
#include "constants/battle.h"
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

static struct DungeonEvent *AddEvent(struct Dungeon *dungeon, u8 type, u8 actor, u8 target, u16 value, u16 value2)
{
    struct DungeonEvent *event;

    if (dungeon->eventCount >= DUNGEON_MAX_EVENTS)
        return NULL;
    event = &dungeon->events[dungeon->eventCount++];
    event->type = type;
    event->actor = actor;
    event->target = target;
    event->value = value;
    event->value2 = value2;
    event->effectiveness = DUNGEON_EFFECT_NORMAL;
    event->flags = 0;
    return event;
}

// ---------------------------------------------------------------------------
// Campo de batalha: clima e barreiras de cada time (0 = jogador, 1 = inimigos).
// Os contadores descem no fim da vez de cada lado (5 rodadas = 10 vezes).

static u8 sWeather, sWeatherTurns;
static u8 sReflectTurns[2], sLightScreenTurns[2];

void Dungeon_ResetField(void)
{
    sWeather = DUNGEON_WEATHER_NONE;
    sWeatherTurns = 0;
    sReflectTurns[0] = sReflectTurns[1] = 0;
    sLightScreenTurns[0] = sLightScreenTurns[1] = 0;
}

// ---------------------------------------------------------------------------
// Sorteios (os modos fixos deixam os testes exatos)

static bool32 RollHit(const struct Dungeon *dungeon, u32 chance)
{
    if (chance >= 100 || dungeon->rollMode != DUNGEON_ROLLS_RANDOM)
        return TRUE;
    return (Random() % 100) < chance;
}

static bool32 RollCritical(const struct Dungeon *dungeon)
{
    if (dungeon->rollMode != DUNGEON_ROLLS_RANDOM)
        return FALSE;
    return (Random() % 24) == 0; // 1 em 24, como nas gerações 7 em diante
}

static u32 RollDamagePercent(const struct Dungeon *dungeon)
{
    if (dungeon->rollMode != DUNGEON_ROLLS_RANDOM)
        return 100;
    return 85 + Random() % 16;
}

static bool32 RollEffect(const struct Dungeon *dungeon, u32 chance)
{
    if (chance == 0 || chance >= 100)
        return TRUE;
    if (dungeon->rollMode == DUNGEON_ROLLS_FIXED)
        return FALSE;
    if (dungeon->rollMode == DUNGEON_ROLLS_FIXED_EFFECTS)
        return TRUE;
    return (Random() % 100) < chance;
}

static u8 RollSleepTurns(const struct Dungeon *dungeon)
{
    if (dungeon->rollMode != DUNGEON_ROLLS_RANDOM)
        return 2;
    return 1 + Random() % 3;
}

static bool32 RollFullParalysis(const struct Dungeon *dungeon)
{
    if (dungeon->rollMode != DUNGEON_ROLLS_RANDOM)
        return FALSE;
    return (Random() % 4) == 0;
}

void Dungeon_LoadFloor(struct Dungeon *dungeon, const char *const *rows, u8 height)
{
    Dungeon_ResetField();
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

static void ReadStatus(struct DungeonActor *actor, u32 status1)
{
    actor->status = DUNGEON_STATUS_NONE;
    actor->sleepTurns = 0;
    if (status1 & STATUS1_SLEEP)
    {
        actor->status = DUNGEON_STATUS_SLEEP;
        actor->sleepTurns = status1 & STATUS1_SLEEP;
    }
    else if (status1 & (STATUS1_POISON | STATUS1_TOXIC_POISON))
    {
        actor->status = DUNGEON_STATUS_POISON;
    }
    else if (status1 & STATUS1_BURN)
    {
        actor->status = DUNGEON_STATUS_BURN;
    }
    else if (status1 & STATUS1_PARALYSIS)
    {
        actor->status = DUNGEON_STATUS_PARALYSIS;
    }
    else if (status1 & STATUS1_FREEZE)
    {
        actor->status = DUNGEON_STATUS_FREEZE;
    }
}

void Dungeon_SaveActorToMon(const struct DungeonActor *actor, struct Pokemon *mon)
{
    u32 i, status1 = 0;
    u16 hp = actor->hp;

    // O HP do tabuleiro de um Alfa é maior: volta para a escala do Pokémon.
    if (Folclore_IsAlfa(mon) && actor->maxHp)
        hp = (u32)actor->hp * GetMonData(mon, MON_DATA_MAX_HP) / actor->maxHp;

    SetMonData(mon, MON_DATA_HP, &hp);
    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        u8 pp = actor->pp[i];
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
    switch (actor->status)
    {
    case DUNGEON_STATUS_POISON:    status1 = STATUS1_POISON; break;
    case DUNGEON_STATUS_BURN:      status1 = STATUS1_BURN; break;
    case DUNGEON_STATUS_PARALYSIS: status1 = STATUS1_PARALYSIS; break;
    case DUNGEON_STATUS_FREEZE:    status1 = STATUS1_FREEZE; break;
    case DUNGEON_STATUS_SLEEP:     status1 = STATUS1_SLEEP_TURN(actor->sleepTurns > 7 ? 7 : actor->sleepTurns); break;
    default: break;
    }
    if (hp == 0)
        status1 = 0;
    SetMonData(mon, MON_DATA_STATUS, &status1);
}

static void FillActorFromMon(struct DungeonActor *actor, struct Pokemon *mon)
{
    u32 i;

    actor->species = GetMonData(mon, MON_DATA_SPECIES);
    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        actor->moves[i] = GetMonData(mon, MON_DATA_MOVE1 + i);
        actor->pp[i] = GetMonData(mon, MON_DATA_PP1 + i);
    }
    ReadStatus(actor, GetMonData(mon, MON_DATA_STATUS));
    actor->hp = GetMonData(mon, MON_DATA_HP);
    actor->maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    actor->attack = GetMonData(mon, MON_DATA_ATK);
    actor->defense = GetMonData(mon, MON_DATA_DEF);
    actor->spAttack = GetMonData(mon, MON_DATA_SPATK);
    actor->spDefense = GetMonData(mon, MON_DATA_SPDEF);
    actor->speed = GetMonData(mon, MON_DATA_SPEED);
    actor->level = GetMonData(mon, MON_DATA_LEVEL);
    if (Folclore_IsAlfa(mon))
    {
        // Alfa: +50% de HP e +20% nos outros atributos no tabuleiro.
        actor->hp = actor->hp * 3 / 2;
        actor->maxHp = actor->maxHp * 3 / 2;
        actor->attack = actor->attack * 6 / 5;
        actor->defense = actor->defense * 6 / 5;
        actor->spAttack = actor->spAttack * 6 / 5;
        actor->spDefense = actor->spDefense * 6 / 5;
        actor->speed = actor->speed * 6 / 5;
    }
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
    memset(dungeon->actors[actorId].stages, 0, sizeof(dungeon->actors[actorId].stages));
    dungeon->actors[actorId].confuseTurns = 0;
    dungeon->actors[actorId].toxicCount = 0;
    dungeon->actors[actorId].volatiles = 0;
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

static u32 ApplyStage(u32 value, s8 stage)
{
    if (stage >= 0)
        value = value * (2 + stage) / 2;
    else
        value = value * 2 / (2 - stage);
    return (value == 0) ? 1 : value;
}

u32 Dungeon_CalcHitChance(const struct DungeonActor *attacker, const struct DungeonActor *defender, u16 move)
{
    u32 accuracy = GetMoveAccuracy(move);
    s32 stage = attacker->stages[DUNGEON_STAT_ACC] - defender->stages[DUNGEON_STAT_EVASION];
    u32 chance;

    if (accuracy == 0)
        return 100;
    if (stage > DUNGEON_MAX_STAGE)
        stage = DUNGEON_MAX_STAGE;
    if (stage < -DUNGEON_MAX_STAGE)
        stage = -DUNGEON_MAX_STAGE;
    if (stage >= 0)
        chance = accuracy * (3 + stage) / 3;
    else
        chance = accuracy * 3 / (3 - stage);
    return (chance > 100) ? 100 : chance;
}

// Fórmula de dano da geração 3: nível, poder do golpe, ataque e defesa (físico ou
// especial pela categoria do golpe, com os estágios), bônus de mesmo tipo (1,5x),
// eficácia de tipo e queimadura (golpes físicos pela metade). Sem sorteios aqui.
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
        attack = ApplyStage(attacker->spAttack, attacker->stages[DUNGEON_STAT_SPATK]);
        defense = ApplyStage(defender->spDefense, defender->stages[DUNGEON_STAT_SPDEF]);
    }
    else
    {
        attack = ApplyStage(attacker->attack, attacker->stages[DUNGEON_STAT_ATK]);
        defense = ApplyStage(defender->defense, defender->stages[DUNGEON_STAT_DEF]);
    }
    if (defense == 0)
        defense = 1;

    damage = ((2 * attacker->level) / 5 + 2) * power * attack / defense / 50 + 2;

    if (category == DAMAGE_CATEGORY_PHYSICAL && attacker->status == DUNGEON_STATUS_BURN)
        damage /= 2;

    if (moveType == attacker->types[0] || moveType == attacker->types[1])
        damage = damage * 3 / 2;

    // Clima: chuva fortalece Água e enfraquece Fogo; sol faz o contrário.
    if ((sWeather == DUNGEON_WEATHER_RAIN && moveType == TYPE_WATER) || (sWeather == DUNGEON_WEATHER_SUN && moveType == TYPE_FIRE))
        damage = damage * 3 / 2;
    else if ((sWeather == DUNGEON_WEATHER_RAIN && moveType == TYPE_FIRE) || (sWeather == DUNGEON_WEATHER_SUN && moveType == TYPE_WATER))
        damage /= 2;
    // Reflect corta o dano físico pela metade; Light Screen, o especial.
    if ((category == DAMAGE_CATEGORY_PHYSICAL && sReflectTurns[GetTeam(defender)])
     || (category == DAMAGE_CATEGORY_SPECIAL && sLightScreenTurns[GetTeam(defender)]))
        damage /= 2;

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

// ---------------------------------------------------------------------------
// Atributos e status

static void ChangeStat(struct Dungeon *dungeon, u8 userId, u8 targetId, u8 stat, s32 delta)
{
    s8 *stage = &dungeon->actors[targetId].stages[stat];
    s32 newStage = *stage + delta;
    struct DungeonEvent *event;

    if (newStage > DUNGEON_MAX_STAGE)
        newStage = DUNGEON_MAX_STAGE;
    if (newStage < -DUNGEON_MAX_STAGE)
        newStage = -DUNGEON_MAX_STAGE;
    if (newStage == *stage)
    {
        AddEvent(dungeon, DUNGEON_EVENT_STAT_LIMIT, userId, targetId, stat, 0);
        return;
    }
    event = AddEvent(dungeon, DUNGEON_EVENT_STAT_CHANGE, userId, targetId, stat, (u16)(s16)(newStage - *stage));
    (void)event;
    *stage = newStage;
}

static void ApplyStatChanges(struct Dungeon *dungeon, u8 userId, u8 targetId, const struct AdditionalEffect *effect, bool32 lower)
{
    const u8 amounts[DUNGEON_STAT_COUNT] =
    {
        [DUNGEON_STAT_ATK] = effect->attack,
        [DUNGEON_STAT_DEF] = effect->defense,
        [DUNGEON_STAT_SPATK] = effect->spAtk,
        [DUNGEON_STAT_SPDEF] = effect->spDef,
        [DUNGEON_STAT_SPEED] = effect->speed,
        [DUNGEON_STAT_ACC] = effect->accuracy,
        [DUNGEON_STAT_EVASION] = effect->evasion,
    };
    u32 i;

    for (i = 0; i < DUNGEON_STAT_COUNT; i++)
    {
        if (amounts[i] != 0)
            ChangeStat(dungeon, userId, targetId, i, lower ? -(s32)amounts[i] : (s32)amounts[i]);
    }
}

static u8 MoveEffectToStatus(enum MoveEffect moveEffect)
{
    switch (moveEffect)
    {
    case MOVE_EFFECT_SLEEP:     return DUNGEON_STATUS_SLEEP;
    case MOVE_EFFECT_POISON:
    case MOVE_EFFECT_TOXIC:     return DUNGEON_STATUS_POISON;
    case MOVE_EFFECT_BURN:      return DUNGEON_STATUS_BURN;
    case MOVE_EFFECT_PARALYSIS: return DUNGEON_STATUS_PARALYSIS;
    case MOVE_EFFECT_FREEZE:    return DUNGEON_STATUS_FREEZE;
    default:                    return DUNGEON_STATUS_NONE;
    }
}

static bool32 HasType(const struct DungeonActor *actor, enum Type type)
{
    return actor->types[0] == type || actor->types[1] == type;
}

// Status oficiais: um de cada vez; Venenoso e Aço não se envenenam, Fogo não se
// queima, Elétrico não fica paralisado.
static bool32 TryApplyStatus(struct Dungeon *dungeon, u8 userId, u8 targetId, u8 status)
{
    struct DungeonActor *target = &dungeon->actors[targetId];

    if (status == DUNGEON_STATUS_NONE || target->status != DUNGEON_STATUS_NONE || !target->active)
        return FALSE;
    if (status == DUNGEON_STATUS_POISON && (HasType(target, TYPE_POISON) || HasType(target, TYPE_STEEL)))
        return FALSE;
    if (status == DUNGEON_STATUS_BURN && HasType(target, TYPE_FIRE))
        return FALSE;
    if (status == DUNGEON_STATUS_PARALYSIS && HasType(target, TYPE_ELECTRIC))
        return FALSE;
    if (status == DUNGEON_STATUS_FREEZE && (HasType(target, TYPE_ICE) || sWeather == DUNGEON_WEATHER_SUN))
        return FALSE;
    target->status = status;
    target->toxicCount = 0;
    if (status == DUNGEON_STATUS_SLEEP)
        target->sleepTurns = RollSleepTurns(dungeon);
    AddEvent(dungeon, DUNGEON_EVENT_STATUS, userId, targetId, status, 0);
    return TRUE;
}

// Golpe de status que age em quem usa ou no campo (Swords Dance, Recover, Protect, clima...).
static bool32 IsSelfStatMove(u16 move)
{
    const struct AdditionalEffect *effect;

    if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
    {
        switch (GetMoveEffect(move))
        {
        case EFFECT_RESTORE_HP:
        case EFFECT_SOFTBOILED:
        case EFFECT_ROOST:
        case EFFECT_MORNING_SUN:
        case EFFECT_SYNTHESIS:
        case EFFECT_MOONLIGHT:
        case EFFECT_REST:
        case EFFECT_PROTECT:
        case EFFECT_REFLECT:
        case EFFECT_LIGHT_SCREEN:
        case EFFECT_WEATHER:
        case EFFECT_FOCUS_ENERGY:
        case EFFECT_HAZE:
            return TRUE;
        default:
            break;
        }
    }

    if (GetMoveCategory(move) != DAMAGE_CATEGORY_STATUS || GetMoveEffect(move) != EFFECT_STAT_CHANGE
     || GetMoveAdditionalEffectCount(move) == 0)
        return FALSE;
    effect = GetMoveAdditionalEffectById(move, 0);
    return effect->moveEffect == STAT_CHANGE_EFFECT_PLUS;
}


// ---------------------------------------------------------------------------
// Efeitos especiais dos golpes

static void Info(struct Dungeon *dungeon, u8 actorId, u8 targetId, u16 info, u16 number)
{
    AddEvent(dungeon, DUNGEON_EVENT_INFO, actorId, targetId, info, number);
}

static void LoseHp(struct Dungeon *dungeon, u8 actorId, u32 amount, u16 info, u8 sourceId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    if (!actor->active || actor->hp == 0)
        return;
    if (amount == 0)
        amount = 1;
    if (amount > actor->hp)
        amount = actor->hp;
    actor->hp -= amount;
    Info(dungeon, actorId, actorId, info, amount);
    if (actor->hp == 0)
        Faint(dungeon, actorId, sourceId);
}

static void Heal(struct Dungeon *dungeon, u8 actorId, u32 amount, u16 move)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    if (actor->hp + amount > actor->maxHp)
        amount = actor->maxHp - actor->hp;
    if (amount == 0)
    {
        Info(dungeon, actorId, actorId, DUNGEON_INFO_FAILED, 0);
        return;
    }
    actor->hp += amount;
    AddEvent(dungeon, DUNGEON_EVENT_HEALED, actorId, actorId, amount, move);
}

static void TryConfuse(struct Dungeon *dungeon, u8 userId, u8 targetId)
{
    struct DungeonActor *target = &dungeon->actors[targetId];
    if (!target->active || target->confuseTurns > 0)
        return;
    target->confuseTurns = (dungeon->rollMode != DUNGEON_ROLLS_RANDOM) ? 2 : 2 + Random() % 4;
    Info(dungeon, userId, targetId, DUNGEON_INFO_CONFUSED, 0);
}

static void SetWeather(struct Dungeon *dungeon, u8 actorId, u8 weather)
{
    static const u16 infos[] = { 0, DUNGEON_INFO_RAIN, DUNGEON_INFO_SUN, DUNGEON_INFO_SAND, DUNGEON_INFO_HAIL };
    if (weather == DUNGEON_WEATHER_NONE || sWeather == weather)
    {
        Info(dungeon, actorId, actorId, DUNGEON_INFO_FAILED, 0);
        return;
    }
    sWeather = weather;
    sWeatherTurns = 10;
    Info(dungeon, actorId, actorId, infos[weather], 0);
}

static u8 MoveWeatherToDungeon(u16 move)
{
    switch (GetMoveWeatherType(move))
    {
    case BATTLE_WEATHER_RAIN:      return DUNGEON_WEATHER_RAIN;
    case BATTLE_WEATHER_SUN:       return DUNGEON_WEATHER_SUN;
    case BATTLE_WEATHER_SANDSTORM: return DUNGEON_WEATHER_SAND;
    case BATTLE_WEATHER_HAIL:
    case BATTLE_WEATHER_SNOW:      return DUNGEON_WEATHER_HAIL;
    default:                       return DUNGEON_WEATHER_NONE;
    }
}

// Roar e Whirlwind: empurram o alvo até 2 casas para longe de quem usou.
static void BlowAway(struct Dungeon *dungeon, u8 actorId, u8 targetId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    struct DungeonActor *target = &dungeon->actors[targetId];
    s32 dx = (target->x > actor->x) - (target->x < actor->x);
    s32 dy = (target->y > actor->y) - (target->y < actor->y);
    u32 d, step, moved = 0;

    for (d = 0; d < DUNGEON_DIR_COUNT; d++)
    {
        if (Dungeon_DirX(d) == dx && Dungeon_DirY(d) == dy)
            break;
    }
    for (step = 0; step < 2 && d < DUNGEON_DIR_COUNT; step++)
    {
        if (!Dungeon_CanStep(dungeon, target->x, target->y, d)
         || Dungeon_GetActorAt(dungeon, target->x + dx, target->y + dy) != DUNGEON_MAX_ACTORS)
            break;
        target->x += dx;
        target->y += dy;
        moved++;
    }
    Info(dungeon, actorId, targetId, moved ? DUNGEON_INFO_BLOWN_AWAY : DUNGEON_INFO_FAILED, moved);
}

static u32 HealAmountForWeather(const struct DungeonActor *actor)
{
    if (sWeather == DUNGEON_WEATHER_SUN)
        return actor->maxHp * 2 / 3;
    if (sWeather != DUNGEON_WEATHER_NONE)
        return actor->maxHp / 4;
    return actor->maxHp / 2;
}

static void DoStatusMove(struct Dungeon *dungeon, u8 actorId, u8 targetId, u16 move)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    struct DungeonActor *target = &dungeon->actors[targetId];
    u8 team = GetTeam(actor);
    u32 eventsBefore = dungeon->eventCount;

    switch (GetMoveEffect(move))
    {
    case EFFECT_STAT_CHANGE:
        if (GetMoveAdditionalEffectCount(move) > 0)
        {
            const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, 0);
            if (effect->moveEffect == STAT_CHANGE_EFFECT_PLUS)
                ApplyStatChanges(dungeon, actorId, actorId, effect, FALSE);
            else
                ApplyStatChanges(dungeon, actorId, targetId, effect, TRUE);
        }
        break;
    case EFFECT_NON_VOLATILE_STATUS:
        if (TryApplyStatus(dungeon, actorId, targetId, MoveEffectToStatus(GetMoveNonVolatileStatus(move)))
         && GetMoveNonVolatileStatus(move) == MOVE_EFFECT_TOXIC)
        {
            target->toxicCount = 1;
            Info(dungeon, actorId, targetId, DUNGEON_INFO_BADLY_POISONED, 0);
        }
        break;
    case EFFECT_CONFUSE:
        TryConfuse(dungeon, actorId, targetId);
        break;
    case EFFECT_SWAGGER:
        if (GetMoveAdditionalEffectCount(move) > 0)
            ApplyStatChanges(dungeon, actorId, targetId, GetMoveAdditionalEffectById(move, 0), FALSE);
        TryConfuse(dungeon, actorId, targetId);
        break;
    case EFFECT_RESTORE_HP:
    case EFFECT_SOFTBOILED:
    case EFFECT_ROOST:
        Heal(dungeon, actorId, actor->maxHp / 2, move);
        break;
    case EFFECT_MORNING_SUN:
    case EFFECT_SYNTHESIS:
    case EFFECT_MOONLIGHT:
        Heal(dungeon, actorId, HealAmountForWeather(actor), move);
        break;
    case EFFECT_REST:
        if (actor->hp >= actor->maxHp)
        {
            Info(dungeon, actorId, actorId, DUNGEON_INFO_FAILED, 0);
            break;
        }
        actor->hp = actor->maxHp;
        actor->status = DUNGEON_STATUS_SLEEP;
        actor->sleepTurns = 2;
        actor->toxicCount = 0;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_REST, 0);
        break;
    case EFFECT_PROTECT:
        // Seguido, o Protect pode falhar (metade das vezes).
        if ((actor->volatiles & DUNGEON_VOLATILE_PROTECT_LAST) && dungeon->rollMode == DUNGEON_ROLLS_RANDOM && (Random() & 1))
        {
            actor->volatiles &= ~DUNGEON_VOLATILE_PROTECT_LAST;
            Info(dungeon, actorId, actorId, DUNGEON_INFO_FAILED, 0);
            break;
        }
        actor->volatiles |= DUNGEON_VOLATILE_PROTECT | DUNGEON_VOLATILE_PROTECT_LAST;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_PROTECTING, 0);
        return;
    case EFFECT_LEECH_SEED:
        if ((target->volatiles & DUNGEON_VOLATILE_SEEDED) || HasType(target, TYPE_GRASS))
            break;
        target->volatiles |= DUNGEON_VOLATILE_SEEDED;
        target->seederId = actorId;
        Info(dungeon, actorId, targetId, DUNGEON_INFO_SEEDED, 0);
        break;
    case EFFECT_REFLECT:
        if (sReflectTurns[team])
            break;
        sReflectTurns[team] = 10;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_REFLECT, 0);
        break;
    case EFFECT_LIGHT_SCREEN:
        if (sLightScreenTurns[team])
            break;
        sLightScreenTurns[team] = 10;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_LIGHT_SCREEN, 0);
        break;
    case EFFECT_WEATHER:
        SetWeather(dungeon, actorId, MoveWeatherToDungeon(move));
        return;
    case EFFECT_FOCUS_ENERGY:
        if (actor->volatiles & DUNGEON_VOLATILE_FOCUS)
            break;
        actor->volatiles |= DUNGEON_VOLATILE_FOCUS;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_FOCUS, 0);
        break;
    case EFFECT_HAZE:
    {
        u32 i;
        for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
            memset(dungeon->actors[i].stages, 0, sizeof(dungeon->actors[i].stages));
        Info(dungeon, actorId, actorId, DUNGEON_INFO_HAZE, 0);
        break;
    }
    case EFFECT_ROAR:
        BlowAway(dungeon, actorId, targetId);
        return;
    default:
        break;
    }
    if (dungeon->eventCount == eventsBefore)
        AddEvent(dungeon, DUNGEON_EVENT_NO_EFFECT, actorId, targetId, 0, move);
}

// Efeitos extras de golpes que causam dano: drenar HP, status e atributos com chance.
static void DoSecondaryEffects(struct Dungeon *dungeon, u8 actorId, u8 targetId, u16 move, u32 damage)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u32 i, count = GetMoveAdditionalEffectCount(move);

    for (i = 0; i < count; i++)
    {
        const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
        u8 affected = effect->self ? actorId : targetId;

        switch (effect->moveEffect)
        {
        case MOVE_EFFECT_ABSORB:
        {
            u32 heal = damage * effect->argument.absorbPercentage / 100;
            if (heal == 0)
                heal = 1;
            if (actor->hp + heal > actor->maxHp)
                heal = actor->maxHp - actor->hp;
            if (heal > 0)
            {
                actor->hp += heal;
                AddEvent(dungeon, DUNGEON_EVENT_HEALED, actorId, actorId, heal, move);
            }
            break;
        }
        case MOVE_EFFECT_SLEEP:
        case MOVE_EFFECT_POISON:
        case MOVE_EFFECT_TOXIC:
        case MOVE_EFFECT_BURN:
        case MOVE_EFFECT_PARALYSIS:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
                TryApplyStatus(dungeon, actorId, affected, MoveEffectToStatus(effect->moveEffect));
            break;
        case MOVE_EFFECT_STAT_MINUS:
        case MOVE_EFFECT_STAT_PLUS:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
                ApplyStatChanges(dungeon, actorId, affected, effect, effect->moveEffect == MOVE_EFFECT_STAT_MINUS);
            break;
        case MOVE_EFFECT_FREEZE:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
                TryApplyStatus(dungeon, actorId, affected, DUNGEON_STATUS_FREEZE);
            break;
        case MOVE_EFFECT_CONFUSION:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
                TryConfuse(dungeon, actorId, affected);
            break;
        case MOVE_EFFECT_FLINCH:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
                dungeon->actors[affected].volatiles |= DUNGEON_VOLATILE_FLINCH;
            break;
        case MOVE_EFFECT_RANDOM_FROM_LIST:
            if (dungeon->actors[affected].active && RollEffect(dungeon, effect->chance))
            {
                static const u8 triStatus[] = { DUNGEON_STATUS_BURN, DUNGEON_STATUS_PARALYSIS, DUNGEON_STATUS_FREEZE };
                TryApplyStatus(dungeon, actorId, affected, triStatus[Random() % 3]);
            }
            break;
        default:
            break;
        }
    }
}

// Aplica o golpe já escolhido (PP já descontado) em um alvo: acerto, dano,
// efeitos e desmaio.
static void ApplyMoveToTarget(struct Dungeon *dungeon, u8 actorId, u16 move, u8 targetId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    struct DungeonActor *target;
    struct DungeonEvent *event;
    u32 damage;
    bool32 critical = FALSE;

    u32 hits = 1, hit, total = 0;
    enum BattleMoveEffects moveEffect = GetMoveEffect(move);

    target = &dungeon->actors[targetId];

    if ((target->volatiles & DUNGEON_VOLATILE_PROTECT) && GetTeam(target) != GetTeam(actor))
    {
        Info(dungeon, actorId, targetId, DUNGEON_INFO_PROTECTED, 0);
        return;
    }

    if (!RollHit(dungeon, Dungeon_CalcHitChance(actor, target, move)))
    {
        AddEvent(dungeon, DUNGEON_EVENT_MOVE_MISSED, actorId, targetId, 0, move);
        return;
    }

    if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
    {
        event = AddEvent(dungeon, DUNGEON_EVENT_ATTACK, actorId, targetId, 0, move);
        if (event != NULL)
            event->flags |= DUNGEON_EVENT_FLAG_STATUS_MOVE;
        DoStatusMove(dungeon, actorId, targetId, move);
        return;
    }

    // Dream Eater só funciona em quem está dormindo.
    if (moveEffect == EFFECT_DREAM_EATER && target->status != DUNGEON_STATUS_SLEEP)
    {
        AddEvent(dungeon, DUNGEON_EVENT_NO_EFFECT, actorId, targetId, 0, move);
        return;
    }

    if (GetMoveStrikeCount(move) > 1)
        hits = GetMoveStrikeCount(move);
    else if (IsMultiHitMove(move))
    {
        u32 r = (dungeon->rollMode != DUNGEON_ROLLS_RANDOM) ? 0 : Random() % 100;
        hits = (r < 35) ? 2 : (r < 70) ? 3 : (r < 85) ? 4 : 5;
    }

    for (hit = 0; hit < hits && target->hp > 0; hit++)
    {
        bool32 immune = (Dungeon_GetEffectiveness(target, move) == DUNGEON_EFFECT_IMMUNE);
        critical = FALSE;
        switch (moveEffect)
        {
        case EFFECT_FIXED_HP_DAMAGE:
            damage = immune ? 0 : GetMoveFixedHPDamage(move);
            break;
        case EFFECT_LEVEL_DAMAGE:
            damage = immune ? 0 : actor->level;
            break;
        case EFFECT_PSYWAVE:
            damage = immune ? 0 : actor->level * (50 + ((dungeon->rollMode != DUNGEON_ROLLS_RANDOM) ? 50 : Random() % 101)) / 100;
            break;
        case EFFECT_FIXED_PERCENT_DAMAGE:
            damage = immune ? 0 : max(1, target->hp * GetMoveDamagePercentage(move) / 100);
            break;
        case EFFECT_OHKO:
            if (immune || actor->level < target->level)
            {
                Info(dungeon, actorId, targetId, DUNGEON_INFO_FAILED, 0);
                return;
            }
            damage = target->hp;
            break;
        default:
            damage = Dungeon_CalcDamage(actor, target, move);
            if (damage > 0)
            {
                critical = RollCritical(dungeon)
                        || ((actor->volatiles & DUNGEON_VOLATILE_FOCUS) && dungeon->rollMode == DUNGEON_ROLLS_RANDOM && (Random() % 4) == 0);
                if (critical)
                    damage = damage * 3 / 2;
                damage = damage * RollDamagePercent(dungeon) / 100;
                if (damage == 0)
                    damage = 1;
            }
            break;
        }
        if (damage >= target->hp)
            target->hp = 0;
        else
            target->hp -= damage;
        total += damage;
        if (damage == 0)
            break;
    }

    event = AddEvent(dungeon, DUNGEON_EVENT_ATTACK, actorId, targetId, total, move);
    if (event != NULL)
    {
        event->effectiveness = Dungeon_GetEffectiveness(target, move);
        if (critical)
            event->flags |= DUNGEON_EVENT_FLAG_CRITICAL;
    }
    if (hits > 1 && total > 0)
        Info(dungeon, actorId, targetId, DUNGEON_INFO_HIT_TIMES, hit);
    if (moveEffect == EFFECT_OHKO && total > 0)
        Info(dungeon, actorId, targetId, DUNGEON_INFO_OHKO, 0);

    // Fogo descongela quem leva o golpe.
    if (total > 0 && target->status == DUNGEON_STATUS_FREEZE && GetMoveType(move) == TYPE_FIRE)
    {
        target->status = DUNGEON_STATUS_NONE;
        Info(dungeon, targetId, targetId, DUNGEON_INFO_THAWED, 0);
    }

    if (total > 0)
        DoSecondaryEffects(dungeon, actorId, targetId, move, total);
    if (target->hp == 0 && target->active)
        Faint(dungeon, targetId, actorId);

    // Dano de volta (Take Down, Double-Edge) e Struggle.
    if (total > 0 && actor->active)
    {
        if (moveEffect == EFFECT_RECOIL)
            LoseHp(dungeon, actorId, total * GetMoveRecoil(move) / 100, DUNGEON_INFO_RECOIL, targetId);
        else if (move == MOVE_STRUGGLE)
            LoseHp(dungeon, actorId, actor->maxHp / 4, DUNGEON_INFO_RECOIL, targetId);
    }
}

static void DoAttack(struct Dungeon *dungeon, u8 actorId, u8 dir, u8 moveSlot)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 slot = moveSlot % DUNGEON_MAX_MOVES;
    u16 move = actor->moves[slot];
    u8 targetId = DUNGEON_MAX_ACTORS;
    struct DungeonEvent *event;

    actor->facing = dir;

    // Sem PP no golpe escolhido: usa Struggle, como nas batalhas.
    if (move == MOVE_NONE || actor->pp[slot] == 0)
        move = MOVE_STRUGGLE;
    else
        actor->pp[slot]--;

    if (IsSelfStatMove(move))
    {
        event = AddEvent(dungeon, DUNGEON_EVENT_ATTACK, actorId, actorId, 0, move);
        if (event != NULL)
            event->flags |= DUNGEON_EVENT_FLAG_STATUS_MOVE;
        DoStatusMove(dungeon, actorId, actorId, move);
        return;
    }

    if (Dungeon_CanStep(dungeon, actor->x, actor->y, dir))
        targetId = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));

    // Golpes só acertam o time adversário: o jogador não machuca o parceiro.
    if (targetId == DUNGEON_MAX_ACTORS || GetTeam(&dungeon->actors[targetId]) == GetTeam(actor))
    {
        AddEvent(dungeon, DUNGEON_EVENT_MISSED, actorId, actorId, 0, move);
        return;
    }
    ApplyMoveToTarget(dungeon, actorId, move, targetId);
}

// Sono e paralisia podem impedir a ação. Devolve TRUE se o ator pode agir.
static bool32 CanAct(struct Dungeon *dungeon, u8 actorId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];

    // O Protect dura até a próxima ação de quem usou.
    actor->volatiles &= ~DUNGEON_VOLATILE_PROTECT;

    if (actor->volatiles & DUNGEON_VOLATILE_FLINCH)
    {
        actor->volatiles &= ~DUNGEON_VOLATILE_FLINCH;
        Info(dungeon, actorId, actorId, DUNGEON_INFO_FLINCHED, 0);
        return FALSE;
    }
    if (actor->status == DUNGEON_STATUS_FREEZE)
    {
        if (dungeon->rollMode == DUNGEON_ROLLS_RANDOM && (Random() % 5) == 0)
        {
            actor->status = DUNGEON_STATUS_NONE;
            Info(dungeon, actorId, actorId, DUNGEON_INFO_THAWED, 0);
        }
        else
        {
            Info(dungeon, actorId, actorId, DUNGEON_INFO_FROZEN, 0);
            return FALSE;
        }
    }

    // Dorme por sleepTurns turnos; no turno seguinte acorda e já age.
    if (actor->status == DUNGEON_STATUS_SLEEP)
    {
        if (actor->sleepTurns == 0)
        {
            actor->status = DUNGEON_STATUS_NONE;
            AddEvent(dungeon, DUNGEON_EVENT_WOKE_UP, actorId, actorId, 0, 0);
            return TRUE;
        }
        actor->sleepTurns--;
        AddEvent(dungeon, DUNGEON_EVENT_ASLEEP, actorId, actorId, 0, 0);
        return FALSE;
    }
    if (actor->status == DUNGEON_STATUS_PARALYSIS && RollFullParalysis(dungeon))
    {
        AddEvent(dungeon, DUNGEON_EVENT_PARALYZED, actorId, actorId, 0, 0);
        return FALSE;
    }
    // Confusão: 1 em 3 de se machucar com um golpe de força 40.
    if (actor->confuseTurns > 0)
    {
        actor->confuseTurns--;
        if (actor->confuseTurns == 0)
        {
            Info(dungeon, actorId, actorId, DUNGEON_INFO_SNAPPED_OUT, 0);
            return TRUE;
        }
        Info(dungeon, actorId, actorId, DUNGEON_INFO_IS_CONFUSED, 0);
        if (dungeon->rollMode == DUNGEON_ROLLS_RANDOM && (Random() % 3) == 0)
        {
            u32 attack = ApplyStage(actor->attack, actor->stages[DUNGEON_STAT_ATK]);
            u32 defense = ApplyStage(actor->defense, actor->stages[DUNGEON_STAT_DEF]);
            u32 damage = ((2 * actor->level) / 5 + 2) * 40 * attack / (defense ? defense : 1) / 50 + 2;
            LoseHp(dungeon, actorId, damage, DUNGEON_INFO_HURT_CONFUSED, DUNGEON_MAX_ACTORS);
            return FALSE;
        }
    }
    return TRUE;
}

// Veneno e queimadura tiram 1/8 do HP máximo no fim de cada turno.
// `team`: 0 = lado do jogador, 1 = inimigos, 2 = todos.
static void DoEndOfTurnStatusForTeam(struct Dungeon *dungeon, u8 team)
{
    u32 i;

    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        struct DungeonActor *actor = &dungeon->actors[i];
        u32 damage;

        if (!actor->active || (team != 2 && GetTeam(actor) != team))
            continue;
        // Leech Seed: tira 1/8 e cura quem plantou.
        if (actor->volatiles & DUNGEON_VOLATILE_SEEDED)
        {
            u32 drain = max(1, actor->maxHp / 8);
            u8 seeder = actor->seederId;
            if (drain > actor->hp)
                drain = actor->hp;
            LoseHp(dungeon, i, drain, DUNGEON_INFO_SEED_DRAIN, seeder);
            if (seeder < DUNGEON_MAX_ACTORS && dungeon->actors[seeder].active
             && dungeon->actors[seeder].hp < dungeon->actors[seeder].maxHp)
            {
                u32 heal = min(drain, (u32)(dungeon->actors[seeder].maxHp - dungeon->actors[seeder].hp));
                dungeon->actors[seeder].hp += heal;
                AddEvent(dungeon, DUNGEON_EVENT_HEALED, seeder, seeder, heal, MOVE_LEECH_SEED);
            }
            if (!actor->active)
                continue;
        }
        // Tempestade de areia e granizo machucam quem não é imune.
        if ((sWeather == DUNGEON_WEATHER_SAND && !HasType(actor, TYPE_ROCK) && !HasType(actor, TYPE_GROUND) && !HasType(actor, TYPE_STEEL))
         || (sWeather == DUNGEON_WEATHER_HAIL && !HasType(actor, TYPE_ICE)))
        {
            LoseHp(dungeon, i, actor->maxHp / 16, DUNGEON_INFO_WEATHER_DAMAGE, DUNGEON_MAX_ACTORS);
            if (!actor->active)
                continue;
        }
        if (actor->status == DUNGEON_STATUS_POISON && actor->toxicCount > 0)
        {
            LoseHp(dungeon, i, actor->maxHp * actor->toxicCount / 16, DUNGEON_INFO_TOXIC_DAMAGE, DUNGEON_MAX_ACTORS);
            if (actor->toxicCount < 15)
                actor->toxicCount++;
            continue;
        }
        if (actor->status != DUNGEON_STATUS_POISON && actor->status != DUNGEON_STATUS_BURN)
            continue;
        damage = actor->maxHp / 8;
        if (damage == 0)
            damage = 1;
        if (damage >= actor->hp)
            actor->hp = 0;
        else
            actor->hp -= damage;
        AddEvent(dungeon, DUNGEON_EVENT_STATUS_DAMAGE, i, i, damage, actor->status);
        if (actor->hp == 0)
            Faint(dungeon, i, DUNGEON_MAX_ACTORS);
    }
}

static void DoEndOfTurnStatus(struct Dungeon *dungeon)
{
    DoEndOfTurnStatusForTeam(dungeon, 2);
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

// Escolhe o golpe com mais dano (com PP). Sem golpe de dano útil, tenta um de status
// que faça algo; sem PP em nada, fica no espaço 0 (vira Struggle).
static u8 ChooseBestMove(const struct Dungeon *dungeon, u8 actorId, u8 targetId)
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    const struct DungeonActor *target = &dungeon->actors[targetId];
    u32 i, best = DUNGEON_MAX_MOVES, bestDamage = 0;

    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        u32 damage;
        if (actor->moves[i] == MOVE_NONE || actor->pp[i] == 0)
            continue;
        damage = Dungeon_CalcDamage(actor, target, actor->moves[i]);
        if (damage > bestDamage)
        {
            bestDamage = damage;
            best = i;
        }
    }
    if (best < DUNGEON_MAX_MOVES)
        return best;

    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        u16 move = actor->moves[i];
        if (move == MOVE_NONE || actor->pp[i] == 0 || GetMoveCategory(move) != DAMAGE_CATEGORY_STATUS)
            continue;
        if (GetMoveEffect(move) == EFFECT_NON_VOLATILE_STATUS && target->status != DUNGEON_STATUS_NONE)
            continue;
        return i;
    }
    for (i = 0; i < DUNGEON_MAX_MOVES; i++)
    {
        if (actor->moves[i] != MOVE_NONE && actor->pp[i] > 0)
            return i;
    }
    return 0;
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

    switch (CanAct(dungeon, playerId) ? playerAction->type : DUNGEON_ACTION_WAIT)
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
        if (i != playerId && dungeon->actors[i].active && dungeon->actors[i].side == DUNGEON_SIDE_ALLY
         && CanAct(dungeon, i))
            RunAllyAI(dungeon, i);
    }
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (dungeon->actors[i].active && dungeon->actors[i].side == DUNGEON_SIDE_ENEMY)
        {
            if (CanAct(dungeon, i))
                RunEnemyAI(dungeon, i);
            if (!player->active)
                return DUNGEON_OUTCOME_DEFEATED;
        }
    }
    DoEndOfTurnStatus(dungeon);
    if (!player->active)
        return DUNGEON_OUTCOME_DEFEATED;
    return DUNGEON_OUTCOME_CONTINUE;
}

// ---------------------------------------------------------------------------
// Batalha tática

void Dungeon_GetMoveRange(u16 move, struct DungeonMoveRange *range)
{
    enum MoveTarget target;

    range->kind = DUNGEON_RANGE_LINE;
    range->distance = 1;
    if (move == MOVE_NONE || move == MOVE_STRUGGLE)
        return;

    target = GetMoveTarget(move);
    switch (target)
    {
    case TARGET_USER:
    case TARGET_ALLY:
    case TARGET_USER_AND_ALLY:
    case TARGET_USER_OR_ALLY:
    case TARGET_FIELD:
    case TARGET_OPPONENTS_FIELD:
        range->kind = DUNGEON_RANGE_SELF;
        range->distance = 0;
        return;
    case TARGET_BOTH:
    case TARGET_FOES_AND_ALLY:
    case TARGET_ALL_BATTLERS:
        range->kind = DUNGEON_RANGE_AREA;
        range->distance = 1;
        return;
    default:
        break;
    }
    if (IsSelfStatMove(move))
    {
        range->kind = DUNGEON_RANGE_SELF;
        range->distance = 0;
    }
    else if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
        range->distance = 2;
    else if (MoveMakesContact(move))
        range->distance = 1;
    else if (GetMoveCategory(move) == DAMAGE_CATEGORY_SPECIAL)
        range->distance = 3;
    else
        range->distance = 2;
}

u8 Dungeon_GetMoveDistance(const struct DungeonActor *actor)
{
    u32 baseSpeed = gSpeciesInfo[SanitizeSpeciesId(actor->species)].baseSpeed;
    s32 distance;

    // O alcance cresce com o nível...
    if (actor->level < 15)
        distance = 1;
    else if (actor->level < 35)
        distance = 2;
    else if (actor->level < 60)
        distance = 3;
    else if (actor->level < 85)
        distance = 4;
    else
        distance = 5;
    // ...e a Velocidade base da espécie dá um bônus.
    if (baseSpeed >= 100)
        distance += 2;
    else if (baseSpeed >= 60)
        distance += 1;

    if (actor->status == DUNGEON_STATUS_PARALYSIS)
        distance--;
    distance += actor->stages[DUNGEON_STAT_SPEED] / 2;
    if (distance < 1)
        distance = 1;
    if (distance > 7)
        distance = 7;
    return distance;
}

EWRAM_DATA static u8 sReachDir[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH] = {0}; // direção usada para chegar
EWRAM_DATA static u8 sReachTmp[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH] = {0};

void Dungeon_ComputeReach(const struct Dungeon *dungeon, u8 actorId, u8 dist[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH])
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 maxDist = Dungeon_GetMoveDistance(actor);
    u32 head = 0, tail = 0;

    memset(dist, DUNGEON_UNREACHABLE, DUNGEON_MAX_HEIGHT * DUNGEON_MAX_WIDTH);
    dist[actor->y][actor->x] = 0;
    sPathQueue[tail++] = (actor->y << 8) | actor->x;
    while (head < tail)
    {
        u16 cell = sPathQueue[head++];
        s8 cx = cell & 0xFF, cy = cell >> 8;
        u32 dir;

        if (dist[cy][cx] >= maxDist)
            continue;
        for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
        {
            s8 nx = cx + Dungeon_DirX(dir);
            s8 ny = cy + Dungeon_DirY(dir);
            u8 other;
            if (!Dungeon_CanStep(dungeon, cx, cy, dir) || dist[ny][nx] != DUNGEON_UNREACHABLE)
                continue;
            other = Dungeon_GetActorAt(dungeon, nx, ny);
            if (other != DUNGEON_MAX_ACTORS && other != actorId && GetTeam(&dungeon->actors[other]) != GetTeam(actor))
                continue; // inimigo bloqueia
            dist[ny][nx] = dist[cy][cx] + 1;
            sReachDir[ny][nx] = dir;
            sPathQueue[tail++] = (ny << 8) | nx;
        }
    }
}

u8 Dungeon_GetPathTo(const struct Dungeon *dungeon, u8 actorId, s8 tx, s8 ty, u8 *dirs, u8 maxSteps)
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 steps;
    s8 x = tx, y = ty;
    s32 i;

    if (tx < 0 || ty < 0 || tx >= DUNGEON_MAX_WIDTH || ty >= DUNGEON_MAX_HEIGHT)
        return DUNGEON_UNREACHABLE;
    Dungeon_ComputeReach(dungeon, actorId, sReachTmp);
    steps = sReachTmp[ty][tx];
    if (steps == DUNGEON_UNREACHABLE || steps > maxSteps)
        return DUNGEON_UNREACHABLE;
    for (i = steps - 1; i >= 0; i--)
    {
        u8 dir = sReachDir[y][x];
        dirs[i] = dir;
        x -= Dungeon_DirX(dir);
        y -= Dungeon_DirY(dir);
    }
    (void)actor;
    return steps;
}

// Primeiro Pokémon (que não seja quem ataca) em linha a partir de (x, y), até
// `distance` casas; a parede corta. Devolve DUNGEON_MAX_ACTORS se não houver.
static u8 FirstActorInLine(const struct Dungeon *dungeon, u8 attackerId, s8 x, s8 y, u8 dir, u8 distance)
{
    u32 k;
    for (k = 0; k < distance; k++)
    {
        u8 other;
        if (!Dungeon_CanStep(dungeon, x, y, dir))
            return DUNGEON_MAX_ACTORS;
        x += Dungeon_DirX(dir);
        y += Dungeon_DirY(dir);
        other = Dungeon_GetActorAt(dungeon, x, y);
        if (other != DUNGEON_MAX_ACTORS && other != attackerId)
            return other;
    }
    return DUNGEON_MAX_ACTORS;
}

bool32 Dungeon_CanTarget(const struct Dungeon *dungeon, u8 attackerId, s8 fromX, s8 fromY, u16 move, u8 targetId, u8 *dir)
{
    struct DungeonMoveRange range;
    const struct DungeonActor *target;
    u32 d;

    if (targetId >= DUNGEON_MAX_ACTORS || targetId == attackerId || !dungeon->actors[targetId].active)
        return FALSE;
    target = &dungeon->actors[targetId];
    Dungeon_GetMoveRange(move, &range);
    if (range.kind == DUNGEON_RANGE_SELF)
        return FALSE;
    for (d = 0; d < DUNGEON_DIR_COUNT; d++)
    {
        if (range.kind == DUNGEON_RANGE_AREA)
        {
            if (fromX + Dungeon_DirX(d) == target->x && fromY + Dungeon_DirY(d) == target->y
             && Dungeon_CanStep(dungeon, fromX, fromY, d))
            {
                if (dir != NULL)
                    *dir = d;
                return TRUE;
            }
        }
        else if (FirstActorInLine(dungeon, attackerId, fromX, fromY, d, range.distance) == targetId)
        {
            if (dir != NULL)
                *dir = d;
            return TRUE;
        }
    }
    return FALSE;
}

bool32 Dungeon_MoveCoversCell(const struct Dungeon *dungeon, u8 attackerId, u16 move, s8 x, s8 y)
{
    const struct DungeonActor *attacker = &dungeon->actors[attackerId];
    struct DungeonMoveRange range;
    u32 d, k;

    Dungeon_GetMoveRange(move, &range);
    if (range.kind == DUNGEON_RANGE_SELF)
        return x == attacker->x && y == attacker->y;
    for (d = 0; d < DUNGEON_DIR_COUNT; d++)
    {
        s8 cx = attacker->x, cy = attacker->y;
        for (k = 0; k < range.distance; k++)
        {
            u8 other;
            if (!Dungeon_CanStep(dungeon, cx, cy, d))
                break;
            cx += Dungeon_DirX(d);
            cy += Dungeon_DirY(d);
            if (cx == x && cy == y)
                return TRUE;
            other = Dungeon_GetActorAt(dungeon, cx, cy);
            if (other != DUNGEON_MAX_ACTORS && other != attackerId)
                break;
        }
    }
    return FALSE;
}

void Dungeon_ClearEvents(struct Dungeon *dungeon)
{
    dungeon->eventCount = 0;
}

bool32 Dungeon_TacticsBeginUnit(struct Dungeon *dungeon, u8 actorId)
{
    if (actorId >= DUNGEON_MAX_ACTORS || !dungeon->actors[actorId].active)
        return FALSE;
    return CanAct(dungeon, actorId);
}

void Dungeon_TacticsMoveActor(struct Dungeon *dungeon, u8 actorId, s8 x, s8 y, u8 facing)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    if (actor->x != x || actor->y != y)
        AddEvent(dungeon, DUNGEON_EVENT_MOVED, actorId, actorId, 0, 0);
    actor->x = x;
    actor->y = y;
    actor->facing = facing;
}

static u8 DirectionToward(s8 fromX, s8 fromY, s8 toX, s8 toY)
{
    s32 dx = (toX > fromX) - (toX < fromX);
    s32 dy = (toY > fromY) - (toY < fromY);
    u32 d;
    for (d = 0; d < DUNGEON_DIR_COUNT; d++)
    {
        if (Dungeon_DirX(d) == dx && Dungeon_DirY(d) == dy)
            return d;
    }
    return DUNGEON_DIR_SOUTH;
}

void Dungeon_TacticsAttack(struct Dungeon *dungeon, u8 actorId, u8 moveSlot, u8 targetId)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 slot = moveSlot % DUNGEON_MAX_MOVES;
    u16 move = actor->moves[slot];
    struct DungeonMoveRange range;
    struct DungeonEvent *event;
    u8 dir;

    if (move == MOVE_NONE || actor->pp[slot] == 0)
        move = MOVE_STRUGGLE;
    else
        actor->pp[slot]--;

    Dungeon_GetMoveRange(move, &range);
    if (range.kind == DUNGEON_RANGE_SELF || IsSelfStatMove(move))
    {
        event = AddEvent(dungeon, DUNGEON_EVENT_ATTACK, actorId, actorId, 0, move);
        if (event != NULL)
            event->flags |= DUNGEON_EVENT_FLAG_STATUS_MOVE;
        DoStatusMove(dungeon, actorId, actorId, move);
        return;
    }

    if (range.kind == DUNGEON_RANGE_AREA)
    {
        u8 targets[DUNGEON_DIR_COUNT];
        u32 count = 0, i;
        for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
        {
            u8 other;
            if (!Dungeon_CanStep(dungeon, actor->x, actor->y, dir))
                continue;
            other = Dungeon_GetActorAt(dungeon, actor->x + Dungeon_DirX(dir), actor->y + Dungeon_DirY(dir));
            if (other != DUNGEON_MAX_ACTORS && GetTeam(&dungeon->actors[other]) != GetTeam(actor))
                targets[count++] = other;
        }
        if (targetId < DUNGEON_MAX_ACTORS && dungeon->actors[targetId].active)
            actor->facing = DirectionToward(actor->x, actor->y, dungeon->actors[targetId].x, dungeon->actors[targetId].y);
        if (count == 0)
        {
            AddEvent(dungeon, DUNGEON_EVENT_MISSED, actorId, actorId, 0, move);
            return;
        }
        for (i = 0; i < count; i++)
        {
            if (dungeon->actors[targets[i]].active)
                ApplyMoveToTarget(dungeon, actorId, move, targets[i]);
        }
        return;
    }

    if (!Dungeon_CanTarget(dungeon, actorId, actor->x, actor->y, move, targetId, &dir)
     || GetTeam(&dungeon->actors[targetId]) == GetTeam(actor))
    {
        AddEvent(dungeon, DUNGEON_EVENT_MISSED, actorId, actorId, 0, move);
        return;
    }
    actor->facing = dir;
    ApplyMoveToTarget(dungeon, actorId, move, targetId);
}

void Dungeon_TacticsThrowBall(struct Dungeon *dungeon, u8 actorId, u8 targetId, u16 ballItem)
{
    struct DungeonActor *actor = &dungeon->actors[actorId];
    u8 dir = DUNGEON_DIR_COUNT;
    u32 d;

    if (targetId < DUNGEON_MAX_ACTORS)
    {
        for (d = 0; d < DUNGEON_DIR_COUNT; d++)
        {
            if (actor->x + Dungeon_DirX(d) == dungeon->actors[targetId].x
             && actor->y + Dungeon_DirY(d) == dungeon->actors[targetId].y)
                dir = d;
        }
    }
    if (dir == DUNGEON_DIR_COUNT)
        dir = actor->facing;
    DoThrowBall(dungeon, actorId, dir, ballItem);
}

void Dungeon_TacticsEndPhase(struct Dungeon *dungeon, bool32 enemySide)
{
    u8 team = enemySide ? 1 : 0;
    u8 anyone = DUNGEON_MAX_ACTORS;
    u32 i;

    DoEndOfTurnStatusForTeam(dungeon, team);
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (dungeon->actors[i].active && GetTeam(&dungeon->actors[i]) == team)
        {
            anyone = i;
            break;
        }
    }
    if (anyone == DUNGEON_MAX_ACTORS)
        anyone = 0;
    if ((sReflectTurns[team] && --sReflectTurns[team] == 0) | (sLightScreenTurns[team] && --sLightScreenTurns[team] == 0))
        Info(dungeon, anyone, anyone, DUNGEON_INFO_BARRIER_END, team);
    if (sWeatherTurns && --sWeatherTurns == 0)
    {
        sWeather = DUNGEON_WEATHER_NONE;
        Info(dungeon, anyone, anyone, DUNGEON_INFO_WEATHER_END, 0);
    }
}

static u32 GetEffectiveSpeed(const struct DungeonActor *actor)
{
    u32 speed = ApplyStage(actor->speed, actor->stages[DUNGEON_STAT_SPEED]);
    if (actor->status == DUNGEON_STATUS_PARALYSIS)
        speed /= 4;
    return speed;
}

u32 Dungeon_GetEffectiveSpeed(const struct Dungeon *dungeon, u8 id)
{
    return GetEffectiveSpeed(&dungeon->actors[id]);
}

bool32 Dungeon_EnemyStarts(const struct Dungeon *dungeon)
{
    u32 i, best[2] = {0, 0};
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *actor = &dungeon->actors[i];
        u32 speed;
        if (!actor->active)
            continue;
        speed = GetEffectiveSpeed(actor);
        if (speed > best[GetTeam(actor)])
            best[GetTeam(actor)] = speed;
    }
    return best[1] > best[0];
}

// Nota de um ataque para a IA: dano esperado (com a chance de acerto); derrubar o
// alvo vale muito mais. Golpes de status valem pouco, e nada se não fizerem efeito.
// Inteligência do adversário (0 = fácil, 1 = médio, 2 = difícil). Ver Dungeon_SetAiLevel.
// Guardado como nível + 1, para que o zero (memória limpa) valha como médio.
static u8 sAiLevelPlusOne;
#define sAiLevel (sAiLevelPlusOne ? sAiLevelPlusOne - 1 : 1)

void Dungeon_SetAiLevel(u8 level)
{
    sAiLevelPlusOne = level + 1;
}

static s32 ScoreAttack(const struct DungeonActor *attacker, const struct DungeonActor *target, u16 move)
{
    s32 damage;

    if (sAiLevel == 0)
    {
        // Fácil: qualquer golpe que funcione serve, escolhido no sorteio.
        if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS && GetMoveEffect(move) == EFFECT_NON_VOLATILE_STATUS
         && target->status != DUNGEON_STATUS_NONE)
            return 0;
        return 1 + Random() % 100;
    }

    if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
    {
        switch (GetMoveEffect(move))
        {
        case EFFECT_NON_VOLATILE_STATUS:
            return (target->status != DUNGEON_STATUS_NONE) ? 0 : 3;
        case EFFECT_CONFUSE:
        case EFFECT_SWAGGER:
            return (target->confuseTurns > 0) ? 0 : 3;
        case EFFECT_LEECH_SEED:
            return ((target->volatiles & DUNGEON_VOLATILE_SEEDED) || HasType(target, TYPE_GRASS)) ? 0 : 4;
        case EFFECT_RESTORE_HP:
        case EFFECT_SOFTBOILED:
        case EFFECT_ROOST:
        case EFFECT_MORNING_SUN:
        case EFFECT_SYNTHESIS:
        case EFFECT_MOONLIGHT:
        case EFFECT_REST:
            return (attacker->hp * 2 < attacker->maxHp) ? 150 : 0;
        case EFFECT_PROTECT:
            return 1;
        default:
            return 3;
        }
    }
    damage = Dungeon_CalcDamage(attacker, target, move) * Dungeon_CalcHitChance(attacker, target, move) / 100;
    if (damage <= 0)
        return 0;
    if (sAiLevel >= 2)
    {
        // Difícil: mira em quem vai sofrer mais (proporção do HP que resta) e fecha a conta.
        s32 score = damage * 100 / (target->hp ? target->hp : 1);
        if (damage >= target->hp)
            score += 1000;
        return score + 10;
    }
    if (damage >= target->hp)
        damage += 1000;
    return damage + 10;
}

EWRAM_DATA static u8 sPlanReach[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH] = {0};

void Dungeon_PlanEnemyUnit(const struct Dungeon *dungeon, u8 actorId, struct DungeonTacticsPlan *plan)
{
    const struct DungeonActor *actor = &dungeon->actors[actorId];
    s32 bestScore = 0, bestApproach = 0x7FFF;
    u8 bestApproachDist = DUNGEON_UNREACHABLE, bestMoveDist = DUNGEON_UNREACHABLE;
    s8 approachX = actor->x, approachY = actor->y;
    s32 x, y;
    u32 slot, i;
    bool32 anyPp = FALSE;

    plan->x = actor->x;
    plan->y = actor->y;
    plan->moveSlot = 0;
    plan->targetId = DUNGEON_MAX_ACTORS;

    for (slot = 0; slot < DUNGEON_MAX_MOVES; slot++)
    {
        if (actor->moves[slot] != MOVE_NONE && actor->pp[slot] > 0)
            anyPp = TRUE;
    }

    Dungeon_ComputeReach(dungeon, actorId, sPlanReach);
    for (y = 0; y < dungeon->height; y++)
    {
        for (x = 0; x < dungeon->width; x++)
        {
            u8 steps = sPlanReach[y][x];
            u8 occupant;
            s32 nearest = 0x7FFF;

            if (steps == DUNGEON_UNREACHABLE)
                continue;
            occupant = Dungeon_GetActorAt(dungeon, x, y);
            if (occupant != DUNGEON_MAX_ACTORS && occupant != actorId)
                continue; // não dá para parar em cima de alguém

            for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
            {
                const struct DungeonActor *foe = &dungeon->actors[i];
                s32 d;
                if (!foe->active || GetTeam(foe) == GetTeam(actor))
                    continue;
                d = max(abs(foe->x - x), abs(foe->y - y));
                if (d < nearest)
                    nearest = d;
                for (slot = 0; slot < DUNGEON_MAX_MOVES; slot++)
                {
                    u16 move = actor->moves[slot];
                    s32 score;
                    if (anyPp ? (move == MOVE_NONE || actor->pp[slot] == 0) : slot != 0)
                        continue;
                    if (!anyPp)
                        move = MOVE_STRUGGLE;
                    if (!Dungeon_CanTarget(dungeon, actorId, x, y, move, i, NULL))
                        continue;
                    score = ScoreAttack(actor, foe, move);
                    if (score > bestScore || (score == bestScore && score > 0 && steps < bestMoveDist))
                    {
                        bestScore = score;
                        bestMoveDist = steps;
                        plan->x = x;
                        plan->y = y;
                        plan->moveSlot = slot;
                        plan->targetId = i;
                    }
                }
            }
            if (nearest < bestApproach || (nearest == bestApproach && steps < bestApproachDist))
            {
                bestApproach = nearest;
                bestApproachDist = steps;
                approachX = x;
                approachY = y;
            }
        }
    }
    if (plan->targetId == DUNGEON_MAX_ACTORS)
    {
        plan->x = approachX;
        plan->y = approachY;
    }
}
