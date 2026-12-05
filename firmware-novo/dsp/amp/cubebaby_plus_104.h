/* Constantes e layout compartilhados do Cube Baby Plus 1.0.4 (Twin no slot 1 + EQ 4 bandas e Master por preset nos slots 2-9).
 * Mesmos offsets de cubebaby_plus_101.h/cubebaby_plus_102.h (marca +0, ativo +4, carregado +8, union leve_t/eq4m_t +12); marca "T102" (parte quente identica a do cubebaby_plus_103). */
#ifndef CUBEBABY_PLUS_104_H
#define CUBEBABY_PLUS_104_H

#define MARCA_101 0x32303154u  /* "T102": mesma marca e mesma parte quente do 1.0.2/1.0.3 (so o layout do estado do EQ4 cresceu) */
#include "cubebaby_plus_101.h"

#define MARCA_104 MARCA_101

typedef struct {
    float b0, b1, b2, a1, a2, x1, x2, y1, y2;
} bq4_t;

typedef struct {
    float alvo[4], cur[4], ant[4];
    bq4_t f[4];
    float m_alvo, m_cur, g_ant;   /* Master por preset: dB alvo, dB suavizado e ganho linear do bloco anterior */
} eq4m_t;

typedef struct {
    u32 marca;
    u32 ativo;      /* 0 = fabrica/inativo, 1 = Twin (slot 1), 2 = EQ4 + Master (slots 2..9) */
    u32 carregado;
    union {
        leve_t m;
        struct {
            eq4m_t eq;
            u32 amp_ant;
        } e4;
    } u;
} estado_104_t;

#define E104 ((estado_104_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_104_t) <= CODIGO_INI, "o estado 104 tem de caber antes do codigo quente");
_Static_assert(__builtin_offsetof(estado_104_t, u.m) == __builtin_offsetof(estado_101_t, m), "offset de m deve bater com quente_101");

int eq4_ler_alvo(float db[4], float *master_db);
void eq4_aplanar_tone_fabrica(void);
void eq4_restaurar_tone_fabrica(void);
void eq4_executar(eq4m_t *e, int reiniciar, const float alvo[4], float master_db, s32 *v, u32 n);

/* Controles de amp COMUNS a todos os slots (decisao de Gabriel, 05/12): bytes 13-15 = 5 nibbles 0..15 (Bass, Mid, Treble, Presence, Master),
 * bits 20-22 = banda do knob Tone (0..4 = Bass..Master), bit 23 = ativo. Escala unica 0..10 (nibble * 10/15, como de4bits() do Twin):
 * o Twin interpreta no seu motor; os slots 2-9 interpretam no EQ de 4 bandas (+-12 dB) e no Master (+-16 dB), 5 = centro. */
#define EQ_DB_MAX     12.0f
#define MASTER_DB_MAX 16.0f
static inline float ctl_eq_db(u32 v)     { return ((float)(v & 15u) * (1.0f / 15.0f) - 0.5f) * (2.0f * EQ_DB_MAX); }
static inline float ctl_master_db(u32 v) { return ((float)(v & 15u) * (1.0f / 15.0f) - 0.5f) * (2.0f * MASTER_DB_MAX); }

#endif
