// Testes das 3 versões de DIAGNÓSTICO da trava da 1.0.5 (06/12): diag105_fusivel, diag105_so_twin, diag105_so_master.
//   node teste-diag105.js [pasta tmp nova]   (build ARM 15.3.rel2, objdump, -fstack-usage, -Simulador; nada vai ao pedal)
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), crypto = require('crypto'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const tmpArg = process.argv.slice(2).find((a) => !a.startsWith('-'));
const criouTmp = !tmpArg;
const tmp = tmpArg ? path.resolve(tmpArg) : fs.mkdtempSync(path.join(os.tmpdir(), 'cube-diag105-'));
fs.mkdirSync(tmp, { recursive: true });

let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const le32 = (v) => Buffer.from([v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255]);

const VERS = path.join(__dirname, '..', 'versoes');
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base');
const SAIDA_DSP = path.join(__dirname, '..', 'dsp', 'saida');
const SAIDAS = path.join(__dirname, '..', 'saidas');

try {
  if (!externas.armBin() || !externas.powershell()) {
    console.log('PULADA: ' + (externas.armBin() ? 'sem PowerShell: CUBE_POWERSHELL' : externas.ARM_FALTA));
    process.exit(3);
  }
  const { gerar } = require('../patch.js');
  const runArm = (n, a) => spawnSync(externas.arm(n), a, { encoding: 'utf8' });
  const ps = (a) => spawnSync(externas.powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ...a], { encoding: 'utf8' });
  const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common',
    '-Wall', '-Wextra', '-Werror', '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno',
    '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];

  // 0. Arquivos da 1.0.5 gravada em 06/12 intactos (o diagnóstico só acrescenta arquivos)
  const g105 = fs.readFileSync(path.join(BASE, 'gancho_105.c'), 'utf8'), g105f = fs.readFileSync(path.join(BASE, 'gancho_105f.c'), 'utf8');
  conf(!/diag_105|FUS_/.test(g105) && /disparar\(1u/.test(g105f) && /disparar\(2u/.test(g105f) && /disparar\(3u/.test(g105f),
    'gancho_105.c sem diagnóstico; gancho_105f.c com os 3 motivos do fusível');
  const NL = String.fromCharCode(10), CR = String.fromCharCode(13); // 1a linha do quente_bin.h = comentario com o nome da receita
  const corpoQ = (v) => fs.readFileSync(path.join(VERS, v, 'quente_bin.h'), 'utf8').split(CR).join('').split(NL).slice(1).join(NL);
  conf(corpoQ('cubebaby_plus_105').length > 1000 && corpoQ('cubebaby_plus_105') === corpoQ('diag105_fusivel') && corpoQ('cubebaby_plus_105') === corpoQ('diag105_so_twin'),
  'código quente (RAM) das versões de diagnóstico = o da 1.0.5 (quente_bin.h igual)');

  // Pilha (-fstack-usage) de cada fonte
  const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
  const su = {};
  for (const [src, inc] of [[path.join(SAIDA_DSP, 'master_103.c'), ''], [path.join(SAIDA_DSP, 'master_diag.c'), ''],
    [path.join(BASE, 'gancho_105f.c'), path.join(VERS, 'diag105_fusivel')], [path.join(AMP, 'eq4_105.c'), ''], [path.join(AMP, 'frio_101.c'), ''],
    [path.join(AMP, 'motor.c'), ''], [path.join(AMP, 'quente_101.c'), '']]) {
    const b = path.basename(src, '.c');
    const extra = b === 'quente_101' ? ['-DMARCA_101=0x32303154u'] : [];
    const sr = runArm('gcc', [...FLAGS, ...extra, ...(inc ? ['-I' + inc] : []), '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
    conf(sr.status === 0, 'compila sem aviso e com _Static_assert: ' + b + '.c');
    if (sr.status === 0) for (const line of fs.readFileSync(path.join(suDir, b + '.su'), 'utf8').trim().split(/\r?\n/)) {
      const p = line.split(/\t/); if (p.length >= 3) su[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
    }
  }
  const b = (n) => su[n]?.bytes || 0;
  const estaticas = Object.entries(su).filter(([n]) => /^(motor_no_17|diag_entrada|diag_saida|eq5_no_17|master_no_13_diag|master_no_13|disparar)$/.test(n));
  conf(estaticas.length === 7 && estaticas.every(([, v]) => v.tipo === 'static'), 'pilha estática (sem alocação dinâmica) nos ganchos de diagnóstico');
  const ramoControle = b('leve_controle') + Math.max(b('ts_analogico') + b('motor_taper') + b('mt_exp2'), b('ts_preparar'), b('mt_db'));
  const diag = Math.max(b('diag_entrada'), b('diag_saida')) + b('disparar'); // folhas chamadas antes/depois do caminho novo
  const piorTwin = b('motor_no_17') + Math.max(diag, b('quente_101') + b('leve_iniciar') + Math.max(b('leve_knobs'), ramoControle));
  const piorEq5 = b('motor_no_17') + Math.max(diag, b('eq5_no_17') + Math.max(b('eq5_pre_hpf'),
    b('eq5_executar') + Math.max(b('rbj_coef'), b('mt_db')) + b('mt_exp2'), b('eq5_ler_alvo'), b('eq5_restaurar_tone_fabrica'), b('eq5_aplanar_tone_fabrica')));
  conf(piorTwin <= 256 && piorEq5 <= 256, 'pior pilha núcleo 0 <= 256 B: Twin = ' + piorTwin + ' B; EQ5 + Polish = ' + piorEq5 + ' B');
  const piorMaster = b('master_no_13_diag') + b('master_no_13');
  conf(piorMaster <= 64, 'pilha núcleo 1: master_no_13_diag + master_no_13 = ' + piorMaster + ' B <= 64 B');

  const base = path.join(CAM.RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
  const casos = [
    { nome: 'diag105_fusivel', no13: 'master_no_13_diag', no17: 'motor_no_17' },
    { nome: 'diag105_so_twin', no13: null, no17: 'motor_no_17' },
    { nome: 'diag105_so_master', no13: 'master_no_13_diag', no17: null },
  ];
  for (const k of casos) {
    // 1. Build recompilado = saída salva (2 caminhos: diag105-construir.js e patch.js)
    const outC = path.join(tmp, k.nome + '_c');
    const rc = spawnSync(process.execPath, [path.join(VERS, 'diag105-construir.js'), k.nome, outC], { encoding: 'utf8' });
    const outP = path.join(tmp, k.nome);
    const r = gerar(path.join(VERS, k.nome, 'projeto.json'), outP);
    const up = r.novo, salvo = path.join(SAIDAS, k.nome, 'firmware.up');
    conf(rc.status === 0 && fs.readFileSync(path.join(outC, 'firmware.up')).equals(up) && fs.existsSync(salvo) && fs.readFileSync(salvo).equals(up),
      k.nome + ': construir.js = patch.js = saidas/' + k.nome + '/firmware.up (SHA256 ' + sha(up).slice(0, 8) + ')');
    // 2. Ganchos e setores
    const n13 = up.readUInt32LE(0x49A5C), n17 = up.readUInt32LE(0x49A60);
    conf(n13 === (k.no13 ? ((r.simbolos[k.no13] | 1) >>> 0) : 0x00809E71) && n17 === (k.no17 ? ((r.simbolos[k.no17] | 1) >>> 0) : 0x00809E81),
      k.nome + ': nó 0x13 = ' + (k.no13 || 'fábrica') + ', nó 0x17 = ' + (k.no17 || 'fábrica'));
    conf(r.setores[0] === 0x49000 && r.setores.slice(1).every((s) => s >= 0x50000 && s <= 0x52000) && r.codigo.length <= 12288,
      k.nome + ': setores ' + r.setores.map((s) => '0x' + s.toString(16)).join(', ') + ' (' + r.codigo.length + ' B)');
    const elf = path.join(outP, 'obj', 'firmware.elf');
    const sz = runArm('size', ['-A', elf]).stdout || '';
    conf(!/\.(data|bss)\s+[1-9]/.test(sz), k.nome + ': zero .data/.bss');
    const dis = runArm('objdump', ['-d', elf]).stdout || '';
    // base 0x80BE00 + deslocamento 0x84 (= 0x80BE84, DIAG->fus), como o gcc gera
    conf(/\.word\s+0x0080be00/i.test(dis) && /, #132\]/.test(dis) && !r.codigo.includes(le32(0x00805DA8)) && !r.codigo.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
      k.nome + ': usa o bloco 0x80BE80; sem 0x805Dxx nem 0x800168');
    // xTickCount = 0x801000 + 0x528 (#1320); SysTick VAL = 0xE000E000 + 0x18 (#24)
    if (k.no17) conf(/\.word\s+0x00801000/i.test(dis) && /, #1320\]/.test(dis) && /0xe000e000/i.test(dis) && /\[r\d+, #24\]/.test(dis), k.nome + ': fusível lê xTickCount (0x801528) e SysTick (0xE000E018)');
    // 3. gravar-patch no simulador + volta ao original
    const sim = path.join(tmp, k.nome + '_sim.bin'); fs.copyFileSync(base, sim);
    const gp = ps([CAM.CUBE_ROM, '-Simulador', sim, '-Acao', 'gravar-patch', '-Pasta', outP, '-Confirmar', 'GRAVAR PATCH ' + sha(up).slice(0, 8)]);
    const pos = fs.readFileSync(sim);
    conf(gp.status === 0 && /PATCH GRAVADO/.test(gp.stdout) && pos.subarray(0, 0x60000).equals(up.subarray(0x100, 0x60100)) &&
      pos.subarray(0x60000).equals(fs.readFileSync(base).subarray(0x60000)), k.nome + ': simulador gravar-patch ok, dados preservados');
    let volta = true;
    for (const s of r.setores) {
      const hx = '0x' + s.toString(16);
      const f = path.join(outP, 'gravacao', 'fabrica_0x' + s.toString(16).padStart(5, '0') + '.bin');
      const v = ps([CAM.CUBE_ROM, '-Simulador', sim, '-Acao', 'gravar-setor', '-Codigo', '-Setor', hx, '-Arquivo', f, '-Confirmar', 'GRAVAR CODIGO ' + hx]);
      volta = volta && v.status === 0 && /GRAVADO E CONFERIDO/.test(v.stdout);
    }
    conf(volta && fs.readFileSync(sim).equals(fs.readFileSync(base)), k.nome + ': simulador volta ao original nos ' + r.setores.length + ' setores');
  }
  console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
  process.exit(falhas ? 1 : 0);
} finally {
  if (criouTmp) try { fs.rmSync(tmp, { recursive: true, force: true }); } catch { }
}
