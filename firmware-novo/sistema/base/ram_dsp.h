/* Delay e Reverb rodando da RAM (10/12/2026), igual ao firmware de fábrica, que roda o DSP da RAM2.
 *
 * Por quê: no XIP (flash 0xC50000) só um núcleo executa por vez (mutex ram_xip_lock.c) e o DLY/REV medido no pedal
 * levou 45/87 ms por bloco (17-plus-200-cpu-xip.md). Aqui o código do DLY/REV vira um blob copiado da flash para a
 * RAM1 e chamado por cb2_xip_call_ram3, que solta o mutex enquanto ele roda: o outro núcleo segue na flash.
 *
 * Onde: a linha do Delay do original tem 16.384 int16 (0x80F28A..0x81728A). O Plus 2.0 usa só 12.288
 * (0x80F28A..0x81528A, ~512 ms mono / ~256 ms por lado no Ping-Pong) e o resto vira:
 *   0x81528C..0x81727F  código do blob (ram_dsp.c + delay_orig.c + reverb_orig.c + math_cb2.c), <= 8.180 B;
 *   0x817280            magic do blob (CB2_MAGIC = instalado e íntegro);
 *   0x817284            n1_plus: 1 depois que o N1 rodou o caminho do Plus (o Delay de fábrica do N1 já não roda);
 *   0x817288 / 0x817289 ocupado N0 / N1: 1 enquanto aquele núcleo está dentro do blob (o estado do Delay de fábrica
 *                       começa em 0x81728A).
 * Nenhum literal do .up A aponta para 0x815000..0x817288 (varredura de 10/12). O único código de fábrica que escreve
 * nessa faixa é o Delay do nó 13 (0x832484, que escreve a linha e, no reset, zera 0x8000 B pela 0xC13BA0): ele só
 * roda no MODO_DSP 2 quando o Plus cai no original (NO13_ORIG; varredura de 10/12: só 0x832D7E, dentro do nó 13, chama
 * 0x832484, e só 0x8324AE chama 0xC13BA0). 13/12: além disso 0x832484 e 0x8331D4 agora têm o nosso
 * código (RAM2), então no modo 2 cb2_no13 NUNCA chama o nó 13 de fábrica (no13_original devolve n; ganchos_200.c).
 * [SUPOSIÇÃO a provar no pedal] a RAM1 em 0x815xxx executa código como 0x80BC80/0x80BF50 (mesma RAM, já usada). */
#ifndef CB2_RAM_DSP_H
#define CB2_RAM_DSP_H

#include <stdint.h>

#ifndef CB2_RAMDSP
#define CB2_RAMDSP 1   /* 1 = DLY/REV no blob da RAM (padrão); 0 = DLY/REV na flash como até 09/12 */
#endif

#define CB2_RAMDSP_CODE_ADDR  0x0081528Cu
#define CB2_RAMDSP_CODE_MAX   (0x00817280u - CB2_RAMDSP_CODE_ADDR)   /* 8.180 B */
#define CB2_RAMDSP_MAGIC_ADDR 0x00817280u
#define CB2_RAMDSP_N1_ADDR    0x00817284u
#define CB2_RAMDSP_OCUP_ADDR  0x00817288u   /* uint8_t[2] */

/* Os corpos do DLY/REV entram no blob (CB2_RAMDSP_BLOB), no teste do PC (HOST_TEST) ou na flash se CB2_RAMDSP = 0. */
#if defined(HOST_TEST) || defined(CB2_RAMDSP_BLOB) || !CB2_RAMDSP
#define CB2_DSP_CORPO 1
#else
#define CB2_DSP_CORPO 0
#endif

enum {
    CB2_RAMDSP_OP_DLY_PROC = 0,
    CB2_RAMDSP_OP_REV_PROC = 1,
    CB2_RAMDSP_OP_NO13_IN  = 2,
    CB2_RAMDSP_OP_NO13_OUT = 3,
    CB2_RAMDSP_OP_AMP_FULL = 4,
    CB2_RAMDSP_OP_NO13_TUDO = 5,
    CB2_RAMDSP_OP_NO17_TUDO = 6,
};

typedef struct {
    void  *saida_est;
    float *bufL;
    float *bufR;
    int    is_stereo;
    int    n;
    float  vol_alvo;
    float  master_alvo;
    int    saida_mono;
    float  pk_l;
    float  pk_r;
} cb2_ramdsp_no13_out_t;

typedef struct {
    void       *amp_est;
    const void *amp_bloco;
    float      *buf;
    int         n;
    int         ativo;
    uint8_t     eq3_on;
    uint8_t     master_100;
} cb2_ramdsp_amp_t;

/* Argumentos de uma chamada (montados na pilha de quem chama, na flash). Delay: p0..p3 = fb, mix, rate, depth;
 * Reverb: p0..p3 = decay, mix, tone, mod. tam = amostras do Delay (o Reverb ignora). */
typedef struct {
    void    *est;
    float   *bufL;
    float   *bufR;
    int     *is_stereo;
    int      n;
    int      ativo;
    uint8_t  tipo;
    uint8_t  stereo_on;
    uint16_t tam;
    uint8_t  p0, p1, p2, p3;
} cb2_ramdsp_args_t;

/* Entrada do blob (primeira função, offset 0): assinatura de cb2_xip_call_ram3. */
void cb2_ramdsp_entrada(void *args, int op, const void *nada);

#if !defined(HOST_TEST) && !defined(CB2_RAMDSP_BLOB) && CB2_RAMDSP
/* Ponte na flash (ram_dsp_ponte.c). */
void cb2_ramdsp_no13_tudo(void *rc);
void cb2_ramdsp_no17_tudo(void *rc);
int cb2_ramdsp_garantir(void);
void cb2_ramdsp_n1_entrou(void); /* cb2_no13 no caminho do Plus, com o mutex pego */
int  cb2_ramdsp_no13_in(float *bufL, float *bufR, int is_stereo, int n);
int  cb2_ramdsp_no13_out(void *saida_est, float *bufL, float *bufR, int is_stereo, int n,
                         float vol_alvo, float master_alvo, int saida_mono, float *pk_l, float *pk_r);
int  cb2_ramdsp_amp_full(void *amp_est, const void *amp_bloco, float *buf, int n, int ativo,
                         uint8_t eq3_on, uint8_t master_100);
#endif

#endif
