// Pastas do projeto, num lugar só (reorganização em três áreas, 01/12/2026). Só localiza; não roda nada.
// Se uma pasta mudar de lugar, corrigir aqui (e no cube-*.ps1 que a citar) em vez de em cada script.
'use strict';
const path = require('path');
const RAIZ = path.resolve(__dirname, '..');
const C = {
  RAIZ,
  BACKUP: path.join(RAIZ, 'backup'),                                   // comum, só leitura (nunca mover)
  FERRAMENTAS: __dirname,                                              // comum: cube-*.ps1, externas.js, testes/
  CUBE_ROM: path.join(__dirname, 'cube-rom.ps1'),
  TESTES: path.join(__dirname, 'testes'),
  ORIGINAL: path.join(RAIZ, 'firmware-original'),                      // firmware original
  ANALISE: path.join(RAIZ, 'firmware-original', 'analise'),
  FABRICA: path.join(RAIZ, 'firmware-original', 'fabrica'),            // antes firmwares-zip-20261128/
  RELATORIOS: path.join(RAIZ, 'firmware-original', 'relatorios'),
  GRAVACAO_TESTE: path.join(RAIZ, 'firmware-original', 'gravacao-teste'),
  FIRMWARE_NOVO: path.join(RAIZ, 'firmware-novo'),                     // firmware novo
  STUDIO: path.join(RAIZ, 'studio'),                                   // Cube Baby Studio
};
// pasta dos .up A, B e C da fabricante
C.UPS = path.join(C.FABRICA, '10. Firmwares 7.6.22 (A, B and C)');
C.UP_A = path.join(C.UPS, 'cubebaby_A_20220706.up');
module.exports = C;
