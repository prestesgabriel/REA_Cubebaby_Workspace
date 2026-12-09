/* Mutex Peterson em RAM (0x80BF50..0x80BFFF) para serializar o acesso dos dois nucleos
 * a flash XIP (0xC50000). Compilado em 0x80BF50 (-Os) para caber em <= 160 B antes de 0x80BFF0. */
#include <stdint.h>

typedef struct {
    volatile uint32_t flag[2];
    volatile uint32_t turn;
    volatile uint32_t magic;
} xip_lock_t;

typedef struct {
    volatile uint32_t flash_pause_req;
    volatile uint32_t flash_pause_ack;
    uint32_t magic;
    uint32_t res;
} tramp_sync_t;

#define XIP_LOCK_PTR  ((volatile xip_lock_t *)0x0080BFF0u)
#define TRAMP_SYNC_PTR ((volatile tramp_sync_t *)0x0080BCF0u)

void __attribute__((section(".text.lock"), noinline))
cb2_xip_lock(uint32_t core)
{
    volatile xip_lock_t *lk = XIP_LOCK_PTR;
    volatile tramp_sync_t *sync = TRAMP_SYNC_PTR;
    uint32_t c = core & 1u;
    uint32_t outro = c ^ 1u;

    lk->flag[c] = 1u;
    lk->turn = outro;
    __asm volatile("dmb" ::: "memory");

    while (lk->flag[outro] && lk->turn == outro) {
        if (c && sync->flash_pause_req) {
            ((void (*)(volatile void *))0x0080BC81u)(sync);
        }
        __asm volatile("" ::: "memory");
    }
    __asm volatile("dmb" ::: "memory");
}

void __attribute__((section(".text.unlock"), noinline))
cb2_xip_unlock(uint32_t core)
{
    volatile xip_lock_t *lk = XIP_LOCK_PTR;
    __asm volatile("dmb" ::: "memory");
    lk->flag[core & 1u] = 0u;
    __asm volatile("dmb" ::: "memory");
}

void __attribute__((section(".text.call3"), noinline))
cb2_xip_call3(uint32_t core, void (*fn)(void *, int, const void *), void *a0, int a1, const void *a2)
{
    cb2_xip_unlock(core);
    fn(a0, a1, a2);
    cb2_xip_lock(core);
}
