/* Parte FRIA do motor leve (vai na flash 0x50000 com motor.c e o perfil): iniciar e um passo de controle a cada 16 amostras.
 * Mesmas fórmulas de motor_iniciar / ts_atualizar / motor_processar (ganhos), a 48 kHz. Ver leve.h. */
#include "leve.h"
typedef unsigned int u32; typedef unsigned char u8;
#define KNOB_CRU ((volatile u8 *)0x0080CB04u)
#define MODO_PEDAL (*(volatile u8 *)0x0080CB13u)
#define PRESET_IDX (*(volatile u8 *)0x0080CB12u)
#define LIVE ((volatile u8 *)0x0080CB74u)
#define BANCO ((volatile u8 *)0x0080CBB8u)

static float de4bits(u32 v) { return (float)(v & 15u) * (10.0f / 15.0f); }

static void ler_knobs(float k[K_N])                          /* = gancho_motor.c (lê os knobs crus no LIVE ou o preset ativo) */
{
    const volatile u8 *pr = 0; float tone = -1.0f;
    for (int i = 0; i < K_N; i++) k[i] = 5.0f;
#ifdef TWIN_101
    if (MODO_PEDAL == 0) { pr = LIVE; }
    else if (MODO_PEDAL == 1 && PRESET_IDX < 3u) { pr = BANCO + 16u * PRESET_IDX; }
    u32 banda = K_TREBLE, tem_twin = 0u;
    if (pr) {
        u32 x = (u32)pr[13] | ((u32)pr[14] << 8) | ((u32)pr[15] << 16);
        tem_twin = (x & (1u << 23)) != 0u;
        if (tem_twin) {
            k[K_BASS] = de4bits(x); k[K_MID] = de4bits(x >> 4); k[K_TREBLE] = de4bits(x >> 8);
            k[K_PRESENCE] = de4bits(x >> 12); k[K_MASTER] = de4bits(x >> 16);
            u32 b = (x >> 20) & 7u; banda = b == 0 ? K_BASS : b == 1 ? K_MID : b == 2 ? K_TREBLE : b == 3 ? K_PRESENCE : b == 4 ? K_MASTER : K_TREBLE;
        }
        if (MODO_PEDAL == 0) {
            /* LIVE: knob físico 7 bits quando bate com o bucket em LIVE; se o Studio mudou LIVE[1..2], obedece ao Studio */
            k[K_GAIN] = ((KNOB_CRU[1] >> 4) == (pr[1] & 7u)) ? (float)KNOB_CRU[1] * (10.0f / 127.0f) : (float)(pr[1] & 7u) * (10.0f / 7.0f);
            if (!tem_twin || ((KNOB_CRU[2] >> 3) == (pr[2] & 15u))) {
                tone = ((KNOB_CRU[2] >> 3) == (pr[2] & 15u)) ? (float)KNOB_CRU[2] * (10.0f / 127.0f) : (float)(pr[2] & 15u) * (10.0f / 15.0f);
            }
        } else {
            /* PRESET: com bit 23 = 1 usa Gain 7 bits (byte 1 + nibble de byte 2); com bit 23 = 0 é preset de fábrica */
            if (tem_twin) {
                k[K_GAIN] = (float)(((pr[1] & 7u) << 4) | (pr[2] & 15u)) * (10.0f / 127.0f);
            } else {
                k[K_GAIN] = (float)(pr[1] & 7u) * (10.0f / 7.0f);
                tone = (float)(pr[2] & 15u) * (10.0f / 15.0f);
            }
        }
    }
#else
    if (MODO_PEDAL == 0) { pr = LIVE; k[K_GAIN] = (float)KNOB_CRU[1] * (10.0f / 127.0f); tone = (float)KNOB_CRU[2] * (10.0f / 127.0f); }
    else if (MODO_PEDAL == 1 && PRESET_IDX < 3u) { pr = BANCO + 16u * PRESET_IDX; k[K_GAIN] = (float)(((pr[1] & 7u) << 4) | (pr[2] & 15u)) * (10.0f / 127.0f); }
    u32 banda = K_TREBLE;
    if (pr) {
        u32 x = (u32)pr[13] | ((u32)pr[14] << 8) | ((u32)pr[15] << 16);
        if (x & (1u << 23)) {
            k[K_BASS] = de4bits(x); k[K_MID] = de4bits(x >> 4); k[K_TREBLE] = de4bits(x >> 8);
            k[K_PRESENCE] = de4bits(x >> 12); k[K_MASTER] = de4bits(x >> 16);
            u32 b = (x >> 20) & 7u; banda = b == 0 ? K_BASS : b == 1 ? K_MID : b == 2 ? K_TREBLE : b == 3 ? K_PRESENCE : b == 4 ? K_MASTER : K_TREBLE;
        }
    }
#endif
    if (tone >= 0.0f) k[banda] = tone;
}

void leve_knobs(leve_t *m)                                  /* uma vez por bloco: alvo dos knobs (0..10) */
{
    float k[K_N]; ler_knobs(k);
    for (int i = 0; i < K_N; i++) m->alvo[i] = k[i] < 0 ? 0 : k[i] > 10 ? 10 : k[i];
}


static float lv_coef(float fc, float fs) { return mt_exp2(-6.28318531f * fc / fs * 1.44269504f); }   /* = coef_exp */

void leve_controle(leve_t *m)
{
    const perfil_t *p = m->p;
    for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i] + m->suav * (m->k[i] - m->alvo[i]);
    float b[4], a[4];
    ts_analogico(p, motor_taper(m->k[K_TREBLE], p->taper_treble), motor_taper(m->k[K_MID], p->taper_mid),
                 motor_taper(m->k[K_BASS], p->taper_bass), b, a);
    ts_preparar(&m->ts, b, a, LEVE_FS);
    float gdb = p->gain_db0 + (p->gain_db10 - p->gain_db0) * m->k[K_GAIN] * 0.1f;
    float gref = p->gain_db0 + 0.5f * (p->gain_db10 - p->gain_db0);
    m->g2v = p->g2 * mt_db(gdb);
    m->saida = p->nivel * mt_db(-p->gain_comp * (gdb - gref));
    m->gm = mt_db(p->master_db0 + (p->master_db10 - p->master_db0) * m->k[K_MASTER] * 0.1f);
    float dp = (m->k[K_PRESENCE] - 5.0f) * 0.2f;
    m->pres = dp >= 0 ? p->pres_alto * dp : p->pres_baixo * dp;
}

void leve_iniciar(leve_t *m, const perfil_t *p)
{
    unsigned char *z = (unsigned char *)m; for (unsigned i = 0; i < sizeof(*m); i++) z[i] = 0;
    m->p = p;
    m->suav = lv_coef(1.0f / (6.28318531f * 0.020f), LEVE_FS / (float)LEVE_PASSO);   /* 20 ms, aplicado a cada 16 amostras */
    m->g1 = p->g1; m->a1 = p->a1; m->b1 = p->b1; m->bias1 = p->bias1;
    m->a2 = p->a2; m->b2 = p->b2; m->bias2 = p->bias2; m->c_pi = p->c_pi;
    m->beta = p->beta; m->gp = p->gp; m->sag = p->sag;
    m->t1 = lv_sat(p->bias1, p->a1, p->b1); m->t2 = lv_sat(p->bias2, p->a2, p->b2);
    m->a_hp1 = lv_coef(p->hp1, LEVE_FS); m->a_lp1 = 1.0f - lv_coef(p->lp1, LEVE_FS);
    m->a_hp2 = lv_coef(p->hp2, LEVE_FS); m->a_lp2 = 1.0f - lv_coef(p->lp2, LEVE_FS);
    m->a_hpp = lv_coef(p->pres_fc, LEVE_FS);
    m->a_hps = lv_coef(p->hp_saida, LEVE_FS); m->a_lps = 1.0f - lv_coef(p->lp_saida, LEVE_FS);
    m->sag_at = 1.0f - lv_coef(1.0f / (6.28318531f * 0.005f), LEVE_FS);
    m->sag_rel = 1.0f - lv_coef(1.0f / (6.28318531f * 0.150f), LEVE_FS);
    leve_knobs(m); for (int i = 0; i < K_N; i++) m->k[i] = m->alvo[i];
    leve_controle(m);
}
