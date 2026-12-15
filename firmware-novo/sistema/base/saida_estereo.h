/* Gancho da saida DAC estereo (substitui FUN_00809ce0 em 0x46480).
 * Intercala os buffers L (0x834420/0x83421C) e R (r_buf[0/1] em 0x8358A8) para o DAC estereo
 * mantendo mixagem com PC/Bluetooth e gravacao USB mono exatamente como o firmware original. */
#ifndef CB2_SAIDA_ESTEREO_H
#define CB2_SAIDA_ESTEREO_H

#include <stdint.h>

uint32_t cb2_saida(int karaoke_ctx, int32_t *buf, int n, uint32_t p4);

#if defined(CB2_DIAG_N0FAB) && CB2_DIAG_N0FAB
/* 14/12 (F13), só no diagnóstico N0FAB: cb2_sync_controls medido em +0x74/+0x78. A saída o roda depois de entregar o
 * bloco ao DAC e marca fus_motivo (+0x08, sem uso no N0FAB, que não tem fusível) = CB2_N0FAB_SYNC_FEITO; o cb2_no17
 * só o roda se a marca não estiver lá (saída pulada ou em interrupção). */
#define CB2_N0FAB_SYNC_FEITO 0x434E5953u /* "SYNC" LE */
void cb2_n0fab_sync(void);
#endif

#endif
