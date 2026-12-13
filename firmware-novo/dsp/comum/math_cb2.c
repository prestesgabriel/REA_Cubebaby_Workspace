#include "math_cb2.h"
#include "seno_tab.h"

static float interp_seno01(float f)
{
    /* traz f para [0, 1) */
    int32_t k = (int32_t)f;
    if (f < 0.0f && (float)k != f) k -= 1;
    f -= (float)k;
    if (f < 0.0f) f = 0.0f;
    if (f >= 1.0f) f -= 1.0f;
    float fi = f * 512.0f;
    uint32_t idx = (uint32_t)fi;
    if (idx > 511u) idx = 511u;
    float fr = fi - (float)idx;
    return (1.0f - fr) * CB2_SENO_TAB[idx] + fr * CB2_SENO_TAB[idx + 1u];
}

float cb2_sin_ciclo(float fase01) { return interp_seno01(fase01); }
float cb2_cos_ciclo(float fase01) { return interp_seno01(fase01 + 0.25f); }
float cb2_sin_rad(float rad)      { return interp_seno01(rad * 0.15915493667f); }
float cb2_cos_rad(float rad)      { return interp_seno01(rad * 0.15915493667f + 0.25f); }

float cb2_tan_rad(float rad)
{
    float c = cb2_cos_rad(rad);
    float s = cb2_sin_rad(rad);
    if (c > -1e-4f && c < 1e-4f) c = (c < 0.0f) ? -1e-4f : 1e-4f;
    return s / c;
}

float cb2_exp2f(float x)
{
    if (x < -20.0f) return 0.0f;
    if (x > 20.0f)  x = 20.0f;
    int32_t k = (int32_t)x;
    if (x < 0.0f && (float)k != x) k -= 1;
    float f = x - (float)k;
    /* Polinomio minimax grau 4 em [0, 1] para 2^f */
    float p = 1.0f + f * (0.69314718f + f * (0.24022651f + f * (0.05550411f + f * 0.010186f)));
    if (k >= 0) return p * (float)(1u << (uint32_t)k);
    return p / (float)(1u << (uint32_t)(-k));
}

float cb2_db_lin(float db)
{
    /* 10^(db/20) = 2^(db * log2(10)/20) = 2^(db * 0.166096405f) */
    return cb2_exp2f(db * 0.166096405f);
}

float cb2_tanh_suave(float x)
{
    if (x > 3.0f) return 1.0f;
    if (x < -3.0f) return -1.0f;
    float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

void cb2_biquad_zera(cb2_biquad_t *q)
{
    q->x1 = 0.0f; q->x2 = 0.0f; q->y1 = 0.0f; q->y2 = 0.0f;
}

void cb2_biquad_identidade(cb2_biquad_t *q)
{
    q->b0 = 1.0f; q->b1 = 0.0f; q->b2 = 0.0f; q->a1 = 0.0f; q->a2 = 0.0f;
}

static void rbj_set(cb2_biquad_t *q, float b0, float b1, float b2, float a0, float a1, float a2)
{
    float inv = 1.0f / a0;
    q->b0 = b0 * inv; q->b1 = b1 * inv; q->b2 = b2 * inv;
    q->a1 = a1 * inv; q->a2 = a2 * inv;
}

void cb2_rbj_lowshelf(cb2_biquad_t *q, float fc, float qval, float db, float fs)
{
    if (db > -0.05f && db < 0.05f) { cb2_biquad_identidade(q); return; }
    float A = cb2_exp2f(db * 0.083048202f); /* 10^(db/40) */
    float sqA = cb2_exp2f(db * 0.041524101f); /* sqrt(A) = 10^(db/80) */
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    float two_sqA_al = 2.0f * sqA * al;
    rbj_set(q,
        A * ((A + 1.0f) - (A - 1.0f) * cw + two_sqA_al),
        2.0f * A * ((A - 1.0f) - (A + 1.0f) * cw),
        A * ((A + 1.0f) - (A - 1.0f) * cw - two_sqA_al),
        (A + 1.0f) + (A - 1.0f) * cw + two_sqA_al,
        -2.0f * ((A - 1.0f) + (A + 1.0f) * cw),
        (A + 1.0f) + (A - 1.0f) * cw - two_sqA_al);
}

void cb2_rbj_peaking(cb2_biquad_t *q, float fc, float qval, float db, float fs)
{
    if (db > -0.05f && db < 0.05f) { cb2_biquad_identidade(q); return; }
    float A = cb2_exp2f(db * 0.083048202f);
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    rbj_set(q,
        1.0f + al * A, -2.0f * cw, 1.0f - al * A,
        1.0f + al / A, -2.0f * cw, 1.0f - al / A);
}

void cb2_rbj_highshelf(cb2_biquad_t *q, float fc, float qval, float db, float fs)
{
    if (db > -0.05f && db < 0.05f) { cb2_biquad_identidade(q); return; }
    float A = cb2_exp2f(db * 0.083048202f);
    float sqA = cb2_exp2f(db * 0.041524101f);
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    float two_sqA_al = 2.0f * sqA * al;
    rbj_set(q,
        A * ((A + 1.0f) + (A - 1.0f) * cw + two_sqA_al),
        -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cw),
        A * ((A + 1.0f) + (A - 1.0f) * cw - two_sqA_al),
        (A + 1.0f) - (A - 1.0f) * cw + two_sqA_al,
        2.0f * ((A - 1.0f) - (A + 1.0f) * cw),
        (A + 1.0f) - (A - 1.0f) * cw - two_sqA_al);
}

#if !defined(CB2_RAMDSP_BLOB) || defined(CB2_RAM2_MATH)
void cb2_rbj_lowpass(cb2_biquad_t *q, float fc, float qval, float fs)
{
    if (fc >= fs * 0.45f) fc = fs * 0.45f;
    if (fc < 20.0f) fc = 20.0f;
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    float um_c = 1.0f - cw;
    rbj_set(q, um_c * 0.5f, um_c, um_c * 0.5f, 1.0f + al, -2.0f * cw, 1.0f - al);
}

void cb2_rbj_highpass(cb2_biquad_t *q, float fc, float qval, float fs)
{
    if (fc >= fs * 0.45f) fc = fs * 0.45f;
    if (fc < 20.0f) fc = 20.0f;
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    float um_c = 1.0f + cw;
    rbj_set(q, um_c * 0.5f, -um_c, um_c * 0.5f, 1.0f + al, -2.0f * cw, 1.0f - al);
}
#endif

#if !defined(CB2_RAMDSP_BLOB) /* 13/12: fora da RAM2 (sem chamador) */
void cb2_rbj_bandpass(cb2_biquad_t *q, float fc, float qval, float fs)
{
    if (fc >= fs * 0.45f) fc = fs * 0.45f;
    if (fc < 20.0f) fc = 20.0f;
    float w0 = 6.2831853f * fc / fs;
    float cw = cb2_cos_rad(w0), sw = cb2_sin_rad(w0);
    float al = sw / (2.0f * qval);
    rbj_set(q, al, 0.0f, -al, 1.0f + al, -2.0f * cw, 1.0f - al);
}
#endif

void cb2_decimar_2x(const float *x, float *y, int n, float *st)
{
    float ant = st[0];
    for (int i = 0; i < n; i++) {
        float v = x[i];
        if ((i & 1) == 0) {
            float a = -st[1] * 0.26628807f + v;
            float b = -st[2] * 0.74536455f + ant;
            float s1 = a * 0.26628807f + st[1];
            float s2 = b * 0.74536455f + st[2];
            st[1] = a; st[2] = b;
            y[i >> 1] = (s1 + s2) * 0.5f;
        }
        ant = v;
    }
    st[0] = ant;
}
