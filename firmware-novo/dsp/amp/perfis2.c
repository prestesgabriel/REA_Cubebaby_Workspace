/* Perfis do motor v2 (motor2.h). Valores de circuito com fonte ficam em firmware-novo/docs/perfis-de-amp.md.
 * PERFIL2_TWIN_105: o Twin do Cube Baby Plus 1.0.1-1.0.5 (perfil_twin.c no motor leve), só para o teste de regressão:
 *   sem ADAA, sem falante, sem piso do Bass -> mesma saída do leve, amostra a amostra.
 * PERFIL2_TWIN: o Twin v2 (ADAA + falante + piso do Bass). Ganhos e curvas = Twin 1.0.5; filtros e falante: ver abaixo. */
#include "motor2.h"

const perfil2_t PERFIL2_TWIN_105 = {
    .nome = "Twin Reverb 1.0.5 (regressão)",
    .ts_tipo = M2_TS_FMV, .ts_rc = &PERFIL_TWIN, .ts_lmin = 0.0f,
    .n_est = 2, .ts_pos = 1, .gain_pos = 1, .adaa = 0,
    .est = { { .g = 2.5f, .a = 0.12f, .b = 0.08f, .bias = 0.05f, .hp = 20.0f, .lp = 15000.0f },
             { .g = 12.0f, .a = 0.6f, .b = 0.35f, .bias = 0.1f, .hp = 40.0f, .lp = 9000.0f } },
    .gain_db0 = -30.0f, .gain_db10 = 16.0f, .gain_comp = 0.7f,
    .c_pi = 0.15f,
    .master_db0 = -16.0f, .master_db10 = 16.0f,
    .pres_tipo = M2_PRES_NFB,
    .gp = 1.2f, .beta = 0.4f, .sag = 0.15f, .pres_fc = 2500.0f, .pres_alto = 0.9f, .pres_baixo = 0.5f,
    .hp_saida = 50.0f, .lp_saida = 12000.0f, .nivel = 2.48f,
};

/* Twin v2. Estágios sem passa-baixa: a média do ADAA já corta os agudos (com isso a resposta fica a 0,1 dB do Twin 1.0.5
 * até 6,4 kHz, -0,5 dB em 8 kHz; lab eq). Falante [SUPOSIÇÃO até a Fase 3, valores típicos de 12" de guitarra]:
 * ressonância 90 Hz, Qms 4, pico da impedância 6x Re, Re/(2 pi Le) = 1,5 kHz, Zout/Re = 0,5 (+1,8 dB em 80-100 Hz e
 * +0,9 dB em 2,5-3 kHz com tudo em 5; o laço fica com pico de +5,6 dB perto de 13 kHz com Presence 5: lab laco). */
const perfil2_t PERFIL2_TWIN = {
    .nome = "Twin Reverb v2 (AB763)",
    .ts_tipo = M2_TS_FMV, .ts_rc = &PERFIL_TWIN, .ts_lmin = 0.005f,
    .n_est = 2, .ts_pos = 1, .gain_pos = 1, .adaa = M2_ADAA_TUDO,
    .est = { { .g = 2.5f, .a = 0.12f, .b = 0.08f, .bias = 0.05f, .hp = 20.0f, .lp = 0.0f },
             { .g = 12.0f, .a = 0.6f, .b = 0.35f, .bias = 0.1f, .hp = 40.0f, .lp = 0.0f } },
    .gain_db0 = -30.0f, .gain_db10 = 16.0f, .gain_comp = 0.7f,
    .c_pi = 0.15f,
    .master_db0 = -16.0f, .master_db10 = 16.0f,
    .pres_tipo = M2_PRES_NFB,
    .gp = 1.2f, .beta = 0.4f, .sag = 0.15f, .pres_fc = 2500.0f, .pres_alto = 0.9f, .pres_baixo = 0.5f,
    .spk_fres = 90.0f, .spk_qms = 4.0f, .spk_res_re = 6.0f, .spk_fle = 1500.0f, .spk_zout_re = 0.5f,
    .hp_saida = 50.0f, .lp_saida = 12000.0f, .nivel = 2.48f,
};
