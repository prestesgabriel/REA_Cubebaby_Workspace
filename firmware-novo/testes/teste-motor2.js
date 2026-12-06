// Teste offline do motor v2 (dsp/amp/motor2.h, motor2_frio.c, perfis2.c, motor2.js). Só gcc do host e Node; nada vai ao pedal.
//  1) o código do pedal (motor2_frio.c, perfis2.c, motor2.h) compila sem avisos e sem conta em double (-Wdouble-promotion);
//  2) ADAA: média exata da curva em float (erro <= 1e-5 da escala do sinal em 4 milhões de pares) e m2_ln;
//  3) regressão: v2 com o perfil da 1.0.5 = motor leve do Cube Baby Plus 1.0.1-1.0.5, amostra a amostra, bit a bit;
//  4) cada perfil v2: estável com todos os knobs em 0/5/10 (seno de 0 dBFS e ruído) e laço do power estável (Presence 0/5/10);
//  5) metas do Twin v2: aliasing (fizz) >= 12 dB menor que o leve em Gain 10 (2 a 10 kHz) e não pior que o motor 2x
//     (+3 dB) onde passa de -60 dB(A);
//     resposta com tudo em 5 a 0,5 dB do leve até 6,4 kHz (sem falante) e falante com +1 a +3 dB em 60-130 Hz;
//  6) cópia em JS (motor2.js) = C bit a bit.
// Uso: node teste-motor2.js [pasta tmp]
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const AMP = path.join(__dirname, '..', 'dsp', 'amp');
const tmp = process.argv[2] || fs.mkdtempSync(path.join(os.tmpdir(), 'motor2-'));
fs.mkdirSync(tmp, { recursive: true });
let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
// recursos que o Twin não usa (Cut no lugar do Presence, EQ extra no Mid, passa-baixa na realimentação, ADAA parcial, Zout
// alto): o mesmo perfil trocado no C (campos pela linha de comando do lab) e no JS
const TROCA = { pres_tipo: 1, cut_fc0: 1500, cut_fc10: 12000, beta: 0, eq_db: 6, eq_fc: 800, eq_q: 0.7, fb_lp: 8000, adaa: 35 };
const TROCA2 = { fb_lp: 6000, adaa: 49, spk_zout_re: 2 };
const nomeTroca = (t) => Object.entries(t).map(([k, v]) => k + '=' + v).join(',');

if (spawnSync('gcc', ['--version'], { encoding: 'utf8' }).status !== 0) { console.log('PULADA: gcc do host indisponível'); process.exit(3); }

// ---- 1. compila ----
const FL = ['-O2', '-std=gnu11', '-ffp-contract=off', '-Wall', '-Wextra'];
for (const f of ['motor2_frio.c', 'perfis2.c']) {
  const r = spawnSync('gcc', [...FL, '-Werror', '-Wdouble-promotion', '-I' + AMP, '-c', path.join(AMP, f), '-o', path.join(tmp, f + '.o')], { encoding: 'utf8' });
  conf(r.status === 0, f + ' compila com -Werror -Wdouble-promotion' + (r.status ? ': ' + r.stderr.slice(0, 800) : ''));
}
{ const h = path.join(tmp, 'h.c'); fs.writeFileSync(h, '#include "motor2.h"\nfloat f(m2_t *m, float x) { return m2_amostra(m, x); }\n');
  const r = spawnSync('gcc', [...FL, '-Werror', '-Wdouble-promotion', '-I' + AMP, '-c', h, '-o', path.join(tmp, 'h.o')], { encoding: 'utf8' });
  conf(r.status === 0, 'motor2.h (parte quente) compila com -Werror -Wdouble-promotion' + (r.status ? ': ' + r.stderr.slice(0, 800) : '')); }
const exe = path.join(tmp, 'lab' + (process.platform === 'win32' ? '.exe' : ''));
{ const r = spawnSync('gcc', [...FL, '-Wno-int-to-pointer-cast', '-I' + AMP, ...['pc/lab.c', 'motor.c', 'perfil_twin.c', 'frio_101.c', 'motor2_frio.c', 'perfis2.c'].map((f) => path.join(AMP, f)), '-o', exe, '-lm'], { encoding: 'utf8' });
  conf(r.status === 0 && !/warning/.test(r.stderr), 'pc/lab.c compila sem avisos' + (r.status || /warning/.test(r.stderr) ? ': ' + r.stderr.slice(0, 800) : ''));
  if (r.status) { console.log('FALHOU: ' + falhas); process.exit(1); } }
const lab = (...a) => { const r = spawnSync(exe, a, { encoding: 'utf8', maxBuffer: 64 << 20 }); if (r.status !== 0) throw new Error('lab ' + a.join(' ') + ': ' + (r.stderr || r.error)); return JSON.parse(r.stdout); };

// ---- 2. precisão ----
const pr = lab('precisao');
conf(pr.nao_finitos === 0 && pr.pior_erro_adaa <= 1e-5, `ADAA em float: ${pr.pares} pares, pior erro ${pr.pior_erro_adaa} da escala do sinal (<= 1e-5), ${pr.nao_finitos} não finitos`);
conf(pr.pior_erro_ln <= 1e-6, `m2_ln: pior erro ${pr.pior_erro_ln} (<= 1e-6)`);

// ---- 3. regressão ----
const rg = lab('regressao');
conf(rg.diferentes === 0 && rg.nao_finitos === 0 && rg.amostras > 900000, `v2:twin105 = leve bit a bit (${rg.amostras} amostras, ${rg.diferentes} diferentes, knobs com rampa)`);

// ---- 4. estabilidade de cada perfil v2 ----
const PERFIS_LAB = (fs.readFileSync(path.join(AMP, 'pc', 'lab.c'), 'utf8').match(/PERFIS2\[\] = \{(.*)\};/) || ['', ''])[1].match(/"(\w+)"/g).map((s) => s.replace(/"/g, ''));
conf(PERFIS_LAB.length >= 2, 'perfis no laboratório: ' + PERFIS_LAB.join(', '));
for (const p of PERFIS_LAB.filter((n) => n !== 'twin105')) {
  const e = lab('v2:' + p, 'estab');
  conf(e.falhas === 0 && e.maior_saida <= 1, `v2:${p}: ${e.casos} casos (knobs 0/5/10, seno 0 dBFS e ruído) sem oscilação (pior cauda ${e.pior_cauda_db} dB)`);
  const l = lab('v2:' + p, 'laco');
  conf(l.itens.every((i) => i.estavel), `v2:${p}: laço do power estável com Presence 0/5/10 (picos ${l.itens.map((i) => i.pico_db.toFixed(1) + ' dB @' + (i.f_pico / 1000).toFixed(1) + 'k').join(', ')})`);
}

for (const t of [TROCA, TROCA2]) {
  const e = lab('v2:twin,' + nomeTroca(t), 'estab');
  conf(e.falhas === 0, `v2:twin,${nomeTroca(t)}: ${e.casos} casos sem oscilação (pior cauda ${e.pior_cauda_db} dB)`);
}

// ---- 5. metas do Twin v2 ----
const al = (m) => { const r = {}; for (const it of lab(m, 'alias').itens) r[it.gain + '@' + Math.round(it.f0)] = it.asr_a_db; return r; };
const aL = al('leve'), aV = al('v2:twin'), aR = al('ref2x');
const g10 = Object.keys(aV).filter((k) => k.startsWith('10@') && +k.split('@')[1] >= 1900);
conf(g10.every((k) => aV[k] <= aL[k] - 12), 'aliasing Gain 10, 2-10 kHz: v2 >= 12 dB abaixo do leve (' + g10.map((k) => (aL[k] - aV[k]).toFixed(0) + ' dB').join(', ') + ')');
// abaixo de -60 dB(A) o rebatido fica mascarado pelo próprio sinal; acima disso, o v2 não pode ser pior que o 2x (+3 dB)
const ruins = Object.keys(aV).filter((k) => aV[k] > Math.max(aR[k] + 3, -60));
conf(ruins.length === 0, 'aliasing: v2 <= max(motor 2x + 3 dB, -60 dB) em todos os casos' + (ruins.length ? ' (falham: ' + ruins.map((k) => k + ' ' + aV[k].toFixed(0) + ' x ' + aR[k].toFixed(0)).join(', ') + ')' : ''));
const eq = (m) => { const j = lab(m, 'eq'); return { f: j.freqs, db: j.curvas.find((c) => c.knob === 'Gain' && c.valor === 5).db }; };
const eL = eq('leve'), eS = eq('v2:twin,spk_fres=0'), eV = eq('v2:twin');
const ateF = eL.f.map((f, i) => i).filter((i) => eL.f[i] <= 6500);
const dmax = Math.max(...ateF.map((i) => Math.abs(eS.db[i] - eL.db[i])));
conf(dmax <= 0.5, `resposta (tudo em 5, sem falante) a ${dmax.toFixed(2)} dB do leve até 6,4 kHz (<= 0,5)`);
const graves = eL.f.map((f, i) => i).filter((i) => eL.f[i] >= 60 && eL.f[i] <= 130);
const gmin = Math.min(...graves.map((i) => eV.db[i] - eL.db[i])), gmax = Math.max(...graves.map((i) => eV.db[i] - eL.db[i]));
conf(gmin >= 1 && gmax <= 3, `falante: ${gmin.toFixed(1)} a ${gmax.toFixed(1)} dB em 60-130 Hz (1 a 3 dB)`);

// ---- 6. JS x C ----
const M2 = require(path.join(AMP, 'motor2.js'));
const N = 48000; const x = new Float32Array(N); let sem = 4321;
for (let i = 0; i < N; i++) { sem = (Math.imul(sem, 1103515245) + 12345) >>> 0; x[i] = Math.fround(0.6 * Math.sin(2 * Math.PI * 196 * i / 48000) * Math.exp(-i / 20000) + 0.4 * ((sem >>> 8) / 8388608 - 1) * (i % 4800 < 300 ? 1 : 0.05)); }
const ent = path.join(tmp, 'ent.f32'), sai = path.join(tmp, 'sai.f32'); fs.writeFileSync(ent, Buffer.from(x.buffer));
const C2JS = { twin105: 'PERFIL2_TWIN_105', twin: 'PERFIL2_TWIN' };
const comTroca = (base, t) => ({ ...M2.PERFIS[base], ...Object.fromEntries(Object.entries(t).map(([k, v]) => [k, Math.fround(v)])) });
const casos = [['twin105', [5, 5, 5, 5, 5, 5]], ['twin', [5, 5, 5, 5, 5, 5]], ['twin', [10, 0, 10, 10, 0, 10]], ['twin', [0, 10, 0, 0, 10, 0]], ['twin', [8, 2, 7, 3, 6, 4]],
  ['twin,' + nomeTroca(TROCA), [7, 3, 9, 6, 2, 6], comTroca('PERFIL2_TWIN', TROCA)], ['twin,' + nomeTroca(TROCA), [3, 8, 1, 4, 9, 4], comTroca('PERFIL2_TWIN', TROCA)],
  ['twin,' + nomeTroca(TROCA2), [9, 5, 5, 5, 0, 8], comTroca('PERFIL2_TWIN', TROCA2)]];
for (const [p, k, pj] of casos) {
  const r = spawnSync(exe, ['v2:' + p, 'render', ent, sai, ...k.map(String)], { encoding: 'utf8' });
  if (r.status !== 0) { conf(false, 'render C ' + p + ': ' + r.stderr); continue; }
  const bc = new Uint32Array(fs.readFileSync(sai).buffer.slice(0)), bj = new Uint32Array(M2.render(pj || C2JS[p], x, k).buffer);
  let d = 0; for (let i = 0; i < bc.length; i++) if (bc[i] !== bj[i]) d++;
  conf(bc.length === N && d === 0, `motor2.js = C bit a bit: ${p} knobs ${k.join(',')} (${N} amostras, ${d} diferentes)`);
}
conf(Object.values(C2JS).every((n) => M2.PERFIS[n]), 'motor2.js lê os perfis de perfis2.c: ' + Object.keys(M2.PERFIS).join(', '));

console.log(falhas ? 'FALHOU: ' + falhas : 'todos OK');
process.exit(falhas ? 1 : 0);
