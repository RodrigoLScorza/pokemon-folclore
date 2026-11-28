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

#endif // GUARD_DUNGEON_SCREEN_H
