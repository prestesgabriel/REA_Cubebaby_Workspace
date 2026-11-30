// Gera as medições e os áudios do motor (cópia em JS, conferida com o C por teste-motor-js.js) e do amp de fábrica do slot 1.
// Saída em saidas/: medicoes.json (EQ por knob em 0/5/10, THD x nível, aliasing) e WAVs de 16 bits a 48 kHz.
// Uso: node gerar-medicoes.js   (só lê o .up A e escreve em saidas/)
'use strict';
const fs = require('fs'), path = require('path');
const M = require('./motor.js');
const S = require('../../editor/simulador.js');
const RAIZ = path.resolve(__dirname, '..', '..', '..');
const UP = fs.readFileSync(path.join(RAIZ, 'firmwares-zip-20261128', '10. Firmwares 7.6.22 (A, B and C)', 'cubebaby_A_20220706.up'));
const SAI = path.join(__dirname, 'saidas'); fs.mkdirSync(SAI, { recursive: true });
const BL = 128, FS = 48000;
const rodar = (m, x) => { for (let i = 0; i < x.length; i += BL) m.processar(x, Math.min(BL, x.length - i), i); return x; };
const t0 = Date.now(); const log = (s) => console.log(`[${((Date.now() - t0) / 1000).toFixed(0)} s] ${s}`);
const NOMES = ['Gain', 'Bass', 'Mid', 'Treble', 'Presence', 'Master'];

// 1. EQ em regime linear: impulso pequeno e DFT
const freqs = []; for (let f = 20; f <= 20001; f *= 1.07) freqs.push(+f.toFixed(1));
const eq = [];
for (let kn = 0; kn < 6; kn++) for (const v of [0, 5, 10]) {
  const k = [5, 5, 5, 5, 5, 5]; k[kn] = v; const m = new M.Motor(); m.linear = true; m.knobsJa(k);
  const N = 16384, x = new Float32Array(N); x[0] = 1e-3; rodar(m, x);
  const db = freqs.map((f) => { let re = 0, im = 0; for (let n = 0; n < N; n++) { const a = 2 * Math.PI * f * n / FS; re += x[n] * Math.cos(a); im -= x[n] * Math.sin(a); } return +(20 * Math.log10(Math.hypot(re, im) / 1e-3 + 1e-12)).toFixed(2); });
  eq.push({ knob: NOMES[kn], valor: v, db });
}
log('EQ pronto');

// 2. saturação: THD e nível de saída x nível de entrada (seno 220 Hz)
function nivelF(y, f) { let c = 0, s = 0; const i0 = y.length >> 1; for (let i = i0; i < y.length; i++) { c += y[i] * Math.cos(2 * Math.PI * f * i / FS); s += y[i] * Math.sin(2 * Math.PI * f * i / FS); } return 2 * Math.hypot(c, s) / (y.length - i0); }
const entradaDb = []; for (let d = -40; d <= 0; d += 4) entradaDb.push(d);
const sat = [];
for (const kn of [M.K_GAIN, M.K_MASTER]) for (const v of [0, 2.5, 5, 7.5, 10]) {
  const thd = [], saida = [];
  for (const d of entradaDb) {
    const k = [5, 5, 5, 5, 5, 5]; k[kn] = v; const m = new M.Motor(); m.knobsJa(k);
    const a = 10 ** (d / 20), N = 9600, x = new Float32Array(N); for (let i = 0; i < N; i++) x[i] = a * Math.sin(2 * Math.PI * 220 * i / FS);
    rodar(m, x); const h1 = nivelF(x, 220); let hh = 0; for (let h = 2; h <= 9; h++) hh += nivelF(x, 220 * h) ** 2;
    thd.push(+(100 * Math.sqrt(hh) / h1).toFixed(3)); saida.push(+(20 * Math.log10(h1 + 1e-12)).toFixed(2));
  }
  sat.push({ knob: NOMES[kn], valor: v, thd, saida });
}
log('saturação pronta');

// 3. aliasing: seno alto com Gain 10; espectro da segunda metade (Hann), de 50 em 50 Hz
const alias = [];
for (const f0 of [5000, 7000, 10000]) {
  const m = new M.Motor(); m.knobsJa([10, 5, 5, 5, 5, 5]); const N = 16384, x = new Float32Array(N); for (let i = 0; i < N; i++) x[i] = 0.3 * Math.sin(2 * Math.PI * f0 * i / FS); rodar(m, x);
  const esp = []; let ref = 0;
  for (let b = 0; b <= 480; b++) { const f = b * 50; let re = 0, im = 0; for (let n = N / 2; n < N; n++) { const w = 0.5 - 0.5 * Math.cos(2 * Math.PI * (n - N / 2) / (N / 2)); const a = 2 * Math.PI * f * n / FS; re += w * x[n] * Math.cos(a); im -= w * x[n] * Math.sin(a); } const v = Math.hypot(re, im); esp.push(v); if (v > ref) ref = v; }
  const db = esp.map((v) => +(20 * Math.log10(v / ref + 1e-9)).toFixed(1));
  let harm = -200, rebat = -200, fReb = 0;
  db.forEach((d, b) => { const f = b * 50; if (f < 100) return; const eH = [1, 2, 3, 4].some((k) => k * f0 <= 24000 && Math.abs(f - k * f0) <= 150); if (eH) { if (Math.abs(f - f0) > 150 && d > harm) harm = d; } else if (d > rebat) { rebat = d; fReb = f; } });
  alias.push({ f0, db, maior_harmonico: harm, maior_rebatida: rebat, f_rebatida: fReb });
}
log('aliasing pronto');

// 4. áudios: mesmo sinal (notas dedilhadas sintéticas, Karplus-Strong do simulador), o IR do SLOT 1 DO PEDAL (cab 1 = flash 0x69000,
//    lido do backup da flash de 29/11 18:39, 2 leituras iguais) e o passa-alta de entrada de fábrica
const ENT = S.sinalTeste(FS, 8);
const BKP = path.join(RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939');
const FL1 = fs.readFileSync(path.join(BKP, 'flash_0x00000-0x80000_leitura1.bin')), FL2 = fs.readFileSync(path.join(BKP, 'flash_0x00000-0x80000_leitura2.bin'));
if (!FL1.subarray(0x69000, 0x69808).equals(FL2.subarray(0x69000, 0x69808))) throw new Error('as 2 leituras do IR 1 diferem');
const irB = Array.from(FL1.subarray(0x69000, 0x69808));
// volume de saída igual nos dois caminhos (no pedal: knob de volume depois do gabinete, antes do limite de ±0,9999); o IR 1 do pedal tem ganho alto
const VOL = 0.2;
function comIR(y) {
  const f32 = (o) => FL1.readFloatLE(0x69000 + o);   /* o 1o campo do bloco não é lido pelo firmware: gabinete sempre ligado */
  const g = f32(4), h = new Float64Array(512); for (let i = 0; i < 512; i++) h[i] = f32(8 + i * 4);
  const o = new Float32Array(y.length); for (let n = 0; n < y.length; n++) { let a = 0; for (let k = 0; k < 512 && k <= n; k++) a += h[k] * y[n - k]; o[n] = Math.max(-0.9999, Math.min(0.9999, (1 - g) * a * VOL)); } return o;
}
const HPF = [0.9980581, -1.996116, 0.9980581, -1.996112, 0.9961202];
function passaAlta(x) { const s = new Float64Array(4), o = new Float32Array(x.length); for (let i = 0; i < x.length; i++) o[i] = S.cascade(HPF, s, 1, x[i]); return o; }
function wav(nome, y) {
  const n = y.length, b = Buffer.alloc(44 + n * 2); b.write('RIFF', 0); b.writeUInt32LE(36 + n * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22);
  b.writeUInt32LE(FS, 24); b.writeUInt32LE(FS * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(n * 2, 40);
  for (let i = 0; i < n; i++) b.writeInt16LE(Math.round(Math.max(-1, Math.min(1, y[i])) * 32767), 44 + i * 2);
  fs.writeFileSync(path.join(SAI, nome), b);
  let r = 0, p = 0; for (const v of y) { r += v * v; p = Math.max(p, Math.abs(v)); } return { arquivo: nome, rms_db: +(10 * Math.log10(r / n + 1e-20)).toFixed(1), pico: +p.toFixed(3) };
}
const audios = [];
audios.push({ titulo: 'Sinal de entrada (DI sintético)', ...wav('00-entrada.wav', ENT) });
audios.push({ titulo: 'Fábrica, posição 1 (amp 0), gain 3, tone 7, IR do slot 1 do pedal', ...wav('01-fabrica-amp0.wav', S.criar(Array.from(UP.slice(0x100 + 0x60000, 0x100 + 0x61000)), 3, S.toneDoUp(UP, 7), irB, VOL).processar(ENT)) });
const ajustes = [
  ['02-twin-tudo5.wav', 'Twin: tudo em 5 (referência)', [5, 5, 5, 5, 5, 5]],
  ['03-twin-limpo.wav', 'Twin: Gain 2 (limpo)', [2, 5, 5, 5, 5, 5]],
  ['04-twin-quebrando.wav', 'Twin: Gain 8, Master 7 (quebrando)', [8, 5, 5, 5, 5, 7]],
  ['05-twin-scoop.wav', 'Twin: Bass 7, Mid 2, Treble 7 (cavado)', [5, 7, 2, 7, 5, 5]],
  ['06-twin-presence.wav', 'Twin: Presence 10', [5, 5, 5, 5, 10, 5]],
  ['07-twin-presence0.wav', 'Twin: Presence 0', [5, 5, 5, 5, 0, 5]],
];
for (const [arq, titulo, k] of ajustes) { const m = new M.Motor(); m.knobsJa(k); const y = rodar(m, passaAlta(ENT)); audios.push({ titulo, knobs: k, ...wav(arq, comIR(y)) }); log(titulo); }

fs.writeFileSync(path.join(SAI, 'medicoes.json'), JSON.stringify({ perfil: M.PERFIL_TWIN.nome, freqs, eq, entradaDb, sat, alias, audios }));
log('medicoes.json e WAVs em ' + SAI);
for (const a of audios) console.log(`  ${a.arquivo}: RMS ${a.rms_db} dBFS, pico ${a.pico}  (${a.titulo})`);
for (const a of alias) console.log(`  seno ${a.f0} Hz, Gain 10: maior harmônico ${a.maior_harmonico} dB; maior componente rebatida ${a.maior_rebatida} dB em ${a.f_rebatida} Hz`);
