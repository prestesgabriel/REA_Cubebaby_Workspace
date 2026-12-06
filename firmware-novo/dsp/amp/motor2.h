/* Motor v2 (06/12): motor genérico de amp a 48 kHz para os perfis novos (Twin v2, Bassman, AC30 Top Boost, JCM800).
 * Mesma família do motor leve (leve.h): parte FRIA (motor2_frio.c: iniciar e um passo de controle a cada 16 amostras) e
 * parte QUENTE (m2_amostra, abaixo: só contas por amostra). Sem libm, sem alocação, sem leitura de hardware: quem chama
 * põe os knobs (m2_knobs) e o áudio.
 * Cadeia: até 4 estágios de triodo (o tone stack entra antes do estágio ts_pos e o Gain multiplica a entrada do estágio
 * gain_pos) -> EQ extra opcional (knob Mid) -> inversor de fase -> Master -> Cut (opcional) -> power com realimentação,
 * sag e Presence -> carga do falante dentro do laço -> filtro de saída, nível e limite suave.
 * Novidades em relação ao leve:
 *  - ADAA de 1a ordem (antiderivada) em todas as saturações, contra o aliasing (fizz): a saída é a MÉDIA da curva entre
 *    a entrada anterior e a atual. Contas sem divisão por (x1 - x0) quando os dois pontos têm o mesmo sinal (sem perda de
 *    precisão em float). Efeito colateral: meio sample de atraso e queda de agudos cos(pi f / fs) por estágio.
 *  - Falante: impedância (ressonância mecânica + indutância da bobina) contra a impedância de saída do power, com o
 *    resultado normalizado a 1 nos médios; dentro do laço de realimentação, como no amp real.
 *  - Piso do Bass dentro da conta do tone stack (ts_lmin): com Bass 0 e Mid 10 o polinômio de Yeh & Smith perde a
 *    3a ordem e o leve oscila perto de 24 kHz (defeito achado no laboratório em 06/12).
 * Com adaa = 0, falante desligado e ts_lmin = 0 a conta é a do leve, amostra a amostra (teste "regressao" do pc/lab.c). */
#ifndef MOTOR2_H
#define MOTOR2_H
#include "motor.h"

#define M2_FS 48000.0f
#define M2_PASSO 16                           /* amostras entre chamadas da parte fria */
enum { M2_MAX_EST = 4 };
enum { M2_TS_FMV = 0 };                       /* tone stack Fender/Marshall/Vox normal (Yeh & Smith, ts_analogico) */
enum { M2_PRES_NFB = 0, M2_PRES_CUT = 1 };    /* Presence na realimentação, ou Cut (passa-baixa antes do power, invertido) */
enum { M2_ADAA_PI = 1 << 4, M2_ADAA_POWER = 1 << 5, M2_ADAA_TUDO = 0x3F };

/* estágio de triodo: entrada * g (* Gain no estágio gain_pos) + bias -> x/(1+a x) | x/(1-b x) - sat(bias) -> HP -> LP.
 * hp e lp em Hz; 0 = filtro desligado. a e b > 0. */
typedef struct { float g, a, b, bias, hp, lp; } est2_t;

typedef struct {
    const char *nome;
    unsigned char ts_tipo;
    const perfil_t *ts_rc;                    /* componentes do tone stack: só R1..R4, C1..C3 e os tapers são lidos */
    float ts_lmin;                            /* piso do Bass (0..1, depois do taper) dentro da conta do tone stack */
    unsigned char n_est, ts_pos, gain_pos;
    unsigned char adaa;                       /* ADAA por bits: bit i = estágio i, M2_ADAA_PI, M2_ADAA_POWER; 0 = sem ADAA */
    est2_t est[M2_MAX_EST];
    float gain_db0, gain_db10, gain_comp;     /* = perfil_t */
    float c_pi;                               /* inversor de fase x/(1+c|x|) */
    float master_db0, master_db10;
    unsigned char pres_tipo;
    float gp, beta, sag, pres_fc, pres_alto, pres_baixo;   /* = perfil_t (Presence só com M2_PRES_NFB) */
    float fb_lp;                              /* passa-baixa na realimentação (Hz; 0 = sem): margem do laço com o falante */
    float cut_fc0, cut_fc10;                  /* M2_PRES_CUT: corte do passa-baixa com Presence 0 e 10 (Hz) */
    float eq_fc, eq_q, eq_db;                 /* EQ extra de pico no knob Mid: +-eq_db em Mid 10/0, plano em 5; eq_db = 0: sem */
    /* falante: ressonância (Hz), Q mecânico, R_es/Re (pico da impedância), Re/(2 pi Le) (Hz), Zout/Re do power sem
     * realimentação. spk_fres = 0: sem falante */
    float spk_fres, spk_qms, spk_res_re, spk_fle, spk_zout_re;
    float hp_saida, lp_saida, nivel;
} perfil2_t;

typedef struct {
    float gv, bias, t, a, b, ia2, ib2;        /* ganho de entrada, polarização, sat(bias), curvas, 1/a^2 e 1/b^2 (ADAA) */
    float a_hp, a_lp; int hp_on, lp_on, adaa;
    f1_t hp, lp;
    float u1;                                 /* entrada anterior da curva (ADAA) */
} est2_m_t;

typedef struct { float g, k, hh, mix, s1, s2; } svf2_t;   /* pico: y = x + mix * passa-faixa (SVF TPT) */

typedef struct {
    const perfil2_t *p;
    float alvo[K_N], k[K_N], suav;
    int n_est, ts_pos, adaa_pi, adaa_pot, cut, eq_on, spk_on, fb_on;
    est2_m_t e[M2_MAX_EST];
    ts_t ts;
    svf2_t eq, res;
    float c_pi, ic2, pi_u1;
    float gm, beta, gp, sag, pres, saida;
    float a_hpp, a_hps, a_lps, sag_at, sag_rel, a_cut, cut_l2, a_le, le_mix, a_fb;
    f1_t hpp, hps, lps, cutf, le, fbf;
    float fb, env, x1, r1;                    /* power: realimentação, envelope do sag, entrada e raiz anteriores (ADAA) */
} m2_t;

void m2_iniciar(m2_t *m, const perfil2_t *p);           /* fria: zera, constantes, knobs em 5 já no alvo */
void m2_knobs(m2_t *m, const float k[K_N]);              /* alvo dos knobs (0..10) */
void m2_knobs_ja(m2_t *m, const float k[K_N]);           /* sem rampa (início, testes) */
void m2_controle(m2_t *m);                               /* fria: um passo de 16 amostras */
float m2_ln(float x);                                    /* ln(x), x > 0 (sem libm) */

static inline float m2_hp(f1_t *f, float a, float x) { float y = a * (f->y1 + x - f->x1); f->x1 = x; f->y1 = y; return y; }
static inline float m2_lp(f1_t *f, float a, float x) { f->y1 += a * (x - f->y1); return f->y1; }
static inline float m2_abs(float x) { return x < 0 ? -x : x; }
static inline float m2_sat(float x, float a, float b) { return x >= 0 ? x / (1.0f + a * x) : x / (1.0f - b * x); }
static inline float m2_ts(ts_t *f, float x)                                    /* = ts_amostra de motor.c */
{
    float v = (x - f->s0) * f->h1, lp1 = v + f->s0; f->s0 = lp1 + v;
    float y = x - lp1;
    float hp = (y - (f->k + f->g) * f->s1 - f->s2) * f->hh;
    float v1 = f->g * hp, bp = v1 + f->s1; f->s1 = bp + v1;
    float v2 = f->g * bp, lp = v2 + f->s2; f->s2 = lp + v2;
    return f->cH * hp + f->cB * bp + f->cL * lp;
}
static inline float m2_pico(svf2_t *f, float x)
{
    float hp = (x - (f->k + f->g) * f->s1 - f->s2) * f->hh;
    float v1 = f->g * hp, bp = v1 + f->s1; f->s1 = bp + v1;
    float v2 = f->g * bp, lp = v2 + f->s2; f->s2 = lp + v2;
    return x + f->mix * bp;
}

/* ---------- ADAA da curva do triodo s(u) = u/(1+a u) (u >= 0), u/(1-b u) (u < 0) ----------
 * Saída = média de s em [u0, u1] = (S(u1) - S(u0))/(u1 - u0), S = antiderivada. Para u >= 0:
 *   S(u) = (a u - ln(1 + a u))/a^2.
 * Mesmo sinal: com m = (u0+u1)/2, d = (u1-u0)/2, q = 1/(1+a m), z = a d q, w = z^2,
 *   média = q (m - z d q phi(w)),  phi(w) = (atanh(z)/z - 1)/w = 1/3 + w/5 + w^2/7 + ...
 * (exata; sem cancelamento: o termo corrigido é < 1/3 de m). Para w >= 1/4 (salto grande perto de zero), a diferença das
 * antiderivadas não perde precisão e é usada direto. Sinais opostos: |u1 - u0| >= |u0|, |u1|, diferença direta. */
static inline float m2_phi(float w)                     /* ajuste de grau 3 em [0, 1/4]: erro relativo < 1,4e-5 (só no termo corrigido) */
{
    return 0.333328728f + w * (0.200574874f + w * (0.131887021f + w * 0.17461246f));
}
static inline float m2_antider(float t, float a, float ia2)        /* (a t - ln(1 + a t))/a^2, t >= 0 */
{
    float x = a * t;
    if (x <= 2.0f) { float s = x / (2.0f + x), w = s * s; return ia2 * (s * x - 2.0f * s * w * m2_phi(w)); }   /* ln(1+x) = 2 atanh(s) */
    return ia2 * (x - m2_ln(1.0f + x));
}
static inline float m2_media(float t0, float t1, float a, float ia2)  /* t0, t1 >= 0 */
{
    float m = 0.5f * (t0 + t1), d = 0.5f * (t1 - t0), q = 1.0f / (1.0f + a * m), z = a * d * q, w = z * z;
    if (w < 0.25f) return q * (m - z * d * q * m2_phi(w));
    return (m2_antider(t1, a, ia2) - m2_antider(t0, a, ia2)) / (t1 - t0);
}
static inline float m2_sat_media(float u0, float u1, float a, float b, float ia2, float ib2)
{
    if (u0 >= 0.0f) { if (u1 >= 0.0f) return m2_media(u0, u1, a, ia2); }
    else if (u1 < 0.0f) return -m2_media(-u0, -u1, b, ib2);
    /* sinais opostos (cruzou o zero): S(u) = S+(|u|) com a ou b. Com x = c|u| <= 2, s = x/(2+x) e as três divisões
     * (s1, s0 e a final por u1 - u0) saem de um só inverso r = 1/((2+x1)(2+x0)(u1-u0)) */
    int p1 = u1 >= 0.0f;
    float c1 = p1 ? a : b, c0 = p1 ? b : a, i1 = p1 ? ia2 : ib2, i0 = p1 ? ib2 : ia2;
    float x1 = c1 * m2_abs(u1), x0 = c0 * m2_abs(u0), dl = u1 - u0;
    if (x1 <= 2.0f && x0 <= 2.0f && m2_abs(dl) > 1e-15f) {
        float D1 = 2.0f + x1, D0 = 2.0f + x0, P = D1 * D0, r = 1.0f / (P * dl), dr = dl * r;
        float s1 = x1 * D0 * dr, s0 = x0 * D1 * dr, w1 = s1 * s1, w0 = s0 * s0;
        float S1 = i1 * s1 * (x1 - 2.0f * w1 * m2_phi(w1)), S0 = i0 * s0 * (x0 - 2.0f * w0 * m2_phi(w0));
        return (S1 - S0) * P * r;
    }
    float s1 = p1 ? m2_antider(u1, a, ia2) : m2_antider(-u1, b, ib2);
    float s0 = p1 ? m2_antider(-u0, b, ib2) : m2_antider(u0, a, ia2);
    return (s1 - s0) / dl;
}

/* uma amostra a 48 kHz (entrada já com o passa-alta de fábrica) */
static inline float m2_amostra(m2_t *m, float x)
{
    float s = x;
    for (int i = 0; i < m->n_est; i++) {
        est2_m_t *e = &m->e[i];
        if (i == m->ts_pos) { s = m2_ts(&m->ts, s); if (m->eq_on) s = m2_pico(&m->eq, s); }
        float u = e->gv * s + e->bias, y;
        if (e->adaa) { y = m2_sat_media(e->u1, u, e->a, e->b, e->ia2, e->ib2); e->u1 = u; }
        else y = m2_sat(u, e->a, e->b);
        s = y - e->t;
        if (e->hp_on) s = m2_hp(&e->hp, e->a_hp, s);
        if (e->lp_on) s = m2_lp(&e->lp, e->a_lp, s);
    }
    if (m->ts_pos >= m->n_est) { s = m2_ts(&m->ts, s); if (m->eq_on) s = m2_pico(&m->eq, s); }
    if (m->adaa_pi) { float u = s; s = m2_sat_media(m->pi_u1, u, m->c_pi, m->c_pi, m->ic2, m->ic2); m->pi_u1 = u; }
    else s = s / (1.0f + m->c_pi * m2_abs(s));
    s *= m->gm;
    if (m->cut) s = m2_lp(&m->cutf, m->a_cut, s);
    /* power: v/sqrt(1+v^2), antiderivada sqrt(1+v^2): média exata = (x1+x0)/(r1+r0) */
    float u = s - m->beta * m->fb;
    float x1 = (m->gp / (1.0f + m->sag * m->env)) * u, v;
    if (m->adaa_pot) { float r = __builtin_sqrtf(1.0f + x1 * x1); v = (x1 + m->x1) / (r + m->r1); m->x1 = x1; m->r1 = r; }
    else v = x1 / __builtin_sqrtf(1.0f + x1 * x1);
    float vs = v;                                                     /* tensão no falante */
    if (m->spk_on) { vs = m2_pico(&m->res, vs); vs = vs + m->le_mix * m2_hp(&m->le, m->a_le, vs); }
    float alto = m2_hp(&m->hpp, m->a_hpp, vs);
    m->fb = vs - m->pres * alto;
    if (m->fb_on) m->fb = m2_lp(&m->fbf, m->a_fb, m->fb);
    float av = m2_abs(v);
    m->env += (av > m->env ? m->sag_at : m->sag_rel) * (av - m->env);
    float z = m2_lp(&m->lps, m->a_lps, m2_hp(&m->hps, m->a_hps, vs)) * m->saida;
    float az = m2_abs(z);
    if (az > 0.9f) { float d = az - 0.9f; az = 0.9f + d / (1.0f + 10.0f * d); z = z < 0 ? -az : az; }
    return z;
}
#endif
