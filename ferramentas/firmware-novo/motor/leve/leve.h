/* Motor LEVE (30/11): a mesma cadeia do motor.c (triodo, tone stack Yeh & Smith em TPT, triodo, inversor, power com
 * realimentação, Presence e sag, filtro de saída), mas a 48 kHz sem sobreamostragem, para caber no tempo do pedal.
 * Medido no pedal com o motor 2x rodando da flash: 2.083 a >2.600 µs por bloco de 2.667 µs (pesado demais).
 * Divisão: parte FRIA na flash (leve_frio.c: iniciar e, a cada 16 amostras, knobs suavizados, tone stack e ganhos) e
 * parte QUENTE na RAM (leve_amostra, abaixo: só contas por amostra, com as constantes do perfil copiadas para o estado,
 * para não ler a flash a cada amostra). As funções inline abaixo são cópias das de motor.c (mesma conta). */
#ifndef LEVE_H
#define LEVE_H
#include "../motor.h"

#define LEVE_FS 48000.0f
#define LEVE_PASSO 16                       /* amostras entre chamadas da parte fria */

typedef struct {
    const perfil_t *p;
    float alvo[K_N], k[K_N], suav;           /* knobs: alvo, suavizado; suav = coeficiente por passo de 16 amostras (20 ms) */
    /* constantes do perfil copiadas (parte quente não lê a flash) */
    float g1, a1, b1, bias1, a2, b2, bias2, c_pi, beta, gp, sag;
    float t1, t2;                            /* sat_tri(bias): constantes dos triodos */
    float a_hp1, a_lp1, a_hp2, a_lp2, a_hpp, a_hps, a_lps, sag_at, sag_rel;
    /* parâmetros por passo (parte fria) */
    float g2v, gm, pres, saida;
    ts_t ts;
    f1_t hp1, lp1, hp2, lp2, hpp, hps, lps;
    float fb, env;
} leve_t;

void leve_iniciar(leve_t *m, const perfil_t *p);                       /* fria: zera, coeficientes, knobs lidos e já no alvo */
void leve_knobs(leve_t *m);                                             /* fria: uma vez por bloco, lê os knobs (alvo) */
void leve_controle(leve_t *m);                                          /* fria: um passo de 16 amostras */

static inline float lv_hp(f1_t *f, float a, float x) { float y = a * (f->y1 + x - f->x1); f->x1 = x; f->y1 = y; return y; }
static inline float lv_lp(f1_t *f, float a, float x) { f->y1 += a * (x - f->y1); return f->y1; }
static inline float lv_abs(float x) { return x < 0 ? -x : x; }
static inline float lv_sat(float x, float a, float b) { return x >= 0 ? x / (1.0f + a * x) : x / (1.0f - b * x); }
static inline float lv_ts(ts_t *f, float x)                             /* = ts_amostra de motor.c */
{
    float v = (x - f->s0) * f->h1, lp1 = v + f->s0; f->s0 = lp1 + v;
    float y = x - lp1;
    float hp = (y - (f->k + f->g) * f->s1 - f->s2) * f->hh;
    float v1 = f->g * hp, bp = v1 + f->s1; f->s1 = bp + v1;
    float v2 = f->g * bp, lp = v2 + f->s2; f->s2 = lp + v2;
    return f->cH * hp + f->cB * bp + f->cL * lp;
}

/* uma amostra a 48 kHz (= cadeia() de motor.c, com constantes pré-calculadas) + nível e limite suave da saída */
static inline float leve_amostra(leve_t *m, float x)
{
    float s = m->g1 * x;
    s = lv_sat(s + m->bias1, m->a1, m->b1) - m->t1;
    s = lv_lp(&m->lp1, m->a_lp1, lv_hp(&m->hp1, m->a_hp1, s));
    s = m->g2v * lv_ts(&m->ts, s);
    s = lv_sat(s + m->bias2, m->a2, m->b2) - m->t2;
    s = lv_lp(&m->lp2, m->a_lp2, lv_hp(&m->hp2, m->a_hp2, s));
    s = s / (1.0f + m->c_pi * lv_abs(s));
    s *= m->gm;
    float u = s - m->beta * m->fb;
    float v = (m->gp / (1.0f + m->sag * m->env)) * u;
    v = v / __builtin_sqrtf(1.0f + v * v);
    float alto = lv_hp(&m->hpp, m->a_hpp, v);
    m->fb = v - m->pres * alto;
    float av = lv_abs(v);
    m->env += (av > m->env ? m->sag_at : m->sag_rel) * (av - m->env);
    float z = lv_lp(&m->lps, m->a_lps, lv_hp(&m->hps, m->a_hps, v)) * m->saida;
    float az = lv_abs(z);
    if (az > 0.9f) { float e = az - 0.9f; az = 0.9f + e / (1.0f + 10.0f * e); z = z < 0 ? -az : az; }
    return z;
}
#endif
