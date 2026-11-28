# Pokémon: Folclore

ROM hack de Pokémon de GBA com história brasileira, feito sobre o [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) 1.17.2.

Na região de Ybyrá, a Mineradora Brasa tira Pedras-Fogo da Serra do Fogo e deixa o Moltres doente. Os moradores chamam o Moltres de Boitatá, o Suicune de Iara e o Celebi de Curupira. Só aparecem Pokémon oficiais; o folclore existe como lenda dos moradores.

## Status

**Marco 0 (concluído):** base compilando, com as primeiras configurações:

- Iniciais: Treecko (geração 3), Cyndaquil (geração 2) e Squirtle (geração 1)
- Pokémon que seguem o jogador (`OW_FOLLOWERS_ENABLED`)
- Encontros diferentes de dia e de noite (`OW_TIME_OF_DAY_ENCOUNTERS`)
- Relógio interno do jogo (`OW_USE_FAKE_RTC`): não depende do relógio do emulador

**Marco 1 (em andamento):** motor das dungeons no estilo Mystery Dungeon, Vila Maré, ginásio 1 e a primeira dungeon (Trilha dos Pés Virados).

- [x] Lógica do motor (`src/dungeon.c`, `include/dungeon.h`): grid com 8 direções e sem cortar quinas de parede, colisão, fórmula de dano da geração 3 com bônus de mesmo tipo e eficácia de tipo, inimigos que perseguem e atacam, parceiro que segue o jogador, escada e nocaute. 12 testes em `test/dungeon.c`
- [ ] Desenhar a dungeon na tela (sprites de mapa dos Pokémon, controles, mensagens)
- [ ] Vila Maré, laboratório e escolha do inicial
- [ ] Ginásio 1
- [ ] Trilha dos Pés Virados (3 andares)

## Compilar

Siga o [INSTALL.md](INSTALL.md) da expansion para instalar o toolchain do seu sistema e rode:

```
make -j$(nproc)
```

A ROM sai em `pokeemerald.gba`.

## Testes

```
make check TESTS="(Folclore)"
make check TESTS="(Dungeon)"
```

Os testes do projeto ficam em `test/folclore.c` e `test/dungeon.c`.

## Créditos

- [pret](https://github.com/pret/pokeemerald): decompilação do Pokémon Emerald
- [RHH (Rom Hacking Hideout)](https://github.com/rh-hideout/pokeemerald-expansion): pokeemerald-expansion
- O README original da expansion está em [README_EXPANSION.md](README_EXPANSION.md)

Projeto de fã, sem fins lucrativos e sem ligação com Nintendo, Game Freak, Creatures ou The Pokémon Company.
