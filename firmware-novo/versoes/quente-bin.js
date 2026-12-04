// Auxiliar comum das receitas de versoes/: compila a parte QUENTE do amp (dsp/amp/quente_101.c) ligada em 0x8359C0 e
// grava o quente_bin.h da versão (array u32 + tag FNV-1a), que o gancho de sistema/base/ inclui (projeto.json: "incluir": ["."]).
// Offline; nada vai ao pedal. Precisa do compilador ARM 15.3.rel2 (ferramentas/externas.js).
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { execFileSync } = require('child_process');
const externas = require('../../ferramentas/externas.js');

const FONTE = path.join(__dirname, '..', 'dsp', 'amp', 'quente_101.c');
const CODIGO_INI = 0x8359C0, FIM = 0x836000;
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
  '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
  '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function fnv1a(buf) {
  let h = 0x811C9DC5;
  for (const x of buf) h = Math.imul(h ^ x, 0x01000193) >>> 0;
  return h || 1;
}

// pastaVersao: versoes/twinXXX (recebe obj/ e quente_bin.h); defines: ex. ['-DMARCA_101=0x32303154u']
function gerarQuenteBin(pastaVersao, defines = []) {
  if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
  const t = (n, a) => execFileSync(externas.arm(n), a, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
  const OBJ = path.join(pastaVersao, 'obj');
  fs.mkdirSync(OBJ, { recursive: true });
  t('gcc', [...FLAGS, ...defines, '-fstack-usage', '-c', FONTE, '-o', path.join(OBJ, 'quente_101.o')]);
  t('ld', ['-Ttext=' + hex(CODIGO_INI), '--no-undefined', '-e', 'quente_101', '-o', path.join(OBJ, 'quente_101.elf'), path.join(OBJ, 'quente_101.o')]);
  const secoes = t('size', ['-A', path.join(OBJ, 'quente_101.elf')]);
  if (/\.(data|bss|rodata)\s+[1-9]/.test(secoes)) throw new Error('quente_101 usa .data/.bss/.rodata:\n' + secoes);
  if (!/^008359c0 T quente_101$/m.test(t('nm', [path.join(OBJ, 'quente_101.elf')]))) throw new Error('quente_101 nao esta em 0x8359C0');

  const binRawPath = path.join(OBJ, 'quente_101.bin');
  t('objcopy', ['-O', 'binary', '-j', '.text', path.join(OBJ, 'quente_101.elf'), binRawPath]);
  let qBin = fs.readFileSync(binRawPath);
  if (qBin.length % 4) qBin = Buffer.concat([qBin, Buffer.alloc(4 - (qBin.length % 4))]);
  if (CODIGO_INI + qBin.length > FIM) throw new Error('quente_101 nao cabe na RAM: ' + qBin.length + ' B');

  const words = [];
  for (let i = 0; i < qBin.length; i += 4) words.push(hex(qBin.readUInt32LE(i)) + 'u');
  const hTxt = [
    '/* GERADO por versoes/' + path.basename(pastaVersao) + '/construir.js a partir de dsp/amp/quente_101.c' +
      (defines.length ? ' (' + defines.join(' ') + ')' : '') + ' (nao editar) */',
    `#define QUENTE_TAM   ${qBin.length}u`,
    `#define QUENTE_TAG   ${hex(fnv1a(qBin))}u`,
    `#define QUENTE_W0    ${words[0]}`,
    `#define QUENTE_WLAST ${words[words.length - 1]}`,
    `static const unsigned int QUENTE_BIN[${words.length}] = {`,
    ...Array.from({ length: Math.ceil(words.length / 8) }, (_, i) => '  ' + words.slice(i * 8, i * 8 + 8).join(', ') + ','),
    '};',
    '',
  ].join('\n');
  fs.writeFileSync(path.join(pastaVersao, 'quente_bin.h'), hTxt);
  console.log('Quente (RAM): ' + qBin.length + ' B em ' + hex(CODIGO_INI) + '..' + hex(CODIGO_INI + qBin.length - 1) + ' (limite ' + hex(FIM) + '); SHA256 ' + sha(qBin));
  return qBin;
}

module.exports = { gerarQuenteBin, FONTE, FLAGS, CODIGO_INI, FIM };
