/* Parte QUENTE do Cube Baby Plus 1.0.1 na RAM (0x8359C0), autocopiada da flash pelo gancho_101.c.
 * Zero dependências de endereços da flash em tempo de compilação: recebe api_101_t por ponteiro. */
#include "cubebaby_plus_101.h"

typedef float (*passa_alta_t)(float);
#define PASSA_ALTA ((passa_alta_t)0x00832B81u)
#define TICK       (*(volatile u32 *)0x00801528u)   /* xTickCount do FreeRTOS */
#define SYST_VAL   (*(volatile u32 *)0xE000E018u)

static inline __attribute__((always_inline)) u32 agora(void)
{
    u32 a, v;
    do { a = TICK; v = SYST_VAL; } while (a != TICK);
    return a * 1000u + 999u - v;
}

u32 quente_101(u32 a, u32 buf, u32 c, u32 n, const api_101_t *api)
{
    (void)a;
    (void)c;
    D_CONT[T_CHAMADAS] = D_CONT[T_CHAMADAS] + 1u;
    union { s32 i; float f; } *v = (void *)buf;

    if (E_TWIN->marca != MARCA_101 || E_TWIN->ativo == 0u) {
        u32 t1 = agora();
        api->iniciar(&E_TWIN->m, api->perfil);
        E_TWIN->marca = MARCA_101;
        E_TWIN->ativo = 1u;
        D_CONT[T_INICIO_US] = agora() - t1;
        for (u32 j = 0; j < n; j++) v[j].i = 0;
        return n;
    }

    api->knobs(&E_TWIN->m);
    u32 t0 = agora(), i = 0;
    while (i < n) {
        u32 q = (n - i < LEVE_PASSO) ? n - i : LEVE_PASSO;
        api->controle(&E_TWIN->m);
        for (u32 j = i; j < i + q; j++) {
            float y = leve_amostra(&E_TWIN->m, PASSA_ALTA((float)v[j].i * 4.65661287e-10f));
            if (y > 0.99999994f) y = 0.99999994f;
            else if (y < -1.0f) y = -1.0f;
            v[j].i = (s32)(y * 2147483648.0f);
        }
        i += q;
    }
    u32 dt = agora() - t0;
    D_CONT[T_BLOCOS] = D_CONT[T_BLOCOS] + 1u;
    D_CONT[T_ULTIMO] = dt;
    D_CONT[T_SOMA] = D_CONT[T_SOMA] + dt;
    if (dt > D_CONT[T_MAIOR]) D_CONT[T_MAIOR] = dt;
    if (D_CONT[T_MENOR] == 0u || dt < D_CONT[T_MENOR]) D_CONT[T_MENOR] = dt;
    if (dt > 2000u) D_CONT[T_ACIMA] = D_CONT[T_ACIMA] + 1u;
    return n;
}
