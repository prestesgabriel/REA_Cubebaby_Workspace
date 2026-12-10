/* Blob do DLY/REV na RAM (ver ram_dsp.h). Compilado só pelo construir.js, junto com delay_orig.c, reverb_orig.c e
 * math_cb2.c, com -DCB2_RAMDSP_BLOB e ligado em 0x81528C. Não entra no projeto.json (a flash usa ram_dsp_ponte.c).
 * cb2_ramdsp_entrada fica na seção .text.entrada, que o script de ligação põe primeiro (offset 0). */
#include "ram_dsp.h"
#include "../../dsp/delay/delay_orig.h"
#include "../../dsp/reverb/reverb_orig.h"

void __attribute__((section(".text.entrada"), used, noinline))
cb2_ramdsp_entrada(void *args, int op, const void *nada)
{
    (void)nada;
    const cb2_ramdsp_args_t *a = (const cb2_ramdsp_args_t *)args;
    if (op == CB2_RAMDSP_OP_DLY_PROC) {
        cb2_delay_processar((cb2_dly_est_t *)a->est, a->bufL, a->bufR, a->is_stereo, a->n, a->ativo,
                            a->tipo, a->stereo_on, a->tam, a->p0, a->p1, a->p2, a->p3);
    } else if (op == CB2_RAMDSP_OP_REV_PROC) {
        cb2_reverb_processar((cb2_rev_est_t *)a->est, a->bufL, a->bufR, a->is_stereo, a->n, a->ativo,
                             a->tipo, a->stereo_on, a->p0, a->p1, a->p2, a->p3);
    }
}
