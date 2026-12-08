// Testes offline do cube-rom.ps1 -Acao gravar-patch: só usa frases ERRADAS (nunca chega a procurar o pedal).
// Uso: node teste-gravar-patch.js <pasta de um patch bom gerado pelo patch.js> <pasta temporária>
'use strict';
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process'); const { crc16 } = require('../patch.js');
const [bom, tmp] = process.argv.slice(2); if (!bom || !tmp) { console.log('uso: node teste-gravar-patch.js <patch bom> <pasta temporária>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
const PS = require('../../ferramentas/caminhos.js').CUBE_ROM;
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
function rodar(args) { try { return { saida: execFileSync(require('../../ferramentas/externas.js').powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', PS, ...args], { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] }), erro: false }; } catch (e) { return { saida: String(e.stdout || '') + String(e.stderr || ''), erro: true }; } }
const naoProcurouPedal = (s) => !/SMTLINK DEVICE \(modo|Unidade .*SMTLINK|Nao achei a unidade|Não achei a unidade/.test(s);
// patch derivado: copia o firmware.up bom, aplica uma mudança e (opcional) corrige o CRC
let n = 0;
function derivado(mudar, corrigirCrc = true) {
  const d = path.join(tmp, 'd' + (++n)); fs.mkdirSync(d); const b = fs.readFileSync(path.join(bom, 'firmware.up')); mudar(b);
  if (corrigirCrc) b.writeUInt32LE(crc16(b.subarray(0x100)), 0x14); fs.writeFileSync(path.join(d, 'firmware.up'), b); return d;
}
// 1) plano do patch bom
const p = rodar(['-Acao', 'gravar-patch', '-Pasta', bom]);
ok(!p.erro && /Modo so mostrar/.test(p.saida) && naoProcurouPedal(p.saida), 'patch bom: só mostra o plano, não procura o pedal');
const ordem = [...p.saida.matchAll(/flash (0x[0-9a-f]{5}): CRC novo (0x[0-9a-f]{4})/g)].map((m) => m[1] + '=' + m[2]);
ok(ordem.join(',') === '0x50000=0x102d,0x49000=0xdcd7', 'ordem e CRCs: código 0x50000 primeiro, gancho 0x49000 por último (' + ordem.join(',') + ')');
ok(/0x49a60: 0x00809e81 -> 0x00c50001/i.test(p.saida), 'gancho no17 mostrado 0x00809E81 -> 0x00C50001');
const restaura = [...p.saida.matchAll(/gravar-setor -Codigo -Setor (0x[0-9a-f]+)/g)].map((m) => m[1]);
ok(restaura.join(',') === '0x49000,0x50000', 'restauração na ordem inversa (gancho primeiro): ' + restaura.join(','));
const g = path.join(bom, 'gravacao');
const up = fs.readFileSync(path.join(bom, 'firmware.up'));
ok(fs.readFileSync(path.join(g, 'novo_0x49000.bin')).equals(up.subarray(0x49100, 0x4A100)) && fs.readFileSync(path.join(g, 'novo_0x50000.bin')).equals(up.subarray(0x50100, 0x51100)), 'novo_*.bin = trechos do firmware.up');
const fab = (function achar(d) { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const q = path.join(d, e.name); if (e.isDirectory()) { const x = achar(q); if (x) return x; } else if (e.name === 'cubebaby_A_20220706.up') return q; } return null; })(require('../../ferramentas/caminhos.js').FABRICA);
const A = fs.readFileSync(fab);
ok(fs.readFileSync(path.join(g, 'fabrica_0x49000.bin')).equals(A.subarray(0x49100, 0x4A100)) && fs.readFileSync(path.join(g, 'fabrica_0x50000.bin')).equals(A.subarray(0x50100, 0x51100)), 'fabrica_*.bin = trechos do .up A');
// a cópia de fábrica é aceita pelo gravar-setor -Codigo (restauração possível), em modo só mostrar
const r = rodar(['-Acao', 'gravar-setor', '-Codigo', '-Setor', '0x49000', '-Arquivo', path.join(g, 'fabrica_0x49000.bin')]);
ok(!r.erro && /conferido/.test(r.saida) && /Modo s/.test(r.saida) && naoProcurouPedal(r.saida), 'restauração do setor 0x49000 aceita pelo gravar-setor -Codigo (só plano)');
// 2) frase errada
const f = rodar(['-Acao', 'gravar-patch', '-Pasta', bom, '-Confirmar', 'GRAVAR PATCH 00000000']);
ok(!f.erro && /Modo so mostrar/.test(f.saida) && naoProcurouPedal(f.saida), 'frase errada: nada enviado, não procura o pedal');
// 3) recusas
function recusa(desc, pasta, extra = []) { const x = rodar(['-Acao', 'gravar-patch', '-Pasta', pasta, '-Confirmar', 'GRAVAR PATCH 00000000', ...extra]);
  ok(x.erro && /Nada foi enviado/.test(x.saida) && naoProcurouPedal(x.saida), 'recusa ' + desc + ' -> ' + ((x.saida.match(/(?:Exception|throw|^)[^\r\n]*Nada foi enviado[^\r\n]*/m) || [''])[0].trim().slice(0, 110))); }
recusa('pasta sem firmware.up', path.join(tmp, 'vazia_' + Date.now()));
recusa('firmware.up igual ao .up A', derivado((b) => A.copy(b)));
recusa('byte mudado fora do permitido (0x30000)', derivado((b) => { b[0x30000] ^= 0xFF; }));
recusa('byte mudado no cabeçalho HLKJ (0x120)', derivado((b) => { b[0x120] ^= 0x01; }));
recusa('gancho apontando fora do código novo', derivado((b) => { b.writeUInt32LE(0x00C40001, 0x49A60); }));
recusa('gancho saida apontando fora do código novo', derivado((b) => { b.writeUInt32LE(0x00C40001, 0x46480); }));
recusa('gancho sem o bit Thumb', derivado((b) => { b.writeUInt32LE(0x00C50000, 0x49A60); }));
recusa('gancho apontando para área vazia', derivado((b) => { b.writeUInt32LE(0x00C58001, 0x49A60); }));
recusa('CRC do CONFIG errado', derivado((b) => { b[0x50110] ^= 0x01; }, false));
const B = fab.replace('cubebaby_A_20220706.up', 'cubebaby_B_20220706.up');
recusa('.up base que não é o A (firmware B)', bom, ['-Up', B]);
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK');
process.exit(falhas ? 1 : 0);
