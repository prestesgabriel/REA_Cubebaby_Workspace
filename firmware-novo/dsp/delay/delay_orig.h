/* Bloco de Delay baseado em REA_Cubebaby_Original/dsp/delay/delay.c (24 kHz, linha 16.384 int16).
 * Tipos: Digital (0), Analog (1), Tape (2).
 * Modos: Mono (linha 16384 = ~682 ms) ou Estereo Ping-Pong (2x 8192 = ~341 ms por lado).
 * Corrige o bug da amostra par no upsampling 24 -> 48 kHz em float. */
#ifndef CB2_DELAY_ORIG_H
#define CB2_DELAY_ORIG_H

#include <stdint.h>
#include "../comum/math_cb2.h"

#define CB2_DELAY_LINHA 16384u

typedef struct {
    uint8_t  tipo_atual;
    uint8_t  est_atual;
    uint8_t  init;
    uint8_t  res;
    uint16_t tam_atual;
    int16_t  pos_l, pos_r;
    float    ant_l, ant_r;
    float    fase_wob;
    float    dec_est_l[3], dec_est_r[3];
    cb2_biquad_t filtro_l[2], filtro_r[2];
#ifdef HOST_TEST
    int16_t  linha[CB2_DELAY_LINHA];
    float    dec_buf[128];
#endif
} cb2_dly_est_t;

void cb2_delay_iniciar(cb2_dly_est_t *e);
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
    uint8_t mod_depth_100);

#endif
