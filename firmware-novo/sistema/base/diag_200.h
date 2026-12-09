/* Diagnóstico de CPU do Cube Baby Plus 2.0 (08/12). Desligado na produção (CB2_DIAG = 0: nenhum byte muda).
 * Ligado só pela receita versoes/diag200-construir.js ("defines": ["CB2_DIAG=1"] no projeto.json). Contadores uint32_t em 0x835F50..0x835FFB (sobra do cb2_dsp_est_t; até 0x835FE7 antes de 09/12), lidos com 0x11/0x23.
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

/* 09/12 (Teste B, variações; só valem com CB2_DIAG = 1; na produção nenhum byte muda):
 *   CB2_DIAG_ATIVOS: 0 = blocos do preset; 1 = só DLY; 2 = só REV; 3 = só DLY + REV (os outros blocos desligados).
 *   CB2_DIAG_MONO:   1 = DLY e REV em mono (ignora o estéreo do preset).
 *   CB2_DIAG_TRECHOS: 1 = contadores de CICLOS por trecho dentro de DLY e REV (contador DWT CYCCNT de cada núcleo).
 *     Os 10 campos blk_ult[5] + blk_max[5] (+0x40..+0x67) viram 10 "slots" de ciclos da ÚLTIMA chamada:
 *       DLY: 0 antes do laço | 1 decimar + atraso + LFO | 2 leitura + filtros + saturação | 3 escrita + mistura
 *       REV: 4 antes do laço | 5 decimar + LFO + pré-atraso | 6 os 6 ecos (combs) | 7 all-pass + tom | 8 mistura | 9 livre
 *     Por isso exige CB2_DIAG_ATIVOS != 0 (os tempos por bloco em us deixam de ser gravados nessa versão). */
#ifndef CB2_DIAG_ATIVOS
#define CB2_DIAG_ATIVOS 0
#endif
#ifndef CB2_DIAG_MONO
#define CB2_DIAG_MONO 0
#endif
#ifndef CB2_DIAG_TRECHOS
#define CB2_DIAG_TRECHOS 0
#endif
#if CB2_DIAG_TRECHOS && !CB2_DIAG_ATIVOS
#error "CB2_DIAG_TRECHOS exige CB2_DIAG_ATIVOS != 0 (os slots dos trechos reaproveitam os tempos por bloco)"
#endif
#if CB2_DIAG_TRECHOS && !CB2_DIAG
#error "CB2_DIAG_TRECHOS só vale com CB2_DIAG = 1"
#endif

/* 09/12: 1 = Núcleo 0 espera o mutex dormindo (WFE) em vez de girar (ram_xip_lock.c; receita diag200_espera). */
#ifndef CB2_XIP_WFE
#define CB2_XIP_WFE 0
#endif
#ifndef CB2_XIP_SEV
#define CB2_XIP_SEV 1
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
    /* 09/12 (diag200_espera): */
    uint32_t espera_modo;  /* +0x98 espera do N0 no mutex: 0 = laço, 1 = WFE + SEV, 3 = WFE sem SEV, 2 = WFE não seguro agora (laço) */
    uint32_t n1_relogio;   /* +0x9C SysTick privado do N1: 0 = não tentou, 1 = ligado (confere na próxima chamada),
                                    2 = contando (tempos do N1 em µs exatos), 3 = ligado mas parado, 4 = já estava ligado (não mexi) */
    uint32_t n1_ref;       /* +0xA0 valor do SysTick do N1 logo depois de ligar (para a conferência) */
    uint32_t n13_ult_n1;   /* +0xA4 us da chamada inteira de no13 pelo relógio do N1 (exato se n1_relogio = 2) */
    uint32_t n13_max_n1;   /* +0xA8 */
    /* 09/12 (variações do Teste B): bits 0-7 = contador de ciclos do N0, bits 8-15 = do N1
     * (0 não tentou, 1 ligado/aguardando conferência, 2 contando, 3 ligado mas parado, 4 sem CYCCNT no chip);
     * bits 16-17 = CB2_DIAG_ATIVOS, bit 18 = CB2_DIAG_MONO, bit 19 = CB2_DIAG_TRECHOS */
    uint32_t modo_diag;    /* +0xAC */
} cb2_diag_t;              /* 44 x 4 = 176 B */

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
    /* No N1 o SysTick pode estar ligado pelo cb2_diag_n1_relogio() (LOAD 0xFFFFFF): aí só vale o xTickCount. */
    uint32_t sub = (v <= 999u && *(volatile uint32_t *)0xE000E014u == 999u) ? (999u - v) : 0u;
    return t1 * 1000u + sub;
}

/* Núcleo atual pela pilha (mesma regra de cb2_xip_call_ram3): pilha do N1 fica em 0x830000+. */
static inline int cb2_diag_no_n1(void)
{
    uint32_t sp;
    __asm volatile("mov %0, sp" : "=r"(sp));
    return sp >= 0x00830000u;
}

/* Relógio exato do N1 (09/12). O SysTick é privado de cada núcleo e o do N1 fica parado, então no N1 os tempos só
 * tinham resolução de 1 ms. Na 1ª chamada de no13: se o SysTick do N1 estiver desligado, liga com LOAD 0xFFFFFF,
 * referência externa (1 MHz, como o do N0) e SEM interrupção (TICKINT = 0: nenhuma exceção nova). Na 2ª chamada
 * confere se ele conta; só então os tempos do N1 passam a usá-lo. */
static inline void cb2_diag_n1_relogio(void)
{
    volatile cb2_diag_t *d = cb2_diag();
    volatile uint32_t *csr = (volatile uint32_t *)0xE000E010u;
    volatile uint32_t *rvr = (volatile uint32_t *)0xE000E014u;
    volatile uint32_t *cvr = (volatile uint32_t *)0xE000E018u;
    if (d->magic != CB2_DIAG_MAGIC) return;
    /* a RAM pode sobreviver a um reinício sem desligar, mas o SysTick volta desligado: refazer */
    if ((d->n1_relogio == 1u || d->n1_relogio == 2u) && !(*csr & 1u)) d->n1_relogio = 0u;
    if (d->n1_relogio == 0u) {
        if (*csr & 1u) { d->n1_relogio = 4u; return; }
        *rvr = 0x00FFFFFFu;
        *cvr = 0u;
        *csr = 1u;
        __asm volatile("dsb\n\tisb" ::: "memory");
        d->n1_ref = *cvr;
        d->n1_relogio = 1u;
    } else if (d->n1_relogio == 1u) {
        d->n1_relogio = (*cvr != d->n1_ref) ? 2u : 3u;
    }
}

static inline int cb2_diag_n1_exato(void)
{
    return cb2_diag()->n1_relogio == 2u && cb2_diag_no_n1();
}

/* Marca de tempo e intervalo em µs: no N1 com relógio conferido usa o SysTick dele (24 bits, volta a cada 16,7 s);
 * nos outros casos, cb2_diag_us(). Usar sempre o par marca/desde no mesmo núcleo. */
static inline uint32_t cb2_diag_marca(void)
{
    if (cb2_diag_n1_exato()) return (~*(volatile uint32_t *)0xE000E018u) & 0x00FFFFFFu;
    return cb2_diag_us();
}

static inline uint32_t cb2_diag_desde(uint32_t m)
{
    if (cb2_diag_n1_exato()) return (((~*(volatile uint32_t *)0xE000E018u) & 0x00FFFFFFu) - m) & 0x00FFFFFFu;
    return cb2_diag_us() - m;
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
    d->modo_diag = ((uint32_t)CB2_DIAG_ATIVOS << 16) | ((uint32_t)(CB2_DIAG_MONO ? 1u : 0u) << 18) |
                   ((uint32_t)(CB2_DIAG_TRECHOS ? 1u : 0u) << 19);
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

#if CB2_DIAG_TRECHOS
/* Contador de ciclos do núcleo atual (DWT CYCCNT, 0xE0001004). O DWT é privado de cada núcleo: cada um liga o seu na
 * primeira chamada do seu nó (no17 / no13). Só LIGA o contador (DEMCR.TRCENA + DWT_CTRL.CYCCNTENA); se o chip não tiver
 * CYCCNT (DWT_CTRL.NOCYCCNT) não escreve nada além do TRCENA e marca 4. Os estados ficam em bytes separados de
 * modo_diag (byte 0 = N0, byte 1 = N1), sem leitura-modificação-escrita entre os núcleos. */
static inline void cb2_diag_ciclos_iniciar(void)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic != CB2_DIAG_MAGIC) return;
    volatile uint8_t *est = (volatile uint8_t *)&d->modo_diag + (cb2_diag_no_n1() ? 1u : 0u);
    volatile uint32_t *demcr = (volatile uint32_t *)0xE000EDFCu;
    volatile uint32_t *ctrl = (volatile uint32_t *)0xE0001000u;
    volatile uint32_t *cyc = (volatile uint32_t *)0xE0001004u;
    uint8_t st = *est;
    /* a RAM pode sobreviver a um reinício sem desligar, mas o DWT volta desligado: refazer */
    if ((st == 1u || st == 2u) && !(*ctrl & 1u)) st = 0u;
    if (st != 0u) return;
    *demcr |= 0x01000000u;                 /* TRCENA */
    __asm volatile("dsb\n\tisb" ::: "memory");
    if (*ctrl & 0x02000000u) { *est = 4u; return; }   /* NOCYCCNT: sem contador de ciclos */
    *cyc = 0u;
    *ctrl |= 1u;                           /* CYCCNTENA */
    __asm volatile("dsb\n\tisb" ::: "memory");
    uint32_t a = *cyc;
    __asm volatile("nop\n\tnop\n\tnop\n\tnop" ::: "memory");
    uint32_t b = *cyc;
    *est = (a != b) ? 2u : 3u;
}

static inline uint32_t cb2_diag_ciclos(void)
{
    return *(volatile uint32_t *)0xE0001004u;
}

/* Grava n slots a partir de `base` nos 10 campos blk_ult/blk_max (+0x40..+0x67). */
static inline void cb2_diag_trechos_gravar(unsigned base, const uint32_t *acc, unsigned n)
{
    volatile cb2_diag_t *d = cb2_diag();
    if (d->magic != CB2_DIAG_MAGIC) return;
    volatile uint32_t *slots = (volatile uint32_t *)(CB2_DIAG_ADDR + 0x40u);
    for (unsigned i = 0; i < n && base + i < 10u; i++) slots[base + i] = acc[i];
}
#endif /* CB2_DIAG_TRECHOS */
#endif /* CB2_DIAG */

/* Marcas de trecho dentro de DLY e REV: vazias (nenhum byte) fora da versão de diagnóstico com CB2_DIAG_TRECHOS = 1. */
#if CB2_DIAG && CB2_DIAG_TRECHOS
#define CB2_TR_DECL(n)      uint32_t tr_acc[n]; uint32_t tr_t; \
                            for (unsigned tr_i = 0; tr_i < (n); tr_i++) tr_acc[tr_i] = 0u; \
                            tr_t = cb2_diag_ciclos()
#define CB2_TR_MARCA(i)     do { uint32_t tr_n = cb2_diag_ciclos(); tr_acc[i] += tr_n - tr_t; tr_t = tr_n; } while (0)
#define CB2_TR_GRAVAR(b, n) cb2_diag_trechos_gravar((b), tr_acc, (n))
#define CB2_TR_CICLOS_INI() cb2_diag_ciclos_iniciar()
#else
#define CB2_TR_DECL(n)
#define CB2_TR_MARCA(i)     do { } while (0)
#define CB2_TR_GRAVAR(b, n) do { } while (0)
#define CB2_TR_CICLOS_INI() do { } while (0)
#endif

#endif
