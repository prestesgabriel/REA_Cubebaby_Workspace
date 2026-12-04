// Validacao do simulador JS contra a referencia Java independente (firmware-original/dsp/amp/AmpRender.java).
// Uso: node teste-simulador.js <.up> <java.exe> <pasta temporaria>
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const S = require('../simulador.js');
const [upPath, java, tmp] = process.argv.slice(2);
const up = fs.readFileSync(upPath); const ref = path.join(require('../../ferramentas/caminhos.js').ORIGINAL_DSP_AMP, 'AmpRender.java');
const fsr = 48000, entrada = S.sinalTeste(fsr, 1.5);
let falhas = 0;
// etapas zeradas (zeram o sinal no firmware) -> conferir que nao existem
let zeradas = 0;
for (let a = 0; a < 9; a++) { const b = 0x100 + 0x60000 + a * 0x1000; for (const [off, n, st] of [[0x50, 10, 20], [0x51c, 10, 20], [0x5e8, 2, 28]]) for (let s = 0; s < n; s++) { let z = true; for (let j = 0; j < 5; j++) if (up.readFloatLE(b + off + s * st + j * 4) !== 0) z = false; if (z) zeradas++; } }
console.log((zeradas === 0 ? 'OK    ' : 'AVISO ') + 'etapas de filtro totalmente zeradas nos 9 amps: ' + zeradas);
const casos = [[0, 0, -1, 0, 1], [3, 7, 9, 4, 1], [7, 7, 15, 2, 0.5], [6, 3, 0, 8, 2], [8, 5, 7, 0, 1], [1, 7, 9, 1, 4], [2, 0, 12, 6, 1], [4, 2, 5, 5, 1], [5, 7, 9, 3, 1]];
for (const [amp, ganho, tone, cab, nivel] of casos) {
  const x = entrada.map((v) => v * nivel);
  const fin = path.join(tmp, 'in.f32'), fj = path.join(tmp, 'java.f32');
  fs.writeFileSync(fin, Buffer.from(x.buffer));
  execFileSync(java, [ref, upPath, String(amp), String(ganho), String(tone), String(cab), fin, fj]);
  const yj = new Float32Array(fs.readFileSync(fj).buffer.slice(0));
  const ampSec = Array.from(up.slice(0x100 + 0x60000 + amp * 0x1000, 0x100 + 0x61000 + amp * 0x1000));
  const toneB = tone >= 0 ? S.toneDoUp(up, tone) : null;
  const irB = cab > 0 ? Array.from(up.slice(0x100 + 0x69000 + (cab - 1) * 0x1000, 0x100 + 0x69000 + (cab - 1) * 0x1000 + 0x808)) : null;
  const yjs = S.criar(ampSec, ganho, toneB, irB, 1).processar(x);
  let dmax = 0, rms = 0, nan = 0; for (let i = 0; i < x.length; i++) { if (!isFinite(yjs[i])) nan++; dmax = Math.max(dmax, Math.abs(yjs[i] - yj[i])); rms += yjs[i] * yjs[i]; }
  rms = Math.sqrt(rms / x.length);
  const ok = dmax < 1e-5 && nan === 0 && rms > 1e-4;
  if (!ok) falhas++;
  console.log((ok ? 'OK    ' : 'FALHOU') + ` amp ${amp} ganho ${ganho} tone ${tone} cab ${cab} nivel ${nivel}: dif. max JS x Java ${dmax.toExponential(2)}, rms saida ${rms.toFixed(4)}`);
}
console.log(falhas === 0 ? 'TODOS OS TESTES OK' : falhas + ' FALHA(S)');
process.exit(falhas ? 1 : 0);
