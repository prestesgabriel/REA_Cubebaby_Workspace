/* Codigo pequeno copiado para a RAM em 0x80BC80 para executar gravacao/apagamento em flash
 * (0x5F000) com seguranca dual-core: estaciona o Nucleo 1 fora da flash XIP enquanto o Nucleo 0
 * chama flash_apagar_setor (0x8040DB) e flash_gravar (0x804093), ambas tambem residentes em RAM1.
 * Compilado em 0x80BC80 (-Os) para caber em <= 112 B antes de 0x80BCF0 (ram_trampoline_bin.h). */
#include <stdint.h>

typedef void (*fn_erase_t)(uint32_t addr, int mode);
typedef void (*fn_write_t)(const void *src, uint32_t addr, uint32_t len, int erase_flag, int mode);

#define FLASH_WRITE_ADDR 0x00804093u
#define FLASH_ERASE_OFF  0x48u /* 0x008040DB - 0x00804093 */

typedef struct {
    volatile uint32_t flash_pause_req;
    volatile uint32_t flash_pause_ack;
    uint32_t magic;
    uint32_t res;
} tramp_sync_t;

void __attribute__((section(".text.park"), noinline))
cb2_core1_park(tramp_sync_t *sync)
{
    sync->flash_pause_ack = 1u;
    __asm volatile("dsb" ::: "memory");
    while (sync->flash_pause_req) {
        __asm volatile("" ::: "memory");
    }
    __asm volatile("dsb" ::: "memory");
    sync->flash_pause_ack = 0u;
}

void __attribute__((section(".text.commit"), noinline))
cb2_flash_commit_ram(tramp_sync_t *sync, uint32_t addr, uint32_t do_erase)
{
    uint32_t w_addr = FLASH_WRITE_ADDR;

    sync->flash_pause_req = 1u;
    __asm volatile("dsb" ::: "memory");

    for (uint32_t t = 0x40000u; t > 0u && !sync->flash_pause_ack; t--) {
        __asm volatile("" ::: "memory");
    }

    if (do_erase) {
        ((fn_erase_t)(w_addr + FLASH_ERASE_OFF))(0x0005F000u, 1);
    }
    ((fn_write_t)w_addr)((const void *)(sync + 1), addr, 256u, 0, 1);

    __asm volatile("dsb" ::: "memory");
    sync->flash_pause_req = 0u;
    __asm volatile("dsb" ::: "memory");
}
