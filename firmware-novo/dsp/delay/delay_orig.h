/* Bloco de Delay baseado em REA_Cubebaby_Original/dsp/delay/delay.c (24 kHz; linha do original 16.384 int16,
 * aqui encurtada para 12.288 em 10/12: os 8 KB do fim viram código do DLY/REV na RAM, ver ram_dsp.c).
 * Tipos: Digital (0), Analog (1), Tape (2).
 * Modos: Mono (linha 12288 = ~512 ms) ou Estereo Ping-Pong (2x 6144 = ~256 ms por lado).
 * Corrige o bug da amostra par no upsampling 24 -> 48 kHz em float. */
#ifndef CB2_DELAY_ORIG_H
#define CB2_DELAY_ORIG_H

#include <stdint.h>
#include "../comum/math_cb2.h"

#define CB2_DELAY_LINHA 12288u            /* 0x80F28A..0x81528A (24.576 B) */
#define CB2_DELAY_LADO  (CB2_DELAY_LINHA / 2u) /* Ping-Pong: 6144 por lado */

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
