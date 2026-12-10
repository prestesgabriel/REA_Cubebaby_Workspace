#include "delay_orig.h"
#include "../../sistema/base/diag_200.h"
#include "../../sistema/base/ram_dsp.h"

/* Desde 10/12 o corpo roda da RAM: entra no blob de ram_dsp.c (e no teste do PC); na flash ficam só as pontes de
 * ram_dsp_ponte.c com os mesmos nomes. CB2_RAMDSP=0 volta ao corpo na flash. */
#if CB2_DSP_CORPO

#ifdef HOST_TEST
#define DLY_LINHA(e) ((e)->linha)
#else
#define DLY_LINHA(e) ((int16_t *)0x0080F28Au)
#endif

static void config_filtros_tipo(cb2_dly_est_t *e, uint8_t tipo)
{
    if (tipo == 0u) {
        cb2_rbj_lowpass(&e->filtro_l[0], 10000.0f, 0.7071f, 24000.0f);
        cb2_biquad_identidade(&e->filtro_l[1]);
    } else if (tipo == 1u) {
        cb2_rbj_highpass(&e->filtro_l[0], 110.0f, 0.7071f, 24000.0f);
        cb2_rbj_lowpass(&e->filtro_l[1], 2400.0f, 0.7071f, 24000.0f);
    } else {
        cb2_rbj_highpass(&e->filtro_l[0], 170.0f, 0.8f, 24000.0f);
        cb2_rbj_lowpass(&e->filtro_l[1], 3600.0f, 0.9f, 24000.0f);
    }
    cb2_copiar_biquad(&e->filtro_r[0], &e->filtro_l[0]);
    cb2_copiar_biquad(&e->filtro_r[1], &e->filtro_l[1]);
    cb2_biquad_zera(&e->filtro_l[0]); cb2_biquad_zera(&e->filtro_l[1]);
    cb2_biquad_zera(&e->filtro_r[0]); cb2_biquad_zera(&e->filtro_r[1]);
}

/* Linha encurtada em 10/12 (12.288 mono, 6.144 por lado no Ping-Pong) para liberar 8 KB de RAM para o código do
 * DLY/REV (ram_dsp.c): tam deixou de ser potência de 2, então a volta no anel é por comparação (sem máscara).
 * Correção de 10/12: a fração sai da parte inteira ANTES da volta no anel. Se d = -0,0003, "d + tam" arredonda
 * para tam exato em float; antes i virava 0 e fr = d - i = tam (estalo de volume máximo). Agora fr = 0 (igual
 * ao simulador-v2.js). Com i = tam (esse caso), a comparação devolve i = 0. */
static float ler_anel_i16(const int16_t *lin, int pos, int tam, float atraso)
{
    float d = (float)pos - atraso;
    while (d < 0.0f) d += (float)tam;
    int i = (int)d;
    float fr = d - (float)i;
    while (i >= tam) i -= tam;
    int j = i + 1;
    if (j >= tam) j = 0;
    float a = (float)lin[i] * 3.0517578e-05f;
    float b = (float)lin[j] * 3.0517578e-05f;
    return (1.0f - fr) * a + fr * b;
}

static void zerar_linha_dly(int16_t *lin)
{
#ifdef HOST_TEST
    for (unsigned i = 0; i < CB2_DELAY_LINHA; i++) lin[i] = 0;
#else
    lin[0] = 0;
    uint32_t *p = (uint32_t *)(uintptr_t)(lin + 1);
    for (unsigned i = 0; i < (CB2_DELAY_LINHA - 2u) / 2u; i++) p[i] = 0u;
    lin[CB2_DELAY_LINHA - 1u] = 0;
#endif
}

void cb2_delay_iniciar(cb2_dly_est_t *e)
{
    zerar_linha_dly(DLY_LINHA(e));
    for (int i = 0; i < 3; i++) { e->dec_est_l[i] = 0.0f; e->dec_est_r[i] = 0.0f; }
    e->pos_l = 0; e->pos_r = 0;
    e->ant_l = 0.0f; e->ant_r = 0.0f;
    e->fase_wob = 0.0f;
    e->tam_atual = 7680u;
    e->tipo_atual = 0xFEu; /* sentinela: linha ja zerada no boot */
    e->est_atual = 0xFEu;
    e->init = 1u;
}

void cb2_delay_processar(
    cb2_dly_est_t *e,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n,
    int ativo,
    uint8_t tipo,
    uint8_t stereo_on,
    uint16_t tam_alvo,
    uint8_t fb_100,
    uint8_t mix_100,
    uint8_t mod_rate_100,
    uint8_t mod_depth_100)
{
    if (!e->init) cb2_delay_iniciar(e);
    if (!ativo) return;
    if (tipo > 2u) tipo = 0u;
    stereo_on = stereo_on ? 1u : 0u;
    CB2_TR_DECL(4);   /* só na versão de diagnóstico com CB2_DIAG_TRECHOS: slots 0..3 (diag_200.h) */

    uint16_t max_t = stereo_on ? (uint16_t)(CB2_DELAY_LADO - 1u) : (uint16_t)(CB2_DELAY_LINHA - 1u);
    if (tam_alvo < 24u) tam_alvo = 24u;
    if (tam_alvo > max_t) tam_alvo = max_t;

    if (e->tipo_atual != tipo || e->est_atual != stereo_on) {
        if (e->tipo_atual != 0xFEu) zerar_linha_dly(DLY_LINHA(e));
        e->pos_l = 0; e->pos_r = 0;
        e->ant_l = 0.0f; e->ant_r = 0.0f;
        e->tam_atual = tam_alvo;
        config_filtros_tipo(e, tipo);
        e->tipo_atual = tipo;
        e->est_atual = stereo_on;
    }

    int st_in = *is_stereo;
    if (stereo_on && !st_in) {
        for (int i = 0; i < n; i++) bufR[i] = bufL[i];
        *is_stereo = 1;
        st_in = 1;
    }

    float fb = cb2_clampf((float)fb_100 * 0.0095f, 0.0f, 0.95f);
    float mix = cb2_clampf((float)mix_100 * 0.01f, 0.0f, 1.0f);
    float molhado, seco;
    if (mix >= 0.5f) { seco = -mix * 2.0f + 2.0f; molhado = 1.0f; }
    else             { molhado = mix + mix; seco = 1.0f; }

    float wob_vel = (0.2f + cb2_clampf((float)mod_rate_100, 0.0f, 100.0f) * 0.058f) * (1.0f / 24000.0f);
    float wob_amp = cb2_clampf((float)mod_depth_100 * 0.01f, 0.0f, 1.0f) * 84.0f;

    int16_t *lin = DLY_LINHA(e);
    int half = n >> 1;
    CB2_TR_MARCA(0);

    if (!stereo_on) {
        for (int k = 0; k < half; k++) {
            float v0 = st_in ? (bufL[2 * k] + bufR[2 * k]) * 0.5f : bufL[2 * k];
            float v1 = st_in ? (bufL[2 * k + 1] + bufR[2 * k + 1]) * 0.5f : bufL[2 * k + 1];
            float x_dec = cb2_decimar_par(v0, v1, e->dec_est_l);

            if (e->tam_atual > tam_alvo) e->tam_atual--;
            else if (e->tam_atual < tam_alvo) e->tam_atual++;

            float L = (float)e->tam_atual;
            float atraso = L;
            if (wob_amp > 0.0f) {
                e->fase_wob += wob_vel;
                if (e->fase_wob >= 1.0f) e->fase_wob -= 1.0f;
                float max_ex = L * 0.35f;
                float ex = (wob_amp < max_ex) ? wob_amp : max_ex;
                float m = (cb2_sin_ciclo(e->fase_wob + 0.75f) + 1.0f) * 0.5f;
                atraso = cb2_clampf(L - ex + 2.0f * ex * m, 2.0f, (float)(CB2_DELAY_LINHA - 2u));
            }
            CB2_TR_MARCA(1);
            float eco = ler_anel_i16(lin, e->pos_l, (int)CB2_DELAY_LINHA, atraso);
            float y = cb2_biquad_step(&e->filtro_l[0], eco);
            y = cb2_biquad_step(&e->filtro_l[1], y);
            if (tipo == 1u) y = cb2_tanh_suave(y * 1.15f) * 0.87f;
            else if (tipo == 2u) y = cb2_tanh_suave(y * 1.30f) * 0.78f;

            CB2_TR_MARCA(2);
            lin[e->pos_l] = cb2_cvt_q15(fb * y + x_dec);
            if (++e->pos_l >= (int)CB2_DELAY_LINHA) e->pos_l = 0;

            float ant = e->ant_l;
            e->ant_l = y;
            bufL[2 * k]     = ((ant + y) * 0.5f) * molhado + seco * bufL[2 * k];
            bufL[2 * k + 1] = y * molhado + seco * bufL[2 * k + 1];
            if (st_in) {
                bufR[2 * k]     = ((ant + y) * 0.5f) * molhado + seco * bufR[2 * k];
                bufR[2 * k + 1] = y * molhado + seco * bufR[2 * k + 1];
            }
            CB2_TR_MARCA(3);
        }
    } else {
        int16_t *linL = lin;
        int16_t *linR = lin + CB2_DELAY_LADO;
        for (int k = 0; k < half; k++) {
            float v0 = st_in ? (bufL[2 * k] + bufR[2 * k]) * 0.5f : bufL[2 * k];
            float v1 = st_in ? (bufL[2 * k + 1] + bufR[2 * k + 1]) * 0.5f : bufL[2 * k + 1];
            float x_dec = cb2_decimar_par(v0, v1, e->dec_est_l);

            if (e->tam_atual > tam_alvo) e->tam_atual--;
            else if (e->tam_atual < tam_alvo) e->tam_atual++;

            float L = (float)e->tam_atual;
            float atrasoL = L, atrasoR = L;
            if (wob_amp > 0.0f) {
                e->fase_wob += wob_vel;
                if (e->fase_wob >= 1.0f) e->fase_wob -= 1.0f;
                float max_ex = L * 0.35f;
                float ex = (wob_amp < max_ex) ? wob_amp : max_ex;
                float mL = (cb2_sin_ciclo(e->fase_wob + 0.75f) + 1.0f) * 0.5f;
                float mR = 1.0f - mL; /* seno defasado meio ciclo = espelho exato do L */
                atrasoL = cb2_clampf(L - ex + 2.0f * ex * mL, 2.0f, (float)(CB2_DELAY_LADO - 2u));
                atrasoR = cb2_clampf(L - ex + 2.0f * ex * mR, 2.0f, (float)(CB2_DELAY_LADO - 2u));
            }
            CB2_TR_MARCA(1);
            float ecoL = ler_anel_i16(linL, e->pos_l, (int)CB2_DELAY_LADO, atrasoL);
            float yL = cb2_biquad_step(&e->filtro_l[0], ecoL);
            yL = cb2_biquad_step(&e->filtro_l[1], yL);

            float ecoR = ler_anel_i16(linR, e->pos_r, (int)CB2_DELAY_LADO, atrasoR);
            float yR = cb2_biquad_step(&e->filtro_r[0], ecoR);
            yR = cb2_biquad_step(&e->filtro_r[1], yR);

            if (tipo == 1u) { yL = cb2_tanh_suave(yL * 1.15f) * 0.87f; yR = cb2_tanh_suave(yR * 1.15f) * 0.87f; }
            else if (tipo == 2u) { yL = cb2_tanh_suave(yL * 1.30f) * 0.78f; yR = cb2_tanh_suave(yR * 1.30f) * 0.78f; }

            CB2_TR_MARCA(2);
            linL[e->pos_l] = cb2_cvt_q15(fb * yR + x_dec);
            linR[e->pos_r] = cb2_cvt_q15(yL * fb);
            if (++e->pos_l >= (int)CB2_DELAY_LADO) e->pos_l = 0;
            if (++e->pos_r >= (int)CB2_DELAY_LADO) e->pos_r = 0;

            float al = e->ant_l, ar = e->ant_r;
            e->ant_l = yL; e->ant_r = yR;
            bufL[2 * k]     = ((al + yL) * 0.5f) * molhado + seco * bufL[2 * k];
            bufL[2 * k + 1] = yL * molhado + seco * bufL[2 * k + 1];
            bufR[2 * k]     = ((ar + yR) * 0.5f) * molhado + seco * bufR[2 * k];
            bufR[2 * k + 1] = yR * molhado + seco * bufR[2 * k + 1];
            CB2_TR_MARCA(3);
        }
    }
    CB2_TR_GRAVAR(0, 4);
}

#endif /* CB2_DSP_CORPO */
