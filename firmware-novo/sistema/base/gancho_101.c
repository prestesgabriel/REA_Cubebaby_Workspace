/* Gancho permanente do nó de áudio 0x17 (slot 1 / amp 0 = Twin Reverb) na flash 0xC50000.
 * Em outros amps (APLICADO[0] != 0), seção amp desligada ou fora do modo 2, chama o nó original 0x00809E81.
 * Quando entra no slot 1, garante que QUENTE_BIN esteja copiado na RAM (0x8359C0) e chama direto em RAM. */
#include "../../dsp/amp/cubebaby_plus_101.h"
#include "quente_bin.h"

typedef u32 (*no_t)(u32, u32, u32, u32);
typedef u32 (*quente_fn_t)(u32, u32, u32, u32, const api_101_t *);

#define NO_ORIGINAL ((no_t)0x00809E81u)
#define MODO_NO     (*(volatile u8 *)0x00834660u)
#define APLICADO    ((volatile u8 *)0x0080CB14u)

_Static_assert(CODIGO_INI + sizeof(QUENTE_BIN) <= RAM_FIM, "codigo quente nao cabe na sobra de RAM");

static const api_101_t API_101 = {
    leve_iniciar,
    leve_knobs,
    leve_controle,
    &PERFIL_TWIN,
};

u32 motor_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    if (MODO_NO != 2u || APLICADO[12] == 0u || APLICADO[0] != 0u) {
        if (E_TWIN->carregado == QUENTE_TAG && E_TWIN->marca == MARCA_101) E_TWIN->ativo = 0u;
        return NO_ORIGINAL(a, buf, c, n);
    }
    if (E_TWIN->carregado != QUENTE_TAG ||
        *(volatile u32 *)CODIGO_INI != QUENTE_W0 ||
        *(volatile u32 *)(CODIGO_INI + QUENTE_TAM - 4u) != QUENTE_WLAST) {
        volatile u32 *dst = (volatile u32 *)CODIGO_INI;
        for (u32 i = 0; i < QUENTE_TAM / 4u; i++) dst[i] = QUENTE_BIN[i];
        __asm volatile("dsb\n isb" ::: "memory");
        for (u32 i = 0; i < T_N_CONT; i++) D_CONT[i] = 0u;
        D_CONT[T_PASSO] = 6u;
        E_TWIN->marca = MARCA_101;
        E_TWIN->ativo = 0u;
        E_TWIN->carregado = QUENTE_TAG;
    }
    return ((quente_fn_t)(CODIGO_INI | 1u))(a, buf, c, n, &API_101);
}
