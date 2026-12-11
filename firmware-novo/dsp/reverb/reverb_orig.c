#include "reverb_orig.h"
#include "../../sistema/base/diag_200.h"
#include "../../sistema/base/cb2_proto.h"
#include "../../sistema/base/ram_dsp.h"

/* Desde 10/12 o corpo roda da RAM: entra no blob de ram_dsp.c (e no teste do PC); na flash ficam só as pontes de
 * ram_dsp_ponte.c com os mesmos nomes. CB2_RAMDSP=0 volta ao corpo na flash. */
#if CB2_DSP_CORPO

#ifdef HOST_TEST
#define REV_POOL(e)     ((e)->pool)
#define REV_COMB_INI(e) ((e)->comb_ini)
#define REV_COMB_POS(e) ((e)->comb_pos)
#define REV_ABAFA(e)    ((e)->abafa_est)
#define REV_AP_INI(e)   ((e)->ap_ini)
#define REV_AP_POS(e)   ((e)->ap_pos)
#define REV_PRE_INI(e)  ((e)->pre_ini)
#define REV_PRE_POS(e)  ((e)->pre_pos)
#else
#define REV_POOL(e)     ((uint8_t *)0x008194A0u)
#define REV_COMB_INI(e) ((uint32_t *)0x00819344u)
#define REV_COMB_POS(e) ((int16_t *)0x0081935Cu)
#define REV_ABAFA(e)    ((int32_t *)0x00819488u)
#define REV_AP_INI(e)   ((uint32_t *)0x00819338u)
#define REV_AP_POS(e)   ((int16_t *)0x00819340u)
#define REV_PRE_INI(e)  (*(volatile uint32_t *)0x0081936Cu)
#define REV_PRE_POS(e)  (*(volatile int16_t *)0x00819370u)
#endif

typedef struct {
    int16_t  comb_tam[6];
    int16_t  ap_tam[2];
    int16_t  pre_tam;
    int16_t  damp_base;
    float    comb_g_min;
    float    comb_g_max;
    float    ap_g;
    float    wet_gain;
    float    mod_mult;
} rev_perfil_t;

static const rev_perfil_t REV_PERFIS[5] = {
    /* 0: Room   */ { { 487,  557,  619,  677,  739,  797}, {191, 251}, 120, 140, 0.25f, 0.78f, 0.62f, 1.65f, 0.6f },
    /* 1: Hall   */ { {1193, 1277, 1361, 1433, 1487, 1511}, {347, 449}, 480, 160, 0.35f, 0.90f, 0.70f, 1.85f, 1.0f },
    /* 2: Plate  */ { { 751,  829,  911,  997, 1069, 1151}, {389, 509},  48,  80, 0.30f, 0.89f, 0.75f, 1.90f, 1.0f },
    /* 3: Spring */ { { 521,  593,  661,  743,  811,  883}, {211, 277},  72, 110, 0.28f, 0.84f, 0.68f, 1.80f, 1.2f },
    /* 4: Cloud  */ { {1297, 1367, 1427, 1481, 1543, 1597}, {419, 521}, 580, 210, 0.50f, 0.95f, 0.78f, 2.10f, 1.6f },
};

static inline int16_t rd16(const uint8_t *pool, uint32_t off) { int16_t v; __builtin_memcpy(&v, pool + off, 2); return v; }
static inline void    wr16(uint8_t *pool, uint32_t off, int16_t v) { __builtin_memcpy(pool + off, &v, 2); }
static inline float   rdf(const uint8_t *pool, uint32_t off) { float v; __builtin_memcpy(&v, pool + off, 4); return v; }
static inline void    wrf(uint8_t *pool, uint32_t off, float v) { __builtin_memcpy(pool + off, &v, 4); }

static void zerar_pool_rev(uint8_t *pool)
{
#ifdef HOST_TEST
    for (unsigned i = 0; i < CB2_REV_POOL; i++) pool[i] = 0u;
#else
    uint32_t *p = (uint32_t *)(uintptr_t)pool;
    for (unsigned i = 0; i < CB2_REV_POOL / 4u; i++) p[i] = 0u;
#endif
}

static void montar_pool(cb2_rev_est_t *e, uint8_t tipo, int zerar_pool)
{
    const rev_perfil_t *pf = &REV_PERFIS[tipo];
    uint8_t *pool = REV_POOL(e);
    uint32_t *cini = REV_COMB_INI(e);
    int16_t *cpos = REV_COMB_POS(e);
    int32_t *ab = REV_ABAFA(e);
    uint32_t *aini = REV_AP_INI(e);
    int16_t *apos = REV_AP_POS(e);

    uint32_t acc = 0u;
    for (int k = 0; k < 6; k++) {
        cini[k] = 2u * acc;
        cpos[k] = 0;
        ab[k] = 0;
        acc += (uint32_t)pf->comb_tam[k];
    }
    if (acc & 1u) acc++;
    aini[0] = 2u * acc; apos[0] = 0; acc += 2u * (uint32_t)pf->ap_tam[0];
    aini[1] = 2u * acc; apos[1] = 0; acc += 2u * (uint32_t)pf->ap_tam[1];
    REV_PRE_INI(e) = 2u * acc;
    REV_PRE_POS(e) = 0;

    if (zerar_pool) zerar_pool_rev(pool);
    cb2_biquad_zera(&e->tone_l);
    cb2_biquad_zera(&e->tone_r);
}

static float ap_mod(uint8_t *pool, uint32_t ini, int16_t *pos_p, int tam, float g, float mod_samp, float x)
{
    int p = *pos_p;
    float d = (float)p - ((float)tam - 18.0f + mod_samp);
    while (d < 0.0f) d += (float)tam;
    int i = (int)d;
    float fr = d - (float)i; /* 10/12: fração antes da volta (d arredondado para tam dava fr = tam) */
    if (i >= tam) i %= tam;
    int j = i + 1; if (j >= tam) j = 0;
    float buf_out = (1.0f - fr) * rdf(pool, ini + 4u * (uint32_t)i) + fr * rdf(pool, ini + 4u * (uint32_t)j);
    float vn = x + g * buf_out;
    float y = buf_out - g * vn;
    wrf(pool, ini + 4u * (uint32_t)p, vn);
    if (++p >= tam) p = 0;
    *pos_p = (int16_t)p;
    return y;
}

static int abafar_1x(int32_t *ab_est, int y, int d, int k)
{
    int32_t s = (512 - d) * (y * 32) + d * ab_est[k];
    ab_est[k] = s >> 9;
    int r = s >> 14;
    if (r > 32767) r = 32767;
    else if (r < -32768) r = -32768;
    return r;
}

void cb2_reverb_iniciar(cb2_rev_est_t *e)
{
    zerar_pool_rev(REV_POOL(e));
    for (int i = 0; i < 3; i++) e->dec_est[i] = 0.0f;
    e->ant_l = 0.0f; e->ant_r = 0.0f;
    e->fase_mod = 0.0f;
    e->tone_cur = -1.0f;
    cb2_biquad_identidade(&e->tone_l); cb2_biquad_identidade(&e->tone_r);
    e->tipo_atual = 0xFEu; /* sentinela: pool ja zerado no boot */
    e->est_atual = 0xFEu;
    e->init = 1u;
}

void cb2_reverb_forcar_reinit(cb2_rev_est_t *e)
{
    e->tipo_atual = 0xFFu;
}

void cb2_reverb_processar(
    cb2_rev_est_t *e,
    float *bufL,
    float *bufR,
    int *is_stereo,
    int n,
    int ativo,
    uint8_t tipo,
    uint8_t stereo_on,
    uint8_t decay_100,
    uint8_t mix_100,
    uint8_t tone_100,
    uint8_t mod_100)
{
    if (!e->init) cb2_reverb_iniciar(e);
    if (!ativo) return;
    if (tipo >= CB2_REV_N) tipo = CB2_REV_PLATE;
    stereo_on = stereo_on ? 1u : 0u;
    CB2_TR_DECL(5);   /* só na versão de diagnóstico com CB2_DIAG_TRECHOS: slots 4..8 (diag_200.h) */

    if (e->tipo_atual != tipo || e->est_atual != stereo_on) {
        montar_pool(e, tipo, e->tipo_atual != 0xFEu);
        e->ant_l = 0.0f; e->ant_r = 0.0f;
        e->tipo_atual = tipo;
        e->est_atual = stereo_on;
        e->tone_cur = -1.0f;
    }

    int st_in = *is_stereo;
    if (stereo_on && !st_in) {
        for (int i = 0; i < n; i++) bufR[i] = bufL[i];
        *is_stereo = 1;
        st_in = 1;
    }

    const rev_perfil_t *pf = &REV_PERFIS[tipo];
    float dec_f = cb2_clampf((float)decay_100 * 0.01f, 0.0f, 1.0f);
    float g_comb = pf->comb_g_min + (pf->comb_g_max - pf->comb_g_min) * dec_f;
    int g_q14 = (int)(g_comb * 16384.0f);

    float mix = cb2_clampf((float)mix_100 * 0.01f, 0.0f, 1.0f);
    float seco, molh;
    if (mix <= 0.75f) {
        float t = mix * (1.0f / 0.75f);
        seco = 1.0f - 0.15f * t;
        molh = t * pf->wet_gain;
    } else {
        float t = (mix - 0.75f) * 4.0f;
        seco = 0.85f * (1.0f - t);
        molh = (1.0f + 0.25f * t) * pf->wet_gain;
    }

    float tn = cb2_clampf((float)tone_100 * 0.01f, 0.0f, 1.0f);
    if (cb2_fabsf(tn - e->tone_cur) > 0.005f) {
        e->tone_cur = tn;
        float fc = 1200.0f * cb2_exp2f(tn * 3.17f);
        if (tipo == CB2_REV_SPRING) {
            cb2_rbj_peaking(&e->tone_l, 1800.0f, 1.2f, 4.0f * (0.5f + tn * 0.5f), 24000.0f);
        } else {
            cb2_rbj_lowpass(&e->tone_l, fc, 0.7071f, 24000.0f);
        }
        e->tone_r.b0 = e->tone_l.b0; e->tone_r.b1 = e->tone_l.b1; e->tone_r.b2 = e->tone_l.b2;
        e->tone_r.a1 = e->tone_l.a1; e->tone_r.a2 = e->tone_l.a2;
    }

    int damp = (int)((float)pf->damp_base * (1.25f - 0.65f * tn));
    if (damp < 10) damp = 10;
    if (damp > 440) damp = 440;

    float mod_amp = cb2_clampf((float)mod_100 * 0.01f, 0.0f, 1.0f) * 10.0f * pf->mod_mult;
    if (mod_amp > 14.0f) mod_amp = 14.0f;
    float mod_inc = (tipo == CB2_REV_CLOUD) ? 3.8e-5f : 2.6e-5f;

    uint8_t *pool = REV_POOL(e);
    uint32_t *cini = REV_COMB_INI(e);
    int16_t *cpos = REV_COMB_POS(e);
    int32_t *ab = REV_ABAFA(e);
    uint32_t *aini = REV_AP_INI(e);
    int16_t *apos = REV_AP_POS(e);
    uint32_t pre_ini = REV_PRE_INI(e);
    int16_t pre_pos = REV_PRE_POS(e);

    /* 10/12: copia do perfil para variáveis locais (pilha/registradores, na RAM). Antes o laço relia
     * REV_PERFIS (na flash 0xC5xxxx) ~10 vezes por amostra: comb_tam[6], pre_tam, ap_tam[2] e ap_g.
     * Mesmo resultado bit a bit; só tira leituras de dados da flash do laço quente. */
    int c_tam[6];
    for (int k = 0; k < 6; k++) c_tam[k] = pf->comb_tam[k];
    const int pre_tam = pf->pre_tam;
    const int ap_tam0 = pf->ap_tam[0], ap_tam1 = pf->ap_tam[1];
    const float ap_g = pf->ap_g;

    int half = n >> 1;
    CB2_TR_MARCA(0);
    for (int i = 0; i < half; i++) {
        float v0 = st_in ? (bufL[2 * i] + bufR[2 * i]) * 0.5f : bufL[2 * i];
        float v1 = st_in ? (bufL[2 * i + 1] + bufR[2 * i + 1]) * 0.5f : bufL[2 * i + 1];
        float x_dec = cb2_decimar_par(v0, v1, e->dec_est);

        e->fase_mod += mod_inc;
        if (e->fase_mod >= 1.0f) e->fase_mod -= 1.0f;
        float m_l = cb2_sin_ciclo(e->fase_mod) * mod_amp;
        float m_r = -m_l; /* seno defasado meio ciclo = o L com sinal trocado */

        int x;
        if (pre_tam <= 0) {
            x = cb2_cvt_q15(x_dec * 0.25f);
        } else {
            uint32_t off = pre_ini + 2u * (uint32_t)pre_pos;
            x = rd16(pool, off);
            wr16(pool, off, cb2_cvt_q15(x_dec * 0.25f));
            if (++pre_pos >= pre_tam) pre_pos = 0;
        }

        CB2_TR_MARCA(1);
        int accL = 0, accR = 0;
        for (int k = 0; k < 6; k++) {
            uint32_t off = cini[k] + 2u * (uint32_t)cpos[k];
            int y = rd16(pool, off);
            if (k & 1) accR += (80 * y) >> 7;
            else       accL += (80 * y) >> 7;

            int v = x + ((g_q14 * abafar_1x(ab, y, damp, k)) >> 14);
            if (v > 32767) v = 32767;
            else if (v < -32768) v = -32768;
            wr16(pool, off, (int16_t)v);
            if (++cpos[k] >= c_tam[k]) cpos[k] = 0;
        }

        CB2_TR_MARCA(2);
        if (stereo_on) {
            float sL = cb2_clampf((float)(accL * 2 + x) / 32768.0f, -1.0f, 0.9999f);
            float sR = cb2_clampf((float)(accR * 2 + x) / 32768.0f, -1.0f, 0.9999f);
            sL = ap_mod(pool, aini[0], &apos[0], ap_tam0, ap_g, m_l, sL);
            sR = ap_mod(pool, aini[1], &apos[1], ap_tam1, ap_g, m_r, sR);
            sL = cb2_biquad_step(&e->tone_l, sL);
            sR = cb2_biquad_step(&e->tone_r, sR);
            CB2_TR_MARCA(3);
            float antl = e->ant_l, antr = e->ant_r;
            e->ant_l = sL; e->ant_r = sR;
            bufL[2 * i]     = bufL[2 * i] * seco + ((sL + antl) * 0.5f) * molh;
            bufL[2 * i + 1] = bufL[2 * i + 1] * seco + sL * molh;
            bufR[2 * i]     = bufR[2 * i] * seco + ((sR + antr) * 0.5f) * molh;
            bufR[2 * i + 1] = bufR[2 * i + 1] * seco + sR * molh;
        } else {
            float s = cb2_clampf((float)(accL + accR + x) / 32768.0f, -1.0f, 0.9999f);
            s = ap_mod(pool, aini[0], &apos[0], ap_tam0, ap_g, m_l, s);
            s = ap_mod(pool, aini[1], &apos[1], ap_tam1, ap_g, m_r, s);
            s = cb2_biquad_step(&e->tone_l, s);
            CB2_TR_MARCA(3);
            float ant = e->ant_l;
            e->ant_l = s;
            bufL[2 * i]     = bufL[2 * i] * seco + ((s + ant) * 0.5f) * molh;
            bufL[2 * i + 1] = bufL[2 * i + 1] * seco + s * molh;
            if (st_in) {
                bufR[2 * i]     = bufR[2 * i] * seco + ((s + ant) * 0.5f) * molh;
                bufR[2 * i + 1] = bufR[2 * i + 1] * seco + s * molh;
            }
        }
        CB2_TR_MARCA(4);
    }
    CB2_TR_GRAVAR(4, 5);
    REV_PRE_POS(e) = pre_pos;
}

#endif /* CB2_DSP_CORPO */
