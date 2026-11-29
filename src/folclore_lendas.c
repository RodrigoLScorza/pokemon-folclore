// Pokémon: Folclore — Lendas de Pindorama (pós-jogo).
//
// Cada lugar do mapa tem um grupo de lendários. O altar do lugar oferece o próximo
// lendário do grupo que ainda não está CAPTURADO na Pokédex: quem foi derrotado sem
// ser capturado volta da próxima vez. Os errantes (Raikou, Entei, Latias e Latios)
// aparecem no mato de qualquer rota depois da 6ª insígnia (folclore_encounters.c).
#include "global.h"
#include "event_data.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "script_pokemon_util.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/flags.h"
#include "constants/rtc.h"
#include "folclore_lendas.h"

struct Lenda
{
    u16 species;
    u8 level;
};

#define L(sp, lv) { SPECIES_##sp, lv }

static const struct Lenda sTrilha[]   = { L(ZARUDE, 68) };
static const struct Lenda sBrasa[]    = { L(GROUDON, 72), L(HEATRAN, 70) };
static const struct Lenda sIpe[]      = { L(HO_OH, 72) };
static const struct Lenda sRota6[]    = { L(COBALION, 68), L(TERRAKION, 68), L(VIRIZION, 68) };
static const struct Lenda sTupa[]     = { L(ZAPDOS, 70), L(THUNDURUS, 70) };
static const struct Lenda sRota9[]    = { L(ARTICUNO, 70) };
static const struct Lenda sCandeia[]  = { L(GIRATINA, 72), L(GLASTRIER, 70), L(SPECTRIER, 70), L(CALYREX, 70) };
static const struct Lenda sLagoa[]    = { L(DARKRAI, 70), L(CRESSELIA, 70) };
static const struct Lenda sItapua[]   = { L(REGIROCK, 68), L(REGICE, 68), L(REGISTEEL, 68), L(REGIELEKI, 68), L(REGIDRAGO, 68), L(REGIGIGAS, 75) };
static const struct Lenda sJaci[]     = { L(RAYQUAZA, 75), L(COSMOG, 50), L(SOLGALEO, 72), L(LUNALA, 72), L(NECROZMA, 72) };
static const struct Lenda sIlha[]     = { L(KYOGRE, 72), L(LUGIA, 72) };
static const struct Lenda sSaci[]     = { L(TORNADUS, 70), L(LANDORUS, 70), L(ENAMORUS, 70) };
static const struct Lenda sPlanalto[] = { L(UXIE, 65), L(MESPRIT, 65), L(AZELF, 65) };
static const struct Lenda sLab[]      = { L(MEWTWO, 70), L(TYPE_NULL, 60), L(GENESECT, 68) };
static const struct Lenda sTorre[]    =
{
    L(DIALGA, 72), L(PALKIA, 72), L(RESHIRAM, 72), L(ZEKROM, 72), L(KYUREM, 72), L(XERNEAS, 72), L(YVELTAL, 72),
    L(ZYGARDE, 72), L(TAPU_KOKO, 70), L(TAPU_LELE, 70), L(TAPU_BULU, 70), L(TAPU_FINI, 70), L(ZACIAN, 72),
    L(ZAMAZENTA, 72), L(ETERNATUS, 74), L(KUBFU, 60), L(WO_CHIEN, 70), L(CHIEN_PAO, 70), L(TING_LU, 70),
    L(CHI_YU, 70), L(KORAIDON, 72), L(MIRAIDON, 72), L(OKIDOGI, 70), L(MUNKIDORI, 70), L(FEZANDIPITI, 70),
    L(OGERPON, 70), L(TERAPAGOS, 74),
};
// Míticos: um por "página" da Pokédex (a cada 25 espécies capturadas).
static const struct Lenda sMiticos[]  =
{
    L(MEW, 60), L(JIRACHI, 60), L(DEOXYS, 60), L(MANAPHY, 60), L(PHIONE, 60), L(SHAYMIN, 60), L(ARCEUS, 80),
    L(VICTINI, 60), L(KELDEO, 60), L(MELOETTA, 60), L(DIANCIE, 60), L(HOOPA, 60), L(VOLCANION, 60),
    L(MAGEARNA, 60), L(MARSHADOW, 60), L(ZERAORA, 60), L(MELTAN, 60), L(PECHARUNT, 60),
};
#define MITICOS_POR_PAGINA 25

struct GrupoLendas
{
    const struct Lenda *lendas;
    u8 count;
};

#define G(arr) { arr, ARRAY_COUNT(arr) }
static const struct GrupoLendas sGrupos[LENDA_GRUPO_COUNT] =
{
    [LENDA_GRUPO_TRILHA]   = G(sTrilha),
    [LENDA_GRUPO_BRASA]    = G(sBrasa),
    [LENDA_GRUPO_IPE]      = G(sIpe),
    [LENDA_GRUPO_ROTA6]    = G(sRota6),
    [LENDA_GRUPO_TUPA]     = G(sTupa),
    [LENDA_GRUPO_ROTA9]    = G(sRota9),
    [LENDA_GRUPO_CANDEIA]  = G(sCandeia),
    [LENDA_GRUPO_LAGOA]    = G(sLagoa),
    [LENDA_GRUPO_ITAPUA]   = G(sItapua),
    [LENDA_GRUPO_JACI]     = G(sJaci),
    [LENDA_GRUPO_ILHA]     = G(sIlha),
    [LENDA_GRUPO_SACI]     = G(sSaci),
    [LENDA_GRUPO_PLANALTO] = G(sPlanalto),
    [LENDA_GRUPO_LAB]      = G(sLab),
    [LENDA_GRUPO_TORRE]    = G(sTorre),
    [LENDA_GRUPO_MITICOS]  = G(sMiticos),
};

bool32 Folclore_JaCapturou(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

// VAR_0x8004 = grupo. Devolve em VAR_0x8005 a espécie (0 = nenhuma) e em VAR_0x8006 o
// nível. VAR_RESULT: 0 = tem lendário, 1 = todos capturados, 2 = não é a hora certa,
// 3 = falta completar mais páginas da Pokédex (míticos).
void Folclore_ProximaLenda(void)
{
    u16 grupo = gSpecialVar_0x8004;
    const struct GrupoLendas *g;
    u32 i, liberados;

    gSpecialVar_0x8005 = SPECIES_NONE;
    gSpecialVar_0x8006 = 1;
    gSpecialVar_Result = 1;
    if (grupo >= LENDA_GRUPO_COUNT)
        return;
    g = &sGrupos[grupo];

    if (grupo == LENDA_GRUPO_LAGOA)
    {
        // Lobisomem e lua cheia: só nas noites de sexta.
        RtcCalcLocalTime();
        if (GetDayOfWeek() != WEEKDAY_FRI || GetTimeOfDay() != TIME_NIGHT)
        {
            gSpecialVar_Result = 2;
            return;
        }
    }
    liberados = g->count;
    if (grupo == LENDA_GRUPO_MITICOS)
        liberados = min(g->count, GetNationalPokedexCount(FLAG_GET_CAUGHT) / MITICOS_POR_PAGINA);

    for (i = 0; i < g->count; i++)
    {
        u16 species = g->lendas[i].species;
        if (Folclore_JaCapturou(species))
            continue;
        if (species == SPECIES_REGIGIGAS)
        {
            // O Regigigas só aparece com os outros cinco Regis capturados.
            u32 j;
            bool32 todos = TRUE;
            for (j = 0; j < i; j++)
                if (!Folclore_JaCapturou(g->lendas[j].species))
                    todos = FALSE;
            if (!todos)
                continue;
        }
        if (i >= liberados)
        {
            gSpecialVar_Result = 3;
            return;
        }
        gSpecialVar_0x8005 = species;
        gSpecialVar_0x8006 = g->lendas[i].level;
        gSpecialVar_Result = 0;
        return;
    }
}

// Prepara a batalha com o lendário escolhido por Folclore_ProximaLenda.
void Folclore_PrepararLenda(void)
{
    CreateScriptedWildMon(gSpecialVar_0x8005, gSpecialVar_0x8006, ITEM_NONE);
}

static const u16 sErrantes[] = { SPECIES_RAIKOU, SPECIES_ENTEI, SPECIES_LATIAS, SPECIES_LATIOS };

// Depois da 6ª insígnia, de vez em quando um errante aparece no mato.
u16 Folclore_SortearErrante(void)
{
    u16 species;
    if (!FlagGet(FLAG_BADGE06_GET) || Random() % 150 != 0)
        return SPECIES_NONE;
    species = sErrantes[Random() % ARRAY_COUNT(sErrantes)];
    if (Folclore_JaCapturou(species))
        return SPECIES_NONE;
    return species;
}
