/* Constantes e layout compartilhados do Cube Baby Plus 1.0.5 (Twin no slot 1 + EQ 4 bandas, Master por preset e Polish nos slots 2-9).
 * Mesmos offsets de cubebaby_plus_101.h/cubebaby_plus_104.h (marca +0, ativo +4, carregado +8, union leve_t/eq4p_t +12); marca "T102". */
#ifndef CUBEBABY_PLUS_105_H
#define CUBEBABY_PLUS_105_H

#define MARCA_101 0x32303154u  /* "T102": mesma marca e mesma parte quente do 1.0.2/1.0.3/1.0.4 */
#include "cubebaby_plus_101.h"

#define MARCA_105 MARCA_101

typedef struct {
    float b0, b1, b2, a1, a2, x1, x2, y1, y2;
} bq4_t;

typedef struct {
    float alvo[4], cur[4], ant[4];
    bq4_t f[4];
    float m_alvo, m_cur, g_ant;   /* Master por preset: dB alvo, dB suavizado e ganho linear do bloco anterior */
    float hp_x1, hp_y1;            /* HPF pre-amp (1a ordem, 48 kHz) */
    float lp_x1, lp_x2, lp_y1, lp_y2; /* LPF anti-fizz pos-amp (Butterworth 2a ordem, 48 kHz) */
} eq4p_t;

typedef struct {
    u32 marca;
    u32 ativo;      /* 0 = fabrica/inativo, 1 = Twin (slot 1), 2 = EQ4 + Master + Polish (slots 2..9) */
    u32 carregado;
    union {
        leve_t m;
        struct {
            eq4p_t eq;
            u32 amp_ant;
        } e5;
    } u;
} estado_105_t;

#define E105 ((estado_105_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_105_t) <= CODIGO_INI, "o estado 105 tem de caber antes do codigo quente");
_Static_assert(__builtin_offsetof(estado_105_t, u.m) == __builtin_offsetof(estado_101_t, m), "offset de m deve bater com quente_101");

int eq5_ler_alvo(float db[4], float *master_db);
void eq5_aplanar_tone_fabrica(void);
void eq5_restaurar_tone_fabrica(void);
void eq5_pre_hpf(eq4p_t *e, int reiniciar, u32 amp_idx, s32 *v, u32 n);
void eq5_executar(eq4p_t *e, int reiniciar, u32 amp_idx, const float alvo[4], float master_db, s32 *v, u32 n);

#define EQ_DB_MAX     12.0f
#define MASTER_DB_MAX 16.0f
static inline float ctl_eq_db(u32 v)     { return ((float)(v & 15u) * (1.0f / 15.0f) - 0.5f) * (2.0f * EQ_DB_MAX); }
static inline float ctl_master_db(u32 v) { return ((float)(v & 15u) * (1.0f / 15.0f) - 0.5f) * (2.0f * MASTER_DB_MAX); }

#endif
