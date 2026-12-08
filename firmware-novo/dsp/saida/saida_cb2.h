/* Estagio final de saida no no 0x13: aplica volume do preset, Master global (MV01),
 * chave geral "Saida Mono", rampa anti-clique e limitador +-0.9999 antes do DAC estereo. */
#ifndef CB2_SAIDA_H
#define CB2_SAIDA_H

#include <stdint.h>

typedef struct {
    float vol_cur;
    float master_cur;
    uint8_t init;
    uint8_t res[3];
} cb2_saida_est_t;

void cb2_saida_iniciar(cb2_saida_est_t *e);
void cb2_saida_finalizar(
    cb2_saida_est_t *e,
    float *bufL,
    float *bufR,
    int is_stereo,
    int n,
    float vol_alvo,
    float master_alvo,
    int saida_mono);

#endif
