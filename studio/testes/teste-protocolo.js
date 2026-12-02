// Testes da biblioteca do editor contra dados REAIS ja validados (rodar: node teste-protocolo.js <arquivo.up> <amps-dados.json>)
const P = require('../protocolo.js');
const fs = require('fs');
let falhas = 0;
function ok(nome, cond, extra) { console.log((cond ? 'OK    ' : 'FALHOU') + ' ' + nome + (extra ? ' | ' + extra : '')); if (!cond) falhas++; }
const hex = (a) => a.map((b) => b.toString(16).padStart(2, '0')).join(' ');

// 1) quadros que ja funcionaram no pedal (gerados pelo script C#/PowerShell e respondidos corretamente)
ok('identidade = quadro do CubeSuite', hex(P.identityRequest()) === 'f0 00 32 45 00 00 00 40 7f f7', hex(P.identityRequest()));
ok('ler mem4 0xC00700 (16 B)', hex(P.readRequest(4, 0x003cc0a0, 16)) === 'f0 00 32 0d 41 00 00 00 02 20 01 73 01 00 02 00 00 4f 00 f7');
ok('ler mem4 0x804030 (16 B)', hex(P.readRequest(4, 0xfffcf9d0, 16)) === 'f0 00 32 0d 41 00 00 00 02 50 73 73 7f 0f 02 00 00 27 00 f7');
ok('ler mem4 ROM 0x68C24', hex(P.readRequest(4, 0xff8345c4, 16)).startsWith('f0 00 32 0d 41'));

// 2) resposta de identidade capturada do pedal de Gabriel
const resp = 'F0-00-32-45-58-01-00-40-29-49-1C-0D-7A-54-65-50-3A-62-4A-09-0A-26-2C-1E-10-20-40-00-01-12-60-04-0A-15-2C-5C-40-11-43-07-F7'.split('-').map((x) => parseInt(x, 16));
const r = P.parse(resp);
ok('decodifica resposta de identidade', r && r.type === 0x11 && String.fromCharCode(...r.content.slice(0, 14)) === 'SINCO-CubeBaby', r && String.fromCharCode(...r.content.slice(0, 14)));
ok('ida e volta enc7/dec7', (() => { const a = Array.from({ length: 300 }, (_, i) => (i * 37) & 0xff); return hex(P.dec7(P.enc7(a)).slice(0, 300)) === hex(a); })());

// 3) preset de fabrica (banco #1 do log) decodificado
const fab = [7, 7, 9, 5, 0x34, 0x41, 0x14, 0x1e, 7, 4, 1, 1, 1, 0, 0, 0];
const pr = P.decodePreset(fab);
ok('preset A de fabrica', pr.amp === 7 && pr.ganho === 7 && pr.tone === 9 && pr.reverb === 5 && pr.cab === 4 && pr.modulacaoTipo === 'desligada' && pr.delayAmostras === 2400 + 450 * 20);

// 4) amps lidos do .up x simulador Java (AmpSim) ja validado
if (process.argv[2] && process.argv[3]) {
  const up = fs.readFileSync(process.argv[2]); const ref = JSON.parse(fs.readFileSync(process.argv[3], 'utf8'));
  let maxErr = 0;
  for (let n = 0; n < 9; n++) {
    const o = P.MAP.upOffset + P.MAP.amp(n); const a = P.decodeAmp(Array.from(up.slice(o, o + 0x62c))); const j = ref.amps[n];
    for (let i = 0; i < 8; i++) maxErr = Math.max(maxErr, Math.abs(a.preGanho[i] - j.preganho[i]) / (Math.abs(j.preganho[i]) + 1e-9));
    for (let i = 0; i < 256; i++) maxErr = Math.max(maxErr, Math.abs(a.curva[i] - j.curva[i]));
    for (let k = 0; k < ref.freqs.length; k++) maxErr = Math.max(maxErr, Math.abs(P.cascadeDb(a.filtroEntrada, ref.freqs[k], 96000) - j.pre[k]) / 100, Math.abs(P.cascadeDb(a.filtroSaida, ref.freqs[k], 96000) - j.post[k]) / 100);
    if (Math.abs(a.limiarClipper - j.clip) > 1e-3 || Math.abs(a.mixProcessado - j.mixProc) > 1e-3) maxErr = 1;
  }
  ok('9 amps: pre-ganho, curva, filtros e clipper = simulador Java', maxErr < 1e-3, 'erro maximo ' + maxErr.toExponential(2));
}
// 5) IR de fabrica: bloco de 2056 B, 512 amostras, ultimo float nao zero dentro do bloco
if (process.argv[2]) {
  const up = fs.readFileSync(process.argv[2]); let bom = true;
  for (let n = 0; n < 8; n++) { const o = P.MAP.upOffset + P.MAP.ir(n); const ir = P.decodeIr(Array.from(up.slice(o, o + P.MAP.irLen)));
    if (ir.flag !== 1 || ir.amostras.length !== 512 || ir.amostras[511] === 0 || up.readUInt32LE(o + P.MAP.irLen) !== 0) bom = false; }
  ok('8 IRs de fabrica: 2056 B, flag 1, 512 amostras, zero depois do bloco', bom);
}
console.log(falhas === 0 ? 'TODOS OS TESTES OK' : falhas + ' FALHA(S)');
process.exit(falhas ? 1 : 0);
