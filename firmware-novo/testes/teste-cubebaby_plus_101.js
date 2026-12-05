// Testes do patch permanente Cube Baby Plus 1.0.1 (offline, sem pedal real; usa simulador para gravacao e volta).
// Recompila quente_101.c + patch.js em pasta temporaria e confere:
// (1) binario quente em 0x8359C0 sem .data/.bss/.rodata e dentro da sobra de RAM;
// (2) enderecos de flash fixos certos (PASSA_ALTA, TICK=0x801528, SYST_VAL, ESTADO_INI, D_CONT) e zero 0x805Dxx / 0x800168;
// (3) patch.js reproduz exatamente firmware-novo/saidas/cubebaby_plus_101/firmware.up, gancho no17 em 0x49A60, no13 intacto;
// (4) pior caso de pilha estatica (motor_no_17 -> quente_101 -> iniciar/controle -> ts_analogico -> motor_taper) <= 256 B;
// (5) cube-rom.ps1 -Acao gravar-patch (plano: codigo 0x50000/0x51000 antes do gancho 0x49000) + ciclo no simulador e volta ao original.
// Uso: node teste-cubebaby_plus_101.js <pasta temporaria nova>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawnSync } = require('child_process');
const { gerar } = require('../patch.js');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const tmp = process.argv[2];
if (!tmp) { console.log('uso: node teste-cubebaby_plus_101.js <pasta nova>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
if (!externas.armBin() || !externas.powershell()) {
  console.log('FALHOU ' + (externas.armBin() ? 'PowerShell nao encontrado' : externas.ARM_FALTA));
  process.exit(1);
}

let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const runArm = (n, a) => spawnSync(externas.arm(n), a, { encoding: 'utf8' });
const ps = (args) => spawnSync(externas.powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ...args], { encoding: 'utf8' });
const le32 = (v) => Buffer.from([v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255]);

const T101 = path.join(__dirname, '..', 'versoes', 'cubebaby_plus_101'); // receita: projeto.json + quente_bin.h
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base'); // fontes de produção
const SALVO = path.join(__dirname, '..', 'saidas', 'cubebaby_plus_101');
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
  '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
  '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];

// 1. Parte quente (RAM 0x8359C0)
const cc = runArm('gcc', [...FLAGS, '-fstack-usage', '-c', path.join(AMP, 'quente_101.c'), '-o', path.join(tmp, 'q.o')]);
const ld = runArm('ld', ['-Ttext=0x8359C0', '--no-undefined', '-e', 'quente_101', '-o', path.join(tmp, 'q.elf'), path.join(tmp, 'q.o')]);
const oc = runArm('objcopy', ['-O', 'binary', '-j', '.text', path.join(tmp, 'q.elf'), path.join(tmp, 'q.bin')]);
let qBin = fs.existsSync(path.join(tmp, 'q.bin')) ? fs.readFileSync(path.join(tmp, 'q.bin')) : Buffer.alloc(0);
if (qBin.length % 4) qBin = Buffer.concat([qBin, Buffer.alloc(4 - (qBin.length % 4))]);
const sz = runArm('size', ['-A', path.join(tmp, 'q.elf')]).stdout || '';
const nm = runArm('nm', [path.join(tmp, 'q.elf')]).stdout || '';

conf(cc.status === 0 && ld.status === 0 && oc.status === 0 && qBin.length > 0, 'quente_101.c compilado e ligado em 0x8359C0 (' + qBin.length + ' B)');
conf(/^008359c0 T quente_101$/m.test(nm) && !/\.(data|bss|rodata)\s+[1-9]/.test(sz) && 0x8359C0 + qBin.length <= 0x836000,
  'quente_101 em 0x8359C0, zero .data/.bss/.rodata, cabe ate 0x' + (0x8359C0 + qBin.length).toString(16).toUpperCase());

const qHdr = fs.readFileSync(path.join(T101, 'quente_bin.h'), 'utf8');
const qBody = (qHdr.match(/QUENTE_BIN\[\d+\]\s*=\s*\{([\s\S]*?)\};/) || [])[1] || '';
const qWords = [...qBody.matchAll(/0x([0-9A-F]+)u/g)].map((m) => parseInt(m[1], 16) >>> 0);
const qFromHdr = Buffer.alloc(qWords.length * 4);
qWords.forEach((w, i) => qFromHdr.writeUInt32LE(w, i * 4));
conf(qFromHdr.length > 0 && qFromHdr.equals(qBin), 'quente_bin.h bate byte a byte com quente_101 recompilado');

const dis = runArm('objdump', ['-d', path.join(tmp, 'q.elf')]).stdout || '';
for (const pat of [/00?832b81/i, /00?801000/i, /0x528\b|#1320\b/i, /00?835800/i, /00?80b000/i, /31303154/i]) {
  conf(pat.test(dis), 'referencia ' + pat + ' presente na desmontagem da parte quente');
}
conf(!qBin.includes(le32(0x00805D00)) && !qBin.includes(le32(0x00805DA8)) && !qBin.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
  'sem enderecos proibidos/antigos (0x805Dxx e 0x800168 ausentes)');

// 2. Patch flash + comparacao com saidas/cubebaby_plus_101
const saidaTmp = path.join(tmp, 'patch');
const r = gerar(path.join(T101, 'projeto.json'), saidaTmp);
const up = r.novo;
conf(fs.existsSync(path.join(SALVO, 'firmware.up')) && fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up),
  'patch recompilado = saidas/cubebaby_plus_101/firmware.up (SHA256 ' + sha(up).slice(0, 16) + ')');
conf(r.setores.join(',') === [0x49000, 0x50000, 0x51000].join(','),
  'setores mudados = 0x49000 (gancho), 0x50000 e 0x51000 (' + r.codigo.length + ' B)');
conf(up.readUInt32LE(0x49A60) === ((r.simbolos.motor_no_17 | 1) >>> 0) && up.readUInt32LE(0x49A5C) === 0x00809E71,
  'no 0x17 (0x49A60) = motor_no_17 | 1 (' + r.simbolos.motor_no_17.toString(16) + '), no 0x13 (0x49A5C) intocado');
conf(/RAM do código: 0x8358A8 a 0x835FFF/.test(r.rel) && /-mfloat-abi=hard/.test(r.rel) && /-ffp-contract=off/.test(r.rel) && /-Wdouble-promotion/.test(r.rel),
  'RAM 0x8358A8-0x835FFF, FPU hardware, sem fma e sem double');

// 3. Pior caso de pilha estatica (soma da arvore completa por -fstack-usage)
const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
const suMap = {};
for (const src of [path.join(BASE, 'gancho_101.c'), path.join(AMP, 'frio_101.c'), path.join(AMP, 'motor.c')]) {
  const b = path.basename(src, '.c');
  const sr = runArm('gcc', [...FLAGS, '-I' + T101, '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
  conf(sr.status === 0, 'pilha -fstack-usage: ' + b + '.c OK');
  for (const line of fs.readFileSync(path.join(suDir, b + '.su'), 'utf8').trim().split(/\r?\n/)) {
    const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
  }
}
for (const line of fs.readFileSync(path.join(tmp, 'q.su'), 'utf8').trim().split(/\r?\n/)) {
  const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
}
const allStatic = ['motor_no_17', 'quente_101', 'leve_iniciar', 'leve_knobs', 'leve_controle', 'ts_analogico', 'ts_preparar', 'motor_taper', 'mt_exp2', 'mt_db']
  .every((fn) => suMap[fn] && suMap[fn].tipo === 'static');
const folhaTs = (suMap.ts_analogico?.bytes || 0) + (suMap.motor_taper?.bytes || 0) + (suMap.mt_exp2?.bytes || 0);
const folhaPrep = (suMap.ts_preparar?.bytes || 0);
const ramoControle = (suMap.leve_controle?.bytes || 0) + Math.max(folhaTs, folhaPrep, suMap.mt_db?.bytes || 0);
const ramoIniciar = (suMap.leve_iniciar?.bytes || 0) + Math.max(suMap.leve_knobs?.bytes || 0, ramoControle);
const piorPilha = (suMap.motor_no_17?.bytes || 0) + (suMap.quente_101?.bytes || 0) + ramoIniciar;
conf(allStatic && piorPilha <= 256, 'pior caso de pilha estatica = ' + piorPilha + ' B (limite <= 256 B; caminho ativo = ' + ((suMap.motor_no_17?.bytes || 0) + (suMap.quente_101?.bytes || 0) + ramoControle) + ' B)');

// 4. gravar-patch (plano) e simulador (gravacao completa + volta ao original)
const plano = ps([CAM.CUBE_ROM, '-Acao', 'gravar-patch', '-Pasta', saidaTmp]).stdout || '';
const ordem = [...plano.matchAll(/flash (0x[0-9a-f]{5}):/g)].map((m) => m[1]);
conf(ordem.join(',') === '0x50000,0x51000,0x49000' && /Modo so mostrar: nada foi enviado/.test(plano),
  'gravar-patch: codigo (0x50000, 0x51000) antes do gancho (0x49000), nada enviado');

const baseBin = path.join(CAM.RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
const simImg = path.join(tmp, 'sim.bin');
fs.copyFileSync(baseBin, simImg);
const frase = 'GRAVAR PATCH ' + sha(up).slice(0, 8);
const gp = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-patch', '-Pasta', saidaTmp, '-Confirmar', frase]);
const simPos = fs.readFileSync(simImg);
conf(gp.status === 0 && /PATCH GRAVADO/.test(gp.stdout) && simPos.subarray(0, 0x60000).equals(up.subarray(0x100, 0x60100)) &&
  simPos.subarray(0x60000).equals(fs.readFileSync(baseBin).subarray(0x60000)),
'simulador gravar-patch: codigo = Cube Baby Plus 1.0.1, dados do pedal preservados');

let voltouOk = true;
for (const s of [0x49000, 0x50000, 0x51000]) {
  const hx = '0x' + s.toString(16);
  const f = path.join(saidaTmp, 'gravacao', 'fabrica_0x' + s.toString(16).padStart(5, '0') + '.bin');
  const v = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-setor', '-Codigo', '-Setor', hx, '-Arquivo', f, '-Confirmar', 'GRAVAR CODIGO ' + hx]);
  voltouOk = voltouOk && v.status === 0 && /GRAVADO E CONFERIDO/.test(v.stdout);
}
conf(voltouOk && fs.readFileSync(simImg).equals(fs.readFileSync(baseBin)), 'simulador volta ao firmware original nos 3 setores');

console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
process.exit(falhas ? 1 : 0);
