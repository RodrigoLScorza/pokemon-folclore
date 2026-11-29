#ifndef GUARD_FOLCLORE_ENCOUNTERS_H
#define GUARD_FOLCLORE_ENCOUNTERS_H

// Pokémon: Folclore — encontros dinâmicos.
//
// Cada mapa com mato pertence a um bioma. Cada bioma tem um grupo grande de
// espécies com raridade e períodos do dia. A cada encontro o jogo sorteia na hora:
//   - espécie, pela raridade (estágio de evolução) e pelo período do dia;
//   - "destaque do dia": 3 espécies do grupo aparecem 4x mais naquele dia;
//   - nível pelas insígnias e pelo progresso da história (VAR_FOLCLORE_PROGRESS);
//   - de vez em quando, um bando (2 ou 3 da mesma espécie);
//   - shiny com chance de 1 em 512 (SHINY_ODDS em include/constants/pokemon.h).

enum FolcloreBiome
{
    BIOME_NONE,
    BIOME_LITORAL,   // Vila Maré e praias
    BIOME_MATA,      // matas fechadas (Trilha dos Pés Virados)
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

#define FOLCLORE_HORDE_CHANCE 4   // em 100

struct FolcloreWildRoll
{
    u16 species;
    u8 level;
    u8 hordeSize;   // 1 = sozinho
    u8 rarity;
};

u8 Folclore_GetMapBiome(void);
// Nível base dos selvagens agora (insígnias e progresso).
u8 Folclore_GetWildBaseLevel(void);
// Sorteia um selvagem do bioma no período `timeOfDay` (enum TimeOfDay).
void Folclore_RollWildMon(u8 biome, u8 timeOfDay, struct FolcloreWildRoll *roll);
// Completa o bando no time do adversário (espaços 1 e 2), depois de CreateWildMon.
void Folclore_CreateHordeExtras(const struct FolcloreWildRoll *roll);

#endif // GUARD_FOLCLORE_ENCOUNTERS_H
