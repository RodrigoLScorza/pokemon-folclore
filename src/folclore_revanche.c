#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "constants/opponents.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/trainers.h"
#include "dungeon.h"
#include "data/folclore_revanche.h"

// Revanche dos treinadores de rota. Dados no espaço livre do save (pokedex.filler):
// [0..63] dia (mod 256) da última vitória do jogador; [64..95] força (4 bits cada).
#define REV_DAY(i)   (gSaveBlock2Ptr->pokedex.filler[i])
#define REV_FORCE_BYTE(i) (gSaveBlock2Ptr->pokedex.filler[64 + (i) / 2])

// XP que o treinador ganhou ao vencer o jogador, em unidades de 1000 (espaço dos
// recordes de batalha por link, que o Folclore não usa).
#define REV_XP(i) (((u8 *)&gSaveBlock1Ptr->linkBattleRecords)[i])
#define XP_UNIT 1000

// Na primeira vez, zera o espaço do XP (os recordes de link vêm preenchidos).
#define REV_XP_MAGIC (gSaveBlock2Ptr->pokedex.filler[100])
static void EnsureXpInit(void)
{
    u32 i;
    if (REV_XP_MAGIC == 0xA5)
        return;
    for (i = 0; i < 64; i++)
        REV_XP(i) = 0;
    REV_XP_MAGIC = 0xA5;
}

STATIC_ASSERT(ARRAY_COUNT(sRevancheTrainers) <= 64, RevancheMuitosTreinadores);

EWRAM_DATA static u8 sForcaNaBatalha = 0;

static s32 IndexOf(u16 trainerId)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRevancheTrainers); i++)
        if (sRevancheTrainers[i] == trainerId)
            return i;
    return -1;
}

static u8 GetForce(u32 i)
{
    return (i & 1) ? (REV_FORCE_BYTE(i) >> 4) : (REV_FORCE_BYTE(i) & 0xF);
}

static void SetForce(u32 i, u8 v)
{
    if (v > 15)
        v = 15;
    if (i & 1)
        REV_FORCE_BYTE(i) = (REV_FORCE_BYTE(i) & 0x0F) | (v << 4);
    else
        REV_FORCE_BYTE(i) = (REV_FORCE_BYTE(i) & 0xF0) | v;
}

static u8 Today(void)
{
    RtcCalcLocalTime();
    return (u8)gLocalTime.days;
}

static u16 EvoluirAte(u16 species, u8 level)
{
    u32 guard;
    for (guard = 0; guard < 3; guard++)
    {
        const struct Evolution *evos = GetSpeciesEvolutions(species);
        u32 i;
        u16 next = SPECIES_NONE;
        if (evos == NULL)
            break;
        for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
        {
            if (evos[i].params != NULL)
                continue;
            if ((evos[i].method == EVO_LEVEL && evos[i].param > 0 && level >= evos[i].param)
             || (evos[i].method == EVO_ITEM && level >= 36))
            {
                next = evos[i].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE)
            break;
        species = next;
    }
    return species;
}

// Divide o XP guardado entre o time e sobe o nível como o dos Pokémon do jogador
// (evolui pelo nível; os IVs ficam como estão).
static void AplicarXp(u32 idx)
{
    u32 i, count = 0, share;
    EnsureXpInit();
    if (REV_XP(idx) == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES) != SPECIES_NONE)
            count++;
    if (count == 0)
        return;
    share = (u32)REV_XP(idx) * XP_UNIT / count;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u16 species = GetMonData(mon, MON_DATA_SPECIES), evolved;
        u32 exp, maxExp;
        u8 level;
        if (species == SPECIES_NONE)
            continue;
        maxExp = gExperienceTables[gSpeciesInfo[species].growthRate][MAX_LEVEL];
        exp = GetMonData(mon, MON_DATA_EXP) + share;
        if (exp > maxExp)
            exp = maxExp;
        SetMonData(mon, MON_DATA_EXP, &exp);
        level = GetLevelFromMonExp(mon);
        evolved = EvoluirAte(species, level);
        if (evolved != species)
        {
            SetMonData(mon, MON_DATA_SPECIES, &evolved);
            maxExp = gExperienceTables[gSpeciesInfo[evolved].growthRate][level];
            SetMonData(mon, MON_DATA_EXP, &maxExp);
        }
        if (level != GetMonData(mon, MON_DATA_LEVEL) || evolved != species)
        {
            CalculateMonStats(mon);
            GiveMonInitialMoveset(mon);
        }
    }
}

// XP que os Pokémon dele ganham por nocautear os do jogador (fórmula clássica de treinador).
static void GuardarXpDaVitoriaDele(u32 idx)
{
    u32 i, total = 0, units;
    EnsureXpInit();
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *a = &gDungeon->actors[i];
        if (a->species == SPECIES_NONE || a->side == DUNGEON_SIDE_ENEMY || a->hp != 0)
            continue;
        total += gSpeciesInfo[a->species].expYield * a->level / 7 * 3 / 2;
    }
    units = (total + XP_UNIT - 1) / XP_UNIT;
    units += REV_XP(idx);
    REV_XP(idx) = units > 255 ? 255 : units;
}

// Libera a revanche de quem o jogador venceu há 2 dias ou mais (chamado ao entrar num mapa).
void Folclore_Revanche_Liberar(void)
{
    u32 i;
    // Pokédex: entregue assim que o jogador tem o primeiro Pokémon.
    if (!FlagGet(FLAG_SYS_POKEDEX_GET) && GetMonData(&gPlayerParty[0], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        FlagSet(FLAG_SYS_POKEDEX_GET);
        EnableNationalPokedex();
    }
    u8 today = Today();
    for (i = 0; i < ARRAY_COUNT(sRevancheTrainers); i++)
    {
        u16 flag = TRAINER_FLAGS_START + sRevancheTrainers[i];
        if (FlagGet(flag) && (u8)(today - REV_DAY(i)) >= 2)
            FlagClear(flag);
    }
}

// Antes da batalha: a cada revanche (ou vitória dele) o time sobe de nível, evolui e melhora os IVs.
void Folclore_Revanche_AntesDaBatalha(void)
{
    s32 idx;
    u32 i, playerMax = 0, force;
    sForcaNaBatalha = 0;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return;
    idx = IndexOf(TRAINER_BATTLE_PARAM.opponentA);
    if (idx < 0)
        return;
    force = GetForce(idx);
    sForcaNaBatalha = force;
    if (force == 0)
    {
        AplicarXp(idx);
        return;
    }
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 lv = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE && lv > playerMax)
            playerMax = lv;
    }
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        u16 species = GetMonData(mon, MON_DATA_SPECIES);
        u16 item = GetMonData(mon, MON_DATA_HELD_ITEM);
        s32 level, floor, iv;
        if (species == SPECIES_NONE)
            continue;
        level = GetMonData(mon, MON_DATA_LEVEL) + force * 4;
        floor = (s32)playerMax - 4 + force;
        if (level < floor)
            level = floor;
        if (level > 100)
            level = 100;
        iv = 10 + force * 3;
        if (iv > MAX_PER_STAT_IVS)
            iv = MAX_PER_STAT_IVS;
        CreateMonWithIVs(mon, EvoluirAte(species, level), level, Random32(), OTID_STRUCT_RANDOM_NO_SHINY, iv);
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    }
    AplicarXp(idx);
}

// Dinheiro: +50% por nível de força, até 5x.
u32 Folclore_Revanche_Dinheiro(u32 money)
{
    u32 mult = 2 + sForcaNaBatalha;
    if (mult > 10)
        mult = 10;
    return money * mult / 2;
}

// Fim da batalha: vitória do jogador marca o dia; vitória dele também o deixa mais forte.
void Folclore_Revanche_Fim(u8 outcome)
{
    s32 idx;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return;
    idx = IndexOf(TRAINER_BATTLE_PARAM.opponentA);
    if (idx < 0)
        return;
    if (outcome == B_OUTCOME_WON)
    {
        REV_DAY(idx) = Today();
        SetForce(idx, GetForce(idx) + 1);
    }
    else if (outcome == B_OUTCOME_LOST)
    {
        GuardarXpDaVitoriaDele(idx);
    }
}
