/* Blob do DLY/REV na RAM (ver ram_dsp.h). Compilado só pelo construir.js, junto com delay_orig.c, reverb_orig.c e
 * math_cb2.c, com -DCB2_RAMDSP_BLOB e ligado em 0x81528C. Não entra no projeto.json (a flash usa ram_dsp_ponte.c).
 * cb2_ramdsp_entrada fica na seção .text.entrada, que o script de ligação põe primeiro (offset 0). */
#include "ram_dsp.h"
#include "ram_cod.h"
#include "cadeia.h"
#include "diag_200.h"
#include "../../dsp/amp/amp_orig.h"
#include "../../dsp/delay/delay_orig.h"
#include "../../dsp/modulacao/mod_orig.h"
#include "../../dsp/reverb/reverb_orig.h"
#include "../../dsp/saida/saida_cb2.h"

#if CB2_DIAG && !CB2_DIAG_TRECHOS
/* 13/12: marca e fim de bloco fora de linha (uma cópia só), para o blob do diagnóstico caber em 8.180 B */
static __attribute__((noinline)) uint32_t ramdsp_marca(void) { return cb2_diag_marca(); }
/* = cb2_diag_desde(m): no N1 exato a marca já vem em 24 bits, então basta mascarar a diferença */
static __attribute__((noinline)) void ramdsp_bloco(unsigned blk, uint32_t m)
{
    uint32_t r = ramdsp_marca() - m;
    if (cb2_diag_n1_exato()) r &= 0x00FFFFFFu;
    cb2_diag_bloco(blk, r);
}
#endif

void __attribute__((section(".text.entrada"), used, noinline))
cb2_ramdsp_entrada(void *args, int op, const void *nada)
{
    (void)nada;
    /* Delay (pedido 0): só com o DLY em 0x8331D4 (fora do diagnóstico por trechos, que não o liga) */
#if !CB2_DIAG_TRECHOS
    if (op == CB2_RAMDSP_OP_DLY_PROC) {
        const cb2_ramdsp_args_t *a = (const cb2_ramdsp_args_t *)args;
        cb2_delay_processar((cb2_dly_est_t *)a->est, a->bufL, a->bufR, a->is_stereo, a->n, a->ativo,
                            a->tipo, a->stereo_on, a->tam, a->p0, a->p1, a->p2, a->p3);
    } else
#endif
    if (op == CB2_RAMDSP_OP_REV_PROC) {
        const cb2_ramdsp_args_t *a = (const cb2_ramdsp_args_t *)args;
        cb2_reverb_processar((cb2_rev_est_t *)a->est, a->bufL, a->bufR, a->is_stereo, a->n, a->ativo,
                             a->tipo, a->stereo_on, a->p0, a->p1, a->p2, a->p3);
#if !CB2_DIAG_TRECHOS
    } else if (op == CB2_RAMDSP_OP_NO13_TUDO) {
        cb2_ramcod_no13_t *a = (cb2_ramcod_no13_t *)args;
        cb2_dsp_est_t *est = (cb2_dsp_est_t *)a->est;
        const cb2_preset_t *p = (const cb2_preset_t *)a->p;
        float *fL = (float *)a->ibuf;
        float *fR = (float *)a->rbuf;
        int is_stereo = a->is_stereo;
        int32_t *iL = (int32_t *)a->ibuf;
        int32_t *iR = (int32_t *)a->rbuf;
        for (int i = 0; i < 128; i++) {
            float xl = (float)iL[i] * 4.6566129e-10f;
            float xr = is_stereo ? ((float)iR[i] * 4.6566129e-10f) : xl;
            fL[i] = xl;
            fR[i] = xr;
        }
        uint8_t ord[5], visto = 0u;
        int ord_ok = 1;
        for (int i = 0; i < 5; i++) {
            ord[i] = p->ordem[i];
            if (ord[i] >= 5u || (visto & (1u << ord[i]))) ord_ok = 0;
            else visto |= (uint8_t)(1u << ord[i]);
        }
        if (!ord_ok) for (uint8_t i = 0; i < 5u; i++) ord[i] = i;
        uint32_t ms = p->dly_time_ms;
        if (p->dly_flags & 2u) {
            uint32_t bpm = p->dly_bpm;
            if (bpm < 40u) bpm = 40u;
            if (bpm > 240u) bpm = 240u;
            static const uint16_t num[5] = { 60000u, 45000u, 30000u, 20000u, 15000u };
            uint8_t fig = (p->dly_figura < 5u) ? p->dly_figura : 0u;
            ms = num[fig] / bpm;
        }
        uint32_t max_ms = (p->dly_flags & 1u) ? 255u : 511u;
        if (ms > max_ms) ms = max_ms;
        uint16_t dly_tam = (uint16_t)(ms * 24u);

        for (int pos = (int)a->corte; pos < 5; pos++) {
            uint8_t blk = ord[pos];
            int on = (p->ativos & (1u << blk)) ? 1 : 0;
#if CB2_DIAG && CB2_DIAG_ATIVOS
            /* variações do Teste B também no N1 (13/12: antes só cadeia.c tinha, e no N1 valia o preset) */
            on = (CB2_DIAG_ATIVOS == 1) ? (blk == CB2_BLK_DLY)
               : (CB2_DIAG_ATIVOS == 2) ? (blk == CB2_BLK_REV)
               : (blk == CB2_BLK_DLY || blk == CB2_BLK_REV);
#endif
#if CB2_DIAG
            uint32_t tb0 = ramdsp_marca();
#endif
            /* AMP e IR são mono: soma L+R antes (13/12: um laço só para os dois, para caber no blob) */
            if ((blk == CB2_BLK_AMP || blk == CB2_BLK_IR) && is_stereo) {
                for (int i = 0; i < 128; i++) fL[i] = (fL[i] + fR[i]) * 0.5f;
                is_stereo = 0;
            }
            if (blk == CB2_BLK_AMP) {
                a->fn_acq(1u);
                a->fn_amp((const void *)0x00834670u, (const float *)0x00C488C0u, &est->amp, fL, 128, on,
                          p->amp_type, p->amp_gain, p->amp_bass, p->amp_mid, p->amp_treble,
                          p->amp_master, (p->amp_flags & 1u) ? 1u : 0u, p->amp_tone_fab);
                a->fn_rel(1u);
            } else if (blk == CB2_BLK_IR) {
                if (on && p->cab_slot != 0u) {
                    uint32_t ptr = *(volatile uint32_t *)0x008174C0u;
                    if (!est->ir.init || est->ir.cab_ant != p->cab_slot || ptr < 0x00817CC4u || ptr + 512u > 0x008184C4u) {
                        float *hist = (float *)0x008174C4u;
                        for (unsigned i = 0; i < 1024u; i++) hist[i] = 0.0f;
                        *(volatile uint32_t *)0x008174C0u = 0x00817CC4u;
                        est->ir.init = 1u;
                        est->ir.cab_ant = p->cab_slot;
                    }
                    *(volatile uint8_t *)0x00834DC4u = 2u;
                    ((void (*)(float *, int, const void *))0x00833131u)(fL, 128, (const void *)0x00834DC4u);
                }
            } else if (blk == CB2_BLK_MOD) {
                if (on && (p->mod_tipo == CB2_MOD_AUTOWAH || p->mod_tipo == CB2_MOD_SWEEP || p->mod_tipo == CB2_MOD_DIMENSION)) {
                    a->fn_acq(1u);
                    a->fn_mod(&est->mod, fL, fR, &is_stereo, 128, 1,
                              p->mod_tipo, p->mod_flags, p->mod_lfo_forma, p->mod_rate, p->mod_depth,
                              p->mod_mix, p->mod_fb, p->mod_fmin, p->mod_fmax);
                    a->fn_rel(1u);
                } else if (on || !est->mod.init) {
                    cb2_mod_processar(&est->mod, fL, fR, &is_stereo, 128, on,
                                      p->mod_tipo, p->mod_flags, p->mod_lfo_forma, p->mod_rate, p->mod_depth,
                                      p->mod_mix, p->mod_fb, p->mod_fmin, p->mod_fmax);
                }
            } else if (blk == CB2_BLK_DLY) {
                if (on || !est->dly.init) {
                    cb2_delay_processar(&est->dly, fL, fR, &is_stereo, 128, on, p->dly_tipo,
                                        (p->dly_flags & 1u) ? 1u : 0u, dly_tam,
                                        p->dly_fb, p->dly_mix, p->dly_mod_rate, p->dly_mod_depth);
                }
            } else if (blk == CB2_BLK_REV) {
                if (on || !est->rev.init) {
                    cb2_reverb_processar(&est->rev, fL, fR, &is_stereo, 128, on, p->rev_tipo,
                                         (p->rev_flags & 1u) ? 1u : 0u, p->rev_decay,
                                         p->rev_mix, p->rev_tone, p->rev_mod);
                }
            }
#if CB2_DIAG
            ramdsp_bloco(blk, tb0);
#endif
        }
        cb2_saida_finalizar(&est->saida, fL, fR, is_stereo, 128, a->vol_alvo, a->master_alvo, a->saida_mono);
        float pk_l = 0.0f, pk_r = 0.0f;
        /* cb2_saida_finalizar já limitou L e R a ±0,99989998 (e NaN a 0): limitar de novo não muda nenhum bit */
        for (int i = 0; i < 128; i++) {
            float xl = fL[i];
            float xr = fR[i];
            float al = cb2_fabsf(xl), ar = cb2_fabsf(xr);
            if (al > pk_l) pk_l = al;
            if (ar > pk_r) pk_r = ar;
            iL[i] = cb2_cvt_s32(xl * 2147483648.0f);
            iR[i] = cb2_cvt_s32(xr * 2147483648.0f);
        }
        a->pk_l = pk_l;
        a->pk_r = pk_r;
#endif
    }
}
