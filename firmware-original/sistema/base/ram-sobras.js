// L9 (RAM livre): procura TODAS as referências estáticas a uma faixa de RAM nas imagens de código conhecidas.
// Só leitura de arquivos. Uso: node ram-sobras.js <ini_hex> <fim_hex> [margem_hex]
// Imagens: .up A (flash, CPU = desl + 0xBFFF00), RAM lida do pedal (0x800000-0x83F000, leituras 1 e 2), ROM 0x0-0x70000.
// Métodos: (1) palavra de 32 bits (alinhada a 2) com valor na faixa [ini-margem, fim+margem);
//          (2) par MOVW/MOVT (Thumb-2) que monta um endereço na mesma faixa.
'use strict';
const fs = require('fs'), path = require('path');
const R = path.resolve(__dirname, '..', '..', '..'); // raiz do projeto (este script fica em firmware-original/sistema/base/)
const ini = parseInt(process.argv[2], 16), fim = parseInt(process.argv[3], 16), mar = parseInt(process.argv[4] || '0', 16);
const lo = ini - mar, hi = fim + mar;
const imgs = [
  ['up-A', path.join(R, 'firmware-original', 'fabrica', '10. Firmwares 7.6.22 (A, B and C)', 'cubebaby_A_20220706.up'), 0xBFFF00],
  ['ram-1', path.join(R, 'backup', 'ram-medicao-20261128', 'ram1_0x800000-0x83F000.bin'), 0x800000],
  ['ram-2', path.join(R, 'backup', 'ram-medicao-20261128', 'ram2_0x800000-0x83F000.bin'), 0x800000],
  ['rom', path.join(R, 'backup', 'rom', 'rom_0x00000-0x70000_passada1.bin'), 0x0],
];
const h = (d, o) => d[o] | (d[o + 1] << 8);
const w = (d, o) => (d[o] | (d[o + 1] << 8) | (d[o + 2] << 16) | (d[o + 3] << 24)) >>> 0;
// MOVW/MOVT T3: hw1 = 11110 i 10 0 1 0 0 imm4 (MOVW) / 11110 i 10 1 1 0 0 imm4 (MOVT); hw2 = 0 imm3 Rd imm8
function movImm(d, o) { const a = h(d, o), b = h(d, o + 2); if ((b & 0x8000) !== 0) return null;
  let t; if ((a & 0xFBF0) === 0xF240) t = 'W'; else if ((a & 0xFBF0) === 0xF2C0) t = 'T'; else return null;
  const imm = ((a & 0xF) << 12) | (((a >> 10) & 1) << 11) | (((b >> 12) & 7) << 8) | (b & 0xFF); return { t, rd: (b >> 8) & 0xF, imm }; }
let total = 0;
for (const [nome, arq, base] of imgs) {
  const d = fs.readFileSync(arq); const achados = [];
  for (let o = 0; o + 4 <= d.length; o += 2) {
    const v = w(d, o); if (v >= lo && v < hi) achados.push(`palavra @0x${(base + o).toString(16)} = 0x${v.toString(16)}${o % 4 ? ' (desalinhada)' : ''}`);
    const m = movImm(d, o); if (m && m.t === 'W') { // procura MOVT para o mesmo registrador nas próximas 8 instruções
      for (let k = o + 4; k < o + 36 && k + 4 <= d.length; k += 2) { const n = movImm(d, k); if (n && n.t === 'T' && n.rd === m.rd) {
        const v2 = ((n.imm << 16) | m.imm) >>> 0; if (v2 >= lo && v2 < hi) achados.push(`MOVW/MOVT @0x${(base + o).toString(16)} r${m.rd} = 0x${v2.toString(16)}`); break; } } }
  }
  console.log(`== ${nome} (${d.length} B): ${achados.length} achado(s) em [0x${lo.toString(16)}, 0x${hi.toString(16)})`);
  for (const a of achados) console.log('  ' + a); total += achados.length;
}
console.log(`TOTAL ${total}`);
