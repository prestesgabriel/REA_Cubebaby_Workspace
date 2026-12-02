// Testa o modo hook do checar-docs.js com entradas iguais às do Claude Code (PostToolUse: tool_input.file_path absoluto,
// com barras invertidas no Windows). Cria arquivos temporários dentro de docs/ e apaga no fim.
// Uso: node teste-hook-docs.js
'use strict';
const fs = require('fs'), path = require('path'), { spawnSync } = require('child_process');
const RAIZ = path.resolve(__dirname, '..', '..'), CHK = path.join(__dirname, 'checar-docs.js');
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const hook = (entrada) => { const r = spawnSync(process.execPath, [CHK, '--hook'], { input: entrada, encoding: 'utf8' }); return { cod: r.status, err: r.stderr || '' }; };
const payload = (f) => JSON.stringify({ hook_event_name: 'PostToolUse', tool_name: 'Edit', tool_input: { file_path: f } });
const grande = path.join(RAIZ, 'docs', 'teste-hook-grande.tmp.md'), largo = path.join(RAIZ, 'docs', 'teste-hook-largo.tmp.md'), normal = path.join(RAIZ, 'docs', 'teste-hook-normal.tmp.md');
const historico = path.join(RAIZ, 'docs', 'historico', 'HISTORICO.md');   // real, 724 linhas: tem de ser isento (nada é criado em docs/historico)
try {
  fs.writeFileSync(grande, Array.from({ length: 350 }, (_, i) => 'linha ' + i).join('\n') + '\n');
  fs.writeFileSync(largo, ('x'.repeat(999) + '\n').repeat(45));          // 45 linhas, ~45.000 caracteres
  fs.writeFileSync(normal, '# ok\n\ncurto\n');
  let r = hook(payload(grande)); ok(r.cod === 2 && /350 linhas \(limite 300\)/.test(r.err), 'arquivo com 350 linhas: hook sai com 2 e explica no stderr');
  r = hook(payload(largo)); ok(r.cod === 2 && /caracteres \(limite 40000\)/.test(r.err), 'arquivo com poucas linhas mas 45.000 caracteres: barrado pelo limite de caracteres');
  r = hook(payload(normal)); ok(r.cod === 0 && r.err === '', 'arquivo normal: passa em silêncio');
  r = hook(payload(historico)); ok(fs.existsSync(historico) && r.cod === 0, 'docs/historico/ é isento (HISTORICO.md real, 724 linhas)');
  r = hook(payload(path.join(RAIZ, 'ferramentas', 'cube-rom.ps1'))); ok(r.cod === 0, 'arquivo que não é .md: ignorado');
  r = hook(payload('C:\\Windows\\fora-do-projeto.md')); ok(r.cod === 0, 'fora do projeto: ignorado');
  r = hook('{lixo'); ok(r.cod === 0, 'JSON inválido: não quebra a edição');
  r = hook(payload(path.join(RAIZ, 'AGENTS.md'))); ok(r.cod === 0, 'AGENTS.md atual (manual central): dentro do limite');
  r = hook(payload(path.join(RAIZ, 'CLAUDE.md'))); ok(r.cod === 0, 'CLAUDE.md atual (só importa o AGENTS.md): dentro do limite');
  const c = spawnSync(process.execPath, [CHK, '--arquivo', grande], { encoding: 'utf8' }); ok(c.status === 1 && /FALHOU/.test(c.stdout), 'modo --arquivo também acusa o arquivo grande');
} finally { for (const f of [grande, largo, normal]) try { fs.unlinkSync(f); } catch { } }
ok(![grande, largo, normal].some((f) => fs.existsSync(f)), 'temporários apagados');
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
