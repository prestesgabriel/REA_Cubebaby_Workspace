// Teste offline do Master por preset nos slots 2-9 (Cube Baby Plus 1.0.4): DSP C no host (gcc, sem ARM/PowerShell) + codificacao dos bytes 13-15.
//  1) compila dsp/amp/eq4_104.c + motor.c no host e roda eq4_executar: neutro = passa direto; +-16 dB; joelho suave; rampa sem degrau;
//  2) codificacao: controles comuns a todos os amps (mesmos bytes 13-15 do Twin, nibbles 0..15, escala 0..10); EQ +-12 dB, Master +-16 dB; round trip;
//  3) fontes: eq4_104.c ainda tem 4 bandas RBJ iguais as do eq4_102.c e o gancho_104.c passa o master ao DSP.
// Uso: node teste-eq4-master.js [pasta tmp]
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const P = require('../../studio/protocolo.js');
const AMP = path.join(__dirname, '..', 'dsp', 'amp');
const tmp = process.argv[2] || fs.mkdtempSync(path.join(os.tmpdir(), 'eq4m-'));
fs.mkdirSync(tmp, { recursive: true });
let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };

// ---- 1. DSP C no host ----
const harness = `
#include <stdio.h>
#include <math.h>
#include "cubebaby_plus_104.h"
void eq4_executar(eq4m_t *e, int reiniciar, const float alvo[4], float master_db, s32 *v, u32 n);
static double rms(const s32 *v, int n) { double s = 0; for (int i = 0; i < n; i++) { double x = v[i] / 2147483648.0; s += x * x; } return sqrt(s / n); }
static void seno(s32 *v, int n, double amp, int off) { for (int i = 0; i < n; i++) v[i] = (s32)(amp * sin(2 * 3.14159265358979 * 1000.0 * (i + off) / 48000.0) * 2147483648.0); }
int main(void) {
  static eq4m_t e; const float plano[4] = {0, 0, 0, 0};
  static s32 v[128], ref[128];
  /* escalas comuns (cubebaby_plus_104.h) */
  { const u32 v3[3] = {0, 8, 15}; for (int i = 0; i < 3; i++) printf("ctl %u eq %.4f master %.4f\\n", (unsigned)v3[i], ctl_eq_db(v3[i]), ctl_master_db(v3[i])); }
  /* neutro: 0 dB e EQ plano devolve o sinal (tolerancia de 2^-20 por conversao float) */
  seno(v, 128, 0.3, 0); for (int i = 0; i < 128; i++) ref[i] = v[i];
  eq4_executar(&e, 1, plano, 0.0f, v, 128);
  double dmax = 0; for (int i = 0; i < 128; i++) { double d = fabs((v[i] - (double)ref[i]) / 2147483648.0); if (d > dmax) dmax = d; }
  printf("neutro_dmax %.3e\\n", dmax);
  /* +-16 dB e +-8 dB em regime (bloco de 128, 20 blocos) */
  const float dbs[5] = {16.0f, 8.0f, -8.0f, -16.0f, 0.0f};
  for (int k = 0; k < 5; k++) {
    memset_hack: ;
    static eq4m_t f; seno(v, 96, 0.05, 0);   /* 96 amostras = 2 ciclos inteiros de 1 kHz: RMS sem erro de janela */
    double rin = rms(v, 96);
    eq4_executar(&f, 1, plano, dbs[k], v, 96);
    for (int b = 1; b < 20; b++) { seno(v, 96, 0.05, b * 96); eq4_executar(&f, 0, plano, dbs[k], v, 96); }
    printf("ganho_db %.1f medido %.3f\\n", dbs[k], 20 * log10(rms(v, 96) / rin));
  }
  /* sinal forte com +16 dB: nunca passa de 1.0, sem NaN, monotonicidade do joelho */
  { static eq4m_t f; double pico = 0; int ruim = 0;
    seno(v, 128, 0.9, 0); eq4_executar(&f, 1, plano, 16.0f, v, 128);
    for (int b = 1; b < 30; b++) { seno(v, 128, 0.9, b * 128); eq4_executar(&f, 0, plano, 16.0f, v, 128);
      for (int i = 0; i < 128; i++) { double x = v[i] / 2147483648.0; if (fabs(x) > pico) pico = fabs(x); if (x != x) ruim++; } }
    printf("pico_forte %.6f nan %d\\n", pico, ruim); }
  /* rampa: degrau de master de -16 para +16 dB com seno de 0.02: maior salto entre amostras vizinhas */
  { static eq4m_t f; double salto = 0, ant = 0; int ini = 1;
    for (int b = 0; b < 40; b++) { seno(v, 128, 0.02, b * 128); eq4_executar(&f, b == 0, plano, b < 10 ? -16.0f : 16.0f, v, 128);
      for (int i = 0; i < 128; i++) { double x = v[i] / 2147483648.0; if (!ini && fabs(x - ant) > salto) salto = fabs(x - ant); ant = x; ini = 0; } }
    printf("salto_rampa %.5f\\n", salto); }
  return 0;
}`.replace('memset_hack: ;', '');
fs.writeFileSync(path.join(tmp, 'h.c'), '#include <string.h>\n' + harness);
// Copia dos fontes para a pasta tmp sem os _Static_assert de tamanho (ponteiros de 64 bits no host mudam o sizeof; no ARM valem os do firmware).
const CP = path.join(tmp, 'src'); fs.mkdirSync(CP, { recursive: true });
for (const f of fs.readdirSync(AMP).filter((n) => /\.(c|h)$/.test(n))) {
  fs.writeFileSync(path.join(CP, f), fs.readFileSync(path.join(AMP, f), 'utf8').replace(/^_Static_assert\(.*$/gm, ''));
}
const gccCheck = spawnSync('gcc', ['--version'], { encoding: 'utf8' });
let cc = { status: 1 };
if (gccCheck.status === 0) {
  cc = spawnSync('gcc', ['-DHOST_TEST', '-O2', '-Wall', '-Wextra', '-ffp-contract=off', '-I' + CP,
    path.join(tmp, 'h.c'), path.join(CP, 'eq4_104.c'), path.join(CP, 'motor.c'), '-lm', '-o', path.join(tmp, 'h')], { encoding: 'utf8' });
  conf(cc.status === 0, 'eq4_104.c + motor.c compilam no host (gcc)' + (cc.status === 0 ? '' : '\n' + (cc.stderr || '').slice(0, 1500)));
} else {
  console.log('AVISO: gcc do host indisponivel; testes DSP C em host pulados');
}
if (cc.status === 0) {
  const out = spawnSync(path.join(tmp, 'h'), { encoding: 'utf8' }).stdout;
  const num = (re) => parseFloat((out.match(re) || [])[1]);
  conf(num(/neutro_dmax ([\d.e+-]+)/) < 1e-6, 'neutro (0 dB, EQ plano): passa direto (erro max ' + num(/neutro_dmax ([\d.e+-]+)/).toExponential(2) + ')');
  for (const d of [16, 8, -8, -16, 0]) {
    const m = num(new RegExp('ganho_db ' + d.toFixed(1) + ' medido ([\\d.+-]+)'));
    conf(Math.abs(m - d) < 0.1, 'master ' + d + ' dB -> ganho medido ' + m.toFixed(3) + ' dB (tolerancia 0,1 dB)');
  }
  conf(num(/pico_forte ([\d.]+)/) <= 1.0 && /nan 0/.test(out), 'sinal forte com +16 dB: pico ' + num(/pico_forte ([\d.]+)/).toFixed(6) + ' <= 1,0 e sem NaN');
  conf(num(/salto_rampa ([\d.]+)/) < 0.1, 'degrau -16 -> +16 dB sem clique (maior salto entre amostras ' + num(/salto_rampa ([\d.]+)/).toFixed(5) + ')');
}

// ---- 2. Codificacao dos bytes 13-15: controles COMUNS (mesmos bytes do Twin) ----
const dec = (b) => P.decodeEq4Bytes(b);
let ok = true;
for (let i = 0; i <= 15; i++) {
  const ent = { bass4: 3, mid4: 9, treble4: 11, presence4: 5, master4: i, banda: 1 };
  const b = P.encodeEq4Bytes(ent), d = dec(b);
  if (d.master4 !== i || d.bass4 !== 3 || d.mid4 !== 9 || d.treble4 !== 11 || d.presence4 !== 5 || d.banda !== 1 || !d.ativo) ok = false;
  if (b.join() !== P.encodeTwinBytes(ent).join() || ((b[2] & 15)) !== i) ok = false;
}
conf(ok, 'round trip: Master 0..15 em 16..19, igual ao Twin byte a byte, sem tocar nas 4 bandas nem na banda do Tone');
conf(Math.abs(P.eq4MasterDb(0) + 16) < 1e-9 && Math.abs(P.eq4MasterDb(7.5)) < 1e-9 && Math.abs(P.eq4MasterDb(15) - 16) < 1e-9 &&
  Math.abs(P.eq4NibbleToDb(0) + 12) < 1e-9 && Math.abs(P.eq4NibbleToDb(7.5)) < 1e-9 && Math.abs(P.eq4NibbleToDb(15) - 12) < 1e-9,
  'escala unica 0..10 (nibble 0..15): EQ -12..+12 dB e Master -16..+16 dB, centro em 5');
const bb = P.encodeEq4Bytes({ bass4: 8, mid4: 8, treble4: 8, presence4: 8, banda: 4 });
conf(dec(bb).banda === 4 && dec(bb).master4 === 8 && ((bb[2] >> 4) & 7) === 4, 'banda do knob Tone = 4 (Master) aceita, igual ao Twin');
// os mesmos nibbles dao no C as mesmas escalas (ctl_eq_db / ctl_master_db de cubebaby_plus_104.h)
if (cc.status === 0) {
  const out2 = spawnSync(path.join(tmp, 'h'), { encoding: 'utf8' }).stdout;
  const g = (re) => parseFloat((out2.match(re) || [])[1]);
  const casos = [[0, -12, -16], [15, 12, 16], [8, P.eq4NibbleToDb(8), P.eq4MasterDb(8)]];
  conf(casos.every(([v, e, m]) => Math.abs(g(new RegExp('ctl ' + v + ' eq ([\\d.+-]+)')) - e) < 1e-3 && Math.abs(g(new RegExp('ctl ' + v + ' eq [\\d.+-]+ master ([\\d.+-]+)')) - m) < 1e-3),
    'C (ctl_eq_db / ctl_master_db) = protocolo.js para os nibbles 0, 8 e 15');
}

// ---- 3. Fontes ----
const s102 = fs.readFileSync(path.join(AMP, 'eq4_102.c'), 'utf8'), s104 = fs.readFileSync(path.join(AMP, 'eq4_104.c'), 'utf8');
const tab = (s) => (s.match(/static const struct \{ int t; float c, s, inv2q; \} B\[4\] = \{[\s\S]*?\};/) || [''])[0];
conf(tab(s102).length > 50 && tab(s102) === tab(s104), 'tabela das 4 bandas RBJ de eq4_104.c identica a de eq4_102.c');
const g = fs.readFileSync(path.join(__dirname, '..', 'sistema', 'base', 'gancho_104.c'), 'utf8');
conf(/eq4_ler_alvo\(alvo, &mdb\)/.test(g) && /eq4_executar\([^)]*mdb/.test(g), 'gancho_104.c le o Master do preset e o passa ao DSP');
console.log(falhas ? 'FALHOU: ' + falhas : 'todos OK');
process.exit(falhas ? 1 : 0);
