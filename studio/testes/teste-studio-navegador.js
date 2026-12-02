// Teste do Studio num navegador de verdade (Chromium do Playwright) com um PEDAL FALSO: nenhum pedal é acessado.
// O pedal falso roda no Node com o protocolo.js real; a flash dele é uma cópia em memória do backup firmware-original
// (backup/rom-modo-c-studio-20261129-183939, só lido). Confere os fluxos de gravação mudados em 01/12:
//  (1) recuperação: "Voltar ao IR anterior", "Gravar arquivo de setor…" (IR e amp), "Voltar ao amp anterior", "Voltar ao estado da conexão";
//  (2) importar IR pede confirmação antes de gravar (cancelar = nada gravado);
//  (3) "Salvar no preset…": a confirmação digitada lista o amp/IR que também vão para a flash, inclusive com o preset igual.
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
function wav(arquivo) { const n = 512, b = Buffer.alloc(44 + n * 2); b.write('RIFF', 0); b.writeUInt32LE(36 + n * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22); b.writeUInt32LE(48000, 24); b.writeUInt32LE(96000, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(n * 2, 40);
  for (let i = 0; i < n; i++) b.writeInt16LE(Math.round(20000 * Math.exp(-i / 40) * Math.cos(i * 0.3)), 44 + i * 2); fs.writeFileSync(arquivo, b); return arquivo; }

(async () => {
  await new Promise((s) => srv.listen(0, '127.0.0.1', s)); const porta = srv.address().port;
  let navegador; try { navegador = await chromium.launch(); } catch (e) { console.log('PULADA: Chromium não abriu (' + e.message.split('\n')[0] + ')'); srv.close(); process.exit(3); }
  const pg = await navegador.newPage({ viewport: { width: 1280, height: 900 }, acceptDownloads: true }); const erros = [];
  pg.on('pageerror', (e) => erros.push(e.message)); pg.on('console', (m) => { if (m.type() === 'error') erros.push(m.text()); });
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
    await pg.goto(`http://127.0.0.1:${porta}/studio.html`); await pg.click('#btnConnect'); await esperarLivre();
    conf(await pg.evaluate(() => window.__studio.conectado()), 'conecta no pedal falso e lê amps e IRs');
    await pg.click('#btnMenu'); conf(await pg.locator('#btnRestore').isVisible(), '(1) menu tem "Voltar ao estado da conexão" com o pedal conectado'); await pg.keyboard.press('Escape'); if (await pg.locator('#cfgMenu').isVisible()) await pg.click('#btnMenu');

    // ---- (2) importar IR: confirmação antes de gravar ----
    const slot = await pg.evaluate(() => window.__studio.state.irSel), aIr = 0x69000 + slot * 0x1000, irOriginal = setor(aIr);
    await pg.getByText('IR CAB', { exact: true }).click();
    const w = wav(path.join(TMP, 'teste-ir.wav'));
    await pg.locator('#editor input[type=file]').setInputFiles(w); await dlg.waitFor({ state: 'visible' });
    conf(/Gravar IR no slot/.test(await pg.locator('#dlgTitle').textContent()), '(2) importar IR abre a confirmação antes de gravar');
    await pg.click('#dlgNo'); await pg.waitForTimeout(500);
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
    await pg.waitForTimeout(400); conf(!(await dlg.isVisible()), '(1) arquivo que não é setor de IR é recusado sem abrir a gravação');
    const outro = Uint8Array.from(irOriginal); outro[100] ^= 0x01; const outroArq = path.join(TMP, 'setor-ir-teste.bin'); fs.writeFileSync(outroArq, outro);
    const ch2 = pg.waitForEvent('filechooser'); await pg.getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch2).setFiles(outroArq);
    await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aIr), outro), '(1) "Gravar arquivo de setor…" (IR) grava o arquivo, conferido byte a byte');
    const ch3 = pg.waitForEvent('filechooser'); await pg.getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch3).setFiles(copiaArq);
    await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aIr), irOriginal), '(1) a cópia antes_ir….bin volta pelo "Gravar arquivo de setor…"');

    // ---- (3) salvar no preset com amp alterado: a frase cobre o amp ----
    await pg.getByText('AMP / Drive', { exact: true }).click(); await esperarLivre();
    const tipo = await pg.evaluate(() => window.__studio.cur().type), aAmp = 0x60000 + tipo * 0x1000, ampOriginal = setor(aAmp);
    await pg.evaluate((t) => { const s = window.__studio, ed = s.ampEd[t]; ed.v.nivel = (ed.v.nivel || 0) - 6; s.marcarAmpRam(t); }, tipo);
    await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes');
    await dlg.waitFor({ state: 'visible' }); const texto = await pg.locator('#dlgText').textContent();
    conf(/Também grava na flash/.test(texto) && texto.includes(`amp TYPE ${tipo + 1}`), '(3) preset igual + amp alterado: a confirmação lista o amp');
    conf(/^GRAVAR preset [ABC]$/.test(await frase()), '(3) e pede a frase digitada');
    await pg.click('#dlgNo'); await pg.waitForTimeout(500);
    conf(igual(setor(aAmp), ampOriginal) && !ops.some(([o, a]) => o === 'apagar' && a === aAmp), '(3) cancelar: o amp não é gravado');
    await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes'); await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar();
    await pg.waitForFunction((t) => { const e = window.__studio.ampEd[t]; return e && e.estado !== 'salvando' && e.estado !== 'ram'; }, tipo, { timeout: 60000 }); await esperarLivre();
    conf(!igual(setor(aAmp), ampOriginal), '(3) confirmando, o amp é gravado');
    // preset diferente + amp alterado: a mesma janela da frase mostra os presets e o amp
    await pg.evaluate((t) => { const s = window.__studio, ed = s.ampEd[t]; ed.v.nivel = (ed.v.nivel || 0) - 6; s.marcarAmpRam(t); s.setP('gain', s.cur().gain === 0 ? 1 : 0); }, tipo);
    await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes'); await dlg.waitFor({ state: 'visible' });
    const t2 = await pg.locator('#dlgText').textContent();
    conf(/Também grava na flash/.test(t2) && t2.includes(`amp TYPE ${tipo + 1}`) && /Mudanças nos presets salvos/.test(t2), '(3) preset diferente + amp alterado: presets e amp na mesma confirmação');
    await pg.click('#dlgNo'); await pg.waitForTimeout(300);

    // ---- (1) voltar ao amp anterior e gravar arquivo de setor (amp) ----
    const voltarAmp = pg.getByRole('button', { name: 'Voltar ao amp anterior' });
    conf(await voltarAmp.isVisible(), '(1) botão "Voltar ao amp anterior" aparece depois de gravar o amp');
    await voltarAmp.click(); await dlg.waitFor({ state: 'visible' }); conf(/^GRAVAR amp \d$/.test(await frase()), '(1) voltar ao amp anterior exige a frase digitada');
    await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aAmp), ampOriginal), '(1) "Voltar ao amp anterior": TYPE = amp original, byte a byte');
    const amp2 = Uint8Array.from(ampOriginal); amp2[0x5e7] ^= 0x01; const amp2Arq = path.join(TMP, 'setor-amp-teste.bin'); fs.writeFileSync(amp2Arq, amp2);
    const ch4 = pg.waitForEvent('filechooser'); await pg.locator('.recup').getByRole('button', { name: 'Gravar arquivo de setor…' }).click(); (await ch4).setFiles(amp2Arq);
    await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(igual(setor(aAmp), amp2), '(1) "Gravar arquivo de setor…" (amp) grava o arquivo, conferido byte a byte');

    // ---- (1) voltar ao estado da conexão (presets) ----
    await pg.evaluate(() => { const s = window.__studio; s.setP('gain', s.cur().gain === 0 ? 1 : 0); }); await pg.click('#btnSave'); await pg.locator('#saveDlg').waitFor({ state: 'visible' }); await pg.click('#saveYes'); await dlg.waitFor({ state: 'visible' }); await digitarEConfirmar(); await esperarLivre();
    conf(!igual(banco, BANCO0), 'preset salvo diferente do estado da conexão');
    await pg.click('#btnMenu'); await pg.click('#btnRestore'); await dlg.waitFor({ state: 'visible' }); conf(await frase() === 'GRAVAR presets', '(1) "Voltar ao estado da conexão" exige a frase digitada');
    await digitarEConfirmar(); await esperarLivre();
    conf(igual(banco, BANCO0), '(1) "Voltar ao estado da conexão": banco = o lido ao conectar');

    conf(igual(flash.slice(0, 0x60000), FLASH0.slice(0, 0x60000)), 'nada foi escrito abaixo de 0x60000 (área de código)');
    conf(!erros.length, 'console do navegador sem erros' + (erros.length ? ': ' + erros.slice(0, 3).join(' | ') : ''));
  } catch (e) { conf(false, 'erro no teste: ' + e.message.split('\n')[0]); }
  await navegador.close(); srv.close();
  console.log(falhas ? `${falhas} falhas` : 'todos OK'); process.exit(falhas ? 1 : 0);
})();
