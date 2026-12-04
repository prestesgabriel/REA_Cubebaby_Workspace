// Verificador ÚNICO dos limites de tamanho da documentação (.md). Os números ficam SÓ aqui; AGENTS.md, a regra em
// docs/AGENTS.md, o hook e a memória apontam para este arquivo.
// Uso:
//   node checar-docs.js [--so-projeto]  confere todos os .md do projeto e da memória do Claude (saída 1 se algum passar do limite)
//   node checar-docs.js --arquivo <p>   confere um arquivo
//   node checar-docs.js --hook          modo hook PostToolUse (lê o JSON do stdin; se o .md editado passar do limite,
//                                        escreve o motivo no stderr e sai com 2, para o Claude ver; senão sai com 0)
'use strict';
const fs = require('fs'), path = require('path'), os = require('os');
const RAIZ = path.resolve(__dirname, '..', '..');
const MEMORIA = path.join(os.homedir(), '.claude', 'projects', 'C--Users-prest-OneDrive--rea-de-Trabalho--projetos-cube-baby', 'memory');

// Limites. "Anthropic" = documentação oficial (code.claude.com/docs/en/memory, lida em 2026-11-30); "projeto" = escolha nossa.
const REGRAS = [
  { nome: 'AGENTS.md (manual central; o CLAUDE.md o importa e ele é carregado em toda sessão)', casa: (r) => r === 'AGENTS.md', linhas: 200, caracteres: 20000,
    fonte: 'Anthropic: menos de 200 linhas por CLAUDE.md (o AGENTS.md entra inteiro pelo @AGENTS.md); projeto: no máximo 20.000 caracteres (linhas longas anulam o limite de linhas)' },
  { nome: 'CLAUDE.md (só importa o AGENTS.md)', casa: (r) => r === 'CLAUDE.md', linhas: 30, caracteres: 3000, fonte: 'projeto' },
  { nome: 'CLAUDE.md de pasta (só importa o AGENTS.md ao lado)', casa: (r) => r.endsWith('/CLAUDE.md'), linhas: 10, caracteres: 1000, fonte: 'projeto' },
  { nome: 'regra de pasta (<pasta>/AGENTS.md)', casa: (r) => r.endsWith('/AGENTS.md'), linhas: 40, caracteres: 4000,
    fonte: 'projeto: regras entram no contexto quando a pasta é usada; devem ser lembretes curtos que apontam para docs/' },
  { nome: 'central do registro (docs/FINDINGS.md)', casa: (r) => r === 'docs/FINDINGS.md', linhas: 80, caracteres: 12000,
    fonte: 'projeto: a central só tem regras e índice; descobertas vão para docs/descobertas/' },
  { nome: 'MEMORY.md (índice da memória)', casa: (r) => r === 'memoria/MEMORY.md', linhas: 200, caracteres: 25000,
    fonte: 'Anthropic: só as primeiras 200 linhas ou 25 KB do MEMORY.md são carregadas' },
  { nome: 'arquivo de memória do Claude', casa: (r) => r.startsWith('memoria/'), linhas: 300, caracteres: 40000,
    fonte: 'Anthropic: arquivos lidos sob demanda são cortados em 40.000 caracteres; projeto: 300 linhas' },
  { nome: 'documento de assunto (docs/ e demais .md)', casa: () => true, linhas: 300, caracteres: 40000,
    fonte: 'Anthropic: arquivos lidos sob demanda são cortados em 40.000 caracteres; projeto: acima de 300 linhas, dividir em subassuntos' },
];
// Fora da regra: históricos (cópias integrais antigas, nunca lidas como estado atual) e dados brutos.
const ISENTOS = [/^docs\/historico\//, /^backup\//, /^firmware-original\/fabrica\//, /node_modules\//, /^\.git\//];

function relativo(p) {
  const a = path.resolve(p), m = path.resolve(MEMORIA);
  if (a.toLowerCase().startsWith(m.toLowerCase() + path.sep)) return 'memoria/' + path.relative(m, a).split(path.sep).join('/');
  if (a.toLowerCase().startsWith(RAIZ.toLowerCase() + path.sep)) return path.relative(RAIZ, a).split(path.sep).join('/');
  return null;                                                    // fora do projeto e da memória: não é com a gente
}
function checar(arquivo) {
  const r = relativo(arquivo); if (!r || !r.toLowerCase().endsWith('.md') || ISENTOS.some((x) => x.test(r))) return null;
  if (r.startsWith('memoria/') && r.endsWith('.bak')) return null;
  const texto = fs.readFileSync(arquivo, 'utf8'); const linhas = texto.split(/\r?\n/).length - (texto.endsWith('\n') ? 1 : 0);
  const regra = REGRAS.find((x) => x.casa(r)); const caracteres = texto.length;
  const maiorLinha = Math.max(0, ...texto.split(/\r?\n/).map((l) => l.length));
  const problemas = [];
  if (linhas > regra.linhas) problemas.push(`${linhas} linhas (limite ${regra.linhas})`);
  if (caracteres > regra.caracteres) problemas.push(`${caracteres} caracteres (limite ${regra.caracteres})`);
  return { r, regra, linhas, caracteres, maiorLinha, problemas };
}
function todos() {
  const lista = [];
  (function andar(d) { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); const r = relativo(p);
    if (e.isDirectory()) { if (!ISENTOS.some((x) => x.test(r + '/'))) andar(p); } else if (e.name.toLowerCase().endsWith('.md')) lista.push(p); } })(RAIZ);
  if (!process.argv.includes('--so-projeto') && fs.existsSync(MEMORIA)) for (const f of fs.readdirSync(MEMORIA)) if (f.toLowerCase().endsWith('.md')) lista.push(path.join(MEMORIA, f));
  return lista;
}
const msg = (c) => `${c.r}: ${c.problemas.join('; ')}. Regra: ${c.regra.nome} (${c.regra.fonte}). Dividir o conteúdo por assunto em docs/ da área (ou docs/descobertas/) e deixar aqui só o essencial e o apontador.`;

const args = process.argv.slice(2);
if (args[0] === '--hook') {
  let entrada = ''; process.stdin.on('data', (d) => entrada += d);
  process.stdin.on('end', () => {
    try { const j = JSON.parse(entrada); const f = j && j.tool_input && j.tool_input.file_path; if (!f || !fs.existsSync(f)) process.exit(0);
      const c = checar(f); if (c && c.problemas.length) { process.stderr.write('LIMITE DE DOCUMENTAÇÃO: ' + msg(c) + '\n'); process.exit(2); } }
    catch { /* o hook nunca deve quebrar a edição */ }
    process.exit(0);
  });
} else {
  const arquivos = args[0] === '--arquivo' ? [args[1]] : todos();
  let falhas = 0; const linhas = [];
  for (const f of arquivos) { const c = checar(f); if (!c) continue;
    const ok = !c.problemas.length; if (!ok) falhas++;
    linhas.push(`${ok ? 'OK    ' : 'FALHOU'} ${String(c.linhas).padStart(4)} lin ${String(c.caracteres).padStart(6)} car  ${c.r}${ok ? '' : '  <- ' + c.problemas.join('; ')}`); }
  console.log(linhas.join('\n'));
  if (falhas) console.log('\n' + arquivos.map(checar).filter((c) => c && c.problemas.length).map(msg).join('\n'));
  console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK');
  process.exit(falhas ? 1 : 0);
}
