#include "global.h"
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
