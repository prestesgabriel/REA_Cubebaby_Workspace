/* Teste isolado: somente Modulation substituido por Dimension Stereo (resto 100% de fabrica).
 * - no17 (0x49A60) NAO e desviado: roda o Amp de fabrica no Nucleo 0.
 * - no13 (0x49A5C) roda NO13_ORIG com a Mod de fabrica desativada temporariamente (mantendo Delay/Reverb/IR/Vol de fabrica)
 *   e, se a Mod estava ligada, aplica Dimension Stereo em L/R (ibuf / r_buf[slot]).
 * - saida (0x46480) envia L/R intercalados para o DAC estereo. */
#include "../../sistema/base/cb2_proto.h"
#include "../../dsp/modulacao/mod_orig.h"

typedef uint32_t (*fn_no_t)(uint32_t, uint32_t, uint32_t, uint32_t);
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

#define NO13_ORIG       ((fn_no_t)0x00809E71u)
#define MODO_DSP        (*(volatile uint8_t *)0x00834660u)
#define MOD_ATIVO_ORIG  (*(volatile uint8_t *)0x00834C9Cu) /* estado + 0x63C */
#define MOD_KNOB_ATUAL  (*(volatile uint8_t *)0x0080CB1Cu) /* 0x80CB14 + 8 */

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

typedef struct {
    uint32_t magic;
    cb2_mod_est_t mod;
} teste_dim_est_t;

static inline int32_t rd_s32(const void *p, int i)
{
    int32_t v;
    __builtin_memcpy(&v, (const uint8_t *)p + (unsigned)i * 4u, 4);
    return v;
}

static inline void wr_f32(void *p, int i, float v)
{
    __builtin_memcpy((uint8_t *)p + (unsigned)i * 4u, &v, 4);
}

static inline float rd_f32(const void *p, int i)
{
    float v;
    __builtin_memcpy(&v, (const uint8_t *)p + (unsigned)i * 4u, 4);
    return v;
}

static inline void wr_s32(void *p, int i, int32_t v)
{
    __builtin_memcpy((uint8_t *)p + (unsigned)i * 4u, &v, 4);
}

uint32_t teste_dim_no13(uint32_t a, uint32_t buf_u32, uint32_t c, uint32_t n)
{
    if (MODO_DSP != 2u || n != 128u || buf_u32 == 0u) {
        return NO13_ORIG(a, buf_u32, c, n);
    }

    uint8_t mod_ativo = MOD_ATIVO_ORIG;
    MOD_ATIVO_ORIG = 0u;
    uint32_t ret = NO13_ORIG(a, buf_u32, c, n);
    MOD_ATIVO_ORIG = mod_ativo;

    int slot = (buf_u32 == 0x00834420u) ? 0 : 1;
    int32_t *ibuf = (int32_t *)buf_u32;
    int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
    int32_t *rbuf = r_buf[slot];

    if (mod_ativo == 0u) {
        for (int i = 0; i < 128; i++) {
            wr_s32(rbuf, i, rd_s32(ibuf, i));
        }
        return ret;
    }

    teste_dim_est_t *est = (teste_dim_est_t *)CB2_DSP_EST_ADDR;
    if (est->magic != CB2_MAGIC) {
        cb2_mod_iniciar(&est->mod);
        est->magic = CB2_MAGIC;
    }

    float *fL = (float *)ibuf;
    float *fR = (float *)rbuf;
    for (int i = 0; i < 128; i++) {
        float x = (float)rd_s32(ibuf, i) * 4.6566129e-10f;
        wr_f32(ibuf, i, x);
        wr_f32(rbuf, i, x);
    }

    uint8_t mk = MOD_KNOB_ATUAL;
    uint8_t dim_modo = (mk > 0u) ? (uint8_t)(((mk - 1u) >> 2) & 3u) : 0u;
    uint8_t flags = (uint8_t)(1u | (dim_modo << 4));
    int is_stereo = 1;
    cb2_mod_processar(&est->mod, fL, fR, &is_stereo, 128, 1,
                      CB2_MOD_DIMENSION, flags, 0u, 50u, 50u, 100u, 0u, 0u, 100u);

    for (int i = 0; i < 128; i++) {
        float xl = cb2_clampf(rd_f32(ibuf, i), -0.99989998f, 0.99989998f);
        float xr = cb2_clampf(rd_f32(rbuf, i), -0.99989998f, 0.99989998f);
        wr_s32(ibuf, i, cb2_cvt_s32(xl * 2147483648.0f));
        wr_s32(rbuf, i, cb2_cvt_s32(xr * 2147483648.0f));
    }
    return ret;
}

uint32_t teste_dim_saida(int karaoke_ctx, int32_t *buf, int n, uint32_t p4)
{
    uint8_t modo = MODO_DSP;
    uint8_t k640 = *(volatile uint8_t *)(karaoke_ctx + 0x640);
    uint8_t *dac = *(uint8_t **)(karaoke_ctx + 0x618);
    uint8_t dac_ch = dac ? *(uint8_t *)(*(uint32_t *)(dac + 0x58) + 8u) : 0u;

    if (modo != 2u || k640 != 0u || n != 128 || dac_ch != 2u) {
        return ORIG_9CE0(karaoke_ctx, buf, n, p4);
    }

    uint8_t k608 = *(volatile uint8_t *)(karaoke_ctx + 0x608);
    if (k608 == 0u) {
        if (ORIG_SEM_TAKE(*(uint32_t *)(karaoke_ctx + 0x634), 0u) != 1) return 0u;
        ORIG_SEM_GIVE(*(uint32_t *)(karaoke_ctx + 0x634));
    }

    int slot = ((uint32_t)buf == 0x00834420u) ? 0 : 1;
    int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
    int32_t *R = r_buf[slot];
    int32_t *stereo = (int32_t *)karaoke_ctx;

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
        dac_write(dac, stereo, 128);
        *(volatile uint16_t *)(karaoke_ctx + 0x60A) = 0u;
        ORIG_SEM_GIVE(*(uint32_t *)(karaoke_ctx + 0x62C));
    } else {
        int8_t cnt = (int8_t)(*(volatile int8_t *)0x0083465Du - 1);
        if (cnt < 0) cnt = 0;
        *(volatile uint8_t *)0x0083465Du = (uint8_t)cnt;
        ORIG_SCALE(karaoke_ctx, stereo, 2, 128);
        dac_write(dac, stereo, 128);
    }

    ORIG_BB58();
    return 0u;
}
