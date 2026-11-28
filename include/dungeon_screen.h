#ifndef GUARD_DUNGEON_SCREEN_H
#define GUARD_DUNGEON_SCREEN_H

#include "main.h"

// Pokémon: Folclore — tela das dungeons (desenho, controles e mensagens).
// A lógica dos turnos fica em dungeon.c.

// Abre a dungeon de teste (Trilha dos Pés Virados, 3 andares) e, ao terminar,
// volta para returnCallback.
void Dungeon_StartTestDungeon(MainCallback returnCallback);

// Special de script: abre a dungeon de teste e volta ao mapa onde o jogador estava.
void StartFolcloreTestDungeon(void);

// Batalhas na arena: o jogo chama estas funções no lugar da batalha clássica.
// O time do treinador entra inteiro no grid (ou o Pokémon selvagem). No fim,
// gBattleOutcome recebe o resultado e o jogo segue por gMain.savedCallback,
// como depois de uma batalha comum (insígnia, flags do treinador, derrota...).
// Dificuldade das batalhas, escolhida em Opções (guardada em VAR_FOLCLORE_BATTLE_MODE).
enum ArenaMode
{
    ARENA_MODE_NORMAL, // Médio: você e o parceiro; o adversário põe a mesma quantidade em campo
    ARENA_MODE_EASY,   // Fácil: 1 x 1; cada lado manda o próximo quando o anterior cai
    ARENA_MODE_HARD,   // Difícil: o time inteiro de cada lado de uma vez
};

bool32 Dungeon_ShouldUseArena(void);
void Dungeon_StartBattleArena(void);

#endif // GUARD_DUNGEON_SCREEN_H
