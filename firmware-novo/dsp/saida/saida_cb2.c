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

    /* 13/12: um laço só (menor, para caber no blob da RAM1); dá os mesmos bits dos 3 laços de antes:
     * mono = (L+R)/2 se estéreo, senão L; sem Saída Mono e sem estéreo, R = L. */
    for (int i = 0; i < n; i++) {
        g += dg;
        float l = bufL[i];
        float r = is_stereo ? bufR[i] : l;
        if (saida_mono && is_stereo) { l = (l + r) * 0.5f; r = l; }
        bufL[i] = cb2_clampf(l * g, -0.99989998f, 0.99989998f);
        bufR[i] = cb2_clampf(r * g, -0.99989998f, 0.99989998f);
    }
}
