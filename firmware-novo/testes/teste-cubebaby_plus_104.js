// Testes do patch permanente Cube Baby Plus 1.0.4 (Twin no slot 1 + EQ4 e Master por preset nos slots 2-9 + Volume Master global no no 0x13).
// Parte ARM/PowerShell; a matematica do Master por preset (DSP em C no host e codificacao dos bytes) esta em teste-eq4-master.js.
//   node teste-cubebaby_plus_104.js <pasta tmp nova>   (build ARM 15.3.rel2, objdump, -fstack-usage, -Simulador)
// Sem CUBE_ARM_BIN ou CUBE_POWERSHELL sai com codigo 3 (= PULADA no rodar-todos.js).
// Confere: (1) quente_bin.h da versao = parte quente recompilada (marca T102); (2) construir.js = patch.js e = saidas/cubebaby_plus_104 (se existir);
//  (3) setores 0x49000/0x50000/0x51000 (<= 8192 B), ganchos no13 e no17, zero .data/.bss/.rodata; (4) desmontagem sem enderecos proibidos;
//  (5) pilha estatica: master_no_13 <= 64 B (nucleo 1) e Twin/EQ4+Master <= 256 B (nucleo 0, agora com mt_db no caminho do EQ4);
//  (6) tamanho do estado do EQ4 (_Static_assert compilam no ARM de 32 bits); (7) gravar-patch no -Simulador e volta ao original.
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), crypto = require('crypto'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const externas = require('../../ferramentas/externas.js');

const tmpArg = process.argv.slice(2).find((a) => !a.startsWith('-'));
const criouTmp = !tmpArg;
const tmp = tmpArg ? path.resolve(tmpArg) : fs.mkdtempSync(path.join(os.tmpdir(), 'cube-cubebaby_plus_104-'));
fs.mkdirSync(tmp, { recursive: true });

let falhas = 0;
const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const le32 = (v) => Buffer.from([v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255]);

const T104 = path.join(__dirname, '..', 'versoes', 'cubebaby_plus_104'); // receita: projeto.json + quente_bin.h
const AMP = path.join(__dirname, '..', 'dsp', 'amp'), BASE = path.join(__dirname, '..', 'sistema', 'base'); // fontes de producao
const SAIDA_DSP = path.join(__dirname, '..', 'dsp', 'saida'); // master_103.c/.h (no 0x13)
const SALVO = path.join(__dirname, '..', 'saidas', 'cubebaby_plus_104');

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

  // 1. Parte quente (marca T102, a mesma do 1.0.2/1.0.3) recompilada = cubebaby_plus_104/quente_bin.h
  const cc = runArm('gcc', [...FLAGS, '-DMARCA_101=0x32303154u', '-fstack-usage', '-c', path.join(AMP, 'quente_101.c'), '-o', path.join(tmp, 'q.o')]);
  const ld = runArm('ld', ['-Ttext=0x8359C0', '--no-undefined', '-e', 'quente_101', '-o', path.join(tmp, 'q.elf'), path.join(tmp, 'q.o')]);
  const oc = runArm('objcopy', ['-O', 'binary', '-j', '.text', path.join(tmp, 'q.elf'), path.join(tmp, 'q.bin')]);
  let qBin = fs.existsSync(path.join(tmp, 'q.bin')) ? fs.readFileSync(path.join(tmp, 'q.bin')) : Buffer.alloc(0);
  if (qBin.length % 4) qBin = Buffer.concat([qBin, Buffer.alloc(4 - (qBin.length % 4))]);
  const qSz = runArm('size', ['-A', path.join(tmp, 'q.elf')]).stdout || '';
  conf(cc.status === 0 && ld.status === 0 && oc.status === 0 && qBin.length > 0 && 0x8359C0 + qBin.length <= 0x836000 && !/\.(data|bss|rodata)\s+[1-9]/.test(qSz),
    'quente_101 (T102) compilado em 0x8359C0 (' + qBin.length + ' B), zero .data/.bss/.rodata');
  const qHdr = fs.readFileSync(path.join(T104, 'quente_bin.h'), 'utf8');
  const qBody = (qHdr.match(/QUENTE_BIN\[\d+\]\s*=\s*\{([\s\S]*?)\};/) || [])[1] || '';
  const qWords = [...qBody.matchAll(/0x([0-9A-F]+)u/g)].map((m) => parseInt(m[1], 16) >>> 0);
  const qFromHdr = Buffer.alloc(qWords.length * 4);
  qWords.forEach((w, i) => qFromHdr.writeUInt32LE(w, i * 4));
  conf(qFromHdr.length > 0 && qFromHdr.equals(qBin), 'cubebaby_plus_104/quente_bin.h bate byte a byte com quente_101 recompilado');

  // 2. Build e conferencia do patch
  const outConstruir = path.join(tmp, 'construir');
  const rc = spawnSync(process.execPath, [path.join(T104, 'construir.js'), outConstruir], { encoding: 'utf8' });
  conf(rc.status === 0 && fs.existsSync(path.join(outConstruir, 'firmware.up')), 'cubebaby_plus_104/construir.js gera firmware.up em pasta temporaria');
  const saidaTmp = path.join(tmp, 'patch');
  const r = gerar(path.join(T104, 'projeto.json'), saidaTmp);
  const up = r.novo;
  if (fs.existsSync(path.join(SALVO, 'firmware.up'))) {
    conf(fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up),
      'patch recompilado = saidas/cubebaby_plus_104/firmware.up (SHA256 ' + sha(up).slice(0, 16) + ')');
  } else {
    console.log('AVISO: saidas/cubebaby_plus_104/ ainda nao existe; SHA256 do build = ' + sha(up) + ' (guardar a saida depois de ouvir/aprovar)');
  }
  conf(fs.existsSync(path.join(outConstruir, 'firmware.up')) && fs.readFileSync(path.join(outConstruir, 'firmware.up')).equals(up),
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
    'referencia M_CTRL (0x80bf40) presente na desmontagem do cubebaby_plus_104');
  conf(/00?80bf50/i.test(dis) || (/00?80bf00/i.test(dis) && /#80\b.*0x50/.test(dis)),
    'referencia M_DSP (0x80bf50) presente na desmontagem do cubebaby_plus_104');
  for (const pat of [/00?809e71/i, /00?809e81/i, /00?8173c8/i, /00?8359c0/i, /00?80cb74/i, /00?80cbb8/i]) {
    conf(pat.test(dis), 'referencia ' + pat + ' presente na desmontagem do cubebaby_plus_104');
  }
  conf(!r.codigo.includes(le32(0x00805DA8)) && !r.codigo.includes(le32(0x00800168)) && !/805d|800168/i.test(dis),
    'sem enderecos proibidos/antigos (0x805Dxx e 0x800168 ausentes)');

  // 3. Pilha estatica (-fstack-usage). Os _Static_assert de cubebaby_plus_101.h/cubebaby_plus_104.h (estado cabe antes de 0x8359C0) so valem no ARM de 32 bits:
  //    se algum falhar, a compilacao abaixo falha.
  const suDir = path.join(tmp, 'su'); fs.mkdirSync(suDir, { recursive: true });
  const suMap = {};
  const lerSu = (arq) => {
    for (const line of fs.readFileSync(arq, 'utf8').trim().split(/\r?\n/)) {
      const p = line.split(/\t/); if (p.length >= 3) suMap[p[0].split(':').pop()] = { bytes: +p[1], tipo: p[2] };
    }
  };
  for (const src of [path.join(SAIDA_DSP, 'master_103.c'), path.join(BASE, 'gancho_104.c'), path.join(AMP, 'eq4_104.c'),
    path.join(AMP, 'frio_101.c'), path.join(AMP, 'motor.c')]) {
    const b = path.basename(src, '.c');
    const sr = runArm('gcc', [...FLAGS, '-I' + T104, '-fstack-usage', '-c', src, '-o', path.join(suDir, b + '.o')]);
    conf(sr.status === 0, 'compila e pilha -fstack-usage: ' + b + '.c OK (inclui os _Static_assert de tamanho do estado)');
    if (sr.status === 0) lerSu(path.join(suDir, b + '.su'));
  }
  lerSu(path.join(tmp, 'q.su'));
  const pilhaMaster = suMap.master_no_13?.bytes ?? 9999;
  conf(pilhaMaster <= 64, 'pilha nucleo 1 master_no_13 = ' + pilhaMaster + ' B <= 64 B (total <= ' + (312 + pilhaMaster) + ' B de 1024 B)');
  const b = (n) => suMap[n]?.bytes || 0;
  const ramoControle = b('leve_controle') + Math.max(b('ts_analogico') + b('motor_taper') + b('mt_exp2'), b('ts_preparar'), b('mt_db'));
  const piorTwin = b('motor_no_17') + b('quente_101') + b('leve_iniciar') + Math.max(b('leve_knobs'), ramoControle);
  // EQ4 + Master: eq4_executar chama rbj_coef (-> mt_exp2) e agora tambem mt_db (-> mt_exp2); vale o maior ramo
  const piorEq4 = b('motor_no_17') + b('eq4_no_17') + Math.max(
    b('eq4_executar') + Math.max(b('rbj_coef'), b('mt_db')) + b('mt_exp2'),
    b('eq4_ler_alvo'), b('eq4_restaurar_tone_fabrica'), b('eq4_aplanar_tone_fabrica'));
  conf(piorTwin <= 256 && piorEq4 <= 256,
    'pior pilha nucleo 0 <= 256 B: Twin = ' + piorTwin + ' B; EQ4 + Master = ' + piorEq4 + ' B');

  // 4. gravar-patch plano e -Simulador + volta ao original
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
  'simulador gravar-patch: codigo = Cube Baby Plus 1.0.4, dados do pedal preservados');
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
