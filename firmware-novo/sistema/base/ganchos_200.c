/* Ganchos de entrada dos dois nos de audio do Cube Baby Plus 2.0:
 *  - cb2_no17 (0x49A60, Nucleo 0): sincroniza controles/presets, roda fatia [0..corte), comunica is_stereo.
 *  - cb2_no13 (0x49A5C, Nucleo 1): verifica pausa para gravacao flash, roda fatia [corte..5), volume/Master/Saida Mono. */
#include "cb2_proto.h"
#include "cadeia.h"
#include "presets_ext.h"
#include "saida_estereo.h"
#include "diag_200.h"
#include "ram_dsp.h"
#include "ram_cod.h"

#if CB2_DIAG
_Static_assert(CB2_DSP_EST_ADDR + sizeof(cb2_dsp_est_t) <= CB2_DIAG_ADDR, "cb2_dsp_est_t invadiria o bloco de diagnostico");
#endif

typedef uint32_t (*fn_no_t)(uint32_t, uint32_t, uint32_t, uint32_t);
#define NO17_ORIG ((fn_no_t)0x00809E81u)
#define NO13_ORIG ((fn_no_t)0x00809E71u)

#define MODO_DSP        (*(volatile uint8_t *)0x00834660u)
#define AMP_BLOCO_RAM   ((const cb2_amp_bloco_t *)0x00834670u)
#define IR_BLOCO_RAM    ((const cb2_ir_bloco_t *)0x00834DC4u)
#define TONE_TAB_FLASH  ((const float *)0x00C488C0u)
#define MASTER_FISICO   (*(volatile float *)0x0080CB84u)

#define IPC_CORE1_BUF   (*(volatile uint32_t *)0x0080D2F4u)
#define SYSTICK_VAL     (*(volatile uint32_t *)0xE000E018u)
#define TICK_1KHZ       (*(volatile uint32_t *)0x00801528u)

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

static inline uint32_t tempo_us(void)
{
    uint32_t t1, v, t2;
    do {
        t1 = TICK_1KHZ;
        v = SYSTICK_VAL;
        t2 = TICK_1KHZ;
    } while (t1 != t2);
#if CB2_DIAG
    /* no N1 o diagnóstico pode ligar o SysTick dele com LOAD 0xFFFFFF (cb2_diag_n1_relogio): aí só vale o xTickCount */
    uint32_t sub = (v <= 999u && *(volatile uint32_t *)0xE000E014u == 999u) ? (999u - v) : 0u;
#else
    uint32_t sub = (v <= 999u) ? (999u - v) : 0u;
#endif
    return t1 * 1000u + sub;
}

static inline cb2_dsp_est_t *dsp_est(void)
{
    return (cb2_dsp_est_t *)CB2_DSP_EST_ADDR;
}

static inline uint8_t meter_atualizar(uint8_t ant, float pk)
{
    uint8_t v = (uint8_t)cb2_clampf(pk * 255.0f + 0.5f, 0.0f, 255.0f);
    uint8_t dec = (ant > 2u) ? (uint8_t)(ant - 2u) : 0u;
    return (v >= dec) ? v : dec;
}

static uint32_t calc_hash(const cb2_preset_t *p, uint8_t corte)
{
    uint32_t h = corte;
    for (int i = 0; i < 5; i++) h = (h << 5) ^ p->ordem[i];
    return h;
}

#define RAMDSP_MAGIC (*(volatile uint32_t *)CB2_RAMDSP_MAGIC_ADDR)

uint32_t cb2_no17(uint32_t a, uint32_t buf_u32, uint32_t c, uint32_t n)
{
#if CB2_DIAG
    cb2_diag_iniciar();
    /* sem CB2_RAM2: fusível de no17/no13; com CB2_RAM2: fusível só do N0 (cb2_diag_n0_conta) */
    if (cb2_diag_fundido()) return NO17_ORIG(a, buf_u32, c, n);
#endif
    cb2_dsp_est_t *est = dsp_est();
    if (est->magic != CB2_MAGIC || !est->init) {
        cb2_cadeia_iniciar(est);
    }
    if (cb2_ctrl_ptr()->magic != CB2_MAGIC) {
        cb2_ctrl_iniciar();
    }
    if (MODO_DSP != 2u || n != 128u || buf_u32 == 0u) {
        if (MODO_DSP == 3u || MODO_DSP == 4u) est->was_tuner = 1u;
        return NO17_ORIG(a, buf_u32, c, n);
    }

    uint32_t t0 = tempo_us();
    cb2_xip_acquire(0u);
#if CB2_DIAG_N0
    cb2_diag_par16(&cb2_diag()->n17_ch1, tempo_us() - t0);
#endif
#if CB2_DIAG
    {
        volatile cb2_diag_t *d = cb2_diag();
#if CB2_XIP_WFE
        /* lido aqui, no N0 (registradores privados): 1 = WFE com SEV, 3 = WFE sem SEV, 2 = não seguro (laço) */
        d->espera_modo = cb2_xip_wfe_ok() ? (CB2_XIP_SEV ? 1u : 3u) : 2u;
#else
        d->espera_modo = 0u;
#endif
        if (d->t17_ant != 0u) {
            uint32_t iv = t0 - d->t17_ant;
            d->int17_ult = iv;
            if (iv > d->int17_max) d->int17_max = iv;
        }
        d->t17_ant = t0;
    }
#endif
#if CB2_DIAG_N0FAB
    /* 14/12 (F13): os controles rodam na saída, depois de o bloco ir ao DAC; aqui só se a saída não os rodou */
    if (cb2_diag()->fus_motivo != CB2_N0FAB_SYNC_FEITO) cb2_n0fab_sync();
    cb2_diag()->fus_motivo = 0u;
#else
#if CB2_DIAG
    uint32_t ts0 = tempo_us();
#endif
    cb2_sync_controls();
#if CB2_DIAG
    {
        uint32_t ts1 = tempo_us();
        volatile cb2_diag_t *d = cb2_diag();
        cb2_diag_par(&d->n17_sync_ult, &d->n17_sync_max, ts1 - ts0);
    }
#endif
#endif
    const cb2_preset_t *p = cb2_preset_ativo();
    cb2_ctrl_t *ctrl = (cb2_ctrl_t *)cb2_ctrl_ptr();
    uint8_t corte = ctrl->corte;
    if (corte > 5u) corte = 5u;

    uint32_t h = calc_hash(p, corte);
    if (est->was_tuner) {
        est->was_tuner = 0u;
        cb2_reverb_forcar_reinit(&est->rev);
        cb2_amp_iniciar(&est->amp);
        est->ordem_hash = h;
        est->fade_blocos = 2u;
    } else if (est->ordem_hash != h) {
        est->ordem_hash = h;
        est->fade_blocos = 2u;
    }

#if CB2_DIAG_N0FAB
    /* 13/12, diagnóstico N0FAB: o N0 roda o nó 17 de FÁBRICA inteiro (int32->float, HPF, Amp 0x8328F0, float->int32,
     * tudo na RAM), com o mutex pego (o Amp salta para a flash 0xC13BF8 ao trocar de modelo; o N1 só pede o mutex
     * nas modulações da flash). Amp ligado/desligado e tipo ficam por conta do próprio firmware de fábrica.
     * cb2_sync_controls (acima) segue valendo para o N1. Pergunta: o Amp de fábrica fica mais lento quando o N1
     * trabalha (A/B ligados) do que com o N1 quase parado (A e B desligados)? */
    {
        int slot_f = (IPC_CORE1_BUF == 0x00834420u) ? 1 : 0;
        est->is_stereo_slot[slot_f] = 0u; /* saída do nó de fábrica: int32 mono em ibuf */
        /* 14/12 (F15): o nó de fábrica roda todo na RAM; só salta para a flash 0xC13BF8 quando o byte 0 do bloco do Amp
         * é 1 (trocar de modelo). Fora disso, solta o mutex antes, para o N1 não esperar ~1.500 µs por ele. */
        int carregar = (*(volatile uint8_t *)0x00834670u == 1u);
        if (!carregar) cb2_xip_release(0u);
        uint32_t tf0 = tempo_us();
        NO17_ORIG(a, buf_u32, c, n);
        uint32_t tf1 = tempo_us();
        volatile cb2_diag_t *d = cb2_diag();
        cb2_diag_par16(&d->n13_conv_ult, tf1 - tf0);
        ctrl->cpu_n0_us = (uint16_t)(tf1 - t0);
        cb2_diag_chamada(&d->n17_cham, &d->n17_ult, &d->n17_max, tf1 - t0, 1u);
        volatile cb2_meter_t *mt = (volatile cb2_meter_t *)CB2_METER_ADDR;
        mt->corte = corte;
        mt->cpu_n0_us = ctrl->cpu_n0_us;
        if (carregar) cb2_xip_release(0u);
        return n;
    }
#endif
    /* cb2_no17 recebe 0x00821200; FUN_0080a400 copia para o buffer oposto ao ativo em 0x80D2F4 */
    int slot = (IPC_CORE1_BUF == 0x00834420u) ? 1 : 0;
    void *ibuf = (void *)buf_u32;
    int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
    void *rbuf = (void *)r_buf[slot];

    float *fL = (float *)ibuf;
    float *fR = (float *)rbuf;
    float pk_in = 0.0f;
#if CB2_DIAG
    uint32_t tc0 = tempo_us();
#endif
    for (int i = 0; i < 128; i++) {
        float x = (float)rd_s32(ibuf, i) * 4.6566129e-10f;
        float ax = cb2_fabsf(x);
        if (ax > pk_in) pk_in = ax;
        wr_f32(ibuf, i, x);
        wr_f32(rbuf, i, x);
    }
#if CB2_DIAG
    uint32_t tc1 = tempo_us();
#endif

    int is_stereo = 0;
    cb2_cadeia_rodar_fatia(est, p, AMP_BLOCO_RAM, TONE_TAB_FLASH, IR_BLOCO_RAM,
                           0, (int)corte, fL, fR, &is_stereo, 128);
    est->is_stereo_slot[slot] = (uint8_t)is_stereo;

#if CB2_DIAG
    uint32_t tc2 = tempo_us();
#endif
    for (int i = 0; i < 128; i++) {
        float xl = cb2_clampf(rd_f32(ibuf, i), -1.0f, 0.99999994f);
        wr_s32(ibuf, i, cb2_cvt_s32(xl * 2147483648.0f));
        if (is_stereo) {
            float xr = cb2_clampf(rd_f32(rbuf, i), -1.0f, 0.99999994f);
            wr_s32(rbuf, i, cb2_cvt_s32(xr * 2147483648.0f));
        }
    }
#if CB2_DIAG
    {
        uint32_t tc3 = tempo_us();
        volatile cb2_diag_t *d = cb2_diag();
        cb2_diag_par(&d->n17_conv_ult, &d->n17_conv_max, (tc1 - tc0) + (tc3 - tc2));
    }
#endif

    ctrl->cpu_n0_us = (uint16_t)(tempo_us() - t0);
#if CB2_DIAG
    {
        volatile cb2_diag_t *d = cb2_diag();
        uint32_t us17 = tempo_us() - t0;
        cb2_diag_chamada(&d->n17_cham, &d->n17_ult, &d->n17_max, us17, 1u);
#if CB2_DIAG_N0
        cb2_diag_n0_conta(us17);
#endif
    }
#endif
    {
        volatile cb2_meter_t *mt = (volatile cb2_meter_t *)CB2_METER_ADDR;
        mt->in_peak = meter_atualizar(mt->in_peak, pk_in);
        mt->corte = corte;
        mt->cpu_n0_us = ctrl->cpu_n0_us;
    }
    cb2_xip_release(0u);
    return n;
}

/* Nó 13 de fábrica (0x809E71 -> bl 0x832D24). 13/12, desmontagem do .up A: só no MODO_DSP 2 ele chama Mod (0x833864),
 * Delay (0x832484), Reverb (0x833938) e IR (0x833130); no modo 4 chama só o afinador (0x833DC4) e 0x832B80; nos outros
 * modos não chama nada. Mod/Delay/Reverb ficam em 0x832484 e 0x8331D4, que agora têm o NOSSO código (RAM2): no modo 2
 * o original NUNCA pode rodar, nem antes de est/ctrl iniciarem, nem com n != 128 ou buf = 0 (saltaria para dentro do
 * nosso código e travaria, como o nó 17 no F10 98E0F0C4). Nesses blocos o buffer volta sem tocar (1 bloco, no boot). */
static uint32_t no13_original(uint32_t a, uint32_t buf_u32, uint32_t c, uint32_t n)
{
    if (MODO_DSP == 2u) return n;
    return NO13_ORIG(a, buf_u32, c, n);
}

uint32_t cb2_no13(uint32_t a, uint32_t buf_u32, uint32_t c, uint32_t n)
{
    cb2_checar_pausa_core1();
#if CB2_DIAG
#if !CB2_RAM2
    if (cb2_diag()->magic != CB2_DIAG_MAGIC || cb2_diag_fundido()) return no13_original(a, buf_u32, c, n);
#else
    if (cb2_diag()->magic != CB2_DIAG_MAGIC) return no13_original(a, buf_u32, c, n);
#endif
#endif

    cb2_dsp_est_t *est = dsp_est();
    if (est->magic != CB2_MAGIC || !est->init || cb2_ctrl_ptr()->magic != CB2_MAGIC) {
        return no13_original(a, buf_u32, c, n);
    }
    if (MODO_DSP != 2u || n != 128u || buf_u32 == 0u) {
        return no13_original(a, buf_u32, c, n);
    }

#if CB2_DIAG
    cb2_diag_n1_relogio();
    uint32_t m13 = cb2_diag_marca();
#endif
    uint32_t t0 = tempo_us();
#if CB2_RAMDSP && !CB2_DIAG_TRECHOS
    if (RAMDSP_MAGIC != CB2_MAGIC) {
        cb2_xip_acquire(1u);
        cb2_ramdsp_n1_entrou();
        cb2_ramdsp_garantir();
        cb2_xip_release(1u);
    }
    if (RAMDSP_MAGIC == CB2_MAGIC) {
        cb2_ctrl_t *ctrl = (cb2_ctrl_t *)cb2_ctrl_ptr();
        const cb2_preset_t *p = cb2_preset_ativo();
        uint8_t corte = ctrl->corte;
        if (corte > 5u) corte = 5u;
        int slot = (buf_u32 == 0x00834420u) ? 0 : 1;
        void *ibuf = (void *)buf_u32;
        int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
        void *rbuf = (void *)r_buf[slot];
        float vol_alvo = ((float)p->preset_vol / 127.0f) * 1.4f * MASTER_FISICO;
        if (est->fade_blocos > 0u) { est->fade_blocos--; vol_alvo = 0.0f; }
        volatile cb2_master_ctrl_t *mc = cb2_master_ctrl_ptr();
        uint8_t raw_m = (mc->magic == CB2_MASTER_MAGIC) ? mc->valor : 127u;
        if (raw_m > 127u) raw_m = 127u;
        float master_alvo = (raw_m >= 127u) ? 1.0f : ((float)raw_m * (1.0f / 127.0f));

        cb2_ramcod_no13_t rc = {
            est, p, corte, {0, 0, 0}, ibuf, rbuf, (int)est->is_stereo_slot[slot],
            vol_alvo, master_alvo, (ctrl->global_flags & 1u) ? 1 : 0, 0.0f, 0.0f,
            (cb2_rc_amp_fn)cb2_amp_processar, (cb2_rc_ir_fn)cb2_ir_processar, (cb2_rc_mod_fn)cb2_mod_processar,
            cb2_xip_acquire, cb2_xip_release,
        };
        uint32_t tc0 = tempo_us();
        cb2_ramdsp_no13_tudo(&rc);
        uint32_t tc1 = tempo_us();
        mc->atual_q16 = (uint32_t)(est->saida.master_cur * 65536.0f + 0.5f);
        ctrl->cpu_n1_us = (uint16_t)(tempo_us() - t0);
#if CB2_DIAG
        {
            volatile cb2_diag_t *d = cb2_diag();
            cb2_diag_par(&d->n13_fatia_ult, &d->n13_fatia_max, tc1 - tc0);
            cb2_diag_par(&d->n13_ult_n1, &d->n13_max_n1, cb2_diag_desde(m13));
            cb2_diag_chamada(&d->n13_cham, &d->n13_ult, &d->n13_max, tempo_us() - t0, 2u);
        }
#else
        (void)tc0; (void)tc1;
#endif
        {
            volatile cb2_meter_t *mt = (volatile cb2_meter_t *)CB2_METER_ADDR;
            mt->out_l_peak = meter_atualizar(mt->out_l_peak, rc.pk_l);
            mt->out_r_peak = meter_atualizar(mt->out_r_peak, rc.pk_r);
            mt->cpu_n1_us = ctrl->cpu_n1_us;
        }
        return n;
    }
#endif
    cb2_xip_acquire(1u);
#if CB2_RAMDSP
    cb2_ramdsp_n1_entrou(); /* daqui em diante o N1 não roda o Delay de fábrica: o blob pode ser instalado */
#endif
    cb2_ctrl_t *ctrl = (cb2_ctrl_t *)cb2_ctrl_ptr();
    const cb2_preset_t *p = cb2_preset_ativo();
    uint8_t corte = ctrl->corte;
    if (corte > 5u) corte = 5u;

    int slot = (buf_u32 == 0x00834420u) ? 0 : 1;
    void *ibuf = (void *)buf_u32;
    int32_t (*r_buf)[128] = (int32_t (*)[128])CB2_DSP_RBUF_ADDR;
    void *rbuf = (void *)r_buf[slot];

    int is_stereo = (int)est->is_stereo_slot[slot];
    float *fL = (float *)ibuf;
    float *fR = (float *)rbuf;
#if CB2_DIAG
    uint32_t tc0 = tempo_us();
#endif
    {
        for (int i = 0; i < 128; i++) {
            float xl = (float)rd_s32(ibuf, i) * 4.6566129e-10f;
            float xr = is_stereo ? ((float)rd_s32(rbuf, i) * 4.6566129e-10f) : xl;
            wr_f32(ibuf, i, xl);
            wr_f32(rbuf, i, xr);
        }
    }
#if CB2_DIAG
    uint32_t tc1 = tempo_us();
    uint32_t tf0 = tc1;
#endif

    cb2_cadeia_rodar_fatia(est, p, AMP_BLOCO_RAM, TONE_TAB_FLASH, IR_BLOCO_RAM,
                           (int)corte, 5, fL, fR, &is_stereo, 128);
#if CB2_DIAG
    uint32_t tf1 = tempo_us();
    cb2_diag_par(&cb2_diag()->n13_fatia_ult, &cb2_diag()->n13_fatia_max, tf1 - tf0);
    uint32_t tc2 = tf1;
#endif

    float vol_alvo = ((float)p->preset_vol / 127.0f) * 1.4f * MASTER_FISICO;
    if (est->fade_blocos > 0u) {
        est->fade_blocos--;
        vol_alvo = 0.0f;
    }

    volatile cb2_master_ctrl_t *mc = cb2_master_ctrl_ptr();
    uint8_t raw_m = (mc->magic == CB2_MASTER_MAGIC) ? mc->valor : 127u;
    if (raw_m > 127u) raw_m = 127u;
    float master_alvo = (raw_m >= 127u) ? 1.0f : ((float)raw_m * (1.0f / 127.0f));

    float pk_l = 0.0f, pk_r = 0.0f;
    {
        cb2_saida_finalizar(&est->saida, fL, fR, is_stereo, 128,
                            vol_alvo, master_alvo, (ctrl->global_flags & 1u) ? 1 : 0);
        for (int i = 0; i < 128; i++) {
            float xl = cb2_clampf(rd_f32(ibuf, i), -0.99989998f, 0.99989998f);
            float xr = cb2_clampf(rd_f32(rbuf, i), -0.99989998f, 0.99989998f);
            float al = cb2_fabsf(xl), ar = cb2_fabsf(xr);
            if (al > pk_l) pk_l = al;
            if (ar > pk_r) pk_r = ar;
            wr_s32(ibuf, i, cb2_cvt_s32(xl * 2147483648.0f));
            wr_s32(rbuf, i, cb2_cvt_s32(xr * 2147483648.0f));
        }
    }

    mc->atual_q16 = (uint32_t)(est->saida.master_cur * 65536.0f + 0.5f);
#if CB2_DIAG
    {
        uint32_t tc3 = tempo_us();
        volatile cb2_diag_t *d = cb2_diag();
#if !CB2_DIAG_N0
        cb2_diag_par(&d->n13_conv_ult, &d->n13_conv_max, (tc1 - tc0) + (tc3 - tc2));
#else
        (void)d; (void)tc0; (void)tc1; (void)tc2; (void)tc3;
#endif
    }
#endif

    ctrl->cpu_n1_us = (uint16_t)(tempo_us() - t0);
#if CB2_DIAG
    {
        volatile cb2_diag_t *d = cb2_diag();
        cb2_diag_par(&d->n13_ult_n1, &d->n13_max_n1, cb2_diag_desde(m13));
        cb2_diag_chamada(&d->n13_cham, &d->n13_ult, &d->n13_max, tempo_us() - t0, 2u);
    }
#endif
    {
        volatile cb2_meter_t *mt = (volatile cb2_meter_t *)CB2_METER_ADDR;
        mt->out_l_peak = meter_atualizar(mt->out_l_peak, pk_l);
        mt->out_r_peak = meter_atualizar(mt->out_r_peak, pk_r);
        mt->cpu_n1_us = ctrl->cpu_n1_us;
    }
    cb2_xip_release(1u);
    return n;
}
