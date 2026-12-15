function amostrasIr(b) { return Float32Array.from({ length: 512 }, (_, k) => { const x = P.f32(b, 8 + k * 4); return Number.isFinite(x) ? x : 0; }); }
/* IR lido do pedal vira a "base" dos knobs, com knobs neutros (resultado idêntico ao que já está gravado) */
function baseDoPedal(ir, b) { ir.source = null; ir.fileName = ''; ir.pedalBase = amostrasIr(b); ir.distExata = P.f32(b, 4); ir.distance = Math.round(ir.distExata * 100); ir.lowCut = 20; ir.highCut = 20000; ir.gainDb = 0; ir.trim = false; ir.norm = false; ir.mexeu = false; ir.estado = 'salvo'; }
function readWav(buf) { const v = new DataView(buf), str = (o, n) => String.fromCharCode(...new Uint8Array(buf, o, n));
  if (buf.byteLength < 44 || str(0, 4) !== 'RIFF' || str(8, 4) !== 'WAVE') throw new Error('Arquivo não é um WAV válido.');
  let o = 12, fmt, data; while (o + 8 <= v.byteLength) { const id = str(o, 4), n = v.getUint32(o + 4, true); if (id === 'fmt ') fmt = { o: o + 8, n }; if (id === 'data') data = { o: o + 8, n: Math.min(n, v.byteLength - o - 8) }; o += 8 + n + (n & 1); }
  if (!fmt || !data) throw new Error('WAV sem bloco fmt ou data.');
  let code = v.getUint16(fmt.o, true); const ch = v.getUint16(fmt.o + 2, true), rate = v.getUint32(fmt.o + 4, true), bits = v.getUint16(fmt.o + 14, true);
  if (code === 0xfffe && fmt.n >= 26) code = v.getUint16(fmt.o + 24, true);
  const bytes = bits / 8; if (!ch || !rate || !((code === 1 && [16, 24, 32].includes(bits)) || (code === 3 && bits === 32))) throw new Error(`Formato WAV não suportado (${bits} bits, código ${code}).`);
  const n = Math.min(Math.floor(data.n / (bytes * ch)), rate * 5), x = new Float32Array(n);
  for (let i = 0; i < n; i++) { let s = 0; for (let c = 0; c < ch; c++) { const q = data.o + (i * ch + c) * bytes; let y;
    if (code === 3) y = v.getFloat32(q, true); else if (bits === 16) y = v.getInt16(q, true) / 32768; else if (bits === 32) y = v.getInt32(q, true) / 2147483648; else { let k = v.getUint8(q) | v.getUint8(q + 1) << 8 | v.getUint8(q + 2) << 16; if (k & 0x800000) k -= 0x1000000; y = k / 8388608; }
    s += Number.isFinite(y) ? y : 0; } x[i] = s / ch; }
  if (!n || !x.some((s) => s !== 0)) throw new Error('O WAV está vazio ou em silêncio.');
  return { samples: x, rate, channels: ch, bits }; }
async function to48k(x, rate) { if (rate === 48000) return x; const ctx = new OfflineAudioContext(1, Math.max(1, Math.ceil(x.length * 48000 / rate)), 48000), b = ctx.createBuffer(1, x.length, rate); b.copyToChannel(x, 0);
  const s = ctx.createBufferSource(); s.buffer = b; s.connect(ctx.destination); s.start(); return (await ctx.startRendering()).getChannelData(0).slice(); }
function biquad(x, type, f) { const w = 2 * Math.PI * f / 48000, c = Math.cos(w), a = Math.sin(w) / Math.SQRT2, hp = type === 'hp';
  const b0 = (hp ? 1 + c : 1 - c) / 2, b1 = hp ? -(1 + c) : 1 - c, a0 = 1 + a, a1 = -2 * c, a2 = 1 - a, y = new Float32Array(x.length); let x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  for (let i = 0; i < x.length; i++) { const r = (b0 * x[i] + b1 * x1 + b0 * x2 - a1 * y1 - a2 * y2) / a0; x2 = x1; x1 = x[i]; y2 = y1; y1 = r; y[i] = r; } return y; }
/* knobs aplicados sobre a base (WAV importado ou IR lido do pedal) */
function processIr(ir) {
  const base = ir.source || ir.pedalBase; if (!base) { ir.samples = null; return; }
  let x = base;
  if (ir.trim) { const pk_ = x.reduce((m, s) => Math.max(m, Math.abs(s)), 0); const i = x.findIndex((s) => Math.abs(s) > pk_ * .02); x = x.subarray(Math.max(0, i - 2)); }
  const y = new Float32Array(512); y.set(x.subarray(0, 512)); let z = y;
  if (ir.lowCut > 20) z = biquad(z, 'hp', ir.lowCut); if (ir.highCut < 20000) z = biquad(z, 'lp', ir.highCut);
  if (x.length > 512) for (let i = 0; i < 64; i++) z[448 + i] *= .5 + .5 * Math.cos(Math.PI * (i + 1) / 64);
  const peak = z.reduce((m, s) => Math.max(m, Math.abs(s)), 0); const g = (ir.norm && peak ? 0.95 / peak : 1) * 10 ** (ir.gainDb / 20);
  ir.samples = Float32Array.from(z, (s) => Math.max(-1, Math.min(1, s * g)));
}
const distDe = (ir) => (!ir.source && !ir.mexeuDist && ir.distExata != null) ? ir.distExata : ir.distance / 100;
/* bytes do IR: distance (4) + 512 amostras (2048) = o trecho +4..+0x808 do setor e estado+0x768.. na RAM */
function bytesIr(ir) { const b = new Uint8Array(2052), v = new DataView(b.buffer); v.setFloat32(0, distDe(ir), true); for (let i = 0; i < 512; i++) v.setFloat32(4 + i * 4, ir.samples[i] || 0, true); return Array.from(b); }
/* setor novo = setor atual com distance + amostras trocados (flag e o resto preservados) */
function setorComIr(antes, ir) { const s = antes.slice(), b = bytesIr(ir); for (let i = 0; i < 2052; i++) s[4 + i] = b[i]; for (let i = 0x808; i < 4096; i++) if (antes[i] === 0xff) s[i] = 0; return s; }
/* slot que o pedal está usando agora (LIVE: knob do cab; PRESET: cab do preset ativo) */
function cabAtivo() { const e = state.pedal; if (!e || !conectado()) return 0; if (e.modo === 0) return state.pedalLive ? state.pedalLive.cabinet : 0; if (e.modo === 1) return state.presets[e.preset]?.cabinet || 0; return 0; }
/* ---- ao vivo: RAM do DSP ---- */
let irVivoPend = null, irVivoRodando = false;
function irAoVivo(i) {
  if (!conectado() || cabAtivo() !== i + 1 || !irs[i].samples) return false;
  irVivoPend = { i, bytes: bytesIr(irs[i]) }; if (irVivoRodando) return true; irVivoRodando = true;
  (async () => {
    try { while (irVivoPend) { const { i: s, bytes } = irVivoPend; irVivoPend = null; if (cabAtivo() !== s + 1) continue;
        for (let o = 0; o < bytes.length; o += 64) { const r = await xferVivo(P.irRamWriteRequest(P.IR_RAM.ini + o, bytes.slice(o, o + 64))); if (!P.ackOk(r)) throw new Error('o pedal recusou o IR ao vivo'); if (irVivoPend) break; } } }
    catch (e) { fail(e); } finally { irVivoRodando = false; }
  })();
  return true;
}
/* ---- gravação no slot (sem frase: pedido de Gabriel). Cópia baixada na 1ª gravação do slot nesta sessão. ---- */
/* Pedido de Gabriel (2026-12-01): importar grava direto no slot; knobs = só RAM (se o slot é o que toca), e "SAVE" grava. */
function marcarIrRam(i) { irs[i].ver = (irs[i].ver || 0) + 1; if (irs[i].estado !== 'salvando') irs[i].estado = 'ram'; atualizarBotaoSave(); }
async function salvarIr(i) {
  const ir = irs[i]; if (!conectado() || !ir.samples) return false;
  const ver = ir.ver; ir.estado = 'salvando';
  try {
    await run(async () => {
      /* se a gravação anterior falhou, o setor pode ter ficado pela metade: parte da cópia boa guardada antes de apagar */
      const antes = await lerSetor2x('ir', i), novo = setorComIr(ir.falhou && ir.backup ? ir.backup : antes, ir);
      if (igual(antes, novo)) { ir.falhou = false; return; }
      if (!ir.falhou) ir.backup = antes.slice(); /* cópia boa = setor de antes deste apagar */
      if (!ir.backupBaixado) { baixar(`antes_ir${i + 1}_${carimbo()}.bin`, Uint8Array.from(antes), 'application/octet-stream'); ir.backupBaixado = true; }
      const { quadros } = P.quadrosSetor('ir', i, novo); ir.falhou = true; /* vale até as 2 releituras conferirem */
      const r0 = await xfer(quadros[0].frame, P.isAck, 30000); if (!P.ackOk(r0)) throw new Error('apagar recusado');
      for (let k = 1; k < quadros.length; k++) { const r = await xfer(quadros[k].frame, P.isAck, 10000); if (!P.ackOk(r)) throw new Error(quadros[k].desc + ' recusado'); }
      const d1 = await ler(0, P.setorAlvo('ir', i), P.SETOR), d2 = await ler(0, P.setorAlvo('ir', i), P.SETOR);
      if (!(igual(d1, novo) && igual(d2, novo))) throw new Error('as releituras não batem');
      ir.falhou = false; state.irs[i] = d1.slice(0, P.MAP.irLen); mon('info', null, `IR ${i + 1}: GRAVADO E CONFERIDO (2 releituras)`);
    });
    ir.estado = ir.ver === ver ? 'salvo' : 'ram'; atualizarBotaoSave(); return true;
  } catch (e) { ir.estado = 'erro'; atualizarBotaoSave(); fail(new Error(`IR ${i + 1} não foi gravado: ${e.message}. Não desligue o pedal; use "SAVE" ou importe de novo. A cópia do setor anterior foi baixada (antes_….bin).`)); return false; }
}
/* knob/opção mudou: refaz o IR e manda ao vivo (só RAM) */
function irMudou(i, campo) { const ir = irs[i]; if (campo === 'distance') ir.mexeuDist = true; ir.mexeu = true; processIr(ir); if (conectado()) { irAoVivo(i); marcarIrRam(i); } }
function fit(cv) { const W = cv.clientWidth || 600, H = cv.clientHeight || 120, d = window.devicePixelRatio || 1, g = cv.getContext('2d'); cv.width = W * d; cv.height = H * d; g.setTransform(d, 0, 0, d, 0, 0); return { g, W, H }; }
function drawWave(cv, x) { const { g, W, H } = fit(cv); g.strokeStyle = '#262c35'; g.beginPath(); g.moveTo(0, H / 2); g.lineTo(W, H / 2); g.stroke();
  if (!x) return; const m = x.reduce((a, s) => Math.max(a, Math.abs(s)), 1e-9); g.strokeStyle = '#ee6f5b'; g.lineWidth = 1.5; g.beginPath(); x.forEach((s, i) => { const X = i / (x.length - 1) * W, Y = H / 2 - s / m * (H / 2 - 8); i ? g.lineTo(X, Y) : g.moveTo(X, Y); }); g.stroke(); }
function drawResp(cv, x) { const { g, W, H } = fit(cv), X = (f) => Math.log(f / 20) / Math.log(1000) * W;
  g.fillStyle = '#9aa1ad'; g.font = '11px sans-serif'; g.strokeStyle = '#222831'; for (const f of [100, 1000, 10000]) { g.beginPath(); g.moveTo(X(f), 0); g.lineTo(X(f), H); g.stroke(); { const t = f < 1000 ? f + ' Hz' : f / 1000 + ' kHz', tw = g.measureText(t).width; g.fillText(t, Math.min(X(f) + 3, W - tw - 4), H - 4); } }
  if (!x) return; const db = []; for (let p = 0; p < 300; p++) { const f = 20 * 1000 ** (p / 299), w = 2 * Math.PI * f / 48000; let re = 0, im = 0; for (let i = 0; i < x.length; i++) { re += x[i] * Math.cos(w * i); im -= x[i] * Math.sin(w * i); } db.push(10 * Math.log10(re * re + im * im + 1e-12)); }
  const top = Math.max(...db) + 3; g.strokeStyle = '#ffb09f'; g.lineWidth = 2; g.beginPath(); db.forEach((d, p) => { const Y = Math.min(H, (top - d) / 48 * H); p ? g.lineTo(p / 299 * W, Y) : g.moveTo(0, Y); }); g.stroke(); }

function drawCab(e) {
  { const c = usaCb2Ui() ? curCb2().cabSlot : cur().cabinet; if (c) state.irSel = c - 1; } /* 8/12: nome/importar sempre do IR mostrado na lista */
  const i = state.irSel, ir = irs[i], p = cur();
  const wave = el('canvas', { 'aria-label': 'Forma de onda do IR' }), resp = el('canvas', { 'aria-label': 'Resposta de frequência do IR' });
  const refresh = () => { processIr(ir); wave.hidden = resp.hidden = !ir.samples; drawWave(wave, ir.samples); drawResp(resp, ir.samples); };
  const cabAtual = (usaCb2Ui() ? curCb2().cabSlot : p.cabinet) || parked[pidx()].cabinet || i + 1;
  const slots = [dropdown('IR (gabinete)', [[null, state.slotNames.map((n, k) => [k + 1, `${k + 1}. ${n}`, k + 1, n])]], cabAtual, (v) => {
    const n = Number(v); state.irSel = n - 1;
    if (usaCb2Ui()) { const c = curCb2(); c.ativos |= 2; setCb2Param('cabSlot', n, { redrawEditor: true }); if (isPedal() && conectado()) enviarVivo(9, n); }
    else if (isPedal()) setP('cabinet', n);
  }),
    el('label', { class: 'dd' }, el('span', {}, `Nome do slot ${i + 1} (só no editor)`), el('input', { value: state.slotNames[i], maxlength: 40, onchange: (ev) => { state.slotNames[i] = ev.target.value; persist(); render(); } }))];
  /* importar = gravar direto no slot (pedido de Gabriel, 2026-12-01). Continua: lê 2x, baixa a cópia do IR anterior, apaga+grava, relê 2x. */
  const load = async (f) => { if (!f) return; try {
      if (!precisaPedal()) return;
      if (working || ir.estado === 'salvando') return toast('Aguarde a operação atual terminar.', true);
      if (f.size > 20e6) throw new Error('Arquivo grande demais para um IR (máx. 20 MB).'); const w = readWav(await f.arrayBuffer());
      /* confirmação antes de gravar (1/12): evita gravar por um arquivo solto aqui por engano; sem frase digitada, como pedido */
      if (!await ask(`Gravar IR no slot ${i + 1}`, `<p>Arquivo <b>${esc(f.name)}</b> (${w.rate} Hz, ${w.bits} bits).</p><ul><li>Substitui o IR do slot ${i + 1} (${esc(state.slotNames[i])}) na flash do pedal.</li><li>A cópia do IR atual é baixada antes; ela pode voltar por "Voltar ao IR anterior" ou "Gravar arquivo de setor…".</li><li>Depois de gravar, relê 2x e confere. Não desligue o pedal.</li></ul>`, 'Gravar')) { toast('Cancelado. Nada foi enviado.'); return; }
      ir.source = await to48k(w.samples, w.rate); ir.fileName = f.name; ir.trim = true; ir.norm = true; ir.lowCut = 20; ir.highCut = 20000; ir.gainDb = 0; ir.distance = 70; ir.mexeuDist = true; ir.mexeu = true;
      if (!ir.falhou) ir.backupBaixado = false; /* cada importação baixa a cópia do IR que está sendo substituído */
      processIr(ir); irAoVivo(i); marcarIrRam(i); toast(`Gravando o IR no slot ${i + 1}… não desligue o pedal.`);
      if (await salvarIr(i)) { state.slotNames[i] = f.name.replace(/\.wav$/i, '').slice(0, 40); persist(); render(); toast(`IR ${i + 1} gravado no pedal e conferido (2 releituras).`); } else render();
    } catch (err) { fail(err); } };
  const file = el('input', { type: 'file', accept: '.wav,audio/wav', hidden: '', onchange: (ev) => { load(ev.target.files[0]); ev.target.value = ''; } });
  const drop = el('div', { class: 'drop', ondragover: (ev) => { ev.preventDefault(); drop.classList.add('over'); }, ondragleave: () => drop.classList.remove('over'), ondrop: (ev) => { ev.preventDefault(); drop.classList.remove('over'); load(ev.dataTransfer.files[0]); } }, btn('Importar IR', () => file.click()), file);
  const hz = (v) => v >= 1000 ? (v / 1000).toFixed(1) + ' kHz' : v + ' Hz';
  const ik = (key, label, min, max, def, step, fmt) => knob({ label, min, max, step, value: ir[key], def, fmt, onChange: (v) => { ir[key] = v; irMudou(i, key); refresh(); } });
  const check = (key, label) => el('label', {}, el('input', { type: 'checkbox', checked: ir[key] ? '' : false, onchange: (ev) => { ir[key] = ev.target.checked; irMudou(i, key); refresh(); } }), label);
  /* 8/12: recuperação na coluna da esquerda, para o painel caber na tela sem rolagem */
  const recup = el('div', { class: 'recup' }, el('span', { class: 'rl' }, `Recuperação do slot ${i + 1}`),
      ir.backup ? btn('Voltar ao IR anterior', () => { if (!precisaPedal()) return; const b = ir.backup.slice(); busy(async () => { if (await gravarSetor('ir', i, () => b, `Regrava no slot ${i + 1} o IR que estava antes da última gravação nesta sessão.`)) { irAoVivo(i); render(); } }); }, 'small') : null,
      btn('Gravar arquivo de setor…', async () => { if (!precisaPedal()) return; const f = await escolherArquivo('.bin'); if (!f) return; if (f.bytes.length !== 4096 || f.bytes[1] || f.bytes[2] || f.bytes[3] || f.bytes[0] > 1) return toast('Isto não é um setor de IR (4096 B, flag 0 ou 1).', true);
        busy(async () => { if (await gravarSetor('ir', i, () => f.bytes, 'Arquivo: <b>' + esc(f.nome) + '</b> (por exemplo, a cópia antes_ir….bin).')) { irAoVivo(i); render(); } }); }, 'small'));
  e.append(...panel('IR Cab', [...slots, drop, recup], [
    el('div', { class: 'knobs' }, ik('distance', 'Distance', 0, 95, 70, 1, (v) => v + '%'), ik('lowCut', 'Low Cut', 20, 800, 20, 5, (v) => v <= 20 ? 'Off' : hz(v)), ik('highCut', 'High Cut', 2000, 20000, 20000, 100, (v) => v >= 20000 ? 'Off' : hz(v)), ik('gainDb', 'Volume IR', -24, 6, 0, 1, (v) => (v > 0 ? '+' : '') + v + ' dB')),
    el('div', { class: 'row' }, check('trim', 'Cortar silêncio inicial'), check('norm', 'Normalizar pico')),
    el('div', { class: 'curves' }, wave, resp)]));
  refresh();
}
/* ---------- barra superior ---------- */
function setMode(m) { if (state.mode === m) return; toast(conectado() ? `Para ir para ${m === 'pedal' ? 'LIVE' : 'PRESET'}, mude o modo no pedal: o Studio acompanha sozinho.` : 'Conecte o pedal: o Studio segue o modo do pedal.', true); }
let presetVolDragging = false;
let presetVolModo = null;
function drawTop() {
  $('#modeSel').replaceChildren(...[['preset', 'PRESET'], ['pedal', 'LIVE']].map(([m, t]) => el('button', { role: 'radio', 'data-k': 'm' + m, 'aria-checked': String(state.mode === m), onclick: () => setMode(m) }, t)));
  const fora = conectado() && state.pedal && state.pedal.modo !== 0 && state.pedal.modo !== 1;
  $('#modeNote').textContent = fora ? 'O pedal está no afinador ou em outro modo.' : isPedal()
    ? (state.cb2Ativo ? 'LIVE (Plus 2.0): edite cadeia livre, estéreo/mono e parâmetros na hora. "SAVE" grava no banco e na flash 0x5F000.' : 'LIVE: gire os knobs aqui (ou no pedal) e o som muda na hora. "SAVE" guarda este som em A, B ou C.')
    : conectado()
      ? (state.cb2Ativo ? `PRESET ${'ABC'[state.slot]} (Plus 2.0): cadeia livre e parâmetros editáveis na RAM; "SAVE" grava na flash 0x5F000.` : `PRESET ${'ABC'[state.slot]}: o Studio mostra os parâmetros de cada preset. Para editar, ponha o pedal em LIVE.`)
      : '';
  $('#modeNote').classList.toggle('warn', Boolean(fora));
  const btnMono = $('#btnSaidaMono');
  if (btnMono) {
    const mono = Boolean(state.cb2GlobalFlags & 1);
    btnMono.setAttribute('aria-checked', String(mono));
  }
  const ps = $('#presetSel'); ps.hidden = isPedal(); $('#presetName').readOnly = isPedal();
  ps.replaceChildren(...[0, 1, 2].map((i) => el('button', { role: 'radio', 'aria-checked': String(i === state.slot), title: usaCb2Ui() ? (state.cb2Banco[i]?.nome || state.presets[i].name) : state.presets[i].name,
    onclick: () => { state.slot = i; const cab = usaCb2Ui() ? curCb2().cabSlot : cur().cabinet; if (cab) state.irSel = cab - 1; render(); } }, 'ABC'[i])));
  $('#presetName').value = isPedal() ? 'LIVE' : (usaCb2Ui() ? (curCb2().nome || cur().name) : cur().name);
  const modoVol = usaCb2Ui() ? 'cb2' : 'leg';
  const valVol = usaCb2Ui() ? curCb2().presetVol : cur().volume;
  const prevDial = $('#presetKnob .dial');
  if (prevDial && presetVolModo === modoVol) {
    if (!presetVolDragging) prevDial._syncValue(valVol);
  } else {
    const volKnob = usaCb2Ui()
      ? knob({ label: 'Vol. preset', max: 127, value: valVol, def: 100, color: 'var(--ink)', fmt: (v) => pct(v, 127),
        onDrag: (d) => { presetVolDragging = d; },
        onChange: (v) => { setCb2Param('presetVol', v); if (isPedal() && conectado()) enviarVivo(5, v); } })
      : knob({ label: 'Vol. preset', max: 127, value: valVol, def: 100, color: 'var(--ink)', fmt: (v) => pct(v, 127),
        onDrag: (d) => { presetVolDragging = d; },
        onChange: (v) => setP('volume', v) });
    $('#presetKnob').replaceChildren(volKnob);
    presetVolModo = modoVol;
  }
  desenharMaster();
  const bpmTxt = (curCb2().delayBpm || 120) + ' BPM';
  const bb = $('#boardBpm'); if (bb) bb.textContent = bpmTxt;
  const sb = $('#stageBpm'); if (sb) sb.textContent = bpmTxt;
  const sm = $('#stageModal'); if (sm && !sm.hidden) desenharStageGrid();
}
function render() { drawTop(); drawChain(); drawEditor(); }
$('#presetName').oninput = (e) => {
  if (!isPedal()) {
    cur().name = e.target.value;
    if (usaCb2Ui()) {
      curCb2().nome = e.target.value.slice(0, 15);
      if (state.cb2Ativo && conectado()) enviarVivo('cb2Banco', { slot: state.slot, bytes: Array.from(P.encodeCb2Preset(curCb2())) });
    }
    persist();
  }
};
$('#btnConnect').onclick = () => conectarAuto(true);

async function lerCb2BancoRaw(slot) {
  const addr = P.CB2_CTRL.banco + slot * P.CB2_CTRL.presetTam, off = (addr - P.ESTADO.base) >>> 0;
  const m = await xfer(P.cb2ReadBancoRequest(slot), (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 1500);
  return m.content.slice(8, 8 + P.CB2_CTRL.presetTam);
}
async function salvarBancoCb2(dest) {
  const rGlob = await xfer(P.cb2WriteGlobalRequest(state.cb2GlobalFlags), P.isAck, 1500);
  if (!P.ackOk(rGlob)) throw new Error('Escrita do modo global mono/estéreo recusada.');
  for (let s = 0; s < 3; s++) {
    const bytes = Array.from(P.encodeCb2Preset(state.cb2Banco[s]));
    const rb = await xfer(P.cb2WriteBancoRequest(s, bytes), P.isAck, 1500);
    if (!P.ackOk(rb)) throw new Error(`Escrita do preset CB2 ${'ABC'[s]} recusada.`);
  }
  const rc = await xfer(P.cb2SendCmdRequest(1, 0xff), P.isAck, 1500);
  if (!P.ackOk(rc)) throw new Error('Comando de gravação flash CB2 recusado.');
  let hdr = await lerCb2Header();
  for (let t = 0; t < 30 && hdr.cmdStatus === 1; t++) {
    await new Promise((s) => setTimeout(s, 100));
    hdr = await lerCb2Header();
  }
  if (!hdr.suportado || hdr.cmdStatus !== 0 || !hdr.flashOk) {
    throw new Error(`Gravação na flash 0x5F000 falhou (status=${hdr.cmdStatus}, flashOk=${hdr.flashOk}).`);
  }
  for (let s = 0; s < 3; s++) {
    const esp = Array.from(P.encodeCb2Preset(state.cb2Banco[s]));
    const b1 = await lerCb2BancoRaw(s), b2 = await lerCb2BancoRaw(s);
    if (!(igual(b1, esp) && igual(b2, esp))) throw new Error(`A releitura 2x do slot CB2 ${'ABC'[s]} divergiu.`);
  }
  state.cb2Header = hdr;
  mon('info', null, `CB2 gravado na flash 0x5F000 (slot dest ${'ABC'[dest]}, idx ${hdr.flashIdx}, seq ${hdr.flashSeq}) e conferido 2x`);
  return hdr;
}

$('#btnSave').onclick = () => {
  if (working) return toast('Aguarde a operação atual terminar.', true);
  if (!conectado()) return toast('Conecte o pedal para salvar.', true);
  const d = $('#saveDlg'), nm = $('#saveName'); let destino = isPedal() ? 0 : state.slot;
  const montar = () => $('#saveDestBox').replaceChildren(dropdown('Preset de destino', [[null, state.presets.map((q, k) => [k, `Preset ${'ABC'[k]} (${state.cb2Ativo ? (state.cb2Banco[k]?.nome || q.name) : q.name})`])]], destino, (v) => { destino = Number(v); montar(); sync(); $('[data-k=destino]')?.focus(); }, { key: 'destino', redesenhar: false }));
  const sync = () => { const k = destino; nm.value = state.cb2Ativo ? (state.cb2Banco[k]?.nome || state.presets[k].name) : state.presets[k].name; $('#saveYes').textContent = `Salvar no preset ${'ABC'[k]}`;
    const cb = usaCb2Ui() ? (cb2On('cab', curCb2()) ? curCb2().cabSlot : 0) : cur().cabinet, extra = cb && irsSujos().includes(cb - 1) ? [`do IR ${cb}`] : [];
    $('#saveInfo').textContent = `Grava ${isPedal() ? 'o som atual do LIVE' : 'o preset mostrado'} no preset ${'ABC'[k]} do pedal (os outros dois ficam como estão).` + (extra.length ? ` Também grava os ajustes ${extra[0]}, que valem para todos os presets que o usam.` : '') + ' Você confirma digitando na próxima tela.'; };
  montar(); sync(); $('#saveNo').onclick = () => d.close();
  $('#saveYes').onclick = () => { d.close(); const dest = destino, data = { ...cur() }, nome = nm.value.trim() || state.presets[dest].name;
    let ok = false;
    const cb2Copy = state.cb2Ativo ? P.decodeCb2Preset(P.encodeCb2Preset({ ...curCb2(), ordem: P.cb2SanitizeOrder(curCb2().ordem), nome: nome.slice(0, 15) })) : null;
    if (cb2Copy) sincronizarLegadoCb2(cb2Copy, data);
    /* IR que também vai para a flash: entra na MESMA confirmação digitada (1/12) */
    const extra = data.cabinet && irsSujos().includes(data.cabinet - 1) ? [`IR ${data.cabinet} (vale para todos os presets que usam este slot)`] : [];
    const extraHtml = extra.length ? `<p><b>Também grava na flash:</b></p><ul>${extra.map((x) => `<li>${x}</li>`).join('')}</ul>` : '', frase = `GRAVAR preset ${'ABC'[dest]}`;
    busy(async () => { const atual = await ler2x(5, 0, 48, 'presets'); const img = atual.slice();
      const bytes = toBytes(data);
      if (!state.cb2Ativo && data.type === 0) {
        const tw = P.decodeTwinBytes(data.livres);
        if (!tw.ativo) { const b = P.encodeTwinBytes({ ...tw, treble4: data.tone, ativo: true }); bytes[13] = b[0]; bytes[14] = b[1]; bytes[15] = b[2]; }
        const gain10 = isPedal() ? data.gain * (10 / 7) : P.twinGainFromPresetBytes(data.gain, data.tone, tw.ativo);
        const [g1, g2] = P.twinGainToPresetBytes(gain10); bytes[1] = g1; bytes[2] = g2;
      }
      bytes.slice(0, 16).forEach((v, k) => img[dest * 16 + k] = v);
      if (state.cb2Ativo) {
        const r = await gravarBanco(img, `Gravar preset ${'ABC'[dest]} no pedal`, extraHtml + 'Mudanças nos presets salvos:', frase, { avisarIgual: false });
        if (r === false) return;
        if (r === null && !await ask(`Gravar preset ${'ABC'[dest]} (Plus 2.0) no pedal`, `<p>Os 16 bytes principais já estão salvos assim, mas os parâmetros estendidos (cadeia livre, estéreo/mono, EQ e efeitos) serão gravados na flash <code>0x5F000</code>.</p>` + extraHtml, 'Gravar', frase)) { toast('Cancelado. Nada foi enviado.'); return; }
        state.cb2Banco[dest] = cb2Copy;
        await salvarBancoCb2(dest);
        state.presets[dest] = fromBytes(img.slice(dest * 16, dest * 16 + 16), nome);
        persist(); marcarNaoSalvo(false); render(); ok = true; toast(`Preset ${'ABC'[dest]} (Plus 2.0) gravado na flash e conferido 2x.`);
        return;
      }
      const r = await gravarBanco(img, `Gravar preset ${'ABC'[dest]} no pedal`, extraHtml + 'Mudanças nos presets salvos:', frase, { avisarIgual: !extra.length });
      if (r === null) { if (extra.length && !await ask(`Gravar no pedal`, `<p>O preset ${'ABC'[dest]} já está salvo assim.</p>` + extraHtml, 'Gravar', frase)) { toast('Cancelado. Nada foi enviado.'); return; } ok = true; marcarNaoSalvo(false); return; } if (!r) return;
      state.presets[dest].name = nome; persist(); marcarNaoSalvo(false); render(); ok = true; toast(`Preset ${'ABC'[dest]} gravado no pedal e conferido (memória 2x + registro na flash).`); })
      /* depois do preset (fora do busy, que segura a fila): grava o IR que o preset usa, se estiver só na RAM */
      .then(async () => { if (!ok) return;
        if (data.cabinet && irsSujos().includes(data.cabinet - 1) && await salvarIr(data.cabinet - 1)) { drawEditor(); toast(`Preset ${'ABC'[dest]} e IR ${data.cabinet} gravados no pedal e conferidos.`); } }); };
  d.showModal();
};
/* ---------- restaurar de fábrica: presets + 9 amps + 8 IRs (pedido de Gabriel, 2026-12-01) ----------
   Origem = firmware de fábrica (.up). Lê tudo 2x, pede UMA confirmação digitada, baixa UMA cópia (0x60000-0x71000, mesmo formato dos
   dumps do projeto) e grava só os setores diferentes com o mesmo fluxo de gravarSetor. Para na primeira falha; repetir conserta,
   porque o destino vem do .up e não do que está no pedal. */
const SETORES_FABRICA = [...Array.from({ length: 9 }, (_, n) => ['amp', n]), ...Array.from({ length: 8 }, (_, n) => ['ir', n])];
const nomeSetor = ([tipo, n]) => (tipo === 'amp' ? 'amp TYPE ' + (n + 1) : 'IR ' + (n + 1));
async function restaurarFabrica() {
  /* sem o .up, ou com um setor que não parece amp/IR, nada é lido nem gravado */
  const fab = []; for (const [tipo, n] of SETORES_FABRICA) fab.push(await setorFabrica(tipo, n));
  fab.forEach((b, k) => { const [tipo, n] = SETORES_FABRICA[k]; if (b.length !== P.SETOR || (tipo === 'amp' ? !(b[0] === 1 && b[1] === 7) : !(b[0] <= 1 && !b[1] && !b[2] && !b[3]))) throw new Error('O arquivo de firmware não tem o ' + nomeSetor(SETORES_FABRICA[k]) + ' esperado. Nada foi gravado.'); P.quadrosSetor(tipo, n, b); });
  const status = (t) => { $('#status').textContent = t; };
  try {
    const ler17 = async (rodada) => { const out = []; for (let k = 0; k < SETORES_FABRICA.length; k++) { status(`lendo o pedal (${rodada}/2): ${k + 1}/17`); out.push(await ler(0, P.setorAlvo(...SETORES_FABRICA[k]), P.SETOR)); } return out; };
    const atual = await ler17(1), deNovo = await ler17(2);
    if (!atual.every((b, k) => igual(b, deNovo[k]))) throw new Error('As 2 leituras dos amps e IRs diferem; nada foi gravado.');
    const mudar = SETORES_FABRICA.map((_, k) => k).filter((k) => !igual(atual[k], fab[k]));
    const banco = await ler2x(5, 0, 48, 'presets'), salvo = await lerSalvo(), alvoBanco = FABRICA.flat();
    const mudaBanco = !(igual(banco, alvoBanco) && (!salvo || igual(salvo.bytes, alvoBanco)));
    if (!mudar.length && !mudaBanco) { toast('Presets, amps e IRs já estão como no firmware de fábrica. Nada foi gravado.'); return; }
    const numeros = (t) => mudar.filter((k) => SETORES_FABRICA[k][0] === t).map((k) => SETORES_FABRICA[k][1] + 1), amps = numeros('amp'), listaIrs = numeros('ir');
    const html = 'Volta o pedal ao firmware de fábrica. <b>O que está no pedal será substituído.</b><ul>' +
      `<li>Presets A, B e C: ${mudaBanco ? 'voltam aos de fábrica' : 'já estão de fábrica'}.</li>` +
      `<li>Amps: ${amps.length ? 'TYPE ' + amps.join(', ') : 'nenhum precisa mudar'}.</li>` +
      `<li>IRs: ${listaIrs.length ? 'slots ' + listaIrs.join(', ') + ' (<b>os seus IRs serão apagados</b>)' : 'nenhum precisa mudar'}.</li>` +
      `<li>${mudar.length} de 17 setores serão regravados (cerca de ${Math.max(1, Math.ceil(mudar.length * 20 / 60))} min). <b>Não desligue o pedal.</b></li>` +
      '<li>Antes de gravar, é baixada uma cópia dos amps e IRs atuais (um arquivo) e dos presets.</li></ul>';
    if (!await ask('Restaurar tudo de fábrica', html, 'Restaurar', 'GRAVAR fabrica')) { toast('Cancelado. Nada foi enviado.'); return; }
    if (mudar.length) {
      const copia = Uint8Array.from(atual.flat()), hash = [...new Uint8Array(await crypto.subtle.digest('SHA-256', copia))].map((b) => b.toString(16).padStart(2, '0')).join('');
      baixar(`antes_0x60000-0x71000_${carimbo()}.bin`, copia, 'application/octet-stream'); mon('info', null, 'cópia de amps+IRs antes de restaurar: SHA-256 ' + hash);
    }
    let feitos = 0;
    for (const k of mudar) {
      const [tipo, n] = SETORES_FABRICA[k]; status(`restaurando ${feitos + 1}/${mudar.length}: ${nomeSetor(SETORES_FABRICA[k])}. Não desligue o pedal`);
      try { await gravarSetor(tipo, n, () => fab[k], '', undefined, true, { confirmado: true, antes: atual[k], silencioso: true }); }
      catch (e) { throw new Error(`Falhou no ${nomeSetor(SETORES_FABRICA[k])} (${feitos} de ${mudar.length} setores prontos): ${e.message} Não desligue o pedal e use "Restaurar de fábrica" de novo.`); }
      feitos++;
      if (tipo === 'amp') ampAoVivoBloco(n);
      else { const ir = irs[n]; baseDoPedal(ir, fab[k]); ir.mexeuDist = false; ir.falhou = false; ir.backup = null; ir.backupBaixado = false; state.slotNames[n] = 'IR ' + (n + 1); persist(); }
    }
    if (mudaBanco) { status('restaurando os presets'); await gravarBanco(alvoBanco.slice(), 'Restaurar presets de fábrica', '', undefined, { confirmado: true }); }
    marcarNaoSalvo(false);
    toast(`Restauração concluída e conferida: ${feitos} setores de amp/IR${mudaBanco ? ' e os presets' : ''}.${listaIrs.length ? ' O IR restaurado passa a soar ao trocar de IR ou de preset no pedal.' : ''}`);
  } finally { showConn(); render(); }
}
/* menu de configurações (design) */
