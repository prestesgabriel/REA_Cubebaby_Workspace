// Teste offline do ajuste fino de efeitos (protocolo.js: fxRamWriteRequest / fxRamReadRequest). Uso: node teste-fino.js
const P = require('../protocolo.js');
let ok = 0, falhas = 0; const t = (nome, cond) => { if (cond) ok++; else { falhas++; console.log('FALHOU:', nome); } };
const dec = (fr) => { const m = P.parse(Uint8Array.from(fr)); const c = m.content; return { tipo: m.type, mem: c[0], off: (c[1] | c[2] << 8 | c[3] << 16 | c[4] << 24) >>> 0, n: c[5] | c[6] << 8 | c[7] << 16, dados: c.slice(8) }; };
const f32 = (b) => new DataView(Uint8Array.from(b).buffer).getFloat32(0, true);
// 1) endereço e dados de cada campo
const casos = [[0x644, 0.4, 0x644, 4], [0x648, 2e-5, 0x648, 4], [0x64c, 0.3, 0x64c, 4], [0x688, 0.85, 0x688, 4], [0x6644, 3e-5, 0x644, 4], [0x664c, 300, 0x64c, 4], [0x6650, 3000, 0x650, 4], [0x6654, 0.64, 0x654, 4],
  [0x69c, 0.1, 0x69c, 4], [0x6a0, 0.01, 0x6a0, 4], [0x70c, 0.5, 0x70c, 4]];
for (const [k, v, off, n] of casos) { const d = dec(P.fxRamWriteRequest(k, v)); t('campo 0x' + k.toString(16), d.tipo === 0x22 && d.mem === 4 && d.off === off && d.n === n && Math.abs(f32(d.dados) - v) < 1e-6 * Math.max(1, v)); }
let d = dec(P.fxRamWriteRequest(0x696, 9600)); t('delay tamanho', d.off === 0x696 && d.n === 2 && (d.dados[0] | d.dados[1] << 8) === 9600);
d = dec(P.fxRamWriteRequest(0x6e1, 80)); t('reverb ganho', d.off === 0x6e1 && d.n === 1 && d.dados[0] === 80);
d = dec(P.fxRamWriteRequest(0x6e3, [40, 42, 44, 46, 48, 50])); t('reverb abafamento', d.off === 0x6e3 && d.n === 6 && d.dados.join() === '40,42,44,46,48,50');
d = dec(P.fxRamWriteRequest(0x6ea, [14612, 14519, 14436, 14350, 14271, 14172])); t('reverb combs', d.off === 0x6ea && d.n === 12 && (d.dados[0] | d.dados[1] << 8) === 14612 && (d.dados[10] | d.dados[11] << 8) === 14172);
// 2) todos os endereços escritos ficam dentro das structs de mod/delay/reverb (0x63C..0x764)
for (const k of Object.keys(P.FX).map(Number)) { const v = { f32: P.FX[k][1], u16: P.FX[k][1], u8: P.FX[k][1], u8x6: Array(6).fill(P.FX[k][1]), i16x6: Array(6).fill(P.FX[k][1]), biq5: [1, 0, 0, 0, 0] }[P.FX[k][0]]; const x = dec(P.fxRamWriteRequest(k, v)); t('dentro 0x' + k.toString(16), x.off >= 0x63c && x.off + x.n <= 0x764); }
// 3) recusas
const recusa = (nome, f) => { try { f(); t('recusa ' + nome, false); } catch (e) { t('recusa ' + nome, true); } };
recusa('campo fora da lista', () => P.fxRamWriteRequest(0x640, 1));
recusa('volume (0xF6C)', () => P.fxRamWriteRequest(0xf6c, 1));
recusa('NaN', () => P.fxRamWriteRequest(0x644, NaN));
recusa('acima do máximo', () => P.fxRamWriteRequest(0x6ea, Array(6).fill(16384)));
recusa('negativo', () => P.fxRamWriteRequest(0x70c, -0.1));
recusa('tamanho do delay acima', () => P.fxRamWriteRequest(0x696, 16384));
recusa('delay não inteiro', () => P.fxRamWriteRequest(0x696, 100.5));
recusa('combs com 5', () => P.fxRamWriteRequest(0x6ea, [1, 2, 3, 4, 5]));
recusa('damping 128 (vira negativo no firmware)', () => P.fxRamWriteRequest(0x6e3, [128, 42, 44, 46, 48, 50]));
d = dec(P.fxRamWriteRequest(0x748, [0.841697, -0.221696, 0.154757, -0.429635, 0.204394])); t('tone fábrica', d.off === 0x748 && d.n === 20 && Math.abs(f32(d.dados.slice(16, 20)) - 0.204394) < 1e-6 && d.off + d.n <= 0x764);
const lp = (fc) => { const w = 2 * Math.PI * fc / 48000, al = Math.sin(w) / (2 * Math.SQRT1_2), c = Math.cos(w), a0 = 1 + al; return [(1 - c) / 2 / a0, (1 - c) / a0, (1 - c) / 2 / a0, -2 * c / a0, (1 - al) / a0]; };
for (const fc of [1000, 3000, 8000, 15000]) t('tone passa-baixa ' + fc, dec(P.fxRamWriteRequest(0x748, lp(fc))).n === 20);
recusa('tone instável (a2 = 1)', () => P.fxRamWriteRequest(0x748, [1, 0, 0, -1.5, 1]));
recusa('tone instável (a1 grande)', () => P.fxRamWriteRequest(0x748, [1, 0, 0, -1.9, 0.8]));
recusa('tone com 4 coef.', () => P.fxRamWriteRequest(0x748, [1, 0, 0, 0]));
recusa('leitura antes', () => P.fxRamReadRequest(0x63b, 4));
recusa('leitura depois', () => P.fxRamReadRequest(0x760, 8));
d = dec(P.fxRamReadRequest(0x6e0, 0x30)); t('leitura reverb', d.tipo === 0x23 && d.mem === 4 && d.off === 0x6e0 && d.n === 0x30);
console.log(`ajuste fino: ${ok} OK, ${falhas} falhas`); process.exit(falhas ? 1 : 0);
