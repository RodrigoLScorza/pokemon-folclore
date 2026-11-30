#ifndef GUARD_FOLCLORE_ENCOUNTERS_H
#define GUARD_FOLCLORE_ENCOUNTERS_H

// Pokémon: Folclore — encontros dinâmicos.
//
// Cada mapa com mato pertence a um bioma. Cada bioma tem um grupo grande de
// espécies com raridade e períodos do dia. A cada encontro o jogo sorteia na hora:
//   - espécie, pela raridade (estágio de evolução) e pelo período do dia;
//   - "destaque do dia": 3 espécies do grupo aparecem 4x mais naquele dia;
//   - nível pelas insígnias e pelo progresso da história (VAR_FOLCLORE_PROGRESS);
//   - de vez em quando, um bando (2 ou 3 da mesma espécie) e, bem raro, um
//     bando enorme (4 a 8);
//   - shiny com chance de 1 em 512 (SHINY_ODDS em include/constants/pokemon.h).

enum FolcloreBiome
{
    BIOME_NONE,
    BIOME_LITORAL,   // Vila Maré e praias
    BIOME_MATA,      // matas fechadas (Trilha dos Pés Virados)
    BIOME_CAMPO,     // campos abertos (Rota 1)
    BIOME_CERRADO,   // cerrado seco (Rota 6, perto do Pequizal)
    BIOME_CAVERNA,   // cavernas (Gruta do Sumidouro)
    BIOME_SERRA,     // serra com tempestades (Rota 7, perto de Tupã)
    BIOME_VALE,      // vale com neblina (Rota 9, perto da Vila Candeia)
    BIOME_CANAVIAL,  // canavial quente (Rota 11, perto de Brasa Alta)
    BIOME_COUNT,
};

// Raridade vem do estágio de evolução: 1º = comum, 2º = incomum, 3º = raro.
// Espécies sem evolução contam como incomuns. Lendários são os mais raros.
enum FolcloreRarity
{
    RARITY_COMMON,
    RARITY_UNCOMMON,
    RARITY_RARE,
    RARITY_LEGENDARY,
};

// Períodos em que a espécie aparece (pode somar).
#define TIMES_MORNING (1 << 0)
#define TIMES_DAY     (1 << 1)
#define TIMES_EVENING (1 << 2)
#define TIMES_NIGHT   (1 << 3)
#define TIMES_ALL     (TIMES_MORNING | TIMES_DAY | TIMES_EVENING | TIMES_NIGHT)
#define TIMES_LIGHT   (TIMES_MORNING | TIMES_DAY | TIMES_EVENING)

#define FOLCLORE_HORDE_CHANCE     150   // em 1000: bando de 2 ou 3
#define FOLCLORE_BIG_HORDE_CHANCE  30   // em 1000: bando enorme de 4 a 8
#define FOLCLORE_MAX_HORDE          8

struct FolcloreWildRoll
{
    u16 species;
    u8 level;
    u8 hordeSize;   // 1 = sozinho
    u8 rarity;
    bool8 alfa;     // Alfa: mais forte que o normal da espécie
};

u8 Folclore_GetMapBiome(void);
// Nível base dos selvagens agora (insígnias e progresso).
u8 Folclore_GetWildBaseLevel(void);
// Sorteia um selvagem do bioma no período `timeOfDay` (enum TimeOfDay).
void Folclore_RollWildMon(u8 biome, u8 timeOfDay, struct FolcloreWildRoll *roll);
// Completa o bando no time do adversário depois de CreateWildMon: espaços 1 a 5
// do time A e, a partir do 7º, os do time B.
void Folclore_CreateHordeExtras(const struct FolcloreWildRoll *roll);

#endif // GUARD_FOLCLORE_ENCOUNTERS_H
