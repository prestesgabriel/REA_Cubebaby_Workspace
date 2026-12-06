/* Parte FRIA do motor v2 (ver motor2.h): iniciar e um passo de controle a cada 16 amostras. Mesmas fórmulas de
 * leve_frio.c (knobs suavizados, tone stack, ganhos, Presence), mais Cut, EQ extra e falante. Sem leitura de hardware. */
#include "motor2.h"

static float coef(float fc) { return mt_exp2(-6.28318531f * fc / M2_FS * 1.44269504f); }   /* exp(-2 pi fc/fs) = coef_exp */

float m2_ln(float x)                                     /* x = 2^e * n, n em [0,7071; 1,4142); ln n = 2 atanh((n-1)/(n+1)) */
{
    union { float f; unsigned u; } v; v.f = x;
    int e = (int)((v.u >> 23) & 255u) - 127;
    v.u = (v.u & 0x007FFFFFu) | 0x3F800000u;
    float n = v.f; if (n > 1.41421356f) { n *= 0.5f; e++; }
    float s = (n - 1.0f) / (n + 1.0f), w = s * s;      /* |s| <= 0,1716: erro < 3e-9 */
    return (float)e * 0.693147181f + 2.0f * s * (1.0f + w * (0.333333333f + w * (0.2f + w * (0.142857143f + w * 0.111111111f))));
}

static float m2_tan(float x)                             /* tan(x) para x <= 0,3 (fc <= 4,5 kHz): erro < 1e-5 */
{
    float w = x * x;
    return x * (1.0f + w * (0.333333333f + w * (0.133333333f + w * 0.0539682540f)));
}

static void svf_pico(svf2_t *f, float fc, float k, float mix)    /* y = x + mix * bp, bp = s/(s^2 + k s + 1) em fc */
{
    f->g = m2_tan(3.14159265f * fc / M2_FS); f->k = k; f->hh = 1.0f / (1.0f + k * f->g + f->g * f->g); f->mix = mix;
}

void m2_controle(m2_t *m)
{
    const perfil2_t *p = m->p; const perfil_t *rc = p->ts_rc;
    for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i] + m->suav * (m->k[i] - m->alvo[i]);
    float b[4], a[4];
    float l = motor_taper(m->k[K_BASS], rc->taper_bass); if (l < p->ts_lmin) l = p->ts_lmin;
    ts_analogico(rc, motor_taper(m->k[K_TREBLE], rc->taper_treble), motor_taper(m->k[K_MID], rc->taper_mid), l, b, a);
    ts_preparar(&m->ts, b, a, M2_FS);
    float gdb = p->gain_db0 + (p->gain_db10 - p->gain_db0) * m->k[K_GAIN] * 0.1f;
    float gref = p->gain_db0 + 0.5f * (p->gain_db10 - p->gain_db0);
    float gg = mt_db(gdb);
    for (int i = 0; i < m->n_est; i++) m->e[i].gv = (i == p->gain_pos) ? p->est[i].g * gg : p->est[i].g;
    m->saida = p->nivel * mt_db(-p->gain_comp * (gdb - gref));
    m->gm = mt_db(p->master_db0 + (p->master_db10 - p->master_db0) * m->k[K_MASTER] * 0.1f);
    if (m->cut) { m->pres = 0.0f; m->a_cut = 1.0f - coef(p->cut_fc0 * mt_exp2(m->cut_l2 * m->k[K_PRESENCE] * 0.1f)); }
    else { float dp = (m->k[K_PRESENCE] - 5.0f) * 0.2f; m->pres = dp >= 0 ? p->pres_alto * dp : p->pres_baixo * dp; }
    if (m->eq_on) {                                      /* pico RBJ: k = 1/(Q A), mix = (A^2 - 1) k, A = 10^(dB/40) */
        float A = mt_db(0.5f * p->eq_db * (m->k[K_MID] - 5.0f) * 0.2f), k = 1.0f / (p->eq_q * A);
        m->eq.k = k; m->eq.mix = (A * A - 1.0f) * k; m->eq.hh = 1.0f / (1.0f + k * m->eq.g + m->eq.g * m->eq.g);
    }
}

void m2_knobs(m2_t *m, const float k[K_N]) { for (int i = 0; i < K_N; i++) m->alvo[i] = k[i] < 0 ? 0 : k[i] > 10 ? 10 : k[i]; }
void m2_knobs_ja(m2_t *m, const float k[K_N]) { m2_knobs(m, k); for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i]; m2_controle(m); }

void m2_iniciar(m2_t *m, const perfil2_t *p)
{
    unsigned char *z = (unsigned char *)m; for (unsigned i = 0; i < sizeof(*m); i++) z[i] = 0;
    m->p = p;
    m->suav = mt_exp2(-6.28318531f * (1.0f / (6.28318531f * 0.020f)) / (M2_FS / (float)M2_PASSO) * 1.44269504f);   /* 20 ms */
    m->n_est = p->n_est > M2_MAX_EST ? M2_MAX_EST : p->n_est; m->ts_pos = p->ts_pos;
    m->adaa_pi = (p->adaa & M2_ADAA_PI) != 0; m->adaa_pot = (p->adaa & M2_ADAA_POWER) != 0;
    for (int i = 0; i < m->n_est; i++) {
        const est2_t *s = &p->est[i]; est2_m_t *e = &m->e[i];
        e->a = s->a; e->b = s->b; e->bias = s->bias; e->t = m2_sat(s->bias, s->a, s->b);
        e->ia2 = 1.0f / (s->a * s->a); e->ib2 = 1.0f / (s->b * s->b);
        e->hp_on = s->hp > 0.0f; e->a_hp = coef(s->hp);
        e->lp_on = s->lp > 0.0f; e->a_lp = 1.0f - coef(s->lp);
        e->u1 = s->bias;                                 /* entrada zero */
        e->adaa = (p->adaa >> i) & 1u;
    }
    m->c_pi = p->c_pi; m->ic2 = 1.0f / (p->c_pi * p->c_pi);
    m->beta = p->beta; m->gp = p->gp; m->sag = p->sag;
    m->a_hpp = coef(p->pres_fc);
    m->fb_on = p->fb_lp > 0.0f; m->a_fb = 1.0f - coef(p->fb_lp);
    m->a_hps = coef(p->hp_saida); m->a_lps = 1.0f - coef(p->lp_saida);
    m->sag_at = 1.0f - coef(1.0f / (6.28318531f * 0.005f));
    m->sag_rel = 1.0f - coef(1.0f / (6.28318531f * 0.150f));
    m->r1 = 1.0f;                                        /* sqrt(1 + 0^2) */
    m->cut = p->pres_tipo == M2_PRES_CUT;
    if (m->cut) m->cut_l2 = m2_ln(p->cut_fc10 / p->cut_fc0) * 1.44269504f;
    m->eq_on = p->eq_db != 0.0f;
    if (m->eq_on) svf_pico(&m->eq, p->eq_fc, 1.0f / p->eq_q, 0.0f);
    /* falante: Z = Re + s Le + R_es/(1 + Qms (s/w + w/s)) contra Zout; H/H_medios = pico (ressonância) x prateleira (Le):
     *   pico exato sem Le: 1 + K * bp normalizado com Q' = Qms/(1+kap), kap = R_es/(Re+Zout), K = Zout R_es/(Re (Re+Zout+R_es));
     *   prateleira exata sem ressonância: (1 + s Le/Re)/(1 + s Le/(Re+Zout)) = 1 + (Zout/Re) * HP(corte em fle (1 + Zout/Re)). */
    m->spk_on = p->spk_fres > 0.0f;
    if (m->spk_on) {
        float zo = p->spk_zout_re, rs = p->spk_res_re, kap = rs / (1.0f + zo), K = zo * rs / (1.0f + zo + rs);
        float k = (1.0f + kap) / p->spk_qms;
        svf_pico(&m->res, p->spk_fres, k, K * k);
        m->le_mix = zo; m->a_le = coef(p->spk_fle * (1.0f + zo));
    }
    const float k5[K_N] = { 5, 5, 5, 5, 5, 5 };
    m2_knobs_ja(m, k5);
}
