/* Motor de amp do firmware novo (Cube Baby). Mesmo código no PC (testes) e no pedal (ARM, float simples).
 * Cadeia (96 kHz por sobreamostragem 2x): triodo 1 -> tone stack (Yeh & Smith, 3a ordem) -> Gain -> triodo 2
 * -> inversor de fase -> Master -> power push-pull com realimentação negativa e Presence -> volta a 48 kHz -> nível e limite.
 * Knobs 0..10, todos suavizados (~20 ms). Sem alocação, sem libm, sem variáveis globais: todo o estado fica em motor_t. */
#ifndef MOTOR_H
#define MOTOR_H

enum { K_GAIN, K_BASS, K_MID, K_TREBLE, K_PRESENCE, K_MASTER, K_N };
enum { TAPER_LIN = 0, TAPER_LOG = 1 };

typedef struct {
    const char *nome;
    /* tone stack (Yeh & Smith 2006): R1 agudos, R2 graves, R3 médios (potenciômetros), R4 resistor de inclinação; C1 agudos, C2 graves, C3 médios */
    float R1, R2, R3, R4, C1, C2, C3;
    unsigned char taper_bass, taper_mid, taper_treble;
    /* estágio 1 (triodo): ganho, saturação positiva (a) e negativa (b) de x/(1+a x), x/(1-b x), polarização; filtros depois (Hz) */
    float g1, a1, b1, bias1, hp1, lp1;
    /* Gain: dB no knob 0 e no knob 10 (curva em dB linear no knob); compensação de nível: fração do ganho em dB, contada a partir do Gain 5, devolvida na saída */
    float gain_db0, gain_db10, gain_comp;
    /* estágio 2 */
    float g2, a2, b2, bias2, hp2, lp2;
    /* inversor de fase: saturação simétrica leve x/(1+c|x|) */
    float c_pi;
    /* Master: dB no knob 0, 5 e 10 (5 = referência) */
    float master_db0, master_db10;
    /* power: ganho, realimentação negativa, sag; Presence: corte do filtro da realimentação (Hz); quanto tira da realimentação
     * acima do corte no knob 10 (pres_alto, 0..1) e quanto põe a mais no knob 0 (pres_baixo, 0..1). Knob 5 = realimentação original.
     * Estabilidade (laço com 1 amostra de atraso): gp * beta * (1 + pres_baixo) < 1, conferido em motor_iniciar e nos testes. */
    float gp, beta, sag, pres_fc, pres_alto, pres_baixo;
    /* filtro de saída (alto-falante/transformador, Hz) e nível final */
    float hp_saida, lp_saida, nivel;
} perfil_t;

typedef struct { float x1, y1; } f1_t;          /* filtro de 1a ordem */

/* tone stack digital: H(s) = [s/(s+p1)] * (b3 s^2 + b2 s + b1)/(c2 s^2 + c1 s + c0), cada parte em TPT (bilinear sem pré-distorção),
 * porque a forma direta de 3a ordem em float perde ~1 dB nos graves a 96 kHz (medido). Rede só de R e C: polos reais. */
typedef struct {
    float g1, h1;                /* 1a ordem: g = p1/(2 fs), h = g/(1+g) */
    float g, k, hh;              /* SVF: g = w/(2 fs), k = 2R, hh = 1/(1 + k g + g^2) */
    float cH, cB, cL;            /* mistura das saídas do SVF */
    float s0, s1, s2;            /* estados */
} ts_t;
void ts_preparar(ts_t *f, const float b[4], const float a[4], float fs);
float ts_amostra(ts_t *f, float x);

typedef struct {
    const perfil_t *p;
    int linear;                                  /* 1 = curvas desligadas (medição da resposta do EQ em regime linear) */
    float alvo[K_N], k[K_N];                     /* knobs: alvo e valor suavizado */
    float suav;                                  /* coeficiente da suavização por amostra de 48 kHz */
    /* coeficientes derivados do perfil */
    float a_hp1, a_lp1, a_hp2, a_lp2, a_hpp, a_hps, a_lps, sag_at, sag_rel;
    /* tone stack (96 kHz), recalculado a cada TS_PASSO amostras de 48 kHz com os knobs já suavizados */
    ts_t ts; int ts_cont;
    /* filtros e estados */
    f1_t hp1, lp1, hp2, lp2, hpp, hps, lps;
    float fb, env;
    /* sobreamostragem: histórico de entrada (48 kHz), pares pares/ímpares de 96 kHz para a decimação */
    float hin[28]; int iin;
    float hpar[28]; float himp[14]; int ipar, iimp;
} motor_t;

void motor_iniciar(motor_t *m, const perfil_t *p);
void motor_knobs(motor_t *m, const float k[K_N]);              /* 0..10 */
void motor_knobs_ja(motor_t *m, const float k[K_N]);           /* sem rampa (início, testes) */
void motor_processar(motor_t *m, float *buf, int n);           /* 48 kHz, no lugar; entrada ~ ±1 */

/* tone stack: coeficientes analógicos H(s) = (b1 s + b2 s^2 + b3 s^3)/(1 + a1 s + a2 s^2 + a3 s^3); t, m, l em 0..1 */
void ts_analogico(const perfil_t *p, float t, float m, float l, float b[4], float a[4]);
float motor_taper(float k, int tipo);                          /* 0..10 -> 0..1 */
float mt_exp2(float x);
float mt_db(float db);                                         /* 10^(db/20) */

extern const perfil_t PERFIL_TWIN;
#endif
