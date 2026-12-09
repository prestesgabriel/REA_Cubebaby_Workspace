/* Diagnóstico de CPU do Cube Baby Plus 2.0 (08/12). Desligado na produção (CB2_DIAG = 0: nenhum byte muda).
 * Ligado só pela receita versoes/diag200-construir.js ("defines": ["CB2_DIAG=1"] no projeto.json). Contadores uint32_t em 0x835F50..0x835FE7 (sobra do cb2_dsp_est_t), lidos com 0x11/0x23.
 * Fusível: 1ª chamada de no17 ou no13 acima de CB2_DIAG_LIMITE_US -> até religar, os 3 ganchos chamam só o
 * código de fábrica (som original). A saída só é medida (o dac_write pode esperar o DMA). */
#ifndef DIAG_200_H
#define DIAG_200_H

#include <stdint.h>

#ifndef CB2_DIAG
#define CB2_DIAG 0
#endif

#ifndef CB2_AMP_RAM
#define CB2_AMP_RAM 1
#endif

#if CB2_DIAG
#define CB2_DIAG_ADDR         0x00835F50u
#define CB2_DIAG_MAGIC        0x30324744u  /* "DG20" LE */
#define CB2_DIAG_FUS          0x31535546u  /* "FUS1" LE */
#define CB2_DIAG_LIMITE_US    2600u
#define CB2_DIAG_ESTOUROS_MAX 1u

typedef struct {
    uint32_t magic;        /* +0x00 "DG20" */
    uint32_t fus;          /* +0x04 "FUS1" = disparou */
    uint32_t fus_motivo;   /* +0x08 1 = no17, 2 = no13 */
    uint32_t fus_valor;    /* +0x0C us da chamada que disparou */
    uint32_t n17_cham;     /* +0x10 chamadas do caminho novo no nó 0x17 */
    uint32_t n13_cham;     /* +0x14 idem nó 0x13 */
    uint32_t sai_cham;     /* +0x18 idem saída estéreo */
    uint32_t n17_ult;      /* +0x1C us */
    uint32_t n17_max;      /* +0x20 */
    uint32_t n13_ult;      /* +0x24 */
    uint32_t n13_max;      /* +0x28 */
    uint32_t sai_ult;      /* +0x2C */
    uint32_t sai_max;      /* +0x30 */
    uint32_t int17_ult;    /* +0x34 us entre chamadas do nó 0x17 (normal ~2.667) */
    uint32_t int17_max;    /* +0x38 */
    uint32_t t17_ant;      /* +0x3C */
    uint32_t blk_ult[5];   /* +0x40 us por bloco: AMP, IR, MOD, DLY, REV */
    uint32_t blk_max[5];   /* +0x54 */
    uint32_t estouros;     /* +0x68 chamadas > CB2_DIAG_LIMITE_US */
    uint32_t n17_ch1;      /* +0x6C duração da 1ª chamada de no17 */
    uint32_t n13_ch1;      /* +0x70 duração da 1ª chamada de no13 */
    uint32_t n17_sync_ult; /* +0x74 tempo de cb2_sync_controls() */
    uint32_t n17_sync_max; /* +0x78 */
    uint32_t n17_conv_ult; /* +0x7C soma dos loops int32<->float de no17 */
    uint32_t n17_conv_max; /* +0x80 */
    uint32_t n13_conv_ult; /* +0x84 soma int32->float + saida_finalizar + float->int32 de no13 */
    uint32_t n13_conv_max; /* +0x88 */
    uint32_t n13_fatia_ult;/* +0x8C tempo total de cb2_cadeia_rodar_fatia em no13 */
    uint32_t n13_fatia_max;/* +0x90 */
    uint32_t amp_ram;      /* +0x94 1 se Amp rodando da RAM (0x8328F0), 0 se flash */
} cb2_diag_t;              /* 38 x 4 = 152 B */

_Static_assert(sizeof(cb2_diag_t) <= 0xB0u, "cb2_diag_t deve caber em 0x835F50..0x835FFF");

static inline volatile cb2_diag_t *cb2_diag(void) { return (volatile cb2_diag_t *)CB2_DIAG_ADDR; }

/* Mesmo relógio de tempo_us() (ganchos_200.c): xTickCount (0x801528) em ms + SysTick a 1 MHz (LOAD 999). */
static inline uint32_t cb2_diag_us(void)
{
    uint32_t t1, v, t2;
    do {
        t1 = *(volatile uint32_t *)0x00801528u;
        v = *(volatile uint32_t *)0xE000E018u;
        t2 = *(volatile uint32_t *)0x00801528u;
    } while (t1 != t2);
    uint32_t sub = (v <= 999u) ? (999u - v) : 0u;
    return t1 * 1000u + sub;
}

static inline void cb2_diag_iniciar(void)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic == CB2_DIAG_MAGIC) return;
    volatile uint32_t *w = (volatile uint32_t *)CB2_DIAG_ADDR;
    for (unsigned i = 0; i < sizeof(cb2_diag_t) / 4u; i++) w[i] = 0u;
#if CB2_AMP_RAM
    d->amp_ram = 1u;
#else
    d->amp_ram = 0u;
#endif
    __asm volatile("dmb" ::: "memory");
    d->magic = CB2_DIAG_MAGIC;
}

static inline int cb2_diag_fundido(void)
{
    volatile cb2_diag_t *d = cb2_diag();
    return d->magic == CB2_DIAG_MAGIC && d->fus == CB2_DIAG_FUS;
}

/* Registra uma chamada (ult/max) e dispara o fusível na 1ª chamada acima do limite. */
static inline void cb2_diag_chamada(volatile uint32_t *cham, volatile uint32_t *ult, volatile uint32_t *max,
                                    uint32_t us, uint32_t motivo)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic != CB2_DIAG_MAGIC) return;
    if (*cham == 0u) {
        if (motivo == 1u) d->n17_ch1 = us;
        else if (motivo == 2u) d->n13_ch1 = us;
    }
    (*cham)++;
    *ult = us;
    if (us > *max) *max = us;
    if (motivo != 0u && *cham > 1u && us > CB2_DIAG_LIMITE_US) {
        d->estouros++;
        if (d->estouros >= CB2_DIAG_ESTOUROS_MAX && d->fus != CB2_DIAG_FUS) {
            d->fus_motivo = motivo;
            d->fus_valor = us;
            __asm volatile("dmb" ::: "memory");
            d->fus = CB2_DIAG_FUS;
        }
    }
}

static inline void cb2_diag_par(volatile uint32_t *ult, volatile uint32_t *max, uint32_t us)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic != CB2_DIAG_MAGIC) return;
    *ult = us;
    if (us > *max) *max = us;
}

static inline void cb2_diag_bloco(unsigned blk, uint32_t us)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic != CB2_DIAG_MAGIC || blk >= 5u) return;
    d->blk_ult[blk] = us;
    if (us > d->blk_max[blk]) d->blk_max[blk] = us;
}
#endif

#endif
