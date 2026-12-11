/* Contrato de dados, protocolo SysEx em RAM (0x80BE00..0x80BF3F), layout de preset (64 B)
 * e persistencia em flash (0x5F000) do Cube Baby Plus 2.0 (base 100% DSP original). */
#ifndef CB2_PROTO_H
#define CB2_PROTO_H

#include <stdint.h>
#include <stddef.h>

#define CB2_MAGIC           0x32504243u  /* "CBP2" LE */
#define CB2_VERSAO          0x00020000u  /* 2.0.0 */
#define CB2_CTRL_ADDR       0x0080BE00u
#define CB2_DSP_RBUF_ADDR   0x008358A8u  /* int32_t r_buf[2][128] = 1024 B (ate 0x835CA7) */
#define CB2_DSP_EST_ADDR    0x00835CA8u  /* 856 B ate 0x836000 */
#define CB2_TRAMP_ADDR      0x0080BC80u  /* 112 B stub + 16 B sync ate 0x80BCFF */
#define CB2_FLASH_BUF_ADDR  0x0080BD00u  /* 256 B buffer temporario de registro em flash (0x80BD00..0x80BDFF) */

#define CB2_FLASH_SETOR     0x0005F000u
#define CB2_FLASH_REGS      16u
#define CB2_FLASH_REG_TAM   256u         /* 16 * 256 = 4096 B */

#define CB2_METER_ADDR      0x0080BF30u  /* 8 B telemetria ao vivo (0x80BF30..0x80BF37) */
#define CB2_MASTER_ADDR     0x0080BF40u  /* MV01 compatível com masterRamReadRequest */
#define CB2_MASTER_MAGIC    0x4D563031u

typedef struct {
    uint8_t  in_peak;      /* +0: pico entrada IN 0..255 (255 = 0 dBFS, >=250 = clip) */
    uint8_t  out_l_peak;   /* +1: pico saida L 0..255 */
    uint8_t  out_r_peak;   /* +2: pico saida R 0..255 */
    uint8_t  corte;        /* +3: corte minimax ativo (0..5) */
    uint16_t cpu_n0_us;    /* +4: microssegundos/bloco 128 no Nucleo 0 */
    uint16_t cpu_n1_us;    /* +6: microssegundos/bloco 128 no Nucleo 1 */
} cb2_meter_t;

_Static_assert(sizeof(cb2_meter_t) == 8u, "cb2_meter_t deve ter 8 bytes");
_Static_assert(CB2_METER_ADDR + sizeof(cb2_meter_t) <= CB2_MASTER_ADDR, "cb2_meter_t deve terminar antes de 0x80BF40");

enum {
    CB2_BLK_AMP = 0,
    CB2_BLK_IR  = 1,
    CB2_BLK_MOD = 2,
    CB2_BLK_DLY = 3,
    CB2_BLK_REV = 4,
    CB2_BLK_N   = 5
};

enum {
    CB2_MOD_FLANGER = 0,
    CB2_MOD_TREMOLO = 1,
    CB2_MOD_PHASER  = 2,
    CB2_MOD_AUTOWAH = 3,
    CB2_MOD_SWEEP   = 4,
    CB2_MOD_CHORUS  = 5,
    CB2_MOD_DIMENSION = 6,   /* estilo Dimension C/D: 4 modos fixos (botoes 1..4), saida sempre cruzada L/R */
    CB2_MOD_N       = 7
};

enum {
    CB2_LFO_SENO = 0,
    CB2_LFO_TRI  = 1,
    CB2_LFO_SERRA = 2
};

enum {
    CB2_DLY_DIGITAL = 0,
    CB2_DLY_ANALOG  = 1,
    CB2_DLY_TAPE    = 2,
    CB2_DLY_N       = 3
};

enum {
    CB2_FIG_1_4   = 0,  /* seminima (1.0x) */
    CB2_FIG_1_8D  = 1,  /* colcheia pontuada (0.75x) */
    CB2_FIG_1_8   = 2,  /* colcheia (0.5x) */
    CB2_FIG_1_8T  = 3,  /* tercina de colcheia (1/3x) */
    CB2_FIG_1_16  = 4,  /* semicolcheia (0.25x) */
    CB2_FIG_N     = 5
};

enum {
    CB2_REV_ROOM   = 0,
    CB2_REV_HALL   = 1,
    CB2_REV_PLATE  = 2,
    CB2_REV_SPRING = 3,
    CB2_REV_CLOUD  = 4,
    CB2_REV_N      = 5
};

enum { CB2_KNOB_TONE_BASS = 0, CB2_KNOB_TONE_MID = 1, CB2_KNOB_TONE_TREBLE = 2, CB2_KNOB_TONE_MASTER = 3 };
enum { CB2_KNOB_MOD_RATE = 0, CB2_KNOB_MOD_DEPTH = 1, CB2_KNOB_MOD_MIX = 2, CB2_KNOB_MOD_FB = 3 };
enum { CB2_KNOB_REV_MIX = 0, CB2_KNOB_REV_DECAY = 1, CB2_KNOB_REV_TONE = 2, CB2_KNOB_REV_MOD = 3 };

enum {
    CB2_CMD_IDLE         = 0,
    CB2_CMD_SALVAR_FLASH = 1,
    CB2_CMD_RECARREGAR   = 2,
    CB2_CMD_COPIAR_PRESET = 3
};

/* Preset estendido de 64 bytes exatos. */
typedef struct {
    /* 0..7 */
    uint8_t  ordem[5];     /* permutacao de {0..4}: padrao {0,1,2,3,4} = AMP->IR->MOD->DLY->REV */
    uint8_t  ativos;       /* bit0=AMP, bit1=IR, bit2=MOD, bit3=DLY, bit4=REV */
    uint8_t  amp_type;     /* 0..8 */
    uint8_t  amp_gain;     /* 0..100 */
    /* 8..15 */
    uint8_t  amp_bass;     /* 0..100 (50 = 0 dB) */
    uint8_t  amp_mid;      /* 0..100 (50 = 0 dB) */
    uint8_t  amp_treble;   /* 0..100 (50 = 0 dB) */
    uint8_t  amp_master;   /* 0..100 (50 = 0 dB, -24..+12 dB) */
    uint8_t  amp_flags;    /* bit0: 1=EQ3 ativo, 0=Tone de fabrica */
    uint8_t  amp_tone_fab; /* 0..15 */
    uint8_t  amp_knob_map; /* 0=Bass, 1=Mid, 2=Treble, 3=Master */
    uint8_t  cab_slot;     /* 0=off, 1..8=IR slot */
    /* 16..27 */
    uint8_t  mod_tipo;     /* 0..6 (6 = Dimension) */
    uint8_t  mod_flags;    /* bit0=Estereo, bits1..2=LFO(0..2), bits4..5=Phaser stages-1(0..2) ou Dimension modo-1(0..3) */
    uint8_t  mod_rate;     /* 0..100 */
    uint8_t  mod_depth;    /* 0..100 */
    uint8_t  mod_mix;      /* 0..100 */
    uint8_t  mod_fb;       /* 0..100 */
    uint8_t  mod_fmin;     /* 0..100 */
    uint8_t  mod_fmax;     /* 0..100 */
    uint8_t  mod_knob_map; /* 0=Rate, 1=Depth, 2=Mix, 3=Feedback */
    uint8_t  rev_knob_map; /* 0=Mix, 1=Decay, 2=Tone, 3=Mod */
    uint8_t  preset_vol;   /* 0..127 */
    uint8_t  mod_lfo_forma; /* 0..100: 0=Seno, 50=Triangulo, 100=Serra (morph continuo) */
    /* 28..39 */
    uint16_t dly_time_ms;  /* 20..511 ms (até 09/12: 682; linha encurtada em 10/12) */
    uint16_t dly_bpm;      /* 40..240 BPM */
    uint8_t  dly_tipo;     /* 0=Digital, 1=Analog, 2=Tape */
    uint8_t  dly_flags;    /* bit0=Estereo(Ping-Pong), bit1=Modo BPM ativo */
    uint8_t  dly_figura;   /* 0..4 */
    uint8_t  dly_fb;       /* 0..100 */
    uint8_t  dly_mix;      /* 0..100 */
    uint8_t  dly_mod_rate; /* 0..100 (0.2..6.0 Hz) */
    uint8_t  dly_mod_depth;/* 0..100 (0..3.5 ms) */
    uint8_t  res1;
    /* 40..47 */
    uint8_t  rev_tipo;     /* 0..4 (Room, Hall, Plate, Spring, Cloud) */
    uint8_t  rev_flags;    /* bit0=Estereo */
    uint8_t  rev_decay;    /* 0..100 */
    uint8_t  rev_mix;      /* 0..100 */
    uint8_t  rev_tone;     /* 0..100 */
    uint8_t  rev_mod;      /* 0..100 */
    uint8_t  res2[2];
    /* 48..63 */
    char     nome[16];
} cb2_preset_t;

_Static_assert(sizeof(cb2_preset_t) == 64u, "cb2_preset_t deve ter 64 bytes");
_Static_assert(offsetof(cb2_preset_t, dly_time_ms) == 28u, "alinhamento u16 dly_time_ms");
_Static_assert(offsetof(cb2_preset_t, nome) == 48u, "offset nome");

/* Estrutura de controle em RAM 0x80BE00 (304 bytes <= 320 bytes antes de 0x80BF40). */
typedef struct {
    uint32_t magic;            /* +0x000: CB2_MAGIC */
    uint32_t versao;           /* +0x004: CB2_VERSAO */
    uint8_t  global_flags;     /* +0x008: bit0=Saida Mono geral */
    uint8_t  corte;            /* +0x009: corte minimax ativo (0..5) */
    uint8_t  cmd_op;           /* +0x00A */
    uint8_t  cmd_arg;          /* +0x00B */
    uint8_t  cmd_status;       /* +0x00C: 0=ok, 1=busy, 2=err */
    uint8_t  flash_ok;         /* +0x00D */
    uint8_t  flash_idx;        /* +0x00E: 0..15 */
    uint8_t  live_dirty;       /* +0x00F */
    uint32_t seq;              /* +0x010 */
    uint16_t cpu_n0_us;        /* +0x014 */
    uint16_t cpu_n1_us;        /* +0x016 */
    uint32_t orig_save_cnt;    /* +0x018 */
    uint32_t flash_seq;        /* +0x01C */
    cb2_preset_t live;         /* +0x020..+0x05F */
    cb2_preset_t banco[3];     /* +0x060..+0x11F */
    uint8_t  knobs_ant[13];    /* +0x120..+0x12C (10 knobs + 3 footswitches) */
    uint8_t  knobs_init;       /* +0x12D */
    uint8_t  ativo_slot_ant;   /* +0x12E */
    uint8_t  ativo_modo_ant;   /* +0x12F */
} cb2_ctrl_t;

_Static_assert(sizeof(cb2_ctrl_t) == 304u, "cb2_ctrl_t deve ter 304 bytes");
_Static_assert(CB2_CTRL_ADDR + sizeof(cb2_ctrl_t) <= CB2_MASTER_ADDR, "cb2_ctrl_t deve terminar antes de 0x80BF40");

/* Registro de 256 bytes no setor 0x5F000 (16 registros por ciclo de apagamento). */
typedef struct {
    uint32_t magic;            /* +0x00: CB2_MAGIC */
    uint32_t versao;           /* +0x04: CB2_VERSAO */
    uint32_t flash_seq;        /* +0x08: contador monotônico >= 1 */
    uint8_t  global_flags;     /* +0x0C */
    uint8_t  res[3];           /* +0x0D..+0x0F */
    cb2_preset_t banco[3];     /* +0x10..+0xCF (192 B) */
    uint8_t  pad[44];          /* +0xD0..+0xFB */
    uint16_t crc16;            /* +0xFC..+0xFD: CRC-16/CCITT-FALSE de 0x00..0xFB */
    uint16_t marca_fim;        /* +0xFE..+0xFF: 0xAA55 */
} cb2_flash_rec_t;

_Static_assert(sizeof(cb2_flash_rec_t) == 256u, "cb2_flash_rec_t deve ter 256 bytes");

/* Compatibilidade MV01 (0x80BF40..0x80BF57). */
typedef struct {
    uint32_t magic;
    uint8_t  valor;
    uint8_t  flags;
    uint8_t  pad[2];
    uint32_t versao;
    uint32_t atual_q16;
} cb2_master_ctrl_t;

typedef struct {
    uint32_t magic_dsp;
    float    g_cur;
} cb2_master_dsp_t;

/* Area de trampolim em RAM (0x80BC80..0x80BCFF): stub em 0x80BC80..0x80BCEF + flags nos ultimos 16 bytes. */
typedef struct {
    volatile uint32_t flash_pause_req;
    volatile uint32_t flash_pause_ack;
    uint32_t magic;
    uint32_t res;
} cb2_sync_ram_t;

#define CB2_SYNC_RAM_ADDR 0x0080BCF0u
_Static_assert(CB2_SYNC_RAM_ADDR + sizeof(cb2_sync_ram_t) == CB2_FLASH_BUF_ADDR, "sync deve anteceder flash_buf");

/* Mutex Peterson em RAM para serializar acesso dos 2 nucleos a flash XIP 0xC50000 (0x80BF50..0x80BFFF). */
#define CB2_XIP_CODE_ADDR  0x0080BF50u
#define CB2_XIP_STATE_ADDR 0x0080BFF0u

typedef struct {
    volatile uint32_t flag[2];
    volatile uint32_t turn;
    volatile uint32_t magic;
} cb2_xip_lock_t;

_Static_assert(CB2_XIP_STATE_ADDR + sizeof(cb2_xip_lock_t) <= 0x0080C000u, "cb2_xip_lock_t deve caber ate 0x80BFFF");

static inline void cb2_copiar_preset(cb2_preset_t *d, const cb2_preset_t *s)
{
    uint8_t *dp = (uint8_t *)d;
    const uint8_t *sp = (const uint8_t *)s;
    for (size_t i = 0; i < sizeof(cb2_preset_t); i++) dp[i] = sp[i];
}

static inline uint16_t cb2_crc16(const void *dados, size_t n)
{
    const uint8_t *b = (const uint8_t *)dados;
    uint16_t c = 0xFFFFu;
    for (size_t i = 0; i < n; i++) {
        c ^= (uint16_t)((uint16_t)b[i] << 8);
        for (int j = 0; j < 8; j++) {
            c = (c & 0x8000u) ? (uint16_t)((c << 1) ^ 0x1021u) : (uint16_t)(c << 1);
        }
    }
    return c;
}

static inline void cb2_preset_padrao(cb2_preset_t *p, int slot)
{
    static const uint8_t AMP_PAD[3] = { 7u, 4u, 1u };
    static const uint8_t CAB_PAD[3] = { 4u, 5u, 2u };
    static const uint8_t VOL_PAD[3] = { 0x41u, 0x46u, 0x6Fu };
    int s = (slot >= 0 && slot < 3) ? slot : 0;
    uint8_t *raw = (uint8_t *)p;
    for (size_t i = 0; i < sizeof(*p); i++) raw[i] = 0u;

    for (uint8_t i = 0; i < CB2_BLK_N; i++) p->ordem[i] = i; /* AMP -> IR -> MOD -> DLY -> REV */
    p->ativos = 0x1Fu;                                       /* todos ativos */
    p->amp_type = AMP_PAD[s];
    p->amp_gain = (s == 1) ? 30u : 75u;
    p->amp_bass = 50u;
    p->amp_mid = 50u;
    p->amp_treble = 50u;
    p->amp_master = 50u;
    p->amp_flags = 1u;                                       /* EQ3 ativo */
    p->amp_tone_fab = 7u;
    p->amp_knob_map = CB2_KNOB_TONE_TREBLE;
    p->cab_slot = CAB_PAD[s];

    p->mod_tipo = CB2_MOD_CHORUS;
    p->mod_flags = 1u;                                       /* Estereo ON, LFO seno */
    p->mod_rate = 35u;
    p->mod_depth = 50u;
    p->mod_mix = 60u;
    p->mod_fb = 15u;
    p->mod_fmin = 25u;
    p->mod_fmax = 75u;
    p->mod_knob_map = CB2_KNOB_MOD_RATE;
    p->rev_knob_map = CB2_KNOB_REV_MIX;
    p->preset_vol = VOL_PAD[s];
    p->mod_lfo_forma = 0u;

    p->dly_time_ms = 320u;
    p->dly_bpm = 120u;
    p->dly_tipo = CB2_DLY_DIGITAL;
    p->dly_flags = 1u;                                       /* Estereo Ping-Pong ON */
    p->dly_figura = CB2_FIG_1_8D;
    p->dly_fb = 40u;
    p->dly_mix = 25u;
    p->dly_mod_rate = 30u;
    p->dly_mod_depth = 0u;

    p->rev_tipo = CB2_REV_PLATE;
    p->rev_flags = 1u;                                       /* Estereo ON */
    p->rev_decay = 55u;
    p->rev_mix = 30u;
    p->rev_tone = 65u;
    p->rev_mod = 35u;

    p->nome[0] = 'P'; p->nome[1] = 'r'; p->nome[2] = 'e'; p->nome[3] = 's';
    p->nome[4] = 'e'; p->nome[5] = 't'; p->nome[6] = ' ';
    p->nome[7] = (char)('A' + s);
}

/* Converte o preset em amostras a 24 kHz respeitando modo livre/BPM+figura e teto em ms inteiros (12264 = 511 ms
 * Mono, 6120 = 255 ms Ping-Pong: a linha do Delay tem 12.288 amostras desde 10/12, ver delay_orig.h). */
static inline uint16_t cb2_delay_amostras(const cb2_preset_t *p)
{
    uint32_t ms = p->dly_time_ms;
    if (p->dly_flags & 2u) {
        uint32_t bpm = p->dly_bpm;
        if (bpm < 40u) bpm = 40u;
        if (bpm > 240u) bpm = 240u;
        static const uint16_t NUM[CB2_FIG_N] = { 60000u, 45000u, 30000u, 20000u, 15000u };
        uint8_t fig = (p->dly_figura < CB2_FIG_N) ? p->dly_figura : 0u;
        ms = (uint32_t)((NUM[fig] + (bpm >> 1)) / bpm);
    }
    uint32_t max_samp = (p->dly_flags & 1u) ? 6120u : 12264u;
    uint32_t samp = ms * 24u;
    if (samp < 24u) samp = 24u;
    if (samp > max_samp) samp = max_samp;
    return (uint16_t)samp;
}

/* Valida e corrige a permutacao em ordem[5] caso venha corrompida pela RAM/SysEx. */
static inline void cb2_sanitizar_ordem(uint8_t ordem[5])
{
    uint8_t visto = 0u;
    int ok = 1;
    for (int i = 0; i < CB2_BLK_N; i++) {
        uint8_t b = ordem[i];
        if (b >= CB2_BLK_N || (visto & (uint8_t)(1u << b))) { ok = 0; break; }
        visto |= (uint8_t)(1u << b);
    }
    if (!ok) {
        for (uint8_t i = 0; i < CB2_BLK_N; i++) ordem[i] = i;
    }
}

/* Divisao automatica minimax entre Nucleo 0 (no17) e Nucleo 1 (no13), separando sempre AMP de IR. */
static inline uint8_t cb2_calcular_corte(const cb2_preset_t *p)
{
    static const uint8_t PESO[CB2_BLK_N] = { 57u, 42u, 10u, 14u, 18u };
    uint8_t ord[5];
    for (int i = 0; i < 5; i++) ord[i] = p->ordem[i];
    cb2_sanitizar_ordem(ord);

    int pos_amp = -1, pos_ir = -1;
    uint16_t w[5];
    for (int i = 0; i < 5; i++) {
        uint8_t b = ord[i];
        if (b == CB2_BLK_AMP) pos_amp = i;
        if (b == CB2_BLK_IR)  pos_ir  = i;
        w[i] = (p->ativos & (uint8_t)(1u << b)) ? PESO[b] : 0u;
    }

    int lo = 1, hi = 4;
    if (pos_amp >= 0 && pos_ir >= 0) {
        if (pos_amp < pos_ir) { lo = pos_amp + 1; hi = pos_ir; }
        else                  { lo = pos_ir  + 1; hi = pos_amp; }
    }

    uint16_t melhor_pico = 0xFFFFu;
    uint8_t melhor_c = (uint8_t)lo;
    for (int c = lo; c <= hi; c++) {
        uint16_t s0 = 0u, s1 = 0u;
        for (int i = 0; i < 5; i++) {
            if (i < c) s0 = (uint16_t)(s0 + w[i]);
            else       s1 = (uint16_t)(s1 + w[i]);
        }
        uint16_t pico = (s0 > s1) ? s0 : s1;
        if (pico < melhor_pico) {
            melhor_pico = pico;
            melhor_c = (uint8_t)c;
        }
    }
    return melhor_c;
}

#endif
