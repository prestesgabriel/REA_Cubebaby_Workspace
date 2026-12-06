// Testes do patch permanente Cube Baby Plus 1.0.5 (Twin no slot 1 + EQ4, Master por preset e Polish nos slots 2-9 + Master global no no 0x13).
//   node teste-cubebaby_plus_105.js --so-dsp         (compila eq4_105.c no host com gcc e testa HPF, LPF anti-fizz, joelho assime'trico e nivelamento RMS)
//   node teste-cubebaby_plus_105.js [pasta tmp nova] (build ARM 15.3.rel2, objdump, -fstack-usage, -Simulador)
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), crypto = require('crypto'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const soDsp = process.argv.includes('--so-dsp');
const tmpArg = process.argv.slice(2).find((a) => !a.startsWith('-'));
const criouTmp = !tmpArg;
const tmp = tmpArg ? path.resolve(tmpArg) : fs.mkdtempSync(path.join(os.tmpdir(), 'cube-cubebaby_plus_105-'));
fs.mkdirSync(tmp, { recursive: true });

let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const le32 = (v) => Buffer.from([v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255]);

const T105 = path.join(__dirname, '..', 'versoes', 'cubebaby_plus_105');
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base');
const SAIDA_DSP = path.join(__dirname, '..', 'dsp', 'saida');
const SALVO = path.join(__dirname, '..', 'saidas', 'cubebaby_plus_105');

function rodarChecksNodePuro() {
  const src = fs.readFileSync(path.join(AMP, 'eq4_105.c'), 'utf8');
  conf(/0\.99349757f/.test(src) && /0\.98899596f/.test(src), 'eq4_105.c contem coeficientes HPF 50 Hz (Clean) e 85 Hz (Dist)');
  conf(/0\.18669433f/.test(src) && /0\.11961071f/.test(src), 'eq4_105.c contem coeficientes LPF Butterworth 9000 Hz e 6800 Hz');
  conf(/1\.524f,\s*0\.451f,\s*0\.440f,\s*0\.558f,\s*0\.649f,\s*0\.632f,\s*0\.354f,\s*0\.551f/.test(src), 'eq4_105.c contem tabela NIVEL_SLOT[8]');
  const joelho = (y) => {
    if (y > 0.65) { const t = (y - 0.65) / 0.30; return 0.65 + 0.30 * t / (1 + t); }
    if (y < -0.65) { const t = (-y - 0.65) / 0.27; return -(0.65 + 0.27 * t / (1 + t)); }
    return y;
  };
  conf(joelho(0.5) === 0.5 && joelho(-0.5) === -0.5 && joelho(2.0) < 0.95 && Math.abs(joelho(2.0)) > Math.abs(joelho(-2.0)),
    'modelo matematico joelho_valv: linear ate +-0.65, assime\'trico em picos e teto < 0.95');
}

function rodarHostDsp() {
  rodarChecksNodePuro();
  if (spawnSync('gcc', ['--version'], { encoding: 'utf8' }).status !== 0) {
    console.log('AVISO: gcc do host indisponivel; testes DSP C em host pulados');
    return;
  }
  const cTeste = path.join(tmp, 'host_105.c');
  const exe = path.join(tmp, process.platform === 'win32' ? 'host_105.exe' : 'host_105');
  fs.writeFileSync(cTeste, `
#include <stdio.h>
#include <math.h>
#include "cubebaby_plus_105.h"

static double rms_seno(eq4p_t *e, int pre_hpf, u32 amp_idx, double freq, double amp_in, int usar_eq) {
    const float eq0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    s32 buf[128];
    double s2 = 0.0;
    int total = 0;
    int blocos = 40;
    for (int b = 0; b < blocos; b++) {
        for (int j = 0; j < 128; j++) {
            int idx = b * 128 + j;
            double x = amp_in * sin(2.0 * 3.14159265358979323846 * freq * idx / 48000.0);
            if (x > 0.999999) x = 0.999999;
            if (x < -0.999999) x = -0.999999;
            buf[j] = (s32)(x * 2147483648.0);
        }
        int rein = (b == 0) ? 1 : 0;
        if (pre_hpf) eq5_pre_hpf(e, rein, amp_idx, buf, 128);
        if (usar_eq) eq5_executar(e, rein, amp_idx, eq0, 0.0f, buf, 128);
        if (b >= 20) {
            for (int j = 0; j < 128; j++) {
                double y = (double)buf[j] / 2147483648.0;
                s2 += y * y;
                total++;
            }
        }
    }
    return sqrt(s2 / total);
}

int main(void) {
    eq4p_t e;
    /* 1. HPF pre-amp: 50 Hz (amp 1 = Clean) vs 85 Hz (amp 7 = Dist) em 20 Hz e 1000 Hz */
    double h1_20 = rms_seno(&e, 1, 1u, 20.0, 0.5, 0) / (0.5 / sqrt(2.0));
    double h1_1k = rms_seno(&e, 1, 1u, 1000.0, 0.5, 0) / (0.5 / sqrt(2.0));
    double h7_20 = rms_seno(&e, 1, 7u, 20.0, 0.5, 0) / (0.5 / sqrt(2.0));
    int ok_hpf = (h1_20 < 0.45) && (h1_1k > 0.98) && (h7_20 < h1_20);
    printf("HPF: amp1_20Hz=%.4f amp1_1k=%.4f amp7_20Hz=%.4f -> %s\\n", h1_20, h1_1k, h7_20, ok_hpf ? "OK" : "FAIL");

    /* 2. LPF anti-fizz: 9 kHz (amp 1) vs 6.8 kHz (amp 7) em 15 kHz (normalizado pelo ganho do slot) */
    double l1_1k = rms_seno(&e, 0, 1u, 1000.0, 0.1, 1);
    double l1_15k = rms_seno(&e, 0, 1u, 15000.0, 0.1, 1);
    double l7_1k = rms_seno(&e, 0, 7u, 1000.0, 0.1, 1);
    double l7_15k = rms_seno(&e, 0, 7u, 15000.0, 0.1, 1);
    double att1 = l1_15k / l1_1k, att7 = l7_15k / l7_1k;
    int ok_lpf = (att1 < 0.40) && (att7 < 0.25) && (att7 < att1);
    printf("LPF: amp1_15k/1k=%.4f amp7_15k/1k=%.4f -> %s\\n", att1, att7, ok_lpf ? "OK" : "FAIL");

    /* 3. Nivelamento: razao amp1/amp7 em 1 kHz deve bater com 1.524 / 0.354 = 4.305 */
    double ratio = l1_1k / l7_1k;
    int ok_niv = (ratio > 4.20 && ratio < 4.40);
    printf("NIVEL: amp1/amp7=%.4f (esperado ~4.305) -> %s\\n", ratio, ok_niv ? "OK" : "FAIL");

    /* 4. Joelho assime'trico: linear ate 0.65, assime'trico em picos e abaixo de 0.95 */
    const float eq0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    s32 buf[128];
    for (int j = 0; j < 128; j++) buf[j] = (j % 2 == 0) ? (s32)(0.99f * 2147483648.0f) : (s32)(-0.99f * 2147483648.0f);
    /* usa master +16 dB no amp 1 (1.524 * 6.31 ~ 9.6x) para saturar o joelho com sinal DC constante */
    for (int j = 0; j < 128; j++) buf[j] = (s32)(0.99f * 2147483648.0f);
    eq5_executar(&e, 1, 1u, eq0, 16.0f, buf, 128);
    double pos = (double)buf[127] / 2147483648.0;
    for (int j = 0; j < 128; j++) buf[j] = (s32)(-0.99f * 2147483648.0f);
    eq5_executar(&e, 1, 1u, eq0, 16.0f, buf, 128);
    double neg = (double)buf[127] / 2147483648.0;
    int ok_joelho = (pos > 0.90 && pos < 0.955) && (neg < -0.88 && neg > -0.925) && (fabs(pos) > fabs(neg));
    printf("JOELHO: pos=%.4f neg=%.4f -> %s\\n", pos, neg, ok_joelho ? "OK" : "FAIL");

    return (ok_hpf && ok_lpf && ok_niv && ok_joelho) ? 0 : 1;
}
`);
  const cc = spawnSync('gcc', ['-O2', '-Wall', '-Wextra', '-Werror', '-Wdouble-promotion', '-I' + AMP, '-I' + T105, cTeste,
    path.join(AMP, 'eq4_105.c'), path.join(AMP, 'motor.c'), '-lm', '-o', exe], { encoding: 'utf8' });
  conf(cc.status === 0, 'DSP C (eq4_105.c + motor.c) compila limpo no host (-Wall -Wextra -Werror -Wdouble-promotion)');
  if (cc.status !== 0) console.log(cc.stderr);
  const run = cc.status === 0 ? spawnSync(exe, [], { encoding: 'utf8' }) : { status: 1, stdout: '', stderr: '' };
  if (run.stdout) process.stdout.write(run.stdout);
  conf(run.status === 0, 'DSP 1.0.5 no host: HPF pre-amp, LPF anti-fizz, nivelamento RMS e joelho assime\'trico OK');
}

try {
  if (soDsp) {
    rodarHostDsp();
    console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
    process.exit(falhas ? 1 : 0);
  }

  if (!externas.armBin() || !externas.powershell()) {
    console.log('PULADA: ' + (externas.armBin() ? 'sem PowerShell: CUBE_POWERSHELL' : externas.ARM_FALTA));
    process.exit(3);
  }

  rodarHostDsp();

  const { gerar } = require('../patch.js');
  const runArm = (n, a) => spawnSync(externas.arm(n), a, { encoding: 'utf8' });
  const ps = (a) => spawnSync(externas.powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ...a], { encoding: 'utf8' });
  const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
    '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
    '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];

  // 1. Parte quente (marca T102) recompilada = cubebaby_plus_105/quente_bin.h
  const cc = runArm('gcc', [...FLAGS, '-DMARCA_101=0x32303154u', '-fstack-usage', '-c', path.join(AMP, 'quente_101.c'), '-o', path.join(tmp, 'q.o')]);
  const ld = runArm('ld', ['-Ttext=0x8359C0', '--no-undefined', '-e', 'quente_101', '-o', path.join(tmp, 'q.elf'), path.join(tmp, 'q.o')]);
  const oc = runArm('objcopy', ['-O', 'binary', '-j', '.text', path.join(tmp, 'q.elf'), path.join(tmp, 'q.bin')]);
  let qBin = fs.existsSync(path.join(tmp, 'q.bin')) ? fs.readFileSync(path.join(tmp, 'q.bin')) : Buffer.alloc(0);
  if (qBin.length % 4) qBin = Buffer.concat([qBin, Buffer.alloc(4 - (qBin.length % 4))]);
  const qSz = runArm('size', ['-A', path.join(tmp, 'q.elf')]).stdout || '';
  conf(cc.status === 0 && ld.status === 0 && oc.status === 0 && qBin.length > 0 && 0x8359C0 + qBin.length <= 0x836000 && !/\.(data|bss|rodata)\s+[1-9]/.test(qSz),
    'quente_101 (T102) compilado em 0x8359C0 (' + qBin.length + ' B), zero .data/.bss/.rodata');
  const qHdr = fs.readFileSync(path.join(T105, 'quente_bin.h'), 'utf8');
  const qBody = (qHdr.match(/QUENTE_BIN\[\d+\]\s*=\s*\{([\s\S]*?)\};/) || [])[1] || '';
  const qWords = [...qBody.matchAll(/0x([0-9A-F]+)u/g)].map((m) => parseInt(m[1], 16) >>> 0);
  const qFromHdr = Buffer.alloc(qWords.length * 4);
  qWords.forEach((w, i) => qFromHdr.writeUInt32LE(w, i * 4));
  conf(qFromHdr.length > 0 && qFromHdr.equals(qBin), 'cubebaby_plus_105/quente_bin.h bate byte a byte com quente_101 recompilado');

  // 2. Build e conferencia do patch
  const outConstruir = path.join(tmp, 'construir');
  const rc = spawnSync(process.execPath, [path.join(T105, 'construir.js'), outConstruir], { encoding: 'utf8' });
  conf(rc.status === 0 && fs.existsSync(path.join(outConstruir, 'firmware.up')), 'cubebaby_plus_105/construir.js gera firmware.up em pasta temporaria');
  const saidaTmp = path.join(tmp, 'patch');
  const r = gerar(path.join(T105, 'projeto.json'), saidaTmp);
  const up = r.novo;
  if (fs.existsSync(path.join(SALVO, 'firmware.up'))) {
    conf(fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up),
      'patch recompilado = saidas/cubebaby_plus_105/firmware.up (SHA256 ' + sha(up).slice(0, 16) + ')');
  }
  conf(fs.existsSync(path.join(outConstruir, 'firmware.up')) && fs.readFileSync(path.join(outConstruir, 'firmware.up')).equals(up),
    'construir.js e patch.js produzem o mesmo firmware.up');
  conf(r.setores[0] === 0x49000 && r.setores.slice(1).every((s) => s >= 0x50000 && s <= 0x52000) && r.codigo.length <= 12288,
    'setores mudados = ' + r.setores.map((s) => '0x' + s.toString(16)).join(', ') + ' (' + r.codigo.length + ' B <= 12288 B)');
  conf(up.readUInt32LE(0x49A5C) === ((r.simbolos.master_no_13 | 1) >>> 0),
    'no 0x13 (0x49A5C) = master_no_13 | 1 (' + r.simbolos.master_no_13.toString(16) + ')');
  conf(up.readUInt32LE(0x49A60) === ((r.simbolos.motor_no_17 | 1) >>> 0),
    'no 0x17 (0x49A60) = motor_no_17 | 1 (' + r.simbolos.motor_no_17.toString(16) + ')');

  const elfPath = path.join(saidaTmp, 'obj', 'firmware.elf');
  const sz = runArm('size', ['-A', elfPath]).stdout || '';
  conf(!/\.(data|bss)\s+[1-9]/.test(sz), 'firmware.elf: zero .data/.bss (.rodata fica na flash)');
  const dis = runArm('objdump', ['-d', elfPath]).stdout || '';
  for (const pat of [/00?809e71/i, /00?809e81/i, /00?8173c8/i, /00?8359c0/i, /00?80cb74/i, /00?80cbb8/i]) {
    conf(pat.test(dis), 'referencia ' + pat + ' presente na desmontagem do cubebaby_plus_105');
  }
  conf(!r.codigo.includes(le32(0x00805DA8)) && !r.codigo.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
    'sem enderecos proibidos/antigos (0x805Dxx e 0x800168 ausentes)');

  // 3. Pilha estatica (-fstack-usage)
  const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
  const suMap = {};
  const lerSu = (arq) => {
    for (const line of fs.readFileSync(arq, 'utf8').trim().split(/\r?\n/)) {
      const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
    }
  };
  for (const src of [path.join(SAIDA_DSP, 'master_103.c'), path.join(BASE, 'gancho_105.c'), path.join(AMP, 'eq4_105.c'),
    path.join(AMP, 'frio_101.c'), path.join(AMP, 'motor.c')]) {
    const b = path.basename(src, '.c');
    const sr = runArm('gcc', [...FLAGS, '-I' + T105, '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
    conf(sr.status === 0, 'compila e pilha -fstack-usage: ' + b + '.c OK (inclui _Static_assert)');
    if (sr.status === 0) lerSu(path.join(suDir, b + '.su'));
  }
  lerSu(path.join(tmp, 'q.su'));
  const pilhaMaster = suMap.master_no_13?.bytes ?? 9999;
  conf(pilhaMaster <= 64, 'pilha nucleo 1 master_no_13 = ' + pilhaMaster + ' B <= 64 B');
  const b = (n) => suMap[n]?.bytes || 0;
  const ramoControle = b('leve_controle') + Math.max(b('ts_analogico') + b('motor_taper') + b('mt_exp2'), b('ts_preparar'), b('mt_db'));
  const piorTwin = b('motor_no_17') + b('quente_101') + b('leve_iniciar') + Math.max(b('leve_knobs'), ramoControle);
  const piorEq5 = b('motor_no_17') + b('eq5_no_17') + Math.max(
    b('eq5_pre_hpf'),
    b('eq5_executar') + Math.max(b('rbj_coef'), b('mt_db')) + b('mt_exp2'),
    b('eq5_ler_alvo'), b('eq5_restaurar_tone_fabrica'), b('eq5_aplanar_tone_fabrica'));
  conf(piorTwin <= 256 && piorEq5 <= 256,
    'pior pilha nucleo 0 <= 256 B: Twin = ' + piorTwin + ' B; EQ5 + Polish = ' + piorEq5 + ' B');

  // 4. gravar-patch no -Simulador + volta ao original
  const baseBin = path.join(CAM.RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
  const simImg = path.join(tmp, 'sim.bin');
  fs.copyFileSync(baseBin, simImg);
  const gp = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-patch', '-Pasta', saidaTmp, '-Confirmar', 'GRAVAR PATCH ' + sha(up).slice(0, 8)]);
  const simPos = fs.readFileSync(simImg);
  conf(gp.status === 0 && /PATCH GRAVADO/.test(gp.stdout) && simPos.subarray(0, 0x60000).equals(up.subarray(0x100, 0x60100)) &&
    simPos.subarray(0x60000).equals(fs.readFileSync(baseBin).subarray(0x60000)),
  'simulador gravar-patch: codigo = Cube Baby Plus 1.0.5, dados do pedal preservados');
  let voltouOk = true;
  for (const s of r.setores) {
    const hx = '0x' + s.toString(16);
    const f = path.join(saidaTmp, 'gravacao', 'fabrica_0x' + s.toString(16).padStart(5, '0') + '.bin');
    const v = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-setor', '-Codigo', '-Setor', hx, '-Arquivo', f, '-Confirmar', 'GRAVAR CODIGO ' + hx]);
    voltouOk = voltouOk && v.status === 0 && /GRAVADO E CONFERIDO/.test(v.stdout);
  }
  conf(voltouOk && fs.readFileSync(simImg).equals(fs.readFileSync(baseBin)), 'simulador volta ao firmware original nos ' + r.setores.length + ' setores');

  console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
  process.exit(falhas ? 1 : 0);
} finally {
  if (criouTmp) try { fs.rmSync(tmp, { recursive: true, force: true }); } catch { }
}
