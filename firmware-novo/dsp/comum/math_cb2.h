/* Utilitarios matematicos, trigonometria por tabela ROM, filtros RBJ e decimador 2x em float32.
 * Zero double, zero libm: seguro para ARM Cortex-M4 com -Wdouble-promotion -ffp-contract=off. */
#ifndef CB2_MATH_H
#define CB2_MATH_H

#include <stdint.h>

typedef struct {
    float b0, b1, b2, a1, a2;
    float x1, x2, y1, y2;
} cb2_biquad_t;

float cb2_sin_ciclo(float fase01); /* sen(2*pi*fase), fase qualquer real */
float cb2_cos_ciclo(float fase01); /* cos(2*pi*fase) */
float cb2_sin_rad(float rad);
float cb2_cos_rad(float rad);
float cb2_tan_rad(float rad);
float cb2_exp2f(float x);          /* 2^x preciso em float32 */
float cb2_db_lin(float db);        /* 10^(db/20) */
float cb2_tanh_suave(float x);     /* aproximacao suave para saturacao Analog/Tape */

static inline float cb2_fabsf(float x)
{
    return (x < 0.0f) ? -x : x;
}

static inline float cb2_sqrtf(float x)
{
    if (x <= 0.0f) return 0.0f;
#if defined(__ARM_FP) && (__ARM_FP & 4)
    float r;
    __asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
#else
    return __builtin_sqrtf(x);
#endif
}

static inline void cb2_copiar_biquad(cb2_biquad_t *d, const cb2_biquad_t *s)
{
    d->b0 = s->b0; d->b1 = s->b1; d->b2 = s->b2; d->a1 = s->a1; d->a2 = s->a2;
    d->x1 = s->x1; d->x2 = s->x2; d->y1 = s->y1; d->y2 = s->y2;
}

void cb2_biquad_zera(cb2_biquad_t *q);
void cb2_biquad_identidade(cb2_biquad_t *q);
void cb2_rbj_lowshelf(cb2_biquad_t *q, float fc, float qval, float db, float fs);
void cb2_rbj_peaking(cb2_biquad_t *q, float fc, float qval, float db, float fs);
void cb2_rbj_highshelf(cb2_biquad_t *q, float fc, float qval, float db, float fs);
void cb2_rbj_lowpass(cb2_biquad_t *q, float fc, float qval, float fs);
void cb2_rbj_highpass(cb2_biquad_t *q, float fc, float qval, float fs);
void cb2_rbj_bandpass(cb2_biquad_t *q, float fc, float qval, float fs);

#if defined(CB2_RAMDSP_BLOB)
float cb2_biquad_step(cb2_biquad_t *q, float x);
#else
static inline float cb2_biquad_step(cb2_biquad_t *q, float x)
{
    float y = q->b0 * x + q->b1 * q->x1 + q->b2 * q->x2 - q->a1 * q->y1 - q->a2 * q->y2;
    q->x2 = q->x1;
    q->x1 = x;
    q->y2 = q->y1;
    q->y1 = y;
    return y;
}
#endif

static inline __attribute__((always_inline)) int32_t cb2_cvt_s32(float x)
{
    if (x != x) return 0;
    if (x >= 2147483648.0f) return 2147483647;
    if (x <= -2147483648.0f) return (-2147483647 - 1);
    return (int32_t)x;
}

static inline int16_t cb2_cvt_q15(float x)
{
    float v = x * 32768.0f;
    if (v != v) return 0;
    if (v >= 32767.0f) return 32767;
    if (v <= -32768.0f) return -32768;
    return (int16_t)(int32_t)v;
}

static inline float cb2_clampf(float x, float lo, float hi)
{
    if (x != x) return 0.0f;
    return (x > hi) ? hi : ((x < lo) ? lo : x);
}

/* Decimador meia-banda 2x do firmware original (0x8355D0), st = float[3]. */
void cb2_decimar_2x(const float *x, float *y, int n, float *st);

static inline float cb2_decimar_par(float v0, float v1, float *st)
{
    float ant = st[0];
    float a = -st[1] * 0.26628807f + v0;
    float b = -st[2] * 0.74536455f + ant;
    float s1 = a * 0.26628807f + st[1];
    float s2 = b * 0.74536455f + st[2];
    st[1] = a; st[2] = b;
    st[0] = v1;
    return (s1 + s2) * 0.5f;
}

#endif
