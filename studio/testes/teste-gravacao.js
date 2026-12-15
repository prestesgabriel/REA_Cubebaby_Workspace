// Teste offline da gravacao do editor (nenhuma porta MIDI e aberta).
// Uso: node teste-gravacao.js <.up> <pasta temporaria>
//  1) quadros do editor = quadros da implementacao PowerShell (usada no pedal na fase 4), para varios setores
//  2) quadros do teste real da fase 4 (amp3 -12 dB e original) iguais
//  3) travas: alvos e enderecos proibidos sao recusados
//  4) simulacao do fluxo contra uma flash falsa (apagar = FF, gravar so 1->0 como flash NOR)
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const P = require('../protocolo.js');
const [upPath, tmp] = process.argv.slice(2);
const up = fs.readFileSync(upPath); let falhas = 0;
const ok = (c, msg) => { console.log((c ? 'OK    ' : 'FALHOU') + ' ' + msg); if (!c) falhas++; };
const hex = (a) => a.map((b) => b.toString(16).padStart(2, '0')).join(' ');
const setorUp = (tipo, n) => { const a = P.setorAlvo(tipo, n) + 0x100; return Array.from(up.slice(a, a + 4096)); };

// 1 + 2
const gravacao = require('../../ferramentas/caminhos.js').GRAVACAO_TESTE;
const casos = [['amp', 0, setorUp('amp', 0)], ['amp', 8, setorUp('amp', 8)], ['ir', 0, setorUp('ir', 0)], ['ir', 7, setorUp('ir', 7)],
  ['amp', 3, Array.from(fs.readFileSync(path.join(gravacao, 'amp3_original.bin')))], ['amp', 3, Array.from(fs.readFileSync(path.join(gravacao, 'amp3_teste_menos12dB.bin')))]];
for (const [tipo, n, dados] of casos) {
  const f = path.join(tmp, 'setor.bin'), o = path.join(tmp, 'quadros-ps.txt'); fs.writeFileSync(f, Buffer.from(dados));
  execFileSync(require('../../ferramentas/externas.js').powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', path.join(__dirname, 'quadros-ps.ps1'), '-Kind', tipo, '-N', String(n), '-File', f, '-Out', o]);
  const ps = fs.readFileSync(o, 'utf8').trim().split(/\r?\n/);
  const js = P.quadrosSetor(tipo, n, dados).quadros.map((q) => hex(q.frame));
  ok(ps.length === 65 && js.length === 65 && ps.every((l, i) => l === js[i]), `${tipo} ${n}: 65 quadros do editor = PowerShell`);
}
// exemplos mostrados pelo script no pedal (fase 4, amp 3)
const q3 = P.quadrosSetor('amp', 3, casos[4][2]).quadros;
ok(hex(q3[0].frame) === 'f0 00 32 05 29 00 00 00 00 00 60 18 00 10 19 f7', 'quadro de apagar amp 3 = o enviado ao pedal na fase 4');
ok(hex(q3[1].frame).startsWith('f0 00 32 09 41 04 00 00 00 00 60 18 00 00 08 00 00 01 0e 00 00 00 00 00 00 00 00 00 00 00 00 00 00 40 02 01 00 00 28 10'), '1o quadro de gravar amp 3 = o enviado na fase 4');

// 3 travas
const recusa = (fn, msg) => { let r = false; try { fn(); } catch (e) { r = true; } ok(r, 'recusa: ' + msg); };
recusa(() => P.setorAlvo('amp', 9), 'amp 9'); recusa(() => P.setorAlvo('ir', 8), 'IR slot 8 (0x71000)'); recusa(() => P.setorAlvo('amp', -1), 'amp -1'); recusa(() => P.setorAlvo('preset', 0), 'tipo desconhecido');
recusa(() => P.eraseRequest(0x5f000), 'apagar 0x5F000 (codigo/dados abaixo)'); recusa(() => P.eraseRequest(0x72000), 'apagar 0x72000 (presets)'); recusa(() => P.eraseRequest(0x60010), 'apagar fora do inicio do setor');
recusa(() => P.writeRequest(0x70fc1, new Array(64).fill(0)), 'gravar cruzando 0x71000'); recusa(() => P.writeRequest(0x5fff0, [1]), 'gravar 0x5FFF0'); recusa(() => P.writeRequest(0x60000, new Array(65).fill(0)), 'bloco de 65 B');
recusa(() => P.quadrosSetor('amp', 3, new Array(4095).fill(0)), 'setor de 4095 B');

// 3b presets (mem 5): salvar banco inteiro e ajuste ao vivo
const fab = [7, 7, 9, 5, 0x34, 0x41, 0x14, 0x1e, 7, 4, 1, 1, 1, 0, 0, 0, 4, 2, 5, 5, 0x2c, 0x46, 0x17, 0x1e, 7, 5, 1, 1, 1, 0, 0, 0, 1, 7, 7, 5, 0x34, 0x6f, 0x14, 0x0c, 5, 2, 1, 1, 1, 0, 0, 0];
const sb = P.parse(P.saveBankRequest(fab)).content;
ok(sb[0] === 5 && sb.slice(1, 5).every((b) => b === 0) && sb[5] === 48 && sb[6] === 0 && sb[7] === 0 && fab.every((b, i) => sb[8 + i] === b), 'salvar banco: mem 5, endereco 0, 48 B, dados intactos');
const lv = P.parse(P.liveParamRequest(1, 2, 9)).content;
ok(lv[0] === 5 && ((lv[1] | (lv[2] << 8) | (lv[3] << 16) | (lv[4] << 24)) >>> 0) === 0x80000012 && lv[5] === 1 && lv[8] === 9, 'ao vivo: mem 5 @0x80000012 (preset B, tone) = 9');
recusa(() => P.saveBankRequest(fab.slice(0, 47)), 'banco de 47 B'); recusa(() => { const b = fab.slice(); b[0] = 9; P.saveBankRequest(b); }, 'amp 9 no banco');
recusa(() => { const b = fab.slice(); b[16 + 7] = 119; P.saveBankRequest(b); }, 'mix 119 no banco'); recusa(() => P.liveParamRequest(3, 0, 0), 'ao vivo preset D');
recusa(() => P.liveParamRequest(0, 13, 0), 'ao vivo campo 13 (bytes livres)'); recusa(() => P.liveParamRequest(0, 1, 8), 'ao vivo ganho 8');

// 3c leitura da RAM de estado (mem 4): mesmo quadro usado no pedal em 2026-11-28 (0x80CB00 -> deslocamento 0xFFFD84A0)
const rr = P.parse(P.ramReadRequest(0x80cb00, 112)).content;
ok(rr[0] === 4 && ((rr[1] | (rr[2] << 8) | (rr[3] << 16) | (rr[4] << 24)) >>> 0) === 0xfffd84a0 && rr[5] === 112, 'estado: 0x80CB00 = mem 4 @0xFFFD84A0 (igual a leitura feita no pedal)');
recusa(() => P.ramReadRequest(0x80caff, 1), 'RAM antes de 0x80CB00'); recusa(() => P.ramReadRequest(0x80cbf0, 32), 'RAM passando de 0x80CC00'); recusa(() => P.ramReadRequest(0x834660, 4), 'RAM do DSP');

// 3d edição no LIVE: mem 4 @ (0x80CB74 + campo - 0x834660)
const lw = P.parse(P.liveRamWriteRequest(3, 10)).content;
ok(lw[0] === 4 && ((lw[1] | (lw[2] << 8) | (lw[3] << 16) | (lw[4] << 24)) >>> 0) === ((0x80cb77 - 0x834660) >>> 0) && lw[5] === 1 && lw[8] === 10, 'LIVE: reverb = 10 vai para mem 4 @0xFFFD8517 (RAM 0x80CB77)');
recusa(() => P.liveRamWriteRequest(13, 0), 'LIVE campo 13'); recusa(() => P.liveRamWriteRequest(0, 9), 'LIVE amp 9'); recusa(() => P.liveRamWriteRequest(7, 119), 'LIVE mix 119'); recusa(() => P.liveRamWriteRequest(-1, 0), 'LIVE campo -1');

// 3d2 slot 1 Twin Reverb (bytes 13..15 no LIVE e no preset)
const twEnc = P.encodeTwinBytes({ bass4: 12, mid4: 3, treble4: 15, presence4: 6, master4: 9, banda: 3, ativo: true });
const twDec = P.decodeTwinBytes(twEnc);
ok(twEnc.length === 3 && twEnc[0] === 0x3c && twEnc[1] === 0x6f && twEnc[2] === 0xb9 && twDec.ativo && twDec.bass4 === 12 && twDec.mid4 === 3 && twDec.treble4 === 15 && twDec.presence4 === 6 && twDec.master4 === 9 && twDec.banda === 3,
  'Twin bytes 13-15: encode/decode exato (nibbles 0..15, banda 3, bit 23 = 1)');
ok(!P.decodeTwinBytes([0, 0, 0]).ativo && P.decodeTwinBytes([0, 0, 0]).banda === 2, 'Twin bytes zerados = inativo, banda Treble');
const [gb1, gb2] = P.twinGainToPresetBytes(6.5);
ok(gb1 >= 0 && gb1 <= 7 && gb2 >= 0 && gb2 <= 15 && Math.abs(P.twinGainFromPresetBytes(gb1, gb2, true) - 6.5) < 0.08, 'Twin Gain 7 bits no preset (byte 1 + byte 2)');
const ex = P.parse(P.liveExtraWriteRequest(twEnc)).content;
ok(ex[0] === 4 && ((ex[1] | (ex[2] << 8) | (ex[3] << 16) | (ex[4] << 24)) >>> 0) === ((0x80cb81 - 0x834660) >>> 0) && ex[5] === 3 && ex[8] === twEnc[0] && ex[10] === twEnc[2],
  'LIVE Twin extras (bytes 13-15) vao para mem 4 @0x80CB81..0x80CB83');
const bComTwin = fab.slice(); bComTwin[0] = 0; bComTwin[1] = gb1; bComTwin[2] = gb2; bComTwin[13] = twEnc[0]; bComTwin[14] = twEnc[1]; bComTwin[15] = twEnc[2];
const sbTwin = P.parse(P.saveBankRequest(bComTwin)).content;
ok(sbTwin[8 + 13] === twEnc[0] && sbTwin[8 + 14] === twEnc[1] && sbTwin[8 + 15] === twEnc[2], 'saveBankRequest preserva bytes 13-15');
const eqEnc = P.encodeEq4Bytes({ bass4: 0, mid4: 15, treble4: 8, presence4: 11, master4: 4, banda: 1, ativo: true });
const eqDec = P.decodeEq4Bytes(eqEnc);
ok(eqEnc.length === 3 && eqDec.ativo && eqDec.bass4 === 0 && eqDec.mid4 === 15 && eqDec.treble4 === 8 && eqDec.presence4 === 11 && eqDec.master4 === 4 && eqDec.banda === 1 &&
  Math.abs(P.eq4NibbleToDb(0) + 12) < 1e-9 && Math.abs(P.eq4NibbleToDb(15) - 12) < 1e-9 && Math.abs(P.eq4NibbleToDb(7.5)) < 1e-9 &&
  Math.abs(P.eq4MasterDb(0) + 16) < 1e-9 && Math.abs(P.eq4MasterDb(15) - 16) < 1e-9 &&
  eqEnc.join() === P.encodeTwinBytes({ bass4: 0, mid4: 15, treble4: 8, presence4: 11, master4: 4, banda: 1, ativo: true }).join(),
'Controles comuns (Twin e EQ4 dos slots 2-9) usam os MESMOS bytes 13-15: encode/decode exato (5 nibbles 0..15, EQ +-12 dB, Master +-16 dB, banda 1, bit 23 = 1)');
const eqClamp = P.decodeEq4Bytes([0xff, 0xff, 0xff]);
ok(eqClamp.ativo && eqClamp.bass4 === 15 && eqClamp.presence4 === 15 && eqClamp.master4 === 15 && eqClamp.banda === 2, 'Controles comuns: nibbles 0..15 e banda > 4 volta para Treble');
const bComEq4 = fab.slice(); bComEq4[16] = 3; bComEq4[16 + 13] = eqEnc[0]; bComEq4[16 + 14] = eqEnc[1]; bComEq4[16 + 15] = eqEnc[2];
const sbEq4 = P.parse(P.saveBankRequest(bComEq4)).content;
ok(sbEq4[8 + 16 + 13] === eqEnc[0] && sbEq4[8 + 16 + 14] === eqEnc[1] && sbEq4[8 + 16 + 15] === eqEnc[2], 'saveBankRequest preserva EQ4 nos slots 2-9');
recusa(() => P.liveExtraWriteRequest([0, 0]), 'LIVE Twin com 2 bytes');
recusa(() => P.liveExtraWriteRequest([0, 0, 0, 0]), 'LIVE Twin com 4 bytes');
recusa(() => P.liveExtraWriteRequest([0, 256, 0]), 'LIVE Twin byte 256');
recusa(() => P.liveExtraWriteRequest([-1, 0, 0]), 'LIVE Twin byte -1');

// 3d3 Volume Master (MV01 em 0x80BF40..0x80BF4F; escrita atomica de 1 B em 0x80BF44)
const mr = P.parse(P.masterRamReadRequest()).content;
ok(mr[0] === 4 && ((mr[1] | (mr[2] << 8) | (mr[3] << 16) | (mr[4] << 24)) >>> 0) === ((0x80bf40 - 0x834660) >>> 0) && mr[5] === 16,
  'Master RAM leitura: mem 4 @0xFFFD78E0 (0x80BF40), 16 B');
const mw = P.parse(P.masterRamWriteRequest(64)).content;
ok(mw[0] === 4 && ((mw[1] | (mw[2] << 8) | (mw[3] << 16) | (mw[4] << 24)) >>> 0) === ((0x80bf44 - 0x834660) >>> 0) && mw[5] === 1 && mw[8] === 64,
  'Master RAM escrita: mem 4 @0xFFFD78E4 (0x80BF44), 1 B');
ok(!P.decodeMasterCtrl(new Array(16).fill(0)).suportado && P.decodeMasterCtrl(new Array(16).fill(0)).valor === 127,
  'Master decode: bloco zerado -> suportado=false, valor=127');
const mvOk = P.decodeMasterCtrl([0x31, 0x30, 0x56, 0x4d, 90, 0, 0, 0, 0x03, 0x00, 0x01, 0x00, 0, 0, 1, 0]);
ok(mvOk.suportado && mvOk.valor === 90 && mvOk.versao === 0x00010003, 'Master decode: MV01 valido');
recusa(() => P.masterRamWriteRequest(-1), 'Master valor -1');
recusa(() => P.masterRamWriteRequest(128), 'Master valor 128');
recusa(() => P.masterRamWriteRequest(10.5), 'Master nao inteiro');

// 3e IR na RAM do DSP: mem 4 com deslocamento direto (estado 0x834660 + 0x768..)
const iw = P.parse(P.irRamWriteRequest(0x768, [0, 0, 0x33, 0x3f])).content;
ok(iw[0] === 4 && ((iw[1] | (iw[2] << 8) | (iw[3] << 16) | (iw[4] << 24)) >>> 0) === 0x768 && iw[5] === 4 && iw[8] === 0 && iw[11] === 0x3f, 'IR RAM: distance em mem 4 @0x768 (RAM 0x834DC8)');
const ir2 = P.parse(P.irRamWriteRequest(0x76c + 2048 - 64, new Array(64).fill(1))).content;
ok(((ir2[1] | (ir2[2] << 8)) >>> 0) === 0xf2c && ir2[5] === 64, 'IR RAM: último bloco termina em 0xF6C (antes do volume)');
recusa(() => P.irRamWriteRequest(0x767, [0]), 'IR RAM antes de 0x768 (flag do cab)'); recusa(() => P.irRamWriteRequest(0xf6c - 2, [0, 0, 0, 0]), 'IR RAM passando para o volume 0xF6C');
recusa(() => P.irRamWriteRequest(0x10, [1]), 'IR RAM no bloco do amp'); recusa(() => P.irRamWriteRequest(0x768, new Array(65).fill(0)), 'IR RAM bloco de 65 B');
recusa(() => P.irRamReadRequest(0x700, 4), 'leitura IR RAM fora da área');

// 3f amp na RAM do DSP: byte k do setor -> mem 4 @ (0x10 + k)
const aw = P.parse(P.ampRamWriteRequest(0x5e4, [0, 0, 0x80, 0x3f])).content;
ok(aw[0] === 4 && ((aw[1] | (aw[2] << 8) | (aw[3] << 16) | (aw[4] << 24)) >>> 0) === 0x5f4 && aw[5] === 4 && aw[11] === 0x3f, 'amp RAM: nível (+0x5E4) em mem 4 @0x5F4');
recusa(() => P.ampRamWriteRequest(0, [1]), 'amp RAM k=0 (flag)'); recusa(() => P.ampRamWriteRequest(1, [3]), 'amp RAM k=1 (índice do ganho)');
recusa(() => P.ampRamWriteRequest(0x62a, [0, 0, 0, 0]), 'amp RAM passando de 0x62C (modulação)'); recusa(() => P.ampRamWriteRequest(0x50, new Array(65).fill(0)), 'amp RAM bloco de 65 B');

// 4 fluxo contra flash falsa (mesma logica do gravarSetor do index.html: ler 2x, apagar, gravar com ACK, reler 2x)
const flash = new Uint8Array(0x20000); flash.set(up.slice(0x60100, 0x80100), 0);
function pedal(frame) {
  const m = P.parse(frame); const c = m.content; const a = (c[1] | (c[2] << 8) | (c[3] << 16) | (c[4] << 24)) >>> 0;
  if (m.type === 0x23) { const n = c[5] | (c[6] << 8); return P.frame(0x23, [...c.slice(0, 8), ...flash.slice(a - 0x60000, a - 0x60000 + n)]); }
  if (m.type === 0x21) { if (a < 0x60000) return P.frame(0, [1]); flash.fill(0xff, a - 0x60000, a - 0x60000 + 4096); return P.frame(0, [0]); }
  if (m.type === 0x22) { const n = c[5] | (c[6] << 8); for (let i = 0; i < n; i++) flash[a - 0x60000 + i] &= c[8 + i]; return P.frame(0, [0]); }
  return P.frame(0, [1]);
}
function lerF(addr, len) { const out = []; for (let o = 0; o < len; o += 112) { const n = Math.min(112, len - o); const r = P.parse(pedal(P.readRequest(0, addr + o, n))); out.push(...r.content.slice(8, 8 + n)); } return out; }
function gravarF(tipo, n, novo) {
  const addr = P.setorAlvo(tipo, n), a = lerF(addr, 4096), b = lerF(addr, 4096); if (a.some((v, i) => v !== b[i])) throw new Error('leituras diferem');
  const { quadros } = P.quadrosSetor(tipo, n, novo);
  for (const q of quadros) { const r = P.parse(pedal(q.frame)); if (!P.ackOk(r)) throw new Error('recusado ' + q.desc); }
  const d1 = lerF(addr, 4096), d2 = lerF(addr, 4096); return { antes: a, ok: d1.every((v, i) => v === novo[i]) && d2.every((v, i) => v === novo[i]) };
}
const orig = Array.from(flash.slice(0x3000, 0x4000)), teste = casos[5][2];
let r = gravarF('amp', 3, teste); ok(r.ok && r.antes.every((v, i) => v === orig[i]), 'flash falsa: gravar teste no amp 3 e reler 2x = teste');
r = gravarF('amp', 3, orig); ok(r.ok, 'flash falsa: restaurar amp 3 e reler 2x = original');
ok(flash.slice(0, 0x11000).every((v, i) => v === up[0x60100 + i]), 'flash falsa: 9 amps + 8 IRs iguais ao .up no fim (nada fora do setor mudou)');

// 5 sintaxe dos scripts do studio.html (sem painelTwin/controlesEq4 legados; com CB2 e Master)
{
  const vm = require('vm');
  const html = fs.readFileSync(path.join(__dirname, '..', 'studio.html'), 'utf8');
  const extJs = [...html.matchAll(/<script\s+src="(studio-[^"]+\.js)"><\/script>/g)].map((m) => fs.readFileSync(path.join(__dirname, '..', m[1]), 'utf8'));
  const js = [...extJs, ...(html.match(/<script>([\s\S]*?)<\/script>/g) || []).map((x) => x.slice(8, -9))].join('\n');
  let synOk = false; try { new vm.Script(js, { filename: 'studio.html' }); synOk = true; } catch (e) { console.log(e); }
  ok(synOk && !/painelTwin|controlesEq4|editarExtraAmp/.test(js) && /painelAmpCb2/.test(js) && /masterRamWriteRequest/.test(js) && /decodeMasterCtrl/.test(js), 'studio.html: sintaxe JS OK, CB2 e Master presentes (sem Twin/EQ4 legado)');
}
console.log(falhas ? falhas + ' FALHA(S)' : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
