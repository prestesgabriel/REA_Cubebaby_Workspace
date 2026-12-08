/* Bloco de Reverb baseado em REA_Cubebaby_Original/dsp/reverb/reverb.c (24 kHz, pool 0x5800 B).
 * Tipos: Room (0), Hall (1), Plate (2), Spring (3), Cloud (4).
 * Controles: Mono/Estereo (3 combs L + 3 combs R), Decay, Mix, Tone e Modulacao da cauda.
 * Corrige bugs do original: abafamento chamado 1x/amostra (sem sinal negativo), e sem leitura invalida em pre=0. */
#ifndef CB2_REVERB_ORIG_H
#define CB2_REVERB_ORIG_H

#include <stdint.h>
#include "../comum/math_cb2.h"

#define CB2_REV_POOL 0x5800u  /* 22.528 B = 11.264 int16 em 0x8194A0 */

typedef struct {
    uint8_t  tipo_atual;
    uint8_t  est_atual;
    uint8_t  init;
    uint8_t  res;
    float    fase_mod;
    float    ant_l, ant_r;
    float    dec_est[3];
    float    tone_cur;
    cb2_biquad_t tone_l, tone_r;
#ifdef HOST_TEST
    uint8_t  pool[CB2_REV_POOL] __attribute__((aligned(4)));
    uint32_t comb_ini[6];
    int16_t  comb_pos[6];
    int32_t  abafa_est[6];
    uint32_t ap_ini[2];
    int16_t  ap_pos[2];
    uint32_t pre_ini;
    int16_t  pre_pos;
    float    dec_buf[128];
#endif
} cb2_rev_est_t;

void cb2_reverb_iniciar(cb2_rev_est_t *e);
void cb2_reverb_forcar_reinit(cb2_rev_est_t *e);
void cb2_reverb_processar(
    cb2_rev_est_t *e,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n,
    int ativo,
    uint8_t tipo,
    uint8_t stereo_on,
    uint8_t decay_100,
    uint8_t mix_100,
    uint8_t tone_100,
    uint8_t mod_100);

#endif
