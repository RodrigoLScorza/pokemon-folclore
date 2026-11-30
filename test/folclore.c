#include "global.h"
#include "event_data.h"
#include "folclore_encounters.h"
#include "constants/rtc.h"
#include "starter_choose.h"
#include "test/test.h"

// Testes do Pokémon: Folclore. Rodar com: make check TESTS="Folclore"

TEST("(Folclore) Os iniciais são um de cada geração: Treecko, Cyndaquil e Squirtle")
{
    EXPECT_EQ(GetStarterPokemon(0), SPECIES_TREECKO);   // Planta, geração 3
    EXPECT_EQ(GetStarterPokemon(1), SPECIES_CYNDAQUIL); // Fogo, geração 2
    EXPECT_EQ(GetStarterPokemon(2), SPECIES_SQUIRTLE);  // Água, geração 1
}

TEST("(Folclore) Pokémon que seguem o jogador e encontros por período do dia estão ligados")
{
    EXPECT(OW_FOLLOWERS_ENABLED);
    EXPECT(OW_TIME_OF_DAY_ENCOUNTERS);
    EXPECT(OW_USE_FAKE_RTC);
}

TEST("(Folclore) Shiny tem chance de 1 em 512")
{
    EXPECT_EQ(SHINY_ODDS, 128); // 128 / 65536 = 1/512
}

TEST("(Folclore) No começo do jogo o mato só tem formas iniciais e um pouco de 2º estágio, sem lendário")
{
    struct FolcloreWildRoll roll;
    u32 i, common = 0, other = 0;
    VarSet(VAR_FOLCLORE_PROGRESS, 0);
    for (i = 0; i < 400; i++)
    {
        Folclore_RollWildMon(BIOME_LITORAL, TIME_DAY, &roll);
        EXPECT_NE(roll.species, SPECIES_NONE);
        EXPECT_NE(roll.rarity, RARITY_LEGENDARY);
        EXPECT_NE(roll.rarity, RARITY_RARE);       // nada de 3º estágio no nível 2
        EXPECT_NE(roll.species, SPECIES_PIDGEOT);
        EXPECT_LE(roll.level, 10);
        if (roll.rarity == RARITY_COMMON)
            common++;
        else
            other++;
    }
    EXPECT_GT(common, other * 3); // forma inicial é bem mais comum
}

TEST("(Folclore) Com mais progresso o nível sobe e as formas evoluídas aparecem")
{
    struct FolcloreWildRoll roll;
    u32 i, rare = 0, minLevel = 100;
    VarSet(VAR_FOLCLORE_PROGRESS, 20); // nível base 42
    for (i = 0; i < 4000; i++) // 3º estágio é raro: ~0,3% por encontro aqui
    {
        Folclore_RollWildMon(BIOME_LITORAL, TIME_DAY, &roll);
        if (roll.rarity == RARITY_RARE)
            rare++;
        if (roll.level < minLevel)
            minLevel = roll.level;
    }
    EXPECT_GT(rare, 0);
    EXPECT_GE(minLevel, 42);
    VarSet(VAR_FOLCLORE_PROGRESS, 0);
}

TEST("(Folclore) De noite aparecem os Pokémon da noite")
{
    struct FolcloreWildRoll roll;
    u32 i;
    VarSet(VAR_FOLCLORE_PROGRESS, 0);
    for (i = 0; i < 200; i++)
    {
        Folclore_RollWildMon(BIOME_LITORAL, TIME_NIGHT, &roll);
        EXPECT_NE(roll.species, SPECIES_WINGULL);   // só de dia
        EXPECT_NE(roll.species, SPECIES_PIDGEY);
    }
}

TEST("(Folclore) Bando vai de 2 a 8, e o enorme (4 a 8) é mais raro")
{
    struct FolcloreWildRoll roll;
    u32 i, maxSize = 1, big = 0, small = 0;
    VarSet(VAR_FOLCLORE_PROGRESS, 0);
    for (i = 0; i < 5000; i++)
    {
        Folclore_RollWildMon(BIOME_LITORAL, TIME_DAY, &roll);
        EXPECT_LE(roll.hordeSize, FOLCLORE_MAX_HORDE);
        if (roll.hordeSize > maxSize)
            maxSize = roll.hordeSize;
        if (roll.hordeSize >= 4)
            big++;
        else if (roll.hordeSize >= 2)
            small++;
    }
    EXPECT_GT(big, 0);
    EXPECT_GT(small, big);       // bando comum é bem mais frequente que o enorme
    EXPECT_LT(big, 5000 / 25);   // enorme: menos de 4%
}

TEST("(Folclore) Nas rotas depois da Ipê o mato sorteia várias espécies")
{
    struct FolcloreWildRoll roll;
    u16 seen[64];
    u32 i, j, n = 0;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_FOLCLORE_ROTA_2);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_FOLCLORE_ROTA_2);
    for (i = 0; i < 300; i++)
    {
        Folclore_RollWildMon(Folclore_GetMapBiome(), TIME_DAY, &roll);
        for (j = 0; j < n; j++)
            if (seen[j] == roll.species)
                break;
        if (j == n && n < 64)
            seen[n++] = roll.species;
    }
    EXPECT_GT(n, 5);
}
