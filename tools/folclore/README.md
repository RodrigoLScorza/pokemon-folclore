# Ferramentas do Pokémon: Folclore

## gbashot: prints da ROM sem janela

Roda a ROM no mGBA sem abrir janela, segue um roteiro de teclas e salva prints (PPM).
Serve para conferir telas novas em ambientes sem tela (CI, nuvem).

Compilar (precisa do código do mGBA 0.10.5 compilado como biblioteca):

```
git clone --depth 1 --branch 0.10.5 https://github.com/mgba-emu/mgba.git mgba-src
mkdir mgba-build && cd mgba-build
cmake ../mgba-src -DBUILD_QT=OFF -DBUILD_SDL=OFF -DBUILD_SHARED=ON -DUSE_FFMPEG=OFF -DUSE_LUA=OFF -DUSE_EPOXY=OFF -DBUILD_GL=OFF -DM_CORE_GB=OFF
make -j2 && cd ..
gcc -O2 -o gbashot tools/folclore/gbashot.c -Imgba-src/include -Imgba-build/include -Lmgba-build -lmgba -Wl,-rpath,$PWD/mgba-build
```

Roteiro (uma instrução por linha, lido da entrada padrão):

```
wait 400                 # roda 400 quadros sem teclas
press RIGHT 9            # segura a seta direita por 9 quadros
press B+DOWN 4           # teclas combinadas com +
shot /tmp/tela.ppm       # salva a tela
```

Para abrir direto na dungeon de teste, compile com `touch src/intro.c && make FOLCLORE_BOOT_DUNGEON=1`.

## Mapas novos (build_maps.py, make_events.py, maptool.py)

Os mapas do Folclore são montados em código, com a arte (tiles) do Emerald:

```
python3 tools/folclore/build_maps.py --render /tmp/mapas   # gera map.bin/border.bin e PNGs com grade
python3 tools/folclore/make_events.py                      # gera os map.json (portas, pessoas, placas, conexões)
python3 tools/folclore/maptool.py render LAYOUT_X saida.png  # desenha qualquer layout
```

- `mapbuild.py`: chão, caminhos com bordas automáticas (`terra` e `calcada`), mato alto, florestas com
  bordas e copas, saliências e carimbos (casas, prédios, móveis recortados dos tilesets).
- As falas e cenas ficam em `data/maps/<Mapa>/scripts.inc`.
