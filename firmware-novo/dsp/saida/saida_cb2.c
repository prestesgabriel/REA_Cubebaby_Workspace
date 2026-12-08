#include "saida_cb2.h"
#include "../comum/math_cb2.h"

void cb2_saida_iniciar(cb2_saida_est_t *e)
{
    e->vol_cur = 0.0f;
    e->master_cur = 1.0f;
    e->init = 1u;
}

void cb2_saida_finalizar(
    cb2_saida_est_t *e,
    float *bufL,
    float *bufR,
    int is_stereo,
    int n,
    float vol_alvo,
    float master_alvo,
    int saida_mono)
{
    if (!e->init) cb2_saida_iniciar(e);

    float v0 = e->vol_cur;
    float v1 = v0;
    if (vol_alvo > v0) {
        float u = v0 + 0.05f;
        v1 = (vol_alvo >= u) ? u : vol_alvo;
    } else {
        float u = v0 - 0.05f;
        v1 = (vol_alvo <= u) ? u : vol_alvo;
    }
    e->vol_cur = v1;

    float m0 = e->master_cur;
    float m1 = m0 + 0.125f * (master_alvo - m0);
    if (cb2_fabsf(master_alvo - m1) < 1e-4f) m1 = master_alvo;
    e->master_cur = m1;

    float g0 = v0 * m0;
    float g1 = v1 * m1;
    float dg = (n > 0) ? (g1 - g0) / (float)n : 0.0f;
    float g = g0;

    if (saida_mono) {
        for (int i = 0; i < n; i++) {
            g += dg;
            float mono = is_stereo ? (bufL[i] + bufR[i]) * 0.5f : bufL[i];
            float y = cb2_clampf(mono * g, -0.99989998f, 0.99989998f);
            bufL[i] = y;
            bufR[i] = y;
        }
    } else if (is_stereo) {
        for (int i = 0; i < n; i++) {
            g += dg;
            bufL[i] = cb2_clampf(bufL[i] * g, -0.99989998f, 0.99989998f);
            bufR[i] = cb2_clampf(bufR[i] * g, -0.99989998f, 0.99989998f);
        }
    } else {
        for (int i = 0; i < n; i++) {
            g += dg;
            float y = cb2_clampf(bufL[i] * g, -0.99989998f, 0.99989998f);
            bufL[i] = y;
            bufR[i] = y;
        }
    }
}
