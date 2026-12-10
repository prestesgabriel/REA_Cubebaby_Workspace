#include "cadeia.h"
#include "diag_200.h"

void cb2_cadeia_iniciar(cb2_dsp_est_t *est)
{
    est->magic = CB2_MAGIC;
    est->ordem_hash = 0u;
    est->corte_atual = 2u;
    est->fade_blocos = 2u;
    est->was_tuner = 0u;
    est->is_stereo_slot[0] = 0u;
    est->is_stereo_slot[1] = 0u;
    cb2_amp_iniciar(&est->amp);
    cb2_ir_iniciar(&est->ir);
    cb2_mod_iniciar(&est->mod);
    cb2_delay_iniciar(&est->dly);
    cb2_reverb_iniciar(&est->rev);
    cb2_saida_iniciar(&est->saida);
    est->init = 1u;
}

/* Bit "estéreo" de DLY/REV: do preset; na versão de diagnóstico com CB2_DIAG_MONO = 1, sempre mono. */
#if CB2_DIAG && CB2_DIAG_MONO
#define CB2_DIAG_ESTEREO(flags) ((void)(flags), 0u)
#else
#define CB2_DIAG_ESTEREO(flags) (((flags) & 1u) ? 1u : 0u)
#endif

static inline void colapsar_mono(float *bufL, float *bufR, int *is_stereo, int n)
{
    if (*is_stereo) {
        for (int i = 0; i < n; i++) bufL[i] = (bufL[i] + bufR[i]) * 0.5f;
        *is_stereo = 0;
    }
}

void cb2_cadeia_rodar_fatia(
    cb2_dsp_est_t *est,
    const cb2_preset_t *p,
    const cb2_amp_bloco_t *amp_bloco,
    const float *tabela_tone_fab,
    const cb2_ir_bloco_t *ir_bloco,
    int ini,
    int fim,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n)
{
    uint8_t ord[5];
    for (int i = 0; i < 5; i++) ord[i] = p->ordem[i];
    cb2_sanitizar_ordem(ord);

    uint16_t dly_tam = cb2_delay_amostras(p);

    for (int pos = ini; pos < fim; pos++) {
        uint8_t blk = ord[pos];
        int on = (p->ativos & (1u << blk)) ? 1 : 0;
#if CB2_DIAG && CB2_DIAG_ATIVOS
        /* Teste B (variações): só DLY, só REV ou só DLY + REV; os outros blocos desligados */
        on = (CB2_DIAG_ATIVOS == 1) ? (blk == CB2_BLK_DLY)
           : (CB2_DIAG_ATIVOS == 2) ? (blk == CB2_BLK_REV)
           : (blk == CB2_BLK_DLY || blk == CB2_BLK_REV);
#endif
#if CB2_DIAG && !CB2_DIAG_TRECHOS
        uint32_t tb0 = cb2_diag_marca();
#endif

        switch (blk) {
        case CB2_BLK_AMP:
            /* Amp sempre roda em mono: soma L+R na entrada se houver estereo antes */
            colapsar_mono(bufL, bufR, is_stereo, n);
            cb2_amp_processar(
                amp_bloco, tabela_tone_fab, &est->amp, bufL, n, on,
                p->amp_type, p->amp_gain, p->amp_bass, p->amp_mid, p->amp_treble,
                p->amp_master, (p->amp_flags & 1u) ? 1u : 0u, p->amp_tone_fab);
            break;

        case CB2_BLK_IR:
            /* IR 512 pontos sempre roda em mono: soma L+R na entrada se houver estereo antes */
            colapsar_mono(bufL, bufR, is_stereo, n);
            cb2_ir_processar(ir_bloco, &est->ir, bufL, n, on, p->cab_slot);
            break;

        case CB2_BLK_MOD:
            cb2_mod_processar(
                &est->mod, bufL, bufR, is_stereo, n, on,
                p->mod_tipo, p->mod_flags, p->mod_lfo_forma, p->mod_rate, p->mod_depth,
                p->mod_mix, p->mod_fb, p->mod_fmin, p->mod_fmax);
            break;

        case CB2_BLK_DLY:
            cb2_delay_processar(
                &est->dly, bufL, bufR, is_stereo, n, on,
                p->dly_tipo, CB2_DIAG_ESTEREO(p->dly_flags), dly_tam,
                p->dly_fb, p->dly_mix, p->dly_mod_rate, p->dly_mod_depth);
            break;

        case CB2_BLK_REV:
            cb2_reverb_processar(
                &est->rev, bufL, bufR, is_stereo, n, on,
                p->rev_tipo, CB2_DIAG_ESTEREO(p->rev_flags), p->rev_decay,
                p->rev_mix, p->rev_tone, p->rev_mod);
            break;

        default:
            break;
        }
#if CB2_DIAG && !CB2_DIAG_TRECHOS
        cb2_diag_bloco(blk, cb2_diag_desde(tb0));
#endif
    }
}
