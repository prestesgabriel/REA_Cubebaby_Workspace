/* Parte QUENTE do Twin leve, carregada SÓ na RAM (CODIGO_INI = 0x8359C0) pelo cube-twin-ram.ps1; entrada pelo trampolim em
 * 0x80BC80 (ponteiro do nó do amp trocado em 1 byte). Estado em 0x8358A8 (sobra testada no pedal em 30/11; NUNCA 0x805DA8).
 * Chama a parte fria na flash (leve_iniciar / leve_knobs / leve_controle, endereços em enderecos.h, gerado pelo construir.js a partir do
 * nm do patch motor-leve). D[PASSO] (0x80BF00): 0 = som de fábrica; 6 = Twin no áudio (só modo 2, seção amp ligada, amp 0).
 * 1º bloco do 6 só inicia (silêncio, tempo à parte). Fusível: bloco acima de LIMITE_DURO µs -> zera o resto e volta a 0;
 * SEGUIDOS_MAX blocos seguidos acima de LIMITE -> volta a 0. */
#include "../../dsp/amp/leve.h"
#include "enderecos.h"
typedef unsigned int u32; typedef int s32; typedef unsigned char u8;
typedef u32 (*no_t)(u32, u32, u32, u32);
typedef float (*passa_alta_t)(float);
typedef void (*iniciar_t)(leve_t *, const perfil_t *);
typedef void (*controle_t)(leve_t *);
#define LEVE_KNOBS ((controle_t)(END_LEVE_KNOBS | 1u))
#define ORIGINAL ((no_t)0x00809E81u)
#define PASSA_ALTA ((passa_alta_t)0x00832B81u)
#define LEVE_INICIAR ((iniciar_t)(END_LEVE_INICIAR | 1u))
#define LEVE_CONTROLE ((controle_t)(END_LEVE_CONTROLE | 1u))
#define PERFIL ((const perfil_t *)END_PERFIL_TWIN)
#define MODO_NO (*(volatile u8 *)0x00834660u)
#define APLICADO ((volatile u8 *)0x0080CB14u)
#define TICK (*(volatile u32 *)0x00801528u)                  /* xTickCount do FreeRTOS (0x800168 era xNextTaskUnblockTime) */
#define SYST_VAL (*(volatile u32 *)0xE000E018u)
#define D ((volatile u32 *)0x0080BF00u)
enum { PASSO, CHAMADAS, BLOCOS, MAIOR, SOMA, DISPARO_US, ULTIMO, INICIO_US, MENOR, ACIMA, SEGUIDOS, N_CONT };
#define LIMITE 2000u                                         /* bloco = 2.667 µs */
#define LIMITE_DURO 2600u
#define SEGUIDOS_MAX 16u
#define MARCA 0x4C565431u                                    /* "1TVL" */
#define ESTADO_INI 0x008358A8u
#define CODIGO_INI 0x008359C0u
typedef struct { u32 marca; u32 ativo; leve_t m; } estado_t;
#define E ((estado_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_t) <= CODIGO_INI, "o estado tem de caber antes do código");

static inline __attribute__((always_inline)) u32 agora(void)
{
    u32 a, v;
    do { a = TICK; v = SYST_VAL; } while (a != TICK);
    return a * 1000u + 999u - v;
}

u32 twin_leve(u32 a, u32 buf, u32 c, u32 n)
{
    D[CHAMADAS] = D[CHAMADAS] + 1u;
    if (D[PASSO] != 6u || MODO_NO != 2u || APLICADO[12] == 0u || APLICADO[0] != 0u) { E->ativo = 0u; return ORIGINAL(a, buf, c, n); }
    union { s32 i; float f; } *v = (void *)buf;
    if (E->marca != MARCA || E->ativo == 0u) {                 /* início num bloco à parte (sai em silêncio) */
        u32 t1 = agora();
        LEVE_INICIAR(&E->m, PERFIL); E->marca = MARCA; E->ativo = 1u;
        D[INICIO_US] = agora() - t1;
        for (u32 j = 0; j < n; j++) v[j].i = 0;
        return n;
    }
    LEVE_KNOBS(&E->m);
    u32 t0 = agora(), dt = 0, i = 0;
    while (i < n) {
        u32 q = (n - i < LEVE_PASSO) ? n - i : LEVE_PASSO;
        LEVE_CONTROLE(&E->m);
        for (u32 j = i; j < i + q; j++) {
            float y = leve_amostra(&E->m, PASSA_ALTA((float)v[j].i * 4.65661287e-10f));
            if (y > 0.99999994f) y = 0.99999994f; else if (y < -1.0f) y = -1.0f;   /* = conversão saturada de fábrica */
            v[j].i = (s32)(y * 2147483648.0f);
        }
        i += q; dt = agora() - t0;
        if (dt > LIMITE_DURO) {                                 /* quase o bloco inteiro: corta já */
            for (u32 j = i; j < n; j++) v[j].i = 0;
            D[DISPARO_US] = dt; D[PASSO] = 0u; E->ativo = 0u;
            break;
        }
    }
    D[BLOCOS] = D[BLOCOS] + 1u; D[ULTIMO] = dt; D[SOMA] = D[SOMA] + dt;
    if (dt > D[MAIOR]) D[MAIOR] = dt;
    if (D[MENOR] == 0u || dt < D[MENOR]) D[MENOR] = dt;
    if (dt > LIMITE) {
        D[ACIMA] = D[ACIMA] + 1u; D[SEGUIDOS] = D[SEGUIDOS] + 1u;
        if (D[SEGUIDOS] >= SEGUIDOS_MAX && D[PASSO] == 6u) { D[DISPARO_US] = dt; D[PASSO] = 0u; E->ativo = 0u; }
    } else D[SEGUIDOS] = 0u;
    return n;
}
