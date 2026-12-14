#include "amp_orig.h"
#ifndef HOST_TEST
#include "../../sistema/base/presets_ext.h"
#include "../../sistema/base/ram_dsp.h"
#include "../../sistema/base/diag_200.h"
#endif
#if !defined(CB2_DIAG_N0)
#define CB2_DIAG_N0 0
#endif

#ifndef CB2_AMP_RAM
#define CB2_AMP_RAM 1
#endif

#if defined(HOST_TEST) || !CB2_AMP_RAM
static float rd_f(const uint8_t *p, int off)
{
    float v;
    __builtin_memcpy(&v, p + off, 4);
    return v;
}

static float passa_alta_20hz(float *st, float x)
{
    float x1 = st[0], x2 = st[1], y1 = st[2], y2 = st[3];
    float s = x2 * 0x1.ff017ap-1f + x1 * (-0x1.ff017ap+0f) + x * 0x1.ff017ap-1f;
    st[0] = x; st[1] = x1;
    float d = y2 * 0x1.fe0376p-1f + y1 * (-0x1.ff013ap+0f);
    st[3] = y1;
    float y = s - d;
    st[2] = y;
    return y;
}

static float biquads5(float x, const uint8_t *c, float *st, int etapas)
{
    for (int k = 0; k < etapas; k++, c += 20, st += 4) {
        float x1 = st[0], x2 = st[1], y1 = st[2], y2 = st[3];
        float y = x * rd_f(c, 0);
        y = y + x1 * rd_f(c, 4);
        y = y + x2 * rd_f(c, 8);
        y = y - y1 * rd_f(c, 12);
        y = y - y2 * rd_f(c, 16);
        st[0] = x; st[1] = x1; st[2] = y; st[3] = y1;
        x = y;
    }
    return x;
}

static float biquads7(float x, const float *c, float *st, int etapas)
{
    for (int k = 0; k < etapas; k++, c += 7, st += 4) {
        float x1 = st[0], x2 = st[1], y1 = st[2], y2 = st[3];
        float y = x * c[0] + x1 * c[1] + x2 * c[2] - y1 * c[3] - y2 * c[4];
        st[0] = x; st[1] = x1; st[2] = y; st[3] = y1;
        x = y;
    }
    return x;
}

static float biquads7b(float x, const uint8_t *c, float *st, int etapas)
{
    for (int k = 0; k < etapas; k++, c += 28, st += 4) {
        float x1 = st[0], x2 = st[1], y1 = st[2], y2 = st[3];
        float y = x * rd_f(c, 0) + x1 * rd_f(c, 4) + x2 * rd_f(c, 8) - y1 * rd_f(c, 12) - y2 * rd_f(c, 16);
        st[0] = x; st[1] = x1; st[2] = y; st[3] = y1;
        x = y;
    }
    return x;
}

static float curva(const cb2_amp_bloco_t *a, float x)
{
    int neg = !(x > 0.0f);
    float t = x * (neg ? -256.0f : 256.0f);
    int i = (int)t;
    float v;
    if (i > 254) {
        v = rd_f(a->b, 0x518);
    } else {
        if (i < 0) i = 0;
        float fr = t - (float)i;
        float c0 = rd_f(a->b, 0x11C + 4 * i);
        float c1 = rd_f(a->b, 0x11C + 4 * (i + 1));
        v = fr * c1 + (1.0f - fr) * c0;
    }
    return neg ? -v : v;
}

static float clipper(float x, float th)
{
    float y;
    const float K = 0.99989998f;
    if (th + 1.0f < x)       y = K;
    else if (th < x)         y = th + (K - th) * cb2_sqrtf(x - th);
    else if (x < -(th + 1.0f)) y = -K;
    else if (x < -th)        y = -th - (K - th) * cb2_sqrtf(-x - th);
    else                     y = x;
    return y * 0.6f;
}
#endif

/* No ARM usamos os proprios buffers do firmware original na RAM (.bss que seria ocioso) */
#ifdef HOST_TEST
#define AMP_FILTRO_POS(e) ((e)->mem.filtro_pos)
#define AMP_FILTRO_DEC(e) ((e)->mem.filtro_dec)
#define AMP_PRE(e)        ((e)->mem.pre)
#define AMP_TONE(e)       ((e)->mem.tone)
#define AMP_TONE_EST(e)   ((e)->mem.tone_est)
#define AMP_FILTRO_ENT(e) ((e)->mem.filtro_ent)
#define AMP_ANT(e)        ((e)->mem.anterior)
#define AMP_HPF(e)        ((e)->mem.hpf)
#else
#define AMP_FILTRO_POS(e) ((float *)0x008172C8u)
#define AMP_FILTRO_DEC(e) ((float *)0x0081736Cu)
#define AMP_PRE(e)        (*(volatile float *)0x0081738Cu)
#define AMP_TONE(e)       ((float *)0x008173C8u)
#define AMP_TONE_EST(e)   ((float *)0x008173A8u)
#define AMP_FILTRO_ENT(e) ((float *)0x00817400u)
#define AMP_ANT(e)        (*(volatile float *)0x008174A0u)
#define AMP_HPF(e)        ((float *)0x008174A8u)
#endif

void cb2_amp_iniciar(cb2_amp_est_t *e)
{
    float *fe = AMP_FILTRO_ENT(e), *fp = AMP_FILTRO_POS(e), *fd = AMP_FILTRO_DEC(e), *te = AMP_TONE_EST(e), *hp = AMP_HPF(e);
    for (int i = 0; i < 40; i++) { fe[i] = 0.0f; fp[i] = 0.0f; }
    for (int i = 0; i < 8; i++)  { fd[i] = 0.0f; te[i] = 0.0f; }
    for (int i = 0; i < 4; i++)  hp[i] = 0.0f;
    AMP_PRE(e) = 0.0f;
    AMP_ANT(e) = 0.0f;
#ifndef HOST_TEST
    *(volatile float *)0x00817390u = 1.0f;
    *(volatile float *)0x008173A4u = 1.0f;
#endif
    for (int i = 0; i < 3; i++) { cb2_biquad_zera(&e->eq[i]); cb2_biquad_identidade(&e->eq[i]); }
    e->bass_cur = -999.0f; e->mid_cur = -999.0f; e->treb_cur = -999.0f;
    e->master_cur = 1.0f;
    e->eq_init = 1u;
    e->amp_type_ant = 0xFFu;
    e->tone_fab_ant = 0xFFu;
}

void cb2_amp_processar(
    const cb2_amp_bloco_t *a,
    const float *tabela_tone_fab,
    cb2_amp_est_t *e,
    float *buf,
    int n,
    int ativo,
    uint8_t amp_type,
    uint8_t gain_100,
    uint8_t bass_100,
    uint8_t mid_100,
    uint8_t treble_100,
    uint8_t master_100,
    uint8_t eq3_on,
    uint8_t tone_fab)
{
    if (!e->eq_init) cb2_amp_iniciar(e);

#if !defined(HOST_TEST) && CB2_AMP_RAM
    typedef float (*fn_hpf_ram_t)(float);
    typedef void  (*fn_amp_ram_t)(float *, int, const void *);
    #define ORIG_HPF_RAM ((fn_hpf_ram_t)0x00832B81u)
    #define ORIG_AMP_RAM ((fn_amp_ram_t)0x008328F1u)

    if (ativo && a) {
        if (e->amp_type_ant != amp_type) {
            e->amp_type_ant = amp_type;
            float *fe = AMP_FILTRO_ENT(e), *fp = AMP_FILTRO_POS(e), *fd = AMP_FILTRO_DEC(e);
            for (int i = 0; i < 40; i++) { fe[i] = 0.0f; fp[i] = 0.0f; }
            for (int i = 0; i < 8; i++)  fd[i] = 0.0f;
            *(volatile float *)0x00817390u = 1.0f;
            *(volatile float *)0x008173A4u = 1.0f;
        }

        uint8_t *ab = (uint8_t *)(uintptr_t)a;
        /* 13/12: byte 0 = 0 parado, 1 = carregar o modelo (a fábrica põe 1 ao trocar de amp), 2 = processar. Antes
         * gravava 2 a cada bloco e apagava o 1: o tipo de amp nunca trocava. Agora só liga o que está parado. */
        if (ab[0] == 0u) ab[0] = 2u;
        if (gain_100 > 100u) gain_100 = 100u;
        ab[1] = (uint8_t)((gain_100 * 7u + 50u) / 100u);

        if (eq3_on) {
            if (e->tone_fab_ant != 0xFEu) {
                e->tone_fab_ant = 0xFEu;
                float *tone_dst = AMP_TONE(e);
                float *te = AMP_TONE_EST(e);
                for (int k = 0; k < 14; k++) tone_dst[k] = 0.0f;
                tone_dst[0] = 1.0f;
                tone_dst[7] = 1.0f;
                for (int k = 0; k < 8; k++) te[k] = 0.0f;
            }
            if (bass_100 > 100u) bass_100 = 100u;
            if (mid_100 > 100u) mid_100 = 100u;
            if (treble_100 > 100u) treble_100 = 100u;
            float db_b = ((float)bass_100 - 50.0f) * 0.24f;
            float db_m = ((float)mid_100 - 50.0f) * 0.24f;
            float db_t = ((float)treble_100 - 50.0f) * 0.24f;
            if (cb2_fabsf(db_b - e->bass_cur) > 0.05f) {
                e->bass_cur = db_b;
                cb2_rbj_lowshelf(&e->eq[0], 120.0f, 0.70710678f, db_b, 48000.0f);
            }
            if (cb2_fabsf(db_m - e->mid_cur) > 0.05f) {
                e->mid_cur = db_m;
                cb2_rbj_peaking(&e->eq[1], 750.0f, 0.9f, db_m, 48000.0f);
            }
            if (cb2_fabsf(db_t - e->treb_cur) > 0.05f) {
                e->treb_cur = db_t;
                cb2_rbj_highshelf(&e->eq[2], 3000.0f, 0.70710678f, db_t, 48000.0f);
            }
        } else {
            if (tone_fab > 15u) tone_fab = 15u;
            if (e->tone_fab_ant != tone_fab) {
                e->tone_fab_ant = tone_fab;
                const float *tab = tabela_tone_fab ? tabela_tone_fab : (const float *)0x00C488C0u;
                float *tone_dst = AMP_TONE(e);
                const float *src = tab + (15 - (int)tone_fab) * 14;
                for (int k = 0; k < 14; k++) tone_dst[k] = src[k];
            }
        }
    }

    /* 13/12 (548CA9EF): o Amp roda aqui, na flash, com o mutex pego (como no 6D35BE7F, AMP 430 us). O caminho pelo blob
     * (pedido 4, AMP_FULL) foi retirado: o blob deixou de tratá-lo e o Amp ficou mudo no pedal. */
#if CB2_DIAG_N0
    uint32_t td0 = cb2_diag_us();
#endif
    for (int i = 0; i < n; i++) buf[i] = ORIG_HPF_RAM(buf[i]);
#if CB2_DIAG_N0
    uint32_t td1 = cb2_diag_us();
    cb2_diag_par16(&cb2_diag()->n13_conv_max, td1 - td0);
#endif
    if (!ativo || !a) return;

    /* com 1 o Amp salta para a flash 0xC13BF8 (carrega o modelo e põe 2): roda com o mutex pego; senão solta o mutex */
    if (*(const volatile uint8_t *)a == 1u) ORIG_AMP_RAM(buf, n, a);
    else cb2_xip_call_ram3((void (*)(void *, int, const void *))ORIG_AMP_RAM, buf, n, a);
#if CB2_DIAG_N0
    uint32_t td2 = cb2_diag_us();
    cb2_diag_par16(&cb2_diag()->n13_conv_ult, td2 - td1);
#endif

    if (master_100 > 100u) master_100 = 100u;
    float mdb = (master_100 <= 50u) ? ((float)master_100 - 50.0f) * 0.48f : ((float)master_100 - 50.0f) * 0.24f;
    float m_alvo = cb2_db_lin(mdb);
    float m0 = e->master_cur;
    float m1 = m0 + 0.25f * (m_alvo - m0);
    if (cb2_fabsf(m_alvo - m1) < 1e-4f) m1 = m_alvo;
    float dm = (n > 0) ? (m1 - m0) / (float)n : 0.0f;
    float mg = m0;

    for (int i = 0; i < n; i++) {
        float y = buf[i];
        if (eq3_on) {
            y = cb2_biquad_step(&e->eq[0], y);
            y = cb2_biquad_step(&e->eq[1], y);
            y = cb2_biquad_step(&e->eq[2], y);
        }
        mg += dm;
        y *= mg;
        float ay = cb2_fabsf(y);
        if (ay > 0.90f) {
            float ex = ay - 0.90f;
            float s = 0.90f + 0.0999f * (ex / (0.10f + ex));
            y = (y < 0.0f) ? -s : s;
        }
        buf[i] = y;
    }
    e->master_cur = m1;
#if CB2_DIAG_N0
    cb2_diag_par16(&cb2_diag()->amp_ram, cb2_diag_us() - td2);
#endif
    return;
#else
    float *hpf_st = AMP_HPF(e);
    for (int i = 0; i < n; i++) buf[i] = passa_alta_20hz(hpf_st, buf[i]);
    if (!ativo || !a) return;

    if (e->amp_type_ant != amp_type) {
        e->amp_type_ant = amp_type;
        float *fe = AMP_FILTRO_ENT(e), *fp = AMP_FILTRO_POS(e), *fd = AMP_FILTRO_DEC(e);
        for (int i = 0; i < 40; i++) { fe[i] = 0.0f; fp[i] = 0.0f; }
        for (int i = 0; i < 8; i++)  fd[i] = 0.0f;
    }

    /* Gain continuo 0..100 interpolado entre as 8 posicoes (0..7) do bloco original */
    if (gain_100 > 100u) gain_100 = 100u;
    float gpos = (float)gain_100 * 0.07f;
    int gi = (int)gpos;
    if (gi > 6) gi = 6;
    float gf = gpos - (float)gi;
    float mult = rd_f(a->b, 0x118);
    float pre0 = rd_f(a->b, 0x0C + 4 * gi);
    float pre1 = rd_f(a->b, 0x0C + 4 * (gi + 1));
    float alvo_pre = ((1.0f - gf) * pre0 + gf * pre1) * mult;
    float pos0 = rd_f(a->b, 0x2C + 4 * gi);
    float pos1 = rd_f(a->b, 0x2C + 4 * (gi + 1));
    float pos = (1.0f - gf) * pos0 + gf * pos1;

    float out_lvl = rd_f(a->b, 0x5E4);
    float mix_p = rd_f(a->b, 0x620);
    float mix_o = rd_f(a->b, 0x624);
    float clip_th = rd_f(a->b, 0x628);

    /* Atualiza EQ3 ou Tone de fabrica */
    if (eq3_on) {
        if (bass_100 > 100u) bass_100 = 100u;
        if (mid_100 > 100u) mid_100 = 100u;
        if (treble_100 > 100u) treble_100 = 100u;
        float db_b = ((float)bass_100 - 50.0f) * 0.24f;
        float db_m = ((float)mid_100 - 50.0f) * 0.24f;
        float db_t = ((float)treble_100 - 50.0f) * 0.24f;
        if (cb2_fabsf(db_b - e->bass_cur) > 0.05f) {
            e->bass_cur = db_b;
            cb2_rbj_lowshelf(&e->eq[0], 120.0f, 0.70710678f, db_b, 48000.0f);
        }
        if (cb2_fabsf(db_m - e->mid_cur) > 0.05f) {
            e->mid_cur = db_m;
            cb2_rbj_peaking(&e->eq[1], 750.0f, 0.9f, db_m, 48000.0f);
        }
        if (cb2_fabsf(db_t - e->treb_cur) > 0.05f) {
            e->treb_cur = db_t;
            cb2_rbj_highshelf(&e->eq[2], 3000.0f, 0.70710678f, db_t, 48000.0f);
        }
    } else {
        if (tone_fab > 15u) tone_fab = 15u;
        if (e->tone_fab_ant != tone_fab) {
            e->tone_fab_ant = tone_fab;
#ifndef HOST_TEST
            const float *tab = tabela_tone_fab ? tabela_tone_fab : (const float *)0x00C488C0u;
#else
            const float *tab = tabela_tone_fab;
#endif
            float *tone_dst = AMP_TONE(e);
            if (tab) {
                const float *src = tab + (15 - (int)tone_fab) * 14;
                for (int k = 0; k < 14; k++) tone_dst[k] = src[k];
            } else {
                for (int k = 0; k < 14; k++) tone_dst[k] = 0.0f;
                tone_dst[0] = 1.0f; tone_dst[7] = 1.0f;
            }
        }
    }

    /* Master do bloco Amp: 0..100 -> -24..+12 dB (50 = 0 dB) */
    if (master_100 > 100u) master_100 = 100u;
    float mdb = (master_100 <= 50u) ? ((float)master_100 - 50.0f) * 0.48f : ((float)master_100 - 50.0f) * 0.24f;
    float m_alvo = cb2_db_lin(mdb);
    float m0 = e->master_cur;
    float m1 = m0 + 0.25f * (m_alvo - m0);
    if (cb2_fabsf(m_alvo - m1) < 1e-4f) m1 = m_alvo;
    float dm = (n > 0) ? (m1 - m0) / (float)n : 0.0f;
    float mg = m0;

    float *fe = AMP_FILTRO_ENT(e), *fp = AMP_FILTRO_POS(e), *fd = AMP_FILTRO_DEC(e), *te = AMP_TONE_EST(e), *td = AMP_TONE(e);
    float pre_cur = AMP_PRE(e);
    float ant = AMP_ANT(e);

    for (int i = 0; i < n; i++) {
        float x = buf[i];
        float sub[2] = { ant, (ant + x) * 0.5f };
        ant = x;
        if (pre_cur < alvo_pre) {
            pre_cur += 0x1.0624dep-9f;
            if (pre_cur > alvo_pre) pre_cur = alvo_pre;
        } else if (pre_cur > alvo_pre) {
            pre_cur -= 0x1.0624dep-9f;
            if (pre_cur < alvo_pre) pre_cur = alvo_pre;
        }
        for (int k = 0; k < 2; k++) {
            float v = sub[k] * pre_cur;
            v = biquads5(v, a->b + 0x50, fe, 10);
            v = curva(a, v) * pos;
            v = biquads5(v, a->b + 0x51C, fp, 10);
            sub[k] = out_lvl * v;
        }
        float y = (sub[0] + sub[1]) * 0.5f;
        y = biquads7b(y, a->b + 0x5E8, fd, 2);
        if (eq3_on) {
            y = cb2_biquad_step(&e->eq[0], y);
            y = cb2_biquad_step(&e->eq[1], y);
            y = cb2_biquad_step(&e->eq[2], y);
        } else {
            y = biquads7(y, td, te, 2);
        }
        y = x * mix_o + y * mix_p;
        y = clipper(y, clip_th);
        mg += dm;
        y *= mg;
        /* Joelho suave em 0.90 */
        float ay = cb2_fabsf(y);
        if (ay > 0.90f) {
            float ex = ay - 0.90f;
            float s = 0.90f + 0.0999f * (ex / (0.10f + ex));
            y = (y < 0.0f) ? -s : s;
        }
        buf[i] = y;
    }
    AMP_PRE(e) = pre_cur;
    AMP_ANT(e) = ant;
    e->master_cur = m1;
#endif
}
