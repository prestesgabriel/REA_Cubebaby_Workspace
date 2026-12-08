/* Bloco de IR (gabinete) 512 taps baseado em REA_Cubebaby_Original/dsp/ir/ir.c.
 * No ARM reutiliza os buffers originais (0x8174C0 pos, 0x8174C4 hist[1024], 0x834DC4 bloco carregado). */
#ifndef CB2_IR_ORIG_H
#define CB2_IR_ORIG_H

#include <stdint.h>

#define CB2_IR_TAPS 512u
#define CB2_IR_HIST 1024u

typedef struct {
    uint32_t flag;
    float    ganho;             /* saida * (1 - ganho) */
    float    ir[CB2_IR_TAPS];
} cb2_ir_bloco_t;

typedef struct {
    uint8_t cab_ant;
    uint8_t init;
    uint8_t res[2];
#ifdef HOST_TEST
    uint32_t pos;
    float    hist[CB2_IR_HIST];
#endif
} cb2_ir_est_t;

void cb2_ir_iniciar(cb2_ir_est_t *e);
void cb2_ir_processar(const cb2_ir_bloco_t *bloco, cb2_ir_est_t *e, float *buf, int n, int ativo, uint8_t cab_slot);

#endif
