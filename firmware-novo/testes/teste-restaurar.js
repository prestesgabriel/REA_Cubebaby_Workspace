// Testes offline do cube-rom.ps1 -Acao restaurar-fabrica: nunca usa a frase certa (nada procura o pedal nem grava).
// Uso: node teste-restaurar.js
'use strict';
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const PS = require('../../ferramentas/caminhos.js').CUBE_ROM;
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
function rodar(args) { try { return { saida: execFileSync(require('../../ferramentas/externas.js').powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', PS, ...args], { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] }), erro: false }; } catch (e) { return { saida: String(e.stdout || '') + String(e.stderr || ''), erro: true }; } }
const semPedal = (s) => !/Unidade .*SMTLINK|Nao achei a unidade|Não achei a unidade|N.o achei a unidade/.test(s);
// planos
const c = rodar(['-Acao', 'restaurar-fabrica', '-Parte', 'codigo']);
ok(!c.erro && /95 setor\(es\), flash 0x01000-0x5ffff/.test(c.saida) && /RESTAURAR CODIGO DE FABRICA/.test(c.saida) && /Modo so mostrar/.test(c.saida) && semPedal(c.saida), 'plano código: 95 setores 0x01000-0x5FFFF, frase certa mostrada, não procura o pedal');
ok(/So regrava os setores diferentes/.test(c.saida), 'plano código sem -Forcar: só os setores diferentes');
const cf = rodar(['-Acao', 'restaurar-fabrica', '-Parte', 'codigo', '-Forcar']);
ok(!cf.erro && /Modo ENSAIO/.test(cf.saida) && semPedal(cf.saida), 'plano código com -Forcar: modo ensaio');
const s0 = rodar(['-Acao', 'restaurar-fabrica', '-Parte', 'setor0']);
ok(!s0.erro && /1 setor\(es\), flash 0x00000-0x00fff/.test(s0.saida) && /GRAVAR SETOR 0 DE FABRICA/.test(s0.saida) && /ATENCAO: o setor 0/.test(s0.saida) && semPedal(s0.saida), 'plano setor 0: 1 setor 0x00000-0x00FFF, aviso e frase própria');
// frases erradas (inclui a frase da outra parte)
for (const [parte, fr] of [['codigo', 'GRAVAR SETOR 0 DE FABRICA'], ['codigo', 'restaurar codigo'], ['setor0', 'RESTAURAR CODIGO DE FABRICA'], ['setor0', 'GRAVAR SETOR 0']]) {
  const r = rodar(['-Acao', 'restaurar-fabrica', '-Parte', parte, '-Confirmar', fr]); ok(!r.erro && /Modo so mostrar/.test(r.saida) && semPedal(r.saida), `${parte} com frase errada "${fr}": só plano`); }
// recusas
const sp = rodar(['-Acao', 'restaurar-fabrica']); ok(sp.erro && /Nada foi enviado/.test(sp.saida) && semPedal(sp.saida), 'sem -Parte: recusa');
const pi = rodar(['-Acao', 'restaurar-fabrica', '-Parte', 'tudo']); ok(pi.erro && semPedal(pi.saida), 'parte inválida (tudo): recusada pelo PowerShell');
const B = (function achar(d) { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const q = path.join(d, e.name); if (e.isDirectory()) { const x = achar(q); if (x) return x; } else if (e.name === 'cubebaby_B_20220706.up') return q; } return null; })(require('../../ferramentas/caminhos.js').FABRICA);
const ub = rodar(['-Acao', 'restaurar-fabrica', '-Parte', 'codigo', '-Up', B, '-Confirmar', 'RESTAURAR CODIGO DE FABRICA']);
ok(ub.erro && /Nada foi enviado/.test(ub.saida) && semPedal(ub.saida), 'base = firmware B (mesmo com a frase certa): recusa antes de procurar o pedal');
// o setor 0 continua proibido no gravar-setor
const tmp = path.join(require('os').tmpdir(), 'cube-teste-s0.bin'); fs.writeFileSync(tmp, Buffer.alloc(4096));
const gs = rodar(['-Acao', 'gravar-setor', '-Codigo', '-Setor', '0x0', '-Arquivo', tmp]); ok(gs.erro && /fora da trava/.test(gs.saida), 'gravar-setor continua recusando o setor 0');
// a entrada do setor 0 no C# só é usada pela restauração
const src = fs.readFileSync(PS, 'utf8'); const usos = src.split('EscreverSetor0(').length - 1;
ok(usos === 3 && /if \(\$s -eq 0\) \{ \[RomMode\]::EscreverSetor0\(\$Drive, 0x03/.test(src) && /if \(\$s -eq 0\) \{ \[RomMode\]::EscreverSetor0\(\$Drive, 0x01/.test(src), 'EscreverSetor0: 1 definição + 2 usos, só dentro do restaurar-fabrica');
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
