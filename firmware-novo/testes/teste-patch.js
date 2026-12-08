// Testes offline da ferramenta de patch: gera o patch de teste e confere as recusas (nada fala com o pedal).
// Uso: node teste-patch.js <pasta temporária vazia ou inexistente>
'use strict';
const fs = require('fs'), path = require('path'); const { gerar } = require('../patch.js');
const tmp = process.argv[2]; if (!tmp) { console.log('uso: node teste-patch.js <pasta temporária>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const fonte = fs.readFileSync(path.join(__dirname, 'teste-compilador', 'gancho_teste.c'), 'utf8');
let n = 0;
function projeto(json, extraC) {
  const d = path.join(tmp, 'p' + (++n)); fs.mkdirSync(d); fs.writeFileSync(path.join(d, 'gancho_teste.c'), fonte);
  if (extraC) fs.writeFileSync(path.join(d, 'extra.c'), extraC);
  const p = path.join(d, 'projeto.json'); fs.writeFileSync(p, JSON.stringify(json)); return p;
}
const base = { nome: 't', fontes: ['gancho_teste.c'], base: '0xC50000', ganchos: { no17: 'gancho_no_17' } };
function recusa(desc, json, extraC, up, saidaExistente) {
  const s = path.join(tmp, 's' + n + '_' + Math.random().toString(16).slice(2)); if (saidaExistente) fs.mkdirSync(s);
  let msg = null; try { gerar(projeto(json, extraC), s, up); } catch (e) { msg = e.message; }
  ok(msg && /Nada foi gerado/.test(msg) && !fs.existsSync(path.join(s, 'firmware.up')), 'recusa ' + desc + (msg ? ' -> ' + msg.slice(0, 90) : ''));
}
// caso bom
const r = gerar(projeto(base), path.join(tmp, 'bom'));
ok(r.setores.join(',') === [0x49000, 0x50000].join(','), 'caso bom: setores 0x49000 e 0x50000');
ok(r.novo.readUInt32LE(0x49A60) === 0x00C50001 && r.novo.readUInt32LE(0x49A5C) === 0x00809E71 && r.novo.readUInt32LE(0x46480) === 0x00809CE1, 'caso bom: só o gancho no17 trocado');
const r3 = gerar(projeto({ ...base, ganchos: { no17: 'gancho_no_17', saida: 'gancho_no_17' } }), path.join(tmp, 'bom3'));
ok(r3.setores.join(',') === [0x46000, 0x49000, 0x50000].join(',') && r3.novo.readUInt32LE(0x46480) === 0x00C50001, 'caso bom c/ saida: setores 0x46000, 0x49000, 0x50000');
// recusas
recusa('base fora da área livre', { ...base, base: '0xC40000' });
recusa('base desalinhada', { ...base, base: '0xC50002' });
recusa('gancho desconhecido', { ...base, ganchos: { no99: 'gancho_no_17' } });
recusa('símbolo do gancho inexistente', { ...base, ganchos: { no17: 'nao_existe' } });
recusa('variável em RAM (.bss)', { ...base, fontes: ['gancho_teste.c', 'extra.c'] }, 'unsigned int contador_ram;\nunsigned int usa(void) { return ++contador_ram; }\n');
recusa('variável em RAM (.data)', { ...base, fontes: ['gancho_teste.c', 'extra.c'] }, 'unsigned int valor_ram = 5;\nunsigned int usa2(void) { return ++valor_ram; }\n');
recusa('código que não compila sem avisos', { ...base, fontes: ['gancho_teste.c', 'extra.c'] }, 'int f(int x) { int nao_usada; return x; }\n');
recusa('código grande demais para a área', { ...base, base: '0xC5FFF0' });
recusa('"incluir" que não é lista', { ...base, incluir: '.' });
recusa('"incluir" com pasta inexistente', { ...base, incluir: ['nao_existe'] });
const upB = (function achar(d) { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) { const x = achar(p); if (x) return x; } else if (e.name === 'cubebaby_B_20220706.up') return p; } return null; })(require('../../ferramentas/caminhos.js').FABRICA);
if (upB) recusa('.up que não é o A (firmware B)', base, null, upB); else ok(false, 'firmware B não encontrado para o teste');
recusa('pasta de saída já existente', base, null, null, true);
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK');
process.exit(falhas ? 1 : 0);
