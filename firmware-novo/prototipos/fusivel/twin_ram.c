/* Twin rodando pela RAM, sem regravar a flash (30/11). Motivo: o gancho gravado na flash guarda o estado em 0x805DA8, e
 * escrever ali reseta o pedal (passo 1 do diagnóstico; colado no topo da pilha inicial 0x806000). Aqui a mesma lógica do
 * gancho_motor.c roda da RAM (0x835B00), com o estado em 0x8358A8 (sobra testada no pedal em 30/11), e chama as funções do
 * motor já gravadas na flash 0x50000 (endereços do nm do patch motor-twin-ram). Entrada pelo trampolim em 0x80BC80.
 * D[PASSO] (0x80BF00, escrito pelo cube-twin-ram.ps1):
 *   0 = som de fábrica (só conta chamadas)
 *   1 = teste de escrita/leitura no estado (uma vez); 2-4 (iniciar, knobs, processar) retirados em 30/11
 *   6 = MOTOR NO ÁUDIO: 1º bloco só inicia (silêncio; tempo em D[INICIO_US]); depois pedaços de 16 amostras com tempo
 *       medido; bloco acima de LIMITE_DURO -> zera o resto e volta a 0; SEGUIDOS_MAX blocos seguidos acima de LIMITE -> volta a 0
 *       (fusível) e anota o tempo. Só com modo 2, seção amp ligada e amp 0; senão chama o nó original. */
#include "../../dsp/amp/motor.h"
typedef unsigned int u32; typedef int s32; typedef unsigned char u8;
typedef u32 (*no_t)(u32, u32, u32, u32);
typedef float (*passa_alta_t)(float);
typedef void (*iniciar_t)(motor_t *, const perfil_t *);
typedef void (*knobs_t)(motor_t *, const float *);
typedef void (*processar_t)(motor_t *, float *, int);
#define ORIGINAL ((no_t)0x00809E81u)
#define PASSA_ALTA ((passa_alta_t)0x00832B81u)
#define MOTOR_INICIAR ((iniciar_t)0x00C50A17u)
#define MOTOR_KNOBS ((knobs_t)0x00C509B9u)
#define MOTOR_KNOBS_JA ((knobs_t)0x00C509F5u)
#define MOTOR_PROCESSAR ((processar_t)0x00C50AEDu)
#define PERFIL_TWIN ((const perfil_t *)0x00C50DFCu)
#define MODO_NO (*(volatile u8 *)0x00834660u)
#define APLICADO ((volatile u8 *)0x0080CB14u)
#define KNOB_CRU ((volatile u8 *)0x0080CB04u)
#define MODO_PEDAL (*(volatile u8 *)0x0080CB13u)
#define PRESET_IDX (*(volatile u8 *)0x0080CB12u)
#define LIVE ((volatile u8 *)0x0080CB74u)
#define BANCO ((volatile u8 *)0x0080CBB8u)
#define TICK (*(volatile u32 *)0x00800168u)
#define SYST_VAL (*(volatile u32 *)0xE000E018u)
#define D ((volatile u32 *)0x0080BF00u)
enum { PASSO, FEITO, US, RES, CHAMADAS, BLOCOS, MAIOR, SOMA, DISPARO_US, ULTIMO, INICIO_US, MENOR, ACIMA, SEGUIDOS };
#define LIMITE 2000u                                         /* bloco = 2.667 µs */
#define LIMITE_DURO 2600u
#define SEGUIDOS_MAX 16u
#define PEDACO 16u
#define MARCA 0x54574932u                                   /* "TWI2" */
typedef struct { u32 marca; u32 ativo; motor_t m; } estado_t;
#define ESTADO_INI 0x008358A8u
#define E ((estado_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_t) <= 0x00835B00u, "o estado tem de caber antes do código (0x835B00)");

static inline __attribute__((always_inline)) u32 agora(void)
{
    u32 a, v;
    do { a = TICK; v = SYST_VAL; } while (a != TICK);
    return a * 1000u + 999u - v;
}

static float de4bits(u32 v) { return (float)(v & 15u) * (10.0f / 15.0f); }

static void ler_knobs(float k[K_N])                         /* = gancho_motor.c */
{
    const volatile u8 *pr = 0; float tone = -1.0f;
    for (int i = 0; i < K_N; i++) k[i] = 5.0f;
    if (MODO_PEDAL == 0) { pr = LIVE; k[K_GAIN] = (float)KNOB_CRU[1] * (10.0f / 127.0f); tone = (float)KNOB_CRU[2] * (10.0f / 127.0f); }
    else if (MODO_PEDAL == 1 && PRESET_IDX < 3u) { pr = BANCO + 16u * PRESET_IDX; k[K_GAIN] = (float)(((pr[1] & 7u) << 4) | (pr[2] & 15u)) * (10.0f / 127.0f); }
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

static void pedaco(u32 buf, u32 n)                          /* Q31 -> passa-alta -> motor -> Q31 saturado (= gancho_motor.c) */
{
    union { s32 i; float f; } *v = (void *)buf;
    for (u32 i = 0; i < n; i++) v[i].f = PASSA_ALTA((float)v[i].i * 4.65661287e-10f);
    MOTOR_PROCESSAR(&E->m, (float *)buf, (int)n);
    for (u32 i = 0; i < n; i++) {
        float f = v[i].f;
        if (f > 0.99999994f) f = 0.99999994f; else if (f < -1.0f) f = -1.0f;
        v[i].i = (s32)(f * 2147483648.0f);
    }
}

u32 twin_ram(u32 a, u32 buf, u32 c, u32 n)
{
    D[CHAMADAS] = D[CHAMADAS] + 1u;
    u32 p = D[PASSO];
    if (p == 6u) {
        if (MODO_NO != 2u || APLICADO[12] == 0u || APLICADO[0] != 0u) { E->ativo = 0u; return ORIGINAL(a, buf, c, n); }
        float k[K_N]; ler_knobs(k);
        if (E->marca != MARCA || E->ativo == 0u) {           /* início num bloco à parte (sai em silêncio), tempo anotado à parte */
            u32 t1 = agora();
            MOTOR_INICIAR(&E->m, PERFIL_TWIN); MOTOR_KNOBS_JA(&E->m, k); E->marca = MARCA; E->ativo = 1u;
            D[INICIO_US] = agora() - t1;
            for (u32 j = 0; j < n; j++) ((volatile u32 *)buf)[j] = 0u;
            return n;
        }
        u32 t0 = agora(), dt = 0, i = 0;
        MOTOR_KNOBS(&E->m, k);
        while (i < n) {
            u32 q = (n - i < PEDACO) ? n - i : PEDACO;
            pedaco(buf + 4u * i, q); i += q; dt = agora() - t0;
            if (dt > LIMITE_DURO) {                          /* quase o bloco inteiro: corta já */
                for (u32 j = i; j < n; j++) ((volatile u32 *)buf)[j] = 0u;
                D[DISPARO_US] = dt; D[PASSO] = 0u; E->ativo = 0u;
                break;
            }
        }
        D[BLOCOS] = D[BLOCOS] + 1u; D[ULTIMO] = dt; D[SOMA] = D[SOMA] + dt;
        if (dt > D[MAIOR]) D[MAIOR] = dt;
        if (D[MENOR] == 0u || dt < D[MENOR]) D[MENOR] = dt;
        if (dt > LIMITE) {                                   /* acima do limite: só corta depois de SEGUIDOS_MAX blocos seguidos */
            D[ACIMA] = D[ACIMA] + 1u; D[SEGUIDOS] = D[SEGUIDOS] + 1u;
            if (D[SEGUIDOS] >= SEGUIDOS_MAX && D[PASSO] == 6u) { D[DISPARO_US] = dt; D[PASSO] = 0u; E->ativo = 0u; }
        } else D[SEGUIDOS] = 0u;
        return n;
    }
    u32 r = ORIGINAL(a, buf, c, n);
    if (p != 1u || p == D[FEITO]) return r;                 /* passos 2-4 retirados (30/11): o motor já rodou no áudio */
    u32 t0 = agora();
    volatile u32 *x = (volatile u32 *)ESTADO_INI; x[0] = 0x5AA555AAu; u32 res = x[0]; x[0] = 0u; x[1] = 0u;
    D[US] = agora() - t0; D[RES] = res; D[FEITO] = p;
    return r;
}
