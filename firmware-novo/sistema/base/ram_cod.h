/* Código crítico de áudio em RAM (0x8358A4..0x835F47, <= 1.700 B):
 * evita idas e vindas à flash 0xC50000 entre blocos no N1 (conv13/IR/DLY/REV) e no N0 (sync rápido/conv17),
 * eliminando a contenção XIP com o código de fábrica. Deixa 0x835F50..0x835FFF livre para diag_200.h. */
#ifndef CB2_RAM_COD_H
#define CB2_RAM_COD_H

#include <stdint.h>

#define CB2_RAMCOD_CODE_ADDR   0x008358A4u
#define CB2_RAMCOD_CODE_MAX    (0x00835F48u - CB2_RAMCOD_CODE_ADDR) /* 1.700 B */
#define CB2_RAMCOD_MAGIC_ADDR  0x00835F48u

int cb2_ramcod_garantir(void);
uint32_t cb2_ramcod_no13_addr(void);
uint32_t cb2_ramcod_no17_addr(void);

typedef void (*cb2_rc_amp_fn)(const void *amp_bloco, const float *tab_tone, void *amp_est, float *buf, int n,
                              int ativo, uint8_t tipo, uint8_t gain, uint8_t bass, uint8_t mid, uint8_t treb,
                              uint8_t master, uint8_t eq3_on, uint8_t tone_fab);
typedef void (*cb2_rc_ir_fn)(const void *ir_bloco, void *ir_est, float *buf, int n, int ativo, uint8_t cab_slot);
typedef void (*cb2_rc_mod_fn)(void *mod_est, float *bufL, float *bufR, int *is_stereo, int n, int ativo,
                              uint8_t tipo, uint8_t flags, uint8_t lfo_forma, uint8_t rate, uint8_t depth,
                              uint8_t mix, uint8_t fb, uint8_t fmin, uint8_t fmax);
typedef void (*cb2_rc_sync_fn)(void);
typedef void (*cb2_rc_cadeia_fn)(void *est, const void *p, const void *amp_bloco, const float *tab_tone,
                                 const void *ir_bloco, int ini, int fim, float *bufL, float *bufR, int *is_stereo, int n);
typedef void (*cb2_rc_xip_fn)(uint32_t core);

typedef struct {
    void *est;
    const void *p;
    uint8_t corte;
    uint8_t pad[3];
    void *ibuf;
    void *rbuf;
    int is_stereo;
    float vol_alvo;
    float master_alvo;
    int saida_mono;
    float pk_l;
    float pk_r;
    cb2_rc_amp_fn fn_amp;
    cb2_rc_ir_fn fn_ir;
    cb2_rc_mod_fn fn_mod;
    cb2_rc_xip_fn fn_acq;
    cb2_rc_xip_fn fn_rel;
} cb2_ramcod_no13_t;

typedef struct {
    void *est;
    void *ctrl;
    void *ibuf;
    void *rbuf;
    uint32_t *sync_us;
    uint32_t *conv_us;
    float pk_in;
    uint8_t corte;
    uint8_t is_stereo;
    uint8_t was_tuner;
    uint8_t pad;
    cb2_rc_sync_fn fn_sync;
    cb2_rc_amp_fn fn_amp;
    cb2_rc_cadeia_fn fn_cadeia;
    cb2_rc_xip_fn fn_acq;
    cb2_rc_xip_fn fn_rel;
    void (*fn_rev_reinit)(void *rev_est);
    void (*fn_amp_init)(void *amp_est);
} cb2_ramcod_no17_t;

#endif
