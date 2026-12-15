// Testes offline em Node puro do Volume Master no Cube Baby Studio (protocolo.js, simulador.js e studio.html).
// Nenhum hardware e acessado. Uso: node teste-master.js
'use strict';
const fs = require('fs'), path = require('path'), vm = require('vm');
const P = require('../protocolo.js');
const S = require('../antigos/simulador.js');
const CAM = require('../../ferramentas/caminhos.js');

let falhas = 0;
const ok = (cond, msg) => { console.log((cond ? 'OK    ' : 'FALHOU') + ' ' + msg); if (!cond) falhas++; };
const recusa = (fn, msg) => { let r = false; try { fn(); } catch { r = true; } ok(r, 'recusa: ' + msg); };
const le32 = (c, o) => (c[o] | (c[o + 1] << 8) | (c[o + 2] << 16) | (c[o + 3] << 24)) >>> 0;

// ---------- 1. protocolo.js ----------
ok(P.MASTER_CTRL && P.MASTER_CTRL.addr === 0x80bf40 && P.MASTER_CTRL.len === 16 &&
  P.MASTER_CTRL.magic === 0x4d563031 && P.MASTER_CTRL.valorOff === 4 &&
  P.MASTER_CTRL.versaoOff === 8 && P.MASTER_CTRL.max === 127,
'protocolo.js: MASTER_CTRL definido com constantes exatas');

if (typeof P.masterRamReadRequest === 'function') {
  const rd = P.parse(P.masterRamReadRequest());
  ok(rd && rd.type === 0x23 && rd.content[0] === 4 &&
    le32(rd.content, 1) === ((0x80bf40 - P.ESTADO.base) >>> 0) &&
    (rd.content[5] | (rd.content[6] << 8) | (rd.content[7] << 16)) === 16,
  'masterRamReadRequest: mem 4 @0xFFFD78E0 (0x80BF40), 16 B');
} else {
  ok(false, 'masterRamReadRequest: funcao ausente');
}

if (typeof P.decodeMasterCtrl === 'function') {
  const d0 = P.decodeMasterCtrl(new Array(16).fill(0));
  const dShort = P.decodeMasterCtrl([1, 2, 3]);
  const dNull = P.decodeMasterCtrl(null);
  ok(!d0.suportado && d0.valor === 127 && !dShort.suportado && dShort.valor === 127 && !dNull.suportado && dNull.valor === 127,
    'decodeMasterCtrl: zeros / curto / null -> suportado=false, valor=127');

  const mv = [
    0x31, 0x30, 0x56, 0x4d, // magic "MV01" LE = 0x4D563031
    64, 0, 0, 0,            // valor=64, flags=0, pad=0,0
    0x03, 0x00, 0x01, 0x00, // versao 0x00010003
    0x00, 0x80, 0x00, 0x00, // atualQ16 = 32768
  ];
  const dOk = P.decodeMasterCtrl(mv);
  ok(dOk.suportado && dOk.magic === 0x4d563031 && dOk.valor === 64 && dOk.versao === 0x00010003 && dOk.atualQ16 === 32768,
    'decodeMasterCtrl: bloco MV01 valido decodificado');

  const mvMax = mv.slice(); mvMax[4] = 200;
  const mvZero = mv.slice(); mvZero[4] = 0;
  ok(P.decodeMasterCtrl(mvMax).valor === 127 && P.decodeMasterCtrl(mvZero).valor === 0 && P.decodeMasterCtrl(mvZero).suportado,
    'decodeMasterCtrl: valor=0 preservado e >127 limitado a 127');
} else {
  ok(false, 'decodeMasterCtrl: funcao ausente');
}

if (typeof P.masterRamWriteRequest === 'function') {
  for (const v of [0, 64, 127]) {
    const wr = P.parse(P.masterRamWriteRequest(v));
    ok(wr && wr.type === 0x22 && wr.content[0] === 4 &&
      le32(wr.content, 1) === ((0x80bf44 - P.ESTADO.base) >>> 0) &&
      wr.content[5] === 1 && wr.content[6] === 0 && wr.content[7] === 0 && wr.content[8] === v,
    `masterRamWriteRequest(${v}): mem 4 @0xFFFD78E4 (0x80BF44), 1 B = ${v}`);
  }
  recusa(() => P.masterRamWriteRequest(-1), 'masterRamWriteRequest(-1)');
  recusa(() => P.masterRamWriteRequest(128), 'masterRamWriteRequest(128)');
  recusa(() => P.masterRamWriteRequest(64.5), 'masterRamWriteRequest(64.5)');
  recusa(() => P.masterRamWriteRequest(NaN), 'masterRamWriteRequest(NaN)');
  recusa(() => P.masterRamWriteRequest('64'), 'masterRamWriteRequest("64")');
} else {
  ok(false, 'masterRamWriteRequest: funcao ausente');
}

// Preservar travas existentes
recusa(() => P.ramReadRequest(0x80bf40, 16), 'trava ramReadRequest continua limitada a 0x80CB00..0x80CC00');
recusa(() => P.liveRamWriteRequest(13, 0), 'trava liveRamWriteRequest continua em 0..12');

// ---------- 2. simulador.js ----------
const up = fs.readFileSync(CAM.UP_A);
const amp0 = Array.from(up.slice(0x100 + P.MAP.amp(0), 0x100 + P.MAP.amp(0) + 0x1000));
const tone9 = S.toneDoUp(up, 9);
const ir0 = Array.from(up.slice(0x100 + P.MAP.ir(0), 0x100 + P.MAP.ir(0) + P.MAP.irLen));
const x = S.sinalTeste(48000, 0.25);

const y5 = S.criar(amp0, 3, tone9, ir0, 0.5).processar(x);
const y6one = S.criar(amp0, 3, tone9, ir0, 0.5, 1).processar(x);
const y6zero = S.criar(amp0, 3, tone9, ir0, 0.5, 0).processar(x);
const y6half = S.criar(amp0, 3, tone9, ir0, 0.5, 0.5).processar(x);

let diff5v6 = 0, maxZero = 0, diffHalf = 0;
for (let i = 0; i < x.length; i++) {
  diff5v6 = Math.max(diff5v6, Math.abs(y5[i] - y6one[i]));
  maxZero = Math.max(maxZero, Math.abs(y6zero[i]));
  diffHalf = Math.max(diffHalf, Math.abs(y6half[i] - y5[i] * 0.5));
}
ok(diff5v6 === 0, 'simulador.js: criar(5 args) identico a criar(..., 1)');
ok(maxZero === 0, 'simulador.js: master=0 silencia completamente a saida');
ok(diffHalf < 1e-6 && y5.some((v) => Math.abs(v) > 1e-3), 'simulador.js: master=0.5 escala saida pela metade (dif max ' + diffHalf.toExponential(2) + ')');

// ---------- 3. studio.html sob vm.Script + shim minimo de DOM ----------
const html = fs.readFileSync(path.join(__dirname, '..', 'studio.html'), 'utf8');
const extJs = [...html.matchAll(/<script\s+src="(studio-[^"]+\.js)"><\/script>/g)].map((m) => fs.readFileSync(path.join(__dirname, '..', m[1]), 'utf8'));
const js = [...extJs, ...(html.match(/<script>([\s\S]*?)<\/script>/g) || []).map((b) => b.slice(8, -9))].join('\n');
let synOk = false;
try { new vm.Script(js, { filename: 'studio.html' }); synOk = true; } catch (e) { console.log(e); }
ok(synOk, 'studio.html: sintaxe JS valida no vm.Script');

function criarShimDom() {
  const byId = new Map();
  let activeElement = null;

  class ClassList {
    constructor(el) { this.el = el; }
    _arr() { return (this.el._attrs.class || '').trim().split(/\s+/).filter(Boolean); }
    _set(a) { this.el._attrs.class = a.join(' '); }
    add(...ns) { const a = this._arr(); for (const n of ns) if (n && !a.includes(n)) a.push(n); this._set(a); }
    remove(...ns) { this._set(this._arr().filter((c) => !ns.includes(c))); }
    toggle(n, force) { const has = this.contains(n); const want = force === undefined ? !has : !!force; if (want) this.add(n); else this.remove(n); return want; }
    contains(n) { return this._arr().includes(n); }
  }

  function matchSimple(el, sel) {
    let s = sel.trim();
    if (!s) return false;
    const tagM = s.match(/^[a-zA-Z0-9_-]+/);
    if (tagM) { if (el.tagName !== tagM[0].toUpperCase()) return false; s = s.slice(tagM[0].length); }
    while (s.length) {
      if (s[0] === '#') {
        const m = s.slice(1).match(/^[a-zA-Z0-9_-]+/); if (!m || el.id !== m[0]) return false;
        s = s.slice(1 + m[0].length);
      } else if (s[0] === '.') {
        const m = s.slice(1).match(/^[a-zA-Z0-9_-]+/); if (!m || !el.classList.contains(m[0])) return false;
        s = s.slice(1 + m[0].length);
      } else if (s[0] === '[') {
        const end = s.indexOf(']'); if (end < 0) return false;
        const inner = s.slice(1, end); s = s.slice(end + 1);
        const eq = inner.indexOf('=');
        if (eq < 0) { if (el.getAttribute(inner) == null) return false; }
        else {
          const k = inner.slice(0, eq).trim(), val = inner.slice(eq + 1).trim().replace(/^["']|["']$/g, '');
          if (String(el.getAttribute(k)) !== val) return false;
        }
      } else if (s.startsWith(':not(')) {
        const end = s.indexOf(')'); if (end < 0) return false;
        const sub = s.slice(5, end); s = s.slice(end + 1);
        if (matchSimple(el, sub)) return false;
      } else {
        return false;
      }
    }
    return true;
  }

  function matchSel(el, sel) {
    const parts = sel.trim().split(/\s+/);
    if (!matchSimple(el, parts[parts.length - 1])) return false;
    let cur = el.parentNode;
    for (let i = parts.length - 2; i >= 0; i--) {
      while (cur && !matchSimple(cur, parts[i])) cur = cur.parentNode;
      if (!cur) return false;
      cur = cur.parentNode;
    }
    return true;
  }

  class FakeEl {
    constructor(tag, id) {
      this.tagName = tag.toUpperCase();
      this._attrs = {};
      this.children = [];
      this.parentNode = null;
      this.listeners = new Map();
      this.classList = new ClassList(this);
      this.dataset = new Proxy({}, {
        get: (_, p) => this._attrs['data-' + String(p)],
        set: (_, p, v) => { this.setAttribute('data-' + String(p), String(v)); return true; },
      });
      this.style = { setProperty: () => {}, opacity: '' };
      this.hidden = false;
      this.disabled = false;
      this.readOnly = false;
      this.checked = false;
      this.value = '';
      this._text = '';
      this._html = '';
      this.clientWidth = 320;
      this.clientHeight = 150;
      this.width = 320;
      this.height = 150;
      if (id) this.setAttribute('id', id);
    }
    get id() { return this._attrs.id || ''; }
    set id(v) { this.setAttribute('id', v); }
    get className() { return this._attrs.class || ''; }
    set className(v) { this._attrs.class = String(v || ''); }
    get title() { return this._attrs.title || ''; }
    set title(v) { this._attrs.title = String(v ?? ''); }
    get textContent() {
      if (this.children.length) return this.children.map((c) => c.textContent).join('');
      return this._text;
    }
    set textContent(v) { this.children = []; this._text = String(v ?? ''); }
    get innerHTML() { return this._html; }
    set innerHTML(v) { this.children = []; this._html = String(v ?? ''); this._text = ''; }
    get isConnected() { let p = this; while (p) { if (p === root) return true; p = p.parentNode; } return false; }
    setAttribute(k, v) {
      this._attrs[k] = String(v);
      if (k === 'id') byId.set(String(v), this);
      if (k === 'hidden') this.hidden = true;
      if (k === 'disabled') this.disabled = true;
    }
    removeAttribute(k) {
      delete this._attrs[k];
      if (k === 'hidden') this.hidden = false;
      if (k === 'disabled') this.disabled = false;
    }
    getAttribute(k) { return Object.prototype.hasOwnProperty.call(this._attrs, k) ? this._attrs[k] : null; }
    append(...kids) {
      for (const k of kids) {
        if (k == null || k === false) continue;
        if (typeof k === 'string' || typeof k === 'number') {
          const t = new FakeEl('#text'); t._text = String(k); t.parentNode = this; this.children.push(t);
        } else {
          if (k.parentNode) k.parentNode.children = k.parentNode.children.filter((x) => x !== k);
          k.parentNode = this; this.children.push(k);
        }
      }
    }
    prepend(...kids) {
      const prev = this.children.slice(); this.children = [];
      this.append(...kids); for (const p of prev) this.children.push(p);
    }
    replaceChildren(...kids) { this.children = []; this._text = ''; this.append(...kids); }
    replaceWith(n) {
      if (!this.parentNode) return;
      const i = this.parentNode.children.indexOf(this);
      if (i >= 0) { n.parentNode = this.parentNode; this.parentNode.children.splice(i, 1, n); }
    }
    remove() { if (this.parentNode) this.parentNode.children = this.parentNode.children.filter((x) => x !== this); this.parentNode = null; }
    insertAdjacentHTML() {}
    addEventListener(ev, fn) { if (!this.listeners.has(ev)) this.listeners.set(ev, []); this.listeners.get(ev).push(fn); }
    dispatch(ev, obj = {}) {
      const e = { target: this, preventDefault: () => {}, stopPropagation: () => {}, ...obj };
      const prop = this['on' + ev]; if (typeof prop === 'function') prop(e);
      for (const fn of (this.listeners.get(ev) || [])) fn(e);
    }
    focus() { activeElement = this; }
    click() { this.dispatch('click'); }
    setPointerCapture() {}
    showModal() { this.open = true; }
    close() { this.open = false; }
    getContext() { return { setTransform() {}, clearRect() {}, fillRect() {}, beginPath() {}, moveTo() {}, lineTo() {}, stroke() {}, fill() {}, arc() {}, setLineDash() {}, fillText() {} }; }
    querySelectorAll(sel) {
      const out = [];
      const walk = (n) => { for (const c of n.children) { if (c.tagName !== '#TEXT') { if (matchSel(c, sel)) out.push(c); walk(c); } } };
      walk(this);
      return out;
    }
    querySelector(sel) { return this.querySelectorAll(sel)[0] || null; }
    closest(sel) { let p = this; while (p && p !== root) { if (matchSel(p, sel)) return p; p = p.parentNode; } return null; }
    contains(el) { let p = el; while (p) { if (p === this) return true; p = p.parentNode; } return false; }
  }

  const root = new FakeEl('body');
  const ensureId = (id, tag = 'div', cls = '') => {
    const e = new FakeEl(tag, id);
    if (cls) e.className = cls;
    root.append(e);
    return e;
  };
  for (const [id, tag, cls] of [
    ['status', 'span', 'status'], ['btnConnect', 'button'], ['btnSave', 'button'],
    ['btnMenu', 'button'], ['cfgMenu', 'div'], ['btnBackup', 'button'], ['btnRestore', 'button'],
    ['backupHint', 'small'], ['btnFactory', 'button'], ['btnFirmware', 'button'],
    ['modeSel', 'div'], ['presetSel', 'div'], ['presetName', 'input'], ['presetKnob', 'div'],
    ['masterKnob', 'div', 'mestre'], ['modeNote', 'p'], ['chain', 'div'], ['feet', 'div'],
    ['editor', 'section'], ['toast', 'div'], ['dlg', 'dialog'], ['dlgTitle', 'h2'],
    ['dlgText', 'div'], ['dlgYes', 'button'], ['dlgNo', 'button'], ['dlgFrase', 'p'],
    ['dlgFraseTxt', 'b'], ['dlgInput', 'input'], ['dlgAviso', 'small'], ['fwDlg', 'dialog'],
    ['fwPatch', 'select'], ['fwRel', 'pre'], ['fwLog', 'pre'], ['fwStatus', 'button'],
    ['fwStatusTxt', 'span'], ['fwBackup', 'button'], ['fwPlano', 'button'], ['fwGravar', 'button'],
    ['fwVoltar', 'button'], ['fwFabPlano', 'button'], ['fwFabCodigo', 'button'],
    ['fwFabSetor0', 'button'], ['fwFabForcar', 'input'], ['fwFechar', 'button'],
    ['saveDlg', 'dialog'], ['saveDestBox', 'span'], ['saveName', 'input'],
    ['saveInfo', 'p'], ['saveNo', 'button'], ['saveYes', 'button'],
  ]) ensureId(id, tag, cls);
  const cfg = new FakeEl('div'); cfg.className = 'cfg'; root.append(cfg);

  const docListeners = new Map();
  const document = {
    body: root,
    get activeElement() { return activeElement; },
    createElement: (t) => new FakeEl(t),
    querySelector: (s) => {
      if (/^#[a-zA-Z0-9_-]+$/.test(s)) return byId.get(s.slice(1)) || root.querySelector(s);
      return root.querySelector(s);
    },
    querySelectorAll: (s) => root.querySelectorAll(s),
    addEventListener: (ev, fn) => { if (!docListeners.has(ev)) docListeners.set(ev, []); docListeners.get(ev).push(fn); },
  };
  return { document, byId, getActive: () => activeElement };
}

(async () => {
  const { document, byId, getActive } = criarShimDom();
  const timers = new Set(), intervals = new Set();
  const trackTimeout = (fn, ms) => { const id = setTimeout(() => { timers.delete(id); fn(); }, ms); timers.add(id); return id; };
  const trackInterval = (fn, ms) => { const id = setInterval(fn, ms); intervals.add(id); return id; };

  // Pedal falso em memoria (RAM + banco + flash 0x72000)
  const flash72 = new Uint8Array(0x1000).fill(0xff);
  const fabBank = [7, 7, 9, 5, 0x34, 0x41, 0x14, 0x1e, 7, 4, 1, 1, 1, 0, 0, 0,
    4, 2, 5, 5, 0x2c, 0x46, 0x17, 0x1e, 7, 5, 1, 1, 1, 0, 0, 0,
    1, 7, 7, 5, 0x34, 0x6f, 0x14, 0x0c, 5, 2, 1, 1, 1, 0, 0, 0];
  flash72.set(fabBank, 0);
  flash72.set([0x78, 0x56, 0x34, 0x12], 0x3c);

  const ram = new Map();
  const ramAddr = (a) => (a - P.ESTADO.base) >>> 0;
  const setRamBytes = (addr, arr) => arr.forEach((b, i) => ram.set((ramAddr(addr) + i) >>> 0, b & 0xff));
  const getRamBytes = (addr, len) => Array.from({ length: len }, (_, i) => ram.get((ramAddr(addr) + i) >>> 0) || 0);
  const resetPedal = (comMv01) => {
    ram.clear();
    setRamBytes(0x80cb04 + 5, [100]); // knob fisico master = 100
    setRamBytes(P.ESTADO.preset, [0]);
    setRamBytes(P.ESTADO.modo, [0]); // LIVE
    setRamBytes(P.ESTADO.live, fabBank.slice(0, 16));
    if (comMv01) {
      setRamBytes(0x80bf40, [
        0x31, 0x30, 0x56, 0x4d, 127, 0, 0, 0,
        0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00,
      ]);
    }
  };
  resetPedal(false);

  const txWrites = [];
  function responderPedal(bytes) {
    const m = P.parse(bytes); if (!m) return null;
    const c = m.content;
    if (m.type === 0x11) return P.frame(0x11, [...Buffer.from('SINCO-CubeBaby'), 0, 1, 0x13]);
    if (m.type === 0x23) {
      const mem = c[0], a = le32(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16);
      let d;
      if (mem === 0 && a >= 0x72000 && a + n <= 0x73000) d = Array.from(flash72.slice(a - 0x72000, a - 0x72000 + n));
      else if (mem === 0) d = Array.from(up.slice(0x100 + a, 0x100 + a + n));
      else if (mem === 5) d = fabBank.slice(a, a + n);
      else d = Array.from({ length: n }, (_, i) => ram.get((a + i) >>> 0) || 0);
      return P.frame(0x23, [mem, ...c.slice(1, 5), c[5], c[6], c[7], ...d]);
    }
    if (m.type === 0x22) {
      const mem = c[0], a = le32(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16), d = c.slice(8, 8 + n);
      if (mem === 4) {
        txWrites.push({ off: a, dados: d.slice() });
        d.forEach((v, i) => ram.set((a + i) >>> 0, v));
      }
      return P.frame(0x00, [0]);
    }
    return P.frame(0x00, [1]);
  }

  const entradaMidi = { id: 'in', name: 'USB-Midi falso', onmidimessage: null };
  const saidaMidi = {
    id: 'out', name: 'USB-Midi falso',
    send(d) {
      const resp = responderPedal(Array.from(d));
      if (resp && entradaMidi.onmidimessage) queueMicrotask(() => entradaMidi.onmidimessage({ data: Uint8Array.from(resp) }));
    },
  };

  const store = new Map();
  const sandbox = {
    window: null,
    document,
    navigator: { requestMIDIAccess: async () => ({ inputs: new Map([['in', entradaMidi]]), outputs: new Map([['out', saidaMidi]]), onstatechange: null }) },
    localStorage: { getItem: (k) => store.get(k) ?? null, setItem: (k, v) => store.set(k, String(v)) },
    fetch: async (url) => url === '/firmware.up' ? { ok: true, arrayBuffer: async () => up.buffer.slice(up.byteOffset, up.byteOffset + up.byteLength) } : { ok: false },
    URL: { createObjectURL: () => 'blob:fake', revokeObjectURL: () => {} },
    Blob: class { constructor(parts) { this.parts = parts; } },
    location: { href: 'http://localhost/' },
    setTimeout: trackTimeout,
    clearTimeout: (id) => { timers.delete(id); clearTimeout(id); },
    setInterval: trackInterval,
    clearInterval: (id) => { intervals.delete(id); clearInterval(id); },
    Date, Math, Array, Uint8Array, Float32Array, Float64Array, DataView, ArrayBuffer, Map, Set, Proxy, Promise, Error, Number, String, Boolean, JSON, Object, RegExp,
    console,
  };
  sandbox.window = sandbox;
  sandbox.CubeProto = P;
  vm.createContext(sandbox);
  vm.runInContext(js, sandbox, { filename: 'studio.html' });

  const st = sandbox.__studio;
  ok(Boolean(st && st.state), 'studio.html inicializado no shim DOM');

  const esperarConexao = async () => {
    for (let i = 0; i < 80; i++) {
      if (!st.ocupado && st.conectado()) break;
      await new Promise((r) => setTimeout(r, 15));
    }
  };
  const esperarFila = () => new Promise((r) => setTimeout(r, 30));

  // 8/12: o Studio conecta sozinho ao abrir; espera essa conexão e desconecta antes de preparar cada caso
  await esperarConexao();
  ok(st.conectado() && byId.get('btnConnect').hidden, 'conexão automática ao abrir a página (sem botão)');
  st.desconectar();

  // Caso A: pedal SEM MV01 (firmware original / 1.0.1 / 1.0.2)
  resetPedal(false);
  txWrites.length = 0;
  await st.conectarAuto();
  await esperarConexao();
  ok(st.conectado() && st.state.masterCtrl && st.state.masterCtrl.suportado === false,
    'fallback: conecta em pedal sem MV01 com masterCtrl.suportado = false');
  ok(byId.get('masterKnob').classList.contains('mestre'),
    'fallback: #masterKnob mantem classe .mestre');
  const dialFb = byId.get('masterKnob').querySelector('.dial');
  ok(dialFb && dialFb.getAttribute('aria-valuetext') === '79%',
    'fallback: #masterKnob mostra knob fisico (100/127 = 79%)');
  dialFb.dispatch('keydown', { key: 'ArrowUp' });
  await esperarFila();
  ok(txWrites.length === 0 && /firmware novo/.test(byId.get('toast').textContent),
    'fallback: girar Master exibe toast de firmware novo e nao escreve em 0x80BF44');

  // Desconectar limpa estado
  st.desconectar();
  await esperarFila();
  ok(!st.conectado() && st.state.masterCtrl === null && byId.get('masterKnob').classList.contains('mestre'),
    'desconectar: limpa state.masterCtrl e restaura .mestre');

  // Caso B: pedal COM MV01 (cubebaby_plus_103) em LIVE
  resetPedal(true);
  txWrites.length = 0;
  await st.conectarAuto();
  await esperarConexao();
  ok(st.conectado() && st.state.masterCtrl && st.state.masterCtrl.suportado === true && st.state.masterCtrl.valor === 127,
    'cubebaby_plus_103: detecta MV01 automaticamente (valor inicial 127)');
  ok(!byId.get('masterKnob').classList.contains('mestre'),
    'cubebaby_plus_103: #masterKnob remove classe .mestre (desbloqueado)');

  const dial1 = byId.get('masterKnob').querySelector('.dial');
  dial1.focus();
  dial1.dispatch('keydown', { key: 'ArrowDown' });
  await esperarFila();
  const offMaster = (0x80bf44 - P.ESTADO.base) >>> 0;
  ok(st.state.masterCtrl.valor === 126 &&
    txWrites.some((w) => w.off === offMaster && w.dados.length === 1 && w.dados[0] === 126) &&
    getRamBytes(0x80bf44, 1)[0] === 126,
  'cubebaby_plus_103 LIVE: ajustar Master envia escrita 1 B em 0x80BF44 (=126)');
  ok(!byId.get('btnSave').textContent.includes('●'),
    'cubebaby_plus_103: ajustar Master nao marca preset como nao salvo');

  // Protecao contra perda de foco/arraste durante polling + ruido no knob fisico
  dial1.focus();
  dial1.dispatch('pointerdown', { pointerId: 1, clientY: 100 });
  dial1.dispatch('pointermove', { clientY: 120, shiftKey: false });
  const valorDuranteArraste = st.state.masterCtrl.valor;
  ok(valorDuranteArraste < 126, 'arraste no #masterKnob altera valor (' + valorDuranteArraste + ')');
  st.aplicarEstado({
    modo: 0, preset: 0, master: 98, live: fabBank.slice(0, 16),
    masterCtrl: { suportado: true, magic: 0x4d563031, valor: 127, flags: 0, versao: 0x00010003, atualQ16: 65536 },
  }, false);
  ok(byId.get('masterKnob').querySelector('.dial') === dial1 && getActive() === dial1 &&
    st.state.masterCtrl.valor === valorDuranteArraste,
  'protecao de foco/arraste: aplicarEstado durante arraste preserva node .dial, foco e valor editado');
  dial1.dispatch('pointerup', { pointerType: 'mouse' });
  await esperarFila();

  // Caso C: Modo PRESET + aviso unico de knob fisico mudo
  txWrites.length = 0;
  byId.get('toast').textContent = '';
  st.aplicarEstado({
    modo: 1, preset: 0, master: 2, live: fabBank.slice(0, 16),
    masterCtrl: { suportado: true, magic: 0x4d563031, valor: valorDuranteArraste, flags: 0, versao: 0x00010003, atualQ16: 65536 },
  }, false);
  const dialPreset = byId.get('masterKnob').querySelector('.dial');
  dialPreset.focus();
  dialPreset.dispatch('keydown', { key: 'ArrowUp' });
  await esperarFila();
  const vUp1 = st.state.masterCtrl.valor;
  ok(vUp1 === valorDuranteArraste + 1 &&
    txWrites.some((w) => w.off === offMaster && w.dados[0] === vUp1) &&
    !/LIVE/.test(byId.get('toast').textContent) &&
    !byId.get('btnSave').textContent.includes('●'),
  'cubebaby_plus_103 PRESET: Master continua editavel via mem 4 sem erro de LIVE nem sujar preset');
  const avisoMute1 = byId.get('toast').textContent;
  ok(/mudo|físico/i.test(avisoMute1) && /mudo|físico/i.test(byId.get('masterKnob').title),
    'cubebaby_plus_103 PRESET: avisa quando knob fisico esta mudo (< 5)');

  byId.get('toast').textContent = '';
  dialPreset.dispatch('keydown', { key: 'ArrowUp' });
  await esperarFila();
  ok(byId.get('toast').textContent === '',
    'cubebaby_plus_103 PRESET: aviso de knob fisico mudo nao repete (anti-spam)');

  // Reset do flag quando knob fisico volta >= 5 e cai novamente < 5
  st.aplicarEstado({
    modo: 1, preset: 0, master: 60, live: fabBank.slice(0, 16),
    masterCtrl: { suportado: true, magic: 0x4d563031, valor: st.state.masterCtrl.valor, flags: 0, versao: 0x00010003, atualQ16: 65536 },
  }, false);
  st.aplicarEstado({
    modo: 1, preset: 0, master: 1, live: fabBank.slice(0, 16),
    masterCtrl: { suportado: true, magic: 0x4d563031, valor: st.state.masterCtrl.valor, flags: 0, versao: 0x00010003, atualQ16: 65536 },
  }, false);
  byId.get('masterKnob').querySelector('.dial').dispatch('keydown', { key: 'ArrowUp' });
  await esperarFila();
  ok(/mudo|físico/i.test(byId.get('toast').textContent),
    'cubebaby_plus_103 PRESET: aviso volta a disparar apos knob fisico sair e retornar para mudo');

  // Caso D: chamada sintetica sem e.masterCtrl nao quebra
  let semMasterOk = false;
  try {
    st.aplicarEstado({ modo: 0, preset: 0, master: 90, live: fabBank.slice(0, 16) }, false);
    semMasterOk = true;
  } catch (e) { console.log(e); }
  ok(semMasterOk, 'aplicarEstado sem e.masterCtrl nao lanca excecao');

  // Desconectar final e limpar timers do shim
  st.desconectar();
  await esperarFila();
  for (const id of [...intervals]) clearInterval(id);
  for (const id of [...timers]) clearTimeout(id);

  console.log(falhas ? falhas + ' FALHA(S)' : 'TODOS OS TESTES OK');
  process.exit(falhas ? 1 : 0);
})();
