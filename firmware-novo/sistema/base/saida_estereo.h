/* Gancho da saida DAC estereo (substitui FUN_00809ce0 em 0x46480).
 * Intercala os buffers L (0x834420/0x83421C) e R (r_buf[0/1] em 0x8358A8) para o DAC estereo
 * mantendo mixagem com PC/Bluetooth e gravacao USB mono exatamente como o firmware original. */
#ifndef CB2_SAIDA_ESTEREO_H
#define CB2_SAIDA_ESTEREO_H

#include <stdint.h>

uint32_t cb2_saida(int karaoke_ctx, int32_t *buf, int n, uint32_t p4);

#endif
