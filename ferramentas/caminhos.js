// Pastas do projeto, num lugar só (três áreas em 01/12/2026; em 07/12 o firmware original foi para o REA_Cubebaby_Original e ficou só referencia/). Só localiza; não roda nada.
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
  REFERENCIA: path.join(RAIZ, 'referencia'),                           // cópia mínima do que vem do firmware original (07/12): o resto fica no REA_Cubebaby_Original
  REF_DSP_AMP: path.join(RAIZ, 'referencia', 'dsp', 'amp'),            // AmpRender.java (referência do simulador do Studio) e relatorios/amps-dados.json
  REF_BASE: path.join(RAIZ, 'referencia', 'sistema', 'base'),          // pilha-estatica.js e pilha/ (indiretas por núcleo)
  FABRICA: path.join(RAIZ, 'referencia', 'fabrica'),                   // .up A, B e C da fabricante (build e testes)
  GRAVACAO_TESTE: path.join(RAIZ, 'referencia', 'gravacao-teste'),      // amp3_original.bin e amp3_teste_menos12dB.bin (teste-gravacao.js)
  RELATORIOS: path.join(RAIZ, 'referencia', 'dsp', 'amp', 'relatorios'), // amps-dados.json (testes do Studio)
  FIRMWARE_NOVO: path.join(RAIZ, 'firmware-novo'),                     // firmware novo
  DSP: path.join(RAIZ, 'firmware-novo', 'dsp'),                       // áudio, 1 pasta por bloco da cadeia
  DSP_COMUM: path.join(RAIZ, 'firmware-novo', 'dsp', 'comum'),        // utilitários matemáticos e filtros
  DSP_AMP: path.join(RAIZ, 'firmware-novo', 'dsp', 'amp'),            // amplificador original + EQ3 + Master
  DSP_IR: path.join(RAIZ, 'firmware-novo', 'dsp', 'ir'),              // gabinete / IR 512 taps
  DSP_MOD: path.join(RAIZ, 'firmware-novo', 'dsp', 'modulacao'),      // 6 modulações mono/estéreo
  DSP_DELAY: path.join(RAIZ, 'firmware-novo', 'dsp', 'delay'),        // delay Digital/Analog/Tape + Ping-Pong
  DSP_REVERB: path.join(RAIZ, 'firmware-novo', 'dsp', 'reverb'),      // reverb Room/Hall/Plate/Spring/Cloud
  DSP_SAIDA: path.join(RAIZ, 'firmware-novo', 'dsp', 'saida'),        // saída / volume / master
  SISTEMA: path.join(RAIZ, 'firmware-novo', 'sistema'),                // controle do pedal fora do DSP
  SISTEMA_BASE: path.join(RAIZ, 'firmware-novo', 'sistema', 'base'),   // ganchos, cadeia livre, presets 0x5F000 e saída estéreo
  VERSOES: path.join(RAIZ, 'firmware-novo', 'versoes'),                // só receitas (projeto.json, construir.js)
  TESTES_FN: path.join(RAIZ, 'firmware-novo', 'testes'),
  STUDIO: path.join(RAIZ, 'studio'),                                   // Cube Baby Studio
};
// pasta dos .up A, B e C da fabricante
C.UPS = path.join(C.FABRICA, '10. Firmwares 7.6.22 (A, B and C)');
C.UP_A = path.join(C.UPS, 'cubebaby_A_20220706.up');
module.exports = C;
