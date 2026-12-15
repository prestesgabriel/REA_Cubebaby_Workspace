#include "saida_estereo.h"
#include "cb2_proto.h"
#include "presets_ext.h"
#include "diag_200.h"

typedef uint32_t (*fn_orig_9ce0_t)(int, int32_t *, int, uint32_t);
typedef void (*fn_scale_t)(int, int32_t *, int, int);
typedef void (*fn_mix_pc_t)(uint32_t, int32_t *, int, int);
typedef int  (*fn_pc_ready_t)(int);
typedef int  (*fn_usb_mode_t)(void);
typedef void (*fn_usb_send_t)(uint32_t, int32_t *, int, int);
typedef void (*fn_conv32_16_t)(uint32_t, int32_t *, int);
typedef void (*fn_conv_mono_t)(uint32_t, int32_t *, int);
typedef void (*fn_void_t)(void);
typedef void (*fn_sem_give_t)(uint32_t);
typedef int  (*fn_sem_take_t)(uint32_t, uint32_t);
typedef void (*fn_usb_misc_t)(uint32_t, int);
typedef void (*fn_memcpy_t)(void *, const void *, uint32_t);
typedef void (*fn_dac_write_t)(void *, void *, int);

#define ORIG_9CE0     ((fn_orig_9ce0_t)0x00809CE1u)
#define ORIG_SCALE    ((fn_scale_t)0x00809B89u)
#define ORIG_MIX_PC   ((fn_mix_pc_t)0x00809BFDu)
#define ORIG_PC_READY ((fn_pc_ready_t)0x00809C6Bu)
#define ORIG_USB_MODE ((fn_usb_mode_t)0x0080BAF3u)
#define ORIG_USB_SEND ((fn_usb_send_t)0x0080BB01u)
#define ORIG_CONV_LR  ((fn_conv32_16_t)0x00804AD5u)
#define ORIG_CONV_MN  ((fn_conv_mono_t)0x00804B65u)
#define ORIG_USB_MISC ((fn_usb_misc_t)0x00830C17u)
#define ORIG_BB58     ((fn_void_t)0x0080BB59u)
#define ORIG_SEM_GIVE ((fn_sem_give_t)0x00009A55u)
#define ORIG_SEM_TAKE ((fn_sem_take_t)0x00009A95u)
#define ORIG_MEMCPY   ((fn_memcpy_t)0x00068BC1u)

#if CB2_DIAG
static uint32_t cb2_saida_corpo(int karaoke_ctx, int32_t *buf, int n, uint32_t p4);
#endif

#if CB2_DIAG_N0FAB
void cb2_n0fab_sync(void)
{
    uint32_t t0 = cb2_diag_us();
    cb2_sync_controls();
    volatile cb2_diag_t *d = cb2_diag();
    cb2_diag_par(&d->n17_sync_ult, &d->n17_sync_max, cb2_diag_us() - t0);
}

static inline uint32_t ipsr_atual(void)
{
    uint32_t ip;
    __asm volatile("mrs %0, ipsr" : "=r"(ip));
    return ip & 0x1FFu;
}
#endif

uint32_t cb2_saida(int karaoke_ctx, int32_t *buf, int n, uint32_t p4)
{
    uint8_t modo = *(volatile uint8_t *)0x00834660u;
    uint8_t k640 = *(volatile uint8_t *)(karaoke_ctx + 0x640);
    uint8_t *dac = *(uint8_t **)(karaoke_ctx + 0x618);
    uint8_t dac_ch = dac ? *(uint8_t *)(*(uint32_t *)(dac + 0x58) + 8u) : 0u;

    /* Fora do modo normal (afinador, boot, bypass) ou caso raro de DAC mono, delega ao original */
    if (modo != 2u || k640 != 0u || n != 128 || dac_ch != 2u) {
        return ORIG_9CE0(karaoke_ctx, buf, n, p4);
    }
#if CB2_DIAG
    if (cb2_diag()->magic != CB2_DIAG_MAGIC || cb2_diag_fundido()) return ORIG_9CE0(karaoke_ctx, buf, n, p4);
    uint32_t td0 = cb2_diag_us();
    uint32_t rd = cb2_saida_corpo(karaoke_ctx, buf, n, p4);
    {
        volatile cb2_diag_t *d = cb2_diag();
        /* motivo 0: só mede (dac_write pode esperar o DMA, como no original); não dispara o fusível */
        cb2_diag_chamada(&d->sai_cham, &d->sai_ult, &d->sai_max, cb2_diag_us() - td0, 0u);
    }
    return rd;
}

static uint32_t cb2_saida_corpo(int karaoke_ctx, int32_t *buf, int n, uint32_t p4)
{
    uint8_t *dac = *(uint8_t **)(karaoke_ctx + 0x618);
    (void)n; (void)p4;
#endif

    uint8_t k608 = *(volatile uint8_t *)(karaoke_ctx + 0x608);
    if (k608 == 0u) {
        if (ORIG_SEM_TAKE(*(uint32_t *)(karaoke_ctx + 0x634), 0u) != 1) return 0u;
        ORIG_SEM_GIVE(*(uint32_t *)(karaoke_ctx + 0x634));
    }

#if CB2_DIAG_N0FAB
    uint32_t tq0 = cb2_diag_us();
#endif
    cb2_xip_acquire(0u);
#if CB2_DIAG_N0FAB
    uint32_t tq1 = cb2_diag_us();
    cb2_diag_par16(&cb2_diag()->n17_conv_ult, tq1 - tq0); /* +0x7C: espera do mutex na saída */
#endif

    int slot = ((uint32_t)buf == 0x00834420u) ? 0 : 1;
    int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
    int32_t *R = r_buf[slot];
    int32_t *stereo = (int32_t *)karaoke_ctx; /* karaoke+0x000: 1024 B reservados para L/R intercalado */

    for (int i = 0; i < 128; i++) {
        stereo[2 * i]     = buf[i];
        stereo[2 * i + 1] = R[i];
    }

    int usb_mode = ORIG_USB_MODE();
    int pc_ok = ORIG_PC_READY(karaoke_ctx);
    uint32_t pc_buf = *(uint32_t *)(karaoke_ctx + 0x600);
    uint32_t usb_obj = *(uint32_t *)(karaoke_ctx + 0x604);
    uint8_t k609 = *(volatile uint8_t *)(karaoke_ctx + 0x609);
    fn_dac_write_t dac_write = *(fn_dac_write_t *)(dac + 4u);

    if (pc_ok && k608 == 0u) {
        *(volatile uint8_t *)0x0083465Du = 4u;
        if (usb_mode == 3) {
            int32_t *tmp = (int32_t *)(karaoke_ctx + 0x400);
            ORIG_CONV_MN((uint32_t)tmp, buf, 128);
            ORIG_USB_SEND(usb_obj, tmp, 128, 3);
        } else if (usb_mode == 1) {
            ORIG_USB_SEND(usb_obj, (int32_t *)pc_buf, 128, 1);
        }
        if (k609 != 0u) {
            ORIG_USB_MISC(usb_obj, 128);
        }
        ORIG_SCALE(karaoke_ctx, stereo, 2, 128);
        ORIG_MIX_PC(pc_buf, stereo, 2, 128);
        if (k609 != 0u) {
            ORIG_MEMCPY(buf, (const void *)usb_obj, 0x200u);
            if (usb_mode == 4) {
                ORIG_CONV_LR(pc_buf, stereo, 128);
                ORIG_USB_SEND(usb_obj, (int32_t *)pc_buf, 128, 4);
            }
            ORIG_MIX_PC((uint32_t)buf, stereo, 2, 128);
        } else if (usb_mode == 4) {
            ORIG_CONV_LR(pc_buf, stereo, 128);
            ORIG_USB_SEND(usb_obj, (int32_t *)pc_buf, 128, 4);
        }
        if (usb_mode == 5) {
            ORIG_CONV_LR(pc_buf, stereo, 128);
            ORIG_USB_SEND(usb_obj, (int32_t *)pc_buf, 128, 5);
        }
        cb2_xip_release(0u);
#if CB2_DIAG_N0FAB
        uint32_t tw0 = cb2_diag_us();
        cb2_diag_par16(&cb2_diag()->amp_ram, tw0 - tq1); /* +0x94: intercalar + USB/PC (ORIG_*) */
#endif
        dac_write(dac, stereo, 128);
#if CB2_DIAG_N0FAB
        cb2_diag_par16(&cb2_diag()->n17_conv_max, cb2_diag_us() - tw0); /* +0x80: dac_write */
#endif
        *(volatile uint16_t *)(karaoke_ctx + 0x60A) = 0u;
        ORIG_SEM_GIVE(*(uint32_t *)(karaoke_ctx + 0x62C));
    } else {
        int8_t cnt = (int8_t)(*(volatile int8_t *)0x0083465Du - 1);
        if (cnt < 0) cnt = 0;
        *(volatile uint8_t *)0x0083465Du = (uint8_t)cnt;
        ORIG_SCALE(karaoke_ctx, stereo, 2, 128);
        cb2_xip_release(0u);
#if CB2_DIAG_N0FAB
        uint32_t tw0 = cb2_diag_us();
        cb2_diag_par16(&cb2_diag()->amp_ram, tw0 - tq1);
#endif
        dac_write(dac, stereo, 128);
#if CB2_DIAG_N0FAB
        cb2_diag_par16(&cb2_diag()->n17_conv_max, cb2_diag_us() - tw0);
#endif
    }

    ORIG_BB58();
#if CB2_DIAG_N0FAB
    /* F13: os controles rodam aqui, com o bloco já entregue ao DAC, e não mais dentro do no17 (antes do Amp). Só fora
     * de interrupção (o salvar preset grava a flash e pode demorar); senão o próximo no17 os roda, como antes. */
    if (ipsr_atual() == 0u) {
        cb2_xip_acquire(0u);
        cb2_n0fab_sync();
        cb2_xip_release(0u);
        cb2_diag()->fus_motivo = CB2_N0FAB_SYNC_FEITO;
    }
#endif
    return 0u;
}
