/* Diagnóstico passo a passo do motor Twin, SÓ na RAM (0x80BC80; some ao desligar). O som continua o de fábrica: o embrulho
 * sempre chama o nó original primeiro. Quando D[PASSO] muda (escrito pelo cube-twin-ram.ps1), executa UMA vez só aquela parte
 * do motor (já gravado na flash 0x50000), num rascunho, dentro do mesmo contexto do áudio (tarefa e pilha do nó 0x17), e anota
 * passo feito, tempo (µs) e um resultado. Se o pedal resetar num passo, a culpa é daquela parte.
 *   1 = escrever/ler/zerar a RAM do estado (0x805DA8)     2 = motor_iniciar(estado, PERFIL_TWIN)
 *   3 = motor_knobs_ja(estado, tudo 5)                    4 = motor_processar(estado, rascunho de 16 amostras)
 *   5 = motor_no_17 inteiro (passa-alta + motor) num rascunho Q31 de 16 amostras (só com amp 0 e seção amp ligada)
 * Endereços conferidos no .elf do patch motor-twin-ram (nm, 30/11). Sem FPU aqui. */
typedef unsigned int u32; typedef unsigned char u8;
typedef u32 (*no_t)(u32, u32, u32, u32);
typedef void (*f2_t)(u32, u32);
typedef void (*f3_t)(u32, u32, u32);
#define ORIGINAL ((no_t)0x00809E81u)
#define MOTOR_NO ((no_t)0x00C50001u)
#define MOTOR_INICIAR ((f2_t)0x00C50A17u)
#define MOTOR_KNOBS_JA ((f2_t)0x00C509F5u)
#define MOTOR_PROCESSAR ((f3_t)0x00C50AEDu)
#define PERFIL_TWIN 0x00C50DFCu
#define ESTADO ((volatile u32 *)0x00805DA8u)
#define M 0x00805DB0u
#define TICK (*(volatile u32 *)0x00800168u)
#define SYST_VAL (*(volatile u32 *)0xE000E018u)
#define D ((volatile u32 *)0x0080BF00u)
#define RASCUNHO ((volatile u32 *)0x0080BF40u)
enum { PASSO, FEITO, US, RES, CHAMADAS };

static inline __attribute__((always_inline)) u32 agora(void)
{
    u32 a, v;
    do { a = TICK; v = SYST_VAL; } while (a != TICK);
    return a * 1000u + 999u - v;
}

u32 motor_diag(u32 a, u32 buf, u32 c, u32 n)
{
    u32 r = ORIGINAL(a, buf, c, n);
    D[CHAMADAS] = D[CHAMADAS] + 1u;
    u32 p = D[PASSO];
    if (p == 0u || p == D[FEITO] || p > 5u) return r;
    u32 t0 = agora(), res = 0;
    if (p == 1u) { ESTADO[0] = 0x5AA555AAu; res = ESTADO[0]; ESTADO[0] = 0u; ESTADO[1] = 0u; }
    else if (p == 2u) { MOTOR_INICIAR(M, PERFIL_TWIN); res = ((volatile u32 *)M)[1]; }
    else if (p == 3u) { u32 k[8]; for (int i = 0; i < 8; i++) k[i] = 0x40A00000u; MOTOR_KNOBS_JA(M, (u32)k); res = ((volatile u32 *)M)[2]; }
    else if (p == 4u) { for (int i = 0; i < 16; i++) RASCUNHO[i] = (i & 1) ? 0x3C23D70Au : 0xBC23D70Au; MOTOR_PROCESSAR(M, (u32)RASCUNHO, 16u); res = RASCUNHO[15]; }
    else { for (int i = 0; i < 16; i++) RASCUNHO[i] = (i & 1) ? 0x01000000u : 0xFF000000u; MOTOR_NO(a, (u32)RASCUNHO, c, 16u); res = RASCUNHO[15]; }
    D[US] = agora() - t0; D[RES] = res; D[FEITO] = p;
    return r;
}
