/* EQ de 4 bandas + Master + Polish (HPF pre-amp, LPF anti-fizz, joelho assime'trico e nivelamento RMS) nos slots 2-9 a 48 kHz, sem libm.
 * Controles comuns nos bytes 13-15 (iguais ao 1.0.4). */
#include "cubebaby_plus_105.h"

#define KNOB_CRU   ((volatile u8 *)0x0080CB04u)
#define PRESET_IDX (*(volatile u8 *)0x0080CB12u)
#define MODO_PEDAL (*(volatile u8 *)0x0080CB13u)
#define APLICADO   ((volatile u8 *)0x0080CB14u)
#define LIVE       ((volatile u8 *)0x0080CB74u)
#define BANCO      ((volatile u8 *)0x0080CBB8u)
#define TONE_RAM   ((volatile u32 *)0x008173C8u)   /* 2 biquads x 7 floats = 14 u32 */
#define TONE_TAB   ((const u32 *)0x00C488C0u)      /* 16 linhas x 14 u32; indice = 15 - tone */

static inline int eh_dist(u32 amp_idx)
{
    return (amp_idx == 3u || amp_idx == 6u || amp_idx == 7u) ? 1 : 0;
}

int eq5_ler_alvo(float db[4], float *master_db)
{
    const volatile u8 *pr = 0;
    if (MODO_PEDAL == 0u) pr = LIVE;
    else if (MODO_PEDAL == 1u && PRESET_IDX < 3u) pr = BANCO + 16u * PRESET_IDX;
    if (!pr) return 0;

    u32 x = (u32)pr[13] | ((u32)pr[14] << 8) | ((u32)pr[15] << 16);
    if ((x & (1u << 23)) == 0u) return 0;

    for (u32 k = 0; k < 4u; k++) db[k] = ctl_eq_db(x >> (4u * k));
    *master_db = ctl_master_db(x >> 16);
    u32 b = (x >> 20) & 7u;
    if (b > 4u) b = 2u;
    if (MODO_PEDAL == 0u && (KNOB_CRU[2] >> 3) == (pr[2] & 15u)) {
        float k = (float)KNOB_CRU[2] * (1.0f / 127.0f) - 0.5f;
        if (b == 4u) *master_db = k * (2.0f * MASTER_DB_MAX);
        else db[b] = k * (2.0f * EQ_DB_MAX);
    }
    return 1;
}

void eq5_restaurar_tone_fabrica(void)
{
    const u32 *src = TONE_TAB + (15u - (APLICADO[2] & 15u)) * 14u;
    for (u32 i = 0; i < 14u; i++) TONE_RAM[i] = src[i];
}

void eq5_aplanar_tone_fabrica(void)
{
    if (TONE_RAM[0] == 0x3F800000u && TONE_RAM[1] == 0u &&
        TONE_RAM[7] == 0x3F800000u && TONE_RAM[8] == 0u) return;
    for (u32 i = 0; i < 14u; i++) TONE_RAM[i] = 0u;
    TONE_RAM[0] = 0x3F800000u;  /* 1.0f */
    TONE_RAM[7] = 0x3F800000u;  /* 1.0f */
}

static void rbj_coef(bq4_t *q, int tipo, float c, float s, float inv2q, float db)
{
    if (db > -1e-4f && db < 1e-4f) {
        q->b0 = 1.0f;
        q->b1 = q->b2 = q->a1 = q->a2 = 0.0f;
        return;
    }
    float A = mt_db(db * 0.5f), sqA = mt_db(db * 0.25f);
    float b0, b1, b2, a0, a1, a2;
    if (tipo == 0) {            /* peaking */
        float al = s * inv2q;
        b0 = 1.0f + al * A; b1 = -2.0f * c; b2 = 1.0f - al * A;
        a0 = 1.0f + al / A; a1 = -2.0f * c; a2 = 1.0f - al / A;
    } else if (tipo == 1) {     /* low shelf S = 1 */
        float al = s * 0.5f;
        b0 = A * ((A + 1.0f) - (A - 1.0f) * c + 2.0f * sqA * al);
        b1 = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * c);
        b2 = A * ((A + 1.0f) - (A - 1.0f) * c - 2.0f * sqA * al);
        a0 = (A + 1.0f) + (A - 1.0f) * c + 2.0f * sqA * al;
        a1 = -2.0f * ((A - 1.0f) + (A + 1.0f) * c);
        a2 = (A + 1.0f) + (A - 1.0f) * c - 2.0f * sqA * al;
    } else {                    /* high shelf S = 1 */
        float al = s * 0.5f;
        b0 = A * ((A + 1.0f) + (A - 1.0f) * c + 2.0f * sqA * al);
        b1 = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * c);
        b2 = A * ((A + 1.0f) + (A - 1.0f) * c - 2.0f * sqA * al);
        a0 = (A + 1.0f) - (A - 1.0f) * c + 2.0f * sqA * al;
        a1 = 2.0f * ((A - 1.0f) - (A + 1.0f) * c);
        a2 = (A + 1.0f) - (A - 1.0f) * c - 2.0f * sqA * al;
    }
    float ia = 1.0f / a0;
    q->b0 = b0 * ia; q->b1 = b1 * ia; q->b2 = b2 * ia;
    q->a1 = a1 * ia; q->a2 = a2 * ia;
}

/* Joelho de saida com micro-assimetria valvulada (C1 continuo em +-0.65, teto +0.95 / -0.92) */
static float joelho_valv(float y)
{
    if (y > 0.65f) {
        float t = (y - 0.65f) * (1.0f / 0.30f);
        return 0.65f + 0.30f * t / (1.0f + t);
    }
    if (y < -0.65f) {
        float t = (-y - 0.65f) * (1.0f / 0.27f);
        return -(0.65f + 0.27f * t / (1.0f + t));
    }
    return y;
}

void eq5_pre_hpf(eq4p_t *e, int reiniciar, u32 amp_idx, s32 *v, u32 n)
{
    if (reiniciar) {
        e->hp_x1 = 0.0f;
        e->hp_y1 = 0.0f;
    }
    /* 1a ordem 48 kHz: Clean = 50 Hz (0.99349757), Crunch/Dist = 85 Hz (0.98899596) */
    float a = eh_dist(amp_idx) ? 0.98899596f : 0.99349757f;
    float x1 = e->hp_x1, y1 = e->hp_y1;
    for (u32 j = 0; j < n; j++) {
        float x = (float)v[j] * 4.65661287e-10f;
        float y = a * (y1 + x - x1);
        x1 = x; y1 = y;
        if (y > 0.99999994f) y = 0.99999994f;
        else if (y < -1.0f) y = -1.0f;
        v[j] = (s32)(y * 2147483648.0f);
    }
    e->hp_x1 = x1;
    e->hp_y1 = y1;
}

void eq5_executar(eq4p_t *e, int reiniciar, u32 amp_idx, const float alvo[4], float master_db, s32 *v, u32 n)
{
    /* Constantes pre-calculadas para fs = 48000 Hz: 120 Hz (S=1), 750 Hz (Q=0.9), 2200 Hz (Q=0.8), 4500 Hz (S=1) */
    static const struct { int t; float c, s, inv2q; } B[4] = {
        { 1, 0.99987663f, 0.01570732f, 0.0f },
        { 0, 0.99518473f, 0.09801714f, 0.55555556f },
        { 0, 0.95881973f, 0.28401534f, 0.625f },
        { 2, 0.83146961f, 0.55557023f, 0.0f },
    };
    /* LPF anti-fizz Butterworth 2a ordem (48 kHz): [0] Clean 9000 Hz, [1] Crunch/Dist 6800 Hz */
    static const float LPF[2][5] = {
        { 0.18669433f, 0.37338867f, 0.18669433f, -0.46293803f, 0.20971536f },
        { 0.11961071f, 0.23922142f, 0.11961071f, -0.81227514f, 0.29071797f },
    };
    /* Compensacao RMS para alinhar slots 2..9 (amp_idx 1..8) ao Twin Reverb (amp 0) */
    static const float NIVEL_SLOT[8] = {
        1.524f, 0.451f, 0.440f, 0.558f, 0.649f, 0.632f, 0.354f, 0.551f
    };

    if (reiniciar) {
        float hpx = e->hp_x1, hpy = e->hp_y1;
        u8 *z = (u8 *)e;
        for (u32 i = 0; i < sizeof(*e); i++) z[i] = 0u;
        e->hp_x1 = hpx;
        e->hp_y1 = hpy;
        for (int k = 0; k < 4; k++) {
            e->cur[k] = alvo[k];
            e->ant[k] = 999.0f;
        }
        e->m_cur = master_db;
        e->g_ant = mt_db(master_db);
    }
    e->m_alvo = master_db;
    if (!reiniciar) e->m_cur = e->m_alvo + 0.875f * (e->m_cur - e->m_alvo);
    float g_novo = mt_db(e->m_cur);
    float dg = (g_novo - e->g_ant) / (float)(n ? n : 1u);
    float g = e->g_ant;
    float nivel_slot = (amp_idx >= 1u && amp_idx <= 8u) ? NIVEL_SLOT[amp_idx - 1u] : 1.0f;
    const float *lp = LPF[eh_dist(amp_idx)];

    for (int k = 0; k < 4; k++) {
        e->alvo[k] = alvo[k];
        if (!reiniciar) e->cur[k] = e->alvo[k] + 0.875f * (e->cur[k] - e->alvo[k]);
        float df = e->cur[k] - e->ant[k];
        if (df < -1e-4f || df > 1e-4f) {
            rbj_coef(&e->f[k], B[k].t, B[k].c, B[k].s, B[k].inv2q, e->cur[k]);
            e->ant[k] = e->cur[k];
        }
    }

    float lx1 = e->lp_x1, lx2 = e->lp_x2, ly1 = e->lp_y1, ly2 = e->lp_y2;
    for (u32 j = 0; j < n; j++) {
        float x = (float)v[j] * 4.65661287e-10f;
        for (int k = 0; k < 4; k++) {
            bq4_t *q = &e->f[k];
            float y = q->b0 * x + q->b1 * q->x1 + q->b2 * q->x2 - q->a1 * q->y1 - q->a2 * q->y2;
            q->x2 = q->x1; q->x1 = x; q->y2 = q->y1; q->y1 = y;
            x = y;
        }
        float yl = lp[0] * x + lp[1] * lx1 + lp[2] * lx2 - lp[3] * ly1 - lp[4] * ly2;
        lx2 = lx1; lx1 = x; ly2 = ly1; ly1 = yl;
        g += dg;
        float out = joelho_valv(yl * (g * nivel_slot));
        if (out > 0.99999994f) out = 0.99999994f;
        else if (out < -1.0f) out = -1.0f;
        v[j] = (s32)(out * 2147483648.0f);
    }
    e->lp_x1 = lx1; e->lp_x2 = lx2; e->lp_y1 = ly1; e->lp_y2 = ly2;
    e->g_ant = g_novo;
}
