// Análise ESTÁTICA de pilha (pior caso) a partir de uma função raiz. Só lê arquivos.
// Uso: node pilha-estatica.js <raiz_hex> [indiretas.json]
//   indiretas.json: { "endereço_da_instrução_blx_hex": ["alvo_hex", ...], ... } resolve chamadas por ponteiro.
// Funções: cabeçalhos "//#### FUNC <end> size=<n>" do decompilado v6 (funcoes-v6.txt). Código: ROM (<0x70000), RAM lida (0x800000-0x83F000), .up A (0xC00000+).
// Por função: decodifica seguindo o fluxo (desvios, IT, TBB/TBH) a partir da entrada, sem ler literais; quadro = soma de PUSH/STMDB sp!/STR.W [sp,#-4]!/VPUSH/SUB sp,#imm alcançáveis (conservador).
// Chamadas: BL (soma o quadro), B/B.W para fora da função (chamada de cauda: não soma), BLX/BX registrador (indireta).
'use strict';
const fs = require('fs'), path = require('path');
const R = path.resolve(__dirname, '..', '..', '..'); // raiz do projeto (este script fica em referencia/sistema/base/)
const ROM = fs.readFileSync(path.join(R, 'backup', 'rom', 'rom_0x00000-0x70000_passada1.bin'));
const RAM = fs.readFileSync(path.join(R, 'backup', 'ram-medicao-20261128', 'ram1_0x800000-0x83F000.bin'));
// PILHA_UP = outro .up (ex.: o firmware.up de um patch, para medir o código novo em 0xC50000+)
const UP = fs.readFileSync(process.env.PILHA_UP || path.join(R, 'referencia', 'fabrica', '10. Firmwares 7.6.22 (A, B and C)', 'cubebaby_A_20220706.up'));
function hw(a) {
  if (a < 0x70000) return ROM.readUInt16LE(a);
  if (a >= 0x800000 && a < 0x83F000) return RAM.readUInt16LE(a - 0x800000);
  if (a >= 0xC00000) return UP.readUInt16LE(a - 0xBFFF00);
  throw new Error('endereço fora das imagens 0x' + a.toString(16));
}
const pc = (x) => { let n = 0; while (x) { n += x & 1; x >>>= 1; } return n; };
const hex = (x) => '0x' + x.toString(16);
// funções do decompilado v6 (lista de cabeçalhos em funcoes-v6.txt; o decompilado inteiro está no REA_Cubebaby_Original)
const funcs = []; const re = /^\/\/#### FUNC ([0-9a-f]{8}) size=(\d+)/;
for (const l of fs.readFileSync(path.join(__dirname, 'funcoes-v6.txt'), 'utf8').split('\n')) { const m = re.exec(l); if (m) funcs.push([parseInt(m[1], 16), +m[2]]); }
funcs.sort((a, b) => a[0] - b[0]); const inicio = new Set(funcs.map((f) => f[0]));
const fim = new Map(); for (let i = 0; i < funcs.length; i++) { const [a, s] = funcs[i]; const prox = i + 1 < funcs.length ? funcs[i + 1][0] : a + s; fim.set(a, Math.max(a + Math.max(s, 2), Math.min(prox, a + 0x2000))); }
const ind = process.argv[3] ? JSON.parse(fs.readFileSync(process.argv[3], 'utf8')) : {};
const cache = new Map();
function analisar(f) {
  if (cache.has(f)) return cache.get(f);
  const r = { quadro: 0, bl: [], cauda: [], indiretas: [], dinamico: [], instr: 0 }; const visto = new Set(); const fila = [f];
  const dentro = (t) => t >= f && t < f + 0x4000 && !(t !== f && inicio.has(t));
  const ir = (t, a) => { if (dentro(t)) fila.push(t); else r.cauda.push(t); };
  while (fila.length) {
    let a = fila.pop(); let it = 0;
    while (!visto.has(a)) {
      visto.add(a); let h1; try { h1 = hw(a); } catch (x) { break; } r.instr++;
      const cond = it > 0; if (it > 0) it--;
      const w32 = (h1 >>> 11) >= 0x1D; let fimBloco = false;
      if (!w32) {
        if ((h1 & 0xFF00) === 0xBF00 && (h1 & 0xF)) { const m = h1 & 0xF; it = 4 - (m & 1 ? 0 : m & 2 ? 1 : m & 4 ? 2 : 3); }
        else if ((h1 & 0xFE00) === 0xB400) r.quadro += 4 * (pc(h1 & 0xFF) + ((h1 >> 8) & 1));
        else if ((h1 & 0xFF80) === 0xB080) r.quadro += (h1 & 0x7F) * 4;
        else if ((h1 & 0xFF00) === 0xBD00) fimBloco = true; // pop {..pc}
        else if (h1 === 0x4770) fimBloco = true; // bx lr
        else if ((h1 & 0xFF87) === 0x4780) r.indiretas.push(a); // blx rX
        else if ((h1 & 0xFF87) === 0x4700) { r.indiretas.push(a); fimBloco = true; } // bx rX
        else if ((h1 & 0xFF87) === 0x4485 || (h1 & 0xFF87) === 0x4685) r.dinamico.push(a);
        else if ((h1 & 0xF500) === 0xB100) { const t = a + 4 + (((h1 >> 9) & 1) << 6 | ((h1 >> 3) & 0x1F) << 1); ir(t, a); } // cbz/cbnz
        else if ((h1 & 0xF000) === 0xD000 && (h1 & 0x0F00) < 0x0E00) { let o = (h1 & 0xFF) << 1; if (o & 0x100) o -= 0x200; ir(a + 4 + o, a); } // b<c>
        else if ((h1 & 0xF800) === 0xE000) { let o = (h1 & 0x7FF) << 1; if (o & 0x800) o -= 0x1000; ir(a + 4 + o, a); fimBloco = true; }
        if (fimBloco && !cond) break; a += 2; continue;
      }
      const h2 = hw(a + 2);
      if (h1 === 0xE92D) r.quadro += 4 * pc(h2 & 0xFFFF);
      else if (h1 === 0xF84D && (h2 & 0x0FFF) === 0x0D04) r.quadro += 4;
      else if ((h1 & 0xFFBF) === 0xED2D && (h2 & 0x0E00) === 0x0A00) r.quadro += (h2 & 0xFF) * 4;
      else if ((h1 & 0xFBEF) === 0xF1AD && (h2 & 0x8F00) === 0x0D00) r.quadro += expImm(((h1 >> 10) & 1) << 11 | ((h2 >> 12) & 7) << 8 | (h2 & 0xFF));
      else if ((h1 & 0xFBFF) === 0xF2AD && (h2 & 0x8F00) === 0x0D00) r.quadro += ((h1 >> 10) & 1) << 11 | ((h2 >> 12) & 7) << 8 | (h2 & 0xFF);
      else if ((h1 & 0xFFEF) === 0xEBAD) r.dinamico.push(a);
      else if (h1 === 0xE8BD && (h2 & 0x8000)) fimBloco = true; // ldmia sp!, {..pc}
      else if (h1 === 0xF85D && h2 === 0xFB04) fimBloco = true; // ldr pc,[sp],#4
      else if ((h1 & 0xFFF0) === 0xE8D0 && (h2 & 0xFFE0) === 0xF000) { // tbb/tbh
        const H = (h2 >> 4) & 1, tab = a + 4; let menor = Infinity; for (let k = 0; tab + k * (H ? 2 : 1) < menor && k < 256; k++) { const ent = H ? hw(tab + 2 * k) : (hw(tab + (k & ~1)) >> ((k & 1) * 8)) & 0xFF; const t = tab + 2 * ent; menor = Math.min(menor, t); fila.push(t); } fimBloco = true; }
      else if ((h1 & 0xFFF0) === 0xF8D0 && (h2 & 0xF000) === 0xF000) { r.indiretas.push(a); fimBloco = true; }
      else if ((h1 & 0xF800) === 0xF000 && (h2 & 0xD000) === 0xD000) r.bl.push(alvo(a, h1, h2));
      else if ((h1 & 0xF800) === 0xF000 && (h2 & 0xD000) === 0x9000) { ir(alvo(a, h1, h2), a); fimBloco = true; }
      else if ((h1 & 0xF800) === 0xF000 && (h2 & 0xD000) === 0x8000 && ((h1 >> 6) & 0xF) < 0xE) { // b<c>.w T3
        const S = (h1 >> 10) & 1, J1 = (h2 >> 13) & 1, J2 = (h2 >> 11) & 1; let o = (S << 20) | (J2 << 19) | (J1 << 18) | ((h1 & 0x3F) << 12) | ((h2 & 0x7FF) << 1); if (S) o -= 1 << 21; ir(a + 4 + o, a); }
      if (fimBloco && !cond) break; a += 4;
    }
  }
  cache.set(f, r); return r;
}
function expImm(i) { if ((i >> 10) === 0) { const b = i & 0xFF; switch ((i >> 8) & 3) { case 0: return b; case 1: return b | b << 16; case 2: return b << 8 | b << 24; default: return b | b << 8 | b << 16 | b << 24; } } const v = 0x80 | (i & 0x7F); const rot = i >> 7; return ((v >>> rot) | (v << (32 - rot))) >>> 0; }
function alvo(a, h1, h2) { const S = (h1 >> 10) & 1, J1 = (h2 >> 13) & 1, J2 = (h2 >> 11) & 1; const I1 = 1 - (J1 ^ S), I2 = 1 - (J2 ^ S);
  let o = (S << 24) | (I1 << 23) | (I2 << 22) | ((h1 & 0x3FF) << 12) | ((h2 & 0x7FF) << 1); if (S) o -= 1 << 25; return a + 4 + o; }
// pior caso com caminho
const memo = new Map(), pend = { indiretas: new Set(), desconhecidas: new Set(), dinamico: new Set(), recursao: new Set() };
function pior(f, pilhaCham) {
  if (memo.has(f)) return memo.get(f);
  if (pilhaCham.includes(f)) { pend.recursao.add(hex(f)); return { b: 0, cam: [hex(f) + '(recursão)'] }; }
  if (!inicio.has(f)) pend.desconhecidas.add(hex(f));
  const r = analisar(f); const ch = [...pilhaCham, f]; let melhor = { b: r.quadro, cam: [hex(f) + '[' + r.quadro + ']'] };
  for (const d of r.dinamico) pend.dinamico.add(hex(f) + '@' + hex(d));
  const filhos = [...r.bl.map((t) => [t, true])];
  for (const t of r.cauda) filhos.push([t, false]);
  for (const ia of r.indiretas) { const lst = ind[ia.toString(16)]; if (!lst) { pend.indiretas.add(hex(f) + '@' + hex(ia)); continue; } for (const t of lst) filhos.push([parseInt(t, 16) & ~1, true]); }
  for (const [t, soma] of filhos) { const p = pior(t & ~1, ch); const b = (soma ? r.quadro : 0) + p.b; if (b > melhor.b) melhor = { b, cam: [hex(f) + '[' + r.quadro + ']' + (soma ? '' : '(cauda)'), ...p.cam] }; }
  memo.set(f, melhor); return melhor;
}
const raiz = parseInt(process.argv[2], 16); const res = pior(raiz & ~1, []);
console.log(`RAIZ ${hex(raiz)}: pior caso = ${res.b} B`); console.log('caminho: ' + res.cam.join(' -> '));
for (const k of Object.keys(pend)) console.log(`${k} (${pend[k].size}): ${[...pend[k]].join(' ')}`);
if (process.env.PILHA_LISTAR) console.log('funções alcançadas (' + memo.size + '): ' + [...memo.keys()].sort((a, b) => a - b).map(hex).join(' '));
