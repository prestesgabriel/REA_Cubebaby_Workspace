/* Perfil: Fender Twin Reverb (blackface AB763), posição 1 do seletor.
 * Tone stack [VERIFICADO esquema Fender Twin Reverb AB763 + análise nodal, 02/12]: Treble 250k A, Bass 250k A, Middle 10k A,
 * C1 250 pF, C2 0,1 uF, C3 0,047 uF (0,022 uF é do Super Reverb), R4 100k.
 * Nota de topologia: no AB763 real o pot Mid de 10k liga como reostato para o terra; ts_analogico usa Yeh & Smith (C3 no cursor),
 * diferindo em <= 2,56 dB @ 60 Hz com Bass/Treble em 5 (0,00 dB @ Mid 10). Mantida a fórmula aprovada por Gabriel no pedal (01/12).
 * Extensões (o Twin não tem): Master (5 = volume de referência) e Presence (5 = realimentação original).
 * Ganhos, curvas e filtros: ajuste por medição (THD x nível) e por ouvido, não por circuito. */
#include "motor.h"

const perfil_t PERFIL_TWIN = {
    .nome = "Twin Reverb (AB763)",
    .R1 = 250e3f, .R2 = 250e3f, .R3 = 10e3f, .R4 = 100e3f, .C1 = 250e-12f, .C2 = 0.1e-6f, .C3 = 0.047e-6f,
    .taper_bass = TAPER_LOG, .taper_mid = TAPER_LOG, .taper_treble = TAPER_LOG,
    .g1 = 2.5f, .a1 = 0.12f, .b1 = 0.08f, .bias1 = 0.05f, .hp1 = 20.0f, .lp1 = 15000.0f,
    .gain_db0 = -30.0f, .gain_db10 = 16.0f, .gain_comp = 0.7f,
    .g2 = 12.0f, .a2 = 0.6f, .b2 = 0.35f, .bias2 = 0.1f, .hp2 = 40.0f, .lp2 = 9000.0f,
    .c_pi = 0.15f,
    .master_db0 = -16.0f, .master_db10 = 16.0f,
    .gp = 1.2f, .beta = 0.4f, .sag = 0.15f, .pres_fc = 2500.0f, .pres_alto = 0.9f, .pres_baixo = 0.5f,
    .hp_saida = 50.0f, .lp_saida = 12000.0f, .nivel = 2.48f,   /* = amp de fábrica da posição 1 com tudo em 5, mesmo sinal e o IR do slot 1 do pedal (backup 29/11) */
};
