// Pastas do projeto, num lugar só (reorganização em três áreas, 01/12/2026). Só localiza; não roda nada.
// Se uma pasta mudar de lugar, corrigir aqui (e no cube-*.ps1 que a citar) em vez de em cada script.
'use strict';
const path = require('path');
const RAIZ = path.resolve(__dirname, '..');
const C = {
  RAIZ,
  BACKUP: path.join(RAIZ, 'backup'),                                   // comum, só leitura (nunca mover)
  DOCS: path.join(RAIZ, 'docs'),
  DESCOBERTAS: path.join(RAIZ, 'docs', 'descobertas'),
  FERRAMENTAS: __dirname,                                              // comum: cube-*.ps1, externas.js, testes/
  FERRAMENTAS_LEGADO: path.join(__dirname, 'legado'),
  CUBE_ROM: path.join(__dirname, 'cube-rom.ps1'),
  TESTES: path.join(__dirname, 'testes'),
  ORIGINAL: path.join(RAIZ, 'firmware-original'),                      // firmware original
  ORIGINAL_DSP_AMP: path.join(RAIZ, 'firmware-original', 'dsp', 'amp'),           // análise por setor (04/12): amps (AmpRender.java...)
  ORIGINAL_BASE: path.join(RAIZ, 'firmware-original', 'sistema', 'base'),        // mapa de memória, boot, CRC, pilha-estatica.js e pilha/
  ORIGINAL_PRESETS: path.join(RAIZ, 'firmware-original', 'sistema', 'presets'),
  ORIGINAL_COMUNICACAO: path.join(RAIZ, 'firmware-original', 'sistema', 'comunicacao'), // UpTool.java, usb-descritores.js
  DECOMPILACAO: path.join(RAIZ, 'firmware-original', 'decompilacao'),            // decompilado v6 e scripts gerais do Ghidra (antes analise/)
  FABRICA: path.join(RAIZ, 'firmware-original', 'fabrica'),            // antes firmwares-zip-20261128/
  RELATORIOS: path.join(RAIZ, 'firmware-original', 'dsp', 'amp', 'relatorios'),   // amps-dados.json (testes do Studio)
  GRAVACAO_TESTE: path.join(RAIZ, 'firmware-original', 'gravacao-teste'),
  FIRMWARE_NOVO: path.join(RAIZ, 'firmware-novo'),                     // firmware novo
  DSP: path.join(RAIZ, 'firmware-novo', 'dsp'),                       // áudio, 1 pasta por bloco da cadeia (04/12)
  DSP_AMP: path.join(RAIZ, 'firmware-novo', 'dsp', 'amp'),             // antes firmware-novo/motor/
  DSP_SAIDA: path.join(RAIZ, 'firmware-novo', 'dsp', 'saida'),         // volume master no nó 0x13
  SISTEMA: path.join(RAIZ, 'firmware-novo', 'sistema'),                // controle do pedal fora do DSP
  SISTEMA_BASE: path.join(RAIZ, 'firmware-novo', 'sistema', 'base'),   // ganchos nos nós do firmware original
  VERSOES: path.join(RAIZ, 'firmware-novo', 'versoes'),                // só receitas (projeto.json, construir.js)
  PROTOTIPOS: path.join(RAIZ, 'firmware-novo', 'prototipos'),          // histórico/regressão (nada de produção usa)
  TESTES_FN: path.join(RAIZ, 'firmware-novo', 'testes'),
  STUDIO: path.join(RAIZ, 'studio'),                                   // Cube Baby Studio
};
// pasta dos .up A, B e C da fabricante
C.UPS = path.join(C.FABRICA, '10. Firmwares 7.6.22 (A, B and C)');
C.UP_A = path.join(C.UPS, 'cubebaby_A_20220706.up');
module.exports = C;
