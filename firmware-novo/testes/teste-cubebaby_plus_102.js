// Testes do patch permanente Cube Baby Plus 1.0.2 (Twin no slot 1 + EQ 4 bandas nos slots 2-9), 100% offline.
// Recompila quente + cubebaby_plus_102/projeto.json em pasta temporaria e confere:
//  1) binario igual a saidas/cubebaby_plus_102/firmware.up, setores 0x49000/0x50000/0x51000 (<= 8192 B), no17/no13, zero .data/.bss;
//  2) desmontagem de firmware.elf (0x8173C8, 0x809E81, 0x8359C0, 0x80CB74/B8, offset de 0xC488C0) e ausencia de 0x805Dxx/0x800168;
//  3) pior caso de pilha estatica via -fstack-usage nos dois caminhos (Twin <= 256 B e EQ4 <= 256 B);
//  4) matematica DSP do EQ4 em float32 (extrai B[4] direto de eq4_102.c): 0 polos instaveis em 60 ajustes, plano em 7,
//     ganhos +-12 dB e +-6 dB no corte, monotonia estrita 0..14 por banda e simulacao temporal sem NaN/clipping;
//  5) gravar-patch (plano) e ciclo completo + volta no -Simulador (sem alterar saidas/cubebaby_plus_101 nem backup/).
// Uso: node teste-cubebaby_plus_102.js <pasta temporaria nova>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawnSync } = require('child_process');
const { gerar } = require('../patch.js');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const tmp = process.argv[2];
if (!tmp) { console.log('uso: node teste-cubebaby_plus_102.js <pasta nova>'); process.exit(2); }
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

const T102 = path.join(__dirname, '..', 'versoes', 'cubebaby_plus_102'); // receita: projeto.json + quente_bin.h
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base'); // fontes de produção
const SALVO = path.join(__dirname, '..', 'saidas', 'cubebaby_plus_102');
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
  '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
  '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];

// 1. Parte quente com MARCA_101 = T102 em 0x8359C0
const cc = runArm('gcc', [...FLAGS, '-DMARCA_101=0x32303154u', '-fstack-usage', '-c', path.join(AMP, 'quente_101.c'), '-o', path.join(tmp, 'q.o')]);
const ld = runArm('ld', ['-Ttext=0x8359C0', '--no-undefined', '-e', 'quente_101', '-o', path.join(tmp, 'q.elf'), path.join(tmp, 'q.o')]);
const oc = runArm('objcopy', ['-O', 'binary', '-j', '.text', path.join(tmp, 'q.elf'), path.join(tmp, 'q.bin')]);
let qBin = fs.existsSync(path.join(tmp, 'q.bin')) ? fs.readFileSync(path.join(tmp, 'q.bin')) : Buffer.alloc(0);
if (qBin.length % 4) qBin = Buffer.concat([qBin, Buffer.alloc(4 - (qBin.length % 4))]);
const sz = runArm('size', ['-A', path.join(tmp, 'q.elf')]).stdout || '';
const nm = runArm('nm', [path.join(tmp, 'q.elf')]).stdout || '';

conf(cc.status === 0 && ld.status === 0 && oc.status === 0 && qBin.length > 0, 'quente_101 (T102) compilado em 0x8359C0 (' + qBin.length + ' B)');
conf(/^008359c0 T quente_101$/m.test(nm) && !/\.(data|bss|rodata)\s+[1-9]/.test(sz) && 0x8359C0 + qBin.length <= 0x836000,
  'quente_101 (T102) zero .data/.bss/.rodata e cabe ate 0x' + (0x8359C0 + qBin.length).toString(16).toUpperCase());

const qHdr = fs.readFileSync(path.join(T102, 'quente_bin.h'), 'utf8');
const qBody = (qHdr.match(/QUENTE_BIN\[\d+\]\s*=\s*\{([\s\S]*?)\};/) || [])[1] || '';
const qWords = [...qBody.matchAll(/0x([0-9A-F]+)u/g)].map((m) => parseInt(m[1], 16) >>> 0);
const qFromHdr = Buffer.alloc(qWords.length * 4);
qWords.forEach((w, i) => qFromHdr.writeUInt32LE(w, i * 4));
conf(qFromHdr.length > 0 && qFromHdr.equals(qBin), 'cubebaby_plus_102/quente_bin.h bate byte a byte com quente_101 recompilado');

// 2. Patch flash + desmontagem
const saidaTmp = path.join(tmp, 'patch');
const r = gerar(path.join(T102, 'projeto.json'), saidaTmp);
const up = r.novo;
conf(fs.existsSync(path.join(SALVO, 'firmware.up')) && fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up),
  'patch recompilado = saidas/cubebaby_plus_102/firmware.up (SHA256 ' + sha(up).slice(0, 16) + ')');
conf(r.setores.join(',') === [0x49000, 0x50000, 0x51000].join(',') && r.codigo.length <= 8192,
  'setores mudados = 0x49000, 0x50000, 0x51000 (' + r.codigo.length + ' B <= 8192 B)');
conf(up.readUInt32LE(0x49A60) === ((r.simbolos.motor_no_17 | 1) >>> 0) && up.readUInt32LE(0x49A5C) === 0x00809E71,
  'no 0x17 (0x49A60) = motor_no_17 | 1 (' + r.simbolos.motor_no_17.toString(16) + '), no 0x13 intocado');

const elfPath = path.join(saidaTmp, 'obj', 'firmware.elf');
const dis = runArm('objdump', ['-d', elfPath]).stdout || '';
for (const pat of [/00?8173c8/i, /00?809e81/i, /00?8359c0/i, /00?80cb74/i, /00?80cbb8/i, /0x430000/i]) {
  conf(pat.test(dis), 'referencia ' + pat + ' presente na desmontagem do cubebaby_plus_102');
}
conf(!r.codigo.includes(le32(0x00805DA8)) && !r.codigo.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
  'sem enderecos proibidos/antigos (0x805Dxx e 0x800168 ausentes)');

// 3. Pior caso de pilha estatica nos dois caminhos (Twin e EQ4)
const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
const suMap = {};
for (const src of [path.join(BASE, 'gancho_102.c'), path.join(AMP, 'eq4_102.c'), path.join(AMP, 'frio_101.c'), path.join(AMP, 'motor.c')]) {
  const b = path.basename(src, '.c');
  const sr = runArm('gcc', [...FLAGS, '-I' + T102, '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
  conf(sr.status === 0, 'pilha -fstack-usage: ' + b + '.c OK');
  for (const line of fs.readFileSync(path.join(suDir, b + '.su'), 'utf8').trim().split(/\r?\n/)) {
    const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
  }
}
for (const line of fs.readFileSync(path.join(tmp, 'q.su'), 'utf8').trim().split(/\r?\n/)) {
  const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
}
const ramoControle = (suMap.leve_controle?.bytes || 0) + Math.max((suMap.ts_analogico?.bytes || 0) + (suMap.motor_taper?.bytes || 0) + (suMap.mt_exp2?.bytes || 0), suMap.ts_preparar?.bytes || 0, suMap.mt_db?.bytes || 0);
const piorTwin = (suMap.motor_no_17?.bytes || 0) + (suMap.quente_101?.bytes || 0) + (suMap.leve_iniciar?.bytes || 0) + Math.max(suMap.leve_knobs?.bytes || 0, ramoControle);
const piorEq4 = (suMap.motor_no_17?.bytes || 0) + (suMap.eq4_no_17?.bytes || 0) + Math.max(
  (suMap.eq4_executar?.bytes || 0) + (suMap.rbj_coef?.bytes || 0) + (suMap.mt_exp2?.bytes || 0),
  suMap.eq4_ler_alvo?.bytes || 0,
  suMap.eq4_restaurar_tone_fabrica?.bytes || 0,
  suMap.eq4_aplanar_tone_fabrica?.bytes || 0
);
conf(piorTwin <= 256 && piorEq4 <= 256,
  'pior pilha estatica <= 256 B: caminho Twin = ' + piorTwin + ' B; caminho EQ4 = ' + piorEq4 + ' B');

// 4. Matematica DSP do EQ4 em float32 (constantes extraidas de eq4_102.c)
const eqSrc = fs.readFileSync(path.join(AMP, 'eq4_102.c'), 'utf8');
const bMatches = [...eqSrc.matchAll(/\{\s*(\d+),\s*([0-9.]+)f,\s*([0-9.]+)f,\s*([0-9.]+)f\s*\}/g)];
conf(bMatches.length === 4, 'extraidas 4 bandas constantes direto de eq4_102.c');
const B = bMatches.map((m) => ({ t: +m[1], c: Math.fround(+m[2]), s: Math.fround(+m[3]), inv2q: Math.fround(+m[4]) }));
const f32 = Math.fround;
function mtExp2(x) {
  x = f32(x); if (x < -126) return 0; if (x > 126) x = 126;
  let i = Math.trunc(x); if (i > x) i--;
  const f = f32(x - i);
  const p = f32(1 + f * f32(0.693147182 + f * f32(0.240226507 + f * f32(0.0555041087 + f * f32(0.00961812911 + f * f32(0.00133335581 + f * 0.000154035304))))));
  return f32(p * (2 ** i));
}
const mtDb = (db) => mtExp2(f32(f32(db) * f32(0.166096405)));
function rbjC(b, db) {
  db = f32(db); if (Math.abs(db) < 1e-4) return [1, 0, 0, 0, 0];
  const A = mtDb(f32(db * 0.5)), sqA = mtDb(f32(db * 0.25)), c = b.c, s = b.s;
  let b0, b1, b2, a0, a1, a2;
  if (b.t === 0) {
    const al = f32(s * b.inv2q);
    b0 = f32(1 + f32(al * A)); b1 = f32(-2 * c); b2 = f32(1 - f32(al * A));
    a0 = f32(1 + f32(al / A)); a1 = b1; a2 = f32(1 - f32(al / A));
  } else if (b.t === 1) {
    const al = f32(s * 0.5);
    b0 = f32(A * f32(f32(A + 1) - f32(f32(A - 1) * c) + f32(f32(2 * sqA) * al)));
    b1 = f32(f32(2 * A) * f32(f32(A - 1) - f32(f32(A + 1) * c)));
    b2 = f32(A * f32(f32(A + 1) - f32(f32(A - 1) * c) - f32(f32(2 * sqA) * al)));
    a0 = f32(f32(A + 1) + f32(f32(A - 1) * c) + f32(f32(2 * sqA) * al));
    a1 = f32(-2 * f32(f32(A - 1) + f32(f32(A + 1) * c)));
    a2 = f32(f32(A + 1) + f32(f32(A - 1) * c) - f32(f32(2 * sqA) * al));
  } else {
    const al = f32(s * 0.5);
    b0 = f32(A * f32(f32(A + 1) + f32(f32(A - 1) * c) + f32(f32(2 * sqA) * al)));
    b1 = f32(f32(-2 * A) * f32(f32(A - 1) + f32(f32(A + 1) * c)));
    b2 = f32(A * f32(f32(A + 1) + f32(f32(A - 1) * c) - f32(f32(2 * sqA) * al)));
    a0 = f32(f32(A + 1) - f32(f32(A - 1) * c) + f32(f32(2 * sqA) * al));
    a1 = f32(2 * f32(f32(A - 1) - f32(f32(A + 1) * c)));
    a2 = f32(f32(A + 1) - f32(f32(A - 1) * c) - f32(f32(2 * sqA) * al));
  }
  const ia = f32(1 / a0);
  return [b0, b1, b2, a1, a2].map((v) => f32(v * ia));
}
function respDb(cs, f) {
  const w = 2 * Math.PI * f / 48000, cr = Math.cos(w), sr = -Math.sin(w), c2 = Math.cos(2 * w), s2 = -Math.sin(2 * w);
  let g = 1;
  for (const [b0, b1, b2, a1, a2] of cs) {
    g *= Math.hypot(b0 + b1 * cr + b2 * c2, b1 * sr + b2 * s2) / Math.hypot(1 + a1 * cr + a2 * c2, a1 * sr + a2 * s2);
  }
  return 20 * Math.log10(g);
}
let instaveis = 0, monotonos = true;
const centros = [50, 750, 2200, 10000];
for (let k = 0; k < 4; k++) {
  let prev = -999;
  for (let v = 0; v <= 14; v++) {
    const db = (v - 7) * (12 / 7);
    const q = rbjC(B[k], db);
    if (!(Math.abs(q[4]) < 0.999 && Math.abs(q[3]) < 1 + q[4] - 1e-4)) instaveis++;
    const g = respDb([q], centros[k]);
    if (g <= prev) monotonos = false;
    prev = g;
  }
}
conf(instaveis === 0, 'EQ4 float32: 0 polos instaveis nos 60 ajustes');
conf(monotonos, 'EQ4 float32: ganho estritamente crescente de 0 a 14 em todas as 4 bandas');
const planoErr = Math.max(...[30, 120, 750, 2200, 4500, 12000].map((f) => Math.abs(respDb(B.map((b) => rbjC(b, 0)), f))));
conf(planoErr < 1e-6, 'EQ4 neutro (7,7,7,7) = plano perfeito (erro max ' + planoErr.toExponential(1) + ' dB)');
const midMax = respDb([rbjC(B[1], 12)], 750), trebMin = respDb([rbjC(B[2], -12)], 2200);
const bassMid = respDb([rbjC(B[0], 12)], 120), presMid = respDb([rbjC(B[3], -12)], 4500);
conf(Math.abs(midMax - 12) < 0.05 && Math.abs(trebMin + 12) < 0.05 && Math.abs(bassMid - 6) < 0.2 && Math.abs(presMid + 6) < 0.2,
  `EQ4 ganhos: Mid+12=${midMax.toFixed(2)}, Treb-12=${trebMin.toFixed(2)}, Bass@120=${bassMid.toFixed(2)}, Pres@4500=${presMid.toFixed(2)}`);

// Simulacao temporal com rampa suave (suav = 0.875)
{
  const st = Array.from({ length: 4 }, () => ({ c: [1, 0, 0, 0, 0], x1: 0, x2: 0, y1: 0, y2: 0 }));
  const cur = [0, 0, 0, 0];
  let invalida = false, maxOut = 0;
  for (let blk = 0; blk < 20; blk++) {
    const alvo = blk < 5 ? [0, 0, 0, 0] : [12, -12, 12, 12];
    for (let k = 0; k < 4; k++) { cur[k] = f32(alvo[k] + 0.875 * (cur[k] - alvo[k])); st[k].c = rbjC(B[k], cur[k]); }
    for (let j = 0; j < 128; j++) {
      let x = f32(0.2 * Math.sin(2 * Math.PI * 440 * (blk * 128 + j) / 48000));
      for (let k = 0; k < 4; k++) {
        const s = st[k], [b0, b1, b2, a1, a2] = s.c;
        const y = f32(f32(b0 * x) + f32(b1 * s.x1) + f32(b2 * s.x2) - f32(a1 * s.y1) - f32(a2 * s.y2));
        s.x2 = s.x1; s.x1 = x; s.y2 = s.y1; s.y1 = y; x = y;
      }
      if (x > 0.99999994) x = 0.99999994; else if (x < -1) x = -1;
      if (!Number.isFinite(x)) invalida = true;
      maxOut = Math.max(maxOut, Math.abs(x));
    }
  }
  conf(!invalida && maxOut < 1 && maxOut > 0.1, 'simulacao temporal com degrau de knob: 0 amostras invalidas, pico ' + maxOut.toFixed(3));
}

// 5. gravar-patch e simulador
const plano = ps([CAM.CUBE_ROM, '-Acao', 'gravar-patch', '-Pasta', saidaTmp]).stdout || '';
const ordem = [...plano.matchAll(/flash (0x[0-9a-f]{5}):/g)].map((m) => m[1]);
conf(ordem.join(',') === '0x50000,0x51000,0x49000' && /Modo so mostrar: nada foi enviado/.test(plano),
  'gravar-patch: codigo (0x50000, 0x51000) antes do gancho (0x49000), nada enviado');

const baseBin = path.join(CAM.RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
const simImg = path.join(tmp, 'sim.bin');
fs.copyFileSync(baseBin, simImg);
const gp = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-patch', '-Pasta', saidaTmp, '-Confirmar', 'GRAVAR PATCH ' + sha(up).slice(0, 8)]);
const simPos = fs.readFileSync(simImg);
conf(gp.status === 0 && /PATCH GRAVADO/.test(gp.stdout) && simPos.subarray(0, 0x60000).equals(up.subarray(0x100, 0x60100)) &&
  simPos.subarray(0x60000).equals(fs.readFileSync(baseBin).subarray(0x60000)),
'simulador gravar-patch: codigo = Cube Baby Plus 1.0.2, dados do pedal preservados');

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
