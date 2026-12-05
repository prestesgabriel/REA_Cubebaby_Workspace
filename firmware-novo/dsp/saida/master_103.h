/* Controle de Volume Master (0..127 -> 0.0f..1.0f) no firmware Cube Baby Plus 1.0.3.
 * Enderecos fixos na sobra de RAM comprovada [0x80BC7C, 0x80C000), disjuntos de
 * trampolim (0x80BC80), cube-medidor (0x80BD00..0x80BE1F) e D_CONT (0x80BF00..0x80BF2F). */
#ifndef MASTER_103_H
#define MASTER_103_H

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

_Static_assert(sizeof(u32) == 4u && sizeof(s32) == 4u && sizeof(u8) == 1u, "largura de tipos invalida");

#define MASTER_CTRL_ADDR 0x0080BF40u
#define MASTER_DSP_ADDR  0x0080BF50u
#define MASTER_MAGIC     0x4D563031u  /* "MV01" */
#define MASTER_VERSAO    0x00010003u  /* 1.0.3 */

typedef struct {
    u32 magic;     /* +0x00: 0x4D563031 ("MV01") */
    u8  valor;     /* +0x04: ganho alvo 0..127 (padrao 127 = 1.0f) */
    u8  flags;     /* +0x05: reservado (0) */
    u8  pad[2];    /* +0x06: reservado (0, 0) */
    u32 versao;    /* +0x08: 0x00010003 (somente leitura pelo Studio) */
    u32 atual_q16; /* +0x0C: ganho suavizado corrente em Q16 (0..65536) */
} master_ctrl_t;

typedef struct {
    u32   magic_dsp; /* +0x00: 0x4D563031 ("MV01") */
    float g_cur;     /* +0x04: ganho suavizado corrente (0.0f..1.0f) */
} master_dsp_t;

_Static_assert(sizeof(master_ctrl_t) == 16u, "master_ctrl_t deve ter 16 bytes");
_Static_assert(__builtin_offsetof(master_ctrl_t, magic) == 0u, "offset de magic deve ser 0");
_Static_assert(__builtin_offsetof(master_ctrl_t, valor) == 4u, "offset de valor deve ser 4");
_Static_assert(__builtin_offsetof(master_ctrl_t, flags) == 5u, "offset de flags deve ser 5");
_Static_assert(__builtin_offsetof(master_ctrl_t, pad) == 6u, "offset de pad deve ser 6");
_Static_assert(__builtin_offsetof(master_ctrl_t, versao) == 8u, "offset de versao deve ser 8");
_Static_assert(__builtin_offsetof(master_ctrl_t, atual_q16) == 12u, "offset de atual_q16 deve ser 12");

_Static_assert(sizeof(master_dsp_t) == 8u, "master_dsp_t deve ter 8 bytes");
_Static_assert(__builtin_offsetof(master_dsp_t, magic_dsp) == 0u, "offset de magic_dsp deve ser 0");
_Static_assert(__builtin_offsetof(master_dsp_t, g_cur) == 4u, "offset de g_cur deve ser 4");

_Static_assert(MASTER_CTRL_ADDR >= 0x0080BC7Cu && (MASTER_CTRL_ADDR + sizeof(master_ctrl_t)) <= 0x0080C000u,
               "M_CTRL fora da sobra de RAM [0x80BC7C, 0x80C000)");
_Static_assert(MASTER_DSP_ADDR >= 0x0080BC7Cu && (MASTER_DSP_ADDR + sizeof(master_dsp_t)) <= 0x0080C000u,
               "M_DSP fora da sobra de RAM [0x80BC7C, 0x80C000)");
_Static_assert(MASTER_CTRL_ADDR >= 0x0080BF30u, "M_CTRL deve ficar apos D_CONT (0x80BF00..0x80BF2F)");
_Static_assert((MASTER_CTRL_ADDR + sizeof(master_ctrl_t)) <= MASTER_DSP_ADDR,
               "M_CTRL e M_DSP devem ser disjuntos");

#ifdef HOST_TEST
#include <stdint.h>
typedef uintptr_t master_ptr_t;
typedef u32 (*no_t)(u32, master_ptr_t, u32, u32);

extern volatile master_ctrl_t host_master_ctrl;
extern master_dsp_t host_master_dsp;
extern volatile u8 host_modo_no;
u32 host_no13_original(u32 a, master_ptr_t buf, u32 c, u32 n);

#ifndef M_CTRL
#define M_CTRL (&host_master_ctrl)
#endif
#ifndef M_DSP
#define M_DSP (&host_master_dsp)
#endif
#ifndef MODO_NO
#define MODO_NO host_modo_no
#endif
#ifndef NO13_ORIGINAL
#define NO13_ORIGINAL host_no13_original
#endif
#ifdef HOST_DMB_HOOK
void host_dmb_hook(void);
#ifndef MASTER_DMB
#define MASTER_DMB() host_dmb_hook()
#endif
#elif !defined(MASTER_DMB)
#define MASTER_DMB() __asm__ volatile("" ::: "memory")
#endif
#else
typedef u32 master_ptr_t;
typedef u32 (*no_t)(u32, master_ptr_t, u32, u32);

#define M_CTRL        ((volatile master_ctrl_t *)MASTER_CTRL_ADDR)
#define M_DSP         ((master_dsp_t *)MASTER_DSP_ADDR)
#define MODO_NO       (*(volatile u8 *)0x00834660u)
#define NO13_ORIGINAL ((no_t)0x00809E71u)
#define MASTER_DMB()  __asm volatile("dmb" ::: "memory")
#endif

u32 master_no_13(u32 a, master_ptr_t buf, u32 c, u32 n);

#endif
