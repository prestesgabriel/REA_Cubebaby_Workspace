/* Motor de amp: ver motor.h. Só float simples, sem libm (o pedal não tem). */
#include "motor.h"
#include "meiabanda.h"

#define FS 48000.0f
#define FS2 96000.0f
#define TS_PASSO 16

/* 2^x por partes inteira e fracionária (polinômio de grau 5; erro relativo < 2e-7 em [0,1)) */
float mt_exp2(float x)
{
    if (x < -126.0f) return 0.0f;
    if (x > 126.0f) x = 126.0f;
    int i = (int)x; if ((float)i > x) i--;
    float f = x - (float)i;
    float p = 1.0f + f * (0.693147182f + f * (0.240226507f + f * (0.0555041087f + f * (0.00961812911f + f * (0.00133335581f + f * 0.000154035304f)))));
    union { float f; unsigned u; } e; e.u = (unsigned)(i + 127) << 23;
    return p * e.f;
}
float mt_db(float db) { return mt_exp2(db * 0.166096405f); }          /* 10^(db/20) = 2^(db*log2(10)/20) */

/* coeficiente de filtro de 1a ordem: exp(-2 pi fc / fs) */
static float coef_exp(float fc, float fs) { return mt_exp2(-6.28318531f * fc / fs * 1.44269504f); }

float motor_taper(float k, int tipo)
{
    float p = k * 0.1f; if (p < 0.0f) p = 0.0f; if (p > 1.0f) p = 1.0f;
    if (tipo == TAPER_LOG) return (mt_exp2(6.64385619f * p) - 1.0f) * (1.0f / 99.0f);   /* (10^(2p)-1)/99: potenciômetro A */
    return p;
}

/* Tone stack (Yeh & Smith, DAFx 2006). Topologia: entrada -> C1 -> topo do pot de agudos (R1); entrada -> R4 -> nó A;
 * A -> C2 -> base do pot de agudos e topo do pot de graves (l R2); A -> C3 -> fim do pot de graves e topo do pot de médios
 * (m R3 para a terra); saída = cursor do pot de agudos (t R1 abaixo dele). Conferido contra a solução nodal no teste. */
void ts_analogico(const perfil_t *p, float t, float m, float l, float b[4], float a[4])
{
    const float R1 = p->R1, R2 = p->R2, R3 = p->R3, R4 = p->R4, C1 = p->C1, C2 = p->C2, C3 = p->C3;
    const float m2 = m * m;
    b[0] = 0.0f;
    b[1] = t * C1 * R1 + m * C3 * R3 + l * (C1 * R2 + C2 * R2) + (C1 * R3 + C2 * R3);
    b[2] = t * (C1 * C2 * R1 * R4 + C1 * C3 * R1 * R4) - m2 * (C1 * C3 * R3 * R3 + C2 * C3 * R3 * R3)
         + m * (C1 * C3 * R1 * R3 + C1 * C3 * R3 * R3 + C2 * C3 * R3 * R3)
         + l * (C1 * C2 * R1 * R2 + C1 * C2 * R2 * R4 + C1 * C3 * R2 * R4)
         + l * m * (C1 * C3 * R2 * R3 + C2 * C3 * R2 * R3)
         + (C1 * C2 * R1 * R3 + C1 * C2 * R3 * R4 + C1 * C3 * R3 * R4);
    b[3] = l * m * (C1 * C2 * C3 * R1 * R2 * R3 + C1 * C2 * C3 * R2 * R3 * R4)
         - m2 * (C1 * C2 * C3 * R1 * R3 * R3 + C1 * C2 * C3 * R3 * R3 * R4)
         + m * (C1 * C2 * C3 * R1 * R3 * R3 + C1 * C2 * C3 * R3 * R3 * R4)
         + t * C1 * C2 * C3 * R1 * R3 * R4 - t * m * C1 * C2 * C3 * R1 * R3 * R4
         + t * l * C1 * C2 * C3 * R1 * R2 * R4;
    a[0] = 1.0f;
    a[1] = (C1 * R1 + C1 * R3 + C2 * R3 + C2 * R4 + C3 * R4) + m * C3 * R3 + l * (C1 * R2 + C2 * R2);
    a[2] = m * (C1 * C3 * R1 * R3 - C2 * C3 * R3 * R4 + C1 * C3 * R3 * R3 + C2 * C3 * R3 * R3)
         + l * m * (C1 * C3 * R2 * R3 + C2 * C3 * R2 * R3)
         - m2 * (C1 * C3 * R3 * R3 + C2 * C3 * R3 * R3)
         + l * (C1 * C2 * R2 * R4 + C1 * C2 * R1 * R2 + C1 * C3 * R2 * R4 + C2 * C3 * R2 * R4)
         + (C1 * C2 * R1 * R4 + C1 * C3 * R1 * R4 + C1 * C2 * R3 * R4 + C1 * C2 * R1 * R3 + C1 * C3 * R3 * R4 + C2 * C3 * R3 * R4);
    a[3] = l * m * (C1 * C2 * C3 * R1 * R2 * R3 + C1 * C2 * C3 * R2 * R3 * R4)
         - m2 * (C1 * C2 * C3 * R1 * R3 * R3 + C1 * C2 * C3 * R3 * R3 * R4)
         + m * (C1 * C2 * C3 * R3 * R3 * R4 + C1 * C2 * C3 * R1 * R3 * R3 - C1 * C2 * C3 * R1 * R3 * R4)
         + l * C1 * C2 * C3 * R1 * R2 * R4 + C1 * C2 * C3 * R1 * R3 * R4;
}

/* Tone stack digital (ver motor.h). Polo mais lento por Newton a partir de s = 0 (polinômio com raízes reais negativas:
 * converge sem pular raiz), resto pela divisão do polinômio; cada parte em TPT (equivale à bilinear com c = 2 fs). */
void ts_preparar(ts_t *f, const float b[4], const float a[4], float fs)
{
    float s = 0.0f;
    for (int it = 0; it < 30; it++) {
        float D = 1.0f + s * (a[1] + s * (a[2] + s * a[3])), Dp = a[1] + s * (2.0f * a[2] + 3.0f * a[3] * s);
        float ds = D / Dp; s -= ds;
        if (ds * ds < 1e-12f * s * s) break;
    }
    float p1 = -s;
    float c2 = a[3], c1 = a[2] - a[3] * p1, c0 = 1.0f / p1;          /* D(s) = (s + p1)(c2 s^2 + c1 s + c0) */
    float w = __builtin_sqrtf(c0 / c2), k = c1 / (c2 * w);
    f->g1 = p1 / (2.0f * fs); f->h1 = f->g1 / (1.0f + f->g1);
    f->g = w / (2.0f * fs); f->k = k; f->hh = 1.0f / (1.0f + k * f->g + f->g * f->g);
    f->cH = b[3] / c2; f->cB = b[2] / (c2 * w); f->cL = b[1] / (c2 * w * w);
}
float ts_amostra(ts_t *f, float x)
{
    float v = (x - f->s0) * f->h1, lp1 = v + f->s0; f->s0 = lp1 + v;
    float y = x - lp1;                                                 /* s/(s+p1) */
    float hp = (y - (f->k + f->g) * f->s1 - f->s2) * f->hh;
    float v1 = f->g * hp, bp = v1 + f->s1; f->s1 = bp + v1;
    float v2 = f->g * bp, lp = v2 + f->s2; f->s2 = lp + v2;
    return f->cH * hp + f->cB * bp + f->cL * lp;
}

static void ts_atualizar(motor_t *m)
{
    const perfil_t *p = m->p; float b[4], a[4];
    ts_analogico(p, motor_taper(m->k[K_TREBLE], p->taper_treble), motor_taper(m->k[K_MID], p->taper_mid),
                 motor_taper(m->k[K_BASS], p->taper_bass), b, a);
    ts_preparar(&m->ts, b, a, FS2);
}

void motor_iniciar(motor_t *m, const perfil_t *p)
{
    unsigned char *z = (unsigned char *)m; for (unsigned i = 0; i < sizeof(*m); i++) z[i] = 0;
    m->p = p;
    m->suav = coef_exp(1.0f / (6.28318531f * 0.020f), FS);    /* constante de tempo de 20 ms */
    m->a_hp1 = coef_exp(p->hp1, FS2); m->a_lp1 = 1.0f - coef_exp(p->lp1, FS2);
    m->a_hp2 = coef_exp(p->hp2, FS2); m->a_lp2 = 1.0f - coef_exp(p->lp2, FS2);
    m->a_hpp = coef_exp(p->pres_fc, FS2);
    m->a_hps = coef_exp(p->hp_saida, FS2); m->a_lps = 1.0f - coef_exp(p->lp_saida, FS2);
    m->sag_at = 1.0f - coef_exp(1.0f / (6.28318531f * 0.005f), FS2);
    m->sag_rel = 1.0f - coef_exp(1.0f / (6.28318531f * 0.150f), FS2);
    const float k5[K_N] = { 5, 5, 5, 5, 5, 5 };
    motor_knobs_ja(m, k5);
}

void motor_knobs(motor_t *m, const float k[K_N]) { for (int i = 0; i < K_N; i++) m->alvo[i] = k[i] < 0 ? 0 : k[i] > 10 ? 10 : k[i]; }
void motor_knobs_ja(motor_t *m, const float k[K_N]) { motor_knobs(m, k); for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i]; ts_atualizar(m); }

static inline float hp(f1_t *f, float a, float x) { float y = a * (f->y1 + x - f->x1); f->x1 = x; f->y1 = y; return y; }
static inline float lp(f1_t *f, float a, float x) { f->y1 += a * (x - f->y1); return f->y1; }
static inline float abs_f(float x) { return x < 0 ? -x : x; }
/* triodo: x/(1+a x) para x >= 0, x/(1-b x) para x < 0 (derivada 1 em 0, assíntotas 1/a e -1/b), com polarização */
static inline float sat_tri(float x, float a, float b) { return x >= 0 ? x / (1.0f + a * x) : x / (1.0f - b * x); }
static inline float triodo(float x, float a, float b, float bias) { return sat_tri(x + bias, a, b) - sat_tri(bias, a, b); }

/* uma amostra a 96 kHz */
static inline float cadeia(motor_t *m, float x, float gv, float gm, float pres)
{
    const perfil_t *p = m->p; const int lin = m->linear;
    float s = p->g1 * x;
    s = lin ? s : triodo(s, p->a1, p->b1, p->bias1);
    s = lp(&m->lp1, m->a_lp1, hp(&m->hp1, m->a_hp1, s));
    float y = ts_amostra(&m->ts, s);
    s = p->g2 * gv * y;
    s = lin ? s : triodo(s, p->a2, p->b2, p->bias2);
    s = lp(&m->lp2, m->a_lp2, hp(&m->hp2, m->a_hp2, s));
    if (!lin) s = s / (1.0f + p->c_pi * abs_f(s));
    s *= gm;
    /* power com realimentação (atraso de 1 amostra): Presence reduz (>0) ou aumenta (<0) a realimentação acima de pres_fc */
    float u = s - p->beta * m->fb;
    float g = p->gp;
    if (!lin) g = g / (1.0f + p->sag * m->env);
    float v = g * u;
    if (!lin) v = v / __builtin_sqrtf(1.0f + v * v);
    float alto = hp(&m->hpp, m->a_hpp, v);
    m->fb = v - pres * alto;
    float av = abs_f(v);
    m->env += (av > m->env ? m->sag_at : m->sag_rel) * (av - m->env);
    return lp(&m->lps, m->a_lps, hp(&m->hps, m->a_hps, v));
}

void motor_processar(motor_t *m, float *buf, int n)
{
    const perfil_t *p = m->p;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i] + m->suav * (m->k[i] - m->alvo[i]);
        if (++m->ts_cont >= TS_PASSO) { m->ts_cont = 0; ts_atualizar(m); }   /* tone stack segue os knobs suavizados */
        float gdb = p->gain_db0 + (p->gain_db10 - p->gain_db0) * m->k[K_GAIN] * 0.1f;
        float gref = p->gain_db0 + 0.5f * (p->gain_db10 - p->gain_db0);    /* Gain 5 = nível de referência */
        float gv = mt_db(gdb), comp = mt_db(-p->gain_comp * (gdb - gref));
        float gm = mt_db(p->master_db0 + (p->master_db10 - p->master_db0) * m->k[K_MASTER] * 0.1f);
        float dp = (m->k[K_PRESENCE] - 5.0f) * 0.2f, pres = dp >= 0 ? p->pres_alto * dp : p->pres_baixo * dp;
        /* sobe para 96 kHz (meia-banda, ganho 2) */
        m->hin[m->iin] = buf[j];
        float par = 0.0f; int idx = m->iin;
        for (int t = 0; t < MB_NIMP; t++) { par += MB_IMP[t] * m->hin[idx]; idx = idx ? idx - 1 : 27; }
        int i13 = m->iin - 13; if (i13 < 0) i13 += 28;
        float imp = 2.0f * MB_CENTRO * m->hin[i13];
        m->iin = m->iin == 27 ? 0 : m->iin + 1;
        float v0 = cadeia(m, 2.0f * par, gv, gm, pres);
        float v1 = cadeia(m, imp, gv, gm, pres);
        /* volta para 48 kHz */
        m->hpar[m->ipar] = v0;
        float z = 0.0f; idx = m->ipar;
        for (int t = 0; t < MB_NIMP; t++) { z += MB_IMP[t] * m->hpar[idx]; idx = idx ? idx - 1 : 27; }
        m->ipar = m->ipar == 27 ? 0 : m->ipar + 1;
        z += MB_CENTRO * m->himp[m->iimp];                  /* v[2i-27] = ímpar do par i-14 (o mais antigo dos 14 guardados) */
        m->himp[m->iimp] = v1; m->iimp = m->iimp == 13 ? 0 : m->iimp + 1;
        z *= p->nivel * comp;
        /* limite suave só acima de 0,9 (sem clipping digital) */
        float az = abs_f(z);
        if (az > 0.9f) { float e = az - 0.9f; az = 0.9f + e / (1.0f + 10.0f * e); z = z < 0 ? -az : az; }
        buf[j] = z;
    }
}
