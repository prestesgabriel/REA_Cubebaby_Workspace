// Arquitetura modular do firmware-novo (04/12), offline e sem compilador ARM: confere as regras de dependência
//   versoes/<v>/ = só receita (projeto.json, construir.js, quente_bin.h gerado, obj/); fontes vêm de dsp/ e sistema/;
//   nada de produção (dsp/, sistema/, versoes/) inclui ou compila arquivo de prototipos/ nem de outra versão;
//   todos os #include resolvem (gcc -E do host com o -I de cada versão); protótipos ainda pré-processam (regressão).
// Uso: node teste-arquitetura.js
'use strict';
const fs = require('fs'), path = require('path'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const FN = CAM.FIRMWARE_NOVO, VERSOES = CAM.VERSOES, PROT = CAM.PROTOTIPOS;
let falhas = 0; const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const rel = (p) => path.relative(FN, p).split(path.sep).join('/');
const dentro = (p, d) => { const r = path.relative(d, p); return r && !r.startsWith('..') && !path.isAbsolute(r); };
const listar = (d, filtro) => fs.readdirSync(d, { withFileTypes: true }).flatMap((e) => {
  const p = path.join(d, e.name); if (e.isDirectory()) return e.name === 'obj' ? [] : listar(p, filtro); return filtro(p) ? [p] : [];
});
const ehC = (p) => /\.[ch]$/.test(p);

// 1. pastas da arquitetura (caminhos.js)
for (const k of ['DSP', 'DSP_AMP', 'DSP_SAIDA', 'SISTEMA', 'SISTEMA_BASE', 'VERSOES', 'PROTOTIPOS', 'TESTES_FN']) conf(fs.existsSync(CAM[k]), 'caminhos.js: ' + k + ' existe (' + rel(CAM[k]) + ')');
conf(!fs.existsSync(path.join(FN, 'motor')), 'firmware-novo/motor/ não existe mais (virou dsp/amp/)');
// firmware-original segue a mesma organização por setor (04/12)
const faltam = Object.entries(CAM).filter(([, v]) => typeof v === 'string' && !fs.existsSync(v)).map(([k]) => k);
conf(faltam.length === 0, 'todas as ' + Object.keys(CAM).length + ' pastas/arquivos do caminhos.js existem' + (faltam.length ? ' (faltam: ' + faltam.join(', ') + ')' : ''));
conf(!fs.existsSync(path.join(CAM.ORIGINAL, 'analise')) && !fs.existsSync(path.join(CAM.ORIGINAL, 'relatorios')),
  'firmware-original/analise/ e relatorios/ não existem mais (viraram dsp/, sistema/ e decompilacao/)');
conf(fs.existsSync(path.join(CAM.DECOMPILACAO, 'decompilado-v6-nomeado-20261128.c')) && fs.existsSync(path.join(CAM.ORIGINAL_DSP_AMP, 'AmpRender.java')) &&
  fs.existsSync(path.join(CAM.ORIGINAL_BASE, 'pilha-estatica.js')) && fs.existsSync(path.join(CAM.ORIGINAL_COMUNICACAO, 'UpTool.java')) && fs.existsSync(path.join(CAM.RELATORIOS, 'amps-dados.json')),
  'firmware-original: decompilado v6, AmpRender, pilha-estatica, UpTool e amps-dados.json nos setores');

// 2. versoes/ só com receitas
const versoes = fs.readdirSync(VERSOES, { withFileTypes: true }).filter((e) => e.isDirectory()).map((e) => e.name).sort();
conf(versoes.join(',') === 'cubebaby_plus_101,cubebaby_plus_102,cubebaby_plus_103,cubebaby_plus_104,cubebaby_plus_105', 'versões: ' + versoes.join(', '));
const cVersoes = listar(VERSOES, (p) => /\.c$/.test(p));
conf(cVersoes.length === 0, 'nenhum .c em versoes/ (fora obj/)' + (cVersoes.length ? ': ' + cVersoes.map(rel).join(', ') : ''));
const hVersoes = listar(VERSOES, (p) => /\.h$/.test(p)).filter((p) => path.basename(p) !== 'quente_bin.h');
conf(hVersoes.length === 0, 'único .h em versoes/ = quente_bin.h gerado' + (hVersoes.length ? ': ' + hVersoes.map(rel).join(', ') : ''));

const gccOk = spawnSync('gcc', ['--version'], { encoding: 'utf8' }).status === 0;
const preproc = (fonte, extra) => spawnSync('gcc', ['-E', '-P', '-DRAM_INICIO=0x8358A8u', '-DRAM_TAMANHO=1880u', ...extra, fonte, '-o', process.platform === 'win32' ? 'NUL' : '/dev/null'], { encoding: 'utf8' });
for (const v of versoes) {
  const dv = path.join(VERSOES, v), proj = JSON.parse(fs.readFileSync(path.join(dv, 'projeto.json'), 'utf8'));
  const fontes = proj.fontes.map((f) => path.resolve(dv, f));
  const fora = fontes.filter((f) => !(dentro(f, CAM.DSP) || dentro(f, CAM.SISTEMA)));
  conf(fora.length === 0 && fontes.every((f) => fs.existsSync(f)), v + ': ' + fontes.length + ' fontes, todas em dsp/ ou sistema/ e existentes' + (fora.length ? ' (fora: ' + fora.map(rel).join(', ') + ')' : ''));
  conf(JSON.stringify(proj.incluir) === '["."]' && fs.existsSync(path.join(dv, 'quente_bin.h')), v + ': "incluir": ["."] e quente_bin.h da própria versão');
  conf(fs.existsSync(path.join(dv, 'construir.js')), v + ': construir.js presente');
  if (gccOk) {
    const ruins = fontes.map((f) => [f, preproc(f, ['-I' + dv])]).filter(([, r]) => r.status !== 0);
    conf(ruins.length === 0, v + ': todos os #include resolvem (gcc -E -I versoes/' + v + ')' + (ruins.length ? ': ' + ruins.map(([f, r]) => rel(f) + ' ' + (r.stderr || '').split('\n')[0]).join(' | ') : ''));
  }
}

// 3. includes de dsp/ e sistema/: nunca prototipos/ nem versoes/; quente_bin.h só por "incluir"
const prod = [...listar(CAM.DSP, ehC), ...listar(CAM.SISTEMA, ehC)].filter((p) => !/[\\/]pc[\\/]/.test(p));
const proibidos = [];
for (const f of prod) {
  for (const m of fs.readFileSync(f, 'utf8').matchAll(/^\s*#\s*include\s+"([^"]+)"/gm)) {
    const alvo = path.resolve(path.dirname(f), m[1]);
    if (dentro(alvo, PROT) || dentro(alvo, VERSOES) || /prototipos|versoes/.test(m[1])) proibidos.push(rel(f) + ' -> ' + m[1]);
    else if (m[1] !== 'quente_bin.h' && !fs.existsSync(alvo)) proibidos.push(rel(f) + ' -> ' + m[1] + ' (não existe)');
  }
}
conf(prod.length > 0 && proibidos.length === 0, prod.length + ' .c/.h de dsp/ e sistema/ sem include de prototipos/ ou versoes/' + (proibidos.length ? ': ' + proibidos.join(', ') : ''));
conf(!fs.existsSync(path.join(CAM.DSP_AMP, 'quente_bin.h')) && !fs.existsSync(path.join(CAM.SISTEMA_BASE, 'quente_bin.h')), 'nenhum quente_bin.h em dsp/ ou sistema/ (cada versão gera o seu)');

// 4. cubebaby_plus_103 usa a mesma parte quente do cubebaby_plus_102 (MARCA T102): mesmas palavras nos dois quente_bin.h
const palavras = (v) => (fs.readFileSync(path.join(VERSOES, v, 'quente_bin.h'), 'utf8').match(/QUENTE_BIN\[\d+\]\s*=\s*\{([\s\S]*?)\};/) || [, ''])[1].replace(/\s+/g, '');
conf(palavras('cubebaby_plus_102').length > 0 && palavras('cubebaby_plus_102') === palavras('cubebaby_plus_103'), 'cubebaby_plus_103/quente_bin.h = cubebaby_plus_102/quente_bin.h (mesmo QUENTE_BIN)');
conf(palavras('cubebaby_plus_103') === palavras('cubebaby_plus_104'), 'cubebaby_plus_104/quente_bin.h = cubebaby_plus_103/quente_bin.h (mesmo QUENTE_BIN)');
conf(palavras('cubebaby_plus_104') === palavras('cubebaby_plus_105'), 'cubebaby_plus_105/quente_bin.h = cubebaby_plus_104/quente_bin.h (mesmo QUENTE_BIN)');
conf(palavras('cubebaby_plus_101') !== palavras('cubebaby_plus_102'), 'cubebaby_plus_101/quente_bin.h difere (MARCA T101)');

// 5. protótipos (regressão) ainda resolvem os includes, agora apontando para dsp/amp/
if (gccOk) {
  for (const f of ['gancho_motor.c', 'leve/twin_leve.c', 'fusivel/twin_ram.c']) {
    const r = preproc(path.join(PROT, f), []);
    conf(r.status === 0, 'protótipo ' + f + ' ainda pré-processa' + (r.status ? ': ' + (r.stderr || '').split('\n')[0] : ''));
  }
  for (const j of ['projeto.json', 'projeto-ram.json', 'leve/projeto.json']) {
    const pj = path.join(PROT, j), d = path.dirname(pj), fontes = JSON.parse(fs.readFileSync(pj, 'utf8')).fontes.map((f) => path.resolve(d, f));
    conf(fontes.every((f) => fs.existsSync(f) && preproc(f, []).status === 0), 'protótipo ' + j + ': fontes existem e pré-processam');
  }
} else console.log('AVISO: gcc do host indisponível; conferência dos #include por gcc -E pulada');

console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
process.exit(falhas ? 1 : 0);
