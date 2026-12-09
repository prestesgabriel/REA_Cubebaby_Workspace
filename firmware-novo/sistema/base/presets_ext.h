/* Gerenciamento de presets estendidos (CB2_CTRL em 0x80BE00), mapeamento de knobs fisicos,
 * integracao com footswitches e persistencia segura em flash 0x5F000 (16 x 256 B com CRC-16). */
#ifndef CB2_PRESETS_EXT_H
#define CB2_PRESETS_EXT_H

#include "cb2_proto.h"

#ifdef HOST_TEST
extern uint8_t host_flash_5f000[4096];
extern cb2_ctrl_t host_cb2_ctrl;
extern cb2_master_ctrl_t host_mv01_ctrl;
extern uint8_t host_knobs_cru[16];
extern uint8_t host_aplicado[16];
extern uint8_t host_live_orig[16];
extern uint8_t host_banco_orig[48];
extern uint8_t host_ativo_slot;
extern uint8_t host_ativo_modo;
extern uint32_t host_save_cnt;
#endif

volatile cb2_ctrl_t *cb2_ctrl_ptr(void);
volatile cb2_master_ctrl_t *cb2_master_ctrl_ptr(void);

void cb2_ctrl_iniciar(void);
void cb2_sync_controls(void);
int  cb2_flash_salvar_banco(void);
const cb2_preset_t *cb2_preset_ativo(void);

/* Chamada pelo Nucleo 1 no inicio do bloco para checar pausa em flash e rodar park em RAM se pedido. */
void cb2_checar_pausa_core1(void);

/* Mutex XIP em RAM (0x80BF60..0x80BFFF) para serializar acesso a flash 0xC50000 entre os 2 nucleos. */
void cb2_xip_acquire(uint32_t core);
void cb2_xip_release(uint32_t core);
void cb2_xip_call_ram3(void (*fn)(void *, int, const void *), void *a0, int a1, const void *a2);

/* 09/12, só na versão de diagnóstico diag200_espera (CB2_XIP_WFE=1): o Núcleo 0 pode esperar o mutex dormindo (WFE)
 * só fora de interrupção (IPSR = 0), com as interrupções não mascaradas (PRIMASK = 0, BASEPRI = 0: o SysTick de
 * 1 ms o acorda) e com SCR.SLEEPDEEP desligado (sono leve). Registradores privados do núcleo que chama. */
#ifndef CB2_XIP_WFE
#define CB2_XIP_WFE 0
#endif
#if CB2_XIP_WFE && !defined(HOST_TEST)
static inline uint32_t cb2_xip_wfe_ok(void)
{
    uint32_t ip, pm, bp;
    __asm volatile("mrs %0, ipsr" : "=r"(ip));
    __asm volatile("mrs %0, primask" : "=r"(pm));
    __asm volatile("mrs %0, basepri" : "=r"(bp));
    return ((ip & 0x1FFu) == 0u && (pm & 1u) == 0u && bp == 0u &&
            ((*(volatile uint32_t *)0xE000ED10u) & 4u) == 0u) ? 1u : 0u;
}
#endif

#endif
