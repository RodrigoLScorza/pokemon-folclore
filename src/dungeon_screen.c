#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "money.h"
#include "bg.h"
#include "dungeon.h"
#include "dungeon_screen.h"
#include "event_object_movement.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "item.h"
#include "pokeball.h"
#include "pokedex.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "move.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "config/folclore.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/pokedex.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Pokémon: Folclore — tela das dungeons.
//
// Controles:
//   Direcional        anda (duas setas juntas = diagonal). Cada passo é um turno.
//                     Contra um inimigo colado, ataca com o golpe escolhido.
//   B + direcional    só vira, sem gastar turno.
//   A                 ataca a casa da frente com o golpe escolhido.
//   R                 troca o golpe escolhido.
//   L                 abre o menu de bolas: escolha com as setas e A para jogar no Pokémon
//                     selvagem da frente; B ou L fecham.
//   SELECT            espera um turno.
//   START             menu da dungeon: trocar Pokémon (gasta um turno) ou sair.

#define CELL_SIZE        16
#define STEP_FRAMES      10
#define LUNGE_FRAMES     12   // investida de quem ataca: avança e volta
#define SPRITE_Y_OFFSET  (-4)
#define TEST_FLOOR_COUNT 3

enum
{
    WIN_STATUS,
    WIN_MESSAGE,
};

// Menus (bolas, START, time) usam uma janela criada na hora, do tamanho da lista,
// logo acima da janela de mensagens. Só um menu fica aberto por vez.
#define MENU_BASE_BLOCK (1 + 30 * 4 + 30 * 4)

enum
{
    STATE_FADE_IN,
    STATE_INPUT,
    STATE_BALL_MENU,
    STATE_DUNGEON_MENU,
    STATE_PARTY_MENU,
    STATE_SWAP_WAIT,
    STATE_EXP,
    STATE_LEARN_MENU,
    STATE_ANIM_STEP,
    STATE_LUNGE,
    STATE_EVENTS,
    STATE_WAIT_MESSAGE,
    STATE_AFTER_TURN,
    STATE_WAIT_TEXT,
    STATE_ARENA_END,
    STATE_EXIT_MESSAGE,
    STATE_EXIT_FADE,
    STATE_EXIT,
};

enum
{
    MODE_TRAIL,          // Trilha dos Pés Virados (andares e escada)
    MODE_ARENA_WILD,     // batalha contra Pokémon selvagem
    MODE_ARENA_TRAINER,  // batalha contra treinador: o time dele entra inteiro
};

#define IS_ARENA()      (sScreen.mode != MODE_TRAIL)
#define NO_ENEMY_SLOT   0xFF

struct DungeonEnemySpawn
{
    u16 species;
    u8 level;
    s8 x;
    s8 y;
};

struct DungeonFloorTemplate
{
    const char *const *rows;
    u8 height;
    s8 playerX;
    s8 playerY;
    struct DungeonEnemySpawn enemies[4];
};

struct DungeonScreen
{
    MainCallback returnCallback;
    s16 camX;
    s16 camY;
    s8 fromX[DUNGEON_MAX_ACTORS];
    s8 fromY[DUNGEON_MAX_ACTORS];
    u8 spriteIds[DUNGEON_MAX_ACTORS];
    u8 partySlot[DUNGEON_MAX_ACTORS];
    u8 floor;
    u8 moveSlot;
    u8 state;
    u8 timer;
    u8 eventIndex;
    u8 outcome;
    u8 flashActor;
    u16 shownHp;   // HP do jogador mostrado no topo, atualizado conforme as mensagens
    u8 shownStatus; // idem para o status (VEN, QUE, PAR, DOR)
    u16 menuBalls[4];
    u8 menuBallCount;
    u8 menuCursor; // lembra a última bola escolhida
    u8 menuSlots[PARTY_SIZE];
    u8 menuSlotCount;
    u8 menuWindowId;
    u8 afterWait;                         // estado depois de STATE_WAIT_MESSAGE
    u16 expQueue[DUNGEON_MAX_ACTORS];     // XP a entregar para cada ator do time
    u8 expActor;
    u8 expStep;
    bool8 learnFirst;
    u8 leveledUpMask;                     // espaços do time que subiram de nível (para evoluir ao sair)
    u16 moveToLearn;
    u8 mode;
    u8 enemySlot[DUNGEON_MAX_ACTORS];     // na arena: espaço do Pokémon inimigo no time do adversário
    u8 endStep;
    bool8 caught;
    u16 enemyEntered;                     // na arena: espaços do adversário que já entraram em campo
    u8 arenaMode;                         // enum ArenaMode
    u8 lungeActor;
    s8 lungeDx;
    s8 lungeDy;
    bool8 lungeDone;                      // a investida do evento atual já foi mostrada
};

enum
{
    EXP_STEP_PICK,
    EXP_STEP_LEVEL,
    EXP_STEP_LEARN,
};

EWRAM_DATA static struct DungeonScreen sScreen = {0};
EWRAM_DATA static u16 sTilemap[64 * 64] = {0};

static const u32 sDungeonTilesGfx[] = INCBIN_U32("graphics/folclore/dungeon_tiles.4bpp");
static const u16 sDungeonTilesPal[] = INCBIN_U16("graphics/folclore/dungeon_tiles.gbapal");

// ---------------------------------------------------------------------------
// Andares de teste da Trilha dos Pés Virados

static const char *const sFloor1[] =
{
    "####################",
    "#....##.......#....#",
    "#....##.......#....#",
    "#.............#....#",
    "#....##............#",
    "######......####.###",
    "#..........##......#",
    "#..........##......#",
    "#....###...........#",
    "#....###.......##..#",
    "#..............##.>#",
    "####################",
};

static const char *const sFloor2[] =
{
    "######################",
    "#......#######.......#",
    "#......#######.......#",
    "#....................#",
    "###.####.....#####.###",
    "###.####.....#####.###",
    "#.......#...#........#",
    "#.......#...#........#",
    "#>...................#",
    "######################",
};

static const char *const sFloor3[] =
{
    "####################",
    "#.........#........#",
    "#..####...#..####..#",
    "#..####......####..#",
    "#..................#",
    "#####...######...###",
    "#.......#....#.....#",
    "#.......#....#.....#",
    "#..##.............>#",
    "####################",
};

static const struct DungeonFloorTemplate sTestFloors[TEST_FLOOR_COUNT] =
{
    {
        .rows = sFloor1, .height = ARRAY_COUNT(sFloor1), .playerX = 2, .playerY = 2,
        .enemies = {
            { SPECIES_CATERPIE, 3, 10, 2 },
            { SPECIES_WEEDLE,   3, 5,  7 },
            { SPECIES_PIDGEY,   4, 17, 7 },
        },
    },
    {
        .rows = sFloor2, .height = ARRAY_COUNT(sFloor2), .playerX = 2, .playerY = 2,
        .enemies = {
            { SPECIES_WEEDLE,   4, 16, 2 },
            { SPECIES_CATERPIE, 4, 10, 6 },
            { SPECIES_PIDGEY,   5, 4,  7 },
        },
    },
    {
        .rows = sFloor3, .height = ARRAY_COUNT(sFloor3), .playerX = 1, .playerY = 1,
        .enemies = {
            { SPECIES_ODDISH,   5, 14, 1 },
            { SPECIES_PIKACHU,  5, 10, 6 },
            { SPECIES_PIDGEY,   5, 4,  7 },
            { SPECIES_WEEDLE,   5, 15, 7 },
        },
    },
};

// ---------------------------------------------------------------------------
// Arena das batalhas (treinadores, ginásios e Pokémon selvagens)

static const char *const sArenaRows[] =
{
    "#############",
    "#...........#",
    "#...........#",
    "#..#.....#..#",
    "#...........#",
    "#...........#",
    "#...........#",
    "#############",
};

#define ARENA_PLAYER_X 6
#define ARENA_PLAYER_Y 5

// Onde os Pokémon do jogador entram (o primeiro é o controlado).
static const s8 sArenaPlayerSpots[][2] =
{
    {6, 5}, {7, 5}, {5, 5}, {8, 5}, {6, 6}, {7, 6},
};

// Onde os Pokémon do adversário entram, na ordem do time.
static const s8 sArenaEnemySpots[][2] =
{
    {6, 2}, {4, 2}, {8, 2}, {5, 1}, {7, 1}, {3, 1},
    {9, 1}, {2, 2}, {10, 2}, {1, 1}, {11, 1}, {6, 1},
};

// ---------------------------------------------------------------------------
// Textos (ã, õ, Ã e Õ foram adicionados à fonte: veja charmap.txt)

static const u8 sText_Floor[] = _("Andar ");
static const u8 sText_Slash[] = _("/");
static const u8 sText_Hp[] = _(" HP ");
static const u8 sText_Move[] = _("  R: ");
static const u8 sText_Used[] = _(" usou ");
static const u8 sText_Exclaim[] = _("!");
static const u8 sText_NewLine[] = _("\n");
static const u8 sText_Lost[] = _(" perdeu ");
static const u8 sText_HpDot[] = _(" HP.");
static const u8 sText_NoEffect[] = _("Nada aconteceu.");
static const u8 sText_Missed[] = _(", mas acertou o vazio.");
static const u8 sText_Defeated[] = _(" foi derrotado!");
static const u8 sText_Stairs[] = _("Você achou a escada!");
static const u8 sText_Exit[] = _("Você saiu da Trilha dos Pés Virados!");
static const u8 sText_PlayerFainted[] = _(" desmaiou...\nVoltando para a entrada.");
static const u8 sText_Ball[] = _("  L: ");
static const u8 sText_Times[] = _(" x");
static const u8 sText_ChooseBall[] = _("Qual bola? A: jogar  B: voltar");
static const u8 sText_NoBalls[] = _("Você não tem Poké Balls.");
static const u8 sText_Threw[] = _(" jogou ");
static const u8 sText_Gotcha[] = _("Gotcha! ");
static const u8 sText_WasCaught[] = _(" foi capturado!");
static const u8 sText_ToParty[] = _("\nEntrou para o time.");
static const u8 sText_ToPc[] = _("\nFoi para o PC.");
static const u8 sText_NoRoom[] = _("\nNão há espaço no time nem no PC.");
static const u8 sText_BrokeFree[] = _(" escapou da bola!");
static const u8 sText_BallLost[] = _("A bola se perdeu.");
static const u8 sText_NoTarget[] = _("Nenhum Pokémon selvagem na frente.");
static const u8 sText_MenuSwap[] = _("Trocar Pokémon");
static const u8 sText_MenuExit[] = _("Sair da dungeon");
static const u8 sText_MenuBack[] = _("Voltar");
static const u8 sText_ChooseMon[] = _("Quem vai lutar? A: escolher  B: voltar");
static const u8 sText_NoOtherMon[] = _("Nenhum outro Pokémon pode lutar.");
static const u8 sText_ComeBack[] = _("Volta, ");
static const u8 sText_Go[] = _("!\nVai, ");
static const u8 sText_NowControl[] = _("Agora você controla ");
static const u8 sText_Level[] = _(" Nv");
static const u8 sText_Partner[] = _("  parceiro");
static const u8 sText_Super[] = _("Super efetivo! ");
static const u8 sText_NotVery[] = _("Pouco efetivo. ");
static const u8 sText_Immune[] = _(" é imune!");
static const u8 sText_Gained[] = _(" ganhou ");
static const u8 sText_ExpDot[] = _(" de XP.");
static const u8 sText_GrewTo[] = _(" subiu para o nível ");
static const u8 sText_Learned[] = _(" aprendeu ");
static const u8 sText_WantsLearn[] = _(" quer aprender ");
static const u8 sText_ForgetWhich[] = _("!\nEsquecer qual golpe?");
static const u8 sText_Forgot[] = _(" esqueceu ");
static const u8 sText_AndLearned[] = _("\ne aprendeu ");
static const u8 sText_StayedWithout[] = _(" não aprendeu ");
static const u8 sText_KeepMoves[] = _("Não aprender");
static const u8 sText_Critical[] = _(" Crítico!");
static const u8 sText_ButMissed[] = _("\nMas errou!");
static const u8 sText_Of[] = _(" de ");
static const u8 sText_Fell[] = _(" caiu!");
static const u8 sText_FellHarsh[] = _(" caiu muito!");
static const u8 sText_Rose[] = _(" subiu!");
static const u8 sText_RoseSharp[] = _(" subiu muito!");
static const u8 sText_AtLimit[] = _(" já está no limite!");
static const u8 sText_Poisoned[] = _(" foi envenenado!");
static const u8 sText_Burned[] = _(" se queimou!");
static const u8 sText_Paralyzed[] = _(" ficou paralisado!");
static const u8 sText_FellAsleep[] = _(" dormiu!");
static const u8 sText_ByPoison[] = _(" HP pelo veneno.");
static const u8 sText_ByBurn[] = _(" HP pela queimadura.");
static const u8 sText_IsAsleep[] = _(" está dormindo.");
static const u8 sText_WokeUp[] = _(" acordou!");
static const u8 sText_FullyParalyzed[] = _(" está paralisado e não se mexe!");
static const u8 sText_Recovered[] = _(" recuperou ");
static const u8 sText_NoPp[] = _("Sem PP para ");
static const u8 sText_Space[] = _(" ");
static const u8 sText_StatusPsn[] = _(" VEN");
static const u8 sText_StatusBrn[] = _(" QUE");
static const u8 sText_StatusPar[] = _(" PAR");
static const u8 sText_StatusSlp[] = _(" DOR");
static const u8 *const sStatNames[DUNGEON_STAT_COUNT] =
{
    [DUNGEON_STAT_ATK] = COMPOUND_STRING("Ataque"),
    [DUNGEON_STAT_DEF] = COMPOUND_STRING("Defesa"),
    [DUNGEON_STAT_SPATK] = COMPOUND_STRING("Ataque Esp."),
    [DUNGEON_STAT_SPDEF] = COMPOUND_STRING("Defesa Esp."),
    [DUNGEON_STAT_SPEED] = COMPOUND_STRING("Velocidade"),
    [DUNGEON_STAT_ACC] = COMPOUND_STRING("Pontaria"),
    [DUNGEON_STAT_EVASION] = COMPOUND_STRING("Esquiva"),
};
static const u8 sText_Foes[] = _("Rivais ");
static const u8 sText_FoeFront[] = _("Na frente: ");
static const u8 sText_FoeNear[] = _("Mais perto: ");
static const u8 sText_NoFoeNear[] = _("Nenhum inimigo por perto");
static const u8 sText_WantsToBattle[] = _(" quer lutar!\nA: atacar  R: golpe  START: trocar");
static const u8 sText_WildA[] = _("Um ");
static const u8 sText_WildAppeared[] = _(" selvagem apareceu!\nA: atacar  R: golpe  L: bola");
static const u8 sText_FaintedArena[] = _(" desmaiou!");
static const u8 sText_MenuFlee[] = _("Fugir");
static const u8 sText_CantFlee[] = _("Não dá para fugir de uma batalha\ncontra treinador!");
static const u8 sText_Fled[] = _("Você fugiu sem problemas!");
static const u8 sText_NotYours[] = _("Não dá para capturar o Pokémon\nde um treinador!");
static const u8 sText_AllFainted[] = _("Todos os seus Pokémon desmaiaram...");
static const u8 sText_WonWild[] = _("Você venceu!");
static const u8 sText_GotMoney[] = _("Você ganhou ¥");
static const u8 sText_ForWinning[] = _(" pela vitória!");
static const u8 sText_GoArena[] = _("Vai, ");
static const u8 sText_NoMonToFight[] = _("Você não tem nenhum Pokémon para lutar!");
static const u8 sText_SentOut[] = _(" mandou ");
static const u8 sText_WildJoined[] = _("Apareceu mais um ");
static const u8 sText_Welcome[] = _("Trilha dos Pés Virados. Não se perca!\nA: atacar  R: golpe  L: bola");

// ---------------------------------------------------------------------------
// Gráficos

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 27,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = 28,
        .screenSize = 3,   // 512x512 pixels, cabe um andar de até 32x32 casas
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0,
    },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_STATUS] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    [WIN_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 16,
        .width = 30,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 1 + 30 * 4,
    },
    DUMMY_WIN_TEMPLATE,
};

static void CB2_Dungeon(void);
static void Task_Dungeon(u8 taskId);

static u32 TilemapIndex(u32 tx, u32 ty)
{
    // BG de 64x64 tiles = quatro blocos de 32x32 (cima-esq, cima-dir, baixo-esq, baixo-dir).
    return ((tx / 32) + (ty / 32) * 2) * 1024 + (ty % 32) * 32 + (tx % 32);
}

static void DrawFloor(void)
{
    u32 cx, cy;

    for (cy = 0; cy < 32; cy++)
    {
        for (cx = 0; cx < 32; cx++)
        {
            u32 base;
            switch (Dungeon_GetTile(gDungeon, cx, cy))
            {
            case DUNGEON_TILE_FLOOR:  base = 1; break;
            case DUNGEON_TILE_STAIRS: base = 9; break;
            default:                  base = 5; break;
            }
            sTilemap[TilemapIndex(cx * 2,     cy * 2)]     = base;
            sTilemap[TilemapIndex(cx * 2 + 1, cy * 2)]     = base + 1;
            sTilemap[TilemapIndex(cx * 2,     cy * 2 + 1)] = base + 2;
            sTilemap[TilemapIndex(cx * 2 + 1, cy * 2 + 1)] = base + 3;
        }
    }
    CopyBgTilemapBufferToVram(3);
}

static u8 DirToObjectDirection(u8 dir)
{
    switch (dir)
    {
    case DUNGEON_DIR_NORTH:     return DIR_NORTH;
    case DUNGEON_DIR_SOUTH:     return DIR_SOUTH;
    case DUNGEON_DIR_NORTHEAST:
    case DUNGEON_DIR_EAST:
    case DUNGEON_DIR_SOUTHEAST: return DIR_EAST;
    default:                    return DIR_WEST;
    }
}

static void UpdateCamera(s32 playerPixelX, s32 playerPixelY)
{
    s32 maxX = gDungeon->width * CELL_SIZE - DISPLAY_WIDTH;
    s32 maxY = gDungeon->height * CELL_SIZE - DISPLAY_HEIGHT + 32; // espaço da janela de mensagens
    s32 camX = playerPixelX + CELL_SIZE / 2 - DISPLAY_WIDTH / 2;
    s32 camY = playerPixelY + CELL_SIZE / 2 - DISPLAY_HEIGHT / 2;

    if (camX > maxX) camX = maxX;
    if (camY > maxY) camY = maxY;
    if (camX < 0) camX = 0;
    if (camY < -32) camY = -32; // a janela do topo tem 32 pixels
    sScreen.camX = camX;
    sScreen.camY = camY;
    ChangeBgX(3, camX << 8, BG_COORD_SET);
    ChangeBgY(3, camY << 8, BG_COORD_SET);
}

static void PlaceSprite(u8 actorId, s32 pixelX, s32 pixelY)
{
    struct Sprite *sprite;
    s32 x, y;

    if (sScreen.spriteIds[actorId] == SPRITE_NONE)
        return;
    sprite = &gSprites[sScreen.spriteIds[actorId]];
    x = pixelX - sScreen.camX + CELL_SIZE / 2;
    y = pixelY - sScreen.camY + CELL_SIZE / 2 + SPRITE_Y_OFFSET;
    sprite->x = x;
    sprite->y = y;
    sprite->subpriority = 255 - (pixelY / 4); // quem está mais abaixo fica na frente
    sprite->invisible = (x < -32 || x > DISPLAY_WIDTH + 32 || y < -32 || y > DISPLAY_HEIGHT + 32);
}

// Posiciona todos os atores (e a câmera) no quadro `frame` de STEP_FRAMES da animação de passo.
static void PlaceAllActors(u32 frame)
{
    u32 i;
    u8 p = gDungeon->playerId < DUNGEON_MAX_ACTORS ? gDungeon->playerId : 0;
    struct DungeonActor *player = &gDungeon->actors[p];
    s32 px = sScreen.fromX[p] * CELL_SIZE + (player->x - sScreen.fromX[p]) * CELL_SIZE * (s32)frame / STEP_FRAMES;
    s32 py = sScreen.fromY[p] * CELL_SIZE + (player->y - sScreen.fromY[p]) * CELL_SIZE * (s32)frame / STEP_FRAMES;

    UpdateCamera(px, py);
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        struct DungeonActor *actor = &gDungeon->actors[i];
        s32 x, y;
        if (sScreen.spriteIds[i] == SPRITE_NONE)
            continue;
        x = sScreen.fromX[i] * CELL_SIZE + (actor->x - sScreen.fromX[i]) * CELL_SIZE * (s32)frame / STEP_FRAMES;
        y = sScreen.fromY[i] * CELL_SIZE + (actor->y - sScreen.fromY[i]) * CELL_SIZE * (s32)frame / STEP_FRAMES;
        PlaceSprite(i, x, y);
    }
}

static void SnapshotPositions(void)
{
    u32 i;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        sScreen.fromX[i] = gDungeon->actors[i].x;
        sScreen.fromY[i] = gDungeon->actors[i].y;
    }
}

static void SetActorAnim(u8 actorId, bool32 walking)
{
    u8 direction;
    if (sScreen.spriteIds[actorId] == SPRITE_NONE)
        return;
    direction = DirToObjectDirection(gDungeon->actors[actorId].facing);
    StartSpriteAnim(&gSprites[sScreen.spriteIds[actorId]],
                    walking ? GetMoveDirectionAnimNum(direction) : GetFaceDirectionAnimNum(direction));
}

static void DestroyActorSprites(void)
{
    u32 i;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (sScreen.spriteIds[i] != SPRITE_NONE)
            DestroySprite(&gSprites[sScreen.spriteIds[i]]);
        sScreen.spriteIds[i] = SPRITE_NONE;
    }
}

// Apaga todos os sprites e libera tiles e paletas de sprite (só os atores usam sprites
// nesta tela). Evita acumular paletas ao trocar de andar ou de Pokémon.
static void ResetActorSprites(void)
{
    u32 i;
    ResetSpriteData();
    FreeAllSpritePalettes();
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
        sScreen.spriteIds[i] = SPRITE_NONE;
}

static void CreateActorSprites(void)
{
    u32 i;

    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        struct DungeonActor *actor = &gDungeon->actors[i];
        sScreen.spriteIds[i] = SPRITE_NONE;
        if (!actor->active)
            continue;
        sScreen.spriteIds[i] = CreateObjectGraphicsSprite(OBJ_EVENT_MON + actor->species, SpriteCallbackDummy, 0, 0, 0);
        if (sScreen.spriteIds[i] == MAX_SPRITES)
        {
            sScreen.spriteIds[i] = SPRITE_NONE;
            continue;
        }
        gSprites[sScreen.spriteIds[i]].oam.priority = 1;
        SetActorAnim(i, FALSE);
    }
}

// ---------------------------------------------------------------------------
// Textos na tela

static void PrintToWindow(u8 windowId, const u8 *text)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 4, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static const u16 sBallOrder[] = { ITEM_POKE_BALL, ITEM_GREAT_BALL, ITEM_ULTRA_BALL, ITEM_MASTER_BALL };

static u16 GetBallToThrow(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sBallOrder); i++)
    {
        if (CheckBagHasItem(sBallOrder[i], 1))
            return sBallOrder[i];
    }
    return ITEM_NONE;
}

static u8 *AppendStatusTag(u8 *str, u8 status)
{
    switch (status)
    {
    case DUNGEON_STATUS_POISON:    return StringAppend(str, sText_StatusPsn);
    case DUNGEON_STATUS_BURN:      return StringAppend(str, sText_StatusBrn);
    case DUNGEON_STATUS_PARALYSIS: return StringAppend(str, sText_StatusPar);
    case DUNGEON_STATUS_SLEEP:     return StringAppend(str, sText_StatusSlp);
    default:                       return str;
    }
}

// Inimigo mostrado na segunda linha do topo: o da frente do jogador ou, se não
// houver, o mais perto. DUNGEON_MAX_ACTORS se não houver nenhum.
static u8 GetFocusEnemy(bool32 *inFront)
{
    const struct DungeonActor *player;
    u8 front, best = DUNGEON_MAX_ACTORS;
    s32 bestDist = 0x7FFF;
    u32 i;

    *inFront = FALSE;
    if (gDungeon->playerId >= DUNGEON_MAX_ACTORS)
        return DUNGEON_MAX_ACTORS;
    player = &gDungeon->actors[gDungeon->playerId];
    front = Dungeon_GetActorAt(gDungeon, player->x + Dungeon_DirX(player->facing), player->y + Dungeon_DirY(player->facing));
    if (front != DUNGEON_MAX_ACTORS && gDungeon->actors[front].side == DUNGEON_SIDE_ENEMY)
    {
        *inFront = TRUE;
        return front;
    }
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *other = &gDungeon->actors[i];
        s32 dx, dy, dist;
        if (!other->active || other->side != DUNGEON_SIDE_ENEMY)
            continue;
        dx = other->x - player->x;
        dy = other->y - player->y;
        dist = max(abs(dx), abs(dy));
        if (dist < bestDist)
        {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

// Topo da tela, em duas linhas:
//   1) o Pokémon do jogador: nome, nível, HP, status, golpe escolhido (R) e bolas (L)
//   2) o inimigo da frente (ou o mais perto): nome, nível, HP e status; à direita,
//      o andar (Trilha) ou quantos rivais restam (arena)
static void PrintStatus(void)
{
    struct DungeonActor *player;
    u8 *str = gStringVar4;
    u8 enemyId;
    bool32 inFront;

    FillWindowPixelBuffer(WIN_STATUS, PIXEL_FILL(1));
    if (gDungeon->playerId >= DUNGEON_MAX_ACTORS)
    {
        CopyWindowToVram(WIN_STATUS, COPYWIN_GFX);
        return;
    }
    player = &gDungeon->actors[gDungeon->playerId];

    str = StringCopy(str, GetSpeciesName(player->species));
    str = StringAppend(str, sText_Level);
    str = ConvertIntToDecimalStringN(str, player->level, STR_CONV_MODE_LEFT_ALIGN, 3);
    str = StringAppend(str, sText_Hp);
    str = ConvertIntToDecimalStringN(str, sScreen.shownHp, STR_CONV_MODE_LEFT_ALIGN, 3);
    str = StringAppend(str, sText_Slash);
    str = ConvertIntToDecimalStringN(str, player->maxHp, STR_CONV_MODE_LEFT_ALIGN, 3);
    str = AppendStatusTag(str, sScreen.shownStatus);
    str = StringAppend(str, sText_Move);
    str = StringAppend(str, GetMoveName(player->moves[sScreen.moveSlot]));
    str = StringAppend(str, sText_Space);
    str = ConvertIntToDecimalStringN(str, player->pp[sScreen.moveSlot], STR_CONV_MODE_LEFT_ALIGN, 2);
    str = StringAppend(str, sText_Slash);
    str = ConvertIntToDecimalStringN(str, CalculatePPWithBonus(player->moves[sScreen.moveSlot], GetMonData(&gParties[B_TRAINER_PLAYER][sScreen.partySlot[gDungeon->playerId] < PARTY_SIZE ? sScreen.partySlot[gDungeon->playerId] : 0], MON_DATA_PP_BONUSES), sScreen.moveSlot), STR_CONV_MODE_LEFT_ALIGN, 2);
    if (sScreen.mode != MODE_ARENA_TRAINER && GetBallToThrow() != ITEM_NONE)
    {
        u32 i, total = 0;
        for (i = 0; i < ARRAY_COUNT(sBallOrder); i++)
            total += CountTotalItemQuantityInBag(sBallOrder[i]);
        str = StringAppend(str, sText_Ball);
        ConvertIntToDecimalStringN(str, total, STR_CONV_MODE_LEFT_ALIGN, 3);
    }
    AddTextPrinterParameterized(WIN_STATUS, FONT_SMALL, gStringVar4, 4, 1, TEXT_SKIP_DRAW, NULL);

    // Segunda linha: o inimigo em foco.
    enemyId = GetFocusEnemy(&inFront);
    str = gStringVar4;
    if (enemyId == DUNGEON_MAX_ACTORS)
    {
        str = StringCopy(str, sText_NoFoeNear);
    }
    else
    {
        const struct DungeonActor *enemy = &gDungeon->actors[enemyId];
        str = StringCopy(str, inFront ? sText_FoeFront : sText_FoeNear);
        str = StringAppend(str, GetSpeciesName(enemy->species));
        str = StringAppend(str, sText_Level);
        str = ConvertIntToDecimalStringN(str, enemy->level, STR_CONV_MODE_LEFT_ALIGN, 3);
        str = StringAppend(str, sText_Hp);
        str = ConvertIntToDecimalStringN(str, enemy->hp, STR_CONV_MODE_LEFT_ALIGN, 3);
        str = StringAppend(str, sText_Slash);
        str = ConvertIntToDecimalStringN(str, enemy->maxHp, STR_CONV_MODE_LEFT_ALIGN, 3);
        AppendStatusTag(str, enemy->status);
    }
    AddTextPrinterParameterized(WIN_STATUS, FONT_SMALL, gStringVar4, 4, 16, TEXT_SKIP_DRAW, NULL);

    // À direita da segunda linha: andar ou rivais restantes.
    str = gStringVar4;
    if (IS_ARENA())
    {
        u32 i, foes = 0;
        for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
        {
            if (gDungeon->actors[i].active && gDungeon->actors[i].side == DUNGEON_SIDE_ENEMY)
                foes++;
        }
        str = StringCopy(str, sText_Foes);
        ConvertIntToDecimalStringN(str, foes, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
    else
    {
        str = StringCopy(str, sText_Floor);
        str = ConvertIntToDecimalStringN(str, sScreen.floor + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        str = StringAppend(str, sText_Slash);
        ConvertIntToDecimalStringN(str, TEST_FLOOR_COUNT, STR_CONV_MODE_LEFT_ALIGN, 1);
    }
    AddTextPrinterParameterized(WIN_STATUS, FONT_SMALL, gStringVar4,
                                GetStringRightAlignXOffset(FONT_SMALL, gStringVar4, 30 * 8 - 4), 16, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_STATUS, COPYWIN_GFX);
}

static void PrintMessage(const u8 *text)
{
    PrintToWindow(WIN_MESSAGE, text);
}

// Texto longo (com \p e \l), escrito letra a letra; A avança. Use com STATE_WAIT_TEXT.
static void PrintLongMessage(const u8 *text)
{
    FillWindowPixelBuffer(WIN_MESSAGE, PIXEL_FILL(1));
    gTextFlags.canABSpeedUpPrint = TRUE;
    gTextFlags.autoScroll = FALSE;
    AddTextPrinterParameterized(WIN_MESSAGE, FONT_NORMAL, text, 4, 1, GetPlayerTextSpeedDelay(), NULL);
    CopyWindowToVram(WIN_MESSAGE, COPYWIN_FULL);
}

static void PrintAttackMessage(const struct DungeonEvent *event)
{
    u8 *str = gStringVar4;
    const struct DungeonActor *actor = &gDungeon->actors[event->actor];

    str = StringCopy(str, GetSpeciesName(actor->species));
    str = StringAppend(str, sText_Used);
    str = StringAppend(str, GetMoveName(event->value2));
    if (event->type == DUNGEON_EVENT_MISSED)
    {
        StringAppend(str, sText_Missed);
    }
    else if (event->type == DUNGEON_EVENT_MOVE_MISSED)
    {
        str = StringAppend(str, sText_Exclaim);
        StringAppend(str, sText_ButMissed);
    }
    else if (event->flags & DUNGEON_EVENT_FLAG_STATUS_MOVE)
    {
        StringAppend(str, sText_Exclaim);
    }
    else if (event->value == 0)
    {
        str = StringAppend(str, sText_Exclaim);
        str = StringAppend(str, sText_NewLine);
        if (event->effectiveness == DUNGEON_EFFECT_IMMUNE)
        {
            str = StringAppend(str, GetSpeciesName(gDungeon->actors[event->target].species));
            StringAppend(str, sText_Immune);
        }
        else
        {
            StringAppend(str, sText_NoEffect);
        }
    }
    else
    {
        str = StringAppend(str, sText_Exclaim);
        if (event->flags & DUNGEON_EVENT_FLAG_CRITICAL)
            str = StringAppend(str, sText_Critical);
        str = StringAppend(str, sText_NewLine);
        if (event->effectiveness == DUNGEON_EFFECT_SUPER)
            str = StringAppend(str, sText_Super);
        else if (event->effectiveness == DUNGEON_EFFECT_NOT_VERY)
            str = StringAppend(str, sText_NotVery);
        str = StringAppend(str, GetSpeciesName(gDungeon->actors[event->target].species));
        str = StringAppend(str, sText_Lost);
        str = ConvertIntToDecimalStringN(str, event->value, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(str, sText_HpDot);
    }
    PrintMessage(gStringVar4);
}

// ---------------------------------------------------------------------------
// Montagem dos andares

static void FinishFloorSetup(void);

static bool32 IsUsableMon(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_HP) > 0;
}

static struct Pokemon *GetEnemyMon(u8 enemySlot)
{
    return &gParties[B_TRAINER_OPPONENT_A + enemySlot / PARTY_SIZE][enemySlot % PARTY_SIZE];
}

// ---- Arena: quantos ficam em campo e reposição

static u8 CountSideActive(bool32 enemy)
{
    u32 i, count = 0;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (gDungeon->actors[i].active && (gDungeon->actors[i].side == DUNGEON_SIDE_ENEMY) == enemy)
            count++;
    }
    return count;
}

static u8 GetPlayerFieldTarget(void)
{
    switch (sScreen.arenaMode)
    {
    case ARENA_MODE_EASY: return 1;
    case ARENA_MODE_HARD: return PARTY_SIZE;
    default:              return 2;
    }
}

static u8 GetEnemyFieldTarget(void)
{
    u8 players;
    switch (sScreen.arenaMode)
    {
    case ARENA_MODE_EASY: return 1;
    case ARENA_MODE_HARD: return DUNGEON_MAX_ACTORS;
    default:
        // Médio: a mesma quantidade que o jogador tem em campo.
        players = CountSideActive(FALSE);
        return players == 0 ? 1 : players;
    }
}

static u8 GetEnemySlotCount(void)
{
    if (sScreen.mode == MODE_ARENA_WILD)
        return WILD_DOUBLE_BATTLE ? 2 : 1;
    if (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
        return PARTY_SIZE * 2;
    return PARTY_SIZE;
}

// Próximo Pokémon do adversário que ainda não entrou, ou NO_ENEMY_SLOT.
static u8 GetNextEnemyReserve(void)
{
    u32 slot;
    for (slot = 0; slot < GetEnemySlotCount(); slot++)
    {
        if (!(sScreen.enemyEntered & (1u << slot)) && IsUsableMon(GetEnemyMon(slot)))
            return slot;
    }
    return NO_ENEMY_SLOT;
}

static u8 GetActorFromPartySlot(u8 slot);

// Próximo Pokémon do time do jogador que pode lutar e não está em campo, ou PARTY_SIZE.
static u8 GetNextPlayerReserve(void)
{
    u32 slot;
    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (IsUsableMon(&gParties[B_TRAINER_PLAYER][slot]) && GetActorFromPartySlot(slot) == DUNGEON_MAX_ACTORS)
            return slot;
    }
    return PARTY_SIZE;
}

static bool32 FindFreeSpot(const s8 (*spots)[2], u32 count, s8 *x, s8 *y)
{
    u32 i, dir;
    for (i = 0; i < count; i++)
    {
        if (Dungeon_GetActorAt(gDungeon, spots[i][0], spots[i][1]) == DUNGEON_MAX_ACTORS)
        {
            *x = spots[i][0];
            *y = spots[i][1];
            return TRUE;
        }
    }
    for (i = 0; i < count; i++)
    {
        for (dir = 0; dir < DUNGEON_DIR_COUNT; dir++)
        {
            s8 nx = spots[i][0] + Dungeon_DirX(dir);
            s8 ny = spots[i][1] + Dungeon_DirY(dir);
            if (Dungeon_GetTile(gDungeon, nx, ny) == DUNGEON_TILE_FLOOR && Dungeon_GetActorAt(gDungeon, nx, ny) == DUNGEON_MAX_ACTORS)
            {
                *x = nx;
                *y = ny;
                return TRUE;
            }
        }
    }
    return FALSE;
}

EWRAM_DATA static u8 sArenaMessage[160] = {0};

static void AppendArenaMessage(const u8 *a, const u8 *b, const u8 *c)
{
    u8 *str = sArenaMessage;
    if (sArenaMessage[0] != EOS)
    {
        str = sArenaMessage + StringLength(sArenaMessage);
        *str++ = CHAR_NEWLINE;
    }
    str = StringCopy(str, a);
    if (b != NULL)
        str = StringAppend(str, b);
    if (c != NULL)
        StringAppend(str, c);
}

// Tira de campo quem desmaiou (guardando o HP no time), passa o controle se o
// jogador caiu e completa os dois lados com a reserva, até o número da dificuldade.
// A mensagem do que mudou fica em sArenaMessage. Devolve TRUE se algo mudou.
static bool32 RefillArena(void)
{
    u32 i;
    bool32 changed = FALSE;
    u8 playerId = gDungeon->playerId;
    s8 x, y;

    sArenaMessage[0] = EOS;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (gDungeon->actors[i].active)
            continue;
        if (sScreen.partySlot[i] < PARTY_SIZE)
        {
            Dungeon_SaveActorToMon(&gDungeon->actors[i], &gParties[B_TRAINER_PLAYER][sScreen.partySlot[i]]);
            sScreen.partySlot[i] = PARTY_SIZE;
        }
        sScreen.enemySlot[i] = NO_ENEMY_SLOT;
    }

    // O jogador caiu: um parceiro em campo assume.
    if (playerId >= DUNGEON_MAX_ACTORS || !gDungeon->actors[playerId].active)
    {
        for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
        {
            if (gDungeon->actors[i].active && gDungeon->actors[i].side == DUNGEON_SIDE_ALLY)
            {
                Dungeon_SwapControl(gDungeon, i);
                AppendArenaMessage(sText_NowControl, GetSpeciesName(gDungeon->actors[i].species), sText_Exclaim);
                changed = TRUE;
                break;
            }
        }
    }

    while (CountSideActive(FALSE) < GetPlayerFieldTarget())
    {
        u8 slot = GetNextPlayerReserve();
        bool32 needsPlayer = (gDungeon->playerId >= DUNGEON_MAX_ACTORS || !gDungeon->actors[gDungeon->playerId].active);
        u8 id;
        if (slot >= PARTY_SIZE || !FindFreeSpot(sArenaPlayerSpots, ARRAY_COUNT(sArenaPlayerSpots), &x, &y))
            break;
        id = Dungeon_AddActorFromMon(gDungeon, &gParties[B_TRAINER_PLAYER][slot], DUNGEON_SIDE_ALLY, x, y);
        if (id >= DUNGEON_MAX_ACTORS)
            break;
        sScreen.partySlot[id] = slot;
        sScreen.enemySlot[id] = NO_ENEMY_SLOT;
        gDungeon->actors[id].facing = DUNGEON_DIR_NORTH;
        if (needsPlayer)
        {
            gDungeon->actors[id].side = DUNGEON_SIDE_PLAYER;
            gDungeon->playerId = id;
        }
        if (sScreen.state != STATE_FADE_IN)
            AppendArenaMessage(sText_GoArena, GetSpeciesName(gDungeon->actors[id].species), sText_Exclaim);
        changed = TRUE;
    }

    while (CountSideActive(TRUE) < GetEnemyFieldTarget())
    {
        u8 slot = GetNextEnemyReserve();
        u8 id;
        struct Pokemon *mon;
        if (slot == NO_ENEMY_SLOT || !FindFreeSpot(sArenaEnemySpots, ARRAY_COUNT(sArenaEnemySpots), &x, &y))
            break;
        mon = GetEnemyMon(slot);
        id = Dungeon_AddActorFromMon(gDungeon, mon, DUNGEON_SIDE_ENEMY, x, y);
        if (id >= DUNGEON_MAX_ACTORS)
            break;
        sScreen.enemyEntered |= 1u << slot;
        sScreen.enemySlot[id] = slot;
        sScreen.partySlot[id] = PARTY_SIZE;
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(GetMonData(mon, MON_DATA_SPECIES)), FLAG_SET_SEEN);
        if (sScreen.state != STATE_FADE_IN)
        {
            if (sScreen.mode == MODE_ARENA_TRAINER)
            {
                u16 trainerId = (slot < PARTY_SIZE) ? TRAINER_BATTLE_PARAM.opponentA : TRAINER_BATTLE_PARAM.opponentB;
                StringCopy(gStringVar1, GetTrainerNameFromId(trainerId));
                StringAppend(gStringVar1, sText_SentOut);
                AppendArenaMessage(gStringVar1, GetSpeciesName(gDungeon->actors[id].species), sText_Exclaim);
            }
            else
            {
                AppendArenaMessage(sText_WildJoined, GetSpeciesName(gDungeon->actors[id].species), sText_Exclaim);
            }
        }
        changed = TRUE;
    }
    return changed;
}

// Arena: o jogador e o adversário entram conforme a dificuldade escolhida em Opções.
static void SetUpArena(void)
{
    u32 i;

    ResetActorSprites();
    Dungeon_LoadFloor(gDungeon, sArenaRows, ARRAY_COUNT(sArenaRows));
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        sScreen.partySlot[i] = PARTY_SIZE;
        sScreen.enemySlot[i] = NO_ENEMY_SLOT;
    }
    sScreen.enemyEntered = 0;
    RefillArena();
    sScreen.moveSlot = 0;
    FinishFloorSetup();
}

static void SetUpFloor(u8 floorId)
{
    const struct DungeonFloorTemplate *floor = &sTestFloors[floorId];
    struct Pokemon *tempMon = AllocZeroed(sizeof(struct Pokemon));
    u32 i;
    u8 id;

    ResetActorSprites();
    Dungeon_LoadFloor(gDungeon, floor->rows, floor->height);
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        sScreen.partySlot[i] = PARTY_SIZE;
        sScreen.enemySlot[i] = NO_ENEMY_SLOT;
    }

    // O Pokémon da frente do time é o jogador; o segundo é o parceiro.
    if (GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        id = Dungeon_AddActorFromMon(gDungeon, &gParties[B_TRAINER_PLAYER][0], DUNGEON_SIDE_PLAYER, floor->playerX, floor->playerY);
        if (id < DUNGEON_MAX_ACTORS)
            sScreen.partySlot[id] = 0;
    }
    else
    {
        CreateRandomMon(tempMon, SPECIES_TREECKO, 5);
        Dungeon_AddActorFromMon(gDungeon, tempMon, DUNGEON_SIDE_PLAYER, floor->playerX, floor->playerY);
    }
    if (GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES) != SPECIES_NONE
     && !GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_IS_EGG)
     && GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP) > 0)
    {
        id = Dungeon_AddActorFromMon(gDungeon, &gParties[B_TRAINER_PLAYER][1], DUNGEON_SIDE_ALLY, floor->playerX + 1, floor->playerY);
        if (id < DUNGEON_MAX_ACTORS)
            sScreen.partySlot[id] = 1;
    }

    for (i = 0; i < ARRAY_COUNT(floor->enemies); i++)
    {
        if (floor->enemies[i].species == SPECIES_NONE)
            continue;
        CreateRandomMon(tempMon, floor->enemies[i].species, floor->enemies[i].level);
        Dungeon_AddActorFromMon(gDungeon, tempMon, DUNGEON_SIDE_ENEMY, floor->enemies[i].x, floor->enemies[i].y);
    }
    Free(tempMon);
    FinishFloorSetup();
}

static void FinishFloorSetup(void)
{
    if (gDungeon->playerId >= DUNGEON_MAX_ACTORS)
    {
        DrawFloor();
        CreateActorSprites();
        PrintStatus();
        return;
    }
    if (sScreen.moveSlot >= DUNGEON_MAX_MOVES || gDungeon->actors[gDungeon->playerId].moves[sScreen.moveSlot] == MOVE_NONE)
        sScreen.moveSlot = 0;

    DrawFloor();
    SnapshotPositions();
    CreateActorSprites();
    PlaceAllActors(STEP_FRAMES);
    sScreen.shownHp = gDungeon->actors[gDungeon->playerId].hp;
    sScreen.shownStatus = gDungeon->actors[gDungeon->playerId].status;
    PrintStatus();
}

// Guarda o HP de volta no time. Quem desmaiou na dungeon volta com 1 HP.
static void SaveHpToParty(void)
{
    u32 i;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        struct Pokemon *mon;
        u16 hp;
        if (sScreen.partySlot[i] >= PARTY_SIZE)
            continue;
        mon = &gParties[B_TRAINER_PLAYER][sScreen.partySlot[i]];
        Dungeon_SaveActorToMon(&gDungeon->actors[i], mon);
        hp = GetMonData(mon, MON_DATA_HP);
        if (hp == 0 && !IS_ARENA()) // na arena, quem desmaiou continua desmaiado
        {
            hp = 1;
            SetMonData(mon, MON_DATA_HP, &hp);
        }
    }
}

// ---------------------------------------------------------------------------
// Laço principal

static void VBlankCB_Dungeon(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Dungeon(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
    DoScheduledBgTilemapCopiesToVram();
}

static void CB2_InitDungeon(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);

    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    SetBgTilemapBuffer(3, sTilemap);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();

    LoadBgTiles(3, sDungeonTilesGfx, sizeof(sDungeonTilesGfx), 0);
    LoadPalette(sDungeonTilesPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);

    PutWindowTilemap(WIN_STATUS);
    PutWindowTilemap(WIN_MESSAGE);
    CopyBgTilemapBufferToVram(0);

    sScreen.floor = 0;
    sScreen.moveSlot = 0;
    sScreen.state = STATE_FADE_IN;
    if (IS_ARENA())
    {
        u8 *str;
        SetUpArena();
        if (gDungeon->playerId >= DUNGEON_MAX_ACTORS)
        {
            // Sem Pokémon que possa lutar: a batalha nem começa.
            gBattleOutcome = B_OUTCOME_RAN;
            PrintMessage(sText_NoMonToFight);
            sScreen.timer = 90;
        }
        else if (sScreen.mode == MODE_ARENA_TRAINER)
        {
            str = StringCopy(gStringVar4, GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA));
            StringAppend(str, sText_WantsToBattle);
        }
        else
        {
            str = StringCopy(gStringVar4, sText_WildA);
            str = StringAppend(str, GetSpeciesName(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES)));
            StringAppend(str, sText_WildAppeared);
        }
        PrintMessage(gStringVar4);
    }
    else
    {
        SetUpFloor(0);
        PrintMessage(sText_Welcome);
    }

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    ShowBg(3);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_Dungeon);
    CreateTask(Task_Dungeon, 0);
    SetMainCallback2(CB2_Dungeon);
}

static bool32 ReadDirection(u8 *dir)
{
    u16 keys = gMain.heldKeys;
    bool32 up = (keys & DPAD_UP) != 0;
    bool32 down = (keys & DPAD_DOWN) != 0;
    bool32 left = (keys & DPAD_LEFT) != 0;
    bool32 right = (keys & DPAD_RIGHT) != 0;

    if (up && right)        *dir = DUNGEON_DIR_NORTHEAST;
    else if (up && left)    *dir = DUNGEON_DIR_NORTHWEST;
    else if (down && right) *dir = DUNGEON_DIR_SOUTHEAST;
    else if (down && left)  *dir = DUNGEON_DIR_SOUTHWEST;
    else if (up)            *dir = DUNGEON_DIR_NORTH;
    else if (down)          *dir = DUNGEON_DIR_SOUTH;
    else if (left)          *dir = DUNGEON_DIR_WEST;
    else if (right)         *dir = DUNGEON_DIR_EAST;
    else                    return FALSE;
    return TRUE;
}

static void StartTurn(const struct DungeonAction *action)
{
    u32 i;

    SnapshotPositions();
    sScreen.outcome = Dungeon_DoTurn(gDungeon, action);
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (gDungeon->actors[i].x != sScreen.fromX[i] || gDungeon->actors[i].y != sScreen.fromY[i])
            SetActorAnim(i, TRUE);
        else
            SetActorAnim(i, FALSE);
    }
    sScreen.timer = 0;
    sScreen.state = STATE_ANIM_STEP;
}

// ---------------------------------------------------------------------------
// Janela de menu do tamanho da lista

static u8 OpenMenuWindow(u8 left, u8 width, u8 itemCount)
{
    struct WindowTemplate template =
    {
        .bg = 0,
        .tilemapLeft = left,
        .tilemapTop = 16 - itemCount * 2,
        .width = width,
        .height = itemCount * 2,
        .paletteNum = 15,
        .baseBlock = MENU_BASE_BLOCK,
    };
    sScreen.menuWindowId = AddWindow(&template);
    FillWindowPixelBuffer(sScreen.menuWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sScreen.menuWindowId);
    return sScreen.menuWindowId;
}

static void CloseMenuWindow(void)
{
    if (sScreen.menuWindowId == WINDOW_NONE)
        return;
    ClearWindowTilemap(sScreen.menuWindowId);
    CopyWindowToVram(sScreen.menuWindowId, COPYWIN_MAP);
    RemoveWindow(sScreen.menuWindowId);
    sScreen.menuWindowId = WINDOW_NONE;
}

// ---------------------------------------------------------------------------
// Menu de bolas

static bool32 HasWildMonInFront(void)
{
    struct DungeonActor *player = &gDungeon->actors[gDungeon->playerId];
    u8 targetId;

    if (!Dungeon_CanStep(gDungeon, player->x, player->y, player->facing))
        return FALSE;
    targetId = Dungeon_GetActorAt(gDungeon, player->x + Dungeon_DirX(player->facing), player->y + Dungeon_DirY(player->facing));
    return targetId != DUNGEON_MAX_ACTORS && gDungeon->actors[targetId].side == DUNGEON_SIDE_ENEMY;
}

static void CloseBallMenu(void)
{
    CloseMenuWindow();
    sScreen.state = STATE_INPUT;
}

static void OpenBallMenu(void)
{
    u32 i;
    u8 *str;

    if (sScreen.mode == MODE_ARENA_TRAINER)
    {
        PlaySE(SE_FAILURE);
        PrintMessage(sText_NotYours);
        return;
    }
    if (GetBallToThrow() == ITEM_NONE)
    {
        PlaySE(SE_FAILURE);
        PrintMessage(sText_NoBalls);
        return;
    }
    // Sem inimigo na casa da frente, nem abre: a bola não se perde à toa.
    if (!HasWildMonInFront())
    {
        PlaySE(SE_FAILURE);
        PrintMessage(sText_NoTarget);
        return;
    }

    sScreen.menuBallCount = 0;
    for (i = 0; i < ARRAY_COUNT(sBallOrder); i++)
    {
        if (CheckBagHasItem(sBallOrder[i], 1))
            sScreen.menuBalls[sScreen.menuBallCount++] = sBallOrder[i];
    }
    if (sScreen.menuCursor >= sScreen.menuBallCount)
        sScreen.menuCursor = 0;

    OpenMenuWindow(17, 12, sScreen.menuBallCount);
    for (i = 0; i < sScreen.menuBallCount; i++)
    {
        str = StringCopy(gStringVar4, GetItemName(sScreen.menuBalls[i]));
        str = StringAppend(str, sText_Times);
        ConvertIntToDecimalStringN(str, CountTotalItemQuantityInBag(sScreen.menuBalls[i]), STR_CONV_MODE_LEFT_ALIGN, 3);
        AddTextPrinterParameterized(sScreen.menuWindowId, FONT_NORMAL, gStringVar4, 8, i * 16 + 1, TEXT_SKIP_DRAW, NULL);
    }
    InitMenuInUpperLeftCornerNormal(sScreen.menuWindowId, sScreen.menuBallCount, sScreen.menuCursor);
    CopyWindowToVram(sScreen.menuWindowId, COPYWIN_FULL);
    PrintMessage(sText_ChooseBall);
    PlaySE(SE_SELECT);
    sScreen.state = STATE_BALL_MENU;
}

static void HandleBallMenuInput(void)
{
    s8 choice;
    struct DungeonAction action = {0};

    if (JOY_NEW(L_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBallMenu();
        return;
    }
    choice = Menu_ProcessInput();
    if (choice == MENU_NOTHING_CHOSEN)
        return;
    CloseBallMenu();
    if (choice == MENU_B_PRESSED)
        return;

    sScreen.menuCursor = choice;
    RemoveBagItem(sScreen.menuBalls[choice], 1);
    PlaySE(SE_BALL_THROW);
    action.type = DUNGEON_ACTION_THROW_BALL;
    action.dir = gDungeon->actors[gDungeon->playerId].facing;
    action.item = sScreen.menuBalls[choice];
    StartTurn(&action);
}

// ---------------------------------------------------------------------------
// Menu da dungeon (START) e troca de Pokémon

enum
{
    DUNGEON_MENU_SWAP,
    DUNGEON_MENU_EXIT,
    DUNGEON_MENU_BACK,
    DUNGEON_MENU_COUNT,
};

static void OpenDungeonMenu(void)
{
    u8 windowId = OpenMenuWindow(17, 12, DUNGEON_MENU_COUNT);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, sText_MenuSwap, 8, 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, IS_ARENA() ? sText_MenuFlee : sText_MenuExit, 8, 17, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, sText_MenuBack, 8, 33, TEXT_SKIP_DRAW, NULL);
    InitMenuInUpperLeftCornerNormal(windowId, DUNGEON_MENU_COUNT, 0);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    PlaySE(SE_SELECT);
    sScreen.state = STATE_DUNGEON_MENU;
}

// Ator em campo que veio do espaço `slot` do time, ou DUNGEON_MAX_ACTORS.
static u8 GetActorFromPartySlot(u8 slot)
{
    u32 i;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (gDungeon->actors[i].active && sScreen.partySlot[i] == slot)
            return i;
    }
    return DUNGEON_MAX_ACTORS;
}

static void OpenPartyMenu(void)
{
    u8 playerSlot = sScreen.partySlot[gDungeon->playerId];
    u32 i;

    sScreen.menuSlotCount = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u8 actorId = GetActorFromPartySlot(i);
        u16 hp = (actorId != DUNGEON_MAX_ACTORS) ? gDungeon->actors[actorId].hp : GetMonData(mon, MON_DATA_HP);

        if (i == playerSlot || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(mon, MON_DATA_IS_EGG) || hp == 0)
            continue;
        sScreen.menuSlots[sScreen.menuSlotCount++] = i;
    }
    if (sScreen.menuSlotCount == 0)
    {
        PlaySE(SE_FAILURE);
        PrintMessage(sText_NoOtherMon);
        sScreen.state = STATE_INPUT;
        return;
    }

    OpenMenuWindow(2, 26, sScreen.menuSlotCount);
    for (i = 0; i < sScreen.menuSlotCount; i++)
    {
        u8 slot = sScreen.menuSlots[i];
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        u8 actorId = GetActorFromPartySlot(slot);
        u16 hp = (actorId != DUNGEON_MAX_ACTORS) ? gDungeon->actors[actorId].hp : GetMonData(mon, MON_DATA_HP);
        u8 *str = StringCopy(gStringVar4, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));

        str = StringAppend(str, sText_Level);
        str = ConvertIntToDecimalStringN(str, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        str = StringAppend(str, sText_Hp);
        str = ConvertIntToDecimalStringN(str, hp, STR_CONV_MODE_LEFT_ALIGN, 3);
        str = StringAppend(str, sText_Slash);
        str = ConvertIntToDecimalStringN(str, GetMonData(mon, MON_DATA_MAX_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
        if (actorId != DUNGEON_MAX_ACTORS)
            StringAppend(str, sText_Partner);
        AddTextPrinterParameterized(sScreen.menuWindowId, FONT_NORMAL, gStringVar4, 8, i * 16 + 1, TEXT_SKIP_DRAW, NULL);
    }
    InitMenuInUpperLeftCornerNormal(sScreen.menuWindowId, sScreen.menuSlotCount, 0);
    CopyWindowToVram(sScreen.menuWindowId, COPYWIN_FULL);
    PrintMessage(sText_ChooseMon);
    sScreen.state = STATE_PARTY_MENU;
}

static void HandleDungeonMenuInput(void)
{
    s8 choice;

    if (JOY_NEW(START_BUTTON))
    {
        CloseMenuWindow();
        sScreen.state = STATE_INPUT;
        return;
    }
    choice = Menu_ProcessInput();
    if (choice == MENU_NOTHING_CHOSEN)
        return;
    CloseMenuWindow();
    switch (choice)
    {
    case DUNGEON_MENU_SWAP:
        OpenPartyMenu();
        break;
    case DUNGEON_MENU_EXIT:
        if (sScreen.mode == MODE_ARENA_TRAINER)
        {
            PlaySE(SE_FAILURE);
            PrintMessage(sText_CantFlee);
            sScreen.state = STATE_INPUT;
        }
        else if (sScreen.mode == MODE_ARENA_WILD)
        {
            gBattleOutcome = B_OUTCOME_RAN;
            PlaySE(SE_FLEE);
            PrintMessage(sText_Fled);
            sScreen.timer = 40;
            sScreen.state = STATE_EXIT_MESSAGE;
        }
        else
        {
            sScreen.state = STATE_EXIT_FADE;
        }
        break;
    default:
        sScreen.state = STATE_INPUT;
        break;
    }
}

// Troca o Pokémon controlado pelo do espaço `slot` do time. Se ele já está em campo
// como parceiro, os dois trocam de papel; senão, o atual volta para a bola.
static void SwapToPartySlot(u8 slot)
{
    u8 playerId = gDungeon->playerId;
    u8 fieldActor = GetActorFromPartySlot(slot);
    u8 *str;

    if (fieldActor != DUNGEON_MAX_ACTORS)
    {
        Dungeon_SwapControl(gDungeon, fieldActor);
        str = StringCopy(gStringVar4, sText_NowControl);
        str = StringAppend(str, GetSpeciesName(gDungeon->actors[fieldActor].species));
        StringAppend(str, sText_Exclaim);
    }
    else
    {
        u16 oldSpeciesFull = gDungeon->actors[playerId].species;
        // Guarda HP, PP e status de quem sai antes de trocar os dados do ator.
        if (sScreen.partySlot[playerId] < PARTY_SIZE)
            Dungeon_SaveActorToMon(&gDungeon->actors[playerId], &gParties[B_TRAINER_PLAYER][sScreen.partySlot[playerId]]);
        Dungeon_ReplaceActorFromMon(gDungeon, playerId, &gParties[B_TRAINER_PLAYER][slot]);
        sScreen.partySlot[playerId] = slot;
        str = StringCopy(gStringVar4, sText_ComeBack);
        str = StringAppend(str, GetSpeciesName(oldSpeciesFull));
        str = StringAppend(str, sText_Go);
        str = StringAppend(str, GetSpeciesName(gDungeon->actors[playerId].species));
        StringAppend(str, sText_Exclaim);
    }

    sScreen.moveSlot = 0;
    ResetActorSprites();
    CreateActorSprites();
    SnapshotPositions();
    PlaceAllActors(STEP_FRAMES);
    sScreen.shownHp = gDungeon->actors[gDungeon->playerId].hp;
    sScreen.shownStatus = gDungeon->actors[gDungeon->playerId].status;
    PrintMessage(gStringVar4); // antes do status: os dois montam o texto em gStringVar4
    PrintStatus();
    PlaySE(SE_BALL_OPEN);
    sScreen.timer = 30;
    sScreen.state = STATE_SWAP_WAIT;
}

static void HandlePartyMenuInput(void)
{
    s8 choice = Menu_ProcessInput();

    if (choice == MENU_NOTHING_CHOSEN)
        return;
    CloseMenuWindow();
    if (choice == MENU_B_PRESSED)
    {
        sScreen.state = STATE_INPUT;
        return;
    }
    SwapToPartySlot(sScreen.menuSlots[choice]);
}

// Ataca na direção `dir` com o golpe escolhido. Sem PP nele, avisa e não gasta
// o turno (a não ser que todos estejam sem PP: aí o motor usa Struggle).
static void TryAttack(u8 dir)
{
    struct DungeonActor *player = &gDungeon->actors[gDungeon->playerId];
    struct DungeonAction action = {0};

    if (player->pp[sScreen.moveSlot] == 0
     && (player->pp[0] | player->pp[1] | player->pp[2] | player->pp[3]) != 0)
    {
        u8 *str = StringCopy(gStringVar4, sText_NoPp);
        str = StringAppend(str, GetMoveName(player->moves[sScreen.moveSlot]));
        StringAppend(str, sText_Exclaim);
        PlaySE(SE_FAILURE);
        PrintMessage(gStringVar4);
        return;
    }
    player->facing = dir;
    action.type = DUNGEON_ACTION_ATTACK;
    action.dir = dir;
    action.moveSlot = sScreen.moveSlot;
    StartTurn(&action);
}

static void HandleInput(void)
{
    struct DungeonActor *player = &gDungeon->actors[gDungeon->playerId];
    struct DungeonAction action = {0};
    u8 dir;

    if (JOY_NEW(START_BUTTON))
    {
        OpenDungeonMenu();
        return;
    }
    if (JOY_NEW(R_BUTTON))
    {
        u32 i;
        for (i = 1; i <= DUNGEON_MAX_MOVES; i++)
        {
            u8 slot = (sScreen.moveSlot + i) % DUNGEON_MAX_MOVES;
            if (player->moves[slot] != MOVE_NONE)
            {
                sScreen.moveSlot = slot;
                break;
            }
        }
        PlaySE(SE_SELECT);
        PrintStatus();
        return;
    }
    if (JOY_NEW(L_BUTTON))
    {
        OpenBallMenu();
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        TryAttack(player->facing);
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        action.type = DUNGEON_ACTION_WAIT;
        StartTurn(&action);
        return;
    }
    if (ReadDirection(&dir))
    {
        if (JOY_HELD(B_BUTTON))
        {
            player->facing = dir;
            SetActorAnim(gDungeon->playerId, FALSE);
            return;
        }
        // Andar contra um inimigo colado ataca ele com o golpe escolhido.
        if (Dungeon_CanStep(gDungeon, player->x, player->y, dir))
        {
            u8 target = Dungeon_GetActorAt(gDungeon, player->x + Dungeon_DirX(dir), player->y + Dungeon_DirY(dir));
            if (target != DUNGEON_MAX_ACTORS && gDungeon->actors[target].side == DUNGEON_SIDE_ENEMY)
            {
                TryAttack(dir);
                return;
            }
        }
        action.type = DUNGEON_ACTION_MOVE;
        action.dir = dir;
        StartTurn(&action);
    }
}

static void FlashActor(void)
{
    u8 actorId = sScreen.flashActor;
    if (actorId >= DUNGEON_MAX_ACTORS || sScreen.spriteIds[actorId] == SPRITE_NONE)
        return;
    gSprites[sScreen.spriteIds[actorId]].invisible = (sScreen.timer & 4) != 0 && sScreen.timer > 0;
}

// Cria o Pokémon capturado com o nível e o HP que ele tinha na dungeon e entrega
// ao jogador (time ou PC), marcando visto e capturado na Pokédex.
static void GiveCaughtMon(const struct DungeonEvent *event)
{
    const struct DungeonActor *caught = &gDungeon->actors[event->target];
    struct Pokemon *mon = AllocZeroed(sizeof(struct Pokemon));
    enum PokeBall ball = ItemIdToBallId(event->value2);
    u16 hp = caught->hp;
    u8 result;
    u8 *str;

    if (sScreen.enemySlot[event->target] != NO_ENEMY_SLOT)
        CopyMon(mon, GetEnemyMon(sScreen.enemySlot[event->target]), sizeof(struct Pokemon));
    else
        CreateRandomMon(mon, caught->species, caught->level);
    sScreen.caught = TRUE;
    gBattleResults.caughtMonSpecies = caught->species;
    gBattleResults.caughtMonBall = ball;
    if (hp > GetMonData(mon, MON_DATA_MAX_HP))
        hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_POKEBALL, &ball);
    result = GiveCapturedMonToPlayer(mon);
    if (result != MON_CANT_GIVE)
    {
        HandleSetPokedexFlagFromMon(mon, FLAG_SET_SEEN);
        HandleSetPokedexFlagFromMon(mon, FLAG_SET_CAUGHT);
    }
    CalculatePlayerPartyCount();
    Free(mon);

    str = StringCopy(gStringVar4, sText_Gotcha);
    str = StringAppend(str, GetSpeciesName(caught->species));
    str = StringAppend(str, sText_WasCaught);
    if (result == MON_GIVEN_TO_PARTY)
        StringAppend(str, sText_ToParty);
    else if (result == MON_GIVEN_TO_PC)
        StringAppend(str, sText_ToPc);
    else
        StringAppend(str, sText_NoRoom);
    PrintMessage(gStringVar4);
}

// ---------------------------------------------------------------------------
// XP, nível e golpes novos

// Quem derrotou ganha o XP inteiro; os outros do time em campo ganham metade.
static bool32 QueueExpForDefeat(const struct DungeonEvent *event)
{
    const struct DungeonActor *defeated = &gDungeon->actors[event->actor];
    u32 i, exp;
    bool32 queued = FALSE;

    if (defeated->side != DUNGEON_SIDE_ENEMY)
        return FALSE;
    exp = Dungeon_CalcExpYield(defeated);
    if (sScreen.mode == MODE_ARENA_TRAINER)
        exp = exp * 3 / 2; // como nas batalhas contra treinador
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        const struct DungeonActor *actor = &gDungeon->actors[i];
        u32 share;
        if (!actor->active || actor->side == DUNGEON_SIDE_ENEMY || sScreen.partySlot[i] >= PARTY_SIZE)
            continue;
        if (event->target < DUNGEON_MAX_ACTORS)
            share = (i == event->target) ? exp : exp / 2;
        else
            share = (i == gDungeon->playerId) ? exp : exp / 2; // derrotado por veneno ou queimadura
        if (share == 0)
            share = 1;
        sScreen.expQueue[i] += share;
        queued = TRUE;
    }
    return queued;
}

static struct Pokemon *GetActorMon(u8 actorId)
{
    return &gParties[B_TRAINER_PLAYER][sScreen.partySlot[actorId]];
}

// Relê o Pokémon do time (depois de subir de nível ou aprender golpe), mantendo
// os estágios de atributo que ele tinha na dungeon.
static void RefreshActorFromParty(u8 actorId)
{
    s8 stages[DUNGEON_STAT_COUNT];
    memcpy(stages, gDungeon->actors[actorId].stages, sizeof(stages));
    Dungeon_ReplaceActorFromMon(gDungeon, actorId, GetActorMon(actorId));
    memcpy(gDungeon->actors[actorId].stages, stages, sizeof(stages));
    if (actorId == gDungeon->playerId)
    {
        sScreen.shownHp = gDungeon->actors[actorId].hp;
        sScreen.shownStatus = gDungeon->actors[actorId].status;
        if (gDungeon->actors[actorId].moves[sScreen.moveSlot] == MOVE_NONE)
            sScreen.moveSlot = 0;
    }
}

static void WaitThen(u8 frames, u8 nextState)
{
    sScreen.timer = frames;
    sScreen.afterWait = nextState;
    sScreen.state = STATE_WAIT_MESSAGE;
}

static void OpenLearnMenu(void)
{
    struct Pokemon *mon = GetActorMon(sScreen.expActor);
    u8 windowId = OpenMenuWindow(17, 12, MAX_MON_MOVES + 1);
    u8 *str;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        AddTextPrinterParameterized(windowId, FONT_NORMAL, GetMoveName(GetMonData(mon, MON_DATA_MOVE1 + i)), 8, i * 16 + 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, sText_KeepMoves, 8, MAX_MON_MOVES * 16 + 1, TEXT_SKIP_DRAW, NULL);
    InitMenuInUpperLeftCornerNormal(windowId, MAX_MON_MOVES + 1, 0);
    CopyWindowToVram(windowId, COPYWIN_FULL);

    str = StringCopy(gStringVar4, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    str = StringAppend(str, sText_WantsLearn);
    str = StringAppend(str, GetMoveName(sScreen.moveToLearn));
    StringAppend(str, sText_ForgetWhich);
    PrintMessage(gStringVar4);
    sScreen.state = STATE_LEARN_MENU;
}

static void HandleLearnMenuInput(void)
{
    struct Pokemon *mon = GetActorMon(sScreen.expActor);
    const u8 *name = GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES));
    s8 choice = Menu_ProcessInput();
    u8 *str;

    if (choice == MENU_NOTHING_CHOSEN)
        return;
    CloseMenuWindow();
    if (choice >= 0 && choice < MAX_MON_MOVES)
    {
        u16 oldMove = GetMonData(mon, MON_DATA_MOVE1 + choice);
        SetMonMoveSlot(mon, sScreen.moveToLearn, choice);
        RefreshActorFromParty(sScreen.expActor);
        str = StringCopy(gStringVar4, name);
        str = StringAppend(str, sText_Forgot);
        str = StringAppend(str, GetMoveName(oldMove));
        str = StringAppend(str, sText_AndLearned);
        str = StringAppend(str, GetMoveName(sScreen.moveToLearn));
        StringAppend(str, sText_Exclaim);
        PlaySE(SE_SUCCESS);
    }
    else
    {
        str = StringCopy(gStringVar4, name);
        str = StringAppend(str, sText_StayedWithout);
        str = StringAppend(str, GetMoveName(sScreen.moveToLearn));
        StringAppend(str, sText_Exclaim);
    }
    PrintMessage(gStringVar4);
    PrintStatus();
    sScreen.expStep = EXP_STEP_LEARN;
    WaitThen(40, STATE_EXP);
}

// Entrega o XP da fila, um ator de cada vez: mensagem de XP, cada nível ganho
// e os golpes daquele nível (aprende direto ou pergunta qual esquecer).
static void ProcessExp(void)
{
    struct Pokemon *mon;
    u8 *str;

    switch (sScreen.expStep)
    {
    case EXP_STEP_PICK:
    {
        u32 i, exp;

        for (i = sScreen.expActor; i < DUNGEON_MAX_ACTORS; i++)
        {
            if (sScreen.expQueue[i] > 0 && gDungeon->actors[i].active)
                break;
            sScreen.expQueue[i] = 0;
        }
        if (i >= DUNGEON_MAX_ACTORS)
        {
            sScreen.state = STATE_EVENTS;
            return;
        }
        sScreen.expActor = i;
        mon = GetActorMon(i);
        Dungeon_SaveActorToMon(&gDungeon->actors[i], mon);
        exp = GetMonData(mon, MON_DATA_EXP) + sScreen.expQueue[i];
        SetMonData(mon, MON_DATA_EXP, &exp);

        str = StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[i].species));
        str = StringAppend(str, sText_Gained);
        str = ConvertIntToDecimalStringN(str, sScreen.expQueue[i], STR_CONV_MODE_LEFT_ALIGN, 5);
        StringAppend(str, sText_ExpDot);
        PrintMessage(gStringVar4);
        sScreen.expQueue[i] = 0;
        sScreen.expStep = EXP_STEP_LEVEL;
        WaitThen(30, STATE_EXP);
        break;
    }
    case EXP_STEP_LEVEL:
        mon = GetActorMon(sScreen.expActor);
        if (!TryIncrementMonLevel(mon))
        {
            sScreen.expStep = EXP_STEP_PICK;
            break;
        }
        CalculateMonStats(mon);
        sScreen.leveledUpMask |= 1u << sScreen.partySlot[sScreen.expActor];
        RefreshActorFromParty(sScreen.expActor);
        PrintStatus();
        str = StringCopy(gStringVar4, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
        str = StringAppend(str, sText_GrewTo);
        str = ConvertIntToDecimalStringN(str, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(str, sText_Exclaim);
        PrintMessage(gStringVar4);
        PlayFanfare(MUS_LEVEL_UP);
        sScreen.learnFirst = TRUE;
        sScreen.expStep = EXP_STEP_LEARN;
        WaitThen(60, STATE_EXP);
        break;
    case EXP_STEP_LEARN:
    {
        u32 result;

        mon = GetActorMon(sScreen.expActor);
        result = MonTryLearningNewMove(mon, sScreen.learnFirst);
        sScreen.learnFirst = FALSE;
        if (result == MOVE_NONE)
        {
            sScreen.expStep = EXP_STEP_LEVEL;
        }
        else if (result == MON_HAS_MAX_MOVES)
        {
            sScreen.moveToLearn = gMoveToLearn;
            OpenLearnMenu();
        }
        else if (result != MON_ALREADY_KNOWS_MOVE)
        {
            RefreshActorFromParty(sScreen.expActor);
            PrintStatus();
            str = StringCopy(gStringVar4, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
            str = StringAppend(str, sText_Learned);
            str = StringAppend(str, GetMoveName(result));
            StringAppend(str, sText_Exclaim);
            PrintMessage(gStringVar4);
            PlaySE(SE_SUCCESS);
            WaitThen(40, STATE_EXP);
        }
        break;
    }
    }
}

// Ao sair da dungeon, evolui (um por vez) quem subiu de nível e pode evoluir.
static void CB2_DungeonEvolutions(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        bool32 canStopEvo = TRUE;
        enum Species target;

        if (!(sScreen.leveledUpMask & (1u << i)))
            continue;
        sScreen.leveledUpMask &= ~(1u << i);
        target = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO);
        if (target != SPECIES_NONE)
        {
            GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, DO_EVO);
            gCB2_AfterEvolution = CB2_DungeonEvolutions;
            BeginEvolutionScene(mon, target, canStopEvo, i);
            return;
        }
    }
    SetMainCallback2(sScreen.returnCallback);
}


// ---------------------------------------------------------------------------
// Investida: quem ataca avança alguns pixels na direção do golpe e volta,
// antes da mensagem. Deixa claro quem atacou e para onde.

static bool32 IsLungeEvent(const struct DungeonEvent *event)
{
    return event->type == DUNGEON_EVENT_ATTACK || event->type == DUNGEON_EVENT_MISSED
        || event->type == DUNGEON_EVENT_MOVE_MISSED;
}

static bool32 StartLunge(const struct DungeonEvent *event)
{
    const struct DungeonActor *actor;
    if (event->actor >= DUNGEON_MAX_ACTORS || sScreen.spriteIds[event->actor] == SPRITE_NONE
     || gSprites[sScreen.spriteIds[event->actor]].invisible)
        return FALSE;
    actor = &gDungeon->actors[event->actor];
    sScreen.lungeActor = event->actor;
    sScreen.lungeDx = Dungeon_DirX(actor->facing);
    sScreen.lungeDy = Dungeon_DirY(actor->facing);
    SetActorAnim(event->actor, FALSE);
    sScreen.timer = 0;
    sScreen.state = STATE_LUNGE;
    return TRUE;
}

static void UpdateLunge(void)
{
    struct Sprite *sprite;
    s32 offset;
    u8 t = ++sScreen.timer;

    if (sScreen.spriteIds[sScreen.lungeActor] == SPRITE_NONE)
    {
        sScreen.state = STATE_EVENTS;
        return;
    }
    sprite = &gSprites[sScreen.spriteIds[sScreen.lungeActor]];
    // Vai rápido (4 quadros, até 10 pixels) e volta devagar.
    if (t <= 4)
        offset = t * 10 / 4;
    else if (t < LUNGE_FRAMES)
        offset = 10 - (t - 4) * 10 / (LUNGE_FRAMES - 4);
    else
        offset = 0;
    sprite->x2 = sScreen.lungeDx * offset;
    sprite->y2 = sScreen.lungeDy * offset;
    if (t == 4)
        PlaySE(SE_M_TAIL_WHIP);
    if (t >= LUNGE_FRAMES)
    {
        sprite->x2 = 0;
        sprite->y2 = 0;
        sScreen.state = STATE_EVENTS;
    }
}

static void ProcessNextEvent(void)
{
    const struct DungeonEvent *event;

    if (sScreen.eventIndex >= gDungeon->eventCount)
    {
        sScreen.state = STATE_AFTER_TURN;
        return;
    }
    event = &gDungeon->events[sScreen.eventIndex++];
    if (!sScreen.lungeDone && IsLungeEvent(event) && StartLunge(event))
    {
        sScreen.lungeDone = TRUE;
        sScreen.eventIndex--; // mostra o mesmo evento depois da investida
        return;
    }
    sScreen.lungeDone = FALSE;
    sScreen.flashActor = DUNGEON_MAX_ACTORS;
    sScreen.afterWait = STATE_EVENTS;
    switch (event->type)
    {
    case DUNGEON_EVENT_ATTACK:
        PrintAttackMessage(event);
        if (event->target == gDungeon->playerId)
            sScreen.shownHp = (event->value >= sScreen.shownHp) ? 0 : sScreen.shownHp - event->value;
        if (event->value > 0)
        {
            sScreen.flashActor = event->target;
            PlaySE(SE_EFFECTIVE);
        }
        sScreen.timer = 32;
        sScreen.state = STATE_WAIT_MESSAGE;
        PrintStatus();
        break;
    case DUNGEON_EVENT_MISSED:
        if (event->actor == gDungeon->playerId)
        {
            PrintAttackMessage(event);
            sScreen.timer = 16;
            sScreen.state = STATE_WAIT_MESSAGE;
        }
        break;
    case DUNGEON_EVENT_FAINTED:
        StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->actor].species));
        if (IS_ARENA() && gDungeon->actors[event->actor].side != DUNGEON_SIDE_ENEMY)
            StringAppend(gStringVar4, sText_FaintedArena);
        else if (event->actor == gDungeon->playerId)
            StringAppend(gStringVar4, sText_PlayerFainted);
        else
            StringAppend(gStringVar4, sText_Defeated);
        PrintMessage(gStringVar4);
        if (sScreen.spriteIds[event->actor] != SPRITE_NONE)
        {
            DestroySprite(&gSprites[sScreen.spriteIds[event->actor]]);
            sScreen.spriteIds[event->actor] = SPRITE_NONE;
        }
        if (QueueExpForDefeat(event))
        {
            sScreen.expActor = 0;
            sScreen.expStep = EXP_STEP_PICK;
            sScreen.afterWait = STATE_EXP;
        }
        sScreen.timer = 24;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    case DUNGEON_EVENT_CAUGHT:
        GiveCaughtMon(event);
        if (sScreen.spriteIds[event->target] != SPRITE_NONE)
        {
            DestroySprite(&gSprites[sScreen.spriteIds[event->target]]);
            sScreen.spriteIds[event->target] = SPRITE_NONE;
        }
        PlaySE(SE_SUCCESS);
        sScreen.timer = 60;
        sScreen.state = STATE_WAIT_MESSAGE;
        PrintStatus();
        break;
    case DUNGEON_EVENT_BALL_FAILED:
        StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->target].species));
        StringAppend(gStringVar4, sText_BrokeFree);
        PrintMessage(gStringVar4);
        PlaySE(SE_BALL_OPEN);
        sScreen.flashActor = event->target;
        sScreen.timer = 30;
        sScreen.state = STATE_WAIT_MESSAGE;
        PrintStatus();
        break;
    case DUNGEON_EVENT_BALL_MISSED:
        PrintMessage(sText_BallLost);
        sScreen.timer = 24;
        sScreen.state = STATE_WAIT_MESSAGE;
        PrintStatus();
        break;
    case DUNGEON_EVENT_MOVE_MISSED:
        PrintAttackMessage(event);
        sScreen.timer = 24;
        sScreen.state = STATE_WAIT_MESSAGE;
        PrintStatus();
        break;
    case DUNGEON_EVENT_NO_EFFECT:
        PrintMessage(sText_NoEffect);
        sScreen.timer = 20;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    case DUNGEON_EVENT_STAT_CHANGE:
    case DUNGEON_EVENT_STAT_LIMIT:
    {
        u8 *str = StringCopy(gStringVar4, sStatNames[event->value]);
        s16 delta = (s16)event->value2;
        str = StringAppend(str, sText_Of);
        str = StringAppend(str, GetSpeciesName(gDungeon->actors[event->target].species));
        if (event->type == DUNGEON_EVENT_STAT_LIMIT)
            StringAppend(str, sText_AtLimit);
        else if (delta <= -2)
            StringAppend(str, sText_FellHarsh);
        else if (delta < 0)
            StringAppend(str, sText_Fell);
        else if (delta >= 2)
            StringAppend(str, sText_RoseSharp);
        else
            StringAppend(str, sText_Rose);
        PrintMessage(gStringVar4);
        PlaySE(delta < 0 ? SE_M_STAT_DECREASE : SE_M_STAT_INCREASE);
        sScreen.timer = 24;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    }
    case DUNGEON_EVENT_STATUS:
    {
        static const u8 *const statusTexts[] = { NULL, sText_Poisoned, sText_Burned, sText_Paralyzed, sText_FellAsleep };
        u8 *str = StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->target].species));
        if (event->value < ARRAY_COUNT(statusTexts) && statusTexts[event->value] != NULL)
            StringAppend(str, statusTexts[event->value]);
        if (event->target == gDungeon->playerId)
            sScreen.shownStatus = event->value;
        PrintMessage(gStringVar4);
        PrintStatus();
        sScreen.timer = 30;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    }
    case DUNGEON_EVENT_STATUS_DAMAGE:
    {
        u8 *str = StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->target].species));
        str = StringAppend(str, sText_Lost);
        str = ConvertIntToDecimalStringN(str, event->value, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(str, event->value2 == DUNGEON_STATUS_BURN ? sText_ByBurn : sText_ByPoison);
        if (event->target == gDungeon->playerId)
            sScreen.shownHp = (event->value >= sScreen.shownHp) ? 0 : sScreen.shownHp - event->value;
        PrintMessage(gStringVar4);
        PrintStatus();
        sScreen.flashActor = event->target;
        sScreen.timer = 24;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    }
    case DUNGEON_EVENT_ASLEEP:
    case DUNGEON_EVENT_WOKE_UP:
    case DUNGEON_EVENT_PARALYZED:
    {
        u8 *str = StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->actor].species));
        if (event->type == DUNGEON_EVENT_ASLEEP)
            StringAppend(str, sText_IsAsleep);
        else if (event->type == DUNGEON_EVENT_WOKE_UP)
        {
            StringAppend(str, sText_WokeUp);
            if (event->actor == gDungeon->playerId)
                sScreen.shownStatus = DUNGEON_STATUS_NONE;
        }
        else
            StringAppend(str, sText_FullyParalyzed);
        PrintMessage(gStringVar4);
        PrintStatus();
        sScreen.timer = 20;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    }
    case DUNGEON_EVENT_HEALED:
    {
        u8 *str = StringCopy(gStringVar4, GetSpeciesName(gDungeon->actors[event->actor].species));
        str = StringAppend(str, sText_Recovered);
        str = ConvertIntToDecimalStringN(str, event->value, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(str, sText_HpDot);
        if (event->actor == gDungeon->playerId)
            sScreen.shownHp += event->value;
        PrintMessage(gStringVar4);
        PrintStatus();
        sScreen.timer = 20;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    }
    case DUNGEON_EVENT_STAIRS:
        PrintMessage(sText_Stairs);
        PlaySE(SE_EXIT);
        sScreen.timer = 40;
        sScreen.state = STATE_WAIT_MESSAGE;
        break;
    default:
        break;
    }
}

// ---------------------------------------------------------------------------
// Fim de turno e fim da batalha na arena

static u8 CountActiveEnemies(void)
{
    u32 i, count = 0;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        if (gDungeon->actors[i].active && gDungeon->actors[i].side == DUNGEON_SIDE_ENEMY)
            count++;
    }
    return count;
}

static void StartArenaEnd(u8 outcome)
{
    gBattleOutcome = outcome;
    sScreen.endStep = 0;
    if (outcome == B_OUTCOME_WON)
        PlayBGM(sScreen.mode == MODE_ARENA_TRAINER ? MUS_VICTORY_TRAINER : MUS_VICTORY_WILD);
    sScreen.state = STATE_ARENA_END;
}

static void HandleArenaAfterTurn(void)
{
    if (sScreen.caught || (CountActiveEnemies() == 0 && GetNextEnemyReserve() == NO_ENEMY_SLOT))
    {
        StartArenaEnd(sScreen.caught ? B_OUTCOME_CAUGHT : B_OUTCOME_WON);
        return;
    }
    if (RefillArena())
    {
        if (gDungeon->playerId < DUNGEON_MAX_ACTORS && gDungeon->actors[gDungeon->playerId].active)
        {
            sScreen.moveSlot = 0;
            ResetActorSprites();
            CreateActorSprites();
            SnapshotPositions();
            PlaceAllActors(STEP_FRAMES);
            sScreen.shownHp = gDungeon->actors[gDungeon->playerId].hp;
            sScreen.shownStatus = gDungeon->actors[gDungeon->playerId].status;
            PrintMessage(sArenaMessage);
            PrintStatus();
            PlaySE(SE_BALL_OPEN);
            WaitThen(50, STATE_INPUT);
            return;
        }
    }
    if (gDungeon->playerId >= DUNGEON_MAX_ACTORS || !gDungeon->actors[gDungeon->playerId].active)
    {
        gBattleOutcome = B_OUTCOME_LOST;
        PrintMessage(sText_AllFainted);
        sScreen.timer = 90;
        sScreen.state = STATE_EXIT_MESSAGE;
        return;
    }
    sScreen.state = STATE_INPUT;
}

// Dinheiro pela vitória, como no jogo original: 4 x nível do último Pokémon do
// time x valor da classe do treinador (para cada treinador da batalha).
static u32 CalcPrizeMoney(void)
{
    u32 side, total = 0;
    for (side = 0; side < 2; side++)
    {
        u16 trainerId = side == 0 ? TRAINER_BATTLE_PARAM.opponentA : TRAINER_BATTLE_PARAM.opponentB;
        u32 i, lastLevel = 0, classMoney;
        if (side == 1 && !(gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS))
            break;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A + side][i];
            if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE)
                lastLevel = GetMonData(mon, MON_DATA_LEVEL);
        }
        classMoney = gTrainerClasses[GetTrainerClassFromId(trainerId)].money;
        if (classMoney == 0)
            classMoney = 5;
        total += 4 * lastLevel * classMoney;
    }
    return total;
}

static void ProcessArenaEnd(void)
{
    bool32 trainerWon = (gBattleOutcome == B_OUTCOME_WON && sScreen.mode == MODE_ARENA_TRAINER);

    switch (sScreen.endStep++)
    {
    case 0:
        if (trainerWon)
        {
            PrintLongMessage(GetTrainerALoseText());
            sScreen.afterWait = STATE_ARENA_END;
            sScreen.state = STATE_WAIT_TEXT;
        }
        else if (gBattleOutcome == B_OUTCOME_WON)
        {
            PrintMessage(sText_WonWild);
            WaitThen(60, STATE_ARENA_END);
        }
        break;
    case 1:
        if (trainerWon)
        {
            u32 money = CalcPrizeMoney();
            u8 *str;
            AddMoney(&gSaveBlock1Ptr->money, money);
            str = StringCopy(gStringVar4, sText_GotMoney);
            str = ConvertIntToDecimalStringN(str, money, STR_CONV_MODE_LEFT_ALIGN, 6);
            StringAppend(str, sText_ForWinning);
            PrintMessage(gStringVar4);
            WaitThen(90, STATE_ARENA_END);
        }
        break;
    default:
        sScreen.state = STATE_EXIT_FADE;
        break;
    }
}

static void Task_Dungeon(u8 taskId)
{
    switch (sScreen.state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sScreen.state = (gDungeon->playerId >= DUNGEON_MAX_ACTORS) ? STATE_EXIT_MESSAGE : STATE_INPUT;
        break;
    case STATE_LUNGE:
        UpdateLunge();
        break;
    case STATE_INPUT:
        HandleInput();
        break;
    case STATE_BALL_MENU:
        HandleBallMenuInput();
        break;
    case STATE_DUNGEON_MENU:
        HandleDungeonMenuInput();
        break;
    case STATE_PARTY_MENU:
        HandlePartyMenuInput();
        break;
    case STATE_EXP:
        ProcessExp();
        break;
    case STATE_LEARN_MENU:
        HandleLearnMenuInput();
        break;
    case STATE_SWAP_WAIT:
        // A troca gasta um turno: depois da mensagem, os outros agem.
        if (sScreen.timer > 0)
        {
            sScreen.timer--;
        }
        else
        {
            struct DungeonAction wait = { .type = DUNGEON_ACTION_WAIT };
            StartTurn(&wait);
        }
        break;
    case STATE_ANIM_STEP:
        sScreen.timer++;
        PlaceAllActors(sScreen.timer);
        if (sScreen.timer >= STEP_FRAMES)
        {
            u32 i;
            for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
                SetActorAnim(i, FALSE);
            sScreen.eventIndex = 0;
            sScreen.state = STATE_EVENTS;
        }
        break;
    case STATE_EVENTS:
        ProcessNextEvent();
        break;
    case STATE_WAIT_TEXT:
        if (!IsTextPrinterActiveOnWindow(WIN_MESSAGE) && JOY_NEW(A_BUTTON | B_BUTTON))
            sScreen.state = sScreen.afterWait;
        break;
    case STATE_ARENA_END:
        ProcessArenaEnd();
        break;
    case STATE_WAIT_MESSAGE:
        FlashActor();
        if (sScreen.timer == 0)
        {
            sScreen.state = sScreen.afterWait;
            break;
        }
        sScreen.timer--;
        if (sScreen.timer == 0 && sScreen.flashActor < DUNGEON_MAX_ACTORS && sScreen.spriteIds[sScreen.flashActor] != SPRITE_NONE)
            gSprites[sScreen.spriteIds[sScreen.flashActor]].invisible = FALSE;
        break;
    case STATE_AFTER_TURN:
        sScreen.shownHp = gDungeon->actors[gDungeon->playerId].hp;
        sScreen.shownStatus = gDungeon->actors[gDungeon->playerId].status;
        PrintStatus();
        if (IS_ARENA())
        {
            HandleArenaAfterTurn();
        }
        else if (sScreen.outcome == DUNGEON_OUTCOME_STAIRS)
        {
            sScreen.floor++;
            if (sScreen.floor >= TEST_FLOOR_COUNT)
            {
                PrintMessage(sText_Exit);
                sScreen.timer = 60;
                sScreen.state = STATE_EXIT_MESSAGE;
            }
            else
            {
                u16 hp = gDungeon->actors[gDungeon->playerId].hp;
                SaveHpToParty();
                SetUpFloor(sScreen.floor);
                gDungeon->actors[gDungeon->playerId].hp = hp;
                sScreen.shownHp = hp;
                sScreen.shownStatus = gDungeon->actors[gDungeon->playerId].status;
                PrintStatus();
                sScreen.state = STATE_INPUT;
            }
        }
        else if (sScreen.outcome == DUNGEON_OUTCOME_DEFEATED)
        {
            sScreen.timer = 30;
            sScreen.state = STATE_EXIT_MESSAGE;
        }
        else
        {
            sScreen.state = STATE_INPUT;
        }
        break;
    case STATE_EXIT_MESSAGE:
        if (sScreen.timer > 0)
            sScreen.timer--;
        else
            sScreen.state = STATE_EXIT_FADE;
        break;
    case STATE_EXIT_FADE:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sScreen.state = STATE_EXIT;
        break;
    case STATE_EXIT:
        if (!gPaletteFade.active)
        {
            SaveHpToParty();
            DestroyActorSprites();
            FreeAllWindowBuffers();
            DestroyTask(taskId);
            SetMainCallback2(CB2_DungeonEvolutions);
        }
        break;
    }
}

static void ResetScreenState(MainCallback returnCallback, u8 mode)
{
    u32 i;

    sScreen.returnCallback = returnCallback;
    sScreen.mode = mode;
    sScreen.caught = FALSE;
    sScreen.endStep = 0;
    sScreen.menuWindowId = WINDOW_NONE;
    sScreen.leveledUpMask = 0;
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        sScreen.expQueue[i] = 0;
        sScreen.spriteIds[i] = SPRITE_NONE;
        sScreen.partySlot[i] = PARTY_SIZE;
        sScreen.enemySlot[i] = NO_ENEMY_SLOT;
    }
}

bool32 Dungeon_ShouldUseArena(void)
{
    if (!FOLCLORE_ARENA_BATTLES)
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_SAFARI | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL
                          | BATTLE_TYPE_RECORDED | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_EREADER_TRAINER
                          | BATTLE_TYPE_INGAME_PARTNER | BATTLE_TYPE_POKEDUDE))
        return FALSE;
    return TRUE;
}

void Dungeon_StartBattleArena(void)
{
    sScreen.arenaMode = VarGet(VAR_FOLCLORE_BATTLE_MODE);
    if (sScreen.arenaMode > ARENA_MODE_HARD)
        sScreen.arenaMode = ARENA_MODE_NORMAL;
    ResetScreenState(gMain.savedCallback, (gBattleTypeFlags & BATTLE_TYPE_TRAINER) ? MODE_ARENA_TRAINER : MODE_ARENA_WILD);
    gBattleOutcome = 0;
    SetMainCallback2(CB2_InitDungeon);
}

void Dungeon_StartTestDungeon(MainCallback returnCallback)
{
    u32 i;

    ResetScreenState(returnCallback, MODE_TRAIL);
    if (FOLCLORE_BOOT_INTO_TEST_DUNGEON)
    {
        // Ligado direto na dungeon, o jogo ainda não tem time nem mochila.
        if (GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES) == SPECIES_NONE)
        {
            struct Pokemon *mon = AllocZeroed(sizeof(struct Pokemon));
            u32 exp;
            // Nível 8, a poucos pontos do 9 (quando aprende Mega Drain com 4 golpes já
            // conhecidos): serve para testar subir de nível e o menu de esquecer golpe.
            CreateRandomMon(mon, SPECIES_TREECKO, 8);
            exp = gExperienceTables[gSpeciesInfo[SPECIES_TREECKO].growthRate][9] - 5;
            SetMonData(mon, MON_DATA_EXP, &exp);
            GiveCapturedMonToPlayer(mon);
            CalculatePlayerPartyCount();
            Free(mon);
        }
        if (!CheckBagHasItem(ITEM_POKE_BALL, 1))
            AddBagItem(ITEM_POKE_BALL, 10);
        if (!CheckBagHasItem(ITEM_GREAT_BALL, 1))
            AddBagItem(ITEM_GREAT_BALL, 3);
    }
    for (i = 0; i < DUNGEON_MAX_ACTORS; i++)
    {
        sScreen.spriteIds[i] = SPRITE_NONE;
        sScreen.partySlot[i] = PARTY_SIZE;
    }
    SetMainCallback2(CB2_InitDungeon);
}

void StartFolcloreTestDungeon(void)
{
    Dungeon_StartTestDungeon(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}
