#ifndef GUARD_FOLCLORE_LENDAS_H
#define GUARD_FOLCLORE_LENDAS_H

// Grupos de lendários por lugar (o número vai em VAR_0x8004 antes do altar).
#define LENDA_GRUPO_TRILHA     0
#define LENDA_GRUPO_BRASA      1
#define LENDA_GRUPO_IPE        2
#define LENDA_GRUPO_ROTA6      3
#define LENDA_GRUPO_TUPA       4
#define LENDA_GRUPO_ROTA9      5
#define LENDA_GRUPO_CANDEIA    6
#define LENDA_GRUPO_LAGOA      7
#define LENDA_GRUPO_ITAPUA     8
#define LENDA_GRUPO_JACI       9
#define LENDA_GRUPO_ILHA       10
#define LENDA_GRUPO_SACI       11
#define LENDA_GRUPO_PLANALTO   12
#define LENDA_GRUPO_LAB        13
#define LENDA_GRUPO_TORRE      14
#define LENDA_GRUPO_MITICOS    15
#define LENDA_GRUPO_COUNT      16

#ifndef __ASSEMBLER__
bool32 Folclore_JaCapturou(u16 species);
void Folclore_ProximaLenda(void);
void Folclore_PrepararLenda(void);
u16 Folclore_SortearErrante(void);
bool32 Folclore_IsAlfa(struct Pokemon *mon);
void Folclore_TornarAlfa(struct Pokemon *mon);
bool32 Folclore_IsLendario(u16 species);
void Folclore_TalvezLendarioAlfa(struct Pokemon *mon);
#endif

#endif // GUARD_FOLCLORE_LENDAS_H
