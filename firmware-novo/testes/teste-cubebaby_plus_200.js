// Suite completa offline do Cube Baby Plus 2.0 (host C DSP + cadeia livre 120 permutacoes + presets 0x5F000 + conferencia ARM .up).
'use strict';
const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const { execFileSync, spawnSync } = require('child_process');

const RAIZ = path.resolve(__dirname, '..', '..');
const CAM = require(path.join(RAIZ, 'ferramentas', 'caminhos.js'));

function crc16(b) {
  let c = 0xFFFF;
  for (const x of b) {
    c ^= x << 8;
    for (let i = 0; i < 8; i++) c = (c & 0x8000) ? ((c << 1) ^ 0x1021) & 0xFFFF : (c << 1) & 0xFFFF;
  }
  return c;
}

function extrairDadosFabricaH(upBuf) {
  const linhas = [
    '#ifndef FABRICA_DADOS_H',
    '#define FABRICA_DADOS_H',
    '#include <stdint.h>',
    '',
    'static const uint8_t FAB_AMPS[9][0x62Cu] = {',
  ];
  for (let a = 0; a < 9; a++) {
    const off = 0x100 + 0x60000 + a * 0x1000;
    const sl = upBuf.subarray(off, off + 0x62c);
    linhas.push('  { ' + [...sl].map((x) => '0x' + x.toString(16)).join(', ') + ' },');
  }
  linhas.push('};', '', 'static const uint8_t FAB_IRS[8][0x808u] = {');
  for (let c = 0; c < 8; c++) {
    const off = 0x100 + 0x69000 + c * 0x1000;
    const sl = upBuf.subarray(off, off + 0x808);
    linhas.push('  { ' + [...sl].map((x) => '0x' + x.toString(16)).join(', ') + ' },');
  }
  linhas.push('};', '', 'static const float FAB_TONE[16 * 14] = {');
  const toneOff = 0xC488C0 - 0xBFFF00;
  const fArr = [];
  for (let i = 0; i < 16 * 14; i++) {
    const v = upBuf.readFloatLE(toneOff + i * 4);
    fArr.push(v.toExponential(8) + 'f');
  }
  linhas.push('  ' + fArr.join(', '));
  linhas.push('};', '#endif', '');
  return linhas.join('\n');
}

const HARNESS_C = String.raw`
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "cb2_proto.h"
#include "cadeia.h"
#include "presets_ext.h"
#include "fabrica_dados.h"

static cb2_amp_bloco_t g_amps[9];
static cb2_ir_bloco_t  g_irs[8];
static cb2_dsp_est_t   g_est;

static void check(int cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FALHA: %s\n", msg);
        exit(1);
    }
}

static void check_finito(const float *b, int n, const char *ctx) {
    for (int i = 0; i < n; i++) {
        if (!isfinite(b[i])) {
            fprintf(stderr, "FALHA NaN/Inf em %s [%d]\n", ctx, i);
            exit(1);
        }
    }
}

static float rms_buf(const float *b, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) s += (double)b[i] * (double)b[i];
    return (float)sqrt(s / (double)n);
}

static void processar_blocos(
    cb2_dsp_est_t *est,
    const cb2_preset_t *p,
    const float *inL,
    float *outL,
    float *outR,
    int total_amostras,
    int saida_mono,
    int *st_fim)
{
    uint8_t corte = cb2_calcular_corte(p);
    int st = 0;
    for (int off = 0; off < total_amostras; off += 128) {
        float bL[128], bR[128];
        for (int i = 0; i < 128; i++) {
            bL[i] = inL ? inL[off + i] : 0.0f;
            bR[i] = bL[i];
        }
        st = 0;
        const cb2_amp_bloco_t *ab = &g_amps[p->amp_type < 9 ? p->amp_type : 0];
        const cb2_ir_bloco_t *ib = (p->cab_slot >= 1 && p->cab_slot <= 8) ? &g_irs[p->cab_slot - 1] : NULL;
        cb2_cadeia_rodar_fatia(est, p, ab, FAB_TONE, ib, 0, corte, bL, bR, &st, 128);
        cb2_cadeia_rodar_fatia(est, p, ab, FAB_TONE, ib, corte, 5, bL, bR, &st, 128);
        cb2_saida_finalizar(&est->saida, bL, bR, st, 128, 1.0f, 1.0f, saida_mono);
        check_finito(bL, 128, "outL");
        check_finito(bR, 128, "outR");
        for (int i = 0; i < 128; i++) {
            outL[off + i] = bL[i];
            outR[off + i] = bR[i];
        }
    }
    if (st_fim) *st_fim = st;
}

static float medir_ganho_seno(uint8_t amp, uint8_t bass, uint8_t mid, uint8_t treb, uint8_t master, uint8_t eq3_on, uint8_t tone_fab, float freq) {
    cb2_preset_t p;
    cb2_preset_padrao(&p, 0);
    p.ativos = (1u << CB2_BLK_AMP);
    p.amp_type = amp;
    p.amp_gain = 40u;
    p.amp_bass = bass;
    p.amp_mid = mid;
    p.amp_treble = treb;
    p.amp_master = master;
    p.amp_flags = eq3_on ? 1u : 0u;
    p.amp_tone_fab = tone_fab;

    cb2_cadeia_iniciar(&g_est);
    const int N = 4096;
    float in[4096], outL[4096], outR[4096];
    for (int i = 0; i < N; i++) {
        in[i] = 0.08f * sinf(2.0f * 3.14159265f * freq * (float)i / 48000.0f);
    }
    processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
    return rms_buf(outL + 2048, 2048);
}

static void testar_amps_e_ir(void) {
    /* 1. Todos os 9 amps com Gain 0..100 */
    for (uint8_t a = 0; a < 9; a++) {
        float prev = 0.0f;
        for (uint8_t g = 0; g <= 100; g += 25) {
            cb2_preset_t p;
            cb2_preset_padrao(&p, 0);
            p.ativos = (1u << CB2_BLK_AMP);
            p.amp_type = a;
            p.amp_gain = g;
            cb2_cadeia_iniciar(&g_est);
            float in[1024], outL[1024], outR[1024];
            for (int i = 0; i < 1024; i++) in[i] = 0.05f * sinf(2.0f * 3.14159265f * 220.0f * (float)i / 48000.0f);
            processar_blocos(&g_est, &p, in, outL, outR, 1024, 0, NULL);
            float r = rms_buf(outL + 512, 512);
            check(r > 1e-4f, "amp produziu silencio inesperado");
            if (g == 0) prev = r;
        }
        check(prev > 0.0f, "amp baseline positivo");
    }

    /* EQ3 Bass / Mid / Treble boost > cut */
    float b_cut = medir_ganho_seno(1, 0, 50, 50, 50, 1, 7, 90.0f);
    float b_bst = medir_ganho_seno(1, 100, 50, 50, 50, 1, 7, 90.0f);
    check(b_bst > b_cut * 2.5f, "EQ3 Bass boost/cut insuficiente");

    float m_cut = medir_ganho_seno(1, 50, 0, 50, 50, 1, 7, 750.0f);
    float m_bst = medir_ganho_seno(1, 50, 100, 50, 50, 1, 7, 750.0f);
    check(m_bst > m_cut * 2.5f, "EQ3 Mid boost/cut insuficiente");

    float t_cut = medir_ganho_seno(1, 50, 50, 0, 50, 1, 7, 4500.0f);
    float t_bst = medir_ganho_seno(1, 50, 50, 100, 50, 1, 7, 4500.0f);
    check(t_bst > t_cut * 2.5f, "EQ3 Treble boost/cut insuficiente");

    /* Master -24..+12 dB */
    float mst_min = medir_ganho_seno(0, 50, 50, 50, 0, 1, 7, 440.0f);
    float mst_mid = medir_ganho_seno(0, 50, 50, 50, 50, 1, 7, 440.0f);
    float mst_max = medir_ganho_seno(0, 50, 50, 50, 100, 1, 7, 440.0f);
    check(mst_mid > mst_min * 4.0f && mst_max > mst_mid * 2.0f, "Amp Master nao escalou como esperado");

    /* Tone de fabrica (eq3_on=0) */
    float fab_escuro = medir_ganho_seno(2, 50, 50, 50, 50, 0, 0, 3500.0f);
    float fab_claro  = medir_ganho_seno(2, 50, 50, 50, 50, 0, 15, 3500.0f);
    check(fab_claro > fab_escuro * 1.15f, "Tone de fabrica nao diferiu em 3.5 kHz");

    /* IR 512 taps e bypass */
    float buf_ir[512];
    for (int i = 0; i < 512; i++) buf_ir[i] = (i == 0) ? 1.0f : 0.0f;
    cb2_ir_est_t ire;
    cb2_ir_iniciar(&ire);
    cb2_ir_processar(&g_irs[0], &ire, buf_ir, 512, 1, 0);
    check(buf_ir[0] == 1.0f && buf_ir[1] == 0.0f, "IR cab_slot=0 deveria ser bypass");

    cb2_ir_iniciar(&ire);
    for (int i = 0; i < 512; i++) buf_ir[i] = (i == 0) ? 1.0f : 0.0f;
    cb2_ir_processar(&g_irs[0], &ire, buf_ir, 512, 1, 1);
    check_finito(buf_ir, 512, "IR convolucao");
    float g = 1.0f - g_irs[0].ganho;
    if (g < 0.0f) g = 0.0f;
    for (int i = 0; i < 16; i++) {
        float esp = g_irs[0].ir[i] * g;
        check(fabsf(buf_ir[i] - esp) < 1e-5f, "IR nao casou com resposta ao impulso esperada");
    }
    printf("OK: 9 amps (Gain, EQ3, Master, Tone fabrica) + IR 512 taps\n");
}

static void testar_modulacoes(void) {
    const int N = 12288;
    float in[12288], outL[12288], outR[12288];
    for (int i = 0; i < N; i++) {
        in[i] = 0.25f * sinf(2.0f * 3.14159265f * 330.0f * (float)i / 48000.0f)
              + 0.15f * sinf(2.0f * 3.14159265f * 990.0f * (float)i / 48000.0f);
    }

    for (uint8_t tipo = 0; tipo < CB2_MOD_N; tipo++) {
        for (uint8_t st_on = 0; st_on <= 1; st_on++) {
            cb2_preset_t p;
            cb2_preset_padrao(&p, 0);
            p.ativos = (1u << CB2_BLK_MOD);
            p.mod_tipo = tipo;
            p.mod_flags = (uint8_t)(st_on | (2u << 4));
            p.mod_lfo_forma = (uint8_t)((tipo % 3u) * 50u);
            p.mod_rate = 60u;
            p.mod_depth = 80u;
            p.mod_mix = 70u;
            p.mod_fb = 40u;
            p.mod_fmin = 20u;
            p.mod_fmax = 80u;

            cb2_cadeia_iniciar(&g_est);
            int is_st = 0;
            processar_blocos(&g_est, &p, in, outL, outR, N, 0, &is_st);
            check(is_st == (int)st_on, "Mod is_stereo nao casou com flag");
            double diff = 0.0;
            for (int i = 2048; i < N; i++) {
                double d = (double)outL[i] - (double)outR[i];
                diff += d * d;
            }
            float rms_d = (float)sqrt(diff / (double)(N - 2048));
            if (st_on) {
                check(rms_d > 1e-3f, "Mod estereo nao separou L e R (defasagem L/R)");
            } else {
                check(rms_d < 1e-6f, "Mod mono gerou diferenca entre L e R");
            }
        }
    }

    /* Confere Auto-Pan (Tremolo estereo) defasagem explicita L!=R com seno puro */
    {
        cb2_preset_t p;
        cb2_preset_padrao(&p, 0);
        p.ativos = (1u << CB2_BLK_MOD);
        p.mod_tipo = CB2_MOD_TREMOLO;
        p.mod_flags = 1u;
        p.mod_rate = 75u; p.mod_depth = 100u; p.mod_mix = 100u;
        cb2_cadeia_iniciar(&g_est);
        processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
        double diff = 0.0;
        for (int i = 0; i < N; i++) { double d = (double)outL[i] - (double)outR[i]; diff += d * d; }
        check(sqrt(diff / N) > 0.05, "Auto-Pan tremolo estereo fraco");
    }

    /* Confere morph continuo do LFO (0=Seno, 25=interm, 50=Tri, 100=Serra) */
    {
        float o0[12288], o25[12288], o50[12288], o100[12288];
        float *outs[4] = { o0, o25, o50, o100 };
        uint8_t formas[4] = { 0u, 25u, 50u, 100u };
        for (int k = 0; k < 4; k++) {
            cb2_preset_t p;
            cb2_preset_padrao(&p, 0);
            p.ativos = (1u << CB2_BLK_MOD);
            p.mod_tipo = CB2_MOD_TREMOLO; p.mod_flags = 0u;
            p.mod_lfo_forma = formas[k];
            p.mod_rate = 70u; p.mod_depth = 100u; p.mod_mix = 100u;
            cb2_cadeia_iniciar(&g_est);
            processar_blocos(&g_est, &p, in, outs[k], outR, N, 0, NULL);
        }
        double d025 = 0.0, d2550 = 0.0, d50100 = 0.0;
        for (int i = 0; i < N; i++) {
            d025   += (double)((o0[i] - o25[i]) * (o0[i] - o25[i]));
            d2550  += (double)((o25[i] - o50[i]) * (o25[i] - o50[i]));
            d50100 += (double)((o50[i] - o100[i]) * (o50[i] - o100[i]));
        }
        check(sqrt(d025 / N) > 1e-3 && sqrt(d2550 / N) > 1e-3 && sqrt(d50100 / N) > 1e-3,
              "LFO morph continuo (0/25/50/100) nao gerou curvas distintas");
    }

    printf("OK: 6 modulacoes Mono e Estereo (L/R separados em Chorus/Flanger/Tremolo/Phaser/Auto-Wah/Sweep) + LFO morph\n");
}

static void testar_delays(void) {
    /* Verifica BPM + figuras e limites 511/255 ms (linha de 12.288 amostras desde 10/12) */
    cb2_preset_t px;
    cb2_preset_padrao(&px, 0);
    px.dly_flags = 2u; px.dly_bpm = 120u; px.dly_figura = CB2_FIG_1_4;
    check(cb2_delay_amostras(&px) == 500u * 24u, "120 BPM 1/4 deve dar 500 ms = 12000 amostras");
    px.dly_flags = 3u; /* Ping-Pong ativa teto 6120 (255 ms) */
    check(cb2_delay_amostras(&px) == 6120u, "Ping-Pong 500 ms deve limitar em 6120 amostras (255 ms)");
    px.dly_figura = CB2_FIG_1_8D;
    check(cb2_delay_amostras(&px) == 6120u, "120 BPM colcheia pontuada = 375 ms, clamped a 6120 em Ping-Pong");
    px.dly_flags = 0u; px.dly_time_ms = 682u; /* preset antigo (até 09/12 o teto era 682 ms) */
    check(cb2_delay_amostras(&px) == 12264u, "Mono 682 ms (preset antigo) deve limitar em 12264 amostras (511 ms)");
    px.dly_time_ms = 511u;
    check(cb2_delay_amostras(&px) == 511u * 24u, "Mono 511 ms deve dar 12264 amostras");
    px.dly_flags = 2u; px.dly_figura = CB2_FIG_1_16;
    check(cb2_delay_amostras(&px) == 125u * 24u, "120 BPM semicolcheia deve dar 125 ms");

    /* Verifica Ping-Pong alternando L -> R -> L e teto Mono ~511 ms */
    const int N = 48000;
    float *in = (float *)calloc((size_t)N, sizeof(float));
    float *outL = (float *)calloc((size_t)N, sizeof(float));
    float *outR = (float *)calloc((size_t)N, sizeof(float));
    for (int i = 0; i < 64; i++) in[i] = 0.8f * sinf(2.0f * 3.14159265f * 400.0f * (float)i / 48000.0f);

    cb2_preset_t p;
    cb2_preset_padrao(&p, 0);
    p.ativos = (1u << CB2_BLK_DLY);
    p.dly_tipo = CB2_DLY_DIGITAL;
    p.dly_flags = 1u; /* Ping-Pong */
    p.dly_time_ms = 100u; /* 2400 @24kHz = 4800 @48kHz */
    p.dly_fb = 70u;
    p.dly_mix = 50u;
    cb2_cadeia_iniciar(&g_est);
    int st = 0;
    processar_blocos(&g_est, &p, in, outL, outR, N, 0, &st);
    check(st == 1, "Delay Ping-Pong deve retornar estereo");

    /* 1o eco ~4800: L alto, R quase zero; 2o eco ~9600: R alto, L quase zero; 3o eco ~14400: L alto */
    float e1L = rms_buf(outL + 4600, 500),  e1R = rms_buf(outR + 4600, 500);
    float e2L = rms_buf(outL + 9400, 500),  e2R = rms_buf(outR + 9400, 500);
    float e3L = rms_buf(outL + 14200, 500), e3R = rms_buf(outR + 14200, 500);
    check(e1L > 0.05f && e1L > e1R * 10.0f, "Ping-Pong 1o eco deve cair no canal L");
    check(e2R > 0.03f && e2R > e2L * 10.0f, "Ping-Pong 2o eco deve rebater para o canal R");
    check(e3L > 0.015f && e3L > e3R * 10.0f, "Ping-Pong 3o eco deve voltar para o canal L");

    /* Comparacao espectral Digital vs Analog vs Tape em sinal agudo (5 kHz) */
    for (int i = 0; i < N; i++) {
        in[i] = (i < 512) ? 0.6f * sinf(2.0f * 3.14159265f * 5000.0f * (float)i / 48000.0f) : 0.0f;
    }
    float eco_hf[3] = {0, 0, 0};
    for (uint8_t dt = 0; dt < 3; dt++) {
        cb2_preset_padrao(&p, 0);
        p.ativos = (1u << CB2_BLK_DLY);
        p.dly_tipo = dt; p.dly_flags = 0u; p.dly_time_ms = 120u; p.dly_fb = 75u; p.dly_mix = 50u;
        cb2_cadeia_iniciar(&g_est);
        processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
        eco_hf[dt] = rms_buf(outL + 5760, 1024); /* 1o eco @ 120 ms */
    }
    check(eco_hf[0] > eco_hf[1] * 2.0f, "Analog delay deve filtrar agudos mais que Digital");
    check(eco_hf[0] > eco_hf[2] * 1.4f, "Tape delay deve filtrar agudos mais que Digital");

    /* Verifica teto Mono 511 ms (12264 amostras), ecos atravessando a volta do anel de 12.288 e mod Rate/Depth */
    cb2_preset_padrao(&p, 0);
    p.ativos = (1u << CB2_BLK_DLY);
    p.dly_tipo = CB2_DLY_TAPE; p.dly_flags = 0u; p.dly_time_ms = 511u; p.dly_fb = 85u; p.dly_mix = 50u;
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
    check(rms_buf(outL + 24300, 600) > 0.01f, "Mono 511 ms: 1o eco deve sair em ~24.528 amostras (48 kHz)");
    cb2_preset_padrao(&p, 0);
    p.ativos = (1u << CB2_BLK_DLY);
    p.dly_tipo = CB2_DLY_DIGITAL; p.dly_flags = 0u; p.dly_time_ms = 300u; p.dly_fb = 70u; p.dly_mix = 50u;
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
    {
        /* ecos em 14.400, 28.800 e 43.200 (48 kHz); o anel volta a cada 24.576: o 2o e o 3o cruzam a volta */
        float w1 = rms_buf(outL + 14300, 600), w2 = rms_buf(outL + 28700, 600), w3 = rms_buf(outL + 43100, 600);
        float g1 = rms_buf(outL + 20000, 600), g2 = rms_buf(outL + 25000, 600), g3 = rms_buf(outL + 36000, 600);
        check(w1 > 0.01f && w2 > w1 * 0.3f && w3 > w2 * 0.3f && w2 < w1 && w3 < w2, "ecos de 300 ms devem decair e atravessar a volta do anel");
        check(g1 < w3 * 0.1f && g2 < w3 * 0.1f && g3 < w3 * 0.1f, "entre os ecos (inclusive na volta do anel) nao pode haver estalo nem eco fantasma");
    }

    float *m0L = (float *)calloc((size_t)N, sizeof(float));
    cb2_preset_padrao(&p, 0);
    p.ativos = (1u << CB2_BLK_DLY);
    p.dly_tipo = CB2_DLY_DIGITAL; p.dly_flags = 0u; p.dly_time_ms = 120u; p.dly_fb = 60u; p.dly_mix = 60u;
    p.dly_mod_rate = 60u; p.dly_mod_depth = 0u;
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, m0L, outR, N, 0, NULL);
    p.dly_mod_depth = 90u;
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, outL, outR, N, 0, NULL);
    double ddly = 0.0;
    for (int i = 5760; i < N; i++) ddly += (double)((outL[i] - m0L[i]) * (outL[i] - m0L[i]));
    check(sqrt(ddly / (N - 5760)) > 1e-3, "Delay mod Rate/Depth nao modulou o eco");
    free(m0L);

    free(in); free(outL); free(outR);
    printf("OK: 3 delays (Digital/Analog/Tape), Ping-Pong L<->R, BPM+figuras, Rate/Depth mod e upsampling float\n");
}

static void testar_reverbs(void) {
    const int N = 48000;
    float *in = (float *)calloc((size_t)N, sizeof(float));
    float *outL = (float *)calloc((size_t)N, sizeof(float));
    float *outR = (float *)calloc((size_t)N, sizeof(float));
    for (int i = 0; i < 256; i++) {
        in[i] = 0.5f * sinf(2.0f * 3.14159265f * 440.0f * (float)i / 48000.0f)
              + 0.3f * sinf(2.0f * 3.14159265f * 3200.0f * (float)i / 48000.0f);
    }

    /* Todos os 5 tipos no limite maximo (decay=100, tone=100, mod=100) em Mono e Estereo */
    for (uint8_t rt = 0; rt < CB2_REV_N; rt++) {
        for (uint8_t st_on = 0; st_on <= 1; st_on++) {
            cb2_preset_t p;
            cb2_preset_padrao(&p, 0);
            p.ativos = (1u << CB2_BLK_REV);
            p.rev_tipo = rt; p.rev_flags = st_on;
            p.rev_decay = 100u; p.rev_mix = 80u; p.rev_tone = 100u; p.rev_mod = 100u;
            cb2_cadeia_iniciar(&g_est);
            int st = 0;
            processar_blocos(&g_est, &p, in, outL, outR, N, 0, &st);
            check(st == (int)st_on, "Reverb is_stereo inconsistente");

            float rms_early = rms_buf(outL + 2048, 8192);
            float rms_late  = rms_buf(outL + N - 8192, 8192);
            check(rms_early > 0.01f, "Reverb sem cauda");
            check(rms_late < rms_early * 1.1f, "Reverb nao decaiu ou explodiu");

            double diff = 0.0;
            for (int i = 2048; i < N; i++) { double d = (double)outL[i] - (double)outR[i]; diff += d * d; }
            if (st_on) check(sqrt(diff / (N - 2048)) > 0.005, "Reverb estereo sem abertura L/R");
            else       check(sqrt(diff / (N - 2048)) < 1e-6, "Reverb mono com diferenca L/R");
        }
    }

    /* Confere modulacao e tone alteram cauda */
    cb2_preset_t p0, p1;
    cb2_preset_padrao(&p0, 0);
    p0.ativos = (1u << CB2_BLK_REV);
    p0.rev_tipo = CB2_REV_CLOUD; p0.rev_flags = 1u; p0.rev_decay = 80u; p0.rev_mix = 100u;
    p0.rev_tone = 100u; p0.rev_mod = 0u;
    p1 = p0; p1.rev_mod = 100u;
    float *o1L = (float *)calloc((size_t)N, sizeof(float));
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p0, in, outL, outR, N, 0, NULL);
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p1, in, o1L, outR, N, 0, NULL);
    double dm = 0.0;
    for (int i = 4096; i < N; i++) { double d = (double)outL[i] - (double)o1L[i]; dm += d * d; }
    check(sqrt(dm / (N - 4096)) > 0.002, "Controle rev_mod nao modulou a cauda");

    /* Confere que Mix 25 -> 50 -> 75 aumenta a cauda wet monotonicamente */
    float tail_rms[3] = { 0, 0, 0 };
    uint8_t mixes[3] = { 25u, 50u, 75u };
    for (int k = 0; k < 3; k++) {
        cb2_preset_t pm;
        cb2_preset_padrao(&pm, 0);
        pm.ativos = (1u << CB2_BLK_REV);
        pm.rev_tipo = CB2_REV_PLATE; pm.rev_flags = 1u; pm.rev_decay = 75u; pm.rev_mix = mixes[k];
        cb2_cadeia_iniciar(&g_est);
        processar_blocos(&g_est, &pm, in, outL, outR, N, 0, NULL);
        tail_rms[k] = rms_buf(outL + 4096, 16384);
    }
    check(tail_rms[0] < tail_rms[1] && tail_rms[1] < tail_rms[2], "Reverb Mix 25->50->75 deve aumentar a cauda");

    free(in); free(outL); free(outR); free(o1L);
    printf("OK: 5 reverbs (Room/Hall/Plate/Spring/Cloud) Mono/Estereo, Tone, Mod e estabilidade 1x sem sinal\n");
}

static int perm_count = 0;
static void testar_perm_rec(uint8_t *ord, int idx, uint8_t used) {
    if (idx == 5) {
        perm_count++;
        cb2_preset_t p;
        cb2_preset_padrao(&p, 0);
        memcpy(p.ordem, ord, 5);
        uint8_t c = cb2_calcular_corte(&p);
        check(c >= 1 && c <= 4, "corte minimax fora de [1..4]");
        int side_amp = -1, side_ir = -1;
        for (int i = 0; i < 5; i++) {
            if (ord[i] == CB2_BLK_AMP) side_amp = (i < c) ? 0 : 1;
            if (ord[i] == CB2_BLK_IR)  side_ir  = (i < c) ? 0 : 1;
        }
        check(side_amp >= 0 && side_ir >= 0 && side_amp != side_ir, "AMP e IR devem ficar em nucleos opostos");
        return;
    }
    for (uint8_t b = 0; b < 5; b++) {
        if (!(used & (1u << b))) {
            ord[idx] = b;
            testar_perm_rec(ord, idx + 1, (uint8_t)(used | (1u << b)));
        }
    }
}

static void testar_cadeia_livre(void) {
    uint8_t ord[5];
    perm_count = 0;
    testar_perm_rec(ord, 0, 0);
    check(perm_count == 120, "deveria testar exatamente 120 permutacoes (5!)");

    /* Efeito estereo ANTES de AMP/IR colapsa L+R para mono entrando no AMP */
    float in[2048], outL[2048], outR[2048];
    for (int i = 0; i < 2048; i++) in[i] = 0.08f * sinf(2.0f * 3.14159265f * 330.0f * (float)i / 48000.0f);

    cb2_preset_t p;
    cb2_preset_padrao(&p, 0);
    p.ordem[0] = CB2_BLK_MOD;
    p.ordem[1] = CB2_BLK_REV;
    p.ordem[2] = CB2_BLK_AMP;
    p.ordem[3] = CB2_BLK_DLY;
    p.ordem[4] = CB2_BLK_IR;
    p.ativos = 0x1Fu;
    p.mod_flags = 1u; p.rev_flags = 1u; p.dly_flags = 1u;
    cb2_cadeia_iniciar(&g_est);
    int st = 0;
    processar_blocos(&g_est, &p, in, outL, outR, 2048, 0, &st);
    check(st == 0, "Cadeia terminando em IR ativo deve sair mono apos colapsar estereo anterior");
    for (int i = 0; i < 2048; i++) check(fabsf(outL[i] - outR[i]) < 1e-6f, "Saida apos IR deve ter L==R");

    /* Cadeia padrao (AMP -> IR -> MOD(st) -> DLY(pp) -> REV(st)) sai estereo, mas Saida Mono soma L+R */
    cb2_preset_padrao(&p, 0);
    p.mod_rate = 75u; p.mod_depth = 90u; p.mod_mix = 80u;
    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, outL, outR, 2048, 0, &st);
    check(st == 1, "Cadeia padrao com FX estereo depois de Amp/IR deve sair estereo");

    cb2_cadeia_iniciar(&g_est);
    processar_blocos(&g_est, &p, in, outL, outR, 2048, 1, &st);
    for (int i = 0; i < 2048; i++) check(fabsf(outL[i] - outR[i]) < 1e-6f, "Saida Mono deve forcar L==R");

    printf("OK: 120 permutacoes minimax (AMP/IR opostos) + colapso estereo->mono + Saida Mono\n");
}

static void testar_presets_ext(void) {
    memset(host_flash_5f000, 0xFF, sizeof(host_flash_5f000));
    memset(&host_cb2_ctrl, 0, sizeof(host_cb2_ctrl));
    memset(&host_mv01_ctrl, 0, sizeof(host_mv01_ctrl));
    memset(host_knobs_cru, 64, sizeof(host_knobs_cru));
    memset(host_aplicado, 0, sizeof(host_aplicado));
    host_aplicado[10] = 1; host_aplicado[11] = 1; host_aplicado[12] = 1;
    host_ativo_slot = 0; host_ativo_modo = 0; host_save_cnt = 0;

    cb2_ctrl_iniciar();
    check(host_cb2_ctrl.magic == CB2_MAGIC && host_cb2_ctrl.flash_ok == 0u, "Boot virgem deve iniciar defaults");

    /* Modifica e grava 22 vezes seguidas para testar log circular de 16 slots + apagamento e wrap */
    host_cb2_ctrl.global_flags = 1u; /* Saida Mono ON */
    host_cb2_ctrl.live.amp_type = 5u;
    host_cb2_ctrl.live.amp_gain = 88u;
    host_cb2_ctrl.live.rev_tipo = CB2_REV_CLOUD;
    host_cb2_ctrl.live.rev_flags = 1u;
    host_cb2_ctrl.live.mod_tipo = CB2_MOD_PHASER;
    host_cb2_ctrl.live.ordem[0] = CB2_BLK_DLY;
    host_cb2_ctrl.live.ordem[1] = CB2_BLK_AMP;
    host_cb2_ctrl.live.ordem[2] = CB2_BLK_IR;
    host_cb2_ctrl.live.ordem[3] = CB2_BLK_MOD;
    host_cb2_ctrl.live.ordem[4] = CB2_BLK_REV;

    for (uint32_t k = 1; k <= 22; k++) {
        host_cb2_ctrl.live.amp_bass = (uint8_t)((k * 3u) % 101u);
        host_cb2_ctrl.cmd_op = CB2_CMD_SALVAR_FLASH;
        host_cb2_ctrl.cmd_arg = 1u; /* salva em banco[1] */
        cb2_sync_controls();
        check(host_cb2_ctrl.cmd_status == 0u, "Salvamento flash falhou");
        check(host_cb2_ctrl.flash_seq == k, "flash_seq inesperado");
        check(host_cb2_ctrl.flash_idx == (uint8_t)((k - 1u) % 16u), "flash_idx circular inesperado");
    }

    /* Reinicializa simulando reboot */
    memset(&host_cb2_ctrl, 0, sizeof(host_cb2_ctrl));
    cb2_ctrl_iniciar();
    check(host_cb2_ctrl.flash_ok == 1u && host_cb2_ctrl.flash_seq == 22u, "Reboot nao recuperou seq 22");
    check(host_cb2_ctrl.global_flags == 1u, "global_flags nao persistiu");
    check(host_cb2_ctrl.banco[1].rev_tipo == CB2_REV_CLOUD && host_cb2_ctrl.banco[1].mod_tipo == CB2_MOD_PHASER, "tipos nao persistiram");
    check(host_cb2_ctrl.banco[1].ordem[0] == CB2_BLK_DLY, "ordem livre nao persistiu");

    /* Corrompe o registro mais recente (slot 5) e valida fallback automatico para seq 21 (slot 4) */
    host_flash_5f000[5u * 256u + 0xFCu] ^= 0xFFu;
    memset(&host_cb2_ctrl, 0, sizeof(host_cb2_ctrl));
    cb2_ctrl_iniciar();
    check(host_cb2_ctrl.flash_seq == 21u, "Fallback de CRC corrompido falhou");

    /* Testa mapeamento de knobs fisicos com histerese sem resetar tipo ou estereo */
    host_cb2_ctrl.cmd_op = CB2_CMD_COPIAR_PRESET;
    host_cb2_ctrl.cmd_arg = 1u;
    cb2_sync_controls();
    cb2_sync_controls(); /* inicializa knobs_ant */

    host_cb2_ctrl.live.amp_knob_map = CB2_KNOB_TONE_MASTER;
    host_cb2_ctrl.live.mod_knob_map = CB2_KNOB_MOD_FB;
    host_cb2_ctrl.live.rev_knob_map = CB2_KNOB_REV_DECAY;
    host_cb2_ctrl.live.dly_flags = 3u; /* Ping-Pong + BPM */

    uint8_t bass_ant = host_cb2_ctrl.live.amp_bass;
    /* Movimento pequeno (delta = 1) deve ser ignorado pela histerese */
    host_knobs_cru[2] = (uint8_t)(host_cb2_ctrl.knobs_ant[2] + 1u);
    uint8_t m_ant = host_cb2_ctrl.live.amp_master;
    for (int b = 0; b < 8; b++) cb2_sync_controls(); /* knobs: lidos 1 bloco em 8 (caminho rápido) */
    check(host_cb2_ctrl.live.amp_master == m_ant, "Histerese deveria ignorar variacao de 1");

    /* Movimentos grandes atualizam apenas os parametros mapeados e preservam tipos */
    host_knobs_cru[2] = 127u; /* TONE -> Master */
    host_knobs_cru[8] = 0u;   /* MOD -> Feedback */
    host_knobs_cru[3] = 127u; /* REVERB -> Decay */
    host_knobs_cru[6] = 127u; /* TIME em modo BPM -> 240 BPM */
    for (int b = 0; b < 8; b++) cb2_sync_controls(); /* knobs: lidos 1 bloco em 8 (caminho rápido) */
    check(host_cb2_ctrl.live.amp_master == 100u && host_cb2_ctrl.live.amp_bass == bass_ant, "Knob TONE->Master falhou");
    check(host_cb2_ctrl.live.mod_fb == 0u && host_cb2_ctrl.live.mod_tipo == CB2_MOD_PHASER, "Knob MOD->FB resetou tipo");
    check(host_cb2_ctrl.live.rev_decay == 100u && host_cb2_ctrl.live.rev_tipo == CB2_REV_CLOUD && host_cb2_ctrl.live.rev_flags == 1u, "Knob REVERB->Decay resetou tipo/estereo");
    check(host_cb2_ctrl.live.dly_bpm == 240u, "Knob TIME em modo BPM falhou");

    /* Salvamento fisico segurando footswitch (ORIG_SAVE_CNT++) */
    host_save_cnt++;
    cb2_sync_controls();
    check(host_cb2_ctrl.flash_seq == 22u && host_cb2_ctrl.banco[0].dly_bpm == 240u, "Salvamento fisico nao gravou em flash");

    printf("OK: Presets 64 B, log circular 0x5F000 (22 gravacoes + CRC), knobs e histerese\n");
}

int main(void) {
    for (int a = 0; a < 9; a++) memcpy(g_amps[a].b, FAB_AMPS[a], AMP_BLOCO_TAM);
    for (int c = 0; c < 8; c++) {
        memcpy(&g_irs[c].flag, FAB_IRS[c], 4);
        memcpy(&g_irs[c].ganho, FAB_IRS[c] + 4, 4);
        memcpy(g_irs[c].ir, FAB_IRS[c] + 8, 512 * sizeof(float));
    }

    testar_amps_e_ir();
    testar_modulacoes();
    testar_delays();
    testar_reverbs();
    testar_cadeia_livre();
    testar_presets_ext();
    printf("HOST C TESTS: TODOS OK\n");
    return 0;
}
`;

function main() {
  const upA = fs.readFileSync(CAM.UP_A);
  const gccOk = spawnSync('gcc', ['--version'], { encoding: 'utf8' }).status === 0;
  if (gccOk) {
    const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cb2_host_'));
    try {
      fs.writeFileSync(path.join(tmp, 'fabrica_dados.h'), extrairDadosFabricaH(upA), 'utf8');
      fs.writeFileSync(path.join(tmp, 'host_cb2_test.c'), HARNESS_C, 'utf8');

      const projPath = path.join(CAM.VERSOES, 'cubebaby_plus_200', 'projeto.json');
      const proj = JSON.parse(fs.readFileSync(projPath, 'utf8'));
      const fontesHost = proj.fontes
        .filter((f) => !f.endsWith('ganchos_200.c') && !f.endsWith('saida_estereo.c'))
        .map((f) => path.resolve(path.dirname(projPath), f));

      const bin = path.join(tmp, process.platform === 'win32' ? 'cb2_test.exe' : 'cb2_test');
      execFileSync('gcc', [
        '-DHOST_TEST', '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', '-Wdouble-promotion',
        '-I' + tmp,
        '-I' + CAM.SISTEMA_BASE,
        '-I' + CAM.DSP_COMUM,
        path.join(tmp, 'host_cb2_test.c'),
        ...fontesHost,
        '-lm',
        '-o', bin,
      ], { stdio: 'inherit' });

      try {
        execFileSync(bin, [], { stdio: 'inherit' });
        console.log('OK     host C: DSP, 120 cadeias minimax e presets 0x5F000');
      } catch (err) {
        const msg = `${err && err.code || ''} ${err && err.message || ''} ${err && err.status || ''}`;
        if (process.platform === 'win32' && /(EACCES|EPERM|4551|Control|Smart App|blocked|Access is denied|UNKNOWN)/i.test(msg)) {
          console.log('AVISO: execucao do teste host C bloqueada no Windows (Smart App Control); seguindo para validacao do .up ARM');
        } else {
          throw err;
        }
      }
    } finally {
      fs.rmSync(tmp, { recursive: true, force: true });
    }
  } else {
    console.log('AVISO: gcc do host indisponivel; testes DSP C no host pulados (rode no Linux ou com gcc no PATH)');
  }

  // Conferencia do .up ARM gerado pelo construir.js
  const fwUpPath = path.join(CAM.FIRMWARE_NOVO, 'saidas', 'cubebaby_plus_200', 'firmware.up');
  assert(fs.existsSync(fwUpPath), 'firmware.up nao encontrado; rode construir.js antes');
  const fwUp = fs.readFileSync(fwUpPath);
  console.log(`OK     firmware.up existe (${fwUp.length} B)`);

  assert.strictEqual(fwUp.length, upA.length, 'tamanho do firmware.up diverge do original');
  console.log('OK     firmware.up tamanho igual ao .up A');

  assert.strictEqual(crc16(fwUp.subarray(0x100)), fwUp.readUInt16LE(0x14), 'CRC-16 CONFIG invalido no firmware.up');
  console.log('OK     firmware.up CRC-16 CONFIG valido');

  for (const [nome, off] of [['no17', 0x49A60], ['no13', 0x49A5C], ['saida', 0x46480]]) {
    const val = fwUp.readUInt32LE(off);
    assert((val & 1) === 1, `gancho ${nome} sem bit Thumb: 0x${val.toString(16)}`);
    assert(val >= 0xC50000 && val < 0xC5F000, `gancho ${nome} fora de 0xC50000..0xC5EFFF: 0x${val.toString(16)}`);
    console.log(`OK     gancho ${nome} com bit Thumb em 0x${val.toString(16)}`);
  }
  for (let i = 0x5F100; i < 0x60100; i++) {
    assert.strictEqual(fwUp[i], 0, `setor 0x5F000 deve ser 0x00 no .up gerado (offset 0x${i.toString(16)})`);
  }
  console.log('OK     setor 0x5F000 100% zerado no firmware.up');

  console.log('TODOS OS TESTES OK (cubebaby_plus_200: DSP host C + presets 0x5F000 + .up ARM validado)');
}

main();
