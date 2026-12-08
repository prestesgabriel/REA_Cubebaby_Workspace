#include "ir_orig.h"

#ifdef HOST_TEST
#define IR_POS(e)  ((e)->pos)
#define IR_HIST(e) ((e)->hist)
#else
#define IR_POS(e)  (*(volatile uint32_t *)0x008174C0u)
#define IR_HIST(e) ((float *)0x008174C4u)
#endif

static void conv8(float *saida_fim, const float *c, const float *hist_fim)
{
    float acc[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    for (unsigned k = 0; k < CB2_IR_TAPS; k++) {
        float ck = c[k];
        const float *h = hist_fim - 8 - (int)k;
        acc[0] += ck * h[0];
        acc[1] += ck * h[1];
        acc[2] += ck * h[2];
        acc[3] += ck * h[3];
        acc[4] += ck * h[4];
        acc[5] += ck * h[5];
        acc[6] += ck * h[6];
        acc[7] += ck * h[7];
    }
    for (unsigned j = 0; j < 8; j++) saida_fim[(int)j - 8] = acc[j];
}

void cb2_ir_iniciar(cb2_ir_est_t *e)
{
    float *hist = IR_HIST(e);
    for (unsigned i = 0; i < CB2_IR_HIST; i++) hist[i] = 0.0f;
    IR_POS(e) = CB2_IR_HIST / 2u;
    e->init = 1u;
    e->cab_ant = 0xFFu;
}

void cb2_ir_processar(const cb2_ir_bloco_t *bloco, cb2_ir_est_t *e, float *buf, int n, int ativo, uint8_t cab_slot)
{
    if (!ativo || cab_slot == 0u || !bloco) return;
    if (!e->init || e->cab_ant != cab_slot) {
        cb2_ir_iniciar(e);
        e->cab_ant = cab_slot;
    }
    float *hist = IR_HIST(e);
    uint32_t pos = IR_POS(e);
    if (pos < CB2_IR_TAPS || pos + (uint32_t)n > CB2_IR_HIST) {
        cb2_ir_iniciar(e);
        pos = CB2_IR_HIST / 2u;
    }
    for (int i = 0; i < n; i++) hist[pos + (uint32_t)i] = buf[i];
    pos += (uint32_t)n;
    for (int i = 0; i < n; i += 8) {
        conv8(buf + (n - i), bloco->ir, hist + (pos - (uint32_t)i));
    }
    if (pos >= CB2_IR_HIST) {
        for (unsigned i = 0; i < CB2_IR_HIST / 2u; i++) hist[i] = hist[CB2_IR_HIST / 2u + i];
        pos = CB2_IR_HIST / 2u;
    }
    IR_POS(e) = pos;
    float g = 1.0f - bloco->ganho;
    if (g < 0.0f) g = 0.0f;
    for (int i = 0; i < n; i++) buf[i] *= g;
}
