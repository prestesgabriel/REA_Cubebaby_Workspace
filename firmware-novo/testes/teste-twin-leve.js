// Twin LEVE pela RAM (offline, sem pedal). Recompila tudo numa pasta temporária e compara com o que vai ao pedal:
// parte fria (patch saidas/motor-leve: só 0x50000-0x51FFF, sem gancho), enderecos.h = nm desse patch, parte quente
// (leve/twin_leve.bin em 0x8359C0) e trampolim; o gravar-patch planeja só esses setores; o patch.js recusa estado em 0x805DA8;
// o cube-twin-ram.ps1 tem travas certas e quadros SysEx iguais aos calculados aqui. Uso: node teste-twin-leve.js <pasta nova>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawnSync } = require('child_process');
const { gerar } = require('../patch.js');
const tmp = process.argv[2]; if (!tmp) { console.log('uso: node teste-twin-leve.js <pasta nova>'); process.exit(2); }
let falhas = 0; const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const CAM = require('../../ferramentas/caminhos.js'), FER = CAM.FERRAMENTAS, FER_LEGADO = CAM.FERRAMENTAS_LEGADO;
const LEVE = path.join(__dirname, '..', 'prototipos', 'leve'), SALVO = path.join(__dirname, '..', 'prototipos', 'saidas', 'motor-leve');
const externas = require('../../ferramentas/externas.js');
const ps = (args) => spawnSync(externas.powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ...args], { encoding: 'utf8' });
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
if (!externas.armBin() || !externas.powershell()) { console.log('FALHOU ' + (externas.armBin() ? 'PowerShell não encontrado' : externas.ARM_FALTA)); process.exit(1); }
const run = (n, a) => spawnSync(externas.arm(n), a, { encoding: 'utf8' });
const ferr = fs.readFileSync(path.join(FER_LEGADO, 'cube-twin-ram.ps1'), 'utf8'), cte = (n) => (ferr.match(new RegExp('\\$' + n + " = '([0-9A-F]+)'")) || [])[1];

// 1. trava da RAM: o projeto antigo (estado em 0x805DA8) é recusado
let recusou = ''; try { gerar(path.join(__dirname, '..', 'prototipos', 'projeto-ram.json'), path.join(tmp, 'recusa')); } catch (e) { recusou = String(e.message || e); }
conf(/fora das sobras/.test(recusou), 'patch.js recusa estado em 0x805DA8 (reseta o pedal)');

// 2. parte fria
const r = gerar(path.join(LEVE, 'projeto.json'), path.join(tmp, 'fria'));
const up = fs.readFileSync(path.join(tmp, 'fria', 'firmware.up'));
conf(fs.existsSync(path.join(SALVO, 'firmware.up')) && fs.readFileSync(path.join(SALVO, 'firmware.up')).equals(up), 'parte fria recompilada = saidas/motor-leve (SHA256 ' + sha(up).slice(0, 16) + ')');
conf(cte('SHA_PATCH') && sha(up).startsWith(cte('SHA_PATCH')), 'SHA256 da parte fria = o da ferramenta');
conf(r.setores.join(',') === [0x50000, 0x51000].join(',') && up.readUInt32LE(0x49A60) === 0x00809E81 && up.readUInt32LE(0x49A5C) === 0x00809E71, 'só os setores 0x50000 e 0x51000, sem gancho (literais dos nós = originais)');
conf(+(ferr.match(/\$COD_TAM = (\d+)/) || [])[1] === r.codigo.length, 'tamanho da parte fria na ferramenta = ' + r.codigo.length + ' B');
const nm = run('nm', [path.join(tmp, 'fria', 'obj', 'firmware.elf')]).stdout, sim = (n) => parseInt((nm.match(new RegExp('^([0-9a-f]{8}) [TtR] ' + n + '$', 'm')) || [])[1], 16);
const end = fs.readFileSync(path.join(LEVE, 'enderecos.h'), 'utf8'), ed = (n) => parseInt((end.match(new RegExp('#define ' + n + ' (0x[0-9A-F]+)u')) || [])[1], 16);
conf(ed('END_LEVE_INICIAR') === sim('leve_iniciar') && ed('END_LEVE_CONTROLE') === sim('leve_controle') && ed('END_LEVE_KNOBS') === sim('leve_knobs') && ed('END_PERFIL_TWIN') === sim('PERFIL_TWIN'),
  'enderecos.h = nm da parte fria (leve_iniciar, leve_knobs, leve_controle, PERFIL_TWIN)');

// 3. parte quente e trampolim
const FLAGS = ['-mcpu=cortex-m4', '-mthumb', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin', '-fno-common', '-Wall', '-Wextra', '-Werror',
  '-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno', '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];
const cc = run('gcc', [...FLAGS, '-c', path.join(LEVE, 'twin_leve.c'), '-o', path.join(tmp, 'q.o')]);
run('ld', ['-Ttext=0x8359C0', '--no-undefined', '-e', 'twin_leve', '-o', path.join(tmp, 'q.elf'), path.join(tmp, 'q.o')]);
run('objcopy', ['-O', 'binary', '-j', '.text', path.join(tmp, 'q.elf'), path.join(tmp, 'q.bin')]);
const cod = fs.readFileSync(path.join(LEVE, 'twin_leve.bin'));
conf(cc.status === 0 && fs.existsSync(path.join(tmp, 'q.bin')) && fs.readFileSync(path.join(tmp, 'q.bin')).equals(cod), 'parte quente recompilada = twin_leve.bin (' + cod.length + ' B; _Static_assert do estado passou)');
conf(/^008359c0 T twin_leve$/m.test(run('nm', [path.join(tmp, 'q.elf')]).stdout) && !/\.(data|bss|rodata)\s+[1-9]/.test(run('size', ['-A', path.join(tmp, 'q.elf')]).stdout) && 0x8359C0 + cod.length <= 0x836000,
  'parte quente em 0x8359C0, sem .data/.bss/.rodata, dentro da sobra testada (até 0x' + (0x8359C0 + cod.length).toString(16) + ')');
const le = (v) => [v & 255, (v >> 8) & 255, (v >> 16) & 255, v >>> 24];
for (const v of [sim('leve_iniciar') | 1, sim('leve_controle') | 1, sim('leve_knobs') | 1, sim('PERFIL_TWIN'), 0x00809E81, 0x00832B81, 0x008358B0]) if (!cod.includes(Buffer.from(le(v)))) conf(false, 'literal 0x' + v.toString(16) + ' ausente na parte quente');
conf(!cod.includes(Buffer.from([0x00, 0x5D, 0x80, 0x00])) && !cod.includes(Buffer.from([0xA8, 0x5D, 0x80, 0x00])), 'parte quente não usa 0x805Dxx');
const tramp = fs.readFileSync(path.join(LEVE, 'trampolim.bin'));
conf(tramp.toString('hex') === 'dff800f0c1598300', 'trampolim = ldr.w pc,[pc] -> 0x8359C1');
conf(cte('SHA_COD') && sha(cod).startsWith(cte('SHA_COD')) && cte('SHA_TRAMP') && sha(tramp).startsWith(cte('SHA_TRAMP')), 'SHA256 da parte quente e do trampolim = os da ferramenta');

// 4. plano do gravar-patch (só mostrar)
const so = ps([path.join(FER, 'cube-rom.ps1'), '-Acao', 'gravar-patch', '-Pasta', path.join(tmp, 'fria')]).stdout || '';
conf(/flash 0x50000/.test(so) && /flash 0x51000/.test(so) && !/flash 0x49000/.test(so) && /Modo so mostrar: nada foi enviado/.test(so), 'gravar-patch: plano só com 0x50000 e 0x51000, nada enviado');

// 5. ferramenta
const tr = ps([path.join(FER_LEGADO, 'cube-twin-ram.ps1'), '-Acao', 'testar-travas']);
conf(tr.status === 0 && /TRAVAS OK/.test(tr.stdout), 'travas da ferramenta (1 byte em 0x825ED9 com 0x9E/0xBC; código e trampolim = arquivos; passos 0 e 6; contadores = zeros; nada em 0x805DA8)');
const off = (a) => (a - 0x834660 + 2 ** 32) % 2 ** 32;
const quadro = (a, d) => { const c = [4, ...le(off(a)), d.length, 0, 0, ...d]; const x = c.reduce((p, q) => (p + q) & 255, 0); return [0, 0x59, 0x22, c.length & 255, c.length >> 8, 0, ...c, (~x) & 255].map((b) => b.toString(16).toUpperCase().padStart(2, '0')).join(' '); };
const mo = ps([path.join(FER_LEGADO, 'cube-twin-ram.ps1')]).stdout || '';
let todos = true; for (let o = 0; o < cod.length; o += 64) todos = todos && mo.includes(quadro(0x8359C0 + o, [...cod.subarray(o, o + 64)]));
conf(todos && mo.includes(quadro(0x80BC80, [...tramp])), 'quadros da parte quente (' + Math.ceil(cod.length / 64) + ') e do trampolim = calculados aqui');
conf(mo.includes('(1 byte, 0x9E -> 0xBC): ' + quadro(0x825ED9, [0xBC])) && mo.includes('(1 byte, 0xBC -> 0x9E): ' + quadro(0x825ED9, [0x9E])), 'quadros do ponteiro (1 byte) = calculados aqui');
conf(mo.includes(quadro(0x80BF00, new Array(44).fill(0))) && mo.includes('0 = ' + quadro(0x80BF00, [0, 0, 0, 0])) && mo.includes('6 = ' + quadro(0x80BF00, [6, 0, 0, 0])), 'quadros dos contadores e dos passos 0 e 6 = calculados aqui');
conf(!mo.includes(' 04 78 18 FF FF '), 'nenhum quadro grava os 4 bytes do ponteiro (0x825ED8)');
conf(/falta -Confirmar "LIGAR TWIN"/.test(ps([path.join(FER_LEGADO, 'cube-twin-ram.ps1'), '-Acao', 'ligar']).stdout || ''), 'ligar sem a frase: nada enviado');
console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK'); process.exit(falhas ? 1 : 0);
