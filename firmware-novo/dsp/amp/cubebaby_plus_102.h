/* Constantes e layout compartilhados do Cube Baby Plus 1.0.2 (Twin no slot 1 + EQ 4 bandas nos slots 2-9).
 * Mantem os mesmos offsets de cubebaby_plus_101.h (marca +0, ativo +4, carregado +8, union leve_t/eq4_t +12). */
#ifndef CUBEBABY_PLUS_102_H
#define CUBEBABY_PLUS_102_H

#define MARCA_101 0x32303154u  /* "T102" */
#include "cubebaby_plus_101.h"

#define MARCA_102 MARCA_101

typedef struct {
    float b0, b1, b2, a1, a2, x1, x2, y1, y2;
} bq4_t;

typedef struct {
    float alvo[4], cur[4], ant[4];
    bq4_t f[4];
} eq4_t;

typedef struct {
    u32 marca;
    u32 ativo;      /* 0 = fabrica/inativo, 1 = Twin (slot 1), 2 = EQ4 (slots 2..9) */
    u32 carregado;
    union {
        leve_t m;
        struct {
            eq4_t eq;
            u32 amp_ant;
        } e4;
    } u;
} estado_102_t;

#define E102 ((estado_102_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_102_t) <= CODIGO_INI, "o estado 102 tem de caber antes do codigo quente");
_Static_assert(__builtin_offsetof(estado_102_t, u.m) == __builtin_offsetof(estado_101_t, m), "offset de m deve bater com quente_101");

int eq4_ler_alvo(float db[4]);
void eq4_aplanar_tone_fabrica(void);
void eq4_restaurar_tone_fabrica(void);
void eq4_executar(eq4_t *e, int reiniciar, const float alvo[4], s32 *v, u32 n);

#endif
