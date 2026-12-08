#include "mod_orig.h"

#ifdef HOST_TEST
#define MOD_LINHA_PTR(e) ((e)->linha)
#define MOD_AP_L(e)      ((e)->ap_l)
#define MOD_POS(e)       ((e)->pos)
#else
#define MOD_LINHA_PTR(e) ((float *)0x008184F4u)
#define MOD_AP_L(e)      ((float *)0x008184C4u)
#define MOD_POS(e)       (*(volatile int16_t *)0x00819304u)
#endif

static float lfo_forma(uint8_t forma_100, float fase)
{
    if (fase >= 1.0f) fase -= (float)(int)fase;
    if (fase < 0.0f)  fase += 1.0f;
    float seno = (cb2_sin_ciclo(fase + 0.75f) + 1.0f) * 0.5f;
    if (forma_100 == 0u) return seno;
    float tri = (fase < 0.5f) ? (fase * 2.0f) : (2.0f - fase * 2.0f);
    uint8_t f = (forma_100 > 100u) ? 100u : forma_100;
    if (f <= 50u) {
        float t = (float)f * 0.02f;
        return seno + (tri - seno) * t;
    }
    float t = (float)(f - 50u) * 0.02f;
    return tri + (fase - tri) * t;
}

static float bq_step_4(float x, const float co[5], float *st)
{
    float y = x * co[0] + st[0] * co[1] + st[1] * co[2] - st[2] * co[3] - st[3] * co[4];
    st[1] = st[0]; st[0] = x; st[3] = st[2]; st[2] = y;
    return y;
}

static float ler_anel(const float *linha, int pos, int tam, float atraso)
{
    float d = (float)pos - atraso;
    while (d < 0.0f) d += (float)tam;
    int i = (int)d;
    if (i >= tam) i %= tam;
    int j = i + 1;
    if (j >= tam) j = 0;
    float fr = d - (float)i;
    return (1.0f - fr) * linha[i] + fr * linha[j];
}

void cb2_mod_iniciar(cb2_mod_est_t *e)
{
    float *lin = MOD_LINHA_PTR(e);
    float *apl = MOD_AP_L(e);
    for (unsigned i = 0; i < CB2_MOD_LINHA; i++) lin[i] = 0.0f;
    for (int i = 0; i < 12; i++) { apl[i] = 0.0f; e->ap_r[i] = 0.0f; }
    for (int i = 0; i < 2; i++) {
        cb2_biquad_zera(&e->pre_l[i]); cb2_biquad_identidade(&e->pre_l[i]);
        cb2_biquad_zera(&e->pre_r[i]); cb2_biquad_identidade(&e->pre_r[i]);
    }
    MOD_POS(e) = 0;
    e->fase = 0.0f;
    e->init = 1u;
    e->tipo_atual = 0xFFu;
    e->ester_atual = 0xFFu;
}

void cb2_mod_processar(
    cb2_mod_est_t *e,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n,
    int ativo,
    uint8_t tipo,
    uint8_t flags,
    uint8_t lfo_forma_100,
    uint8_t rate_100,
    uint8_t depth_100,
    uint8_t mix_100,
    uint8_t fb_100,
    uint8_t fmin_100,
    uint8_t fmax_100)
{
    if (!e->init) cb2_mod_iniciar(e);
    if (!ativo) return;

    uint8_t st_out = (flags & 1u) ? 1u : 0u;
    if (tipo >= 6u) tipo = 5u;

    if (e->tipo_atual != tipo || e->ester_atual != st_out) {
        cb2_mod_iniciar(e);
        e->tipo_atual = tipo;
        e->ester_atual = st_out;
        /* Filtros suaves estilo original para chorus/flanger/wah */
        cb2_rbj_lowpass(&e->pre_l[0], 6500.0f, 0.7071f, 48000.0f);
        cb2_rbj_lowpass(&e->pre_r[0], 6500.0f, 0.7071f, 48000.0f);
    }

    int st_in = *is_stereo;
    if (st_out && !st_in) {
        for (int i = 0; i < n; i++) bufR[i] = bufL[i];
        *is_stereo = 1;
        st_in = 1;
    }

    uint8_t lfo_f = lfo_forma_100;
    uint8_t stages = (uint8_t)(((flags >> 4) & 3u) + 1u);
    if (stages > 3u) stages = 3u;

    float rate_hz = 0.05f + (float)rate_100 * 0.08f; /* 0.05..8.05 Hz */
    float passo = rate_hz * (1.0f / 48000.0f);
    float depth = cb2_clampf((float)depth_100 * 0.01f, 0.0f, 1.0f);
    float mix   = cb2_clampf((float)mix_100 * 0.01f, 0.0f, 1.0f);
    float fb    = cb2_clampf((float)fb_100 * 0.0085f, 0.0f, 0.85f); /* max 0.85 para estabilidade */
    float fmin  = 40.0f + (float)fmin_100 * 39.6f;     /* 40..4000 Hz */
    float fmax  = 200.0f + (float)fmax_100 * 118.0f;   /* 200..12000 Hz */
    if (fmax < fmin + 50.0f) fmax = fmin + 50.0f;

    float *lin = MOD_LINHA_PTR(e);
    float *apl = MOD_AP_L(e);
    float *apr = e->ap_r;
    float ph = e->fase;

    if (tipo == 5u) {
        /* CHORUS: 2 vozes defasadas em 180 deg (corrige bug das 2 vozes identicas do original).
         * Se entrada ja estereo (dupla linha), divide 900 -> 450 L + 450 R. */
        int tam = (st_out && st_in) ? 450 : 900;
        float centro = (tam == 450) ? 180.0f : 380.0f;
        float swing  = (tam == 450) ? (depth * 240.0f) : (depth * 480.0f);
        int pos = (int)MOD_POS(e);
        if (pos >= tam) pos = 0;

        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float l1 = lfo_forma(lfo_f, ph);
            float l2 = lfo_forma(lfo_f, ph + 0.5f);
            float xl = bufL[i];
            float xr = st_in ? bufR[i] : xl;
            if (st_out) {
                float wl = ler_anel(lin, pos, tam, centro + l1 * swing);
                float wr = ler_anel(lin + ((tam == 450) ? 450 : 0), pos, tam, centro + l2 * swing);
                wl = cb2_biquad_step(&e->pre_l[0], wl);
                wr = cb2_biquad_step(&e->pre_r[0], wr);
                lin[pos] = xl + fb * wl;
                if (tam == 450) lin[450 + pos] = xr + fb * wr;
                bufL[i] = mix * wl + (1.0f - mix) * xl;
                bufR[i] = mix * wr + (1.0f - mix) * xr;
            } else {
                float r1 = ler_anel(lin, pos, tam, centro + l1 * swing);
                float r2 = ler_anel(lin, pos, tam, centro + l2 * swing);
                float w = cb2_biquad_step(&e->pre_l[0], (r1 + r2) * 0.5f);
                lin[pos] = xl + fb * w;
                bufL[i] = mix * w + (1.0f - mix) * xl;
                if (st_in) {
                    float w2 = cb2_biquad_step(&e->pre_r[0], r2);
                    bufR[i] = mix * w2 + (1.0f - mix) * xr;
                }
            }
            if (++pos >= tam) pos = 0;
        }
        MOD_POS(e) = (int16_t)pos;
    } else if (tipo == 0u) {
        /* FLANGER: 1..15 ms com feedback; em estereo L/R defasados em 180 deg */
        int tam = (st_out && st_in) ? 450 : 900;
        float swing = depth * ((tam == 450) ? 400.0f : 800.0f);
        int pos = (int)MOD_POS(e);
        if (pos >= tam) pos = 0;
        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float l1 = lfo_forma(lfo_f, ph);
            float l2 = lfo_forma(lfo_f, ph + 0.5f);
            float xl = bufL[i];
            float xr = st_in ? bufR[i] : xl;
            float wl = ler_anel(lin, pos, tam, 4.0f + l1 * swing);
            wl = cb2_biquad_step(&e->pre_l[0], wl);
            lin[pos] = xl + fb * wl;
            bufL[i] = mix * wl + (1.0f - mix) * xl;
            if (st_out) {
                float wr = ler_anel(lin + ((tam == 450) ? 450 : 0), pos, tam, 4.0f + l2 * swing);
                wr = cb2_biquad_step(&e->pre_r[0], wr);
                if (tam == 450) lin[450 + pos] = xr + fb * wr;
                bufR[i] = mix * wr + (1.0f - mix) * xr;
            } else if (st_in) {
                bufR[i] = mix * wl + (1.0f - mix) * xr;
            }
            if (++pos >= tam) pos = 0;
        }
        MOD_POS(e) = (int16_t)pos;
    } else if (tipo == 1u) {
        /* TREMOLO / AUTO-PAN: modulo original corrigido + Auto-Pan quando Estereo ativo */
        float eff_d = depth * mix;
        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float gl = 1.0f - lfo_forma(lfo_f, ph) * eff_d;
            bufL[i] *= gl;
            if (st_out) {
                float gr = 1.0f - lfo_forma(lfo_f, ph + 0.5f) * eff_d;
                bufR[i] *= gr;
            } else if (st_in) {
                bufR[i] *= gl;
            }
        }
    } else if (tipo == 2u) {
        /* PHASER: ate 3 all-pass de 2a ordem varridos (equivalente ao original, c/ estereo L/R defasado) */
        const float largura = 5000.0f;
        float t = cb2_tan_rad((largura * 3.1415927f) * 2.0833333e-05f);
        float a = (t - 1.0f) / (t + 1.0f);
        float um_a = 1.0f - a;
        float span = (fmax - fmin) * depth;
        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float fL = fmin + lfo_forma(lfo_f, ph) * span;
            float b1L = -cb2_cos_rad((fL * 6.2831855f) * 2.0833333e-05f) * um_a;
            float coL[5] = { -a, b1L, 1.0f, b1L, -a };
            float xl = bufL[i], yl = xl + fb * 0.4f * apl[4 * (stages - 1) + 2];
            for (int k = 0; k < stages; k++) yl = bq_step_4(yl, coL, apl + 4 * k);
            bufL[i] = mix * yl + (1.0f - mix * 0.45f) * xl;
            if (st_out) {
                float fR = fmin + lfo_forma(lfo_f, ph + 0.5f) * span;
                float b1R = -cb2_cos_rad((fR * 6.2831855f) * 2.0833333e-05f) * um_a;
                float coR[5] = { -a, b1R, 1.0f, b1R, -a };
                float xr = bufR[i], yr = xr + fb * 0.4f * apr[4 * (stages - 1) + 2];
                for (int k = 0; k < stages; k++) yr = bq_step_4(yr, coR, apr + 4 * k);
                bufR[i] = mix * yr + (1.0f - mix * 0.45f) * xr;
            } else if (st_in) {
                float xr = bufR[i], yr = xr + fb * 0.4f * apr[4 * (stages - 1) + 2];
                for (int k = 0; k < stages; k++) yr = bq_step_4(yr, coL, apr + 4 * k);
                bufR[i] = mix * yr + (1.0f - mix * 0.45f) * xr;
            }
        }
    } else if (tipo == 3u) {
        /* AUTO-WAH: passa-banda all-pass varrido pelo LFO */
        float span = (fmax - fmin) * depth;
        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float fL = fmin + lfo_forma(lfo_f, ph) * span;
            float tL = cb2_tan_rad(((fL * 0.5f) * 3.1415927f) * 2.0833333e-05f);
            float aL = (tL - 1.0f) / (tL + 1.0f);
            float b0L = (aL + 1.0f) * 0.5f;
            float coL[5] = { b0L, 0.0f, -b0L, -cb2_cos_rad((fL * 6.2831855f) * 2.0833333e-05f) * (1.0f - aL), -aL };
            float xl = bufL[i], yl = bq_step_4(xl, coL, apl + 8);
            bufL[i] = mix * yl + (1.0f - mix) * xl;
            if (st_out) {
                float fR = fmin + lfo_forma(lfo_f, ph + 0.25f) * span;
                float tR = cb2_tan_rad(((fR * 0.5f) * 3.1415927f) * 2.0833333e-05f);
                float aR = (tR - 1.0f) / (tR + 1.0f);
                float b0R = (aR + 1.0f) * 0.5f;
                float coR[5] = { b0R, 0.0f, -b0R, -cb2_cos_rad((fR * 6.2831855f) * 2.0833333e-05f) * (1.0f - aR), -aR };
                float xr = bufR[i], yr = bq_step_4(xr, coR, apr + 8);
                bufR[i] = mix * yr + (1.0f - mix) * xr;
            } else if (st_in) {
                float xr = bufR[i], yr = bq_step_4(xr, coL, apr + 8);
                bufR[i] = mix * yr + (1.0f - mix) * xr;
            }
        }
    } else {
        /* TIPO 4: FILTRO VARRIDO RESSONANTE (corrigido para 48000 Hz) */
        float span = (fmax - fmin) * depth;
        float qmul = 0.08f + (1.0f - fb) * 0.45f; /* mais fb = pico mais estreito/ressonante */
        for (int i = 0; i < n; i++) {
            ph += passo; if (ph >= 1.0f) ph -= 1.0f;
            float fL = fmin + lfo_forma(lfo_f, ph) * span;
            float wL = (fL * 6.2831855f) * 2.0833333e-05f;
            float kL = wL * qmul; if (kL > 0.65f) kL = 0.65f;
            float ukL = 1.0f - kL, b0L = kL * ukL, cL = cb2_cos_rad(wL);
            float coL[5] = { b0L, 0.0f, -b0L, -2.0f * cL * ukL, ukL * ukL };
            float xl = bufL[i], yl = bq_step_4(xl, coL, apl + 8);
            bufL[i] = mix * yl + (1.0f - mix) * xl;
            if (st_out) {
                float fR = fmin + lfo_forma(lfo_f, ph + 0.25f) * span;
                float wR = (fR * 6.2831855f) * 2.0833333e-05f;
                float kR = wR * qmul; if (kR > 0.65f) kR = 0.65f;
                float ukR = 1.0f - kR, b0R = kR * ukR, cR = cb2_cos_rad(wR);
                float coR[5] = { b0R, 0.0f, -b0R, -2.0f * cR * ukR, ukR * ukR };
                float xr = bufR[i], yr = bq_step_4(xr, coR, apr + 8);
                bufR[i] = mix * yr + (1.0f - mix) * xr;
            } else if (st_in) {
                float xr = bufR[i], yr = bq_step_4(xr, coL, apr + 8);
                bufR[i] = mix * yr + (1.0f - mix) * xr;
            }
        }
    }
    e->fase = ph;
}
