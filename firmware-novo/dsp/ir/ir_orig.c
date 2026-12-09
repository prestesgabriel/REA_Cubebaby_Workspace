#include "ir_orig.h"
#ifndef HOST_TEST
#include "../../sistema/base/presets_ext.h"
#endif

#ifndef CB2_IR_RAM
#define CB2_IR_RAM 1
#endif

#ifdef HOST_TEST
#define IR_POS(e)  ((e)->pos)
#define IR_HIST(e) ((e)->hist)
#else
#define IR_POS(e)  (*(volatile uint32_t *)0x008174C0u)
#define IR_HIST(e) ((float *)0x008174C4u)
#endif

#if defined(HOST_TEST) || !CB2_IR_RAM

/* 8 saidas por vez: acc[j] = soma em k (0..511, nesta ordem) de c[k] * x[j-k], com x = hist_fim - 8.
 * Cada passo trata 4 taps seguidos: os 11 valores x[-k-3 .. 7-k] sao lidos UMA vez e reaproveitados
 * pelos 4 taps (o original relia 8 valores por tap = 32 leituras; aqui 11). Mesma conta, mesma
 * ordem de soma em cada acumulador: saida identica bit a bit ao conv8 anterior. */
static void conv8(float *saida_fim, const float *c, const float *hist_fim)
{
    const float *x = hist_fim - 8;
    float a0 = 0.0f, a1 = 0.0f, a2 = 0.0f, a3 = 0.0f, a4 = 0.0f, a5 = 0.0f, a6 = 0.0f, a7 = 0.0f;
    for (unsigned k = 0; k < CB2_IR_TAPS; k += 4) {
        const float *p = x - (int)k;
        float h0 = p[-3], h1 = p[-2], h2 = p[-1], h3 = p[0], h4 = p[1], h5 = p[2];
        float h6 = p[3], h7 = p[4], h8 = p[5], h9 = p[6], h10 = p[7];
        float c0 = c[k], c1 = c[k + 1u], c2 = c[k + 2u], c3 = c[k + 3u];
        a0 += c0 * h3; a1 += c0 * h4; a2 += c0 * h5; a3 += c0 * h6;
        a4 += c0 * h7; a5 += c0 * h8; a6 += c0 * h9; a7 += c0 * h10;
        a0 += c1 * h2; a1 += c1 * h3; a2 += c1 * h4; a3 += c1 * h5;
        a4 += c1 * h6; a5 += c1 * h7; a6 += c1 * h8; a7 += c1 * h9;
        a0 += c2 * h1; a1 += c2 * h2; a2 += c2 * h3; a3 += c2 * h4;
        a4 += c2 * h5; a5 += c2 * h6; a6 += c2 * h7; a7 += c2 * h8;
        a0 += c3 * h0; a1 += c3 * h1; a2 += c3 * h2; a3 += c3 * h3;
        a4 += c3 * h4; a5 += c3 * h5; a6 += c3 * h6; a7 += c3 * h7;
    }
    saida_fim[-8] = a0; saida_fim[-7] = a1; saida_fim[-6] = a2; saida_fim[-5] = a3;
    saida_fim[-4] = a4; saida_fim[-3] = a5; saida_fim[-2] = a6; saida_fim[-1] = a7;
}
#endif

void cb2_ir_iniciar(cb2_ir_est_t *e)
{
    float *hist = IR_HIST(e);
    for (unsigned i = 0; i < CB2_IR_HIST; i++) hist[i] = 0.0f;
#if !defined(HOST_TEST) && CB2_IR_RAM
    *(volatile uint32_t *)0x008174C0u = 0x00817CC4u;
#else
    IR_POS(e) = CB2_IR_HIST / 2u;
#endif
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
#if !defined(HOST_TEST) && CB2_IR_RAM
    uint32_t ptr = *(volatile uint32_t *)0x008174C0u;
    if (ptr < 0x00817CC4u || ptr + (uint32_t)n * 4u > 0x008184C4u) {
        cb2_ir_iniciar(e);
        e->cab_ant = cab_slot;
    }
    *(volatile uint8_t *)(uintptr_t)bloco = 2u;
    typedef void (*fn_ir_ram_t)(float *, int, const void *);
    cb2_xip_call_ram3((void (*)(void *, int, const void *))(fn_ir_ram_t)0x00833131u, buf, n, bloco);
    return;
#else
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
#endif
}
