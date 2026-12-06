/* Gancho permanente 1.0.5 do no 0x17:
 * - Slot 1 (APLICADO[0] == 0): autocopia quente_101 na RAM (0x8359C0) e roda o Twin Reverb.
 * - Slots 2-9 (APLICADO[0] != 0): com bit 23 == 0 roda o original; com bit 23 == 1 aplana Tone de fabrica,
 *   aplica HPF pre-amp, chama NO_ORIGINAL e aplica EQ 4 bandas + LPF anti-fizz + Master + joelho assime'trico + nivelamento RMS. */
#include "../../dsp/amp/cubebaby_plus_105.h"
#include "quente_bin.h"

typedef u32 (*no_t)(u32, u32, u32, u32);
typedef u32 (*quente_fn_t)(u32, u32, u32, u32, const api_101_t *);

#define NO_ORIGINAL ((no_t)0x00809E81u)
#define MODO_NO     (*(volatile u8 *)0x00834660u)
#define APLICADO    ((volatile u8 *)0x0080CB14u)

_Static_assert(CODIGO_INI + sizeof(QUENTE_BIN) <= RAM_FIM, "codigo quente nao cabe na sobra de RAM");

static const api_101_t API_105 = {
    leve_iniciar,
    leve_knobs,
    leve_controle,
    &PERFIL_TWIN,
};

static void sair_do_eq5_ou_twin(void)
{
    if (E105->marca == MARCA_105) {
        if (E105->ativo == 2u) eq5_restaurar_tone_fabrica();
        E105->ativo = 0u;
    }
}

static __attribute__((noinline)) u32 eq5_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    float alvo[4], mdb;
    if (!eq5_ler_alvo(alvo, &mdb)) {
        sair_do_eq5_ou_twin();
        return NO_ORIGINAL(a, buf, c, n);
    }
    if (E105->marca != MARCA_105) {
        E105->marca = MARCA_105;
        E105->ativo = 0u;
        E105->carregado = 0u;
    }
    u32 amp_idx = APLICADO[0];
    int reinic = (E105->ativo != 2u) || (E105->u.e5.amp_ant != amp_idx);
    E105->ativo = 2u;
    E105->u.e5.amp_ant = amp_idx;
    eq5_aplanar_tone_fabrica();
    eq5_pre_hpf(&E105->u.e5.eq, reinic, amp_idx, (s32 *)buf, n);
    u32 r = NO_ORIGINAL(a, buf, c, n);
    eq5_executar(&E105->u.e5.eq, reinic, amp_idx, alvo, mdb, (s32 *)buf, n);
    return r;
}

u32 motor_no_17(u32 a, u32 buf, u32 c, u32 n)
{
    if (MODO_NO != 2u || APLICADO[12] == 0u) {
        sair_do_eq5_ou_twin();
        return NO_ORIGINAL(a, buf, c, n);
    }
    if (APLICADO[0] != 0u) return eq5_no_17(a, buf, c, n);
    if (E105->marca == MARCA_105 && E105->ativo == 2u) {
        eq5_restaurar_tone_fabrica();
        E105->ativo = 0u;
    }
    if (E105->carregado != QUENTE_TAG ||
        *(volatile u32 *)CODIGO_INI != QUENTE_W0 ||
        *(volatile u32 *)(CODIGO_INI + QUENTE_TAM - 4u) != QUENTE_WLAST) {
        volatile u32 *dst = (volatile u32 *)CODIGO_INI;
        for (u32 i = 0; i < QUENTE_TAM / 4u; i++) dst[i] = QUENTE_BIN[i];
        __asm volatile("dsb\n isb" ::: "memory");
        for (u32 i = 0; i < T_N_CONT; i++) D_CONT[i] = 0u;
        D_CONT[T_PASSO] = 6u;
        E105->marca = MARCA_105;
        E105->ativo = 0u;
        E105->carregado = QUENTE_TAG;
    }
    return ((quente_fn_t)(CODIGO_INI | 1u))(a, buf, c, n, &API_105);
}
