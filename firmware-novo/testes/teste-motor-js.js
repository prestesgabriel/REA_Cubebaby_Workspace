// Confere a cópia em JS (motor.js) contra o motor em C sem executável novo: repete no JS as medições que o
// pc/teste_motor.exe imprime (THD, níveis dos knobs, latência, giro) e compara número a número com a saída dele.
// Uso: node teste-motor-js.js [saída do teste_motor.exe]   (sem argumento, roda o pc/teste_motor.exe se existir)
'use strict';
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const M = require('../dsp/amp/motor.js');
const BL = 128;
const rodar = (m, x) => { for (let i = 0; i < x.length; i += BL) m.processar(x, Math.min(BL, x.length - i), i); return x; };
const seno = (n, f, a) => { const x = new Float32Array(n); for (let i = 0; i < n; i++) x[i] = Math.fround(a * Math.sin(2 * Math.PI * f * i / 48000)); return x; };
function nivelF(y, f) { let c = 0, s = 0; const i0 = y.length / 2; for (let i = i0; i < y.length; i++) { c += y[i] * Math.cos(2 * Math.PI * f * i / 48000); s += y[i] * Math.sin(2 * Math.PI * f * i / 48000); } return 20 * Math.log10(2 * Math.sqrt(c * c + s * s) / (y.length - i0) + 1e-12); }
function thd(y, f) { const h1 = 10 ** (nivelF(y, f) / 20); let hh = 0; for (let k = 2; k <= 9 && k * f < 20000; k++) { const a = 10 ** (nivelF(y, k * f) / 20); hh += a * a; } return 100 * Math.sqrt(hh) / h1; }
const medidas = {};
// latência
{ const m = new M.Motor(); m.linear = true; const x = new Float32Array(4800); x[0] = 0.5; rodar(m, x); let p = 0; for (let i = 1; i < x.length; i++) if (Math.abs(x[i]) > Math.abs(x[p])) p = i; medidas['latência'] = p; }
// progressivo
for (const [kn, f, nome] of [[M.K_BASS, 80, 'Bass'], [M.K_MID, 500, 'Mid'], [M.K_TREBLE, 3000, 'Treble'], [M.K_PRESENCE, 5000, 'Presence'], [M.K_MASTER, 1000, 'Master @1']]) {
  const lv = []; for (let s = 0; s <= 10; s++) { const k = [5, 5, 5, 5, 5, 5]; k[kn] = s; const m = new M.Motor(); m.linear = true; m.knobsJa(k); lv.push(nivelF(rodar(m, seno(19200, f, 0.01)), f)); }
  medidas[nome] = +(lv[10] - lv[0]).toFixed(1);
}
// saturação
for (const [kn, nome] of [[M.K_GAIN, 'Gain'], [M.K_MASTER, 'Master']]) {
  const th = []; for (let s = 0; s <= 10; s++) { const k = [5, 5, 5, 5, 5, 5]; k[kn] = s; const m = new M.Motor(); m.knobsJa(k); th.push(thd(rodar(m, seno(19200, 220, 0.3)), 220)); }
  medidas[nome + ' THD'] = [th[0], th[5], th[10]].map((v) => +v.toFixed(2));
}
// saída do C
let saidaC = process.argv[2] ? fs.readFileSync(process.argv[2], 'utf8') : null;
// Sem argumento: usa a última saída do C salva em demos-audio/teste_motor_c.txt, só se for mais nova que os fontes do motor
// (não chama o .exe: com o Smart App Control, um .exe bloqueado pode travar a chamada em vez de falhar).
if (!saidaC) {
  const dirMotor = path.join(__dirname, '..', 'dsp', 'amp');
  const arq = path.join(dirMotor, 'demos-audio', 'teste_motor_c.txt');
  const fontes = ['motor.c', 'motor.h', 'perfil_twin.c', 'meiabanda.h', path.join('pc', 'teste_motor.c')].map((f) => fs.statSync(path.join(dirMotor, f)).mtimeMs);
  if (fs.existsSync(arq) && fs.statSync(arq).mtimeMs > Math.max(...fontes)) saidaC = fs.readFileSync(arq, 'utf8');
  else { console.log('PULADO: não há saída do teste em C mais nova que os fontes (demos-audio/teste_motor_c.txt); rodar pc/teste_motor.exe > demos-audio/teste_motor_c.txt quando o Windows permitir'); process.exit(0); }
}
if (!/OK|FALHOU/.test(saidaC)) { console.log('PULADO: o pc/teste_motor.exe não rodou (ausente ou bloqueado pelo Smart App Control); a conferência JS x C fica pendente'); process.exit(0); }
const num = (re) => { const m = saidaC.match(re); return m ? m.slice(1).map(Number) : null; };
const C = {
  'latência': num(/latência[^:]*: (\d+) amostras/),
  'Bass': num(/Bass @80 Hz: sobe sempre \(([-0-9.]+) dB/), 'Mid': num(/Mid @500 Hz: sobe sempre \(([-0-9.]+) dB/),
  'Treble': num(/Treble @3 kHz: sobe sempre \(([-0-9.]+) dB/), 'Presence': num(/Presence @5 kHz: sobe sempre \(([-0-9.]+) dB/),
  'Master @1': num(/Master @1 kHz: sobe sempre \(([-0-9.]+) dB/),
  'Gain THD': num(/Gain: distorção[^:]*: 0 = ([0-9.]+)%, 5 = ([0-9.]+)%, 10 = ([0-9.]+)%/),
  'Master THD': num(/Master: distorção[^:]*: 0 = ([0-9.]+)%, 5 = ([0-9.]+)%, 10 = ([0-9.]+)%/),
};
let falhas = 0, oks = 0;
for (const k of Object.keys(medidas)) {
  const js = [].concat(medidas[k]), c = C[k];
  if (!c) { console.log('FALHOU ' + k + ': sem o número do C (teste_motor.exe não rodou?)'); falhas++; continue; }
  // o C imprime THD do 10 com 1 casa e o resto com 2; compara na precisão impressa
  const ok = js.every((v, i) => Math.abs(v - c[i]) <= (k.includes('THD') && i === 2 ? 0.051 : k.includes('THD') ? 0.0051 : 0.051));
  console.log((ok ? 'OK ' : 'FALHOU ') + `${k}: JS ${js.join(' / ')}  C ${c.join(' / ')}`); ok ? oks++ : falhas++;
}
console.log(`${oks} OK, ${falhas} falhas`); process.exit(falhas ? 1 : 0);
