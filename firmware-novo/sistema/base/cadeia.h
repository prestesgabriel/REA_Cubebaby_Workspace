/* Agrupamento do estado DSP (<= 856 B em 0x835CA8) e executor da cadeia livre de 5 blocos
 * entre Nucleo 0 (no 0x17) e Nucleo 1 (no 0x13), com colapso estereo->mono antes de Amp/IR. */
#ifndef CB2_CADEIA_H
#define CB2_CADEIA_H

#include "cb2_proto.h"
#include "../../dsp/amp/amp_orig.h"
#include "../../dsp/ir/ir_orig.h"
#include "../../dsp/modulacao/mod_orig.h"
#include "../../dsp/delay/delay_orig.h"
#include "../../dsp/reverb/reverb_orig.h"
#include "../../dsp/saida/saida_cb2.h"

typedef struct {
    uint32_t magic;
    uint32_t ordem_hash;
    uint8_t  corte_atual;
    uint8_t  fade_blocos;
    uint8_t  was_tuner;
    uint8_t  is_stereo_slot[2]; /* canal estereo ativo entre no 0x17 e no 0x13 para os 2 buffers */
    uint8_t  init;
    uint8_t  res[3];
    cb2_amp_est_t   amp;
    cb2_ir_est_t    ir;
    cb2_mod_est_t   mod;
    cb2_dly_est_t   dly;
    cb2_rev_est_t   rev;
    cb2_saida_est_t saida;
} cb2_dsp_est_t;

#ifndef HOST_TEST
_Static_assert(sizeof(cb2_dsp_est_t) <= 856u, "cb2_dsp_est_t excedeu 856 bytes em 0x835CA8..0x835FFF");
#endif

void cb2_cadeia_iniciar(cb2_dsp_est_t *est);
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
    int n);

#endif
