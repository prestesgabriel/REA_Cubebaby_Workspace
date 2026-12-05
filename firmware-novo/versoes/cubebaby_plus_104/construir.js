// Receita do patch permanente Cube Baby Plus 1.0.4 (Twin no slot 1 + EQ 4 bandas e Master por preset nos slots 2-9 + Volume Master global no no 0x13), 100% offline.
// Fontes em dsp/ e sistema/ (ver projeto.json): (1) gera cubebaby_plus_104/quente_bin.h de dsp/amp/quente_101.c com MARCA_101="T102"
// (a mesma parte quente do cubebaby_plus_103, usada por sistema/base/gancho_104.c); (2) roda patch.js com ganchos no13 e no17.
// Uso: node construir.js [pasta de saida]
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../../patch.js');
const { gerarQuenteBin } = require('../quente-bin.js');
const externas = require('../../../ferramentas/externas.js');

const AQUI = __dirname;
const SAIDA_PADRAO = path.join(AQUI, '..', '..', 'saidas', 'cubebaby_plus_104');
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function construir(saidaArg) {
  if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
  gerarQuenteBin(AQUI, ['-DMARCA_101=0x32303154u']);
  const saida = saidaArg ? path.resolve(saidaArg) : SAIDA_PADRAO;
  fs.mkdirSync(path.dirname(saida), { recursive: true });
  fs.rmSync(saida, { recursive: true, force: true });
  const r = gerar(path.join(AQUI, 'projeto.json'), saida);
  const up = fs.readFileSync(path.join(saida, 'firmware.up'));
  console.log('Flash (0xC50000): ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up));
  console.log('no13 (0x49A5C) = ' + hex(up.readUInt32LE(0x49A5C)) + '; master_no_13 | 1 = ' + hex(r.simbolos.master_no_13 | 1));
  console.log('no17 (0x49A60) = ' + hex(up.readUInt32LE(0x49A60)) + '; motor_no_17 | 1 = ' + hex(r.simbolos.motor_no_17 | 1));
  return r;
}

module.exports = { construir, SAIDA_PADRAO };
if (require.main === module) {
  try {
    construir(process.argv[2]);
  } catch (e) {
    console.error('ERRO: ' + e.message);
    process.exit(1);
  }
}
