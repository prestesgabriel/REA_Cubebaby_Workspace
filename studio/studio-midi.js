/* Cube Baby Studio — visual e organização: design de Gabriel (2026-11-28 17:28).
   Comunicação e gravações: protocolo.js do projeto, validado no pedal (ver AGENTS.md). Não usa o comando 0x24. */
'use strict';
const P = window.CubeProto, SimV2 = window.CubeSimV2;
const $ = (s) => document.querySelector(s);
const el = (tag, attrs = {}, ...kids) => { const n = document.createElement(tag); for (const [k, v] of Object.entries(attrs)) { if (k.startsWith('on')) n[k] = v; else if (v !== false && v != null) n.setAttribute(k, v); } n.append(...kids.filter((k) => k != null)); return n; };

/* ---------- dados do pedal ---------- */
const FIELDS = ['type', 'gain', 'tone', 'reverb', 'feedback', 'volume', 'time', 'mix', 'modulation', 'cabinet', 'irSection', 'delaySection', 'toneSection'];
const MAX = Object.fromEntries(FIELDS.map((f, i) => [f, P.LIMITES[i]]));
/* Nomes do manual Sinco (RELATO); 4ª posição = TYPE 4 = amp 3 do firmware VERIFICADA de ouvido. */
const AMPS = [['US Gold 50 B', 'clean'], ['UK Gold Clean', 'clean'], ['Cali-MK 3 Clean', 'clean'], ['Power-Zone Dist', 'dist'], ['Power-Zone Clean', 'clean'], ['US Gold 100 Clean', 'clean'], ['Cali JP A', 'dist'], ['Cali JP B', 'dist'], ['Gas Station Clean', 'clean']];
const KIND = { clean: 'Clean', od: 'Crunch', dist: 'Hi-Gain' };
/* Ficha de cada TYPE: [referência, perfil de timbre esperado pela referência]. Todos os 9 slots são os modelos originais no Plus 2.0. */
const FICHAS = [
  ['Bogner Shiva / US Gold 50 B (fábrica)', 'Limpo cheio americano com corpo e brilho. Base 100% DSP original com Gain contínuo, EQ de 3 bandas e Master.'],
  ['Um Marshall (modelo não identificado)', 'Limpo britânico, com médios presentes e brilho.'],
  ['Mesa/Boogie Mark III', 'Limpo encorpado, com agudos claros.'],
  ['Koch Powertone', 'Distorção encorpada, com bastante sustain.'],
  ['Koch Powertone', 'Limpo cheio e quente.'],
  ['Friedman BE-100', 'Limpo com corpo e brilho.'],
  ['Mesa/Boogie JP-2C, assinatura de John Petrucci', 'Alto ganho, com graves firmes e médios focados.'],
  ['Mesa/Boogie JP-2C, assinatura de John Petrucci', 'Alto ganho, com graves firmes e médios focados. Bom para bases pesadas e solos com sustain.'],
  ['Diezel Hagen', 'Limpo definido, com graves firmes e agudos claros.']];
const fichaAmp = (t) => el('div', { class: 'ficha' }, el('div', {}, el('small', {}, 'Baseado em (provável, não confirmado)'), el('b', {}, FICHAS[t][0])), el('div', {}, el('small', {}, 'Perfil de timbre (esperado pela referência)'), el('span', {}, FICHAS[t][1])));
/* presets de fábrica (reset do CubeSuite, registro 0 e 25 do setor 0x72000, VERIFICADO) */
const FABRICA = [[7, 7, 9, 5, 0x34, 0x41, 0x14, 0x1e, 7, 4, 1, 1, 1, 0, 0, 0], [4, 2, 5, 5, 0x2c, 0x46, 0x17, 0x1e, 7, 5, 1, 1, 1, 0, 0, 0], [1, 7, 7, 5, 0x34, 0x6f, 0x14, 0x0c, 5, 2, 1, 1, 1, 0, 0, 0]];
const fromBytes = (b, name) => { const p = { name, livres: [b[13] || 0, b[14] || 0, b[15] || 0] }; FIELDS.forEach((f, i) => p[f] = b[i]); return p; };
const toBytes = (p) => [...FIELDS.map((f) => p[f]), ...(p.livres || [0, 0, 0])];

const state = { mode: 'preset', slot: 0, block: 'amp', irSel: 0, presets: FABRICA.map((b, i) => fromBytes(b, 'Preset ' + 'ABC'[i])), pedalLive: null, pedal: null, masterCtrl: null,
  cb2Ativo: false, cb2GlobalFlags: 0, cb2Header: null, cb2Live: P.cb2DefaultPreset(0), cb2Banco: [P.cb2DefaultPreset(0), P.cb2DefaultPreset(1), P.cb2DefaultPreset(2)],
  slotNames: Array.from({ length: 8 }, (_, i) => 'IR ' + (i + 1)), amps: [], irs: [], origem: 'fábrica', up: null };
const irs = Array.from({ length: 8 }, () => ({ source: null, pedal: null, samples: null, backup: null, fileName: '', distance: 70, lowCut: 20, highCut: 20000, gainDb: 0, trim: true, norm: true }));
const parked = [{}, {}, {}, {}];
let bankBackup = null, working = false;
try { const s = JSON.parse(localStorage.getItem('cbstudio-v1') || 'null'); if (s) { if (Array.isArray(s.slotNames)) s.slotNames.slice(0, 8).forEach((n, i) => state.slotNames[i] = String(n).slice(0, 40)); if (Array.isArray(s.names)) s.names.forEach((n, i) => state.presets[i] && (state.presets[i].name = String(n).slice(0, 28))); } } catch (e) {}
const persist = () => { try { localStorage.setItem('cbstudio-v1', JSON.stringify({ slotNames: state.slotNames, names: state.presets.map((p) => p.name) })); } catch (e) {} };
/* modo do editor = modo do pedal: 'preset' (só mostra) ou 'pedal' (LIVE: edita na hora) */
const isPedal = () => state.mode === 'pedal';
const cur = () => isPedal() ? (state.pedalLive || state.presets[0]) : state.presets[state.slot];
const curCb2 = () => isPedal() ? state.cb2Live : state.cb2Banco[state.slot];
const pidx = () => isPedal() ? 3 : state.slot;

/* ---------- avisos, confirmação, registro interno ---------- */
let toastT; function toast(msg, err) { const t = $('#toast'); t.textContent = msg; t.className = 'show' + (err ? ' err' : ''); clearTimeout(toastT); toastT = setTimeout(() => t.className = '', err ? 9000 : 4200); }
const fail = (e) => { toast(e.message || String(e), true); mon('erro', null, 'ERRO: ' + (e.message || e)); };
const esc = (s) => String(s).replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
function ask(titulo, html, yes, frase) {
  return new Promise((res) => { const d = $('#dlg'); $('#dlgTitle').textContent = titulo; $('#dlgText').innerHTML = html; $('#dlgYes').textContent = yes;
    /* a frase confere sem diferenciar maiúsculas/minúsculas e espaços a mais (Gabriel ficou com o botão travado) */
    const norm = (t) => String(t || '').trim().replace(/\s+/g, ' ').toUpperCase(); const confere = () => norm($('#dlgInput').value) === norm(frase);
    $('#dlgFrase').hidden = !frase; $('#dlgFraseTxt').textContent = frase || ''; $('#dlgInput').value = ''; $('#dlgYes').disabled = !!frase; $('#dlgAviso').textContent = '';
    $('#dlgInput').oninput = () => { const ok = confere(); $('#dlgYes').disabled = !ok; $('#dlgAviso').textContent = !$('#dlgInput').value ? '' : ok ? '✓ confere: clique em ' + yes : 'ainda não confere com a frase acima'; $('#dlgAviso').className = ok ? 'ok' : ''; };
    $('#dlgInput').onkeydown = (ev) => { if (ev.key === 'Enter' && confere()) { ev.preventDefault(); end(true); } };
    const end = (v) => { d.close(); res(v); }; $('#dlgYes').onclick = () => end(!frase || confere()); $('#dlgNo').onclick = () => end(false); d.oncancel = () => res(false); d.showModal(); if (frase) $('#dlgInput').focus(); });
}
const hex = (d) => Array.from(d, (b) => b.toString(16).padStart(2, '0').toUpperCase()).join(' ');
const registro = (window.__registro = []);
function mon(dir, bytes, texto) { registro.push(`${new Date().toLocaleTimeString('pt-BR')}  ${dir.toUpperCase()}  ${texto || ''}` + (bytes ? '  [' + hex(bytes) + ']' : '')); if (registro.length > 500) registro.shift(); }

/* ---------- transporte (mesma lógica validada no pedal) ---------- */
let midiIn = null, midiOut = null, pending = null, fila = Promise.resolve(), quieto = false;
const conectado = () => !!midiOut;
const run = (fn) => { const p = fila.then(fn, fn); fila = p.catch(() => {}); return p; };
/* Uma mensagem por vez na porta (o pedal responde uma por vez). Os ajustes ao vivo (knobs) passam na frente das mensagens
   de operações longas (gravar setor, ler): antes ficavam na fila atrás da gravação inteira (~8 s) e só soavam depois dela
   (visto no pedal real, 2026-11-28, Bass/Presence). Uma operação longa continua em ordem; só ganha "intervalos" entre quadros. */
let travado = false; const esperaAlta = [], esperaNormal = [];
const adquirir = (alta) => new Promise((r) => { if (!travado) { travado = true; r(); } else (alta ? esperaAlta : esperaNormal).push(r); });
const liberar = () => { const n = esperaAlta.shift() || esperaNormal.shift(); if (n) n(); else travado = false; };
async function xfer(frame, accept, timeoutMs, alta = false) { await adquirir(alta); try { return await xfer1(frame, accept, timeoutMs, alta); } finally { liberar(); } }
const xferVivo = (frame) => xfer(frame, P.isAck, 1500, true);
function xfer1(frame, accept, timeoutMs, sempreRegistrar) {
  return new Promise((resolve, reject) => {
    if (!midiOut) return reject(new Error('Pedal desconectado.'));
    const t = setTimeout(() => { pending = null; reject(new Error('O pedal não respondeu a tempo.')); }, timeoutMs);
    pending = (msg) => { const m = P.parse(msg); if (m && accept(m)) { clearTimeout(t); pending = null; resolve(m); } };
    if (!quieto || sempreRegistrar) mon('tx', frame); midiOut.send(frame);
  });
}
async function ler(mem, addr, len) {
  const out = [];
  for (let o = 0; o < len; o += P.MAP.readChunk) {
    const n = Math.min(P.MAP.readChunk, len - o), a = (addr + o) >>> 0; let m = null;
    for (let t = 0; t < 3 && !m; t++) { try { m = await xfer(P.readRequest(mem, a, n), (r) => r.type === 0x23 && r.content[0] === mem && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === a, 1500); } catch (e) { m = null; } }
    if (!m) throw new Error('Sem resposta válida (mem ' + mem + ' @0x' + a.toString(16) + ').');
    out.push(...m.content.slice(8, 8 + n));
  }
  return out;
}
const igual = (a, b) => a.length === b.length && a.every((v, i) => v === b[i]);
async function ler2x(mem, addr, len, nome) { const a = await ler(mem, addr, len), b = await ler(mem, addr, len); const d = a.reduce((s, v, i) => s + (v !== b[i] ? 1 : 0), 0); if (d) throw new Error(nome + ': as 2 leituras diferem em ' + d + ' B; nada foi usado.'); return a; }
const carimbo = () => new Date().toISOString().replace(/[:.]/g, '-').slice(0, 19);
function baixar(nome, data, type) { const a = el('a', { href: URL.createObjectURL(new Blob([data], { type })), download: nome }); document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 4000); }

/* ---------- estado do pedal (RAM, só leitura, travada em 0x80CB00-0x80CC00) ---------- */
async function lerRam(addr, len) {
  const off = (addr - P.ESTADO.base) >>> 0;
  const m = await xfer(P.ramReadRequest(addr, len), (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 1500);
  return m.content.slice(8, 8 + len);
}
let ultimaEdicaoMaster = 0, masterEmArraste = false, avisouMasterFisicoMudo = false;
async function lerMasterCtrl() {
  const off = (P.MASTER_CTRL.addr - P.ESTADO.base) >>> 0;
  const m = await xfer(P.masterRamReadRequest(), (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 1500);
  return P.decodeMasterCtrl(m.content.slice(8, 8 + P.MASTER_CTRL.len));
}
/* 0x80CB04..13: knobs físicos 0-127 (+5 = master), +14 preset ativo, +15 modo; 0x80CB74: 13 campos aplicados no LIVE; 0x80BF40: MV01 (Master global) */
async function lerEstadoPedal() { const k = await lerRam(0x80cb04, 16), l = await lerRam(P.ESTADO.live, 16), masterCtrl = await lerMasterCtrl(); return { preset: k[14], modo: k[15], master: k[5], live: l, masterCtrl }; }
const liveValido = (b) => b && b.length >= 13 && P.LIMITES.every((m, k) => Number.isInteger(b[k]) && b[k] >= 0 && b[k] <= m);
const nomeModo = (e) => !e ? '' : e.modo === 0 ? 'LIVE' : e.modo === 1 ? 'PRESET ' + ('ABC'[e.preset] || '?') : 'afinador/outro modo';
function aplicarEstado(e, primeira) {
  const antes = state.pedal || {};
  const antesMasterCtrl = state.masterCtrl;
  const antesSuportado = Boolean(antesMasterCtrl?.suportado);
  const antesMasterValor = antesMasterCtrl?.valor;
  state.pedal = e;
  if (e.master >= 5) avisouMasterFisicoMudo = false;
  const editandoMaster = !primeira && (Date.now() - ultimaEdicaoMaster < 1500 || vivoRodando || masterEmArraste);
  if (e.masterCtrl) {
    if (editandoMaster && antesMasterCtrl?.suportado && e.masterCtrl.suportado) {
      state.masterCtrl = { ...e.masterCtrl, valor: antesMasterCtrl.valor };
    } else {
      state.masterCtrl = { ...e.masterCtrl };
    }
  }
  const novoSuportado = Boolean(state.masterCtrl?.suportado);
  if (e.modo === 0 && liveValido(e.live)) {
    const mudou = antes.modo !== 0 || !igual(antes.live || [], e.live);
    const editando = !primeira && antes.modo === 0 && (Date.now() - ultimaEdicao < 1500 || vivoRodando);
    if (!editando) state.pedalLive = fromBytes(e.live, 'LIVE');
    if (primeira || antes.modo !== 0) { state.mode = 'pedal'; if (cur().cabinet) state.irSel = cur().cabinet - 1; render(); if (!primeira) toast('Pedal em LIVE: edite à vontade, o som muda na hora.'); }
    else if (mudou && !editando) render();
  } else if (e.modo === 1 && e.preset <= 2) {
    if (primeira || antes.modo !== 1 || antes.preset !== e.preset) { state.mode = 'preset'; state.slot = e.preset; if (cur().cabinet) state.irSel = cur().cabinet - 1; render(); if (!primeira) toast(`Pedal no preset ${'ABC'[e.preset]}.`); }
  } else if (primeira || antes.modo !== e.modo) drawTop();
  const mudouMasterValor = novoSuportado && antesMasterValor !== state.masterCtrl.valor;
  if (primeira || antesSuportado !== novoSuportado || mudouMasterValor || (antes.master !== e.master && !masterEmArraste && !editandoMaster)) {
    desenharMaster();
  } else if (antes.master !== e.master) {
    atualizarTitleMaster();
  }
  showConn();
  /* o pedal recarrega o IR da flash ao trocar: se o que passou a tocar tem ajustes só na RAM, manda de novo */
  const c = cabAtivo();
  if (c > 0 && c !== ultimoCab && irs[c - 1] && irs[c - 1].estado === 'ram') irAoVivo(c - 1);
  ultimoCab = c;
}
let ultimoCab = 0, ultimaEdicaoCb2 = 0;
let pollT = null, pollRodando = false, pollFalhas = 0;
let meterT = null, meterRodando = false, prevPlaying = false;
const clipHold = { in: 0, l: 0, r: 0 };
const pkToPct = (pk) => {
  if (!(pk > 1e-4)) return 0;
  const db = 20 * Math.log10(Math.min(1, pk));
  return Math.max(0, Math.min(100, Math.round(((db + 48) / 48) * 100)));
};
function atualizarVu(m = {}) {
  const agora = Date.now();
  const setCanal = (barId, clipId, chave, pk, clip) => {
    const pct = pkToPct(pk || 0);
    const bar = $('#' + barId), led = $('#' + clipId);
    if (bar) bar.style.transform = `scaleX(${(100 - pct) / 100})`; /* máscara cobre o que falta; transform em vez de width (8/12) */
    if (clip) clipHold[chave] = agora + 900;
    if (led) led.classList.toggle('on', agora < clipHold[chave]);
  };
  setCanal('vuIn', 'clipIn', 'in', m.inPeak, m.inClip);
  setCanal('vuL', 'clipL', 'l', m.outL, m.outLClip);
  setCanal('vuR', 'clipR', 'r', m.outR, m.outRClip);
  const tr = $('#gainTrimRing');
  if (tr) {
    const pk = Math.max(0, Math.min(1, m.inPeak || 0));
    const tc = (m.inClip || pk >= 0.9) ? 'var(--bad)' : pk >= 0.7 ? 'var(--demo)' : 'var(--ok)';
    const pt = (a, r) => [40 + r * Math.sin(a * Math.PI / 180), 40 - r * Math.cos(a * Math.PI / 180)].map((n) => n.toFixed(2)).join(' ');
    const ta = -135 + 270 * pk;
    tr.setAttribute('d', pk > 0.01 ? `M ${pt(-135, 38)} A 38 38 0 ${ta + 135 > 180 ? 1 : 0} 1 ${pt(ta, 38)}` : '');
    tr.style.stroke = tc;
  }
}
function atualizarDspMeter() {
  const real = Boolean(state.cb2Ativo && conectado() && state.cb2Header);
  let p0 = 0, p1 = 0;
  if (real) {
    p0 = Math.min(100, Math.round((state.cb2Header.cpuN0Us / 2667) * 100));
    p1 = Math.min(100, Math.round((state.cb2Header.cpuN1Us / 2667) * 100));
  } else {
    const sp = P.cb2MinimaxSplit(curCb2());
    p0 = Math.min(100, sp.n0Peso);
    p1 = Math.min(100, sp.n1Peso);
  }
  const setDsp = (fillId, txtId, pct) => {
    const f = $('#' + fillId), t = $('#' + txtId);
    if (f) {
      f.style.transform = `scaleX(${Math.min(100, pct) / 100})`;
      f.classList.toggle('warn', pct >= 65 && pct <= 85);
      f.classList.toggle('hot', pct > 85);
    }
    if (t) t.textContent = pct + '%';
  };
  setDsp('dspN0', 'dspN0Txt', p0);
  setDsp('dspN1', 'dspN1Txt', p1);
  const box = $('#dspMeter');
  if (box) {
    box.title = real
      ? `DSP real: N0 ${state.cb2Header.cpuN0Us} µs (${p0}%) · N1 ${state.cb2Header.cpuN1Us} µs (${p1}%) / 2667 µs · Flash: 30% · RAM DSP: 1,9 KB`
      : `DSP estimado offline: N0 ${p0}% · N1 ${p1}% (conecte o Plus 2.0 para µs reais) · Flash: 30% · RAM DSP: 1,9 KB`;
  }
  const popRows = $('#dspPopRows');
  if (popRows) {
    const cb2 = curCb2(), sp = P.cb2MinimaxSplit(cb2), PESO = [57, 42, 10, 14, 18];
    const ord = P.cb2SanitizeOrder(cb2.ordem);
    popRows.innerHTML = ord.map((idx, pos) => {
      const id = CB2_ID[idx], b = blockById(id), on = b.on(cur(), cb2);
      return `<div class="dsp-pop-row"><span>${b.name} (${pos < sp.corte ? 'N0' : 'N1'})</span><span>${on ? PESO[idx] + '%' : 'bypass'}</span></div>`;
    }).join('');
  }
}
function iniciarMeter() {
  clearInterval(meterT);
  meterT = setInterval(() => {
    if (!conectado() || !state.cb2Ativo || working || vivoRodando || pollRodando || meterRodando || prevPlaying) return;
    meterRodando = true;
    const off = (P.CB2_CTRL.meter - P.ESTADO.base) >>> 0;
    const prevQ = quieto; quieto = true;
    xfer(P.cb2ReadMeterRequest(), (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 400)
      .then((m) => {
        const dec = P.decodeCb2Meter(m.content.slice(8, 8 + P.CB2_CTRL.meterLen));
        if (dec) {
          if (state.cb2Header) {
            state.cb2Header.cpuN0Us = dec.cpuN0Us;
            state.cb2Header.cpuN1Us = dec.cpuN1Us;
          }
          atualizarVu(dec);
          atualizarDspMeter();
        }
      })
      .catch(() => {})
      .finally(() => { quieto = prevQ; meterRodando = false; });
  }, 100);
}
async function lerCb2Header() {
  const off = (P.CB2_CTRL.base - P.ESTADO.base) >>> 0;
  const m = await xfer(P.cb2ReadHeaderRequest(), (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 1500);
  return P.decodeCb2Header(m.content.slice(8, 8 + P.CB2_CTRL.headerLen));
}
async function lerCb2Preset(addr) {
  const off = (addr - P.ESTADO.base) >>> 0;
  const req = addr === P.CB2_CTRL.live ? P.cb2ReadLiveRequest() : P.cb2ReadBancoRequest((addr - P.CB2_CTRL.banco) / P.CB2_CTRL.presetTam);
  const m = await xfer(req, (r) => r.type === 0x23 && r.content[0] === 4 && ((r.content[1] | (r.content[2] << 8) | (r.content[3] << 16) | (r.content[4] << 24)) >>> 0) === off, 1500);
  return P.decodeCb2Preset(m.content.slice(8, 8 + P.CB2_CTRL.presetTam));
}
async function lerCb2Estado(somenteLive = false) {
  const hdr = await lerCb2Header();
  if (!hdr.suportado) { state.cb2Ativo = false; state.cb2Header = null; return null; }
  state.cb2Ativo = true; state.cb2Header = hdr; state.cb2GlobalFlags = hdr.globalFlags;
  if (!somenteLive) {
    for (let s = 0; s < 3; s++) {
      const p = await lerCb2Preset(P.CB2_CTRL.banco + s * P.CB2_CTRL.presetTam);
      state.cb2Banco[s] = p;
      if (p.nome) state.presets[s].name = p.nome;
    }
    state.cb2Live = await lerCb2Preset(P.CB2_CTRL.live);
    render();
  } else if (Date.now() - ultimaEdicaoCb2 > 1500 && !vivoRodando) {
    if (isPedal()) state.cb2Live = await lerCb2Preset(P.CB2_CTRL.live);
    else state.cb2Banco[state.slot] = await lerCb2Preset(P.CB2_CTRL.banco + state.slot * P.CB2_CTRL.presetTam);
    render();
  }
  return hdr;
}
function iniciarPoll() {
  clearInterval(pollT);
  pollT = setInterval(() => {
    if (!conectado() || working || pollRodando || vivoRodando) return; pollRodando = true;
    run(async () => { quieto = true; try { const e = await lerEstadoPedal(); pollFalhas = 0; aplicarEstado(e, false); if (state.cb2Ativo && Date.now() - ultimaEdicaoCb2 > 1500 && !vivoRodando) await lerCb2Estado(true); } catch (err) { if (++pollFalhas === 3) mon('erro', null, 'leitura do estado falhou 3 vezes: ' + err.message); } finally { quieto = false; } })
      .finally(() => { pollRodando = false; });
  }, 700);
}

/* ---------- conexão ---------- */
let nomePedal = '';
/* conexão automática (8/12, pedido de Gabriel): sem botão. Um único acesso MIDI pedido ao abrir a página; quando a porta do
   Cube Baby aparece, o Studio conecta sozinho (só leituras: identidade, presets e estado) e, quando some, desconecta.
   Sem repetição por tempo: se o pedal não responder, espera ele ser plugado de novo ou o clique em "Tentar de novo". */
let midiAcc = null, autoT = null, autoErro = '', conectando = false;
const portaCube = (p) => /USB-Midi|cube/i.test(p.name || '');
async function obterAcesso() {
  if (midiAcc) return midiAcc;
  if (!navigator.requestMIDIAccess) throw new Error('Este navegador não tem Web MIDI. Use Chrome ou Edge no computador.');
  try { midiAcc = await navigator.requestMIDIAccess({ sysex: true }); } catch (e) { throw new Error('O navegador bloqueou o acesso MIDI/SysEx. Permita o acesso no ícone da barra de endereço e recarregue a página.'); }
  midiAcc.onstatechange = (e) => {
    if (e.port.state === 'disconnected' && midiOut && (e.port.id === midiIn?.id || e.port.id === midiOut?.id)) { desconectar(); toast('Pedal desconectado.', true); }
    else if (e.port.state === 'connected' && !conectado() && portaCube(e.port)) agendarAuto(600); /* entrada e saída chegam em eventos separados */
  };
  return midiAcc;
}
function agendarAuto(ms) { clearTimeout(autoT); autoT = setTimeout(() => conectarAuto(), ms); }
async function conectarAuto(manual = false) {
  if (conectado()) return;
  if (working) { agendarAuto(1000); return; }
  try { await obterAcesso(); } catch (e) { autoErro = e.message; showConn(); return; }
  const tem = (ps) => [...ps.values()].some(portaCube);
  if (!tem(midiAcc.inputs) || !tem(midiAcc.outputs)) { autoErro = ''; showConn(); if (manual) toast('Nenhum Cube Baby encontrado. Ligue o pedal com cabo de dados.', true); return; }
  autoErro = ''; working = conectando = true; document.body.setAttribute('aria-busy', 'true'); showConn(); let erro = null;
  try { await run(() => conectar()); } catch (e) { erro = e; } finally { working = conectando = false; document.body.removeAttribute('aria-busy'); }
  if (conectado()) { autoErro = ''; showConn(); lerAmpsIrs(); return; }
  autoErro = erro ? erro.message : 'o pedal não respondeu'; showConn(); if (erro) fail(erro);
}
async function conectar() {
  const acc = await obterAcesso();
  const achar = (ps) => [...ps.values()].find(portaCube);
  midiIn = achar(acc.inputs); midiOut = achar(acc.outputs);
  if (!midiIn || !midiOut) { const nomes = [...acc.outputs.values()].map((p) => p.name).join(', ') || 'nenhuma'; midiIn = midiOut = null; throw new Error(`Cube Baby não encontrado (portas: ${nomes}). Use cabo de dados e feche o CubeSuite.`); }
  midiIn.onmidimessage = (ev) => { const d = Array.from(ev.data); if (!quieto) mon('rx', d); if (pending) pending(d); };
  try {
    const r = await xfer(P.identityRequest(), (m) => m.type === 0x11 && m.content.length > 0, 2000); const nome = String.fromCharCode(...r.content.slice(0, 14));
    if (nome !== 'SINCO-CubeBaby') throw new Error('Identidade inesperada: ' + nome);
    const bank = await ler2x(5, 0, 48, 'presets'); P.conferirBanco(bank);
    const salvo = await lerSalvo(); bankBackup = salvo ? salvo.bytes : bank; nomePedal = nome; marcarNaoSalvo(false);
    for (let s = 0; s < 3; s++) state.presets[s] = fromBytes(bank.slice(s * 16, s * 16 + 16), state.presets[s].name);
    const e1 = await lerEstadoPedal(), e2 = await lerEstadoPedal();
    if (e1.modo !== e2.modo || e1.preset !== e2.preset) throw new Error('As 2 leituras do modo do pedal diferem; tente de novo.');
    showConn(); aplicarEstado(e2, true);
    if (e2.masterCtrl?.suportado && e2.masterCtrl.versao >= P.CB2_CTRL.versao) await lerCb2Estado(false);
    iniciarPoll();
    if (state.cb2Ativo) iniciarMeter();
    toast(state.cb2Ativo ? 'Conectado ao Cube Baby Plus 2.0 (cadeia livre e estéreo/mono ativos).' : (e2.modo === 0 ? 'Conectado. Pedal em LIVE: gire os knobs aqui e o som muda na hora.' : e2.modo === 1 ? `Conectado. Pedal no preset ${'ABC'[e2.preset]}: o Studio mostra os parâmetros. Para editar, ponha o pedal em LIVE.` : 'Conectado. O pedal está no afinador ou em outro modo.'));
  } catch (e) { midiIn = midiOut = null; showConn(); throw e; }
}
function desconectar() { clearInterval(pollT); clearInterval(meterT); if (midiIn) midiIn.onmidimessage = null; midiIn = midiOut = null; state.pedal = null; state.masterCtrl = null; state.cb2Ativo = false; state.cb2Header = null; ultimaEdicaoMaster = 0; ultimaEdicaoCb2 = 0; masterEmArraste = false; avisouMasterFisicoMudo = false; vivoFila.delete('master'); vivoFila.delete('cb2Live'); vivoFila.delete('cb2Banco'); vivoFila.delete('cb2Global'); if (isPedal()) state.mode = 'preset'; clipHold.in = clipHold.l = clipHold.r = 0; atualizarVu(); showConn(); render(); }
let fundo = null;
async function lerFundo(addr, len) { const out = []; for (let o = 0; o < len; o += P.MAP.readChunk) { if (!conectado()) throw new Error('desconectado'); const n = Math.min(P.MAP.readChunk, len - o); out.push(...await run(() => ler(0, addr + o, n))); } return out; }
async function lerFundo2x(addr, len, nome) { for (let t = 0; t < 3; t++) { const a = await lerFundo(addr, len), b = await lerFundo(addr, len); if (igual(a, b)) return a; } throw new Error(nome + ': as 2 leituras diferem'); }
function lerAmpsIrs() {
  if (fundo) return fundo;
  fundo = (async () => {
    try {
      for (let n = 0; n < 8; n++) { fundoTxt(`lendo IRs ${n + 1}/8`); const b = await lerFundo2x(P.MAP.ir(n), P.MAP.irLen, 'IR ' + (n + 1)); state.irs[n] = b; if (!irs[n].source && !irs[n].mexeu) baseDoPedal(irs[n], b); if (state.block === 'cab' && state.irSel === n) drawEditor(); }
      for (let n = 0; n < 9; n++) { fundoTxt(`lendo amps ${n + 1}/9`); state.amps[n] = await lerFundo2x(P.MAP.amp(n), P.MAP.ampLen, 'amp ' + n); }
      state.origem = 'pedal'; fundoTxt(''); if (state.block === 'cab') drawEditor();
    } catch (e) { fundoTxt(''); if (conectado()) fail(new Error('Leitura em segundo plano parou: ' + e.message)); }
    finally { fundo = null; }
  })();
  return fundo;
}
function fundoTxt(t) { showConn(); if (t) $('#status').textContent += ' · ' + t; }
function showConn() {
  const s = $('#status'); s.className = 'status' + (conectado() ? ' on' : '');
  const cpuTxt = state.cb2Ativo && state.cb2Header ? ` · CB2 (${state.cb2Header.cpuN0Us}+${state.cb2Header.cpuN1Us} µs)` : '';
  s.textContent = conectado() ? 'Conectado' + (state.pedal ? ' · ' + nomeModo(state.pedal) : '') + cpuTxt : conectando ? 'Conectando…' : autoErro ? 'Pedal não conectou' : 'Sem pedal';
  if (!conectado() && autoErro) s.title = autoErro; else s.removeAttribute('title');
  $('#btnConnect').hidden = conectado() || !autoErro;
  $('#btnBackup').disabled = !bankBackup; $('#btnRestore').hidden = !bankBackup || !conectado();
  $('#backupHint').textContent = bankBackup ? 'Os 3 presets salvos lidos ao conectar (sem os IRs)' : 'Conecte o pedal para baixar';
}
async function busy(fn) { if (working) { toast('Aguarde a operação atual terminar.', true); return; } working = true; document.body.setAttribute('aria-busy', 'true'); try { await run(fn); } catch (e) { fail(e); } finally { working = false; document.body.removeAttribute('aria-busy'); } }
const precisaPedal = () => { if (!conectado()) { toast('Conecte o pedal para usar esta função.', true); return false; } return true; };

/* ---------- edição no LIVE: escreve o campo em 0x80CB74 (RAM) ou bloco CB2 em 0x80BE00. ---------- */
const vivoFila = new Map(); let vivoRodando = false, ultimaEdicao = 0;
