/* EQ de 4 bandas (Bass, Middle, Treble, Presence) + Master por preset nos slots 2-9 a 48 kHz, sem libm.
 * Compartilha bytes 13-15 com o Twin: nibbles 0..14 (7 = 0 dB, +-12 dB), bits 16-19 = Master (0 = neutro; 1..15 = indice 0..14,
 * 7 = 0 dB, +-16 dB), bits 20-22 = banda do Tone (0..3 = EQ, 4 = Master), bit 23 = ativo.
 * O Master atua depois do EQ, com joelho suave acima de 0,9 (sem corte seco). Presence continua sendo um shelf de 4,5 kHz:
 * o Presence como realimentacao do power amp so existe nos perfis completos (Twin). */
#include "twin104.h"

#define KNOB_CRU   ((volatile u8 *)0x0080CB04u)
#define PRESET_IDX (*(volatile u8 *)0x0080CB12u)
#define MODO_PEDAL (*(volatile u8 *)0x0080CB13u)
#define APLICADO   ((volatile u8 *)0x0080CB14u)
#define LIVE       ((volatile u8 *)0x0080CB74u)
#define BANCO      ((volatile u8 *)0x0080CBB8u)
#define TONE_RAM   ((volatile u32 *)0x008173C8u)   /* 2 biquads x 7 floats = 14 u32 */
#define TONE_TAB   ((const u32 *)0x00C488C0u)      /* 16 linhas x 14 u32; indice = 15 - tone */

int eq4_ler_alvo(float db[4], float *master_db)
{
    const volatile u8 *pr = 0;
    if (MODO_PEDAL == 0u) pr = LIVE;
    else if (MODO_PEDAL == 1u && PRESET_IDX < 3u) pr = BANCO + 16u * PRESET_IDX;
    if (!pr) return 0;

    u32 x = (u32)pr[13] | ((u32)pr[14] << 8) | ((u32)pr[15] << 16);
    if ((x & (1u << 23)) == 0u) return 0;

    for (u32 k = 0; k < 4u; k++) {
        u32 v = (x >> (4u * k)) & 15u;
        if (v > 14u) v = 14u;
        db[k] = ((float)(int)v - 7.0f) * (12.0f / 7.0f);
    }
    u32 ms = (x >> 16) & 15u;
    *master_db = (ms == 0u) ? 0.0f : ((float)(int)(ms - 1u) - 7.0f) * MASTER_DB_PASSO;
    u32 b = (x >> 20) & 7u;
    if (b > 4u) b = 2u;
    if (MODO_PEDAL == 0u && (KNOB_CRU[2] >> 3) == (pr[2] & 15u)) {
        float k = (float)KNOB_CRU[2] * (1.0f / 127.0f) - 0.5f;
        if (b == 4u) *master_db = k * (2.0f * MASTER_DB_MAX);
        else db[b] = k * 24.0f;
    }
    return 1;
}

void eq4_restaurar_tone_fabrica(void)
{
    const u32 *src = TONE_TAB + (15u - (APLICADO[2] & 15u)) * 14u;
    for (u32 i = 0; i < 14u; i++) TONE_RAM[i] = src[i];
}

void eq4_aplanar_tone_fabrica(void)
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

static float joelho(float y)
{
    float a = y < 0.0f ? -y : y;
    if (a <= 0.9f) return y;
    float t = (a - 0.9f) * 10.0f;
    float o = 0.9f + 0.1f * t / (1.0f + t);
    return y < 0.0f ? -o : o;
}

void eq4_executar(eq4m_t *e, int reiniciar, const float alvo[4], float master_db, s32 *v, u32 n)
{
    /* Constantes pre-calculadas para fs = 48000 Hz: 120 Hz (S=1), 750 Hz (Q=0.9), 2200 Hz (Q=0.8), 4500 Hz (S=1) */
    static const struct { int t; float c, s, inv2q; } B[4] = {
        { 1, 0.99987663f, 0.01570732f, 0.0f },
        { 0, 0.99518473f, 0.09801714f, 0.55555556f },
        { 0, 0.95881973f, 0.28401534f, 0.625f },
        { 2, 0.83146961f, 0.55557023f, 0.0f },
    };
    if (reiniciar) {
        u8 *z = (u8 *)e;
        for (u32 i = 0; i < sizeof(*e); i++) z[i] = 0u;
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
    for (int k = 0; k < 4; k++) {
        e->alvo[k] = alvo[k];
        if (!reiniciar) e->cur[k] = e->alvo[k] + 0.875f * (e->cur[k] - e->alvo[k]);
        float df = e->cur[k] - e->ant[k];
        if (df < -1e-4f || df > 1e-4f) {
            rbj_coef(&e->f[k], B[k].t, B[k].c, B[k].s, B[k].inv2q, e->cur[k]);
            e->ant[k] = e->cur[k];
        }
    }
    for (u32 j = 0; j < n; j++) {
        float x = (float)v[j] * 4.65661287e-10f;
        for (int k = 0; k < 4; k++) {
            bq4_t *q = &e->f[k];
            float y = q->b0 * x + q->b1 * q->x1 + q->b2 * q->x2 - q->a1 * q->y1 - q->a2 * q->y2;
            q->x2 = q->x1; q->x1 = x; q->y2 = q->y1; q->y1 = y;
            x = y;
        }
        g += dg;
        x = joelho(x * g);
        if (x > 0.99999994f) x = 0.99999994f;
        else if (x < -1.0f) x = -1.0f;
        v[j] = (s32)(x * 2147483648.0f);
    }
    e->g_ant = g_novo;
}
