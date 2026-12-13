#include "mod_orig.h"
#include "../../sistema/base/cb2_proto.h"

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

/* Segunda onda, defasada meio ciclo (180 graus). Nas formas Seno..Triangulo (0..50) ela e o
 * ESPELHO exato da primeira (1 - l1), entao nao precisa de outra conta de seno por amostra.
 * So a Serra (>50) nao tem essa simetria e e calculada de novo. */
static float lfo_oposto(uint8_t forma_100, float l1, float fase)
{
    if (forma_100 <= 50u) return 1.0f - l1;
    return lfo_forma(forma_100, fase + 0.5f);
}

/* Phaser/Auto-Wah/Filtro Varrido: o LFO e lento (<= 8 Hz), entao a trigonometria e a divisao dos
 * coeficientes sao calculadas so a cada MOD_GRUPO amostras e interpoladas linearmente entre elas
 * (antes: 1 vez por amostra). A fase do LFO continua avancando amostra a amostra, como antes. */
#define MOD_GRUPO 8

static float bq_step_4(float x, const float co[5], float *st)
{
    float y = x * co[0] + st[0] * co[1] + st[1] * co[2] - st[2] * co[3] - st[3] * co[4];
    st[1] = st[0]; st[0] = x; st[3] = st[2]; st[2] = y;
    return y;
}

static inline float ler_anel(const float *linha, int pos, int tam, float atraso)
{
    float d = (float)pos - atraso;
    while (d < 0.0f) d += (float)tam;
    int i = (int)d;
    float fr = d - (float)i; /* 10/12: fração antes da volta (d arredondado para tam dava fr = tam) */
    if (i >= tam) i %= tam;
    int j = i + 1;
    if (j >= tam) j = 0;
    return (1.0f - fr) * linha[i] + fr * linha[j];
}

/* Coeficiente do phaser que muda com o LFO (so o b1; os outros 4 sao fixos). */
static float phaser_b1(float fmin, float span, float lfo, float um_a)
{
    float f = fmin + lfo * span;
    return -cb2_cos_rad((f * 6.2831855f) * 2.0833333e-05f) * um_a;
}

/* Os 3 coeficientes do passa-banda (Auto-Wah e Filtro Varrido) que mudam com o LFO:
 * b0 (e -b0 no 3o termo), c3 (= a1) e c4 (= a2). O 2o termo e sempre 0. */
#if !defined(CB2_RAMDSP_BLOB)
typedef struct { float b0, c3, c4; } mod_banda_t;

static mod_banda_t banda_coef(uint8_t tipo, float fmin, float span, float qmul, float lfo)
{
    mod_banda_t r;
    float f = fmin + lfo * span;
    if (tipo == 3u) {
        /* AUTO-WAH */
        float t = cb2_tan_rad(((f * 0.5f) * 3.1415927f) * 2.0833333e-05f);
        float a = (t - 1.0f) / (t + 1.0f);
        r.b0 = (a + 1.0f) * 0.5f;
        r.c3 = -cb2_cos_rad((f * 6.2831855f) * 2.0833333e-05f) * (1.0f - a);
        r.c4 = -a;
    } else {
        /* FILTRO VARRIDO RESSONANTE (corrigido para 48000 Hz) */
        float w = (f * 6.2831855f) * 2.0833333e-05f;
        float k = w * qmul; if (k > 0.65f) k = 0.65f;
        float uk = 1.0f - k;
        r.b0 = k * uk;
        r.c3 = -2.0f * cb2_cos_rad(w) * uk;
        r.c4 = uk * uk;
    }
    return r;
}
#endif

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
    if (tipo >= CB2_MOD_N) tipo = CB2_MOD_CHORUS;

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
         * Se entrada ja estereo (dupla linha), divide 900 -> 450 L + 450 R.
         * LFO calculado a cada MOD_GRUPO amostras (como Phaser/Wah) para cortar 8x as chamadas de seno. */
        int tam = (st_out && st_in) ? 450 : 900;
        float centro = (tam == 450) ? 180.0f : 380.0f;
        float swing  = (tam == 450) ? (depth * 240.0f) : (depth * 480.0f);
        int pos = (int)MOD_POS(e);
        if (pos >= tam) pos = 0;
        float pg = ph;
        float l0 = lfo_forma(lfo_f, pg);

        for (int i0 = 0; i0 < n; i0 += MOD_GRUPO) {
            int m = (n - i0 < MOD_GRUPO) ? (n - i0) : MOD_GRUPO;
            float pf = pg;
            for (int j = 0; j < m; j++) { pf += passo; if (pf >= 1.0f) pf -= 1.0f; }
            float l_end = lfo_forma(lfo_f, pf);
            float dl = (l_end - l0) * (1.0f / (float)m);
            float l1 = l0;
            int exato = (lfo_f > 0u) && ((int)(pg * 2.0f) != (int)(pf * 2.0f));
            float pj = pg;
            for (int i = i0; i < i0 + m; i++) {
                if (exato) {
                    pj += passo; if (pj >= 1.0f) pj -= 1.0f;
                    l1 = lfo_forma(lfo_f, pj);
                } else {
                    l1 += dl;
                }
                float l2 = lfo_oposto(lfo_f, l1, exato ? pj : pf);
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
            pg = pf; l0 = l_end;
        }
        ph = pg;
        MOD_POS(e) = (int16_t)pos;
    } else if (tipo == 0u) {
        /* FLANGER: 1..15 ms com feedback; em estereo L/R defasados em 180 deg */
        int tam = (st_out && st_in) ? 450 : 900;
        float swing = depth * ((tam == 450) ? 400.0f : 800.0f);
        int pos = (int)MOD_POS(e);
        if (pos >= tam) pos = 0;
        float pg = ph;
        float l0 = lfo_forma(lfo_f, pg);
        for (int i0 = 0; i0 < n; i0 += MOD_GRUPO) {
            int m = (n - i0 < MOD_GRUPO) ? (n - i0) : MOD_GRUPO;
            float pf = pg;
            for (int j = 0; j < m; j++) { pf += passo; if (pf >= 1.0f) pf -= 1.0f; }
            float l_end = lfo_forma(lfo_f, pf);
            float dl = (l_end - l0) * (1.0f / (float)m);
            float l1 = l0;
            int exato = (lfo_f > 0u) && ((int)(pg * 2.0f) != (int)(pf * 2.0f));
            float pj = pg;
            for (int i = i0; i < i0 + m; i++) {
                if (exato) {
                    pj += passo; if (pj >= 1.0f) pj -= 1.0f;
                    l1 = lfo_forma(lfo_f, pj);
                } else {
                    l1 += dl;
                }
                float l2 = lfo_oposto(lfo_f, l1, exato ? pj : pf);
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
            pg = pf; l0 = l_end;
        }
        ph = pg;
        MOD_POS(e) = (int16_t)pos;
    } else if (tipo == 1u) {
        /* TREMOLO / AUTO-PAN: modulo original corrigido + Auto-Pan quando Estereo ativo */
        float eff_d = depth * mix;
        float pg = ph;
        float l0 = lfo_forma(lfo_f, pg);
        for (int i0 = 0; i0 < n; i0 += MOD_GRUPO) {
            int m = (n - i0 < MOD_GRUPO) ? (n - i0) : MOD_GRUPO;
            float pf = pg;
            for (int j = 0; j < m; j++) { pf += passo; if (pf >= 1.0f) pf -= 1.0f; }
            float l_end = lfo_forma(lfo_f, pf);
            float dl = (l_end - l0) * (1.0f / (float)m);
            float l1 = l0;
            int exato = (lfo_f > 0u) && ((int)(pg * 2.0f) != (int)(pf * 2.0f));
            float pj = pg;
            for (int i = i0; i < i0 + m; i++) {
                if (exato) {
                    pj += passo; if (pj >= 1.0f) pj -= 1.0f;
                    l1 = lfo_forma(lfo_f, pj);
                } else {
                    l1 += dl;
                }
                float gl = 1.0f - l1 * eff_d;
                bufL[i] *= gl;
                if (st_out) {
                    float gr = 1.0f - lfo_oposto(lfo_f, l1, exato ? pj : pf) * eff_d;
                    bufR[i] *= gr;
                } else if (st_in) {
                    bufR[i] *= gl;
                }
            }
            pg = pf; l0 = l_end;
        }
        ph = pg;
    } else if (tipo == 2u) {
        /* PHASER: ate 3 all-pass de 2a ordem varridos (equivalente ao original, c/ estereo L/R defasado).
         * So o b1 muda com o LFO: calculado a cada MOD_GRUPO amostras e interpolado entre elas. */
        const float largura = 5000.0f;
        float t = cb2_tan_rad((largura * 3.1415927f) * 2.0833333e-05f);
        float a = (t - 1.0f) / (t + 1.0f);
        float um_a = 1.0f - a;
        float span = (fmax - fmin) * depth;
        float pg = ph;
        float l1 = lfo_forma(lfo_f, pg);
        float b1L0 = phaser_b1(fmin, span, l1, um_a);
        float b1R0 = st_out ? phaser_b1(fmin, span, lfo_oposto(lfo_f, l1, pg), um_a) : b1L0;
        for (int i0 = 0; i0 < n; i0 += MOD_GRUPO) {
            int m = (n - i0 < MOD_GRUPO) ? (n - i0) : MOD_GRUPO;
            float pf = pg;
            for (int j = 0; j < m; j++) { pf += passo; if (pf >= 1.0f) pf -= 1.0f; }
            float l1f = lfo_forma(lfo_f, pf);
            float b1L1 = phaser_b1(fmin, span, l1f, um_a);
            float b1R1 = st_out ? phaser_b1(fmin, span, lfo_oposto(lfo_f, l1f, pf), um_a) : b1L1;
            float inv = 1.0f / (float)m;
            float dL = (b1L1 - b1L0) * inv, dR = (b1R1 - b1R0) * inv;
            float b1L = b1L0, b1R = b1R0;
            /* Grupo que cruza uma quina ou salto do LFO (fase 0 ou 0,5, onde Triangulo/Serra deixam de
             * ser retas): volta a conta exata amostra a amostra. Acontece 2x por ciclo do LFO. */
            int exato = ((int)(pg * 2.0f) != (int)(pf * 2.0f));
            float pj = pg;
            for (int i = i0; i < i0 + m; i++) {
                if (exato) {
                    pj += passo; if (pj >= 1.0f) pj -= 1.0f;
                    float lj = lfo_forma(lfo_f, pj);
                    b1L = phaser_b1(fmin, span, lj, um_a);
                    b1R = st_out ? phaser_b1(fmin, span, lfo_oposto(lfo_f, lj, pj), um_a) : b1L;
                } else {
                    b1L += dL; b1R += dR;
                }
                float coL[5] = { -a, b1L, 1.0f, b1L, -a };
                float xl = bufL[i], yl = xl + fb * 0.4f * apl[4 * (stages - 1) + 2];
                for (int k = 0; k < stages; k++) yl = bq_step_4(yl, coL, apl + 4 * k);
                bufL[i] = mix * yl + (1.0f - mix * 0.45f) * xl;
                if (st_out) {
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
            pg = pf; b1L0 = b1L1; b1R0 = b1R1;
        }
        ph = pg;
#if !defined(CB2_RAMDSP_BLOB)
    } else if (tipo == CB2_MOD_AUTOWAH || tipo == CB2_MOD_SWEEP) {
        /* AUTO-WAH (tipo 3) e FILTRO VARRIDO RESSONANTE (tipo 4): passa-banda varrido pelo LFO.
         * b0/c3/c4 calculados a cada MOD_GRUPO amostras e interpolados entre elas. */
        float span = (fmax - fmin) * depth;
        float qmul = 0.08f + (1.0f - fb) * 0.45f; /* so tipo 4: mais fb = pico mais estreito/ressonante */
        float pg = ph;
        mod_banda_t cL0 = banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pg));
        mod_banda_t cR0 = st_out ? banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pg + 0.25f)) : cL0;
        for (int i0 = 0; i0 < n; i0 += MOD_GRUPO) {
            int m = (n - i0 < MOD_GRUPO) ? (n - i0) : MOD_GRUPO;
            float pf = pg;
            for (int j = 0; j < m; j++) { pf += passo; if (pf >= 1.0f) pf -= 1.0f; }
            mod_banda_t cL1 = banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pf));
            mod_banda_t cR1 = st_out ? banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pf + 0.25f)) : cL1;
            float inv = 1.0f / (float)m;
            float dbL = (cL1.b0 - cL0.b0) * inv, d3L = (cL1.c3 - cL0.c3) * inv, d4L = (cL1.c4 - cL0.c4) * inv;
            float dbR = (cR1.b0 - cR0.b0) * inv, d3R = (cR1.c3 - cR0.c3) * inv, d4R = (cR1.c4 - cR0.c4) * inv;
            float bL = cL0.b0, c3L = cL0.c3, c4L = cL0.c4;
            float bR = cR0.b0, c3R = cR0.c3, c4R = cR0.c4;
            /* Grupo que cruza uma quina ou salto do LFO (L: fase 0 e 0,5; R, defasado 0,25: 0,25 e 0,75):
             * volta a conta exata amostra a amostra. Acontece 4x por ciclo do LFO. */
            int exato = ((int)(pg * 4.0f) != (int)(pf * 4.0f));
            float pj = pg;
            for (int i = i0; i < i0 + m; i++) {
                if (exato) {
                    pj += passo; if (pj >= 1.0f) pj -= 1.0f;
                    mod_banda_t cj = banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pj));
                    bL = cj.b0; c3L = cj.c3; c4L = cj.c4;
                    if (st_out) {
                        mod_banda_t ck = banda_coef(tipo, fmin, span, qmul, lfo_forma(lfo_f, pj + 0.25f));
                        bR = ck.b0; c3R = ck.c3; c4R = ck.c4;
                    }
                } else {
                    bL += dbL; c3L += d3L; c4L += d4L;
                    if (st_out) { bR += dbR; c3R += d3R; c4R += d4R; }
                }
                float coL[5] = { bL, 0.0f, -bL, c3L, c4L };
                float xl = bufL[i], yl = bq_step_4(xl, coL, apl + 8);
                bufL[i] = mix * yl + (1.0f - mix) * xl;
                if (st_out) {
                    float coR[5] = { bR, 0.0f, -bR, c3R, c4R };
                    float xr = bufR[i], yr = bq_step_4(xr, coR, apr + 8);
                    bufR[i] = mix * yr + (1.0f - mix) * xr;
                } else if (st_in) {
                    float xr = bufR[i], yr = bq_step_4(xr, coL, apr + 8);
                    bufR[i] = mix * yr + (1.0f - mix) * xr;
                }
            }
            pg = pf; cL0 = cL1; cR0 = cR1;
        }
        ph = pg;
#else
        (void)fmin; (void)fmax; (void)bq_step_4; (void)lfo_oposto;
#endif
    }
#if !defined(CB2_RAMDSP_BLOB)
    else {
        /* DIMENSION (estilo Dimension C/D): duas linhas de atraso curtas (~5,5 ms) moduladas em
         * oposicao de fase e lentas, SEM controle de rate/depth: os 4 modos (botoes 1..4) fixam
         * taxa e profundidade. Cada linha volta ao proprio canal com sinal + e vai ao canal oposto
         * com sinal INVERTIDO e passa-altas (para o grave nao cancelar). Mix = quanto do molhado
         * entra (o seco passa direto). Mono: media de L e R. Valores dos modos = SUPOSICAO
         * (ajustar de ouvido). Linhas: 2 x 450 amostras no mesmo pool do Chorus. */
        static const float DIM_TAXA[4]  = { 0.35f, 0.45f, 0.55f, 0.70f };   /* Hz */
        static const float DIM_SWING[4] = { 10.0f, 19.0f, 34.0f, 53.0f };   /* amostras (~0,2 a 1,1 ms) */
        const int tam = 450;
        const float centro = 264.0f;            /* ~5,5 ms */
        const float hp_a = 0.9683f;             /* passa-altas de 1 polo, ~250 Hz a 48 kHz */
        int modo = (int)((flags >> 4) & 3u);
        float passo_d = DIM_TAXA[modo] * (1.0f / 48000.0f);
        float swing_d = DIM_SWING[modo];
        float *linA = lin, *linB = lin + tam;
        int pos = (int)MOD_POS(e);
        if (pos >= tam) pos = 0;
        float hAx = apl[0], hAy = apl[1], hBx = apl[2], hBy = apl[3];
        for (int i = 0; i < n; i++) {
            ph += passo_d; if (ph >= 1.0f) ph -= 1.0f;
            float l1 = lfo_forma(lfo_f, ph);
            float l2 = lfo_oposto(lfo_f, l1, ph);
            float xl = bufL[i];
            float xr = st_in ? bufR[i] : xl;
            float vA = ler_anel(linA, pos, tam, centro + (l1 * 2.0f - 1.0f) * swing_d);
            float vB = ler_anel(linB, pos, tam, centro + (l2 * 2.0f - 1.0f) * swing_d);
            linA[pos] = xl; linB[pos] = xr;
            float hA = hp_a * (hAy + vA - hAx); hAx = vA; hAy = hA;
            float hB = hp_a * (hBy + vB - hBx); hBx = vB; hBy = hB;
            float oL = xl + mix * (vA - 0.5f * hB);
            float oR = xr + mix * (vB - 0.5f * hA);
            if (st_out) {
                bufL[i] = oL; bufR[i] = oR;
            } else {
                float om = (oL + oR) * 0.5f;
                bufL[i] = om;
                if (st_in) bufR[i] = om;
            }
            if (++pos >= tam) pos = 0;
        }
        apl[0] = hAx; apl[1] = hAy; apl[2] = hBx; apl[3] = hBy;
        MOD_POS(e) = (int16_t)pos;
    }
#endif
    e->fase = ph;
}
