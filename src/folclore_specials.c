#include "global.h"
#include "event_data.h"
#include "main.h"
#include "overworld.h"
#include "script_pokemon_util.h"
#include "starter_choose.h"
#include "constants/items.h"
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
