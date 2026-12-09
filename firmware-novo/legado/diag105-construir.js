// Receita das 3 versões de DIAGNÓSTICO da trava da 1.0.5 (06/12), 100% offline; nada vai ao pedal.
//   diag105_fusivel   = 1.0.5 inteira (Twin + EQ5 + Master) com fusível de tempo e contadores em 0x80BE80 (diag_105.h)
//   diag105_so_twin   = só o nó 0x17 (Twin + EQ5) com fusível; nó 0x13 de fábrica
//   diag105_so_master = só o nó 0x13 (Master) com contadores; nó 0x17 de fábrica
// Uso: node diag105-construir.js [nome] [pasta de saída]   (sem nome: as 3, em firmware-novo/saidas/<nome>)
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../patch.js');
const { gerarQuenteBin } = require('./quente-bin.js');
const externas = require('../../ferramentas/externas.js');

const NOMES = ['diag105_fusivel', 'diag105_so_twin', 'diag105_so_master'];
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function construir(nome, saidaArg) {
  if (!NOMES.includes(nome)) throw new Error('versão desconhecida: ' + nome);
  if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
  const pasta = path.join(__dirname, nome);
  const proj = JSON.parse(fs.readFileSync(path.join(pasta, 'projeto.json'), 'utf8'));
  if (proj.ganchos.no17) gerarQuenteBin(pasta, ['-DMARCA_101=0x32303154u']);
  const saida = saidaArg ? path.resolve(saidaArg) : path.join(__dirname, '..', 'saidas', nome);
  fs.mkdirSync(path.dirname(saida), { recursive: true });
  fs.rmSync(saida, { recursive: true, force: true });
  const r = gerar(path.join(pasta, 'projeto.json'), saida);
  const up = fs.readFileSync(path.join(saida, 'firmware.up'));
  console.log(nome + ': ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up) +
    '; no13 ' + hex(up.readUInt32LE(0x49A5C)) + '; no17 ' + hex(up.readUInt32LE(0x49A60)));
  return r;
}

module.exports = { construir, NOMES };
if (require.main === module) {
  try {
    const nome = process.argv[2];
    if (nome) construir(nome, process.argv[3]); else for (const n of NOMES) construir(n);
  } catch (e) {
    console.error('ERRO: ' + e.message);
    process.exit(1);
  }
}
