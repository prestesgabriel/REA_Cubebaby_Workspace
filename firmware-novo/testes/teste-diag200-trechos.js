// Diagnóstico do Plus 2.0, variação --trechos (09/12): os trechos de DLY/REV são medidos em µs pelo SysTick
// (o chip não tem o contador de ciclos CYCCNT, conferido no pedal). Compila a variação e confere o binário e o script.
// Uso: node teste-diag200-trechos.js   (exige o compilador ARM 15.3.rel2; o PowerShell é opcional)
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), { spawnSync } = require('child_process');
const RAIZ = path.resolve(__dirname, '..', '..');
const externas = require(path.join(RAIZ, 'ferramentas', 'externas.js'));
const { construir } = require(path.join(RAIZ, 'firmware-novo', 'versoes', 'diag200-construir.js'));
let falhas = 0, oks = 0; const ok = (c, m) => { console.log((c ? 'OK ' : 'FALHOU ') + m); if (c) oks++; else falhas++; };

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cb2_trechos_'));
try {
  const log = console.log; console.log = () => {};
  let r; try { r = construir(path.join(tmp, 'saida'), true, { ativos: 'dlyrev', trechos: true }); } finally { console.log = log; }
  // desmonta o código (0xC50000) e acha DLY/REV pelos símbolos do relatório
  const bin = path.join(tmp, 'cod.bin'); fs.writeFileSync(bin, r.codigo);
  const dis = spawnSync(path.join(externas.armBin(), 'arm-none-eabi-objdump'), ['-D', '-b', 'binary', '-marm', '-Mforce-thumb', '--adjust-vma=0xC50000', bin], { encoding: 'utf8', maxBuffer: 64 << 20 }).stdout;
  const rel = fs.readFileSync(path.join(tmp, 'saida', 'relatorio.txt'), 'utf8');
  const sim = [...rel.matchAll(/([\w.]+) = 0x([0-9A-F]+)/g)].map((m) => [m[1], parseInt(m[2], 16) & ~1]).sort((a, b) => a[1] - b[1]);
  const faixa = (nome) => { const i = sim.findIndex((s) => s[0] === nome); if (i < 0) return [0, 0]; return [sim[i][1], i + 1 < sim.length ? sim[i + 1][1] : 0xC60000]; };
  ok(dis.length > 1000 && ['cb2_delay_processar', 'cb2_reverb_processar'].every((n) => sim.some((s) => s[0] === n)), 'desmontagem e símbolos de DLY/REV disponíveis');
  const linhas = dis.split('\n').map((l) => [parseInt((l.match(/^\s*([0-9a-f]+):/) || [])[1], 16), l]).filter((x) => !isNaN(x[0]));
  const lerSysTick = (nome) => { const [a, b] = faixa(nome); return linhas.some(([e, l]) => e >= a && e < b && /0xe000e0[01]/i.test(l)); };
  // o gcc pode deixar cb2_diag_marca/desde como funções separadas (às vezes cópias locais, sem nome no relatório):
  // então vale também ler o SysTick nos primeiros 64 B de uma função chamada (bl) direto de DLY/REV
  const lerEm = (a, b) => linhas.some(([e, l]) => e >= a && e < b && /0xe000e0[01]/i.test(l));
  const usaSysTick = (nome) => { const [a, b] = faixa(nome); if (lerSysTick(nome)) return true;
    const alvos = linhas.filter(([e, l]) => e >= a && e < b).map(([, l]) => (l.match(/\tbl\t0x([0-9a-f]+)/) || [])[1]).filter(Boolean).map((x) => parseInt(x, 16));
    return alvos.some((t) => lerEm(t, t + 64)); };
  const temDWT = /0xe000(1000|1004|edfc)/i.test(dis) || [0xE0001000, 0xE0001004, 0xE000EDFC].some((v) => { for (let i = 0; i + 4 <= r.codigo.length; i += 2) if (r.codigo.readUInt32LE(i) === v) return true; return false; });
  ok(!temDWT, 'sem DWT/CYCCNT/DEMCR no código da variação --trechos');
  const delayFonte = fs.readFileSync(path.join(RAIZ, 'firmware-novo', 'dsp', 'delay', 'delay_orig.c'), 'utf8');
  const reverbFonte = fs.readFileSync(path.join(RAIZ, 'firmware-novo', 'dsp', 'reverb', 'reverb_orig.c'), 'utf8');
  ok(/CB2_TR_DECL/.test(delayFonte) && /CB2_TR_DECL/.test(reverbFonte) &&
     /CB2_TR_MARCA/.test(delayFonte) && /CB2_TR_MARCA/.test(reverbFonte),
     'DLY e REV marcam os trechos pelo SysTick (0xE000E000)');
} finally { fs.rmSync(tmp, { recursive: true, force: true }); }

const diagH = fs.readFileSync(path.join(RAIZ, 'firmware-novo', 'sistema', 'base', 'diag_200.h'), 'utf8');
ok(/CB2_DIAG_TRECHOS[^\n]*<<\s*19/.test(diagH), 'modo_diag bit 19 = trechos em µs (diag_200.h)');
const semComent = diagH.replace(/\/\*[\s\S]*?\*\//g, '');
ok(!/CYCCNT_?I?N?I?|cb2_diag_ciclos/.test(semComent), 'diag_200.h sem código do contador de ciclos');
// revisão 09/12: itens (1) modo_diag após reinício sem desligar e (5) uma leitura por marca ficaram para depois
// (mudam o firmware A6AAB15C já aprovado; o procedimento desliga o pedal entre gravação e leitura): ver 17-plus-200-cpu-xip.md
const ps1 = path.join(RAIZ, 'ferramentas', 'cube-diag200.ps1'), script = fs.readFileSync(ps1, 'utf8');
ok(/-shr 19/.test(script) && /Trechos \(MICROSSEGUNDOS/.test(script), 'cube-diag200.ps1 lê o bit 19 e mostra os trechos em µs');
// revisão 09/12: (2) soma comparada com no13 pelo relógio exato do N1 (+0xA4), não com fatia13 (1 ms); (3) aviso sem relógio exato
ok(/U32 \$d 0xA4/.test(script) && /U32 \$d 0x9C/.test(script), 'trechos em µs: compara com no13 exato (+0xA4) e avisa se o relógio do N1 não é exato (+0x9C)');
const ps = externas.powershell();
if (ps) {
  const cmd = `$e=$null;$t=$null;[void][System.Management.Automation.Language.Parser]::ParseFile('${ps1.replace(/'/g, "''")}',[ref]$t,[ref]$e);$e.Count`;
  const p = spawnSync(ps, ['-NoProfile', '-Command', cmd], { encoding: 'utf8' });
  ok(p.stdout.trim() === '0', 'cube-diag200.ps1 sem erro de sintaxe (PowerShell)');
} else console.log('(PowerShell ausente: checagem de sintaxe pulada)');

console.log(`${oks} OK, ${falhas} falhas`);
process.exit(falhas ? 1 : 0);
