// Teste do Studio num navegador de verdade (Chromium do Playwright) com um PEDAL FALSO: nenhum pedal é acessado.
// O pedal falso roda no Node com o protocolo.js real; a flash dele é uma cópia em memória do backup de referência (rom-modo-c-studio-20261129-183939)
// (backup/rom-modo-c-studio-20261129-183939, só lido). Confere os fluxos de gravação mudados em 01/12:
//  (1) recuperação: "Voltar ao IR anterior", "Gravar arquivo de setor…" (IR), "Voltar ao estado da conexão";
//  (2) importar IR pede confirmação antes de gravar (cancelar = nada gravado);
//  (3) "Salvar no preset…": a confirmação digitada lista o IR que também vai para a flash.
// Uso: node teste-studio-navegador.js <.up A> <pasta temporária nova>   (sem Playwright/Chromium: sai com código 3 = PULADA)
'use strict';
const fs = require('fs'), path = require('path'), http = require('http');
let chromium; try { ({ chromium } = require('playwright')); } catch (e) { console.log('PULADA: Playwright não encontrado'); process.exit(3); }
const P = require('../protocolo.js');
const [UP, TMP] = process.argv.slice(2); if (!UP || !TMP) { console.log('uso: node teste-studio-navegador.js <.up A> <pasta temporária nova>'); process.exit(2); }
fs.mkdirSync(TMP, { recursive: true });
const RAIZ = require('../../ferramentas/caminhos.js').RAIZ, BACKUP = path.join(RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939', 'flash_0x00000-0x80000_leitura1.bin');
let falhas = 0; const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };

// ---------- pedal falso ----------
const flash = Uint8Array.from(fs.readFileSync(BACKUP)); const FLASH0 = flash.slice();
const le = (c, o) => (c[o] | (c[o + 1] << 8) | (c[o + 2] << 16) | (c[o + 3] << 24)) >>> 0;
const REG = 0x72000; const ultimoRegistro = () => { for (let i = 63; i >= 0; i--) { const o = REG + i * 64; if (flash[o + 0x3c] === 0x78 && flash[o + 0x3d] === 0x56 && flash[o + 0x3e] === 0x34 && flash[o + 0x3f] === 0x12) return i; } return -1; };
let banco = Array.from(flash.slice(REG + ultimoRegistro() * 64, REG + ultimoRegistro() * 64 + 48)); const BANCO0 = banco.slice();
const ram = new Map(), ramAddr = (a) => (a - P.ESTADO.base) >>> 0;
ram.set(ramAddr(P.ESTADO.modo), 0); ram.set(ramAddr(P.ESTADO.preset), 0); banco.slice(0, 16).forEach((v, k) => ram.set(ramAddr(P.ESTADO.live + k), v));
const ops = []; // registro das escritas na flash: ['apagar', addr] / ['banco']
function pedal(bytes) {
  const m = P.parse(bytes); if (!m) return null; const c = m.content, ack = P.frame(0x00, [0]);
  if (m.type === 0x11) return P.frame(0x11, [...Buffer.from('SINCO-CubeBaby'), 0, 1, 0x13]);
  if (m.type === 0x23) { const mem = c[0], a = le(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16); let d;
    if (mem === 0) d = Array.from(flash.slice(a, a + n)); else if (mem === 5) d = banco.slice(a, a + n); else d = Array.from({ length: n }, (_, i) => ram.get((a + i) >>> 0) || 0);
    return P.frame(0x23, [mem, ...c.slice(1, 5), n & 255, (n >> 8) & 255, (n >> 16) & 255, ...d]); }
  if (m.type === 0x21) { const a = le(c, 1); if (a % 0x1000 || a < 0x60000 || a > 0x7f000) return P.frame(0x00, [1]); flash.fill(0xff, a, a + 0x1000); ops.push(['apagar', a]); return ack; }
  if (m.type === 0x22) { const mem = c[0], a = le(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16), d = c.slice(8, 8 + n);
    if (mem === 0) { if (a < 0x60000 || a + n > 0x80000) return P.frame(0x00, [1]); d.forEach((v, i) => { flash[a + i] &= v; }); }
    else if (mem === 5) { banco = d.slice(); let i = 0; while (i < 64 && flash.slice(REG + i * 64, REG + i * 64 + 64).some((v) => v !== 0xff)) i++; const o = REG + i * 64; d.forEach((v, k) => { flash[o + k] = v; }); flash.set([0x78, 0x56, 0x34, 0x12], o + 0x3c); ops.push(['banco']); }
    else d.forEach((v, i) => ram.set((a + i) >>> 0, v));
    return ack; }
  return P.frame(0x00, [1]);
}

// ---------- servidor mínimo (só a pasta do editor + /firmware.up) ----------
const UPB = fs.readFileSync(UP), tipos = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8' };
const srv = http.createServer((q, r) => { const u = decodeURIComponent(q.url.split('?')[0]);
  if (u === '/firmware.up') { r.writeHead(200, { 'Content-Type': 'application/octet-stream' }); return r.end(UPB); }
  const STUDIO_DIR = path.resolve(__dirname, '..'); const f = path.join(STUDIO_DIR, path.normalize(u).replace(/^([/\\])+/, '')); if (!f.startsWith(STUDIO_DIR) || !fs.existsSync(f) || fs.statSync(f).isDirectory()) { r.writeHead(404); return r.end(); }
  r.writeHead(200, { 'Content-Type': tipos[path.extname(f)] || 'application/octet-stream' }); r.end(fs.readFileSync(f)); });

const setor = (a) => flash.slice(a, a + 0x1000), igual = (x, y) => x.length === y.length && x.every((v, i) => v === y[i]);
// 09/12: em vez de esperas fixas (waitForTimeout: a documentação do Playwright diz que deixam o teste instável), espera a
// condição no pedal falso (lado Node) até `ms`; se não chegar, segue e o conf() seguinte falha com a mensagem certa.
const esperarNo = async (cond, ms = 10000) => { const fim = Date.now() + ms; while (!cond() && Date.now() < fim) await new Promise((r) => setTimeout(r, 20)); };
const live1315 = () => [13, 14, 15].map((o) => ram.get(ramAddr(P.ESTADO.live + o)) || 0);
// janela de observação: espera fixa DE PROPÓSITO, só para provar que algo NÃO acontece (ex.: nenhum quadro enviado)
const observar = (pagina, ms) => pagina.waitForTimeout(ms);
const statusEh = (txt) => (document.querySelector('#status') || {}).textContent === txt;
function wav(arquivo) { const n = 512, b = Buffer.alloc(44 + n * 2); b.write('RIFF', 0); b.writeUInt32LE(36 + n * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22); b.writeUInt32LE(48000, 24); b.writeUInt32LE(96000, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(n * 2, 40);
  for (let i = 0; i < n; i++) b.writeInt16LE(Math.round(20000 * Math.exp(-i / 40) * Math.cos(i * 0.3)), 44 + i * 2); fs.writeFileSync(arquivo, b); return arquivo; }

(async () => {
  await new Promise((s) => srv.listen(0, '127.0.0.1', s)); const porta = srv.address().port;
  let navegador; try { navegador = await chromium.launch(); } catch (e) { console.log('PULADA: Chromium não abriu (' + e.message.split('\n')[0] + ')'); srv.close(); process.exit(3); }
  const pg = await navegador.newPage({ viewport: { width: 1280, height: 900 }, acceptDownloads: true }); const erros = [];
  pg.on('pageerror', (e) => erros.push(e.message)); pg.on('console', (m) => { if (m.type() === 'error' && !/fonts\.googleapis\.com|fonts\.gstatic\.com/.test(m.location().url || '')) erros.push(m.text()); }); /* a fonte externa não carrega sem internet: não é erro do Studio */
  await pg.exposeFunction('pedalFalso', (bytes) => pedal(bytes));
  await pg.addInitScript(() => {
    const entrada = { id: 'in', name: 'USB-Midi falso', onmidimessage: null }, saida = { id: 'out', name: 'USB-Midi falso',
      send(d) { window.pedalFalso(Array.from(d)).then((r) => { if (r && entrada.onmidimessage) entrada.onmidimessage({ data: Uint8Array.from(r) }); }); } };
    navigator.requestMIDIAccess = async () => ({ inputs: new Map([['in', entrada]]), outputs: new Map([['out', saida]]), onstatechange: null });
  });
  const dlg = pg.locator('#dlg'), frase = async () => (await pg.locator('#dlgFraseTxt').textContent()).trim();
  const esperarLivre = () => pg.waitForFunction(() => !window.__studio.ocupado, null, { timeout: 120000 });
  const digitarEConfirmar = async () => { await pg.fill('#dlgInput', await frase()); await pg.click('#dlgYes'); };
  try {
    await pg.goto(`http://127.0.0.1:${porta}/studio.html`); /* 8/12: conecta sozinho ao abrir, sem botão */
    await pg.waitForFunction(() => window.__studio.conectado(), null, { timeout: 30000 }); await esperarLivre();
    conf(await pg.evaluate(() => window.__studio.conectado()) && !(await pg.locator('#btnConnect').isVisible()), 'conecta sozinho no pedal falso (sem botão) e lê amps e IRs');
    await pg.click('#btnMenu'); conf(await pg.locator('#btnRestore').isVisible(), '(1) menu tem "Voltar ao estado da conexão" com o pedal conectado'); await pg.keyboard.press('Escape'); if (await pg.locator('#cfgMenu').isVisible()) await pg.click('#btnMenu');

    // ---- (2) importar IR: confirmação antes de gravar ----
    const slot = await pg.evaluate(() => window.__studio.state.irSel), aIr = 0x69000 + slot * 0x1000, irOriginal = setor(aIr);
    await pg.getByText('IR CAB', { exact: true }).click();
    const w = wav(path.join(TMP, 'teste-ir.wav'));
    await pg.locator('#editor input[type=file]').setInputFiles(w); await dlg.waitFor({ state: 'visible' });
    conf(/Gravar IR no slot/.test(await pg.locator('#dlgTitle').textContent()), '(2) importar IR abre a confirmação antes de gravar');
    await pg.click('#dlgNo'); await dlg.waitFor({ state: 'hidden' }); await pg.locator('#toast', { hasText: 'Cancelado' }).waitFor({ state: 'visible' }); await esperarLivre();
    conf(igual(setor(aIr), irOriginal) && !ops.length, '(2) cancelar a importação: nada apagado nem gravado');
    const dl1 = pg.waitForEvent('download');
    await pg.locator('#editor input[type=file]').setInputFiles(w); await dlg.waitFor({ state: 'visible' }); await pg.click('#dlgYes');
    const copia = await dl1; const copiaArq = path.join(TMP, 'antes_ir.bin'); await copia.saveAs(copiaArq);
    await pg.waitForFunction(() => { const s = window.__studio; return s.irs[s.state.irSel].estado !== 'salvando'; }, null, { timeout: 60000 }); await esperarLivre();
    conf(!igual(setor(aIr), irOriginal) && ops.some(([o, a]) => o === 'apagar' && a === aIr), '(2) confirmando, o IR é gravado no slot');
    conf(igual(Uint8Array.from(fs.readFileSync(copiaArq)), irOriginal), '(2) a cópia baixada antes = IR que estava no slot');

    // ---- (1) voltar ao IR anterior (frase digitada) ----
    const voltarIr = pg.getByRole('button', { name: 'Voltar ao IR anterior' });
    conf(await voltarIr.isVisible(), '(1) botão "Voltar ao IR anterior" aparece depois de gravar');
    if (process.env.CUBE_TESTE_FOTOS) { await voltarIr.scrollIntoViewIfNeeded(); await pg.screenshot({ path: path.join(process.env.CUBE_TESTE_FOTOS, 'studio-recuperacao-ir.png') }); } // foto opcional
    await voltarIr.click(); await dlg.waitFor({ state: 'visible' });
    conf(/^GRAVAR IR \d$/.test(await frase()) && await pg.locator('#dlgYes').isDisabled(), '(1) voltar ao IR anterior exige a frase digitada (botão travado sem ela)');
    await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aIr), irOriginal), '(1) "Voltar ao IR anterior": slot = IR original, byte a byte');

    // ---- (1) gravar arquivo de setor (IR): grava de volta o IR importado e depois a cópia antes_ ----
    const ch1 = pg.waitForEvent('filechooser'); await pg.getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch1).setFiles(path.join(TMP, 'teste-ir.wav'));
    await pg.locator('#toast', { hasText: 'não é um setor de IR' }).waitFor({ state: 'visible' }); conf(!(await dlg.isVisible()), '(1) arquivo que não é setor de IR é recusado sem abrir a gravação');
    const outro = Uint8Array.from(irOriginal); outro[100] ^= 0x01; const outroArq = path.join(TMP, 'setor-ir-teste.bin'); fs.writeFileSync(outroArq, outro);
    const ch2 = pg.waitForEvent('filechooser'); await pg.getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch2).setFiles(outroArq);
    await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aIr), outro), '(1) "Gravar arquivo de setor…" (IR) grava o arquivo, conferido byte a byte');
    const ch3 = pg.waitForEvent('filechooser'); await pg.getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch3).setFiles(copiaArq);
    await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aIr), irOriginal), '(1) a cópia antes_ir….bin volta pelo "Gravar arquivo de setor…"');

    // ---- (1) voltar ao estado da conexão (presets) ----
    await pg.evaluate(() => { const s = window.__studio; s.setP('gain', s.cur().gain === 0 ? 1 : 0); }); await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes'); await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(!igual(banco, BANCO0), 'preset salvo diferente do estado da conexão');
    await pg.click('#btnMenu'); await pg.click('#btnRestore'); await dlg.waitFor({ state: 'visible' }); conf(await frase() === 'GRAVAR presets', '(1) "Voltar ao estado da conexão" exige a frase digitada');
    await digitarEConfirmar(); await esperarLivre();
    conf(igual(banco, BANCO0), '(1) "Voltar ao estado da conexão": banco = o lido ao conectar');

    // ---- (4) Slot 1 (TYPE 1 = Twin Reverb): painel 6 knobs, LIVE bytes 13-15 e salvar preset com 16 bytes ----
    await pg.getByText('AMP / Drive', { exact: true }).click();
    await pg.evaluate(() => { window.__studio.setP('type', 0); window.__studio.render(); });
    const bassDial = pg.locator('#editor .dial[aria-label="Bass"]');
    const midDial = pg.locator('#editor .dial[aria-label="Mid"]');
    const masterDial = pg.locator('#editor .dial[aria-label="Master"]');
    conf(await bassDial.isVisible() && await midDial.isVisible() && await masterDial.isVisible() && !(await pg.locator('#editor .dial[aria-label="Range"]').count()),
      '(4) slot 1 mostra painel Twin Reverb (Bass/Mid/Master) sem Range de fábrica');
    await bassDial.focus(); await pg.keyboard.press('ArrowUp'); await esperarNo(() => P.decodeTwinBytes(live1315()).bass4 === 9);
    await pg.click('#editor [data-k="twin-banda"]'); await pg.locator('#editor [data-k="twin-banda"] + .pop button', { hasText: 'Presence' }).click();
    await esperarNo(() => P.decodeTwinBytes(live1315()).banda === 3 && (ram.get(ramAddr(P.ESTADO.live + 2)) || 0) === 8);
    const live13_15 = [13, 14, 15].map((o) => ram.get(ramAddr(P.ESTADO.live + o)) || 0);
    const decRam = P.decodeTwinBytes(live13_15);
    conf(decRam.ativo && decRam.bass4 === 9 && decRam.banda === 3 && (ram.get(ramAddr(P.ESTADO.live + 2)) || 0) === 8,
      '(4) LIVE slot 1 grava bytes 13-15 na RAM (Bass=9, Tone=Presence) e sincroniza LIVE[2]');
    await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes');
    await dlg.waitFor({ state: 'visible' });
    const dlgTxt = await pg.locator('#dlgText').textContent();
    conf(/A\.twin \(bytes 13-15\)/.test(dlgTxt), '(4) janela de confirmação lista mudança em bytes 13-15');
    await digitarEConfirmar(); await esperarLivre();
    const regIdx = ultimoRegistro(), logRec = Array.from(flash.slice(REG + regIdx * 64, REG + regIdx * 64 + 16));
    const decReg = P.decodeTwinBytes(logRec.slice(13, 16));
    conf(banco[0] === 0 && decReg.ativo && decReg.bass4 === 9 && decReg.banda === 3,
      '(4) "Salvar no preset…" grava todos os 16 bytes do Twin no banco e no registro 0x72000');

    // ---- (5) TYPE 2..9 com EQ 4 bandas (LIVE bytes 13-15 e salvar preset A.eq4) ----
    await pg.evaluate(() => { window.__studio.setP('type', 1); window.__studio.render(); }); await esperarLivre();
    const eqHerdado = P.decodeEq4Bytes([13, 14, 15].map((o) => ram.get(ramAddr(P.ESTADO.live + o)) || 0));
    conf(eqHerdado.ativo && eqHerdado.bass4 === 9 && eqHerdado.banda === 3,
      '(5) trocar do TYPE 1 (Twin) para o TYPE 2 mantém os controles comuns (Bass=9, Tone=Presence): o ajuste vale para todos os amps');
    const midEq = pg.locator('#editor .dial[aria-label="Mid"]');
    const gainEq = pg.locator('#editor .dial[aria-label="Gain"]');
    const bassEq = pg.locator('#editor .dial[aria-label="Bass"]');
    const trebleEq = pg.locator('#editor .dial[aria-label="Treble"]');
    const presEq = pg.locator('#editor .dial[aria-label="Presence"]');
    const mstEq = pg.locator('#editor .dial[aria-label="Master"]');
    const semFab = !(await pg.locator('#editor .dial[aria-label="Range"], #editor .dial[aria-label="Nível"], #editor .dial[aria-label="Mix"], #editor .dial[aria-label="Comp"]').count()) &&
      !(await pg.getByRole('button', { name: 'Voltar ao amp anterior' }).count());
    conf(await gainEq.isVisible() && await bassEq.isVisible() && await midEq.isVisible() && await trebleEq.isVisible() && await presEq.isVisible() && await mstEq.isVisible() && semFab,
      '(5) TYPE 2 mostra apenas os 6 controles (Gain, Bass, Mid, Treble, Presence, Master) sem Range/Nível/Mix/Comp/Curva');
    await midEq.focus(); await pg.keyboard.press('ArrowUp'); await esperarNo(() => P.decodeEq4Bytes(live1315()).mid4 === 9);
    await pg.click('#editor [data-k="eq4-banda"]'); await pg.locator('#editor [data-k="eq4-banda"] + .pop button', { hasText: 'Mid', hasNotText: 'Middle' }).click();
    await esperarNo(() => P.decodeEq4Bytes(live1315()).banda === 1 && (ram.get(ramAddr(P.ESTADO.live + 2)) || 0) === 9);
    const eqRam = P.decodeEq4Bytes([13, 14, 15].map((o) => ram.get(ramAddr(P.ESTADO.live + o)) || 0));
    conf(eqRam.ativo && eqRam.mid4 === 9 && eqRam.bass4 === 9 && eqRam.banda === 1 && (ram.get(ramAddr(P.ESTADO.live + 2)) || 0) === 9,
      '(5) LIVE TYPE 2 grava EQ4 bytes 13-15 na RAM (Mid=9 sobre o ajuste comum, Tone=Mid) e sincroniza LIVE[2]');
    await mstEq.focus(); await pg.keyboard.press('ArrowUp'); await esperarNo(() => P.decodeEq4Bytes(live1315()).master4 === 9);
    const eqMst = P.decodeEq4Bytes([13, 14, 15].map((o) => ram.get(ramAddr(P.ESTADO.live + o)) || 0));
    conf(eqMst.ativo && eqMst.master4 === 9 && eqMst.mid4 === 9 && eqMst.banda === 1,
      '(5) LIVE TYPE 2 grava o Master (+1,1 dB) nos bytes 13-15 sem mexer no EQ nem na banda do Tone');
    await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes');
    await dlg.waitFor({ state: 'visible' });
    conf(/A\.eq4 \(bytes 13-15\)/.test(await pg.locator('#dlgText').textContent()), '(5) janela de confirmação lista A.eq4 (bytes 13-15)');
    await digitarEConfirmar(); await esperarLivre();
    const logEq = Array.from(flash.slice(REG + ultimoRegistro() * 64, REG + ultimoRegistro() * 64 + 16));
    const decEqReg = P.decodeEq4Bytes(logEq.slice(13, 16));
    conf(banco[0] === 1 && decEqReg.ativo && decEqReg.mid4 === 9 && decEqReg.banda === 1 && decEqReg.master4 === 9,
      '(5) "Salvar no preset…" grava todos os 16 bytes do EQ4 no banco e em 0x72000');

    // ---- (6) Volume Master (MV01 em 0x80BF40): bloqueado sem MV01, editavel em LIVE e PRESET com MV01 ----
    conf(await pg.locator('#masterKnob.mestre').count() === 1, '(6) sem MV01, #masterKnob permanece bloqueado (.mestre)');
    const mvBytes = [0x31, 0x30, 0x56, 0x4d, 127, 0, 0, 0, 0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00];
    mvBytes.forEach((b, idx) => ram.set(ramAddr(0x80bf40 + idx), b));
    await pg.locator('#masterKnob:not(.mestre)').waitFor({ timeout: 5000 });
    await pg.locator('#masterKnob .dial').focus();
    await pg.keyboard.press('ArrowDown');
    await esperarNo(() => ram.get(ramAddr(0x80bf44)) === 126);
    conf(ram.get(ramAddr(0x80bf44)) === 126 && !(await pg.locator('#btnSave').textContent()).includes('●'),
      '(6) com MV01 em LIVE, #masterKnob grava 1 B em 0x80BF44 (=126) sem sujar btnSave');
    ram.set(ramAddr(P.ESTADO.modo), 1);
    await pg.locator('#modeSel [data-k="mpreset"][aria-checked="true"]').waitFor({ timeout: 5000 });
    await pg.locator('#masterKnob .dial').focus();
    await pg.keyboard.press('ArrowDown');
    await esperarNo(() => ram.get(ramAddr(0x80bf44)) === 125);
    conf(ram.get(ramAddr(0x80bf44)) === 125 && !(await pg.locator('#btnSave').textContent()).includes('●'),
      '(6) com MV01 em PRESET, #masterKnob continua editavel via mem 4 (=125)');

    // ---- (7) Cube Baby Plus 2.0: autodetecção, cadeia livre, #stereoWarn e painéis Amp/Mod/Delay/Reverb ----
    await pg.evaluate(() => window.__studio.desconectar()); // desconecta legado
    await pg.waitForFunction(() => !window.__studio.conectado(), null, { timeout: 5000 });
    [0x31, 0x30, 0x56, 0x4d, 127, 0, 0, 0, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00].forEach((b, i) => ram.set(ramAddr(0x80bf40 + i), b));
    const hBuf = new Uint8Array(32), hDv = new DataView(hBuf.buffer);
    hDv.setUint32(0, P.CB2_CTRL.magic, true); hDv.setUint32(4, P.CB2_CTRL.versao, true);
    hBuf[9] = 2; hBuf[13] = 1; hDv.setUint16(20, 420, true); hDv.setUint16(22, 380, true); hDv.setUint32(28, 1, true);
    hBuf.forEach((b, i) => ram.set(ramAddr(P.CB2_CTRL.base + i), b));
    Array.from(P.encodeCb2Preset(P.cb2DefaultPreset(0))).forEach((b, i) => ram.set(ramAddr(P.CB2_CTRL.live + i), b));
    for (let s = 0; s < 3; s++) Array.from(P.encodeCb2Preset(P.cb2DefaultPreset(s))).forEach((b, i) => ram.set(ramAddr(P.CB2_CTRL.banco + s * 64 + i), b));
    ram.set(ramAddr(P.ESTADO.modo), 0);
    await pg.evaluate(() => window.__studio.conectarAuto());
    await pg.waitForFunction(() => window.__studio.conectado() && !window.__studio.ocupado && window.__studio.state.cb2Ativo, null, { timeout: 120000 });
    conf(await pg.evaluate(() => window.__studio.state.cb2Ativo && window.__studio.state.cb2Header.suportado), '(7) reconecta e ativa Cube Baby Plus 2.0');
    await pg.evaluate(() => { window.__studio.reordenarBloco(2, 0); });
    conf(await pg.locator('#stereoWarn').isVisible(), '(7) mover Mod estéreo antes do Amp exibe #stereoWarn');
    await pg.getByText('REVERB', { exact: true }).click();
    conf(await pg.locator('#editor .dial[aria-label="Modulação"]').isVisible() && await pg.locator('#btnRevStereo').isVisible(),
      '(7) painel Reverb CB2 exibe controle de Modulação e Mono/Estéreo');

    // ---- (8) conexão automática (8/12): plugar e desplugar com a página já aberta, sem botão ----
    {
      let mudo = false, quadros = 0;
      const pg2 = await navegador.newPage({ viewport: { width: 1280, height: 720 } });
      pg2.on('pageerror', (e) => erros.push(e.message));
      await pg2.exposeFunction('pedalFalso2', (bytes) => { quadros++; return mudo ? null : pedal(bytes); });
      await pg2.addInitScript(() => {
        const entrada = { id: 'in', name: 'USB-Midi falso', type: 'input', state: 'connected', onmidimessage: null }, saida = { id: 'out', name: 'USB-Midi falso', type: 'output', state: 'connected',
          send(d) { window.pedalFalso2(Array.from(d)).then((r) => { if (r && entrada.onmidimessage) entrada.onmidimessage({ data: Uint8Array.from(r) }); }); } };
        const acc = { inputs: new Map(), outputs: new Map(), onstatechange: null };
        const avisar = (p, st) => { p.state = st; if (acc.onstatechange) acc.onstatechange({ port: p }); };
        window.__fake = {
          plugar: async () => { acc.inputs.set('in', entrada); avisar(entrada, 'connected'); await new Promise((r) => setTimeout(r, 100)); acc.outputs.set('out', saida); avisar(saida, 'connected'); },
          desplugar: () => { acc.inputs.delete('in'); acc.outputs.delete('out'); avisar(entrada, 'disconnected'); avisar(saida, 'disconnected'); } };
        navigator.requestMIDIAccess = async () => acc;
      });
      await pg2.goto(`http://127.0.0.1:${porta}/studio.html`); await pg2.waitForFunction(statusEh, 'Sem pedal', { timeout: 10000 }); await observar(pg2, 1500);
      conf(quadros === 0 && (await pg2.locator('#status').textContent()) === 'Sem pedal' && !(await pg2.locator('#btnConnect').isVisible()),
        '(8) sem pedal ao abrir: "Sem pedal", nenhum quadro enviado, sem botão');
      await pg2.evaluate(() => window.__fake.plugar());
      await pg2.waitForFunction(() => window.__studio.conectado() && !window.__studio.ocupado, null, { timeout: 60000 });
      conf(await pg2.evaluate(() => window.__studio.state.origem === 'pedal'), '(8) plugar com a página aberta: conecta sozinho e lê amps/IRs');
      await pg2.evaluate(() => window.__fake.desplugar()); await pg2.waitForFunction((t) => !window.__studio.conectado() && (document.querySelector('#status') || {}).textContent === t, 'Sem pedal', { timeout: 10000 });
      const q0 = quadros; await observar(pg2, 1500);
      conf(!(await pg2.evaluate(() => window.__studio.conectado())) && (await pg2.locator('#status').textContent()) === 'Sem pedal' && quadros === q0,
        '(8) desplugar: "Sem pedal" e a leitura periódica para');
      await pg2.evaluate(() => window.__fake.plugar());
      await pg2.waitForFunction(() => window.__studio.conectado(), null, { timeout: 30000 });
      conf(true, '(8) plugar de novo: reconecta sozinho');
      await pg2.waitForFunction(() => !window.__studio.ocupado, null, { timeout: 120000 });
      await pg2.evaluate(() => window.__fake.desplugar()); await pg2.waitForFunction(() => !window.__studio.conectado(), null, { timeout: 10000 });
      mudo = true; const q1 = quadros, tPlug = Date.now();
      await pg2.evaluate(() => window.__fake.plugar()); await pg2.waitForFunction(statusEh, 'Pedal não conectou', { timeout: 30000 });
      await observar(pg2, Math.max(0, 6000 - (Date.now() - tPlug))); /* completa 6 s desde o plugar: nenhuma 2ª tentativa */
      conf(quadros - q1 === 1 && (await pg2.locator('#status').textContent()) === 'Pedal não conectou' && await pg2.locator('#btnConnect').isVisible(),
        `(8) pedal que não responde: 1 só tentativa (${quadros - q1} quadros em 6 s), "Pedal não conectou" e "Tentar de novo" visível`);
      mudo = false; await pg2.click('#btnConnect');
      await pg2.waitForFunction(() => window.__studio.conectado() && (document.querySelector('#status').textContent || '').startsWith('Conectado'), null, { timeout: 30000 });
      conf(!(await pg2.locator('#btnConnect').isVisible()), '(8) "Tentar de novo" conecta e o botão some');
      await pg2.waitForFunction(() => !window.__studio.ocupado, null, { timeout: 120000 }); await pg2.close();
    }

    conf(igual(flash.slice(0, 0x60000), FLASH0.slice(0, 0x60000)), 'nada foi escrito abaixo de 0x60000 (área de código)');
    conf(!erros.length, 'console do navegador sem erros' + (erros.length ? ': ' + erros.slice(0, 3).join(' | ') : ''));
  } catch (e) { conf(false, 'erro no teste: ' + e.message.split('\n')[0]); }
  await navegador.close(); srv.close();
  console.log(falhas ? `${falhas} falhas` : 'todos OK'); process.exit(falhas ? 1 : 0);
})();
