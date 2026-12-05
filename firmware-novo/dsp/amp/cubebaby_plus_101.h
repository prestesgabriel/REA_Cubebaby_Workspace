/* Constantes e layout compartilhados entre a parte na flash (gancho_101.c) e a parte quente na RAM (quente_101.c). */
#ifndef CUBEBABY_PLUS_101_H
#define CUBEBABY_PLUS_101_H

#include "leve.h"

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define ESTADO_INI 0x008358A8u
#define CODIGO_INI 0x008359C0u
#define RAM_FIM    0x00836000u
#ifndef MARCA_101
#define MARCA_101  0x31303154u  /* "T101" */
#endif

typedef struct {
    void (*iniciar)(leve_t *, const perfil_t *);
    void (*knobs)(leve_t *);
    void (*controle)(leve_t *);
    const perfil_t *perfil;
} api_101_t;

typedef struct {
    u32 marca;
    u32 ativo;
    u32 carregado;
    leve_t m;
} estado_101_t;

#define E_TWIN ((estado_101_t *)ESTADO_INI)
_Static_assert(ESTADO_INI + sizeof(estado_101_t) <= CODIGO_INI, "o estado tem de caber antes do codigo quente");

/* Contadores de diagnóstico sem corte automático (em 0x80BC7C-0x80BFFF, sobra de RAM comprovada). */
#define D_CONT ((volatile u32 *)0x0080BF00u)
enum {
    T_PASSO, T_CHAMADAS, T_BLOCOS, T_MAIOR, T_SOMA,
    T_DISPARO_US, T_ULTIMO, T_INICIO_US, T_MENOR, T_ACIMA,
    T_SEGUIDOS, T_N_CONT
};

#endif
