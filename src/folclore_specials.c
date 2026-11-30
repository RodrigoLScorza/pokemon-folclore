#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "main.h"
#include "overworld.h"
#include "script_pokemon_util.h"
#include "starter_choose.h"
#include "random.h"
#include "pokemon.h"
#include "battle_setup.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/vars.h"

// Pokémon: Folclore — specials de script do projeto.

// Escolha do inicial no laboratório da Profa. Jacira (Vila Maré). Usa a mesma tela
// de escolha do Emerald, mas sem a batalha contra o Zigzagoon: entrega o Pokémon
// e volta para o script do laboratório.
static void CB2_GiveStarterFolclore(void)
{
    *GetVarPointer(VAR_STARTER_MON) = gSpecialVar_Result;
    ScriptGiveMon(GetStarterPokemon(gSpecialVar_Result), 5, ITEM_NONE);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ChooseStarterFolclore(void)
{
    SetMainCallback2(CB2_ChooseStarter);
    gMain.savedCallback = CB2_GiveStarterFolclore;
}

// ---------------------------------------------------------------------------
// Iniciais sorteados: a cada jogo novo sai um de Planta, um de Fogo e um de Água,
// entre os iniciais das 9 gerações. O trio fica guardado em três variáveis do save.

static const u16 sIniciaisPlanta[] = { SPECIES_BULBASAUR, SPECIES_CHIKORITA, SPECIES_TREECKO, SPECIES_TURTWIG, SPECIES_SNIVY, SPECIES_CHESPIN, SPECIES_ROWLET, SPECIES_GROOKEY, SPECIES_SPRIGATITO };
static const u16 sIniciaisFogo[]   = { SPECIES_CHARMANDER, SPECIES_CYNDAQUIL, SPECIES_TORCHIC, SPECIES_CHIMCHAR, SPECIES_TEPIG, SPECIES_FENNEKIN, SPECIES_LITTEN, SPECIES_SCORBUNNY, SPECIES_FUECOCO };
static const u16 sIniciaisAgua[]   = { SPECIES_SQUIRTLE, SPECIES_TOTODILE, SPECIES_MUDKIP, SPECIES_PIPLUP, SPECIES_OSHAWOTT, SPECIES_FROAKIE, SPECIES_POPPLIO, SPECIES_SOBBLE, SPECIES_QUAXLY };

void Folclore_SortearIniciais(void)
{
    VarSet(VAR_FOLCLORE_INICIAL_PLANTA, sIniciaisPlanta[Random() % ARRAY_COUNT(sIniciaisPlanta)]);
    VarSet(VAR_FOLCLORE_INICIAL_FOGO, sIniciaisFogo[Random() % ARRAY_COUNT(sIniciaisFogo)]);
    VarSet(VAR_FOLCLORE_INICIAL_AGUA, sIniciaisAgua[Random() % ARRAY_COUNT(sIniciaisAgua)]);
}

// 0 = Planta, 1 = Fogo, 2 = Água. Devolve SPECIES_NONE se ainda não houve sorteio.
u16 Folclore_GetInicial(u16 index)
{
    static const u16 vars[] = { VAR_FOLCLORE_INICIAL_PLANTA, VAR_FOLCLORE_INICIAL_FOGO, VAR_FOLCLORE_INICIAL_AGUA };
    if (index >= ARRAY_COUNT(vars))
        return SPECIES_NONE;
    return VarGet(vars[index]);
}

// Evolui a espécie pelos níveis (só evolução por nível), para o time do rival crescer junto.
static u16 EvoluirPorNivel(u16 species, u8 level)
{
    u32 guard;
    for (guard = 0; guard < 3; guard++)
    {
        const struct Evolution *evos = GetSpeciesEvolutions(species);
        u32 i;
        bool32 evolved = FALSE;
        if (evos == NULL)
            break;
        for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
        {
            if (evos[i].method == EVO_LEVEL && evos[i].param > 0 && level >= evos[i].param && evos[i].params == NULL)
            {
                species = evos[i].targetSpecies;
                evolved = TRUE;
                break;
            }
        }
        if (!evolved)
            break;
    }
    return species;
}

static bool32 IsCaioTrainer(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_110_TREECKO:
    case TRAINER_MAY_ROUTE_119_TREECKO:
    case TRAINER_MAY_LILYCOVE_TREECKO:
    case TRAINER_BRENDAN_LILYCOVE_TREECKO:
        return TRUE;
    default:
        return FALSE;
    }
}

// Antes da batalha: o primeiro Pokémon do Caio vira o inicial sorteado que vence o
// do jogador (Planta perde para Fogo, Fogo para Água, Água para Planta).
void Folclore_AjustarTimeDoRival(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u16 counter, species;
    u8 level;

    // Só em batalha contra treinador: depois do Caio, o número dele fica guardado e
    // não pode trocar o Pokémon selvagem.
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || !IsCaioTrainer(TRAINER_BATTLE_PARAM.opponentA) || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return;
    counter = Folclore_GetInicial((VarGet(VAR_STARTER_MON) + 1) % 3);
    if (counter == SPECIES_NONE)
        return;
    level = GetMonData(mon, MON_DATA_LEVEL);
    species = EvoluirPorNivel(counter, level);
    CreateMonWithIVs(mon, species, level, Random32(), OTID_STRUCT_RANDOM_NO_SHINY, 10);
}
