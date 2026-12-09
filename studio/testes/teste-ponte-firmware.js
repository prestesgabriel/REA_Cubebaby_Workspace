// Testes offline da ponte do firmware no servidor.js (nunca usa a frase certa: nada é gravado).
// Uso: node teste-ponte-firmware.js <porta de um servidor.js já rodando>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const porta = parseInt(process.argv[2] || '8799', 10), base = 'http://127.0.0.1:' + porta;
const PATCH_NOME = 'cubebaby_plus_200';
const FW_PATH = path.resolve(__dirname, '..', '..', 'firmware-novo', 'saidas', PATCH_NOME, 'firmware.up');
const SHA8 = crypto.createHash('sha256').update(fs.readFileSync(FW_PATH)).digest('hex').slice(0, 8).toUpperCase();
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
async function post(nome, corpo, { token, origem = base, tipo = 'application/json' } = {}) {
  const h = { 'Content-Type': tipo }; if (token) h['X-Studio-Token'] = token; if (origem) h.Origin = origem;
  const r = await fetch(base + '/api/firmware/' + nome, { method: 'POST', headers: h, body: JSON.stringify(corpo || {}) }); return { cod: r.status, j: await r.json().catch(() => ({})) };
}
(async () => {
  const t = await (await fetch(base + '/api/firmware/token')).json(); ok(/^[0-9a-f]{32}$/.test(t.token), 'token de 32 hex');
  const tk = t.token;
  // travas de acesso
  ok((await post('patches', {}, {})).cod === 403, 'sem token: 403');
  ok((await post('patches', {}, { token: 'x'.repeat(32) })).cod === 403, 'token errado: 403');
  ok((await post('patches', {}, { token: tk, origem: 'https://site-qualquer.com' })).cod === 403, 'outra origem com token: 403');
  ok((await post('patches', {}, { token: tk, origem: null })).cod === 403, 'sem Origin: 403');
  ok((await post('patches', {}, { token: tk, tipo: 'text/plain' })).cod === 403, 'Content-Type text/plain: 403');
  ok((await fetch(base + '/api/firmware/patches')).status === 405, 'GET numa ação: 405');
  ok((await post('apagar-tudo', {}, { token: tk })).cod === 404, 'ação desconhecida: 404');
  // endereço com % malformado (09/12): antes o decodeURIComponent derrubava o servidor inteiro
  ok((await fetch(base + '/%E0')).status === 400, 'endereço /%E0: 400');
  ok((await fetch(base + '/api/firmware/abc%')).status === 400, 'endereço /api/firmware/abc%: 400');
  ok((await fetch(base + '/api/firmware/token')).ok, 'servidor continua no ar depois dos endereços malformados');
  // lista e plano
  const l = await post('patches', {}, { token: tk }); const p = (l.j.patches || []).find((x) => x.nome === PATCH_NOME);
  ok(l.cod === 200 && p && p.sha8 === SHA8 && /0xC50000/.test(p.relatorio), `lista: ${PATCH_NOME} (${SHA8}) com relatório`);
  const pl = await post('plano', { patch: PATCH_NOME }, { token: tk });
  ok(pl.j.ok && /Modo so mostrar/.test(pl.j.saida) && new RegExp('GRAVAR PATCH ' + SHA8).test(pl.j.saida) && !/Unidade .*SMTLINK|Nao achei/.test(pl.j.saida),
    `plano: só mostra, frase GRAVAR PATCH ${SHA8}, não procura o pedal`);
  ok(/flash 0x50000[\s\S]*flash 0x49000/.test(pl.j.saida), 'plano: código antes do gancho');
  // nomes inválidos
  for (const n of ['..', '..\\backup', '../x', 'C:\\Windows', 'teste contador', '', 'nao-existe']) { const r = await post('plano', { patch: n }, { token: tk }); ok(r.cod === 400 && !r.j.ok && /Nada foi enviado/.test(r.j.saida), 'nome de patch recusado: ' + JSON.stringify(n)); }
  // frases erradas (gravar e voltar)
  for (const [acao, fr] of [['gravar', 'GRAVAR PATCH 00000000'], ['gravar', ''], ['gravar', 'VOLTAR FABRICA ' + SHA8], ['voltar', 'GRAVAR PATCH ' + SHA8], ['voltar', 'VOLTAR FABRICA 00000000']]) {
    const r = await post(acao, { patch: PATCH_NOME, frase: fr }, { token: tk }); ok(!r.j.ok && /Frase não confere\. Nada foi enviado/.test(r.j.saida), `${acao} com frase errada (${JSON.stringify(fr)}): recusado`); }
  // restauração de fábrica: planos e frases erradas (nunca a frase certa)
  const rc = await post('restaurar', { parte: 'codigo' }, { token: tk });
  ok(rc.j.ok && /95 setor\(es\)/.test(rc.j.saida) && /Modo so mostrar/.test(rc.j.saida) && !/Unidade .*SMTLINK|Nao achei/.test(rc.j.saida), 'restaurar código sem frase: só plano');
  const rf = await post('restaurar', { parte: 'codigo', forcar: true }, { token: tk }); ok(rf.j.ok && /Modo ENSAIO/.test(rf.j.saida), 'restaurar código com forcar: plano de ensaio');
  const r0 = await post('restaurar', { parte: 'setor0' }, { token: tk }); ok(r0.j.ok && /1 setor\(es\), flash 0x00000-0x00fff/.test(r0.j.saida), 'restaurar setor 0 sem frase: só plano');
  for (const [parte, fr] of [['codigo', 'GRAVAR SETOR 0 DE FABRICA'], ['setor0', 'RESTAURAR CODIGO DE FABRICA'], ['codigo', 'GRAVAR PATCH ' + SHA8], ['setor0', 'x']]) {
    const r = await post('restaurar', { parte, frase: fr }, { token: tk }); ok(!r.j.ok && /Frase não confere\. Nada foi enviado/.test(r.j.saida), `restaurar ${parte} com frase errada (${JSON.stringify(fr)}): recusado`); }
  for (const parte of ['tudo', '', undefined, '../codigo']) { const r = await post('restaurar', { parte, frase: 'RESTAURAR CODIGO DE FABRICA' }, { token: tk }); ok(!r.j.ok && /Parte inválida/.test(r.j.saida), 'restaurar com parte inválida ' + JSON.stringify(parte) + ': recusado'); }
  console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
})().catch((e) => { console.error(e); process.exit(1); });
