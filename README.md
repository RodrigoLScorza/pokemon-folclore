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
- [x] Busca de caminho: inimigos e parceiro contornam paredes
- [x] Tela da dungeon (`src/dungeon_screen.c`): andar desenhado com tiles próprios, sprites de mapa dos Pokémon com animação de passo, câmera seguindo o jogador, mensagens de ataque e dano, HP no topo e 3 andares de teste da Trilha dos Pés Virados
- [x] Captura na dungeon: L abre um menu com as bolas da mochila (e a quantidade de cada); setas escolhem, A joga no Pokémon selvagem da frente, B ou L fecham. Chance pela fórmula oficial (HP, taxa de captura da espécie, Great Ball 1,5x, Ultra Ball 2x, Master Ball certa). O capturado vai para o time ou para o PC e conta na Pokédex. Sem Pokémon na frente, a bola não é jogada
- [x] Menu da dungeon (START): trocar Pokémon, sair ou voltar. A troca lista o time com nível e HP; o escolhido entra na mesma casa e o atual volta para a bola (se o escolhido é o parceiro, os dois trocam de papel). Gasta um turno. Menus do tamanho da lista
- [x] Progresso na dungeon: XP pela fórmula da geração 3 (quem derrota ganha tudo, o outro em campo ganha metade), subir de nível com atributos recalculados, golpes novos do nível (aprende direto ou menu para esquecer um golpe), evolução ao sair da dungeon e mensagens de eficácia ("Super efetivo!", "Pouco efetivo.", "é imune!")
- [x] Batalha completa na dungeon: PP (sem PP o golpe não é usado; sem PP em nada, Struggle), precisão com estágios de pontaria e esquiva, crítico (1 em 24, 1,5x), dano variável de 85% a 100%, golpes de atributo (Growl, Leer, Sand Attack, String Shot, Swords Dance...), status (veneno, queimadura, paralisia, sono) com imunidades de tipo, efeitos com chance (Poison Sting), drenar HP (Absorb, Mega Drain). PP e status voltam para o time ao sair. 31 testes
- [x] Vila Maré (mapa de Dewford): o novo jogo começa na porta do laboratório, sem a cena do caminhão. A Profa. Jacira entrega o inicial (Squirtle, Cyndaquil ou Treecko, nível 5) e 5 Poké Balls. O guia no norte da vila leva à Trilha dos Pés Virados
- [x] Ginásio 1 (Voador): líder Iracema com Pidgey, Taillow e Pidgeotto (níveis 12 a 15); seis criadores de aves no caminho; Insígnia Brisa. Sprite e foto da Winona por enquanto
- [x] Todas as batalhas no motor da dungeon: treinadores, ginásios e selvagens viram uma arena no grid. O time do treinador entra inteiro; selvagem pode ser capturado; fugir só de selvagem; dinheiro, texto de derrota, insígnia e derrota (volta ao Centro) seguem o fluxo normal do jogo. Battle Frontier, link e Safari continuam clássicos (`FOLCLORE_ARENA_BATTLES` em include/config/folclore.h)
- [x] Dificuldade das batalhas em START → Opções → BATALHA: Fácil (1 x 1, cada lado manda o próximo quando um cai), Médio (você e o parceiro; o adversário põe a mesma quantidade em campo; padrão) e Difícil (time inteiro contra time inteiro). Guardada em `VAR_FOLCLORE_BATTLE_MODE`
- [x] Ajustes do primeiro teste no aparelho: mato em Vila Maré com Pokémon do nível 2 ao 5 (de dia: Pidgey, Zigzagoon, Wurmple, Taillow, Sentret; de noite: Hoothoot, Poochyena, Spinarak, Oddish, Zubat); sem batalha antes do inicial (mato e treinadores); topo da batalha em duas linhas com o nível e o HP do seu Pokémon e do inimigo da frente; andar contra um inimigo colado ataca; investida na animação de ataque
- [x] Batalha tática na arena (estilo Fire Emblem): começa o lado com o Pokémon mais rápido; na sua vez você escolhe cada Pokémon, anda até as casas azuis (alcance pelo nível: 1–14 = 1, 15–34 = 2, 35–59 = 3, 60–84 = 4, 85–100 = 5; bônus da Velocidade base: 60–99 = +1, 100+ = +2; paralisia −1; ±1 a cada 2 estágios; máximo 7) e age: Atacar (casas vermelhas mostram o alcance do golpe; R troca o golpe), Bola, Trocar ou Esperar; B desfaz o movimento; SELECT passa a vez. Alcance dos golpes: contato 1, especial sem contato 3 em linha, físico sem contato 2, status 2, área em volta, em si. Na vez do adversário cada inimigo anda casa por casa e ataca (IA escolhe a melhor casa e golpe). Barra de HP com o nível em cima de cada Pokémon. A Trilha continua passo a passo
- [x] Menos texto e mais tabuleiro: arena de 15x9 casas livres com obstáculos; caixas de texto só aparecem quando acontece algo (somem no próximo botão); o topo aparece só ao escolher o alvo (golpe, alcance, PP)
- [x] Encontros dinâmicos (src/folclore_encounters.c): cada mapa com mato tem um bioma (Vila Maré = litoral; Trilha = mata) com famílias de Pokémon e períodos do dia. A raridade vem do estágio de evolução (1º comum, 2º incomum, 3º raro; lendário mais raro ainda, só com 6 insígnias); formas evoluídas só aparecem perto do nível de evolução. Nível pelas insígnias e progresso (`VAR_FOLCLORE_PROGRESS`). Destaque do dia (3 famílias 4x mais comuns), bando de 2 ou 3 (4%) ou bando enorme de 4 a 8 (0,5%) e shiny 1 em 512 (cores shiny, som e estrela na barra)
- [x] Tela inicial: Celebi no centro, Iara (Suicune) e Boitatá (Moltres) em silhueta com contorno pulsando; faixa FOLCLORE e APERTE START (gerados por tools/folclore/make_title.py)
- [x] Ato 1 com mapas novos (desenhados do zero com os tiles do Emerald por `tools/folclore/build_maps.py`; eventos em `tools/folclore/make_events.py`): o jogo começa de manhã no quarto da casa na Vila Aurora (sem ginásio); o pai, Rodrigo, acorda o jovem e dá os Tênis de Corrida. Rota 1 com mato do bioma de campo e saliências; Cidade Ipê com a sede da Scorza Corporation (a Dra. Jacira entrega o inicial), Centro Pokémon, loja, o ginásio da Iracema e o guia da Trilha na saída leste. Ao cruzar a divisa entre mapas de tilesets diferentes a tela é redesenhada (src/overworld.c)
- [x] Rota 2 (bosque) com a primeira batalha contra o rival Caio (time conforme o seu inicial) e o guia da Trilha; quem chega ao fim da Trilha sai na Rota 3 (praia), que leva à nova Vila Maré (Centro Pokémon, píer, contadora da lenda da Iara; ginásio da Janaína ainda fechado)
- [x] Ginásio 2 (Água) em mapa novo: líder Janaína (Horsea, Marill e Corphish, níveis 16 a 18), dois boias e um marujo, Insígnia Maré e TM Pulso d'Água. Rota 4 (mangue) liberada com a insígnia: a Iara (Suicune) aparece ferida e foge para o mar
- [x] Rota 5 (campo), Pequizal (cerrado) com Centro, loja e ginásio 3 (Inseto, líder Tião: Nincada, Kricketune e Beautifly, níveis 21 a 24; Insígnia Casulo; TM Rajada de Sementes). Rota 6 (bioma cerrado): a Caipora mostra o acampamento do Corpo-Seco; dois recrutas e a chefe Vânia
- [ ] Gruta do Sumidouro, segunda batalha do Caio e Cidade Tupã
- [ ] Trilha dos Pés Virados (3 andares)

## Testar a dungeon

- **No jogo:** segure R e aperte START no mapa para abrir o menu de debug e escolha **Folclore: dungeon**. O Pokémon da frente do time é o jogador, e o segundo vira o parceiro.
- **Direto ao ligar:** `touch src/intro.c && make FOLCLORE_BOOT_DUNGEON=1`. Ao sair da dungeon, o jogo vai para a tela de título.

Controles: setas andam (duas juntas = diagonal), B + seta só vira, A ataca a casa da frente, R troca o golpe, L abre o menu de bolas, SELECT espera um turno, START abre o menu da dungeon (trocar Pokémon ou sair).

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
