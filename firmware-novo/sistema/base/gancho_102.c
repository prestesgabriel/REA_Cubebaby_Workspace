/* Gancho permanente 1.0.2 do no 0x17:
 * - Slot 1 (APLICADO[0] == 0): autocopia quente_101 na RAM (0x8359C0) e roda o Twin Reverb.
 * - Slots 2-9 (APLICADO[0] != 0): com bit 23 == 0 roda o original; com bit 23 == 1 aplana Tone de fabrica e aplica EQ 4 bandas. */
#include "../../dsp/amp/cubebaby_plus_102.h"
#include "quente_bin.h"

typedef u32 (*no_t)(u32, u32, u32, u32);
typedef u32 (*quente_fn_t)(u32, u32, u32, u32, const api_101_t *);

#define NO_ORIGINAL ((no_t)0x00809E81u)
#define MODO_NO     (*(volatile u8 *)0x00834660u)
#define APLICADO    ((volatile u8 *)0x0080CB14u)

_Static_assert(CODIGO_INI + sizeof(QUENTE_BIN) <= RAM_FIM, "codigo quente nao cabe na sobra de RAM");

static const api_101_t API_102 = {
    leve_iniciar,
    leve_knobs,
    leve_controle,
    &PERFIL_TWIN,
};

static void sair_do_eq4_ou_twin(void)
{
    if (E102->marca == MARCA_102) {
        if (E102->ativo == 2u) eq4_restaurar_tone_fabrica();
        E102->ativo = 0u;
    }
}

static __attribute__((noinline)) u32 eq4_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    float alvo[4];
    if (!eq4_ler_alvo(alvo)) {
        sair_do_eq4_ou_twin();
        return NO_ORIGINAL(a, buf, c, n);
    }
    if (E102->marca != MARCA_102) {
        E102->marca = MARCA_102;
        E102->ativo = 0u;
        E102->carregado = 0u;
    }
    int reinic = (E102->ativo != 2u) || (E102->u.e4.amp_ant != APLICADO[0]);
    E102->ativo = 2u;
    E102->u.e4.amp_ant = APLICADO[0];
    eq4_aplanar_tone_fabrica();
    u32 r = NO_ORIGINAL(a, buf, c, n);
    eq4_executar(&E102->u.e4.eq, reinic, alvo, (s32 *)buf, n);
    return r;
}

u32 motor_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    if (MODO_NO != 2u || APLICADO[12] == 0u) {
        sair_do_eq4_ou_twin();
        return NO_ORIGINAL(a, buf, c, n);
    }
    if (APLICADO[0] != 0u) return eq4_no_17(a, buf, c, n);
    if (E102->marca == MARCA_102 && E102->ativo == 2u) {
        eq4_restaurar_tone_fabrica();
        E102->ativo = 0u;
    }
    if (E102->carregado != QUENTE_TAG ||
        *(volatile u32 *)CODIGO_INI != QUENTE_W0 ||
        *(volatile u32 *)(CODIGO_INI + QUENTE_TAM - 4u) != QUENTE_WLAST) {
        volatile u32 *dst = (volatile u32 *)CODIGO_INI;
        for (u32 i = 0; i < QUENTE_TAM / 4u; i++) dst[i] = QUENTE_BIN[i];
        __asm volatile("dsb\n isb" ::: "memory");
        for (u32 i = 0; i < T_N_CONT; i++) D_CONT[i] = 0u;
        D_CONT[T_PASSO] = 6u;
        E102->marca = MARCA_102;
        E102->ativo = 0u;
        E102->carregado = QUENTE_TAG;
    }
    return ((quente_fn_t)(CODIGO_INI | 1u))(a, buf, c, n, &API_102);
}
