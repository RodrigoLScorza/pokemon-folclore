#ifndef GUARD_CONFIG_FOLCLORE_H
#define GUARD_CONFIG_FOLCLORE_H

// Pokémon: Folclore — opções do projeto.

// Só para desenvolvimento: ao ligar o jogo, pula a abertura e abre direto a dungeon
// de teste (Trilha dos Pés Virados). Ao sair dela, vai para a tela de título.
// Pode ser ligado sem editar este arquivo: make FOLCLORE_BOOT_DUNGEON=1
#ifndef FOLCLORE_BOOT_INTO_TEST_DUNGEON
#define FOLCLORE_BOOT_INTO_TEST_DUNGEON FALSE
#endif

// Todas as batalhas (treinadores, ginásios, Pokémon selvagens) acontecem numa arena
// no grid, com o motor das dungeons, no lugar da batalha clássica por menu.
// Battle Frontier, link, Safari e Trainer Hill continuam com a batalha clássica.
#ifndef FOLCLORE_ARENA_BATTLES
#define FOLCLORE_ARENA_BATTLES TRUE
#endif

#endif // GUARD_CONFIG_FOLCLORE_H
