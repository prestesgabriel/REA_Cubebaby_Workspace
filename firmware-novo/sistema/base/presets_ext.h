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

#endif
