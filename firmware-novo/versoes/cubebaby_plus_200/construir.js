// Constrói o firmware Cube Baby Plus 2.0:
//  1) Compila ram_trampoline.c em 0x80BC80 e gera ram_trampoline_bin.h (<= 112 B);
//  1b) Compila o blob do REV/MOD/saída (ram_dsp.c + mod/reverb/math/saida) em 0x81528C; DLY e math vão para a RAM2 (0x8331D4, 0x832484) e gera ram_dsp_bin.h (<= 8.180 B, 10/12);
//  2) Executa firmware-novo/patch.js gerando firmware-novo/saidas/cubebaby_plus_200/firmware.up;
//  3) Valida limites de código (<= 61440 B), setor 0x5F000 zerado no .up, zero .data/.bss e -fstack-usage.
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), crypto = require('crypto');
const { execFileSync } = require('child_process');

const DIR = __dirname;
const RAIZ = path.resolve(DIR, '..', '..', '..');
const CAM = require(path.join(RAIZ, 'ferramentas', 'caminhos.js'));
const EXT = require(path.join(CAM.FERRAMENTAS, 'externas.js'));

const PROJETO = path.join(DIR, 'projeto.json');
const SAIDA = path.join(CAM.FIRMWARE_NOVO, 'saidas', 'cubebaby_plus_200');
const TRAMP_SRC = path.join(CAM.SISTEMA_BASE, 'ram_trampoline.c');
const XIP_SRC = path.join(CAM.SISTEMA_BASE, 'ram_xip_lock.c');
const TRAMP_HDR = path.join(DIR, 'ram_trampoline_bin.h');
const RAMDSP_HDR = path.join(DIR, 'ram_dsp_bin.h');
const RAMDSP_FONTES = [
  path.join(CAM.SISTEMA_BASE, 'ram_dsp.c'),
  path.join(CAM.DSP, 'modulacao', 'mod_orig.c'),
  path.join(CAM.DSP, 'reverb', 'reverb_orig.c'),
  path.join(CAM.DSP, 'comum', 'math_cb2.c'),
  path.join(CAM.DSP, 'saida', 'saida_cb2.c'), // 13/12: cb2_saida_finalizar saiu de 0x832BE0 (nós de fábrica)
];
const RAM2_DLY_FONTES = [
  path.join(CAM.DSP, 'delay', 'delay_orig.c'),
  path.join(CAM.DSP, 'comum', 'math_cb2.c'),
];
const RAM2_DLY_KEEP = ['.text.cb2_delay_processar*'];
const RAM2_MATH_FONTES = [
  path.join(CAM.SISTEMA_BASE, 'ram2_math.c'),
  path.join(CAM.DSP, 'comum', 'math_cb2.c'),
];
const RAM2_DLY_BASE = 0x008331D4;
// 13/12: termina em 0x833B73. 0x833B74..0x833BF3 é o FIR que o afinador de fábrica chama (0x833DC4, nó 13 no modo 4:
// bl 0x833B74 em 0x833DEA); o mapa de 10/12 o dava como livre.
const RAM2_DLY_MAX = 2464; // 0x8331D4..0x833B73
// 13/12: 0x832BE0..0x832E47 NÃO é usada: ali estão os nós 0x17 (0x832C10) e 0x13 (0x832D24) de fábrica, que o boot e o
// afinador chamam por NO17_ORIG/NO13_ORIG (o F10 98E0F0C4 pôs código ali e travou no boot).
const RAM2_MATH_BASE = 0x00832484;
const RAM2_MATH_MAX = 744; // 0x832484..0x83276B (livre sem fusível)
const RAMDSP_BASE = 0x0081528C;
const RAMDSP_OPCOES = ['-Oz', '-fno-inline-functions-called-once'];
const RAMDSP_MAX = 0x00817280 - RAMDSP_BASE; // 8.180 B: magic/flags em 0x817280..0x817289
const PATCH_JS = path.join(CAM.FIRMWARE_NOVO, 'patch.js');

const OPCOES_BASE = [
  '-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib',
  '-fno-builtin', '-fno-common', '-Wall', '-Wextra', '-Werror',
];
const OPCOES_FPU = [
  '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
  '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion',
];

function tool(nome, args) {
  const exe = EXT.arm(nome);
  if (!exe) throw new Error(EXT.ARM_FALTA);
  return execFileSync(exe, args, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
}

// Lança erro se o ELF tem seções .data ou .bss com tamanho > 0 (só código e constantes são permitidos).
function semDadosBss(elf, nome) {
  const secs = tool('size', ['-A', '-x', elf]).split(/\r?\n/).map((l) => l.trim().split(/\s+/));
  for (const col of secs) {
    if (col.length >= 3 && /^\.(data|bss)/.test(col[0]) && parseInt(col[1], 16) > 0) {
      throw new Error(nome + ' usa ' + col[0]);
    }
  }
}

// opc (09/12, versões de diagnóstico): { definesXip: ['CB2_XIP_WFE=1'], opcoesXip: ['-Oz'], cabecalho: <caminho do .h> }.
// Sem opc = build normal (bytes iguais aos de antes).
function compilarTrampolim(tmp, opc = {}) {
  const obj = path.join(tmp, 'tramp.o');
  const ld = path.join(tmp, 'tramp.ld');
  const elf = path.join(tmp, 'tramp.elf');
  const bin = path.join(tmp, 'tramp.bin');

  tool('gcc', [...OPCOES_BASE, '-c', TRAMP_SRC, '-o', obj]);
  fs.writeFileSync(ld, [
    'SECTIONS {',
    '  . = 0x0080BC80;',
    '  .text : { *(.text.park*) *(.text.commit*) *(.text*) *(.rodata*) }',
    '}',
  ].join('\n'));
  tool('ld', ['-T', ld, '--no-undefined', '-o', elf, obj]);

  semDadosBss(elf, 'ram_trampoline');

  tool('objcopy', ['-O', 'binary', '-j', '.text', elf, bin]);
  const bytes = fs.readFileSync(bin);
  if (bytes.length === 0 || bytes.length > 112) {
    throw new Error('ram_trampoline excedeu 112 B: ' + bytes.length + ' B');
  }

  const syms = {};
  for (const l of tool('nm', [elf]).split(/\r?\n/)) {
    const m = l.match(/^([0-9a-fA-F]{8}) [Tt] (\S+)$/);
    if (m) syms[m[2]] = (parseInt(m[1], 16) - 0x0080BC80) & ~1;
  }
  if (!('cb2_core1_park' in syms) || !('cb2_flash_commit_ram' in syms)) {
    throw new Error('simbolos do trampolim ausentes no ELF');
  }

  /* Compila ram_xip_lock.c em 0x0080BF50 (<= 160 B antes de 0x0080BFF0) */
  const xObj = path.join(tmp, 'xip.o');
  const xLd = path.join(tmp, 'xip.ld');
  const xElf = path.join(tmp, 'xip.elf');
  const xBin = path.join(tmp, 'xip.bin');

  tool('gcc', [...OPCOES_BASE, ...(opc.opcoesXip || []), ...(opc.definesXip || []).map((d) => '-D' + d), '-c', XIP_SRC, '-o', xObj]);
  fs.writeFileSync(xLd, [
    'SECTIONS {',
    '  . = 0x0080BF50;',
    '  .text : { *(.text.lock*) *(.text.unlock*) *(.text.call3*) *(.text*) *(.rodata*) }',
    '}',
  ].join('\n'));
  tool('ld', ['-T', xLd, '--no-undefined', '-o', xElf, xObj]);

  semDadosBss(xElf, 'ram_xip_lock');

  tool('objcopy', ['-O', 'binary', '-j', '.text', xElf, xBin]);
  const xBytes = fs.readFileSync(xBin);
  if (xBytes.length === 0 || xBytes.length > 160) {
    throw new Error('ram_xip_lock excedeu 160 B: ' + xBytes.length + ' B');
  }

  const xSyms = {};
  for (const l of tool('nm', [xElf]).split(/\r?\n/)) {
    const m = l.match(/^([0-9a-fA-F]{8}) [Tt] (\S+)$/);
    if (m) xSyms[m[2]] = (parseInt(m[1], 16) - 0x0080BF50) & ~1;
  }
  if (!('cb2_xip_lock' in xSyms) || !('cb2_xip_unlock' in xSyms) || !('cb2_xip_call3' in xSyms)) {
    throw new Error('simbolos do ram_xip_lock ausentes no ELF');
  }

  const linhas = [];
  for (let i = 0; i < bytes.length; i += 12) {
    linhas.push('    ' + [...bytes.subarray(i, i + 12)].map((b) => '0x' + b.toString(16).padStart(2, '0')).join(', '));
  }
  const xLinhas = [];
  for (let i = 0; i < xBytes.length; i += 12) {
    xLinhas.push('    ' + [...xBytes.subarray(i, i + 12)].map((b) => '0x' + b.toString(16).padStart(2, '0')).join(', '));
  }
  const hdr = [
    '/* Gerado por construir.js a partir de ram_trampoline.c (0x80BC80) e ram_xip_lock.c (0x80BF50). */',
    '#ifndef RAM_TRAMPOLINE_BIN_H',
    '#define RAM_TRAMPOLINE_BIN_H',
    '',
    '#include <stdint.h>',
    '',
    `#define RAM_TRAMP_PARK_OFF   0x${syms.cb2_core1_park.toString(16)}u`,
    `#define RAM_TRAMP_COMMIT_OFF 0x${syms.cb2_flash_commit_ram.toString(16)}u`,
    '',
    `static const uint8_t RAM_TRAMP_BIN[${bytes.length}] = {`,
    linhas.join(',\n'),
    '};',
    '',
    `#define RAM_XIP_LOCK_OFF     0x${xSyms.cb2_xip_lock.toString(16)}u`,
    `#define RAM_XIP_UNLOCK_OFF   0x${xSyms.cb2_xip_unlock.toString(16)}u`,
    `#define RAM_XIP_CALL3_OFF    0x${xSyms.cb2_xip_call3.toString(16)}u`,
    '',
    `static const uint8_t RAM_XIP_BIN[${xBytes.length}] = {`,
    xLinhas.join(',\n'),
    '};',
    '',
    '#endif',
    '',
  ].join('\n');
  fs.writeFileSync(opc.cabecalho || TRAMP_HDR, hdr, 'utf8');
  return {
    tam: bytes.length, parkOff: syms.cb2_core1_park, commitOff: syms.cb2_flash_commit_ram,
    xipTam: xBytes.length, lockOff: xSyms.cb2_xip_lock, unlockOff: xSyms.cb2_xip_unlock, call3Off: xSyms.cb2_xip_call3,
  };
}

// Blob do DLY/REV na RAM (10/12, sistema/base/ram_dsp.h): mesmas opções da flash + -DCB2_RAMDSP_BLOB, ligado em
// 0x81528C com --gc-sections e --no-undefined (nada fora do blob: sem chamadas para a flash nem para libgcc).
// opc: { defines: [...] (os do projeto, ex.: CB2_DIAG=1), opcoes: ['-Oz'] (extra), cabecalho: <caminho do .h> }.
function compilarRam2Blob(tmp, nome, fontes, base, maxB, opc = {}) {
  const dir = path.join(tmp, nome);
  fs.mkdirSync(dir, { recursive: true });
  const objs = [];
  const op = [...OPCOES_BASE, ...OPCOES_FPU, ...(opc.opcoes || ['-Oz']), '-ffunction-sections', '-fdata-sections', '-DCB2_RAMDSP_BLOB=1',
    ...(opc.defines || []).map((d) => '-D' + d)];
  const inc = ['-I' + path.join(CAM.DSP, 'comum'), '-I' + path.join(CAM.DSP, 'delay'),
    '-I' + path.join(CAM.DSP, 'reverb'), '-I' + path.join(CAM.DSP, 'modulacao'),
    '-I' + path.join(CAM.DSP, 'amp'), '-I' + path.join(CAM.DSP, 'ir'),
    '-I' + path.join(CAM.DSP, 'saida'), '-I' + CAM.SISTEMA_BASE];
  for (let i = 0; i < fontes.length; i++) {
    const o = path.join(dir, i + '.o');
    tool('gcc', [...op, ...inc, '-c', fontes[i], '-o', o]);
    objs.push(o);
  }
  const ld = path.join(dir, nome + '.ld');
  fs.writeFileSync(ld, [
    'SECTIONS {',
    `  . = 0x${base.toString(16)};`,
    `  .text : { KEEP(*(.text.entrada*)) ${(opc.keep || []).map((k) => 'KEEP(*(' + k + '))').join(' ')} *(.text*) *(.rodata*) }`,
    '}',
  ].join('\n'));
  const elf = path.join(dir, nome + '.elf'), bin = path.join(dir, nome + '.bin');
  tool('ld', ['-T', ld, '--gc-sections', '--no-undefined', ...(opc.justSyms || []).flatMap((e) => ['-R', e]), '-o', elf, ...objs]);
  semDadosBss(elf, nome);
  tool('objcopy', ['-O', 'binary', '-j', '.text', elf, bin]);
  const bytes = fs.readFileSync(bin);
  if (bytes.length === 0 || bytes.length > maxB) {
    throw new Error(`blob ${nome} excedeu ${maxB} B: ${bytes.length} B`);
  }
  return { bin, elf, tam: bytes.length };
}

function compilarRam2Dly(tmp, opc = {}) {
  return compilarRam2Blob(tmp, 'ram2dly', RAM2_DLY_FONTES, RAM2_DLY_BASE, RAM2_DLY_MAX, { ...opc, keep: RAM2_DLY_KEEP });
}

function compilarRam2Math(tmp, opc = {}) {
  return compilarRam2Blob(tmp, 'ram2math', RAM2_MATH_FONTES, RAM2_MATH_BASE, RAM2_MATH_MAX, {
    ...opc,
    defines: [...(opc.defines || []), 'CB2_RAM2_MATH=1'],
  });
}

function compilarRamDsp(tmp, opc = {}) {
  const dir = path.join(tmp, 'ramdsp');
  fs.mkdirSync(dir, { recursive: true });
  const objs = [];
  // 13/12: -Oz -fno-inline-functions-called-once SEMPRE (Plus e diagnóstico iguais): com a saída e o MOD no blob e sem
  // 0x832BE0..0x832E47, o diagnóstico só cabe assim (8.044 B; sem a opção, 8.296 B). Mesmo resultado; algumas funções
  // pequenas (cb2_clampf, bq_step_4) viram chamadas.
  const op = [...OPCOES_BASE, ...OPCOES_FPU, ...RAMDSP_OPCOES, ...(opc.opcoes || []), '-ffunction-sections', '-fdata-sections', '-DCB2_RAMDSP_BLOB=1',
    ...(opc.defines || []).map((d) => '-D' + d)];
  RAMDSP_FONTES.forEach((src, i) => {
    const o = path.join(dir, `${i}_${path.basename(src, '.c')}.o`);
    tool('gcc', [...op, '-c', src, '-o', o]);
    objs.push(o);
  });
  const ld = path.join(dir, 'ramdsp.ld');
  const elf = path.join(dir, 'ramdsp.elf');
  const bin = path.join(dir, 'ramdsp.bin');
  fs.writeFileSync(ld, [
    'ENTRY(cb2_ramdsp_entrada)',
    'SECTIONS {',
    `  . = 0x${RAMDSP_BASE.toString(16).toUpperCase()};`,
    '  .text : { KEEP(*(.text.entrada)) *(.text*) *(.rodata*) }',
    '  .data : { *(.data*) }',
    '  .bss : { *(.bss*) *(COMMON) }',
    '  /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.comment) }',
    '}',
  ].join('\n'));
  tool('ld', ['-T', ld, '--gc-sections', '--no-undefined', ...(opc.justSyms || []).flatMap((e) => ['-R', e]), '-o', elf, ...objs]);

  semDadosBss(elf, 'blob DLY/REV');
  tool('objcopy', ['-O', 'binary', '-j', '.text', elf, bin]);
  const bytes = fs.readFileSync(bin);
  if (bytes.length === 0 || bytes.length > RAMDSP_MAX) {
    throw new Error(`blob DLY/REV excedeu ${RAMDSP_MAX} B (0x81528C..0x81727F): ${bytes.length} B`);
  }
  const syms = {};
  for (const l of tool('nm', [elf]).split(/\r?\n/)) {
    const m = l.match(/^([0-9a-fA-F]{8}) [Tt] (\S+)$/);
    if (m) syms[m[2]] = (parseInt(m[1], 16) - RAMDSP_BASE) & ~1;
  }
  if (!('cb2_ramdsp_entrada' in syms) || syms.cb2_ramdsp_entrada !== 0) {
    throw new Error('cb2_ramdsp_entrada tem de ficar no início do blob (offset 0)');
  }
  const linhas = [];
  for (let i = 0; i < bytes.length; i += 12) {
    linhas.push('    ' + [...bytes.subarray(i, i + 12)].map((b) => '0x' + b.toString(16).padStart(2, '0')).join(', '));
  }
  const sha = crypto.createHash('sha256').update(bytes).digest('hex');
  const hdr = [
    '/* Gerado por construir.js: blob do DLY/REV para a RAM em 0x81528C (sistema/base/ram_dsp.h). Não editar. */',
    `/* ${bytes.length} B; SHA256 ${sha}; defines: ${(opc.defines || []).join(' ') || '(nenhum)'}; opções extra: ${(opc.opcoes || []).join(' ') || '(nenhuma)'} */`,
    '#ifndef RAM_DSP_BIN_H',
    '#define RAM_DSP_BIN_H',
    '',
    '#include <stdint.h>',
    '',
    `#define RAM_DSP_ENTRADA_OFF 0x${syms.cb2_ramdsp_entrada.toString(16)}u`,
    '',
    `static const uint8_t RAM_DSP_BIN[${bytes.length}] = {`,
    linhas.join(',\n'),
    '};',
    '',
    '#endif',
    '',
  ].join('\n');
  fs.writeFileSync(opc.cabecalho || RAMDSP_HDR, hdr, 'utf8');
  return { tam: bytes.length, sha };
}

function conferirStack(tmp, proj) {
  const suDir = path.join(tmp, 'su');
  fs.mkdirSync(suDir, { recursive: true });
  const op = [
    ...OPCOES_BASE, ...OPCOES_FPU, '-fstack-usage',
    '-DRAM_INICIO=0x8358A4u', '-DRAM_TAMANHO=1884u',
    '-I' + DIR,
  ];
  const stacks = {};
  for (let i = 0; i < proj.fontes.length; i++) {
    const src = path.resolve(DIR, proj.fontes[i]);
    const o = path.join(suDir, `${i}_${path.basename(src, '.c')}.o`);
    const su = path.join(suDir, `${i}_${path.basename(src, '.c')}.su`);
    tool('gcc', [...op, '-c', src, '-o', o]);
    for (const l of fs.readFileSync(su, 'utf8').split(/\r?\n/)) {
      const m = l.trim().match(/^.+?:\d+:\d+:([^\s]+)\s+(\d+)\s+/);
      if (m) {
        const nome = m[1].split('.')[0];
        stacks[nome] = Math.max(stacks[nome] || 0, Number(m[2]));
      }
    }
  }
  const limites = {
    cb2_no17: 256,
    cb2_no13: 256,
    cb2_saida: 128,
    cb2_flash_salvar_banco: 96,
    carregar_flash_para_ctrl: 96,
  };
  for (const [fn, maxB] of Object.entries(limites)) {
    if (!(fn in stacks)) throw new Error('stack-usage nao reportou funcao ' + fn);
    if (stacks[fn] > maxB) {
      throw new Error(`stack de ${fn} excedeu limite: ${stacks[fn]} B > ${maxB} B`);
    }
  }
  return stacks;
}

function main() {
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cb2_build_'));
  try {
    const tramp = compilarTrampolim(tmp);
    const proj = JSON.parse(fs.readFileSync(PROJETO, 'utf8'));
    const ram2math = compilarRam2Math(tmp, { defines: proj.defines || [] });
    const ram2dly = compilarRam2Dly(tmp, { defines: proj.defines || [], justSyms: [ram2math.elf] });
    let ramdsp;
    try { ramdsp = compilarRamDsp(tmp, { defines: proj.defines || [], justSyms: [ram2math.elf, ram2dly.elf] }); }
    catch (e) { if (!/excedeu/.test(e.message)) throw e; ramdsp = compilarRamDsp(tmp, { defines: proj.defines || [], opcoes: ['-Oz'], justSyms: [ram2math.elf, ram2dly.elf] }); }

    fs.rmSync(SAIDA, { recursive: true, force: true });
    execFileSync(process.execPath, [PATCH_JS, PROJETO, SAIDA, '--ram2', `0x${RAM2_DLY_BASE.toString(16)}:${ram2dly.bin}`, '--ram2', `0x${RAM2_MATH_BASE.toString(16)}:${ram2math.bin}`], { stdio: 'inherit' });

    const binPath = path.join(SAIDA, 'obj', 'firmware.bin');
    const upPath = path.join(SAIDA, 'firmware.up');
    const codigo = fs.readFileSync(binPath);
    if (codigo.length > 61440) {
      throw new Error(`codigo excedeu 61440 B (invadiria setor 0x5F000): ${codigo.length} B`);
    }

    const up = fs.readFileSync(upPath);
    /* flash 0x5F000 (CPU 0xC5F000) corresponde a 0x5F100..0x600FF no arquivo .up */
    for (let i = 0x5F100; i < 0x60100; i++) {
      if (up[i] !== 0) {
        throw new Error(`setor 0x5F000 nao esta zerado no .up gerado (offset 0x${i.toString(16)})`);
      }
    }
    if (fs.existsSync(path.join(SAIDA, 'setor_0x5F000.bin'))) {
      throw new Error('setor_0x5F000.bin foi emitido indevidamente');
    }

    const stacks = conferirStack(tmp, proj);
    const sha = crypto.createHash('sha256').update(up).digest('hex');

    console.log('\n=== CUBE BABY PLUS 2.0 - BUILD OK ===');
    console.log(`Trampolim RAM (0x80BC80): ${tramp.tam} B (park +0x${tramp.parkOff.toString(16)}, commit +0x${tramp.commitOff.toString(16)})`);
    console.log(`XIP Lock RAM (0x80BF50):  ${tramp.xipTam} B (lock +0x${tramp.lockOff.toString(16)}, unlock +0x${tramp.unlockOff.toString(16)}, call3 +0x${tramp.call3Off.toString(16)})`);
    console.log(`DLY/REV RAM (0x81528C):   ${ramdsp.tam} B / ${RAMDSP_MAX} B, ${RAMDSP_OPCOES.join(' ')} (SHA256 ${ramdsp.sha.slice(0, 16)}...)`);
    console.log(`DLY RAM2 (0x8331D4):      ${ram2dly.tam} B / ${RAM2_DLY_MAX} B`);
    console.log(`Math RAM2 (0x832484):     ${ram2math.tam} B / ${RAM2_MATH_MAX} B (0x832BE0..0x832E47 intacta)`);
    console.log(`Codigo ARM (0xC50000):    ${codigo.length} B / 61440 B (livre ate 0x5F000: ${61440 - codigo.length} B)`);
    console.log('Setor 0x5F000 no .up:     100% zerado');
    console.log(`Pilha (-fstack-usage):   cb2_no17=${stacks.cb2_no17} B, cb2_no13=${stacks.cb2_no13} B, cb2_saida=${stacks.cb2_saida} B, flash_save=${stacks.cb2_flash_salvar_banco} B, flash_load=${stacks.carregar_flash_para_ctrl} B`);
    console.log(`SHA256 firmware.up:       ${sha}`);
  } finally {
    fs.rmSync(tmp, { recursive: true, force: true });
  }
}

if (require.main === module) {
  main();
}
module.exports = { main, compilarTrampolim, compilarRamDsp, compilarRam2Dly, compilarRam2Math };
