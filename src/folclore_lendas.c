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

static const struct Lenda sTrilha[]   = { L(ZARUDE, 93) };
static const struct Lenda sBrasa[]    = { L(GROUDON, 97), L(HEATRAN, 95) };
static const struct Lenda sIpe[]      = { L(HO_OH, 97) };
static const struct Lenda sRota6[]    = { L(COBALION, 93), L(TERRAKION, 93), L(VIRIZION, 93) };
static const struct Lenda sTupa[]     = { L(ZAPDOS, 95), L(THUNDURUS, 95) };
static const struct Lenda sRota9[]    = { L(ARTICUNO, 95) };
static const struct Lenda sCandeia[]  = { L(GIRATINA, 97), L(GLASTRIER, 95), L(SPECTRIER, 95), L(CALYREX, 95) };
static const struct Lenda sLagoa[]    = { L(DARKRAI, 95), L(CRESSELIA, 95) };
static const struct Lenda sItapua[]   = { L(REGIROCK, 93), L(REGICE, 93), L(REGISTEEL, 93), L(REGIELEKI, 93), L(REGIDRAGO, 93), L(REGIGIGAS, 100) };
static const struct Lenda sJaci[]     = { L(RAYQUAZA, 100), L(COSMOG, 75), L(SOLGALEO, 97), L(LUNALA, 97), L(NECROZMA, 97) };
static const struct Lenda sIlha[]     = { L(KYOGRE, 97), L(LUGIA, 97) };
static const struct Lenda sSaci[]     = { L(TORNADUS, 95), L(LANDORUS, 95), L(ENAMORUS, 95) };
static const struct Lenda sPlanalto[] = { L(UXIE, 90), L(MESPRIT, 90), L(AZELF, 90) };
static const struct Lenda sLab[]      = { L(MEWTWO, 95), L(TYPE_NULL, 85), L(GENESECT, 93) };
static const struct Lenda sTorre[]    =
{
    L(DIALGA, 97), L(PALKIA, 97), L(RESHIRAM, 97), L(ZEKROM, 97), L(KYUREM, 97), L(XERNEAS, 97), L(YVELTAL, 97),
    L(ZYGARDE, 97), L(TAPU_KOKO, 95), L(TAPU_LELE, 95), L(TAPU_BULU, 95), L(TAPU_FINI, 95), L(ZACIAN, 97),
    L(ZAMAZENTA, 97), L(ETERNATUS, 99), L(KUBFU, 85), L(WO_CHIEN, 95), L(CHIEN_PAO, 95), L(TING_LU, 95),
    L(CHI_YU, 95), L(KORAIDON, 97), L(MIRAIDON, 97), L(OKIDOGI, 95), L(MUNKIDORI, 95), L(FEZANDIPITI, 95),
    L(OGERPON, 95), L(TERAPAGOS, 99),
};
// Míticos: um por "página" da Pokédex (a cada 25 espécies capturadas).
static const struct Lenda sMiticos[]  =
{
    L(MEW, 85), L(JIRACHI, 85), L(DEOXYS, 85), L(MANAPHY, 85), L(PHIONE, 85), L(SHAYMIN, 85), L(ARCEUS, 100),
    L(VICTINI, 85), L(KELDEO, 85), L(MELOETTA, 85), L(DIANCIE, 85), L(HOOPA, 85), L(VOLCANION, 85),
    L(MAGEARNA, 85), L(MARSHADOW, 85), L(ZERAORA, 85), L(MELTAN, 85), L(PECHARUNT, 85),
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

// ---------------------------------------------------------------- Alfas
// Um Alfa é um Pokémon mais forte da espécie: vem uns níveis acima, com IVs perfeitos
// em três atributos (seis, se for também brilhante) e ganha bônus de atributos no
// tabuleiro. A marca fica guardada no Pokémon (usa o campo do fator Gigantamax, que o
// Folclore não usa), então continua Alfa depois de capturado.
bool32 Folclore_IsAlfa(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR) != 0;
}

void Folclore_TornarAlfa(struct Pokemon *mon)
{
    u32 i, perfect = 31, n = IsMonShiny(mon) ? NUM_STATS : 3;
    bool8 alfa = TRUE;
    SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &alfa);
    if (n == NUM_STATS)
    {
        for (i = 0; i < NUM_STATS; i++)
            SetMonData(mon, MON_DATA_HP_IV + i, &perfect);
    }
    else
    {
        for (i = 0; i < n; i++)
        {
            u32 stat = Random() % NUM_STATS;
            SetMonData(mon, MON_DATA_HP_IV + stat, &perfect);
        }
    }
    CalculateMonStats(mon);
}

bool32 Folclore_IsLendario(u16 species)
{
    return gSpeciesInfo[species].isRestrictedLegendary || gSpeciesInfo[species].isSubLegendary
        || gSpeciesInfo[species].isMythical || gSpeciesInfo[species].isUltraBeast;
}

// Na hora da batalha selvagem: lendário tem 1 chance em 4 de vir Alfa.
void Folclore_TalvezLendarioAlfa(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    if (species != SPECIES_NONE && Folclore_IsLendario(species) && !Folclore_IsAlfa(mon) && Random() % 4 == 0)
        Folclore_TornarAlfa(mon);
}
