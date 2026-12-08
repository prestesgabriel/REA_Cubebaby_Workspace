/* Bloco de Amp baseado no REA_Cubebaby_Original (FUN_008328f0 + FUN_00832b80), com:
 *  - Gain continuo 0..100 (interpolando entre as 8 posicoes originais de pre e pos-ganho)
 *  - EQ de 3 bandas RBJ (Bass 120 Hz, Middle 750 Hz, Treble 3000 Hz, +-12 dB)
 *  - Opcao de Tone de fabrica (16 posicoes da tabela 0xC488C0) para comparacao
 *  - Master do bloco Amp (-24..+12 dB) com rampa suave por bloco */
#ifndef CB2_AMP_ORIG_H
#define CB2_AMP_ORIG_H

#include <stdint.h>
#include "../comum/math_cb2.h"

#define AMP_BLOCO_TAM 0x62Cu

typedef struct {
    uint8_t b[AMP_BLOCO_TAM] __attribute__((aligned(4)));
} cb2_amp_bloco_t;

/* Memoria de estado do amp original (mapeada em 0x8172C8..0x8174BB no ARM, ou local em HOST_TEST). */
typedef struct {
    float filtro_pos[40];  /* 0x8172C8 */
    float filtro_dec[8];   /* 0x81736C */
    float pre;             /* 0x81738C */
    float tone[14];        /* 0x8173C8 */
    float tone_est[8];     /* 0x8173A8 */
    float filtro_ent[40];  /* 0x817400 */
    float anterior;        /* 0x8174A0 */
    float hpf[4];          /* 0x8174A8 */
} cb2_amp_orig_mem_t;

/* Estado extra do nosso controlador (fica na sobra de RAM 0x835CA8, ~148 B). */
typedef struct {
    cb2_biquad_t eq[3];
    float bass_cur, mid_cur, treb_cur;
    float master_cur;
    uint8_t eq_init;
    uint8_t amp_type_ant;
    uint8_t tone_fab_ant;
    uint8_t res;
#ifdef HOST_TEST
    cb2_amp_orig_mem_t mem;
#endif
} cb2_amp_est_t;

void cb2_amp_iniciar(cb2_amp_est_t *e);
void cb2_amp_processar(
    const cb2_amp_bloco_t *bloco,
    const float *tabela_tone_fab, /* 16 * 14 floats ou NULL -> usa 0xC488C0 no ARM */
    cb2_amp_est_t *e,
    float *buf,
    int n,
    int ativo,
    uint8_t amp_type,
    uint8_t gain_100,
    uint8_t bass_100,
    uint8_t mid_100,
    uint8_t treble_100,
    uint8_t master_100,
    uint8_t eq3_on,
    uint8_t tone_fab);

#endif
