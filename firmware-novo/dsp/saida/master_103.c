/* Gancho permanente Cube Baby Plus 1.0.3 do no 0x13 (nucleo 1, efeitos):
 * Envolve NO13_ORIGINAL (0x00809E71) e aplica o Volume Master do Studio (0..127 -> 0.0f..1.0f)
 * com rampa anti-clique (~20 ms a 48 kHz) e caminho rapido bit-exato em 1.0f. */
#include "master_103.h"

u32 master_no_13(u32 a, master_ptr_t buf, u32 c, u32 n)
{
    /* 1. Inicializacao atomica no boot antes de ler M_CTRL->valor ou iniciar M_DSP */
    if (M_CTRL->magic != MASTER_MAGIC) {
        M_CTRL->valor = 127u;
        M_CTRL->flags = 0u;
        M_CTRL->pad[0] = 0u;
        M_CTRL->pad[1] = 0u;
        M_CTRL->versao = MASTER_VERSAO;
        M_CTRL->atual_q16 = 65536u;
        MASTER_DMB();
        M_CTRL->magic = MASTER_MAGIC;
    }

    /* 2. Leitura unica atomica e clamp em [0, 127] */
    u8 raw = M_CTRL->valor;
    if (raw > 127u) raw = 127u;

    /* 3. Escala linear (0 = mudo, 127 = 1.0f exato) */
    float alvo = (raw >= 127u) ? 1.0f : ((float)raw * (1.0f / 127.0f));

    /* 4. Inicializacao do estado DSP no nucleo 1 e chamada ao no 13 original */
    if (M_DSP->magic_dsp != MASTER_MAGIC) {
        M_DSP->g_cur = alvo;
        M_DSP->magic_dsp = MASTER_MAGIC;
    }
    u32 r = NO13_ORIGINAL(a, buf, c, n);

    /* 5. Fora do modo normal de processamento (afinador/bypass) ou buffer vazio */
    if (MODO_NO != 2u || buf == 0u || n == 0u) {
        M_DSP->g_cur = alvo;
        M_CTRL->atual_q16 = (u32)(alvo * 65536.0f + 0.5f);
        return r;
    }

    /* 6. Caminho rapido bit-exato (0 conversoes Q31 <-> float) */
    float g0 = M_DSP->g_cur;
    if (g0 == 1.0f && alvo == 1.0f) {
        M_CTRL->atual_q16 = 65536u;
        return r;
    }

    /* 7. Silencio direto */
    s32 *v = (s32 *)buf;
    if (g0 == 0.0f && alvo == 0.0f) {
        for (u32 j = 0u; j < n; j++) v[j] = 0;
        M_CTRL->atual_q16 = 0u;
        return r;
    }

    /* 8. Caso geral: rampa exponencial por bloco + interpolacao linear por amostra */
    float g1 = g0 + 0.125f * (alvo - g0);
    float diff = alvo - g1;
    if (diff > -1e-4f && diff < 1e-4f) g1 = alvo;

    float dg = (g1 - g0) / (float)n;
    float g = g0;
    for (u32 j = 0u; j < n; j++) {
        g += dg;
        float y = ((float)v[j] * 4.65661287e-10f) * g;
        if (y > 0.99999994f) y = 0.99999994f;
        else if (y < -1.0f) y = -1.0f;
        v[j] = (s32)(y * 2147483648.0f);
    }
    M_DSP->g_cur = g1;
    M_CTRL->atual_q16 = (u32)(g1 * 65536.0f + 0.5f);
    return r;
}
