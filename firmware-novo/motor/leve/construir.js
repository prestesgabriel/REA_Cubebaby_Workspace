// Monta o Twin leve (offline, nada vai ao pedal): (1) patch da parte fria com o patch.js -> saidas/motor-leve (só flash
// 0x50000+, sem gancho); (2) enderecos.h com leve_iniciar / leve_knobs / leve_controle / PERFIL_TWIN tirados do nm desse patch;
// (3) parte quente twin_leve.c ligada em 0x8359C0 -> twin_leve.bin; (4) trampolim (ldr.w pc,[pc] -> 0x8359C1) -> trampolim.bin.
// Uso: node construir.js
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { execFileSync } = require('child_process');
const { gerar } = require('../../patch.js');
const externas = require('../../../ferramentas/externas.js');
if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
const t = (n, a) => execFileSync(externas.arm(n), a, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
const AQUI = __dirname, SAIDA = path.join(AQUI, '..', '..', 'saidas', 'motor-leve'), OBJ = path.join(AQUI, 'obj');
const CODIGO_INI = 0x8359C0, FIM = 0x836000;
const sha = (f) => crypto.createHash('sha256').update(fs.readFileSync(f)).digest('hex').toUpperCase();
const hex = (v) => '0x' + v.toString(16).toUpperCase();

fs.rmSync(SAIDA, { recursive: true, force: true });
const r = gerar(path.join(AQUI, 'projeto.json'), SAIDA);
const nm = t('nm', [path.join(SAIDA, 'obj', 'firmware.elf')]);
const sim = (n) => { const m = nm.match(new RegExp('^([0-9a-f]{8}) [TtR] ' + n + '$', 'm')); if (!m) throw new Error('símbolo ausente: ' + n); return parseInt(m[1], 16); };
const end = { END_LEVE_INICIAR: sim('leve_iniciar'), END_LEVE_CONTROLE: sim('leve_controle'), END_LEVE_KNOBS: sim('leve_knobs'), END_PERFIL_TWIN: sim('PERFIL_TWIN') };
fs.writeFileSync(path.join(AQUI, 'enderecos.h'), '/* GERADO pelo construir.js a partir do nm de saidas/motor-leve (não editar) */\n' +
  Object.entries(end).map(([k, v]) => `#define ${k} ${hex(v)}u`).join('\n') + '\n');

fs.mkdirSync(OBJ, { recursive: true });
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common', '-Wall', '-Wextra', '-Werror',
  '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno', '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];
t('gcc', [...FLAGS, '-c', path.join(AQUI, 'twin_leve.c'), '-o', path.join(OBJ, 'twin_leve.o')]);
t('ld', ['-Ttext=' + hex(CODIGO_INI), '--no-undefined', '-e', 'twin_leve', '-o', path.join(OBJ, 'twin_leve.elf'), path.join(OBJ, 'twin_leve.o')]);
const secoes = t('size', ['-A', path.join(OBJ, 'twin_leve.elf')]);
if (/\.(data|bss|rodata)\s+[1-9]/.test(secoes)) throw new Error('a parte quente usa .data/.bss/.rodata:\n' + secoes);
if (!/^008359c0 T twin_leve$/m.test(t('nm', [path.join(OBJ, 'twin_leve.elf')]))) throw new Error('twin_leve não está em 0x8359C0');
t('objcopy', ['-O', 'binary', '-j', '.text', path.join(OBJ, 'twin_leve.elf'), path.join(AQUI, 'twin_leve.bin')]);
const tam = fs.statSync(path.join(AQUI, 'twin_leve.bin')).size;
if (CODIGO_INI + tam > FIM) throw new Error('parte quente não cabe: ' + tam + ' B');
fs.writeFileSync(path.join(OBJ, 'tr.s'), '.syntax unified\n.thumb\n.text\n.global trampolim\ntrampolim:\n  ldr.w pc, [pc, #0]\n  .word ' + hex(CODIGO_INI | 1) + '\n');
t('as', ['-mcpu=cortex-m4', '-mthumb', path.join(OBJ, 'tr.s'), '-o', path.join(OBJ, 'tr.o')]);
t('ld', ['-Ttext=0x80BC80', '-e', 'trampolim', '-o', path.join(OBJ, 'tr.elf'), path.join(OBJ, 'tr.o')]);
t('objcopy', ['-O', 'binary', path.join(OBJ, 'tr.elf'), path.join(AQUI, 'trampolim.bin')]);

console.log('Parte fria (flash): ' + r.codigo.length + ' B em 0xC50000; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(path.join(SAIDA, 'firmware.up')));
console.log('Endereços: ' + Object.entries(end).map(([k, v]) => k + ' = ' + hex(v)).join(', '));
console.log('Parte quente (RAM): ' + tam + ' B em ' + hex(CODIGO_INI) + ' até ' + hex(CODIGO_INI + tam) + ' (limite ' + hex(FIM) + '); SHA256 ' + sha(path.join(AQUI, 'twin_leve.bin')));
console.log('Trampolim: ' + fs.readFileSync(path.join(AQUI, 'trampolim.bin')).toString('hex') + ' SHA256 ' + sha(path.join(AQUI, 'trampolim.bin')));
