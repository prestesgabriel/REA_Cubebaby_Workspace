// Gera meiabanda.h: filtro meia-banda da sobreamostragem 2x do motor (48 -> 96 kHz e volta).
// Sinc janelado (Kaiser, beta 7), N = 55 coeficientes; medido: queda <= 0,001 dB até 18 kHz, rejeição >= 70 dB a partir de 28 kHz.
// Uso: node gerar-meiabanda.js   (reescreve meiabanda.h ao lado; o teste confere a resposta de novo)
'use strict';
const fs = require('fs'), path = require('path');
const N = 55, BETA = 7, M = (N - 1) / 2;
function I0(x) { let s = 1, t = 1; for (let k = 1; k < 40; k++) { t *= (x / 2) / k; s += t * t; } return s; }
const h = [];
for (let n = 0; n < N; n++) { const k = n - M; const s = k === 0 ? 0.5 : Math.sin(Math.PI * k / 2) / (Math.PI * k); const r = 2 * n / (N - 1) - 1; h.push(s * I0(BETA * Math.sqrt(1 - r * r)) / I0(BETA)); }
const S = h.reduce((a, b) => a + b, 0); for (let i = 0; i < N; i++) h[i] /= S;
// meia-banda: só os termos ímpares (k = n - M ímpar) são não nulos, mais o centro = 0,5
const imp = []; for (let n = 0; n < N; n++) if ((n - M) % 2 !== 0) imp.push(h[n]);
const linhas = [
  '/* Gerado por gerar-meiabanda.js (não editar à mão). Meia-banda Kaiser beta 7, N = 55, para 2x (96 kHz). */',
  '#ifndef MEIABANDA_H', '#define MEIABANDA_H',
  `#define MB_N ${N}`, `#define MB_NIMP ${imp.length}`,
  `#define MB_CENTRO ${h[M].toPrecision(9)}f`,
  '/* coeficientes ímpares, do primeiro ao último (simétricos) */',
  'static const float MB_IMP[MB_NIMP] = {', ...imp.map((v, i) => `  ${v.toPrecision(9)}f${i < imp.length - 1 ? ',' : ''}`), '};', '#endif', ''];
fs.writeFileSync(path.join(__dirname, 'meiabanda.h'), linhas.join('\n'));
console.log('meiabanda.h gerado: N', N, 'ímpares', imp.length, 'centro', h[M]);
