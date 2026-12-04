/* Embrulho de diagnóstico do motor Twin, carregado SÓ na RAM (0x80BC80, sobra comprovada 0x80BC7C-0x80C000; some ao desligar).
 * Ligado trocando 1 byte do ponteiro do nó do amp (0x825ED9: 0x9E -> 0xBC, 0x00809E81 -> 0x0080BC81): a cópia da ROM grava
 * byte a byte, então trocar 1 byte só não deixa ponteiro inválido no meio da troca.
 * Chama o motor já gravado na flash (motor_no_17 = 0xC50001) em pedaços de 16 amostras e mede o tempo (relógio do medidor:
 * ms em 0x800168 e SysTick VAL em µs). Se o bloco passar de LIMITE µs, zera o resto do bloco e se desliga (fusível): dali em
 * diante chama o nó original. Contadores em 0x80BF00 (lidos por SysEx). Sem FPU aqui (o motor usa a dele). */
typedef unsigned int u32; typedef unsigned char u8;
typedef u32 (*no_t)(u32, u32, u32, u32);
#define ORIGINAL ((no_t)0x00809E81u)
#define MOTOR ((no_t)0x00C50001u)
#define MODO_NO (*(volatile u8 *)0x00834660u)
#define APLICADO ((volatile u8 *)0x0080CB14u)
#define TICK (*(volatile u32 *)0x00800168u)
#define SYST_VAL (*(volatile u32 *)0xE000E018u)
#define D ((volatile u32 *)0x0080BF00u)
enum { FUSIVEL, BLOCOS, MAIOR, ULTIMO, SOMA, PEDACOS_DISPARO, US_DISPARO, PRIMEIRO };
#define LIMITE 2000u
#define PEDACO 16u

static inline __attribute__((always_inline)) u32 agora(void)
{
    u32 a, v;
    do { a = TICK; v = SYST_VAL; } while (a != TICK);
    return a * 1000u + 999u - v;
}

u32 motor_fusivel(u32 a, u32 buf, u32 c, u32 n)
{
    if (D[FUSIVEL] != 0u || MODO_NO != 2u || APLICADO[12] == 0u || APLICADO[0] != 0u) return ORIGINAL(a, buf, c, n);
    u32 t0 = agora(), i = 0, dt = 0;
    while (i < n) {
        u32 k = (n - i < PEDACO) ? n - i : PEDACO;
        MOTOR(a, buf + 4u * i, c, k);
        i += k; dt = agora() - t0;
        if (dt > LIMITE) {
            D[PEDACOS_DISPARO] = i / PEDACO; D[US_DISPARO] = dt; D[FUSIVEL] = 1u;
            for (u32 j = i; j < n; j++) ((volatile u32 *)buf)[j] = 0u;
            break;
        }
    }
    u32 b = D[BLOCOS];
    if (b == 0u) D[PRIMEIRO] = dt;
    D[BLOCOS] = b + 1u; D[ULTIMO] = dt; D[SOMA] = D[SOMA] + dt;
    if (dt > D[MAIOR]) D[MAIOR] = dt;
    return n;
}
