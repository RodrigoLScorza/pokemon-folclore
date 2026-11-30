#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "folclore_encounters.h"
#include "folclore_lendas.h"
#include "pokemon.h"
#include "random.h"
#include "constants/pokemon.h"
#include "rtc.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/rtc.h"
#include "constants/vars.h"

// Cada entrada é uma família (a forma inicial) ou um lendário. As formas evoluídas
// entram sozinhas: 1º estágio é comum, 2º é incomum, 3º é raro e lendário mais
// raro ainda. Formas evoluídas só aparecem quando o nível da região chega perto
// do nível em que a espécie evolui.
struct FolcloreBiomeMon
{
    u16 species;
    u8 times;
    u8 minBadges;   // lendários: insígnias mínimas para aparecer
    bool8 legendary;
};

#define FAMILY(sp, t)            { SPECIES_##sp, TIMES_##t, 0, FALSE }
#define LEGEND(sp, t, badges)    { SPECIES_##sp, TIMES_##t, badges, TRUE }

// Litoral: praia, coqueiros e o mato da vila.
static const struct FolcloreBiomeMon sBiomeLitoral[] =
{
    FAMILY(PIDGEY,    LIGHT),
    FAMILY(ZIGZAGOON, ALL),
    FAMILY(WINGULL,   LIGHT),
    FAMILY(SENTRET,   LIGHT),
    FAMILY(WURMPLE,   LIGHT),
    FAMILY(TAILLOW,   LIGHT),
    FAMILY(KRABBY,    ALL),
    FAMILY(PSYDUCK,   LIGHT),
    FAMILY(MARILL,    LIGHT),
    FAMILY(PIKACHU,   DAY),
    FAMILY(SURSKIT,   MORNING),
    FAMILY(EEVEE,     ALL),
    FAMILY(HOOTHOOT,  NIGHT),
    FAMILY(POOCHYENA, NIGHT),
    FAMILY(SPINARAK,  NIGHT),
    FAMILY(ODDISH,    NIGHT),
    FAMILY(ZUBAT,     NIGHT),
    FAMILY(MEOWTH,    EVENING),
    FAMILY(MURKROW,   NIGHT),
    FAMILY(GASTLY,    NIGHT),
    LEGEND(LATIAS,    DAY, 6),
};

// Mata fechada: insetos, plantas e os mais ariscos.
static const struct FolcloreBiomeMon sBiomeMata[] =
{
    FAMILY(CATERPIE,   LIGHT),
    FAMILY(WEEDLE,     LIGHT),
    FAMILY(PIDGEY,     LIGHT),
    FAMILY(ODDISH,     ALL),
    FAMILY(BELLSPROUT, LIGHT),
    FAMILY(PARAS,      ALL),
    FAMILY(SEEDOT,     LIGHT),
    FAMILY(SHROOMISH,  ALL),
    FAMILY(AIPOM,      DAY),
    FAMILY(EKANS,      ALL),
    FAMILY(PIKACHU,    LIGHT),
    FAMILY(HERACROSS,  MORNING),
    FAMILY(PINSIR,     DAY),
    FAMILY(VENONAT,    NIGHT),
    FAMILY(HOOTHOOT,   NIGHT),
    FAMILY(SPINARAK,   NIGHT),
    FAMILY(ZUBAT,      NIGHT),
    FAMILY(MISDREAVUS, NIGHT),
    LEGEND(RAIKOU,     NIGHT, 6),
};

// Campo: gramados abertos entre as cidades (Rota 1).
static const struct FolcloreBiomeMon sBiomeCampo[] =
{
    FAMILY(PIDGEY,    LIGHT),
    FAMILY(RATTATA,   ALL),
    FAMILY(SENTRET,   LIGHT),
    FAMILY(ZIGZAGOON, ALL),
    FAMILY(STARLY,    LIGHT),
    FAMILY(BIDOOF,    ALL),
    FAMILY(LILLIPUP,  DAY),
    FAMILY(NIDORAN_F, LIGHT),
    FAMILY(NIDORAN_M, LIGHT),
    FAMILY(SPEAROW,   DAY),
    FAMILY(CATERPIE,  MORNING),
    FAMILY(WEEDLE,    MORNING),
    FAMILY(LEDYBA,    MORNING),
    FAMILY(MAREEP,    DAY),
    FAMILY(FLETCHLING, EVENING),
    FAMILY(POOCHYENA, NIGHT),
    FAMILY(HOOTHOOT,  NIGHT),
    FAMILY(KRICKETOT, NIGHT),
    FAMILY(SPINARAK,  NIGHT),
};

// Cerrado: chão seco, árvores tortas e muito inseto (Rota 6).
static const struct FolcloreBiomeMon sBiomeCerrado[] =
{
    FAMILY(SANDSHREW, DAY),
    FAMILY(TRAPINCH,  DAY),
    FAMILY(CACNEA,    LIGHT),
    FAMILY(PHANPY,    LIGHT),
    FAMILY(EKANS,     ALL),
    FAMILY(DODUO,     DAY),
    FAMILY(DIGLETT,   ALL),
    FAMILY(DRILBUR,   ALL),
    FAMILY(YANMA,     DAY),
    FAMILY(SEEDOT,    MORNING),
    FAMILY(WURMPLE,   MORNING),
    FAMILY(PARAS,     EVENING),
    FAMILY(VENONAT,   NIGHT),
    FAMILY(ZUBAT,     NIGHT),
    FAMILY(SPINARAK,  NIGHT),
};

// Caverna: pedras, morcegos e o que vive no escuro.
static const struct FolcloreBiomeMon sBiomeCaverna[] =
{
    FAMILY(ZUBAT,      ALL),
    FAMILY(GEODUDE,    ALL),
    FAMILY(ROGGENROLA, ALL),
    FAMILY(WOOBAT,     ALL),
    FAMILY(DIGLETT,    ALL),
    FAMILY(ONIX,       ALL),
    FAMILY(DRILBUR,    ALL),
    FAMILY(NOIBAT,     NIGHT),
    FAMILY(ROLYCOLY,   ALL),
    FAMILY(NOSEPASS,   ALL),
    FAMILY(ARON,       ALL),
    FAMILY(SABLEYE,    NIGHT),
    FAMILY(MAWILE,     DAY),
    FAMILY(DUNSPARCE,  ALL),
    FAMILY(BRONZOR,    ALL),
};

// Serra: subida com vento e trovoada; os elétricos aparecem por aqui.
static const struct FolcloreBiomeMon sBiomeSerra[] =
{
    FAMILY(MAREEP,     LIGHT),
    FAMILY(SHINX,      ALL),
    FAMILY(ELECTRIKE,  ALL),
    FAMILY(PICHU,      DAY),
    FAMILY(ELEKID,     DAY),
    FAMILY(JOLTIK,     NIGHT),
    FAMILY(BLITZLE,    LIGHT),
    FAMILY(SPEAROW,    LIGHT),
    FAMILY(MACHOP,     ALL),
    FAMILY(MANKEY,     LIGHT),
    FAMILY(SKIDDO,     LIGHT),
    FAMILY(PACHIRISU,  DAY),
    FAMILY(YAMPER,     DAY),
    FAMILY(PAWMI,      MORNING),
    FAMILY(MURKROW,    NIGHT),
    FAMILY(GEODUDE,    ALL),
};

// Vale com neblina: o que anda no escuro e na névoa.
static const struct FolcloreBiomeMon sBiomeVale[] =
{
    FAMILY(GASTLY,     NIGHT),
    FAMILY(MISDREAVUS, NIGHT),
    FAMILY(DUSKULL,    NIGHT),
    FAMILY(SHUPPET,    ALL),
    FAMILY(PHANTUMP,   ALL),
    FAMILY(PUMPKABOO,  NIGHT),
    FAMILY(LITWICK,    NIGHT),
    FAMILY(HOOTHOOT,   NIGHT),
    FAMILY(ODDISH,     ALL),
    FAMILY(STUNKY,     ALL),
    FAMILY(NATU,       DAY),
    FAMILY(SWABLU,     LIGHT),
    FAMILY(DRIFLOON,   ALL),
    FAMILY(ZORUA,      NIGHT),
    FAMILY(ZIGZAGOON,  DAY),
    FAMILY(SINISTEA,   ALL),
};

// Canavial: calor, bichos de fazenda e o que gosta de fogo.
static const struct FolcloreBiomeMon sBiomeCanavial[] =
{
    FAMILY(GROWLITHE,  DAY),
    FAMILY(PONYTA,     LIGHT),
    FAMILY(LITLEO,     DAY),
    FAMILY(FLETCHLING, LIGHT),
    FAMILY(SUNKERN,    DAY),
    FAMILY(BELLSPROUT, ALL),
    FAMILY(TAUROS,     DAY),
    FAMILY(MILTANK,    DAY),
    FAMILY(MUDBRAY,    ALL),
    FAMILY(NINCADA,    ALL),
    FAMILY(KRICKETOT,  NIGHT),
    FAMILY(ROCKRUFF,   ALL),
    FAMILY(SIZZLIPEDE, NIGHT),
    FAMILY(SLUGMA,     ALL),
    FAMILY(NUMEL,      ALL),
    FAMILY(RATTATA,    NIGHT),
};

struct FolcloreBiomeInfo
{
    const struct FolcloreBiomeMon *mons;
    u8 count;
    u8 levelBonus; // biomas mais perigosos somam ao nível
};

static const struct FolcloreBiomeInfo sBiomes[BIOME_COUNT] =
{
    [BIOME_LITORAL] = { sBiomeLitoral, ARRAY_COUNT(sBiomeLitoral), 0 },
    [BIOME_MATA]    = { sBiomeMata,    ARRAY_COUNT(sBiomeMata),    1 },
    [BIOME_CAMPO]   = { sBiomeCampo,   ARRAY_COUNT(sBiomeCampo),   0 },
    [BIOME_CERRADO] = { sBiomeCerrado, ARRAY_COUNT(sBiomeCerrado), 1 },
    [BIOME_CAVERNA] = { sBiomeCaverna, ARRAY_COUNT(sBiomeCaverna), 2 },
    [BIOME_SERRA]   = { sBiomeSerra,   ARRAY_COUNT(sBiomeSerra),   2 },
    [BIOME_VALE]    = { sBiomeVale,    ARRAY_COUNT(sBiomeVale),    3 },
    [BIOME_CANAVIAL] = { sBiomeCanavial, ARRAY_COUNT(sBiomeCanavial), 3 },
};

// Peso de cada raridade no sorteio e quanto ela soma ao nível.
static const u8 sRarityWeights[] = { [RARITY_COMMON] = 40, [RARITY_UNCOMMON] = 10, [RARITY_RARE] = 3, [RARITY_LEGENDARY] = 1 };
static const u8 sRarityLevelBonus[] = { [RARITY_COMMON] = 0, [RARITY_UNCOMMON] = 1, [RARITY_RARE] = 2, [RARITY_LEGENDARY] = 0 };

struct FolcloreMapBiome
{
    u16 mapGroupNum; // (grupo << 8) | número
    u8 biome;
    u8 minLevel;     // faixa de nível dos selvagens nesse lugar
    u8 maxLevel;
};

#define MAP_KEY(map) ((MAP_GROUP(map) << 8) | MAP_NUM(map))

static const struct FolcloreMapBiome sMapBiomes[] =
{
    { MAP_KEY(MAP_DEWFORD_TOWN), BIOME_LITORAL, 5, 11 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_1), BIOME_CAMPO, 3, 7 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_2), BIOME_MATA, 8, 12 },
    { MAP_KEY(MAP_FOLCLORE_MATA_FECHADA), BIOME_MATA, 12, 16 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_3), BIOME_LITORAL, 17, 21 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_4), BIOME_LITORAL, 21, 25 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_5), BIOME_CAMPO, 26, 30 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_6), BIOME_CERRADO, 30, 34 },
    { MAP_KEY(MAP_FOLCLORE_GRUTA_SUMIDOURO), BIOME_CAVERNA, 35, 39 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_7), BIOME_SERRA, 39, 43 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_8), BIOME_SERRA, 44, 48 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_9), BIOME_VALE, 48, 52 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_10), BIOME_CAMPO, 53, 57 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_11), BIOME_CANAVIAL, 57, 61 },
    { MAP_KEY(MAP_FOLCLORE_LAGOA_ESCURA), BIOME_VALE, 50, 54 },
    { MAP_KEY(MAP_FOLCLORE_ILHA_GRANDE), BIOME_LITORAL, 90, 96 },
    { MAP_KEY(MAP_FOLCLORE_ILHA_SACI), BIOME_MATA, 94, 100 },
    { MAP_KEY(MAP_FOLCLORE_PLANALTO), BIOME_CAMPO, 92, 100 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_12), BIOME_CERRADO, 62, 66 },
    { MAP_KEY(MAP_FOLCLORE_MONTE_BRASA), BIOME_CANAVIAL, 66, 70 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_13), BIOME_LITORAL, 71, 75 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_14), BIOME_SERRA, 75, 79 },
    { MAP_KEY(MAP_FOLCLORE_CAVERNA_MAPINGUARI), BIOME_CAVERNA, 80, 84 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_15), BIOME_MATA, 84, 88 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_16), BIOME_MATA, 89, 93 },
    { MAP_KEY(MAP_FOLCLORE_SANTUARIO), BIOME_MATA, 93, 97 },
    { MAP_KEY(MAP_FOLCLORE_ROTA_17), BIOME_CAMPO, 95, 100 },
};

static const struct FolcloreMapBiome *GetMapEntry(void)
{
    u16 key = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMapBiomes); i++)
    {
        if (sMapBiomes[i].mapGroupNum == key)
            return &sMapBiomes[i];
    }
    return NULL;
}

u8 Folclore_GetMapBiome(void)
{
    u16 key = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMapBiomes); i++)
    {
        if (sMapBiomes[i].mapGroupNum == key)
            return sMapBiomes[i].biome;
    }
    return BIOME_NONE;
}

static u32 CountBadges(void)
{
    u32 i, count = 0;
    for (i = 0; i < NUM_BADGES; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i))
            count++;
    }
    return count;
}

// Nível 2 no começo; cada insígnia soma 6 e cada marco da história soma 2.
u8 Folclore_GetWildBaseLevel(void)
{
    u32 level = 2 + CountBadges() * 6 + VarGet(VAR_FOLCLORE_PROGRESS) * 2;
    return level > 95 ? 95 : level;
}

static u8 TimeToMask(u8 timeOfDay)
{
    switch (timeOfDay)
    {
    case TIME_MORNING: return TIMES_MORNING;
    case TIME_EVENING: return TIMES_EVENING;
    case TIME_NIGHT:   return TIMES_NIGHT;
    default:           return TIMES_DAY;
    }
}

// Destaque do dia: 3 famílias do grupo escolhidas pelo número do dia.
static bool32 IsHighlightedToday(u8 biome, u32 index, u32 count, u32 day)
{
    u32 seed = day * 2654435761u + biome * 40503u, k;
    for (k = 0; k < 3; k++)
    {
        seed = seed * 1103515245u + 12345u;
        if ((seed >> 16) % count == index)
            return TRUE;
    }
    return FALSE;
}

// Nível em que `target` aparece como evolução (por nível; outras formas = 30).
static u8 GetEvolutionLevel(const struct Evolution *evo)
{
    if (evo->method == EVO_LEVEL && evo->param > 0)
        return evo->param;
    return 30;
}

struct Candidate
{
    u16 species;
    u16 weight;
    u8 rarity;
    u8 minLevel;
};

#define MAX_CANDIDATES 128
EWRAM_DATA static struct Candidate sCandidates[MAX_CANDIDATES] = {0};

static u32 AddCandidate(u32 count, u16 species, u32 weight, u8 rarity, u8 minLevel)
{
    if (count >= MAX_CANDIDATES || species == SPECIES_NONE)
        return count;
    sCandidates[count].species = species;
    sCandidates[count].weight = weight;
    sCandidates[count].rarity = rarity;
    sCandidates[count].minLevel = minLevel;
    return count + 1;
}

// Põe a família inteira na lista: a forma inicial e as evoluções que já cabem no
// nível da região. Evoluções condicionais (região, horário, gênero) ficam de fora.
static u32 AddFamily(u32 count, u16 base, u32 multiplier, u8 maxLevel)
{
    const struct Evolution *evos = GetSpeciesEvolutions(base);
    u32 i, j;
    bool32 evolves = (evos != NULL && evos[0].method != EVOLUTIONS_END);

    count = AddCandidate(count, base, sRarityWeights[evolves ? RARITY_COMMON : RARITY_UNCOMMON] * multiplier,
                         evolves ? RARITY_COMMON : RARITY_UNCOMMON, 0);
    if (!evolves)
        return count;
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
    {
        const struct Evolution *evos2;
        u8 level2 = GetEvolutionLevel(&evos[i]);
        if (evos[i].params != NULL || maxLevel < level2)
            continue;
        count = AddCandidate(count, evos[i].targetSpecies, sRarityWeights[RARITY_UNCOMMON] * multiplier, RARITY_UNCOMMON, level2);
        evos2 = GetSpeciesEvolutions(evos[i].targetSpecies);
        if (evos2 == NULL)
            continue;
        for (j = 0; evos2[j].method != EVOLUTIONS_END; j++)
        {
            u8 level3 = GetEvolutionLevel(&evos2[j]);
            if (evos2[j].params != NULL || maxLevel < level3)
                continue;
            count = AddCandidate(count, evos2[j].targetSpecies, sRarityWeights[RARITY_RARE] * multiplier, RARITY_RARE, level3);
        }
    }
    return count;
}

static EWRAM_DATA u16 sLastWildSpecies = 0;

void Folclore_RollWildMon(u8 biome, u8 timeOfDay, struct FolcloreWildRoll *roll)
{
    const struct FolcloreBiomeInfo *info;
    u8 mask = TimeToMask(timeOfDay);
    u8 regionLevel;
    u32 i, count = 0, total = 0, pick, day, badges = CountBadges();
    s32 level;
    const struct FolcloreMapBiome *entryMap;

    roll->species = SPECIES_NONE;
    roll->level = 1;
    roll->hordeSize = 1;
    roll->rarity = RARITY_COMMON;
    roll->alfa = FALSE;
    if (biome == BIOME_NONE || biome >= BIOME_COUNT)
        return;
    info = &sBiomes[biome];
    entryMap = GetMapEntry();
    if (entryMap != NULL)
        regionLevel = entryMap->minLevel;
    else
        regionLevel = Folclore_GetWildBaseLevel() + info->levelBonus;
    RtcCalcLocalTime();
    day = (u16)gLocalTime.days;

    for (i = 0; i < info->count; i++)
    {
        const struct FolcloreBiomeMon *entry = &info->mons[i];
        u8 maxLv = entryMap != NULL ? entryMap->maxLevel : regionLevel + 4;
        if (!(entry->times & mask))
            continue;
        if (entry->legendary)
        {
            if (badges >= entry->minBadges)
                count = AddCandidate(count, entry->species, sRarityWeights[RARITY_LEGENDARY], RARITY_LEGENDARY, 40);
            continue;
        }
        count = AddFamily(count, entry->species, IsHighlightedToday(biome, i, info->count, day) ? 2 : 1, maxLv);
    }
    {
        // Visitantes: 4 famílias de outros biomas entram no sorteio (mudam a cada encontro).
        u32 v;
        u8 maxLv = entryMap != NULL ? entryMap->maxLevel : regionLevel + 4;
        for (v = 0; v < 4; v++)
        {
            u8 other = 1 + Random() % (BIOME_COUNT - 1);
            const struct FolcloreBiomeInfo *oi = &sBiomes[other];
            const struct FolcloreBiomeMon *e;
            if (other == biome || oi->count == 0)
                continue;
            e = &oi->mons[Random() % oi->count];
            if (e->legendary || !(e->times & mask))
                continue;
            count = AddFamily(count, e->species, 1, maxLv);
        }
    }
    for (i = 0; i < count; i++)
        total += sCandidates[i].weight;
    if (total == 0)
        return;
    {
        // Evita repetir a mesma espécie do último encontro (sorteia de novo até 3 vezes).
        u32 tries;
        for (tries = 0; tries < 4; tries++)
        {
            pick = Random() % total;
            for (i = 0; i < count; i++)
            {
                if (pick < sCandidates[i].weight)
                    break;
                pick -= sCandidates[i].weight;
            }
            if (i >= count)
                i = count - 1;
            if (count < 2 || sCandidates[i].species != sLastWildSpecies)
                break;
        }
        sLastWildSpecies = sCandidates[i].species;
    }

    {
        // Errantes (Raikou, Entei, Latias, Latios) depois da 6ª insígnia.
        u16 errante = Folclore_SortearErrante();
        if (errante != SPECIES_NONE)
        {
            roll->species = errante;
            roll->rarity = RARITY_LEGENDARY;
            level = (entryMap != NULL ? entryMap->maxLevel : regionLevel) + 5;
            roll->level = level > 100 ? 100 : level;
            return;
        }
    }
    roll->species = sCandidates[i].species;
    roll->rarity = sCandidates[i].rarity;
    if (entryMap != NULL)
    {
        // Sorteio na faixa da rota, puxado para baixo (menor de dois sorteios).
        u32 span = entryMap->maxLevel - entryMap->minLevel + 1;
        u32 a = Random() % span, b = Random() % span;
        level = entryMap->minLevel + (a < b ? a : b) + sRarityLevelBonus[roll->rarity];
        if (level > entryMap->maxLevel)
            level = entryMap->maxLevel;
    }
    else
    {
        level = regionLevel + sRarityLevelBonus[roll->rarity] + Random() % 3;
    }
    if (level < sCandidates[i].minLevel)
        level = sCandidates[i].minLevel;
    if (roll->rarity == RARITY_LEGENDARY && level < regionLevel + 10)
        level = regionLevel + 10;
    roll->level = level > 100 ? 100 : (level < 1 ? 1 : level);

    // Alfa: 1 em 50 no mato, de 5 a 10 níveis acima.
    if (roll->rarity != RARITY_LEGENDARY && Random() % 50 == 0)
    {
        level = roll->level + 5 + Random() % 6;
        roll->level = level > 100 ? 100 : level;
        roll->alfa = TRUE;
    }

    // Bando: só da forma inicial (comum). O enorme vai de 4 a 8.
    if (roll->rarity == RARITY_COMMON)
    {
        u32 r = Random() % 1000;
        if (r < FOLCLORE_BIG_HORDE_CHANCE)
            roll->hordeSize = 4 + Random() % (FOLCLORE_MAX_HORDE - 3);
        else if (r < FOLCLORE_BIG_HORDE_CHANCE + FOLCLORE_HORDE_CHANCE)
            roll->hordeSize = 2 + Random() % 2;
    }
}

// Os outros do bando são sorteados um a um no mesmo bioma (podem ser de espécies
// diferentes), sem lendários. Sai um pouco abaixo do nível do primeiro.
void Folclore_CreateHordeExtras(const struct FolcloreWildRoll *roll)
{
    u32 i;
    u8 biome = Folclore_GetMapBiome();
    for (i = 1; i < roll->hordeSize && i < FOLCLORE_MAX_HORDE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A + i / PARTY_SIZE][i % PARTY_SIZE];
        struct FolcloreWildRoll other;
        u32 tries;
        s32 level;

        other.species = roll->species;
        other.rarity = RARITY_COMMON;
        for (tries = 0; tries < 4 && biome < BIOME_COUNT; tries++)
        {
            Folclore_RollWildMon(biome, GetTimeOfDay(), &other);
            if (other.rarity != RARITY_LEGENDARY)
                break;
            other.species = roll->species;
        }
        if (other.rarity == RARITY_LEGENDARY)
            other.species = roll->species;
        level = roll->level - 1 - (s32)(Random() % 3);
        if (level < 2)
            level = 2;
        CreateMonWithIVs(mon, other.species, level, Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
        GiveMonInitialMoveset(mon);
    }
}
