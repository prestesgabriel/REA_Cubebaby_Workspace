/* Funcoes matematicas/RBJ e cb2_biquad_step na RAM2 (0x832484..0x83276B, <= 744 B).
 * 13/12: 0x832BE0..0x832E47 deixou de ser usada (nos 0x17/0x13 de fabrica: boot e afinador); o biquad veio para ca e
 * cb2_saida_finalizar foi para o blob da RAM1 (0x81528C). cb2_rbj_bandpass saiu (ninguem chama). cb2_sin_ciclo e
 * cb2_tan_rad vieram do DLY e do blob da RAM1 para caber tudo. */
#include "../../dsp/comum/math_cb2.h"

void __attribute__((section(".text.entrada"), used)) cb2_ram2_math_keep(void)
{
    volatile uintptr_t p;
    p = (uintptr_t)&cb2_rbj_lowpass;
    p = (uintptr_t)&cb2_rbj_highpass;
    p = (uintptr_t)&cb2_sin_ciclo; /* 13/12: o DLY (0x8331D4) e o blob da RAM1 usam estes, sem cópia própria */
    p = (uintptr_t)&cb2_tan_rad;
    (void)p;
}

float __attribute__((section(".text.entrada_biquad"), used)) cb2_biquad_step(cb2_biquad_t *q, float x)
{
    float y = q->b0 * x + q->b1 * q->x1 + q->b2 * q->x2 - q->a1 * q->y1 - q->a2 * q->y2;
    q->x2 = q->x1;
    q->x1 = x;
    q->y2 = q->y1;
    q->y1 = y;
    return y;
}
