/* Teste do compilador (2026-11-29): NÃO é gravado no pedal.
 * Embrulho do nó de áudio 0x17 (amp): soma 1 num contador numa sobra de RAM e chama a função original.
 * - Função original do nó 0x17: 0x00809E81 (Thumb, seção decifrada da RAM1); recebe e devolve os
 *   mesmos registradores (r0-r3 -> r0), como mostrou o embrulho original lido no Ghidra.
 * - Contador: 0x0080BC80, dentro da sobra 0x80BC7C-0x80C000 (zerada no .up e na RAM, sem referências).
 * - Endereço do código: 0x00C50000 = flash 0x50000 (vazio; setor já regravado com o mesmo conteúdo em 29/11).
 */
typedef unsigned int u32;
typedef u32 (*no_audio_t)(u32, u32, u32, u32);

#define ORIGINAL_NO_17 ((no_audio_t)0x00809E81u)
#define CONTADOR (*(volatile u32 *)0x0080BC80u)

u32 gancho_no_17(u32 a, u32 b, u32 c, u32 d)
{
    CONTADOR = CONTADOR + 1u;
    return ORIGINAL_NO_17(a, b, c, d);
}
