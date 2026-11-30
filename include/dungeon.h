#ifndef GUARD_DUNGEON_H
#define GUARD_DUNGEON_H

// Pokémon: Folclore — motor das dungeons no estilo Mystery Dungeon.
//
// A dungeon é um grid. Cada ação do jogador (andar, atacar, esperar) é um turno:
// depois dela, os parceiros agem e, em seguida, os inimigos. Este módulo cuida só
// da lógica (grid, atores, colisão, dano, IA). O desenho na tela vem depois e lê
// o estado daqui e o registro de eventos.

#define DUNGEON_MAX_WIDTH    32
#define DUNGEON_MAX_HEIGHT   24
#define DUNGEON_MAX_ACTORS   14   // na arena: até 8 selvagens de um bando + 6 do jogador
#define DUNGEON_MAX_EVENTS   48
#define DUNGEON_SIGHT_RANGE  5    // distância (em casas) em que um inimigo percebe o jogador
#define DUNGEON_MAX_MOVES    4

enum DungeonTile
{
    DUNGEON_TILE_WALL,
    DUNGEON_TILE_FLOOR,
    DUNGEON_TILE_STAIRS,
};

enum DungeonDir
{
    DUNGEON_DIR_NORTH,
    DUNGEON_DIR_NORTHEAST,
    DUNGEON_DIR_EAST,
    DUNGEON_DIR_SOUTHEAST,
    DUNGEON_DIR_SOUTH,
    DUNGEON_DIR_SOUTHWEST,
    DUNGEON_DIR_WEST,
    DUNGEON_DIR_NORTHWEST,
    DUNGEON_DIR_COUNT,
};

enum DungeonSide
{
    DUNGEON_SIDE_PLAYER,   // o Pokémon que o jogador controla
    DUNGEON_SIDE_ALLY,     // parceiro com IA, do lado do jogador
    DUNGEON_SIDE_ENEMY,
};

enum DungeonActionType
{
    DUNGEON_ACTION_WAIT,
    DUNGEON_ACTION_MOVE,
    DUNGEON_ACTION_ATTACK,
    DUNGEON_ACTION_THROW_BALL,   // joga a bola `item` na casa da frente (direção `dir`)
};

struct DungeonAction
{
    u8 type;        // enum DungeonActionType
    u8 dir;         // enum DungeonDir (andar ou virar e atacar)
    u8 moveSlot;    // 0..3, só para ATTACK
    u16 item;       // a bola, só para THROW_BALL (ITEM_POKE_BALL etc.)
};

enum DungeonStat
{
    DUNGEON_STAT_ATK,
    DUNGEON_STAT_DEF,
    DUNGEON_STAT_SPATK,
    DUNGEON_STAT_SPDEF,
    DUNGEON_STAT_SPEED,
    DUNGEON_STAT_ACC,
    DUNGEON_STAT_EVASION,
    DUNGEON_STAT_COUNT,
};

#define DUNGEON_MAX_STAGE 6

enum DungeonStatus
{
    DUNGEON_STATUS_NONE,
    DUNGEON_STATUS_POISON,
    DUNGEON_STATUS_BURN,
    DUNGEON_STATUS_PARALYSIS,
    DUNGEON_STATUS_SLEEP,
    DUNGEON_STATUS_FREEZE,
};

// Efeitos que somem quando o Pokémon sai de campo (DungeonActor.volatiles).
#define DUNGEON_VOLATILE_FLINCH       (1 << 0) // hesitou: perde a próxima ação
#define DUNGEON_VOLATILE_PROTECT      (1 << 1) // Protect ativo até a próxima ação dele
#define DUNGEON_VOLATILE_PROTECT_LAST (1 << 2) // usou Protect na última ação
#define DUNGEON_VOLATILE_FOCUS        (1 << 3) // Focus Energy: mais crítico
#define DUNGEON_VOLATILE_SEEDED       (1 << 4) // Leech Seed

// Clima do tabuleiro (Rain Dance, Sunny Day, Sandstorm, Hail/Snowscape).
enum DungeonWeather
{
    DUNGEON_WEATHER_NONE,
    DUNGEON_WEATHER_RAIN,
    DUNGEON_WEATHER_SUN,
    DUNGEON_WEATHER_SAND,
    DUNGEON_WEATHER_HAIL,
};

// Mensagens extras (DUNGEON_EVENT_INFO): value = um destes, value2 = número (dano, cura, vezes).
enum DungeonInfo
{
    DUNGEON_INFO_FROZEN,        // actor está congelado e não agiu
    DUNGEON_INFO_THAWED,        // actor descongelou
    DUNGEON_INFO_CONFUSED,      // target ficou confuso
    DUNGEON_INFO_IS_CONFUSED,   // actor está confuso
    DUNGEON_INFO_HURT_CONFUSED, // actor se machucou na confusão (value2 = dano)
    DUNGEON_INFO_SNAPPED_OUT,   // actor saiu da confusão
    DUNGEON_INFO_FLINCHED,      // actor hesitou
    DUNGEON_INFO_RECOIL,        // actor sofreu value2 de dano de volta
    DUNGEON_INFO_HIT_TIMES,     // acertou value2 vezes
    DUNGEON_INFO_PROTECTING,    // actor se protegeu
    DUNGEON_INFO_PROTECTED,     // target bloqueou o golpe
    DUNGEON_INFO_SEEDED,        // target foi semeado
    DUNGEON_INFO_SEED_DRAIN,    // target perdeu value2 de HP pela semente
    DUNGEON_INFO_REFLECT,       // o time de actor ergueu Reflect
    DUNGEON_INFO_LIGHT_SCREEN,  // o time de actor ergueu Light Screen
    DUNGEON_INFO_BARRIER_END,   // a barreira do time de actor acabou
    DUNGEON_INFO_RAIN,
    DUNGEON_INFO_SUN,
    DUNGEON_INFO_SAND,
    DUNGEON_INFO_HAIL,
    DUNGEON_INFO_WEATHER_END,
    DUNGEON_INFO_WEATHER_DAMAGE, // target perdeu value2 de HP pelo clima
    DUNGEON_INFO_FOCUS,          // actor está concentrado (Focus Energy)
    DUNGEON_INFO_HAZE,           // os atributos de todos voltaram ao normal
    DUNGEON_INFO_BLOWN_AWAY,     // target foi empurrado para longe
    DUNGEON_INFO_REST,           // actor dormiu e recuperou tudo
    DUNGEON_INFO_OHKO,           // nocaute em um golpe
    DUNGEON_INFO_BADLY_POISONED, // target ficou gravemente envenenado
    DUNGEON_INFO_FAILED,         // o golpe falhou
    DUNGEON_INFO_TOXIC_DAMAGE,   // target perdeu value2 de HP pelo veneno grave
};

// Sorteios do motor. Os testes usam os modos fixos para ter resultados exatos.
enum DungeonRollMode
{
    DUNGEON_ROLLS_RANDOM,         // jogo normal
    DUNGEON_ROLLS_FIXED,          // sempre acerta, dano 100%, sem crítico, efeitos com chance nunca acontecem
    DUNGEON_ROLLS_FIXED_EFFECTS,  // igual, mas efeitos com chance sempre acontecem
};

struct DungeonActor
{
    u16 species;
    u16 moves[DUNGEON_MAX_MOVES];
    u16 hp;
    u16 maxHp;
    u16 attack;
    u16 defense;
    u16 spAttack;
    u16 spDefense;
    u16 speed;
    u8 pp[DUNGEON_MAX_MOVES];
    s8 stages[DUNGEON_STAT_COUNT];   // de -6 a +6, como nas batalhas
    u8 status;                       // enum DungeonStatus
    u8 sleepTurns;
    u8 confuseTurns;                 // 0 = não está confuso
    u8 toxicCount;                   // > 0 = veneno grave (Toxic), cresce a cada turno
    u8 volatiles;                    // DUNGEON_VOLATILE_*
    u8 seederId;                     // quem plantou a Leech Seed
    u8 level;
    u8 types[2];
    s8 x;
    s8 y;
    u8 facing;      // enum DungeonDir
    u8 side;        // enum DungeonSide
    bool8 active;   // FALSE = vaga livre ou nocauteado
};

enum DungeonEventType
{
    DUNGEON_EVENT_MOVED,       // actor andou
    DUNGEON_EVENT_BLOCKED,     // actor tentou andar e não conseguiu
    DUNGEON_EVENT_ATTACK,      // actor usou o golpe value2 em target, causando value de dano
    DUNGEON_EVENT_MISSED,      // actor atacou uma casa vazia
    DUNGEON_EVENT_FAINTED,     // actor foi nocauteado por target
    DUNGEON_EVENT_STAIRS,      // o jogador chegou à escada
    DUNGEON_EVENT_CAUGHT,      // actor capturou target com a bola value2 (target sai do grid, mas os dados ficam)
    DUNGEON_EVENT_BALL_FAILED, // target escapou da bola value2
    DUNGEON_EVENT_BALL_MISSED, // a bola value2 caiu numa casa sem inimigo
    DUNGEON_EVENT_MOVE_MISSED, // actor usou o golpe value2 em target e errou
    DUNGEON_EVENT_NO_EFFECT,   // o golpe de status value2 de actor não fez nada em target
    DUNGEON_EVENT_STAT_CHANGE, // atributo value de target mudou value2 estágios (s16; negativo = caiu)
    DUNGEON_EVENT_STAT_LIMIT,  // atributo value de target já está no limite
    DUNGEON_EVENT_STATUS,      // target ganhou o status value (enum DungeonStatus)
    DUNGEON_EVENT_STATUS_DAMAGE, // target perdeu value HP pelo status value2 (fim do turno)
    DUNGEON_EVENT_ASLEEP,      // actor está dormindo e não agiu
    DUNGEON_EVENT_WOKE_UP,     // actor acordou
    DUNGEON_EVENT_PARALYZED,   // actor travou de paralisia e não agiu
    DUNGEON_EVENT_HEALED,      // actor recuperou value HP (drenar, como Absorb)
    DUNGEON_EVENT_INFO,        // mensagem extra: value = enum DungeonInfo, value2 = número
};

#define DUNGEON_EVENT_FLAG_CRITICAL    (1 << 0)
#define DUNGEON_EVENT_FLAG_STATUS_MOVE (1 << 1)

enum DungeonEffectiveness
{
    DUNGEON_EFFECT_NORMAL,
    DUNGEON_EFFECT_SUPER,      // mais de 1x
    DUNGEON_EFFECT_NOT_VERY,   // menos de 1x
    DUNGEON_EFFECT_IMMUNE,     // 0x
};

struct DungeonEvent
{
    u8 type;          // enum DungeonEventType
    u8 actor;
    u8 target;
    u8 effectiveness; // enum DungeonEffectiveness, só para ATTACK
    u8 flags;         // DUNGEON_EVENT_FLAG_*, só para ATTACK
    u16 value;
    u16 value2;
};

enum DungeonOutcome
{
    DUNGEON_OUTCOME_CONTINUE,
    DUNGEON_OUTCOME_STAIRS,    // andar concluído
    DUNGEON_OUTCOME_DEFEATED,  // o Pokémon do jogador foi nocauteado
};

struct Dungeon
{
    u8 width;
    u8 height;
    u8 tiles[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH];
    struct DungeonActor actors[DUNGEON_MAX_ACTORS];
    struct DungeonEvent events[DUNGEON_MAX_EVENTS];
    u8 eventCount;
    u8 playerId;    // índice do ator do jogador em actors[]
    u8 rollMode;    // enum DungeonRollMode (Dungeon_LoadFloor volta para RANDOM)
    u16 turn;
};

extern struct Dungeon gDungeonData;
#define gDungeon (&gDungeonData)

struct Pokemon;

// Monta o andar a partir de linhas de texto: '#' parede, '.' chão, '>' escada.
// Todas as linhas precisam ter a mesma largura. Remove todos os atores.
void Dungeon_LoadFloor(struct Dungeon *dungeon, const char *const *rows, u8 height);

// Adiciona um ator. Devolve o índice ou DUNGEON_MAX_ACTORS se não houver vaga
// ou a casa não estiver livre. O primeiro ator com DUNGEON_SIDE_PLAYER vira o jogador.
u8 Dungeon_AddActor(struct Dungeon *dungeon, const struct DungeonActor *actor);
u8 Dungeon_AddActorFromMon(struct Dungeon *dungeon, struct Pokemon *mon, u8 side, s8 x, s8 y);

// Passa o controle do jogador para outro ator do time (o antigo vira parceiro).
// Não gasta turno: quem chama decide (a tela gasta um turno com uma espera).
bool32 Dungeon_SwapControl(struct Dungeon *dungeon, u8 newPlayerId);

// Troca os dados do ator pelos de outro Pokémon (espécie, golpes, PP, HP, atributos,
// status), mantendo posição, direção e lado. Os estágios de atributo voltam a zero.
void Dungeon_ReplaceActorFromMon(struct Dungeon *dungeon, u8 actorId, struct Pokemon *mon);

// Grava HP, PP e status do ator de volta no Pokémon.
void Dungeon_SaveActorToMon(const struct DungeonActor *actor, struct Pokemon *mon);

// Executa um turno completo: a ação do jogador, depois os parceiros e os inimigos.
// Limpa o registro de eventos no início.
enum DungeonOutcome Dungeon_DoTurn(struct Dungeon *dungeon, const struct DungeonAction *playerAction);

// Consultas usadas pela IA, pela tela e pelos testes.
u8 Dungeon_GetTile(const struct Dungeon *dungeon, s8 x, s8 y);
u8 Dungeon_GetActorAt(const struct Dungeon *dungeon, s8 x, s8 y);  // DUNGEON_MAX_ACTORS se vazio
bool32 Dungeon_CanStep(const struct Dungeon *dungeon, s8 x, s8 y, u8 dir);
// Dano base, sem sorteios (sem crítico nem variação de 85% a 100%). Já considera
// estágios de Ataque e Defesa e a queimadura (golpes físicos pela metade).
u32 Dungeon_CalcDamage(const struct DungeonActor *attacker, const struct DungeonActor *defender, u16 move);

// Chance de acerto (0 a 100) do golpe contra o alvo, com estágios de pontaria e esquiva.
// Golpes que nunca erram devolvem 100.
u32 Dungeon_CalcHitChance(const struct DungeonActor *attacker, const struct DungeonActor *defender, u16 move);

// Eficácia do tipo do golpe contra os tipos do alvo (golpes de status contam como normal).
u8 Dungeon_GetEffectiveness(const struct DungeonActor *defender, u16 move);

// XP por derrotar este Pokémon selvagem, pela fórmula da geração 3: XP base da espécie
// vezes o nível, dividido por 7 (mínimo 1).
u32 Dungeon_CalcExpYield(const struct DungeonActor *defeated);

// Chance de captura de 0 a 255 (255 = certa), pela fórmula oficial: quanto menos HP
// e maior a taxa de captura da espécie, maior a chance. Great Ball 1,5x, Ultra Ball 2x,
// Master Ball sempre captura.
u32 Dungeon_CalcCatchOdds(const struct DungeonActor *target, u16 ballItem);
s8 Dungeon_DirX(u8 dir);
s8 Dungeon_DirY(u8 dir);

// ---------------------------------------------------------------------------
// Batalha tática (arena): cada lado joga a sua vez inteira, um Pokémon por vez.
// Cada Pokémon anda até Dungeon_GetMoveDistance casas e depois ataca dentro do
// alcance do golpe. A tela controla a ordem; o motor resolve regras e a IA.

#define DUNGEON_UNREACHABLE 0xFF

enum DungeonRangeKind
{
    DUNGEON_RANGE_SELF,   // só em quem usa (Harden, Rest, Bulk Up...)
    DUNGEON_RANGE_LINE,   // em linha reta, nas 8 direções, até `distance` casas
    DUNGEON_RANGE_AREA,   // todas as casas em volta de quem usa (Growl, Surf...)
};

struct DungeonMoveRange
{
    u8 kind;      // enum DungeonRangeKind
    u8 distance;  // LINE: 1 = colado (contato), 2 ou 3 = à distância
};

// Alcance do golpe: contato 1; especial sem contato 3; físico sem contato 2;
// status no inimigo 2; golpes que pegam os dois adversários = área; em si = SELF.
void Dungeon_GetMoveRange(u16 move, struct DungeonMoveRange *range);

// Casas que o Pokémon anda por vez. Pelo nível: 1-14 = 1, 15-34 = 2, 35-59 = 3,
// 60-84 = 4, 85-100 = 5. Bônus pela Velocidade base: 60-99 = +1, 100 ou mais = +2.
// Paralisia tira 1 e cada 2 estágios de Velocidade somam ou tiram 1 (de 1 a 7).
u8 Dungeon_GetMoveDistance(const struct DungeonActor *actor);

// Distância (em passos) de cada casa que o ator alcança nesta vez, ou
// DUNGEON_UNREACHABLE. Passa por aliados, não por inimigos; a diagonal não corta
// quina. Casas com outro Pokémon aparecem (dá para passar), mas não dá para parar.
void Dungeon_ComputeReach(const struct Dungeon *dungeon, u8 actorId, u8 dist[DUNGEON_MAX_HEIGHT][DUNGEON_MAX_WIDTH]);
// Caminho até (tx, ty) dentro do alcance: grava as direções em `dirs` e devolve o
// número de passos (0 = já está lá), ou DUNGEON_UNREACHABLE.
u8 Dungeon_GetPathTo(const struct Dungeon *dungeon, u8 actorId, s8 tx, s8 ty, u8 *dirs, u8 maxSteps);

// O golpe `move`, usado da casa (fromX, fromY), acerta `targetId`? Em linha, o tiro
// para na parede e no primeiro Pokémon do caminho. `dir` recebe a direção.
bool32 Dungeon_CanTarget(const struct Dungeon *dungeon, u8 attackerId, s8 fromX, s8 fromY, u16 move, u8 targetId, u8 *dir);
// A casa (x, y) está no alcance do golpe usado de onde o ator está? (casas vermelhas)
bool32 Dungeon_MoveCoversCell(const struct Dungeon *dungeon, u8 attackerId, u16 move, s8 x, s8 y);

// Ações da vez de um Pokémon. Os eventos se acumulam; Dungeon_ClearEvents limpa.
void Dungeon_ClearEvents(struct Dungeon *dungeon);
bool32 Dungeon_TacticsBeginUnit(struct Dungeon *dungeon, u8 actorId);   // sono e paralisia; FALSE = perde a vez
void Dungeon_TacticsMoveActor(struct Dungeon *dungeon, u8 actorId, s8 x, s8 y, u8 facing);
void Dungeon_TacticsAttack(struct Dungeon *dungeon, u8 actorId, u8 moveSlot, u8 targetId);
void Dungeon_TacticsThrowBall(struct Dungeon *dungeon, u8 actorId, u8 targetId, u16 ballItem);
void Dungeon_TacticsEndPhase(struct Dungeon *dungeon, bool32 enemySide); // veneno e queimadura do lado que jogou

// Quem começa: o lado com o Pokémon mais rápido em campo (empate = jogador).
bool32 Dungeon_EnemyStarts(const struct Dungeon *dungeon);
u32 Dungeon_GetEffectiveSpeed(const struct Dungeon *dungeon, u8 id);

// IA da vez de um inimigo: para onde ir e o que fazer.
struct DungeonTacticsPlan
{
    s8 x;
    s8 y;
    u8 moveSlot;
    u8 targetId;   // DUNGEON_MAX_ACTORS = só anda
};
void Dungeon_PlanEnemyUnit(const struct Dungeon *dungeon, u8 actorId, struct DungeonTacticsPlan *plan);
void Dungeon_SetAiLevel(u8 level); // 0 = fácil, 1 = médio, 2 = difícil
void Dungeon_ResetField(void);      // tira clima e barreiras (início de cada batalha)

#endif // GUARD_DUNGEON_H
