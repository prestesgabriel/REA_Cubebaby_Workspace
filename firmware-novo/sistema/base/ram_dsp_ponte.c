/* Ponte na flash para o DLY/REV que roda da RAM (ram_dsp.h). Tem os mesmos nomes de delay_orig.c e reverb_orig.c,
 * então cadeia.c e ganchos_200.c não mudam. Só existe no firmware (fora do teste do PC) e com CB2_RAMDSP = 1.
 *
 * Regras (todas as chamadas de processamento acontecem com o mutex XIP pego por quem chama):
 *  - instalação: copia RAM_DSP_BIN da flash para 0x81528C, confere byte a byte, dsb/isb e só então grava o magic.
 *    Só instala depois que o N1 rodou o caminho do Plus uma vez (cb2_ramdsp_n1_entrou): antes disso o cb2_no13 ainda
 *    pode estar no Delay de fábrica, que escreve na mesma RAM. Até instalar, DLY/REV ficam em bypass (poucos blocos).
 *  - processamento: cb2_xip_call_ram3 solta o mutex enquanto o blob roda e pega de novo na volta.
 *  - iniciar: não toca na RAM; zera e->init para o blob se iniciar sozinho na primeira chamada (zera linha/pool lá). */
#include "ram_dsp.h"

#if !defined(HOST_TEST) && !defined(CB2_RAMDSP_BLOB) && CB2_RAMDSP

#include "../../dsp/delay/delay_orig.h"
#include "../../dsp/reverb/reverb_orig.h"
#include "cb2_proto.h"
#include "presets_ext.h"
#include "ram_dsp_bin.h"

_Static_assert(sizeof(RAM_DSP_BIN) <= CB2_RAMDSP_CODE_MAX, "blob do DLY/REV maior que 0x81528C..0x81727F");
_Static_assert(RAM_DSP_ENTRADA_OFF == 0u, "cb2_ramdsp_entrada tem de ser a primeira função do blob");

#define RAMDSP_MAGIC (*(volatile uint32_t *)CB2_RAMDSP_MAGIC_ADDR)
#define RAMDSP_N1    (*(volatile uint32_t *)CB2_RAMDSP_N1_ADDR)

#define RAMDSP_OCUP   ((volatile uint8_t *)CB2_RAMDSP_OCUP_ADDR)

static inline uint32_t nucleo_atual(void)
{
    uint32_t sp;
    __asm volatile("mov %0, sp" : "=r"(sp));
    return (sp >= 0x00830000u) ? 1u : 0u; /* mesma regra de cb2_xip_call_ram3 */
}

void cb2_ramdsp_n1_entrou(void)
{
    if (RAMDSP_N1 != 1u) RAMDSP_N1 = 1u;
}

/* Com o mutex pego. Devolve 1 se o blob está pronto para ser chamado. */
int cb2_ramdsp_garantir(void)
{
    if (RAMDSP_MAGIC == CB2_MAGIC) return 1;
    if (RAMDSP_N1 != 1u) return 0;
    volatile uint8_t *dst = (volatile uint8_t *)CB2_RAMDSP_CODE_ADDR;
    for (unsigned i = 0; i < (unsigned)sizeof(RAM_DSP_BIN); i++) dst[i] = RAM_DSP_BIN[i];
    for (unsigned i = 0; i < (unsigned)sizeof(RAM_DSP_BIN); i++) {
        if (dst[i] != RAM_DSP_BIN[i]) return 0;
    }
    __asm volatile("dsb\n\tisb" ::: "memory");
    RAMDSP_MAGIC = CB2_MAGIC;
    __asm volatile("dsb" ::: "memory");
    return 1;
}

#define RAMDSP_FN ((void (*)(void *, int, const void *))(CB2_RAMDSP_CODE_ADDR + RAM_DSP_ENTRADA_OFF + 1u))

static void ramdsp_chamar(void *a, int op)
{
    uint32_t c = nucleo_atual();
    RAMDSP_OCUP[c] = 1u;
    __asm volatile("dmb" ::: "memory");
    cb2_xip_call_ram3(RAMDSP_FN, a, op, 0);
    __asm volatile("dmb" ::: "memory");
    RAMDSP_OCUP[c] = 0u;
}

void cb2_ramdsp_no13_tudo(void *rc)
{
    RAMDSP_FN(rc, CB2_RAMDSP_OP_NO13_TUDO, 0);
}

void cb2_ramdsp_no17_tudo(void *rc)
{
    RAMDSP_FN(rc, CB2_RAMDSP_OP_NO17_TUDO, 0);
}

int cb2_ramdsp_no13_in(float *bufL, float *bufR, int is_stereo, int n)
{
    if (!cb2_ramdsp_garantir()) return 0;
    cb2_ramdsp_args_t a = { 0, bufL, bufR, 0, n, is_stereo, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
    ramdsp_chamar(&a, CB2_RAMDSP_OP_NO13_IN);
    return 1;
}

int cb2_ramdsp_no13_out(void *saida_est, float *bufL, float *bufR, int is_stereo, int n,
                        float vol_alvo, float master_alvo, int saida_mono, float *pk_l, float *pk_r)
{
    if (!cb2_ramdsp_garantir()) return 0;
    cb2_ramdsp_no13_out_t o = { saida_est, bufL, bufR, is_stereo, n, vol_alvo, master_alvo, saida_mono, 0.0f, 0.0f };
    ramdsp_chamar(&o, CB2_RAMDSP_OP_NO13_OUT);
    *pk_l = o.pk_l;
    *pk_r = o.pk_r;
    return 1;
}

int cb2_ramdsp_amp_full(void *amp_est, const void *amp_bloco, float *buf, int n, int ativo,
                        uint8_t eq3_on, uint8_t master_100)
{
    if (!cb2_ramdsp_garantir()) return 0;
    cb2_ramdsp_amp_t am = { amp_est, amp_bloco, buf, n, ativo, eq3_on, master_100 };
    ramdsp_chamar(&am, CB2_RAMDSP_OP_AMP_FULL);
    return 1;
}

void cb2_delay_iniciar(cb2_dly_est_t *e)
{
    e->init = 0u;
}

void cb2_delay_processar(cb2_dly_est_t *e, float *bufL, float *bufR, int *is_stereo, int n, int ativo,
                         uint8_t tipo, uint8_t stereo_on, uint16_t tam_alvo, uint8_t fb_100, uint8_t mix_100,
                         uint8_t mod_rate_100, uint8_t mod_depth_100)
{
    if (!ativo && e->init) return;  /* desligado e já iniciado: o blob só voltaria na hora (sem soltar o mutex à toa) */
    cb2_ramdsp_args_t a = {
        e, bufL, bufR, is_stereo, n, ativo, tipo, stereo_on, tam_alvo,
        fb_100, mix_100, mod_rate_100, mod_depth_100,
    };
    cb2_xip_call_ram3((void (*)(void *, int, const void *))0x008331D5u, &a, 0, 0);
}

void cb2_reverb_iniciar(cb2_rev_est_t *e)
{
    e->init = 0u;
}

void cb2_reverb_forcar_reinit(cb2_rev_est_t *e)
{
    e->tipo_atual = 0xFFu; /* igual a reverb_orig.c */
}

void cb2_reverb_processar(cb2_rev_est_t *e, float *bufL, float *bufR, int *is_stereo, int n, int ativo,
                          uint8_t tipo, uint8_t stereo_on, uint8_t decay_100, uint8_t mix_100, uint8_t tone_100,
                          uint8_t mod_100)
{
    if (!ativo && e->init) return;
    if (!cb2_ramdsp_garantir()) return;
    cb2_ramdsp_args_t a = {
        e, bufL, bufR, is_stereo, n, ativo, tipo, stereo_on, 0u,
        decay_100, mix_100, tone_100, mod_100,
    };
    ramdsp_chamar(&a, CB2_RAMDSP_OP_REV_PROC);
}

#else
typedef int cb2_ram_dsp_ponte_vazio; /* ISO C: unidade de tradução não pode ficar vazia */
#endif
