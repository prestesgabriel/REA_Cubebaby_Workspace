/* Gancho do nó de áudio 0x17 (amp) com o motor novo SÓ na posição 1 do seletor (amp 0). Nada aqui é gravado no pedal sem OK.
 * Base [VERIFICADO no decompilado + 2 leituras de RAM, 30/11; docs/referencia/estado-atual/motor-amp.md]:
 * - nó original 0x00809E81(a, buf, c, n) -> FUN_00832c10(buf, n); devolve n. Estado do DSP em 0x834660, byte 0 = modo (2 = normal).
 * - modo 2: amostra Q31 x 2^-31 -> passa-alta FUN_00832b80 (float em s0, estado próprio em 0x8174A8) -> amp_processar -> Q31 saturado.
 * - 0x80CB14 = preset aplicado ([0] amp, [12] seção amp); knobs crus 0x80CB04 (+1 Gain, +2 Tone, 0..127); modo do pedal 0x80CB13
 *   (0 LIVE, 1 PRESET); preset ativo 0x80CB12; LIVE em 0x80CB74; banco em 0x80CBB8 (16 B por preset).
 * Aqui: no modo 2, com a seção amp ligada e o amp 0, troca só o amp_processar pelo motor; em qualquer outro caso chama o original.
 * Gravação no preset (bytes livres 13-15, 24 bits): Bass, Mid, Treble, Presence e Master em 4 bits cada (0..15 = 0..10),
 * banda do knob Tone em 3 bits (0 Bass, 1 Mid, 2 Treble, 3 Presence, 4 Master) e bit 23 = configurado; sem o bit 23 vale tudo em 5
 * e o knob Tone no Treble. Gain em 7 bits = byte 1 (0..7, bits altos) e byte 2 (0..15, bits baixos), dentro das faixas de fábrica. */
#include "../dsp/amp/motor.h"

typedef unsigned int u32; typedef int s32; typedef unsigned char u8;
typedef u32 (*no_t)(u32, u32, u32, u32);
typedef float (*passa_alta_t)(float);

#define NO_ORIGINAL ((no_t)0x00809E81u)
#define PASSA_ALTA ((passa_alta_t)0x00832B81u)
#define MODO_NO (*(volatile u8 *)0x00834660u)
#define APLICADO ((volatile u8 *)0x0080CB14u)
#define KNOB_CRU ((volatile u8 *)0x0080CB04u)
#define MODO_PEDAL (*(volatile u8 *)0x0080CB13u)
#define PRESET_IDX (*(volatile u8 *)0x0080CB12u)
#define LIVE ((volatile u8 *)0x0080CB74u)
#define BANCO ((volatile u8 *)0x0080CBB8u)
#define AMP_DO_MOTOR 0u
#define MARCA 0x54574931u                                  /* "TWI1" */

typedef struct { u32 marca; u32 ativo; motor_t m; } estado_t;
#define E ((estado_t *)RAM_INICIO)
_Static_assert(sizeof(estado_t) <= RAM_TAMANHO, "o estado do motor não cabe na RAM declarada no projeto");

static float de4bits(u32 v) { return (float)(v & 15u) * (10.0f / 15.0f); }

static void ler_knobs(float k[K_N])
{
    const volatile u8 *pr = 0; float tone = -1.0f;
    for (int i = 0; i < K_N; i++) k[i] = 5.0f;
    if (MODO_PEDAL == 0) {                                   /* LIVE: Gain e Tone dos knobs, o resto do LIVE (Studio) */
        pr = LIVE; k[K_GAIN] = (float)KNOB_CRU[1] * (10.0f / 127.0f); tone = (float)KNOB_CRU[2] * (10.0f / 127.0f);
    } else if (MODO_PEDAL == 1 && PRESET_IDX < 3u) {          /* PRESET: tudo do preset ativo */
        pr = BANCO + 16u * PRESET_IDX; k[K_GAIN] = (float)(((pr[1] & 7u) << 4) | (pr[2] & 15u)) * (10.0f / 127.0f);
    }
    u32 banda = K_TREBLE;
    if (pr) {
        u32 x = (u32)pr[13] | ((u32)pr[14] << 8) | ((u32)pr[15] << 16);
        if (x & (1u << 23)) {
            k[K_BASS] = de4bits(x); k[K_MID] = de4bits(x >> 4); k[K_TREBLE] = de4bits(x >> 8);
            k[K_PRESENCE] = de4bits(x >> 12); k[K_MASTER] = de4bits(x >> 16);
            u32 b = (x >> 20) & 7u; banda = b == 0 ? K_BASS : b == 1 ? K_MID : b == 2 ? K_TREBLE : b == 3 ? K_PRESENCE : b == 4 ? K_MASTER : K_TREBLE;
        }
    }
    if (tone >= 0.0f) k[banda] = tone;
}

u32 motor_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    if (MODO_NO != 2u || APLICADO[12] == 0u || APLICADO[0] != AMP_DO_MOTOR) {
        E->ativo = 0u;                                        /* ao voltar ao motor, recomeça do zero (sem estado velho) */
        return NO_ORIGINAL(a, buf, c, n);
    }
    float k[K_N]; ler_knobs(k);
    if (E->marca != MARCA || E->ativo == 0u) { motor_iniciar(&E->m, &PERFIL_TWIN); motor_knobs_ja(&E->m, k); E->marca = MARCA; E->ativo = 1u; }
    else motor_knobs(&E->m, k);
    union { s32 i; float f; } *v = (void *)buf;
    for (u32 i = 0; i < n; i++) v[i].f = PASSA_ALTA((float)v[i].i * 4.65661287e-10f);
    motor_processar(&E->m, (float *)buf, (int)n);
    for (u32 i = 0; i < n; i++) {
        float f = v[i].f;
        if (f > 0.99999994f) f = 0.99999994f; else if (f < -1.0f) f = -1.0f;   /* = conversão saturada de fábrica */
        v[i].i = (s32)(f * 2147483648.0f);
    }
    return n;
}
