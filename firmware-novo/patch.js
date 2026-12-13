// Ferramenta de patch do firmware novo (offline; NÃO fala com o pedal).
// Uso: node patch.js <projeto.json> <pasta de saída> [caminho do .up A]
//
// projeto.json: { "nome": "...", "fontes": ["a.c", ...], "base": "0xC50000",
//                 "ganchos": { "no17": "simbolo", "no13": "simbolo" } }   (ganchos opcionais)
// Caminhos de "fontes" e "incluir" são relativos ao projeto.json. "incluir" (opcional): pastas passadas ao gcc com -I, para os
// .c de dsp/ e sistema/ acharem um cabeçalho gerado pela versão (ex.: ram_trampoline_bin.h em versoes/cubebaby_plus_200/). Não muda o código gerado.
//
// O que faz:
//  1. confere o .up A de fábrica (SHA256) e o próprio projeto;
//  2. compila as fontes (arm-none-eabi-gcc) e liga o código num endereço fixo da área vazia da flash;
//  3. recusa variáveis em RAM (.data/.bss): o código roda da flash e nada inicializa RAM;
//  4. insere o binário no .up (a área de destino precisa estar toda zerada no original);
//  5. troca os literais dos ganchos (só se o valor antigo for o esperado) pelo endereço do símbolo | 1 (Thumb);
//  6. recalcula o CRC-16/CCITT-FALSE do cabeçalho CONFIG (campo 0x14);
//  7. confere que só mudaram bytes permitidos e que cabeçalho HLKJ, boot, seção 0x806000 e seção cifrada ficaram iguais;
//  8. grava em arquivos NOVOS: firmware.up, um .bin por setor de flash mudado (4096 B) e relatorio.txt.
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { execFileSync } = require('child_process');

const externas = require('../ferramentas/externas.js'); // compilador ARM validado (PC de Gabriel ou CUBE_ARM_BIN)
const UP_PADRAO = require('../ferramentas/caminhos.js').UPS; // referencia/fabrica/10. Firmwares 7.6.22 (A, B and C)
const SHA_A = 'd99a9bc4ba063611';               // início do SHA256 do cubebaby_A_20220706.up
const CPU_DESL = 0xBFFF00;                      // endereço de CPU = deslocamento no arquivo + 0xBFFF00
const AREA_LIVRE = [0xC50000, 0xC60000];        // flash 0x50000-0x5FFFF: zerada no .up (dentro do vazio 0xC4EEBC-0xC5FFFF)
const GANCHOS = {                               // literais lidos por FUN_00c49934 e FUN_00c4623e (VERIFICADO)
  no13:  { arquivo: 0x49A5C, original: 0x00809E71 },
  no17:  { arquivo: 0x49A60, original: 0x00809E81 },
  saida: { arquivo: 0x46480, original: 0x00809CE1 },
};
const INTOCAVEIS = [                            // trechos conferidos pelo boot ou cifrados: não podem mudar
  ['cabeçalho HLKJ', 0x100, 0x160], ['seção de boot (RAM3)', 0x410, 0x2100], ['tabela TB20', 0x2200, 0x2230],
  ['seção 0x806000', 0x4200, 0x5200], ['seção cifrada', 0x5200, 0x9200],
];
const OPCOES_GCC = ['-mcpu=cortex-m4', '-mthumb', '-mfloat-abi=soft', '-Os', '-ffreestanding', '-nostdlib', '-fno-builtin',
  '-fno-common', '-Wall', '-Wextra', '-Werror'];
// "fpu": true no projeto: FPU de precisão simples por hardware (o firmware já usa VFP e o FreeRTOS da ROM salva s16-s31;
// VERIFICADO 30/11). Proíbe double (-Wdouble-promotion + -Werror), raiz por instrução (vsqrt) e laços virando memset/memcpy.
// -ffp-contract=off: sem fusão a*b+c (vfma), para o pedal fazer as mesmas contas do PC e da cópia em JS (conferível).
const OPCOES_FPU = ['-mfloat-abi=hard', '-mfpu=fpv4-sp-d16', '-fno-math-errno', '-fno-tree-loop-distribute-patterns', '-ffp-contract=off', '-Wdouble-promotion'];
// "ram": { "inicio": "0x...", "tamanho": n } no projeto: estado do código numa sobra de RAM comprovada (zerada no .up e na RAM, sem
// referências; cpu-e-ram.md). O código usa RAM_INICIO/RAM_TAMANHO (passados ao gcc) e se inicializa sozinho; .data/.bss seguem proibidos.
// 30/11: 0x805DA8-0x806000 SAIU da lista: escrever ali em funcionamento reseta o pedal (diagnóstico no pedal; fica logo abaixo da
// pilha inicial 0x806000). Entrou 0x8358A4-0x836000 (escrita testada no pedal pela sonda e pelo Twin na RAM, 30/11).
const RAM_LIVRE = [[0x80BC7C, 0x80C000], [0x8358A4, 0x836000]];
// 13/12: sem 0x832BE0-0x832E47 (nós 0x17/0x13 de fábrica, chamados no boot e no afinador; o F10 98E0F0C4 travou no boot)
// e sem 0x833B74-0x833BF3 (FIR chamado pelo afinador de fábrica 0x833DC4, nó 13 no modo 4).
const RAM2_LIVRE = [[0x832484, 0x83276C], [0x8331D4, 0x833B74]];
const RAM2_CPU_BASE = 0x830400;
const RAM2_ARQ_BASE = 0xA200;

function falhar(msg) { throw new Error(msg + ' Nada foi gerado.'); }
function hex(v, n = 0) { return '0x' + (v >>> 0).toString(16).toUpperCase().padStart(n, '0'); }
function sha(b) { return crypto.createHash('sha256').update(b).digest('hex'); }
function crc16(b) { let c = 0xFFFF; for (const x of b) { c ^= x << 8; for (let i = 0; i < 8; i++) c = (c & 0x8000) ? ((c << 1) ^ 0x1021) & 0xFFFF : (c << 1) & 0xFFFF; } return c; }
function ferramenta(nome, args) {
  const exe = externas.arm(nome); if (!exe) falhar(externas.ARM_FALTA + '.');
  try { return execFileSync(exe, args, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] }); }
  catch (e) { falhar('o ' + nome + ' falhou: ' + String(e.stderr || e.message).trim().split(/\r?\n/).slice(0, 4).join(' | ')); }
}
function acharUp(dir) { for (const e of fs.readdirSync(dir, { withFileTypes: true })) { const p = path.join(dir, e.name); if (e.isDirectory()) { const r = acharUp(p); if (r) return r; } else if (e.name === 'cubebaby_A_20220706.up') return p; } return null; }

function gerar(projetoPath, saida, upPath, opc = {}) {
  const ram2Lista = opc.ram2 || [];
  const proj = JSON.parse(fs.readFileSync(projetoPath, 'utf8')); const dirProj = path.dirname(path.resolve(projetoPath));
  if (fs.existsSync(saida)) falhar('A pasta de saída já existe (' + saida + '); escolha outra.');
  // 1. .up de fábrica
  upPath = upPath || acharUp(UP_PADRAO); if (!upPath || !fs.existsSync(upPath)) falhar('.up A não encontrado.');
  const orig = fs.readFileSync(upPath); const shaOrig = sha(orig);
  if (!shaOrig.startsWith(SHA_A)) falhar('O .up não é o cubebaby_A_20220706 (SHA256 ' + shaOrig + ').');
  if (crc16(orig.subarray(0x100)) !== orig.readUInt16LE(0x14)) falhar('CRC do .up original não confere.');
  // projeto
  const base = parseInt(proj.base, 16);
  if (!(base >= AREA_LIVRE[0] && base < AREA_LIVRE[1] && base % 4 === 0)) falhar('base ' + proj.base + ' fora da área livre ' + hex(AREA_LIVRE[0]) + '-' + hex(AREA_LIVRE[1] - 1) + ' ou desalinhada.');
  if (!Array.isArray(proj.fontes) || !proj.fontes.length) falhar('projeto sem fontes.');
  const ganchos = proj.ganchos || {}; for (const k of Object.keys(ganchos)) if (!GANCHOS[k]) falhar('gancho desconhecido: ' + k + ' (permitidos: ' + Object.keys(GANCHOS).join(', ') + ').');
  let incluir = [];
  if (proj.incluir !== undefined) {
    if (!Array.isArray(proj.incluir) || proj.incluir.some((d) => typeof d !== 'string')) falhar('"incluir" deve ser uma lista de pastas.');
    incluir = proj.incluir.map((d) => path.resolve(dirProj, d));
    for (const d of incluir) if (!fs.existsSync(d) || !fs.statSync(d).isDirectory()) falhar('pasta de "incluir" não existe: ' + d + '.');
  }
  // opções: FPU e RAM do projeto
  let opcoes = [...OPCOES_GCC];
  if (proj.fpu === true) opcoes = [...opcoes.filter((o) => o !== '-mfloat-abi=soft'), ...OPCOES_FPU];
  else if (proj.fpu !== undefined) falhar('"fpu" deve ser true ou ausente.');
  let ram = null;
  if (proj.ram !== undefined) {
    const ini = parseInt(proj.ram.inicio, 16), tam = proj.ram.tamanho;
    if (!(Number.isInteger(ini) && Number.isInteger(tam) && tam > 0 && ini % 4 === 0)) falhar('"ram" inválida (inicio em hex alinhado a 4, tamanho inteiro).');
    if (!RAM_LIVRE.some(([a, b]) => ini >= a && ini + tam <= b)) falhar('RAM ' + hex(ini) + '+' + tam + ' fora das sobras comprovadas (' + RAM_LIVRE.map(([a, b]) => hex(a) + '-' + hex(b - 1)).join(', ') + ').');
    ram = { ini, tam }; opcoes.push('-DRAM_INICIO=' + hex(ini) + 'u', '-DRAM_TAMANHO=' + tam + 'u');
  }
  // "defines" (opcional): só NOME ou NOME=número, para versões de diagnóstico (ex.: CB2_DIAG=1)
  if (proj.defines !== undefined) {
    if (!Array.isArray(proj.defines) || proj.defines.some((d) => typeof d !== 'string' || !/^[A-Z][A-Z0-9_]*(=[0-9]+)?$/.test(d))) falhar('"defines" deve ser uma lista de NOME ou NOME=número.');
    for (const d of proj.defines) opcoes.push('-D' + d);
  }
  // 2. compilar e ligar (numa pasta temporária dentro da saída)
  const obj = path.join(saida, 'obj'); fs.mkdirSync(obj, { recursive: true });
  const objs = proj.fontes.map((f, i) => { const o = path.join(obj, i + '_' + path.basename(f).replace(/\.c$/, '.o')); ferramenta('gcc', [...opcoes, ...incluir.map((d) => '-I' + d), '-c', path.join(dirProj, f), '-o', o]); return o; });
  const elf = path.join(obj, 'firmware.elf');
  ferramenta('ld', ['-Ttext=' + hex(base), '--no-undefined', '-e', '0', '-o', elf, ...objs]);
  // 3. só código e constantes (nada em RAM)
  const secoes = ferramenta('size', ['-A', '-x', elf]).split(/\r?\n/).map((l) => l.trim().split(/\s+/)).filter((c) => c.length >= 3 && c[0].startsWith('.'));
  for (const [nome, tam, end] of secoes) {
    const t = parseInt(tam, 16), a = parseInt(end, 16);
    if (/^\.(data|bss)/.test(nome) && t > 0) falhar('o código usa RAM (' + nome + ', ' + t + ' B): proibido nesta ferramenta.');
    if (t > 0 && a && !(a >= base && a + t <= AREA_LIVRE[1])) falhar('seção ' + nome + ' fora da área livre (' + hex(a) + ').');
  }
  const binPath = path.join(obj, 'firmware.bin'); ferramenta('objcopy', ['-O', 'binary', '-j', '.text', '-j', '.rodata', elf, binPath]);
  const codigo = fs.readFileSync(binPath); if (!codigo.length) falhar('binário vazio.');
  if (base + codigo.length > AREA_LIVRE[1]) falhar('o código (' + codigo.length + ' B) não cabe na área livre.');
  const simbolos = {}; for (const l of ferramenta('nm', [elf]).split(/\r?\n/)) { const m = l.match(/^([0-9a-f]{8}) [Tt] (\S+)$/); if (m && !m[2].startsWith('_')) { const a = parseInt(m[1], 16); if (a >= base && a < base + codigo.length) simbolos[m[2]] = a; } }
  // 4. inserir
  const novo = Buffer.from(orig); const desl = base - CPU_DESL;
  for (let i = 0; i < codigo.length; i++) if (orig[desl + i] !== 0) falhar('a área de destino não está zerada no .up original (' + hex(desl + i) + ').');
  codigo.copy(novo, desl);
  const ram2Perm = [];
  for (const r2 of ram2Lista) {
    const b2 = fs.readFileSync(r2.bin);
    if (!b2.length) falhar('binário RAM2 vazio: ' + r2.bin);
    if (!RAM2_LIVRE.some(([a, b]) => r2.cpu >= a && r2.cpu + b2.length <= b)) falhar('RAM2 ' + hex(r2.cpu) + '+' + b2.length + ' fora das faixas livres.');
    const a2 = RAM2_ARQ_BASE + (r2.cpu - RAM2_CPU_BASE);
    b2.copy(novo, a2);
    ram2Perm.push([a2, a2 + b2.length]);
  }
  // 5. ganchos
  const trocas = [];
  for (const [k, sim] of Object.entries(ganchos)) {
    const g = GANCHOS[k]; if (!(sim in simbolos)) falhar('símbolo do gancho ' + k + ' não existe: ' + sim + '.');
    const ant = orig.readUInt32LE(g.arquivo); if (ant !== g.original) falhar('literal do gancho ' + k + ' é ' + hex(ant) + ', esperado ' + hex(g.original) + '.');
    const val = (simbolos[sim] | 1) >>> 0; if (!(val >= base && val < base + codigo.length)) falhar('símbolo ' + sim + ' fora do código inserido.');
    novo.writeUInt32LE(val, g.arquivo); trocas.push(`${k}: arquivo ${hex(g.arquivo)} (CPU ${hex(g.arquivo + CPU_DESL)}) ${hex(ant, 8)} -> ${hex(val, 8)} (${sim})`);
  }
  // 6. CRC do CONFIG
  const crcAnt = orig.readUInt32LE(0x14), crcNovo = crc16(novo.subarray(0x100)); novo.writeUInt32LE(crcNovo, 0x14);
  // 7. conferências
  const permitidos = [[0x14, 0x18], [desl, desl + codigo.length], ...ram2Perm, ...Object.keys(ganchos).map((k) => [GANCHOS[k].arquivo, GANCHOS[k].arquivo + 4])];
  const mudados = []; for (let i = 0; i < orig.length; i++) if (orig[i] !== novo[i]) mudados.push(i);
  for (const i of mudados) if (!permitidos.some(([a, b]) => i >= a && i < b)) falhar('byte mudado fora do permitido: ' + hex(i) + '.');
  for (const [nome, a, b] of INTOCAVEIS) if (!orig.subarray(a, b).equals(novo.subarray(a, b))) falhar(nome + ' mudou.');
  if (crc16(novo.subarray(0x100)) !== novo.readUInt16LE(0x14)) falhar('CRC do novo .up não confere.');
  if (novo.length !== orig.length) falhar('tamanho mudou.');
  // setores de flash mudados (flash = arquivo − 0x100); o campo 0x14 fica no cabeçalho CONFIG, fora da flash
  const setores = [...new Set(mudados.filter((i) => i >= 0x100).map((i) => (i - 0x100) & ~0xFFF))].sort((a, b) => a - b);
  // 8. saída
  fs.writeFileSync(path.join(saida, 'firmware.up'), novo);
  const sd = path.join(saida, 'setores'); fs.mkdirSync(sd);
  const linhasSet = setores.map((s) => { const b = novo.subarray(s + 0x100, s + 0x1100); const f = 'setor_' + hex(s, 5).slice(2).toLowerCase() + '.bin';
    fs.writeFileSync(path.join(sd, f), b); return `  flash ${hex(s, 5)}: ${f}  CRC-16 ${hex(crc16(b), 4)}  SHA256 ${sha(b).slice(0, 16)}`; });
  const rel = [
    'Patch: ' + (proj.nome || path.basename(projetoPath)), 'Gerado em: ' + new Date().toISOString(),
    '.up de origem: ' + upPath, '  SHA256 ' + shaOrig, '.up gerado: firmware.up', '  SHA256 ' + sha(novo),
    'Código: ' + codigo.length + ' B em ' + hex(base) + ' (arquivo ' + hex(desl) + '), SHA256 ' + sha(codigo).slice(0, 16),
    'Símbolos: ' + Object.entries(simbolos).map(([n, a]) => n + ' = ' + hex(a)).join(', '),
    'Ganchos:', ...(trocas.length ? trocas.map((t) => '  ' + t) : ['  nenhum']),
    'CRC CONFIG (0x14): ' + hex(crcAnt, 4) + ' -> ' + hex(crcNovo, 4),
    'Bytes mudados: ' + mudados.length + ' (todos dentro do permitido); intocáveis iguais: ' + INTOCAVEIS.map((x) => x[0]).join(', '),
    'Setores de flash a gravar (' + setores.length + '):', ...linhasSet,
    'RAM do código: ' + (ram ? hex(ram.ini) + ' a ' + hex(ram.ini + ram.tam - 1) + ' (' + ram.tam + ' B)' : 'nenhuma'),
    'Opções do gcc: ' + opcoes.join(' '),
    ...(incluir.length ? ['Pastas de include (-I): ' + incluir.map((d) => path.relative(dirProj, d) || '.').join(', ')] : []),
  ].join('\r\n') + '\r\n';
  fs.writeFileSync(path.join(saida, 'relatorio.txt'), rel);
  return { rel, novo, setores, simbolos, codigo };
}

module.exports = { gerar, crc16, GANCHOS, AREA_LIVRE };
if (require.main === module) {
  const args = process.argv.slice(2), pos = [], ram2 = [];
  for (let i = 0; i < args.length; i++) {
    if (args[i] === '--ram2' && i + 1 < args.length) {
      const s = args[++i], idx = s.indexOf(':');
      ram2.push({ cpu: parseInt(s.slice(0, idx), 16), bin: s.slice(idx + 1) });
    } else pos.push(args[i]);
  }
  const [proj, saida, up] = pos;
  if (!proj || !saida) { console.log('uso: node patch.js <projeto.json> <pasta de saída> [caminho do .up A] [--ram2 0xADDR:bin]'); process.exit(2); }
  try { process.stdout.write(gerar(proj, saida, up, { ram2 }).rel); } catch (e) { console.error('ERRO: ' + e.message); process.exit(1); }
}
