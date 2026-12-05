// Receita do patch permanente Cube Baby Plus 1.0.2 (Twin no slot 1 + EQ 4 bandas nos slots 2-9), 100% offline. Fontes em dsp/ e sistema/:
// (1) compila dsp/amp/quente_101.c com MARCA_101="T102" ligado em 0x8359C0 -> gera cubebaby_plus_102/quente_bin.h;
// (2) roda patch.js com gancho no17 -> motor_no_17 (sistema/base/gancho_102.c) -> firmware-novo/saidas/cubebaby_plus_102/firmware.up.
// Uso: node construir.js
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../../patch.js');
const { gerarQuenteBin } = require('../quente-bin.js');

const AQUI = __dirname;
const SAIDA = path.join(AQUI, '..', '..', 'saidas', 'cubebaby_plus_102');
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

gerarQuenteBin(AQUI, ['-DMARCA_101=0x32303154u']);
fs.rmSync(SAIDA, { recursive: true, force: true });
const r = gerar(path.join(AQUI, 'projeto.json'), SAIDA);
const up = fs.readFileSync(path.join(SAIDA, 'firmware.up'));
console.log('Flash (0xC50000): ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up));
console.log('no17 (0x49A60) = ' + hex(up.readUInt32LE(0x49A60)) + '; motor_no_17 | 1 = ' + hex(r.simbolos.motor_no_17 | 1));
