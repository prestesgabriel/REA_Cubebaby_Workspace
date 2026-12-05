// Testes do patch permanente Cube Baby Plus 1.0.3 (Twin + EQ4 + Volume Master no no 0x13), 100% offline.
// Modos:
//   node teste-cubebaby_plus_103.js --so-dsp [pasta tmp]   (Node puro float32 + gcc do host com -DHOST_TEST; sem ARM/PowerShell)
//   node teste-cubebaby_plus_103.js <pasta tmp>            (DSP/C + build ARM 15.3.rel2, objdump, -fstack-usage, -Simulador)
// Sem CUBE_ARM_BIN ou CUBE_POWERSHELL no modo completo, sai com codigo 3 (= PULADA no rodar-todos.js).
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), crypto = require('crypto'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const args = process.argv.slice(2);
const SO_DSP = args.includes('--so-dsp');
const tmpArg = args.find((a) => !a.startsWith('-'));
const criouTmp = !tmpArg;
const tmp = tmpArg ? path.resolve(tmpArg) : fs.mkdtempSync(path.join(os.tmpdir(), 'cube-cubebaby_plus_103-'));
fs.mkdirSync(tmp, { recursive: true });

let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const le32 = (v) => Buffer.from([v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255]);

const T103 = path.join(__dirname, '..', 'versoes', 'cubebaby_plus_103'); // receita: projeto.json + quente_bin.h
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base'); // fontes de produção
const SAIDA_DSP = path.join(__dirname, '..', 'dsp', 'saida'); // master_103.c/.h (nó 0x13)
const SALVO = path.join(__dirname, '..', 'saidas', 'cubebaby_plus_103');

try {
  // ---------- Parte A: DSP float32 em Node puro ----------
  const f32 = Math.fround;
  const escalaMaster = (raw) => (raw >= 127 ? 1.0 : f32(raw * f32(1 / 127)));
  const inv2p31 = f32(4.65661287e-10);

  const escalas = Array.from({ length: 128 }, (_, r) => escalaMaster(r));
  let mono = true;
  for (let i = 1; i < escalas.length; i++) if (!(escalas[i] > escalas[i - 1])) mono = false;
  conf(escalas[0] === 0 && escalas[127] === 1 && mono && escalas.every((g) => Number.isFinite(g) && g >= 0 && g <= 1),
    'DSP float32: escala 0..127 -> 0.0f..1.0f monotona, 0=mudo, 127=1.0f exato');

  function simBlocos(blocos, rawInicial, rawFn) {
    let gCur = escalaMaster(rawInicial);
    let invalidos = 0, foraFaixa = 0, maxSalto = 0, prevOut = 0;
    const outs = [];
    for (let b = 0; b < blocos; b++) {
      const raw = Math.min(127, Math.max(0, rawFn(b)));
      const alvo = escalaMaster(raw);
      const buf = new Int32Array(128);
      for (let j = 0; j < 128; j++) {
        const s = Math.sin(2 * Math.PI * 220 * (b * 128 + j) / 48000);
        buf[j] = Math.max(-2147483648, Math.min(2147483647, Math.trunc(s * 2147483647)));
      }
      if (gCur === 1.0 && alvo === 1.0) {
        outs.push(Int32Array.from(buf));
        prevOut = buf[127] * inv2p31;
        continue;
      }
      if (gCur === 0.0 && alvo === 0.0) {
        outs.push(new Int32Array(128));
        prevOut = 0;
        continue;
      }
      const g0 = gCur;
      let g1 = f32(g0 + f32(0.125 * f32(alvo - g0)));
      const diff = f32(alvo - g1);
      if (diff > -1e-4 && diff < 1e-4) g1 = alvo;
      const dg = f32(f32(g1 - g0) / 128);
      let g = g0;
      for (let j = 0; j < 128; j++) {
        g = f32(g + dg);
        let y = f32(f32(buf[j] * inv2p31) * g);
        if (!Number.isFinite(y)) invalidos++;
        if (y > 0.99999994) y = f32(0.99999994);
        else if (y < -1.0) y = -1.0;
        if (g < -1e-6 || g > 1.00001) foraFaixa++;
        maxSalto = Math.max(maxSalto, Math.abs(y - prevOut));
        prevOut = y;
        buf[j] = Math.trunc(y * 2147483648.0);
      }
      gCur = g1;
      outs.push(buf);
    }
    return { gCur, invalidos, foraFaixa, maxSalto, outs };
  }

  const down = simBlocos(120, 127, () => 0);
  conf(down.invalidos === 0 && down.foraFaixa === 0 && down.gCur === 0 && down.outs[119].every((v) => v === 0),
    'DSP float32: degrau 127 -> 0 converge para 0.0f exato sem NaN/overshoot');
  const upStep = simBlocos(120, 0, () => 127);
  conf(upStep.invalidos === 0 && upStep.foraFaixa === 0 && upStep.gCur === 1 && upStep.maxSalto < 0.05,
    'DSP float32: degrau 0 -> 127 converge para 1.0f exato sem clique (salto max ' + upStep.maxSalto.toFixed(4) + ')');
  const midSteady = simBlocos(10, 64, () => 64);
  const peakMid = Math.max(...Array.from(midSteady.outs[9], (v) => Math.abs(v) * inv2p31));
  conf(midSteady.invalidos === 0 && Math.abs(peakMid - (64 / 127)) < 0.01,
    'DSP float32: regime raw=64 escala amplitude ~' + (64 / 127).toFixed(3) + ' (pico ' + peakMid.toFixed(3) + ')');

  // ---------- Parte A2: Compilacao C no host (-DHOST_TEST) ----------
  const gccCheck = spawnSync('gcc', ['--version'], { encoding: 'utf8' });
  const masterC = path.join(SAIDA_DSP, 'master_103.c');
  if (gccCheck.status === 0 && fs.existsSync(masterC)) {
    const HOST_FLAGS = ['-DHOST_TEST', '-Wall', '-Wextra', '-Werror', '-Wdouble-promotion', '-ffp-contract=off', '-O2', '-I' + SAIDA_DSP];
    const objPath = path.join(tmp, 'master_103.o');
    const ccObj = spawnSync('gcc', [...HOST_FLAGS, '-c', masterC, '-o', objPath], { encoding: 'utf8' });
    conf(ccObj.status === 0, 'C host: master_103.c compila sem avisos (-Wall -Wextra -Werror -Wdouble-promotion)');

    const harnessC = path.join(tmp, 'host_harness.c');
    const harnessExe = path.join(tmp, 'host_harness');
    fs.writeFileSync(harnessC, `
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "master_103.h"

volatile master_ctrl_t host_master_ctrl;
master_dsp_t host_master_dsp;
volatile u8 host_modo_no = 2u;

static u32 orig_calls = 0;
static s32 orig_pattern[128];
static int orig_use_pattern = 0;
static u8 seen_magic_before_orig = 0;

u32 host_no13_original(u32 a, master_ptr_t buf, u32 c, u32 n) {
    (void)a; (void)c;
    orig_calls++;
    if (host_master_ctrl.magic == MASTER_MAGIC) seen_magic_before_orig = 1;
    if (orig_use_pattern && buf != 0 && n <= 128u) {
        memcpy((void *)buf, orig_pattern, n * sizeof(s32));
    }
    return 0xCAFE0013u;
}

static int checks = 0, fails = 0;
static void ck(int ok, const char *msg) {
    checks++;
    if (!ok) { fails++; printf("FALHOU C: %s\\n", msg); }
    else printf("OK C: %s\\n", msg);
}

static void fill_sine(s32 *buf, u32 n, u32 blk) {
    for (u32 j = 0; j < n; j++) {
        double s = sin(2.0 * 3.14159265358979323846 * 440.0 * (double)(blk * n + j) / 48000.0);
        buf[j] = (s32)(s * 2147483000.0);
    }
}

int main(void) {
    s32 buf[128], ref[128];

    /* 1. Boot com RAM zerada: deve inicializar MV01 com valor=127, 1.0f e bypass bit-exato no 1o bloco */
    memset((void *)&host_master_ctrl, 0, sizeof(host_master_ctrl));
    memset(&host_master_dsp, 0, sizeof(host_master_dsp));
    host_modo_no = 2u;
    fill_sine(orig_pattern, 128u, 0u);
    orig_pattern[0] = 0x7fffffff;
    orig_pattern[1] = -0x7fffffff - 1;
    orig_pattern[2] = 0x12345679;
    memcpy(ref, orig_pattern, sizeof(ref));
    orig_use_pattern = 1;
    seen_magic_before_orig = 0;
    u32 ret = master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(ret == 0xCAFE0013u && seen_magic_before_orig == 1u, "boot RAM zerada: MV01 inicializado antes de NO13_ORIGINAL");
    ck(host_master_ctrl.magic == MASTER_MAGIC && host_master_ctrl.valor == 127u &&
       host_master_ctrl.versao == MASTER_VERSAO && host_master_ctrl.atual_q16 == 65536u,
       "boot RAM zerada: valor=127, versao=1.0.3, atual_q16=65536");
    ck(host_master_dsp.magic_dsp == MASTER_MAGIC && host_master_dsp.g_cur == 1.0f,
       "boot RAM zerada: g_cur=1.0f no 1o bloco");
    ck(memcmp(buf, ref, sizeof(buf)) == 0, "valor=127: bypass bit-exato no 1o bloco");

    /* 2. Degrau 127 -> 0: rampa suave sem clique e silencio direto ao convergir */
    host_master_ctrl.valor = 0u;
    fill_sine(orig_pattern, 128u, 1u);
    master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(host_master_dsp.g_cur < 0.90f && host_master_dsp.g_cur > 0.85f,
       "degrau 127->0: 1o bloco suaviza (~0.875)");
    for (u32 b = 2u; b < 110u; b++) {
        fill_sine(orig_pattern, 128u, b);
        master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    }
    int zero_ok = 1;
    for (u32 j = 0; j < 128u; j++) if (buf[j] != 0) zero_ok = 0;
    ck(host_master_dsp.g_cur == 0.0f && host_master_ctrl.atual_q16 == 0u && zero_ok,
       "degrau 127->0: converge em 0.0f exato e zera buffer");

    /* 3. Degrau 0 -> 127: converge e volta ao bypass bit-exato */
    host_master_ctrl.valor = 127u;
    fill_sine(orig_pattern, 128u, 111u);
    master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(host_master_dsp.g_cur > 0.10f && host_master_dsp.g_cur < 0.15f,
       "degrau 0->127: 1o bloco suaviza (~0.125)");
    for (u32 b = 112u; b < 220u; b++) {
        fill_sine(orig_pattern, 128u, b);
        master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    }
    fill_sine(orig_pattern, 128u, 221u);
    orig_pattern[5] = 0x55555555;
    memcpy(ref, orig_pattern, sizeof(ref));
    master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(host_master_dsp.g_cur == 1.0f && memcmp(buf, ref, sizeof(buf)) == 0,
       "degrau 0->127: converge para 1.0f e retorna ao bypass bit-exato");

    /* 4. Clamp de valor > 127 */
    host_master_ctrl.valor = 250u;
    fill_sine(orig_pattern, 128u, 222u);
    memcpy(ref, orig_pattern, sizeof(ref));
    master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(host_master_ctrl.atual_q16 == 65536u && memcmp(buf, ref, sizeof(buf)) == 0,
       "valor > 127 (250): clamp seguro para 1.0f (nunca amplifica)");

    /* 5. Regime intermediario valor=64 */
    host_master_ctrl.valor = 64u;
    for (u32 b = 0u; b < 110u; b++) {
        fill_sine(orig_pattern, 128u, b);
        master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    }
    double max_abs = 0.0;
    for (u32 j = 0; j < 128u; j++) {
        double a = fabs((double)buf[j]) / 2147483648.0;
        if (a > max_abs) max_abs = a;
    }
    u32 esp_q16 = (u32)(((64.0f / 127.0f) * 65536.0f) + 0.5f);
    ck(host_master_ctrl.atual_q16 == esp_q16 && fabs(max_abs - (64.0 / 127.0)) < 0.01,
       "valor=64: atual_q16 e escala linear (~0.504) corretos");

    /* 6. MODO_NO != 2 (afinador/bypass): nao altera buf e acompanha alvo */
    host_modo_no = 0u;
    host_master_ctrl.valor = 32u;
    orig_pattern[0] = 0x11223344;
    orig_pattern[127] = -0x11223344;
    memcpy(ref, orig_pattern, sizeof(ref));
    master_no_13(1u, (master_ptr_t)buf, 3u, 128u);
    ck(memcmp(buf, ref, sizeof(buf)) == 0 && fabsf(host_master_dsp.g_cur - (32.0f / 127.0f)) < 1e-6f,
       "MODO_NO != 2: nao processa amostras e acompanha alvo");
    master_no_13(1u, 0u, 3u, 0u);
    ck(1, "buf=NULL/n=0 tratado com seguranca");

    printf("%d checks, %d falhas\\n", checks, fails);
    return fails ? 1 : 0;
}
`);
    const ccHarness = spawnSync('gcc', [...HOST_FLAGS, harnessC, objPath, '-lm', '-o', harnessExe], { encoding: 'utf8' });
    conf(ccHarness.status === 0, 'C host: harness ligado contra master_103.o');
    if (ccHarness.status === 0) {
      const runH = spawnSync(harnessExe, [], { encoding: 'utf8' });
      for (const l of (runH.stdout || '').trim().split(/\r?\n/)) if (l) console.log('  ' + l);
      conf(runH.status === 0, 'C host: todos os testes unitarios em master_103.c passaram');
    }

    // Teste dedicado da invariante de barreira: valor=127 e versao gravados ANTES de magic via MASTER_DMB()
    const orderC = path.join(tmp, 'order_probe.c');
    const orderExe = path.join(tmp, 'order_probe');
    fs.writeFileSync(orderC, `
#include <stdio.h>
#include <string.h>
static int dmb_ok = 0, dmb_calls = 0;
void host_dmb_probe(void);
#define MASTER_DMB() host_dmb_probe()
#include "master_103.c"

volatile master_ctrl_t host_master_ctrl;
master_dsp_t host_master_dsp;
volatile u8 host_modo_no = 2u;

void host_dmb_probe(void) {
    dmb_calls++;
    if (host_master_ctrl.magic != MASTER_MAGIC &&
        host_master_ctrl.valor == 127u &&
        host_master_ctrl.versao == MASTER_VERSAO &&
        host_master_ctrl.atual_q16 == 65536u) {
        dmb_ok = 1;
    }
}
u32 host_no13_original(u32 a, master_ptr_t buf, u32 c, u32 n) { (void)a; (void)buf; (void)c; (void)n; return 0; }

int main(void) {
    s32 buf[128] = {0};
    memset((void *)&host_master_ctrl, 0, sizeof(host_master_ctrl));
    memset(&host_master_dsp, 0, sizeof(host_master_dsp));
    master_no_13(0u, (master_ptr_t)buf, 0u, 128u);
    return (dmb_calls == 1 && dmb_ok == 1 && host_master_ctrl.magic == MASTER_MAGIC) ? 0 : 1;
}
`);
    const ccOrd = spawnSync('gcc', [...HOST_FLAGS, orderC, '-o', orderExe], { encoding: 'utf8' });
    const runOrd = ccOrd.status === 0 ? spawnSync(orderExe, [], { encoding: 'utf8' }) : { status: 1 };
    conf(ccOrd.status === 0 && runOrd.status === 0,
      'C host: invariante dmb executa apos gravar valor=127/versao e antes de magic=MV01');
  } else {
    console.log('AVISO: gcc do host indisponivel; testes unitarios C em host pulados');
  }

  if (SO_DSP) {
    console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
    process.exit(falhas ? 1 : 0);
  }

  // ---------- Parte B: Build ARM 15.3.rel2 + objdump + -fstack-usage + -Simulador ----------
  if (!externas.armBin() || !externas.powershell()) {
    console.log('PULADA: ' + (externas.armBin() ? 'sem PowerShell: CUBE_POWERSHELL' : externas.ARM_FALTA));
    process.exit(3);
  }

  const { gerar } = require('../patch.js');
  const runArm = (n, a) => spawnSync(externas.arm(n), a, { encoding: 'utf8' });
  const ps = (a) => spawnSync(externas.powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ...a], { encoding: 'utf8' });

  const outConstruir = path.join(tmp, 'construir');
  const rc = spawnSync(process.execPath, [path.join(T103, 'construir.js'), outConstruir], { encoding: 'utf8' });
  conf(rc.status === 0 && fs.existsSync(path.join(outConstruir, 'firmware.up')), 'cubebaby_plus_103/construir.js gera firmware.up em pasta temporaria');

  const saidaTmp = path.join(tmp, 'patch');
  const r = gerar(path.join(T103, 'projeto.json'), saidaTmp);
  const up = r.novo;
  if (fs.existsSync(path.join(SALVO, 'firmware.up'))) {
    conf(fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up),
      'patch recompilado = saidas/cubebaby_plus_103/firmware.up (SHA256 ' + sha(up).slice(0, 16) + ')');
  }
  conf(fs.readFileSync(path.join(outConstruir, 'firmware.up')).equals(up),
    'construir.js e patch.js produzem o mesmo firmware.up');
  conf(r.setores.join(',') === [0x49000, 0x50000, 0x51000].join(',') && r.codigo.length <= 8192,
    'setores mudados = 0x49000, 0x50000, 0x51000 (' + r.codigo.length + ' B <= 8192 B)');
  conf(up.readUInt32LE(0x49A5C) === ((r.simbolos.master_no_13 | 1) >>> 0),
    'no 0x13 (0x49A5C) = master_no_13 | 1 (' + r.simbolos.master_no_13.toString(16) + ')');
  conf(up.readUInt32LE(0x49A60) === ((r.simbolos.motor_no_17 | 1) >>> 0),
    'no 0x17 (0x49A60) = motor_no_17 | 1 (' + r.simbolos.motor_no_17.toString(16) + ')');

  const elfPath = path.join(saidaTmp, 'obj', 'firmware.elf');
  const sz = runArm('size', ['-A', elfPath]).stdout || '';
  conf(!/\.(data|bss)\s+[1-9]/.test(sz), 'firmware.elf: zero .data/.bss (.rodata fica na flash)');

  const dis = runArm('objdump', ['-d', elfPath]).stdout || '';
  conf(/00?80bf40/i.test(dis) || (/00?80bf00/i.test(dis) && /#64\b.*0x40/.test(dis)),
    'referencia M_CTRL (0x80bf40) presente na desmontagem do cubebaby_plus_103');
  conf(/00?80bf50/i.test(dis) || (/00?80bf00/i.test(dis) && /#80\b.*0x50/.test(dis)),
    'referencia M_DSP (0x80bf50) presente na desmontagem do cubebaby_plus_103');
  for (const pat of [/00?809e71/i, /00?809e81/i, /00?8173c8/i, /00?8359c0/i, /00?80cb74/i, /00?80cbb8/i]) {
    conf(pat.test(dis), 'referencia ' + pat + ' presente na desmontagem do cubebaby_plus_103');
  }
  conf(!r.codigo.includes(le32(0x00805DA8)) && !r.codigo.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
    'sem enderecos proibidos/antigos (0x805Dxx e 0x800168 ausentes)');

  // Pior pilha estatica via -fstack-usage (nucleo 1 master_no_13 <= 64 B; nucleo 0 Twin <= 256 B, EQ4 <= 256 B)
  const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
    '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
    '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];
  const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
  const suMap = {};
  const suFontes = [
    path.join(SAIDA_DSP, 'master_103.c'),
    path.join(BASE, 'gancho_102.c'),
    path.join(AMP, 'eq4_102.c'),
    path.join(AMP, 'frio_101.c'),
    path.join(AMP, 'motor.c'),
    path.join(AMP, 'quente_101.c'),
  ];
  for (const src of suFontes) {
    const b = path.basename(src, '.c');
    const extra = b === 'quente_101' ? ['-DMARCA_101=0x32303154u'] : [];
    const sr = runArm('gcc', [...FLAGS, ...extra, '-I' + T103, '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
    conf(sr.status === 0, 'pilha -fstack-usage: ' + b + '.c OK');
    for (const line of fs.readFileSync(path.join(suDir, b + '.su'), 'utf8').trim().split(/\r?\n/)) {
      const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
    }
  }
  const pilhaMaster = suMap.master_no_13?.bytes ?? 9999;
  conf(pilhaMaster <= 64, 'pilha nucleo 1 master_no_13 = ' + pilhaMaster + ' B <= 64 B (total <= ' + (312 + pilhaMaster) + ' B de 1024 B)');
  const ramoControle = (suMap.leve_controle?.bytes || 0) + Math.max((suMap.ts_analogico?.bytes || 0) + (suMap.motor_taper?.bytes || 0) + (suMap.mt_exp2?.bytes || 0), suMap.ts_preparar?.bytes || 0, suMap.mt_db?.bytes || 0);
  const piorTwin = (suMap.motor_no_17?.bytes || 0) + (suMap.quente_101?.bytes || 0) + (suMap.leve_iniciar?.bytes || 0) + Math.max(suMap.leve_knobs?.bytes || 0, ramoControle);
  const piorEq4 = (suMap.motor_no_17?.bytes || 0) + (suMap.eq4_no_17?.bytes || 0) + Math.max(
    (suMap.eq4_executar?.bytes || 0) + (suMap.rbj_coef?.bytes || 0) + (suMap.mt_exp2?.bytes || 0),
    suMap.eq4_ler_alvo?.bytes || 0, suMap.eq4_restaurar_tone_fabrica?.bytes || 0, suMap.eq4_aplanar_tone_fabrica?.bytes || 0);
  conf(piorTwin <= 256 && piorEq4 <= 256,
    'pior pilha nucleo 0 <= 256 B: Twin = ' + piorTwin + ' B; EQ4 = ' + piorEq4 + ' B');

  // gravar-patch plano e -Simulador + volta ao original
  const plano = ps([CAM.CUBE_ROM, '-Acao', 'gravar-patch', '-Pasta', saidaTmp]).stdout || '';
  const ordem = [...plano.matchAll(/flash (0x[0-9a-f]{5}):/g)].map((m) => m[1]);
  conf(ordem.join(',') === '0x50000,0x51000,0x49000' && /Modo so mostrar: nada foi enviado/.test(plano),
    'gravar-patch: codigo (0x50000, 0x51000) antes dos ganchos (0x49000), nada enviado');

  const baseBin = path.join(CAM.RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
  const simImg = path.join(tmp, 'sim.bin');
  fs.copyFileSync(baseBin, simImg);
  const gp = ps([CAM.CUBE_ROM, '-Simulador', simImg, '-Acao', 'gravar-patch', '-Pasta', saidaTmp, '-Confirmar', 'GRAVAR PATCH ' + sha(up).slice(0, 8)]);
  const simPos = fs.readFileSync(simImg);
  conf(gp.status === 0 && /PATCH GRAVADO/.test(gp.stdout) && simPos.subarray(0, 0x60000).equals(up.subarray(0x100, 0x60100)) &&
    simPos.subarray(0x60000).equals(fs.readFileSync(baseBin).subarray(0x60000)),
  'simulador gravar-patch: codigo = Cube Baby Plus 1.0.3, dados do pedal preservados');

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
} finally {
  if (criouTmp) try { fs.rmSync(tmp, { recursive: true, force: true }); } catch { }
}
