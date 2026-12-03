// Monta o patch permanente Twin 1.0.2 (Twin no slot 1 + EQ 4 bandas nos slots 2-9), 100% offline:
// (1) compila ../twin101/quente_101.c com MARCA_101="T102" ligado em 0x8359C0 -> gera twin102/quente_bin.h;
// (2) roda patch.js com gancho no17 -> motor_no_17 -> firmware-novo/saidas/twin-102/firmware.up.
// Uso: node construir.js
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { execFileSync } = require('child_process');
const { gerar } = require('../../patch.js');
const externas = require('../../../ferramentas/externas.js');
if (!externas.armBin()) throw new Error(externas.ARM_FALTA);

const t = (n, a) => execFileSync(externas.arm(n), a, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
const AQUI = __dirname;
const SAIDA = path.join(AQUI, '..', '..', 'saidas', 'twin-102');
const OBJ = path.join(AQUI, 'obj');
const CODIGO_INI = 0x8359C0, FIM = 0x836000;
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function fnv1a(buf) {
  let h = 0x811C9DC5;
  for (const x of buf) h = Math.imul(h ^ x, 0x01000193) >>> 0;
  return h || 1;
}

fs.mkdirSync(OBJ, { recursive: true });
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
  '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
  '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];

t('gcc', [...FLAGS, '-DMARCA_101=0x32303154u', '-fstack-usage', '-c', path.join(AQUI, '..', 'twin101', 'quente_101.c'), '-o', path.join(OBJ, 'quente_101.o')]);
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
const tag = fnv1a(qBin);
const hTxt = [
  '/* GERADO pelo construir.js de twin102 a partir de ../twin101/quente_101.c (nao editar) */',
  `#define QUENTE_TAM   ${qBin.length}u`,
  `#define QUENTE_TAG   ${hex(tag)}u`,
  `#define QUENTE_W0    ${words[0]}`,
  `#define QUENTE_WLAST ${words[words.length - 1]}`,
  `static const unsigned int QUENTE_BIN[${words.length}] = {`,
  ...Array.from({ length: Math.ceil(words.length / 8) }, (_, i) => '  ' + words.slice(i * 8, i * 8 + 8).join(', ') + ','),
  '};',
  '',
].join('\n');
fs.writeFileSync(path.join(AQUI, 'quente_bin.h'), hTxt);

fs.rmSync(SAIDA, { recursive: true, force: true });
const r = gerar(path.join(AQUI, 'projeto.json'), SAIDA);
const up = fs.readFileSync(path.join(SAIDA, 'firmware.up'));
console.log('Quente (RAM): ' + qBin.length + ' B em ' + hex(CODIGO_INI) + '..' + hex(CODIGO_INI + qBin.length - 1) + ' (limite ' + hex(FIM) + '); SHA256 ' + sha(qBin));
console.log('Flash (0xC50000): ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up));
console.log('no17 (0x49A60) = ' + hex(up.readUInt32LE(0x49A60)) + '; motor_no_17 | 1 = ' + hex(r.simbolos.motor_no_17 | 1));
