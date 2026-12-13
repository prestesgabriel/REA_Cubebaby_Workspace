#include "presets_ext.h"

#ifdef HOST_TEST
#include <string.h>
uint8_t host_flash_5f000[4096];
cb2_ctrl_t host_cb2_ctrl;
cb2_master_ctrl_t host_mv01_ctrl;
cb2_flash_rec_t host_flash_buf;
uint8_t host_knobs_cru[16];
uint8_t host_aplicado[16];
uint8_t host_live_orig[16];
uint8_t host_banco_orig[48];
uint8_t host_ativo_slot = 0u;
uint8_t host_ativo_modo = 0u;
uint32_t host_save_cnt = 0u;

#define KNOB_CRU       host_knobs_cru
#define ORIG_APLICADO  host_aplicado
#define ORIG_LIVE      host_live_orig
#define ORIG_BANCO     host_banco_orig
#define ORIG_SLOT      host_ativo_slot
#define ORIG_MODO      host_ativo_modo
#define ORIG_SAVE_CNT  host_save_cnt

static void host_flash_ler(void *dst, uint32_t addr, uint32_t len)
{
    if (addr >= CB2_FLASH_SETOR && addr + len <= CB2_FLASH_SETOR + 4096u) {
        memcpy(dst, host_flash_5f000 + (addr - CB2_FLASH_SETOR), len);
    }
}
static int host_flash_commit(uint32_t setor, uint32_t addr, const void *buf, uint32_t len, int do_erase)
{
    if (setor != CB2_FLASH_SETOR || addr < CB2_FLASH_SETOR || addr + len > CB2_FLASH_SETOR + 4096u) return 0;
    if (do_erase) memset(host_flash_5f000, 0xFF, 4096u);
    const uint8_t *src = (const uint8_t *)buf;
    for (uint32_t i = 0; i < len; i++) host_flash_5f000[(addr - CB2_FLASH_SETOR) + i] &= src[i];
    return 1;
}
#else
#include "ram_trampoline_bin.h"

#define KNOB_CRU       ((volatile uint8_t *)0x0080CB04u)
#define ORIG_APLICADO  ((volatile uint8_t *)0x0080CB14u)
#define ORIG_LIVE      ((volatile uint8_t *)0x0080CB74u)
#define ORIG_BANCO     ((volatile uint8_t *)0x0080CBB8u)
#define ORIG_SLOT      (*(volatile uint8_t *)0x0080CB12u)
#define ORIG_MODO      (*(volatile uint8_t *)0x0080CB13u)
#define ORIG_SAVE_CNT  (*(volatile uint32_t *)0x0080CBB4u)

typedef void (*fn_flash_ler_t)(void *dst, uint32_t addr, uint32_t len);
typedef void (*fn_park_t)(volatile cb2_sync_ram_t *sync);
typedef void (*fn_commit_t)(volatile cb2_sync_ram_t *sync, uint32_t addr, uint32_t do_erase);

#define FLASH_LER_ROM   ((fn_flash_ler_t)0x00804031u)
#define SYNC_RAM        ((volatile cb2_sync_ram_t *)CB2_SYNC_RAM_ADDR)
#define XIP_LOCK_RAM    ((volatile cb2_xip_lock_t *)CB2_XIP_STATE_ADDR)

typedef void (*fn_xip_lock_t)(uint32_t core);
typedef void (*fn_xip_call3_t)(uint32_t core, void (*fn)(void *, int, const void *), void *a0, int a1, const void *a2);
#endif

static cb2_flash_rec_t *cb2_flash_buf_ptr(void)
{
#ifdef HOST_TEST
    return &host_flash_buf;
#else
    return (cb2_flash_rec_t *)CB2_FLASH_BUF_ADDR;
#endif
}

volatile cb2_ctrl_t *cb2_ctrl_ptr(void)
{
#ifdef HOST_TEST
    return &host_cb2_ctrl;
#else
    return (volatile cb2_ctrl_t *)CB2_CTRL_ADDR;
#endif
}

volatile cb2_master_ctrl_t *cb2_master_ctrl_ptr(void)
{
#ifdef HOST_TEST
    return &host_mv01_ctrl;
#else
    return (volatile cb2_master_ctrl_t *)CB2_MASTER_ADDR;
#endif
}

static void ler_flash_5f(void *dst, uint32_t addr, uint32_t len)
{
#ifdef HOST_TEST
    host_flash_ler(dst, addr, len);
#else
    FLASH_LER_ROM(dst, addr, len);
#endif
}

static void instalar_trampolim_ram(void)
{
#ifndef HOST_TEST
    volatile cb2_sync_ram_t *sync = SYNC_RAM;
    volatile cb2_xip_lock_t *xip = XIP_LOCK_RAM;
    if (sync->magic != CB2_MAGIC) {
        sync->flash_pause_req = 0u;
        sync->flash_pause_ack = 0u;
        sync->res = 0u;
        uint8_t *dst = (uint8_t *)CB2_TRAMP_ADDR;
        for (unsigned i = 0; i < (unsigned)sizeof(RAM_TRAMP_BIN); i++) dst[i] = RAM_TRAMP_BIN[i];
        __asm volatile("dsb\n\tisb" ::: "memory");
        sync->magic = CB2_MAGIC;
    }
    if (xip->magic != CB2_MAGIC) {
        xip->flag[0] = 0u;
        xip->flag[1] = 0u;
        xip->turn = 0u;
        uint8_t *xdst = (uint8_t *)CB2_XIP_CODE_ADDR;
        for (unsigned i = 0; i < (unsigned)sizeof(RAM_XIP_BIN); i++) xdst[i] = RAM_XIP_BIN[i];
        __asm volatile("dsb\n\tisb" ::: "memory");
        xip->magic = CB2_MAGIC;
    }
#endif
}

void cb2_xip_acquire(uint32_t core)
{
#ifndef HOST_TEST
#if CB2_XIP_WFE
    if (core == 0u && cb2_xip_wfe_ok()) core = 2u; /* bit 1: o N0 espera com WFE (ram_xip_lock.c) */
#endif
    if (XIP_LOCK_RAM->magic == CB2_MAGIC) {
        ((fn_xip_lock_t)(CB2_XIP_CODE_ADDR + RAM_XIP_LOCK_OFF + 1u))(core);
    }
#else
    (void)core;
#endif
}

void cb2_xip_release(uint32_t core)
{
#ifndef HOST_TEST
    if (XIP_LOCK_RAM->magic == CB2_MAGIC) {
        ((fn_xip_lock_t)(CB2_XIP_CODE_ADDR + RAM_XIP_UNLOCK_OFF + 1u))(core);
    }
#else
    (void)core;
#endif
}

void cb2_xip_call_ram3(void (*fn)(void *, int, const void *), void *a0, int a1, const void *a2)
{
#ifndef HOST_TEST
    if (XIP_LOCK_RAM->magic == CB2_MAGIC) {
        uint32_t sp;
        __asm volatile("mov %0, sp" : "=r"(sp));
        uint32_t core = (sp >= 0x00830000u) ? 1u : 0u;
#if CB2_XIP_WFE
        if (core == 0u && cb2_xip_wfe_ok()) core = 2u; /* bit 1: o N0 espera com WFE (ram_xip_lock.c) */
#endif
        ((fn_xip_call3_t)(CB2_XIP_CODE_ADDR + RAM_XIP_CALL3_OFF + 1u))(core, fn, a0, a1, a2);
        return;
    }
#endif
    fn(a0, a1, a2);
}

void cb2_checar_pausa_core1(void)
{
#ifndef HOST_TEST
    volatile cb2_sync_ram_t *sync = SYNC_RAM;
    if (sync->magic == CB2_MAGIC && sync->flash_pause_req) {
        fn_park_t park = (fn_park_t)(CB2_TRAMP_ADDR + RAM_TRAMP_PARK_OFF + 1u);
        park(sync);
    }
#endif
}

static void carregar_flash_para_ctrl(cb2_ctrl_t *c)
{
    cb2_flash_rec_t *rec = cb2_flash_buf_ptr();
    uint32_t best_seq = 0u;
    int best_idx = -1;

    for (int i = 0; i < (int)CB2_FLASH_REGS; i++) {
        uint32_t addr = CB2_FLASH_SETOR + (uint32_t)i * CB2_FLASH_REG_TAM;
        ler_flash_5f(rec, addr, sizeof(*rec));
        if (rec->magic != CB2_MAGIC || rec->marca_fim != 0xAA55u || rec->flash_seq == 0u) continue;
        uint16_t crc = cb2_crc16(rec, offsetof(cb2_flash_rec_t, crc16));
        if (crc != rec->crc16) continue;
        if (rec->flash_seq >= best_seq) {
            best_seq = rec->flash_seq;
            best_idx = i;
        }
    }

    if (best_idx >= 0) {
        uint32_t addr = CB2_FLASH_SETOR + (uint32_t)best_idx * CB2_FLASH_REG_TAM;
        ler_flash_5f(rec, addr, sizeof(*rec));
        c->global_flags = rec->global_flags;
        for (int s = 0; s < 3; s++) {
            cb2_copiar_preset(&c->banco[s], &rec->banco[s]);
            cb2_sanitizar_ordem(c->banco[s].ordem);
        }
        c->flash_seq = rec->flash_seq;
        c->flash_idx = (uint8_t)best_idx;
        c->flash_ok = 1u;
    } else {
        c->global_flags = 0u;
        for (int s = 0; s < 3; s++) cb2_preset_padrao(&c->banco[s], s);
        c->flash_seq = 0u;
        c->flash_idx = 0xFFu;
        c->flash_ok = 0u;
    }
}

int cb2_flash_salvar_banco(void)
{
    cb2_ctrl_t *c = (cb2_ctrl_t *)cb2_ctrl_ptr();
    cb2_flash_rec_t *rec = cb2_flash_buf_ptr();
    int prox_idx = (c->flash_ok && c->flash_idx < CB2_FLASH_REGS - 1u) ? (int)(c->flash_idx + 1u) : 0;
    int do_erase = (!c->flash_ok || prox_idx == 0) ? 1 : 0;
    uint32_t addr = CB2_FLASH_SETOR + (uint32_t)prox_idx * CB2_FLASH_REG_TAM;
    if (!do_erase) {
        ler_flash_5f(rec, addr, sizeof(*rec));
        const uint8_t *chk = (const uint8_t *)rec;
        for (size_t i = 0; i < sizeof(*rec); i++) {
            if (chk[i] != 0xFFu) {
                prox_idx = 0;
                do_erase = 1;
                addr = CB2_FLASH_SETOR;
                break;
            }
        }
    }

    uint8_t *raw = (uint8_t *)rec;
    for (size_t i = 0; i < sizeof(*rec); i++) raw[i] = 0u;

    rec->magic = CB2_MAGIC;
    rec->versao = CB2_VERSAO;
    uint32_t seq_esp = c->flash_seq + 1u;
    rec->flash_seq = seq_esp;
    rec->global_flags = c->global_flags;
    for (int s = 0; s < 3; s++) {
        cb2_copiar_preset(&rec->banco[s], &c->banco[s]);
        cb2_sanitizar_ordem(rec->banco[s].ordem);
    }
    uint16_t crc_esp = cb2_crc16(rec, offsetof(cb2_flash_rec_t, crc16));
    rec->crc16 = crc_esp;
    rec->marca_fim = 0xAA55u;
#ifdef HOST_TEST
    if (!host_flash_commit(CB2_FLASH_SETOR, addr, rec, sizeof(*rec), do_erase)) return 0;
#else
    instalar_trampolim_ram();
    fn_commit_t commit = (fn_commit_t)(CB2_TRAMP_ADDR + RAM_TRAMP_COMMIT_OFF + 1u);
    commit(SYNC_RAM, addr, (uint32_t)do_erase);
#endif

    /* Conferencia de leitura apos gravar usando o mesmo buffer em RAM */
    rec->magic = 0u;
    rec->crc16 = 0u;
    rec->flash_seq = 0u;
    rec->marca_fim = 0u;
    ler_flash_5f(rec, addr, sizeof(*rec));
    if (rec->magic != CB2_MAGIC || rec->crc16 != crc_esp || rec->flash_seq != seq_esp || rec->marca_fim != 0xAA55u) {
        c->cmd_status = 2u;
        return 0;
    }
    c->flash_seq = seq_esp;
    c->flash_idx = (uint8_t)prox_idx;
    c->flash_ok = 1u;
    c->cmd_status = 0u;
    return 1;
}

void cb2_ctrl_iniciar(void)
{
    volatile cb2_master_ctrl_t *mc = cb2_master_ctrl_ptr();
    if (mc->magic != CB2_MASTER_MAGIC) {
        mc->valor = 127u;
        mc->flags = 0u;
        mc->pad[0] = 0u; mc->pad[1] = 0u;
        mc->versao = CB2_VERSAO;
        mc->atual_q16 = 65536u;
#ifndef HOST_TEST
        __asm volatile("dmb" ::: "memory");
#endif
        mc->magic = CB2_MASTER_MAGIC;
    }

    instalar_trampolim_ram();

    cb2_ctrl_t *c = (cb2_ctrl_t *)cb2_ctrl_ptr();
    if (c->magic == CB2_MAGIC) return;

    uint8_t *raw = (uint8_t *)c;
    for (size_t i = 0; i < sizeof(*c); i++) raw[i] = 0u;

    carregar_flash_para_ctrl(c);

    uint8_t slot = ORIG_SLOT;
    if (slot > 2u) slot = 0u;
    cb2_copiar_preset(&c->live, &c->banco[slot]);
    c->ativo_slot_ant = slot;
    c->ativo_modo_ant = ORIG_MODO;
    c->orig_save_cnt = ORIG_SAVE_CNT;
    c->knobs_ant[10] = ORIG_APLICADO[10];
    c->knobs_ant[11] = ORIG_APLICADO[11];
    c->knobs_ant[12] = ORIG_APLICADO[12];
    c->corte = cb2_calcular_corte(&c->live);
    c->versao = CB2_VERSAO;
#ifndef HOST_TEST
    __asm volatile("dmb" ::: "memory");
#endif
    c->magic = CB2_MAGIC;
}

static uint8_t escalar_100(uint8_t cru)
{
    if (cru > 127u) cru = 127u;
    return (uint8_t)((cru * 100u + 63u) / 127u);
}

static void aplicar_knob_tone(cb2_preset_t *p, uint8_t cru)
{
    if (!(p->amp_flags & 1u)) {
        p->amp_tone_fab = (uint8_t)(cru >> 3);
        return;
    }
    uint8_t v = escalar_100(cru);
    switch (p->amp_knob_map) {
    case CB2_KNOB_TONE_BASS:   p->amp_bass = v; break;
    case CB2_KNOB_TONE_MID:    p->amp_mid = v; break;
    case CB2_KNOB_TONE_TREBLE: p->amp_treble = v; break;
    case CB2_KNOB_TONE_MASTER: p->amp_master = v; break;
    default: p->amp_treble = v; break;
    }
}

static void aplicar_knob_mod(cb2_preset_t *p, uint8_t cru)
{
    uint8_t v = escalar_100(cru);
    switch (p->mod_knob_map) {
    case CB2_KNOB_MOD_RATE:  p->mod_rate = v; break;
    case CB2_KNOB_MOD_DEPTH: p->mod_depth = v; break;
    case CB2_KNOB_MOD_MIX:   p->mod_mix = v; break;
    case CB2_KNOB_MOD_FB:    p->mod_fb = v; break;
    default: p->mod_rate = v; break;
    }
}

static void aplicar_knob_rev(cb2_preset_t *p, uint8_t cru)
{
    uint8_t v = escalar_100(cru);
    switch (p->rev_knob_map) {
    case CB2_KNOB_REV_MIX:   p->rev_mix = v; break;
    case CB2_KNOB_REV_DECAY: p->rev_decay = v; break;
    case CB2_KNOB_REV_TONE:  p->rev_tone = v; break;
    case CB2_KNOB_REV_MOD:   p->rev_mod = v; break;
    default: p->rev_mix = v; break;
    }
}

void cb2_sync_controls(void)
{
    cb2_ctrl_t *c = (cb2_ctrl_t *)cb2_ctrl_ptr();
    if (c->magic != CB2_MAGIC) cb2_ctrl_iniciar();

    /* Caminho rápido: 7 em cada 8 blocos (~47 Hz para knobs físicos) quando nada mudou */
    uint8_t modo = ORIG_MODO;
    uint8_t slot = ORIG_SLOT;
    if (c->cmd_op == CB2_CMD_IDLE && ORIG_SAVE_CNT == c->orig_save_cnt &&
        modo == c->ativo_modo_ant && slot == c->ativo_slot_ant &&
        (modo == 1u || c->knobs_init) && c->corte <= 5u && (c->seq & 7u) != 0u) {
        c->seq++;
        return;
    }

    /* 1. Processa comandos do Studio */
    if (c->cmd_op != CB2_CMD_IDLE) {
        uint8_t op = c->cmd_op;
        uint8_t arg = c->cmd_arg;
        c->cmd_op = CB2_CMD_IDLE;
        c->cmd_status = 1u;
        if (op == CB2_CMD_SALVAR_FLASH) {
            if (arg < 3u) cb2_copiar_preset(&c->banco[arg], &c->live);
            cb2_flash_salvar_banco();
        } else if (op == CB2_CMD_RECARREGAR) {
            carregar_flash_para_ctrl(c);
            c->cmd_status = 0u;
        } else if (op == CB2_CMD_COPIAR_PRESET) {
            if (arg < 3u) { cb2_copiar_preset(&c->live, &c->banco[arg]); c->knobs_init = 0u; c->live_dirty++; }
            c->cmd_status = 0u;
        } else {
            c->cmd_status = 2u;
        }
    }

    /* 2. Detecta salvamento fisico (segurar A, B ou C no pedal incrementa 0x80CBB4) */
    uint32_t save_cnt = ORIG_SAVE_CNT;
    if (save_cnt != c->orig_save_cnt) {
        c->orig_save_cnt = save_cnt;
        uint8_t target = ORIG_SLOT;
        if (target > 2u) target = 0u;
        /* Tenta achar exatamente qual slot mudou em 0x80CBB8 comparando amp/cab */
        for (uint8_t s = 0; s < 3u; s++) {
            uint8_t oa = ORIG_BANCO[s * 16u];
            uint8_t oc = ORIG_BANCO[s * 16u + 9u];
            if (oa != c->banco[s].amp_type || oc != c->banco[s].cab_slot) {
                target = s;
                break;
            }
        }
        cb2_copiar_preset(&c->banco[target], &c->live);
        cb2_flash_salvar_banco();
    }

    /* 3. Sincroniza transicao de modo/slot e EDIT (B+A no pedal) */
    if (modo == 0u && c->ativo_modo_ant == 1u && c->ativo_slot_ant < 3u) {
        /* Entrou em LIVE vindo de PRESET: se LIVE[0] bate com banco[slot], herda o preset estendido (modo EDIT) */
        uint8_t s = c->ativo_slot_ant;
        if (ORIG_LIVE[0] == ORIG_BANCO[s * 16u] && ORIG_LIVE[9] == ORIG_BANCO[s * 16u + 9u]) {
            cb2_copiar_preset(&c->live, &c->banco[s]);
            c->live_dirty++;
        }
        c->knobs_init = 0u;
    }
    c->ativo_modo_ant = modo;
    c->ativo_slot_ant = slot;

    /* 4. No modo LIVE, sincroniza seções dos footswitches e knobs fisicos com histerese */
    if (modo == 0u) {
        if (!c->knobs_init) {
            for (int k = 0; k < 10; k++) c->knobs_ant[k] = KNOB_CRU[k];
            c->knobs_ant[10] = ORIG_APLICADO[10];
            c->knobs_ant[11] = ORIG_APLICADO[11];
            c->knobs_ant[12] = ORIG_APLICADO[12];
            c->knobs_init = 1u;
        } else {
            cb2_preset_t *p = &c->live;
            /* Footswitches A(10), B(11), C(12) */
            if (ORIG_APLICADO[10] != c->knobs_ant[10]) {
                c->knobs_ant[10] = ORIG_APLICADO[10];
                if (ORIG_APLICADO[10]) p->ativos |= (uint8_t)((1u << CB2_BLK_IR) | (1u << CB2_BLK_REV));
                else                   p->ativos &= (uint8_t)~((1u << CB2_BLK_IR) | (1u << CB2_BLK_REV));
                c->live_dirty++;
            }
            if (ORIG_APLICADO[11] != c->knobs_ant[11]) {
                c->knobs_ant[11] = ORIG_APLICADO[11];
                if (ORIG_APLICADO[11]) p->ativos |= (uint8_t)((1u << CB2_BLK_MOD) | (1u << CB2_BLK_DLY));
                else                   p->ativos &= (uint8_t)~((1u << CB2_BLK_MOD) | (1u << CB2_BLK_DLY));
                c->live_dirty++;
            }
            if (ORIG_APLICADO[12] != c->knobs_ant[12]) {
                c->knobs_ant[12] = ORIG_APLICADO[12];
                if (ORIG_APLICADO[12]) p->ativos |= (uint8_t)(1u << CB2_BLK_AMP);
                else                   p->ativos &= (uint8_t)~(1u << CB2_BLK_AMP);
                c->live_dirty++;
            }

            /* Knobs fisicos com histerese (>= 2 ou extremos 0/127) */
            for (int k = 0; k < 10; k++) {
                uint8_t cru = KNOB_CRU[k];
                int diff = (int)cru - (int)c->knobs_ant[k];
                if (diff < 0) diff = -diff;
                if (diff < 2 && !(cru == 0u && c->knobs_ant[k] != 0u) && !(cru == 127u && c->knobs_ant[k] != 127u)) {
                    continue;
                }
                c->knobs_ant[k] = cru;
                c->live_dirty++;
                switch (k) {
                case 0:
                    if (ORIG_APLICADO[0] <= 8u) p->amp_type = ORIG_APLICADO[0];
                    break;
                case 1:
                    p->amp_gain = escalar_100(cru);
                    break;
                case 2:
                    aplicar_knob_tone(p, cru);
                    break;
                case 3:
                    aplicar_knob_rev(p, cru);
                    break;
                case 4:
                    p->dly_fb = escalar_100(cru);
                    break;
                case 5:
                    p->preset_vol = (cru < 9u) ? 0u : cru;
                    break;
                case 6:
                    if (p->dly_flags & 2u) {
                        p->dly_bpm = (uint16_t)(40u + ((uint32_t)cru * 200u + 63u) / 127u);
                    } else {
                        p->dly_time_ms = (uint16_t)(20u + ((uint32_t)cru * 491u + 63u) / 127u); /* 20..511 ms */
                    }
                    break;
                case 7:
                    p->dly_mix = escalar_100(cru);
                    break;
                case 8:
                    aplicar_knob_mod(p, cru);
                    break;
                case 9:
                    if (ORIG_APLICADO[9] <= 8u) p->cab_slot = ORIG_APLICADO[9];
                    break;
                }
            }
        }
    }

    const cb2_preset_t *ativo = cb2_preset_ativo();
    c->corte = cb2_calcular_corte(ativo);
    c->seq++;
}

const cb2_preset_t *cb2_preset_ativo(void)
{
    const cb2_ctrl_t *c = (const cb2_ctrl_t *)cb2_ctrl_ptr();
    if (ORIG_MODO == 1u) {
        uint8_t s = ORIG_SLOT;
        if (s < 3u) return &c->banco[s];
    }
    return &c->live;
}
