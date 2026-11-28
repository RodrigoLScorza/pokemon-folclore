#ifndef GUARD_CONFIG_FOLCLORE_H
#define GUARD_CONFIG_FOLCLORE_H

// Pokémon: Folclore — opções do projeto.

// Só para desenvolvimento: ao ligar o jogo, pula a abertura e abre direto a dungeon
// de teste (Trilha dos Pés Virados). Ao sair dela, vai para a tela de título.
// Pode ser ligado sem editar este arquivo: make FOLCLORE_BOOT_DUNGEON=1
#ifndef FOLCLORE_BOOT_INTO_TEST_DUNGEON
#define FOLCLORE_BOOT_INTO_TEST_DUNGEON FALSE
#endif

#endif // GUARD_CONFIG_FOLCLORE_H
