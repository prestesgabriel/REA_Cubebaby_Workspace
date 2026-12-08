/* Bloco de Modulacao baseado em REA_Cubebaby_Original/dsp/modulacao/modulacao.c.
 * Libera todos os 6 tipos originais (Flanger, Tremolo/Auto-Pan, Phaser, Auto-Wah,
 * Filtro Varrido Ressonante, Chorus) com Estereo/Mono e controles completos. */
#ifndef CB2_MOD_ORIG_H
#define CB2_MOD_ORIG_H

#include <stdint.h>
#include "../comum/math_cb2.h"

#define CB2_MOD_LINHA 900u  /* 0x8184F4 no ARM */

typedef struct {
    float   fase;
    uint8_t tipo_atual;
    uint8_t ester_atual;
    uint8_t init;
    uint8_t res;
    cb2_biquad_t pre_l[2], pre_r[2];
    float   ap_r[12];       /* estados de ate 3 all-pass/biquads para o canal R em estereo */
#ifdef HOST_TEST
    float   linha[CB2_MOD_LINHA];
    float   ap_l[12];       /* estados de ate 3 all-pass/biquads para o canal L */
    int16_t pos;
#endif
} cb2_mod_est_t;

void cb2_mod_iniciar(cb2_mod_est_t *e);
void cb2_mod_processar(
    cb2_mod_est_t *e,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n,
    int ativo,
    uint8_t tipo,
    uint8_t flags,   /* bit0=Estereo, bits4..5=Phaser stages-1(0..2) */
    uint8_t lfo_forma_100, /* 0=Seno, 50=Triangulo, 100=Serra (morph continuo) */
    uint8_t rate_100,
    uint8_t depth_100,
    uint8_t mix_100,
    uint8_t fb_100,
    uint8_t fmin_100,
    uint8_t fmax_100);

#endif
