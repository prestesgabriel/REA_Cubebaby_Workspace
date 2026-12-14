// Arquitetura modular do firmware-novo (Cube Baby Plus 2.0), offline e sem compilador ARM: confere as regras de dependência
//   versoes/<v>/ = só receita (projeto.json, construir.js, ram_trampoline_bin.h e ram_dsp_bin.h gerados, obj/); fontes vêm de dsp/ e sistema/;
//   nada de produção (dsp/, sistema/) inclui ou compila arquivo de versoes/;
//   todos os #include resolvem (gcc -E do host com o -I de cada versão).
// Uso: node teste-arquitetura.js
'use strict';
const fs = require('fs'), path = require('path'), { spawnSync } = require('child_process');
const CAM = require('../../ferramentas/caminhos.js');
const FN = CAM.FIRMWARE_NOVO, VERSOES = CAM.VERSOES;
let falhas = 0; const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const rel = (p) => path.relative(FN, p).split(path.sep).join('/');
const dentro = (p, d) => { const r = path.relative(d, p); return r && !r.startsWith('..') && !path.isAbsolute(r); };
const listar = (d, filtro) => fs.readdirSync(d, { withFileTypes: true }).flatMap((e) => {
  const p = path.join(d, e.name); if (e.isDirectory()) return e.name === 'obj' ? [] : listar(p, filtro); return filtro(p) ? [p] : [];
});
const ehC = (p) => /\.[ch]$/.test(p);

// 1. pastas da arquitetura (caminhos.js)
for (const k of ['DSP', 'DSP_COMUM', 'DSP_AMP', 'DSP_IR', 'DSP_MOD', 'DSP_DELAY', 'DSP_REVERB', 'DSP_SAIDA', 'SISTEMA', 'SISTEMA_BASE', 'VERSOES', 'TESTES_FN']) {
  conf(fs.existsSync(CAM[k]), 'caminhos.js: ' + k + ' existe (' + rel(CAM[k]) + ')');
}
conf(!fs.existsSync(path.join(FN, 'motor')), 'firmware-novo/motor/ não existe mais (virou dsp/amp/)');
const faltam = Object.entries(CAM).filter(([, v]) => typeof v === 'string' && !fs.existsSync(v)).map(([k]) => k);
conf(faltam.length === 0, 'todas as ' + Object.keys(CAM).length + ' pastas/arquivos do caminhos.js existem' + (faltam.length ? ' (faltam: ' + faltam.join(', ') + ')' : ''));
conf(!fs.existsSync(path.join(CAM.RAIZ, 'firmware-original')), 'firmware-original/ não existe mais neste repositório (foi para o REA_Cubebaby_Original)');
conf(fs.existsSync(path.join(CAM.REF_DSP_AMP, 'AmpRender.java')) && fs.existsSync(path.join(CAM.REF_BASE, 'pilha-estatica.js')) &&
  fs.existsSync(path.join(CAM.RELATORIOS, 'amps-dados.json')) && fs.existsSync(CAM.UP_A),
  'referencia/: AmpRender, pilha-estatica, amps-dados.json e o .up A');

// 2. versoes/ só com receitas
const versoes = fs.readdirSync(VERSOES, { withFileTypes: true }).filter((e) => e.isDirectory()).map((e) => e.name).sort();
conf(versoes.join(',') === 'cubebaby_plus_200', 'versões: ' + versoes.join(', '));
const cVersoes = listar(VERSOES, (p) => /\.c$/.test(p));
conf(cVersoes.length === 0, 'nenhum .c em versoes/ (fora obj/)' + (cVersoes.length ? ': ' + cVersoes.map(rel).join(', ') : ''));
const GERADOS = ['ram_trampoline_bin.h', 'ram_dsp_bin.h']; // cabeçalhos que o construir.js gera (ram_dsp_bin.h desde 10/12, fora do git)
const hVersoes = listar(VERSOES, (p) => /\.h$/.test(p)).filter((p) => !GERADOS.includes(path.basename(p)));
conf(hVersoes.length === 0, 'únicos .h em versoes/ = ram_trampoline_bin.h e ram_dsp_bin.h gerados' + (hVersoes.length ? ': ' + hVersoes.map(rel).join(', ') : ''));

const gccOk = spawnSync('gcc', ['--version'], { encoding: 'utf8' }).status === 0;
const preproc = (fonte, extra) => spawnSync('gcc', ['-E', '-P', '-DRAM_INICIO=0x8358A4u', '-DRAM_TAMANHO=1884u', ...extra, fonte, '-o', process.platform === 'win32' ? 'NUL' : '/dev/null'], { encoding: 'utf8' });
for (const v of versoes) {
  const dv = path.join(VERSOES, v), proj = JSON.parse(fs.readFileSync(path.join(dv, 'projeto.json'), 'utf8'));
  const fontes = proj.fontes.map((f) => path.resolve(dv, f));
  const fora = fontes.filter((f) => !(dentro(f, CAM.DSP) || dentro(f, CAM.SISTEMA)));
  conf(fora.length === 0 && fontes.every((f) => fs.existsSync(f)), v + ': ' + fontes.length + ' fontes, todas em dsp/ ou sistema/ e existentes' + (fora.length ? ' (fora: ' + fora.map(rel).join(', ') + ')' : ''));
  conf(JSON.stringify(proj.incluir) === '["."]' && fs.existsSync(path.join(dv, 'ram_trampoline_bin.h')), v + ': "incluir": ["."] e ram_trampoline_bin.h gerado');
  conf(fs.existsSync(path.join(dv, 'construir.js')), v + ': construir.js presente');
  if (gccOk) {
    /* ram_dsp_bin.h só existe depois do construir.js (fora do git): sem ele, um substituto vazio numa pasta temporária */
    const extra = ['-I' + dv];
    let stub = null;
    if (!fs.existsSync(path.join(dv, 'ram_dsp_bin.h'))) {
      stub = fs.mkdtempSync(path.join(require('os').tmpdir(), 'arq_'));
      fs.writeFileSync(path.join(stub, 'ram_dsp_bin.h'), '#define RAM_DSP_ENTRADA_OFF 0u\nstatic const unsigned char RAM_DSP_BIN[4] = {0};\n');
      extra.push('-I' + stub);
    }
    const ruins = fontes.map((f) => [f, preproc(f, extra)]).filter(([, r]) => r.status !== 0);
    if (stub) fs.rmSync(stub, { recursive: true, force: true });
    conf(ruins.length === 0, v + ': todos os #include resolvem (gcc -E -I versoes/' + v + ')' + (ruins.length ? ': ' + ruins.map(([f, r]) => rel(f) + ' ' + (r.stderr || '').split('\n')[0]).join(' | ') : ''));
  }
}

// 3. includes de dsp/ e sistema/: nunca versoes/; ram_trampoline_bin.h e ram_dsp_bin.h só por "incluir"
const prod = [...listar(CAM.DSP, ehC), ...listar(CAM.SISTEMA, ehC)].filter((p) => !/[\\/]pc[\\/]/.test(p));
const proibidos = [];
for (const f of prod) {
  for (const m of fs.readFileSync(f, 'utf8').matchAll(/^\s*#\s*include\s+"([^"]+)"/gm)) {
    const alvo = path.resolve(path.dirname(f), m[1]);
    if (dentro(alvo, VERSOES) || /versoes|prototipos/.test(m[1])) proibidos.push(rel(f) + ' -> ' + m[1]);
    else if (GERADOS.includes(m[1])) {
      const esperado = { 'ram_dsp_bin.h': 'ram_dsp_ponte.c', 'ram_trampoline_bin.h': 'presets_ext.c' }[m[1]];
      if (path.basename(f) !== esperado) proibidos.push(rel(f) + ' -> ' + m[1] + ' (gerado, só permitido em ' + esperado + ')');
    } else if (!fs.existsSync(alvo)) proibidos.push(rel(f) + ' -> ' + m[1] + ' (não existe)');
  }
}
conf(prod.length > 0 && proibidos.length === 0, prod.length + ' .c/.h de dsp/ e sistema/ sem include de versoes/' + (proibidos.length ? ': ' + proibidos.join(', ') : ''));

const geradosEmProd = [];
for (const f of prod) if (GERADOS.includes(path.basename(f))) geradosEmProd.push(rel(f));
conf(geradosEmProd.length === 0, 'nenhum ' + GERADOS.join(' / ') + ' em dsp/ ou sistema/ (cada versão gera o seu)' + (geradosEmProd.length ? ': ' + geradosEmProd.join(', ') : ''));

// 4. 13/12 (548CA9EF, Amp mudo): todo pedido CB2_RAMDSP_OP_* que a ponte da flash envia ao blob tem de ser tratado
//    em cb2_ramdsp_entrada (ram_dsp.c). Senão o blob volta sem fazer nada e o efeito fica mudo sem nenhum erro.
{
  const ponte = fs.readFileSync(path.join(CAM.SISTEMA_BASE, 'ram_dsp_ponte.c'), 'utf8');
  const blob = fs.readFileSync(path.join(CAM.SISTEMA_BASE, 'ram_dsp.c'), 'utf8');
  const enviados = [...new Set([...ponte.matchAll(/CB2_RAMDSP_OP_\w+/g)].map((m) => m[0]))];
  const tratados = new Set([...blob.matchAll(/op\s*==\s*(CB2_RAMDSP_OP_\w+)/g)].map((m) => m[1]));
  const faltam = enviados.filter((o) => !tratados.has(o));
  conf(enviados.length > 0 && faltam.length === 0, enviados.length + ' pedido(s) da ponte tratados no blob (' + enviados.join(', ') + ')' + (faltam.length ? ': FALTAM ' + faltam.join(', ') : ''));
}

console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK');
process.exit(falhas ? 1 : 0);
