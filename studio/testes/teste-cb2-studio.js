// Testes do Cube Baby Studio 2.0 (sem navegador nem hardware):
//  1) studio/protocolo.js: codec CB2 64 B, travas RAM 0x80BE00..0x80BF30, Delay ms/BPM/PP, 120 split minimax, aviso estéreo->mono;
//  2) studio/simulador-v2.js: 6 mods mono/estéreo, 3 delays mono/ping-pong, 5 reverbs mono/estéreo, Amp EQ3/Tone/Master, colapso estéreo->mono e saída mono global;
//  3) studio/studio.html (vm + shim DOM): ordem livre, #stereoWarn, Saída Mono, Tap Tempo, export/import JSON, conexão CB2 e salvarBancoCb2 (flash 0x5F000 + releitura 2x).
// Uso: node studio/testes/teste-cb2-studio.js
'use strict';
const fs = require('fs');
const path = require('path');
const vm = require('vm');
const crypto = require('crypto');

const RAIZ = path.resolve(__dirname, '..', '..');
const CAM = require(path.join(RAIZ, 'ferramentas', 'caminhos.js'));
const P = require(path.join(CAM.STUDIO, 'protocolo.js'));
const SimV2 = require(path.join(CAM.STUDIO, 'simulador-v2.js'));

const upPath = fs.existsSync(CAM.UP_A) ? CAM.UP_A : null;
const up = upPath ? fs.readFileSync(upPath) : null;
const html = fs.readFileSync(path.join(CAM.STUDIO, 'studio.html'), 'utf8');

let falhas = 0;
const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const le32 = (b, o) => (b[o] | (b[o + 1] << 8) | (b[o + 2] << 16) | (b[o + 3] << 24)) >>> 0;
const rms = (arr) => Math.sqrt(arr.reduce((s, v) => s + v * v, 0) / Math.max(1, arr.length));
const maxDiff = (a, b) => {
  let m = 0;
  for (let i = 0; i < Math.min(a.length, b.length); i++) m = Math.max(m, Math.abs(a[i] - b[i]));
  return m;
};

function testarProtocolo() {
  const custom = {
    ordem: [3, 0, 2, 1, 4],
    ativos: 0x1f,
    ampType: 6,
    ampGain: 82,
    ampBass: 61,
    ampMid: 42,
    ampTreble: 73,
    ampMaster: 58,
    ampFlags: 0,
    ampToneFab: 11,
    ampKnobMap: 3,
    cabSlot: 5,
    modTipo: 2,
    modFlags: 0x25, // stereo=1, lfo=2 (Serra), stages=2 (6 estagios)
    modRate: 64,
    modDepth: 71,
    modMix: 55,
    modFb: 48,
    modFmin: 19,
    modFmax: 84,
    modKnobMap: 2,
    revKnobMap: 1,
    presetVol: 93,
    modLfoForma: 35,
    dlyTimeMs: 410,
    dlyBpm: 132,
    dlyTipo: 2,
    dlyFlags: 3, // ping-pong + BPM
    dlyFigura: 1,
    dlyFb: 44,
    dlyMix: 38,
    dlyModRate: 45,
    dlyModDepth: 65,
    revTipo: 4,
    revFlags: 1,
    revDecay: 79,
    revMix: 46,
    revTone: 52,
    revMod: 68,
    nome: 'Lead Cloud',
  };
  const enc = P.encodeCb2Preset(custom);
  ok(enc instanceof Uint8Array && enc.length === 64, 'protocolo CB2: encodeCb2Preset gera 64 bytes');
  const dec = P.decodeCb2Preset(enc);
  ok(dec.ordem.join(',') === '3,0,2,1,4' && dec.ampType === 6 && dec.ampFlags === 0 && dec.ampToneFab === 11 &&
    dec.modFlags === 0x25 && dec.dlyBpm === 132 && dec.revTipo === 4 && dec.revMod === 68 && dec.nome === 'Lead Cloud',
    'protocolo CB2: round-trip 64 B preserva todos os campos');

  // Travas RAM 0x80BE00..0x80BF30
  const hdrReq = P.parse(P.cb2ReadHeaderRequest());
  ok(hdrReq && hdrReq.type === 0x23 && hdrReq.content[0] === 4 && le32(hdrReq.content, 1) === ((P.CB2_CTRL.base - P.ESTADO.base) >>> 0),
    'cb2ReadHeaderRequest: mem 4 em CB2_CTRL.base (0x80BE00)');
  const liveReq = P.parse(P.cb2ReadLiveRequest());
  ok(liveReq && liveReq.type === 0x23 && le32(liveReq.content, 1) === ((P.CB2_CTRL.live - P.ESTADO.base) >>> 0),
    'cb2ReadLiveRequest: mem 4 em CB2_CTRL.live (0x80BE20)');
  const b2Req = P.parse(P.cb2ReadBancoRequest(2));
  ok(b2Req && b2Req.type === 0x23 && le32(b2Req.content, 1) === ((P.CB2_CTRL.banco + 128 - P.ESTADO.base) >>> 0),
    'cb2ReadBancoRequest(2): mem 4 em 0x80BEE0');
  const mReq = P.parse(P.cb2ReadMeterRequest());
  const decMeter = P.decodeCb2Meter([252, 128, 64, 2, 0x90, 0x01, 0x2c, 0x01]);
  ok(mReq && mReq.type === 0x23 && le32(mReq.content, 1) === ((P.CB2_CTRL.meter - P.ESTADO.base) >>> 0) &&
     decMeter.inClip && !decMeter.outLClip && !decMeter.outRClip && decMeter.corte === 2 &&
     decMeter.cpuN0Us === 400 && decMeter.cpuN1Us === 300,
    'cb2ReadMeterRequest / decodeCb2Meter: le 0x80BF30 (8 B) com clip e CPU us');

  for (const [desc, fn] of [
    ['cb2ReadBancoRequest(3)', () => P.cb2ReadBancoRequest(3)],
    ['cb2ReadBancoRequest(-1)', () => P.cb2ReadBancoRequest(-1)],
    ['cb2WriteLiveRequest(63 B)', () => P.cb2WriteLiveRequest(new Array(63).fill(0))],
    ['cb2WriteBancoRequest(3, 64 B)', () => P.cb2WriteBancoRequest(3, new Array(64).fill(0))],
    ['cb2SendCmdRequest(0)', () => P.cb2SendCmdRequest(0, 0xff)],
    ['cb2SendCmdRequest(4)', () => P.cb2SendCmdRequest(4, 0xff)],
  ]) {
    let jogou = false;
    try { fn(); } catch (e) { jogou = true; }
    ok(jogou, 'trava CB2 recusa: ' + desc);
  }

  // Delay efetivo (Livre, BPM, Ping-Pong cap 255 ms; mono 511 ms desde 10/12)
  const dMono = P.cb2DelayEffectiveMs({ dlyTimeMs: 500, dlyBpm: 120, dlyFlags: 0, dlyFigura: 0 });
  const dBpmMono = P.cb2DelayEffectiveMs({ dlyTimeMs: 320, dlyBpm: 120, dlyFlags: 2, dlyFigura: 0 });
  const dBpmPp = P.cb2DelayEffectiveMs({ dlyTimeMs: 320, dlyBpm: 120, dlyFlags: 3, dlyFigura: 0 });
  ok(dMono.ms === 500 && !dMono.capado && dBpmMono.ms === 500 && dBpmPp.capado && dBpmPp.tetoMs === 255 && dBpmPp.ms === 255 && dBpmPp.amostras === 6120,
    'cb2DelayEffectiveMs: 500 ms mono, BPM 120 1/4 = 500 ms, Ping-Pong limita em 255 ms (6120 amostras)');
  const dVelho = P.cb2DelayEffectiveMs({ dlyTimeMs: 682, dlyBpm: 120, dlyFlags: 0, dlyFigura: 0 });
  ok(dVelho.amostras === 511 * 24 && dVelho.tetoMs === 511,
    'cb2DelayEffectiveMs: preset antigo de 682 ms cai para 511 ms (12264 amostras)');

  // 120 permutações da cadeia livre: Amp (0) e IR (1) sempre em núcleos opostos
  const perms = [];
  (function gen(a, cur) {
    if (!a.length) return perms.push(cur);
    for (let i = 0; i < a.length; i++) gen(a.filter((_, k) => k !== i), cur.concat(a[i]));
  })([0, 1, 2, 3, 4], []);
  let splitsOk = perms.length === 120;
  for (const ord of perms) {
    const sp = P.cb2MinimaxSplit({ ordem: ord, ativos: 31, dlyTipo: 0, revTipo: 4 });
    const pAmp = ord.indexOf(0), pIr = ord.indexOf(1);
    if (!(sp.corte >= 1 && sp.corte <= 4 && (pAmp < sp.corte) !== (pIr < sp.corte))) { splitsOk = false; break; }
  }
  ok(splitsOk, 'cb2MinimaxSplit: todas as 120 permutacoes mantem Amp e IR em nucleos opostos');

  const avOff = P.cb2HasStereoBeforeMono({ ordem: [0, 1, 2, 3, 4], ativos: 31, modFlags: 1, dlyFlags: 1, revFlags: 1 });
  const avOn = P.cb2HasStereoBeforeMono({ ordem: [2, 0, 1, 3, 4], ativos: 31, modFlags: 1, dlyFlags: 0, revFlags: 1 });
  ok(!avOff.aviso && avOn.aviso && avOn.destinoMono.includes('Amp') && avOn.blocos.includes('Modulação'),
    'cb2HasStereoBeforeMono: detecta Mod estério antes do Amp e silencia após Amp+IR');
}

function testarSimuladorV2() {
  const riff = SimV2.gerarRiffTeste(0.6, 48000);
  const resCtx = up ? { up } : {};
  const mk = (ov) => ({ ...P.cb2DefaultPreset(0), ativos: 0, ordem: [0, 1, 2, 3, 4], ...ov });

  // 7 tipos de modulação (6 + Dimension): mono L==R, estéreo L!=R
  let modsOk = true;
  for (let t = 0; t < 7; t++) {
    const mMono = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: t, modFlags: 0, modRate: 60, modDepth: 80, modMix: 75 }), resCtx);
    const mSt = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: t, modFlags: 1, modRate: 60, modDepth: 80, modMix: 75 }), resCtx);
    if (maxDiff(mMono.L, mMono.R) > 1e-6 || maxDiff(mSt.L, mSt.R) < 1e-3 || rms(mSt.L) < 1e-3) {
      modsOk = false;
      console.log('  detalhe mod', t, maxDiff(mMono.L, mMono.R), maxDiff(mSt.L, mSt.R));
    }
  }
  ok(modsOk, 'simulador-v2: todos os 7 tipos de modulação (inclui Dimension) geram Mono (L=R) e Estéreo (L!=R)');

  // Dimension: 4 modos fixos (largura estéreo cresce do modo 1 ao 4), mix 0 = seco, codec guarda o tipo 6
  {
    const larg = [0, 1, 2, 3].map((m) => {
      const r = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: 6, modFlags: 1 | (m << 4), modMix: 60 }), resCtx);
      return maxDiff(r.L, r.R);
    });
    ok(larg.every((v) => v > 1e-3) && larg[3] > larg[0], 'simulador-v2: Dimension estéreo separa L/R e o modo 4 é mais largo que o modo 1 (' + larg.map((v) => v.toFixed(3)).join(' / ') + ')');
    const seco = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: 6, modFlags: 1, modMix: 0 }), resCtx);
    const nada = SimV2.processar(riff, mk({ ativos: 0 }), resCtx);
    ok(maxDiff(seco.L, nada.L) < 1e-9 && maxDiff(seco.R, nada.R) < 1e-9, 'simulador-v2: Dimension com Mix 0 devolve o sinal seco');
    const dec = P.decodeCb2Preset(P.encodeCb2Preset({ ...P.cb2DefaultPreset(0), modTipo: 6, modFlags: 0x31 }));
    ok(dec.modTipo === 6 && dec.modFlags === 0x31 && P.CB2_MOD_TIPOS[6] === 'Dimension', 'codec 64 B guarda modTipo 6 (Dimension) e o modo em modFlags');
  }

  // 3 tipos de delay: Digital/Analog/Tape, Mono e Ping-Pong
  const imp = SimV2.gerarImpulso(Math.round(48000 * 0.45));
  const peakWin = (arr, ini, fim) => { let m = 0; for (let i = ini; i < fim; i++) m = Math.max(m, Math.abs(arr[i])); return m; };
  let dlyOk = true;
  for (let t = 0; t < 3; t++) {
    const dM = SimV2.processar(imp, mk({ ativos: 1 << 3, dlyTipo: t, dlyFlags: 0, dlyTimeMs: 100, dlyFb: 50, dlyMix: 60 }), resCtx);
    const dP = SimV2.processar(imp, mk({ ativos: 1 << 3, dlyTipo: t, dlyFlags: 1, dlyTimeMs: 100, dlyFb: 50, dlyMix: 60 }), resCtx);
    const mL1 = peakWin(dP.L, 4750, 4900), mR1 = peakWin(dP.R, 4750, 4900);
    const mL2 = peakWin(dP.L, 9500, 9700), mR2 = peakWin(dP.R, 9500, 9700);
    if (maxDiff(dM.L, dM.R) > 1e-6 || !(mL1 > 0.05 && mR1 < 1e-3 && mL2 < 1e-3 && mR2 > 0.02)) {
      dlyOk = false;
      console.log('  detalhe delay', t, mL1, mR1, mL2, mR2);
    }
  }
  ok(dlyOk, 'simulador-v2: 3 delays (Digital/Analog/Tape) em Mono (L=R) e Ping-Pong (L->R alternado)');

  // 5 tipos de reverb: Mono vs Estéreo + modulação na cauda
  let revOk = true;
  for (let t = 0; t < 5; t++) {
    const rM = SimV2.processar(imp, mk({ ativos: 1 << 4, revTipo: t, revFlags: 0, revDecay: 75, revMix: 65, revTone: 70, revMod: 50 }), resCtx);
    const rS = SimV2.processar(imp, mk({ ativos: 1 << 4, revTipo: t, revFlags: 1, revDecay: 75, revMix: 65, revTone: 70, revMod: 50 }), resCtx);
    if (maxDiff(rM.L, rM.R) > 1e-6 || maxDiff(rS.L, rS.R) < 1e-4) revOk = false;
  }
  const rMod0 = SimV2.processar(riff, mk({ ativos: 1 << 4, revTipo: 4, revFlags: 1, revDecay: 80, revMix: 60, revMod: 0 }), resCtx);
  const rMod90 = SimV2.processar(riff, mk({ ativos: 1 << 4, revTipo: 4, revFlags: 1, revDecay: 80, revMix: 60, revMod: 90 }), resCtx);
  const tailRms = (mx) => {
    const r = SimV2.processar(imp, mk({ ativos: 1 << 4, revTipo: 2, revFlags: 1, revDecay: 75, revMix: mx }), resCtx);
    return rms(r.L.slice(4096, 16384));
  };
  ok(revOk && maxDiff(rMod0.L, rMod90.L) > 1e-3 && tailRms(25) < tailRms(50) && tailRms(50) < tailRms(75),
    'simulador-v2: 5 reverbs Mono/Estéreo, modulação na cauda e Mix 25->50->75 crescente');

  // LFO morph contínuo e Delay mod Rate/Depth
  const l0 = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: 1, modLfoForma: 0, modDepth: 90, modMix: 100 }), resCtx);
  const l25 = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: 1, modLfoForma: 25, modDepth: 90, modMix: 100 }), resCtx);
  const l100 = SimV2.processar(riff, mk({ ativos: 1 << 2, modTipo: 1, modLfoForma: 100, modDepth: 90, modMix: 100 }), resCtx);
  const dm0 = SimV2.processar(riff, mk({ ativos: 1 << 3, dlyTimeMs: 120, dlyFb: 60, dlyMix: 60, dlyModDepth: 0 }), resCtx);
  const dm90 = SimV2.processar(riff, mk({ ativos: 1 << 3, dlyTimeMs: 120, dlyFb: 60, dlyMix: 60, dlyModRate: 70, dlyModDepth: 90 }), resCtx);
  ok(maxDiff(l0.L, l25.L) > 1e-3 && maxDiff(l25.L, l100.L) > 1e-3 && maxDiff(dm0.L, dm90.L) > 1e-3,
    'simulador-v2: LFO morph contínuo (0/25/100) e Delay mod Rate/Depth ativos');

  // Amp: EQ3 boost/cut + Tone fábrica toggle + Master dB
  const aLow = SimV2.processar(riff, mk({ ativos: 1, ampType: 0, ampFlags: 1, ampBass: 0, ampMaster: 50 }), resCtx);
  const aHi = SimV2.processar(riff, mk({ ativos: 1, ampType: 0, ampFlags: 1, ampBass: 100, ampMaster: 50 }), resCtx);
  const aFab1 = SimV2.processar(riff, mk({ ativos: 1, ampType: 3, ampFlags: 0, ampToneFab: 1, ampMaster: 50 }), resCtx);
  const aFab14 = SimV2.processar(riff, mk({ ativos: 1, ampType: 3, ampFlags: 0, ampToneFab: 14, ampMaster: 50 }), resCtx);
  const aMst0 = SimV2.processar(riff, mk({ ativos: 1, ampType: 0, ampMaster: 0 }), resCtx);
  const aMst100 = SimV2.processar(riff, mk({ ativos: 1, ampType: 0, ampMaster: 100 }), resCtx);
  ok(rms(aHi.L) > rms(aLow.L) && maxDiff(aFab1.L, aFab14.L) > 1e-3 && rms(aMst100.L) > rms(aMst0.L) * 4,
    'simulador-v2: Amp EQ3, Tone fábrica e Master funcionam conforme esperado');

  // Colapso estéreo -> mono antes de Amp + saída global mono
  const stAntes = SimV2.processar(riff, mk({ ordem: [2, 0, 1, 3, 4], ativos: (1 << 2) | (1 << 0), modTipo: 5, modFlags: 1, modMix: 75 }), resCtx);
  ok(stAntes.stereoAntesMono && !stAntes.isStereo && maxDiff(stAntes.L, stAntes.R) < 1e-6,
    'simulador-v2: Mod estéreo antes do Amp soma para mono (L+R)/2');

  const stGlobalMono = SimV2.processar(riff, mk({ ordem: [0, 1, 2, 3, 4], ativos: (1 << 4), revTipo: 2, revFlags: 1 }), resCtx, { saidaMono: true });
  ok(!stGlobalMono.isStereo && maxDiff(stGlobalMono.L, stGlobalMono.R) < 1e-6,
    'simulador-v2: Saída Mono global soma L e R ao final da cadeia');
}

function criarShimDom() {
  const byId = new Map();
  let activeElement = null;
  class ClassList {
    constructor(el) { this.el = el; }
    _list() { return (this.el._attrs.class || '').split(/\s+/).filter(Boolean); }
    _set(arr) { this.el._attrs.class = arr.join(' '); }
    add(...c) { const s = new Set(this._list()); c.forEach((x) => s.add(x)); this._set([...s]); }
    remove(...c) { const rm = new Set(c); this._set(this._list().filter((x) => !rm.has(x))); }
    toggle(c, f) { const h = this.contains(c); const on = f == null ? !h : Boolean(f); if (on) this.add(c); else this.remove(c); return on; }
    contains(c) { return this._list().includes(c); }
  }
  function matchSel(el, sel) {
    const parts = sel.trim().split(/\s+/);
    if (parts.length > 1) {
      if (!matchSel(el, parts[parts.length - 1])) return false;
      let p = el.parentNode;
      for (let i = parts.length - 2; i >= 0; i--) {
        while (p && !matchSel(p, parts[i])) p = p.parentNode;
        if (!p) return false;
        p = p.parentNode;
      }
      return true;
    }
    let s = parts[0];
    if (s.startsWith('#')) { const m = s.match(/^#([a-zA-Z0-9_-]+)/); if (!m || el.id !== m[1]) return false; s = s.slice(m[0].length); }
    const mTag = s.match(/^([a-zA-Z]+)/); if (mTag) { if (el.tagName !== mTag[1].toUpperCase()) return false; s = s.slice(mTag[1].length); }
    for (const [, cls] of s.matchAll(/\.([a-zA-Z0-9_-]+)/g)) if (!el.classList.contains(cls)) return false;
    for (const [, a, v] of s.matchAll(/\[([^\]=]+)(?:="([^"]*)")?\]/g)) {
      const val = el._attrs[a];
      if (v === undefined) { if (!(a in el._attrs)) return false; } else if (val !== v) return false;
    }
    return true;
  }
  class FakeEl {
    constructor(tag, id) {
      this.tagName = tag.toUpperCase(); this._attrs = {}; this.children = []; this.parentNode = null;
      this.listeners = new Map(); this.classList = new ClassList(this);
      this.dataset = new Proxy({}, { get: (_, p) => this._attrs['data-' + String(p)], set: (_, p, v) => { this.setAttribute('data-' + String(p), String(v)); return true; } });
      this.style = { setProperty: () => {}, opacity: '', width: '' };
      this.hidden = false; this.disabled = false; this.readOnly = false; this.checked = false; this.value = '';
      this._text = ''; this._html = ''; this.clientWidth = 320; this.clientHeight = 150; this.width = 320; this.height = 150;
      if (id) this.setAttribute('id', id);
    }
    get id() { return this._attrs.id || ''; }
    set id(v) { this.setAttribute('id', v); }
    get className() { return this._attrs.class || ''; }
    set className(v) { this._attrs.class = String(v || ''); }
    get title() { return this._attrs.title || ''; }
    set title(v) { this._attrs.title = String(v ?? ''); }
    get textContent() { return this.children.length ? this.children.map((c) => c.textContent).join('') : this._text; }
    set textContent(v) { this.children = []; this._text = String(v ?? ''); }
    get innerHTML() { return this._html; }
    set innerHTML(v) { this.children = []; this._html = String(v ?? ''); this._text = ''; }
    get isConnected() { let p = this; while (p) { if (p === root) return true; p = p.parentNode; } return false; }
    setAttribute(k, v) { this._attrs[k] = String(v); if (k === 'id') byId.set(String(v), this); if (k === 'hidden') this.hidden = true; if (k === 'disabled') this.disabled = true; }
    removeAttribute(k) { delete this._attrs[k]; if (k === 'hidden') this.hidden = false; if (k === 'disabled') this.disabled = false; }
    getAttribute(k) { return Object.prototype.hasOwnProperty.call(this._attrs, k) ? this._attrs[k] : null; }
    append(...kids) {
      for (const k of kids) {
        if (k == null || k === false) continue;
        if (typeof k === 'string' || typeof k === 'number') { const t = new FakeEl('#text'); t._text = String(k); t.parentNode = this; this.children.push(t); }
        else { if (k.parentNode) k.parentNode.children = k.parentNode.children.filter((x) => x !== k); k.parentNode = this; this.children.push(k); }
      }
    }
    prepend(...kids) { const prev = this.children.slice(); this.children = []; this.append(...kids); this.children.push(...prev); }
    replaceChildren(...kids) { this.children = []; this._text = ''; this.append(...kids); }
    replaceWith(n) { if (!this.parentNode) return; const i = this.parentNode.children.indexOf(this); if (i >= 0) { n.parentNode = this.parentNode; this.parentNode.children.splice(i, 1, n); } }
    remove() { if (this.parentNode) this.parentNode.children = this.parentNode.children.filter((x) => x !== this); this.parentNode = null; }
    insertAdjacentHTML() {}
    addEventListener(ev, fn) { if (!this.listeners.has(ev)) this.listeners.set(ev, []); this.listeners.get(ev).push(fn); }
    dispatch(ev, obj = {}) { const e = { target: this, preventDefault: () => {}, stopPropagation: () => {}, ...obj }; const prop = this['on' + ev]; if (typeof prop === 'function') prop(e); for (const fn of (this.listeners.get(ev) || [])) fn(e); }
    focus() { activeElement = this; }
    click() { this.dispatch('click'); }
    setPointerCapture() {}
    showModal() { this.open = true; }
    close() { this.open = false; }
    getContext() { return { setTransform() {}, clearRect() {}, fillRect() {}, beginPath() {}, moveTo() {}, lineTo() {}, stroke() {}, fill() {}, arc() {}, setLineDash() {}, fillText() {} }; }
    querySelectorAll(sel) {
      const out = [];
      const walk = (n) => { for (const c of n.children) if (c.tagName !== '#TEXT') { if (matchSel(c, sel)) out.push(c); walk(c); } };
      walk(this); return out;
    }
    querySelector(sel) { return this.querySelectorAll(sel)[0] || null; }
    closest(sel) { let p = this; while (p && p !== root) { if (matchSel(p, sel)) return p; p = p.parentNode; } return null; }
    contains(el) { let p = el; while (p) { if (p === this) return true; p = p.parentNode; } return false; }
  }
  const root = new FakeEl('body');
  const ensureId = (id, tag = 'div', cls = '') => { const e = new FakeEl(tag, id); if (cls) e.className = cls; root.append(e); return e; };
  for (const [id, tag, cls] of [
    ['status', 'span', 'status'], ['btnConnect', 'button'], ['btnSaidaMono', 'button'],
    ['btnSave', 'button'], ['btnMenu', 'button'], ['cfgMenu', 'div'], ['btnBackup', 'button'], ['btnRestore', 'button'],
    ['backupHint', 'small'], ['btnExportJson', 'button'], ['btnImportJson', 'button'], ['btnFactory', 'button'],
    ['btnFirmware', 'button'], ['modeSel', 'div'], ['presetSel', 'div'],
    ['presetName', 'input'], ['presetKnob', 'div'], ['masterKnob', 'div', 'mestre'], ['modeNote', 'p'],
    ['stereoWarn', 'p'], ['chain', 'div'], ['feet', 'div'], ['editor', 'section'], ['toast', 'div'],
    ['dlg', 'dialog'], ['dlgTitle', 'h2'], ['dlgText', 'div'], ['dlgYes', 'button'], ['dlgNo', 'button'],
    ['dlgFrase', 'p'], ['dlgFraseTxt', 'b'], ['dlgInput', 'input'], ['dlgAviso', 'small'],
    ['fwDlg', 'dialog'], ['fwPatch', 'select'], ['fwRel', 'pre'], ['fwLog', 'pre'], ['fwStatus', 'button'],
    ['fwStatusTxt', 'span'], ['fwBackup', 'button'], ['fwPlano', 'button'], ['fwGravar', 'button'],
    ['fwVoltar', 'button'], ['fwFabPlano', 'button'], ['fwFabCodigo', 'button'], ['fwFabSetor0', 'button'],
    ['fwFabForcar', 'input'], ['fwFechar', 'button'], ['saveDlg', 'dialog'], ['saveDestBox', 'span'],
    ['saveName', 'input'], ['saveInfo', 'p'], ['saveNo', 'button'], ['saveYes', 'button'],
    ['previewDlg', 'dialog'], ['prevPlay', 'button'], ['prevDry', 'button'], ['prevWavInput', 'input'],
    ['prevSrcTxt', 'span'], ['prevInfo', 'p'], ['prevValL', 'span'], ['prevBarL', 'b'],
    ['prevValR', 'span'], ['prevBarR', 'b'], ['prevFechar', 'button'],
    ['telemetry', 'div'], ['vuMeters', 'div'], ['vuIn', 'div'], ['vuL', 'div'], ['vuR', 'div'],
    ['clipIn', 'i'], ['clipL', 'i'], ['clipR', 'i'], ['dspMeter', 'div'],
    ['dspN0', 'div'], ['dspN0Txt', 'em'], ['dspN1', 'div'], ['dspN1Txt', 'em'],
  ]) ensureId(id, tag, cls);
  const cfg = new FakeEl('div'); cfg.className = 'cfg'; root.append(cfg);
  const document = {
    body: root,
    get activeElement() { return activeElement; },
    createElement: (t) => new FakeEl(t),
    querySelector: (s) => (/^#[a-zA-Z0-9_-]+$/.test(s) ? (byId.get(s.slice(1)) || root.querySelector(s)) : root.querySelector(s)),
    querySelectorAll: (s) => root.querySelectorAll(s),
    addEventListener: () => {},
  };
  return { document, byId };
}

async function testarStudioUiEPedalCb2() {
  const extJs = [...html.matchAll(/<script\s+src="(studio-[^"]+\.js)"><\/script>/g)].map((m) => fs.readFileSync(path.join(CAM.STUDIO, m[1]), 'utf8'));
  const inlineJs = [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map((m) => m[1]);
  const js = [...extJs, ...inlineJs].join('\n');
  ok(Boolean(js && js.length > 5000), 'studio.html: extraiu script inline principal');

  const { document, byId } = criarShimDom();
  const timers = new Set(), intervals = new Set();
  const trackTimeout = (fn, ms) => { const id = setTimeout(() => { timers.delete(id); fn(); }, ms); timers.add(id); return id; };
  const trackInterval = (fn, ms) => { const id = setInterval(fn, ms); intervals.add(id); return id; };

  const flash72 = new Uint8Array(0x1000).fill(0xff);
  const fabBank = [
    7, 7, 9, 5, 0x34, 0x41, 0x14, 0x1e, 7, 4, 1, 1, 1, 0, 0, 0,
    4, 2, 5, 5, 0x2c, 0x46, 0x17, 0x1e, 7, 5, 1, 1, 1, 0, 0, 0,
    1, 7, 7, 5, 0x34, 0x6f, 0x14, 0x0c, 5, 2, 1, 1, 1, 0, 0, 0,
  ];
  flash72.set(fabBank, 0);
  flash72.set([0x78, 0x56, 0x34, 0x12], 0x3c);

  const ram = new Map();
  const ramAddr = (a) => (a - P.ESTADO.base) >>> 0;
  const setRam = (a, arr) => arr.forEach((b, i) => ram.set((ramAddr(a) + i) >>> 0, b & 0xff));
  const getRam = (a, n) => Array.from({ length: n }, (_, i) => ram.get((ramAddr(a) + i) >>> 0) || 0);

  // Estado inicial do pedal falso CB2 (versao 0x00020000 + CB2_CTRL 0x80BE00)
  setRam(0x80cb04 + 5, [100]);
  setRam(P.ESTADO.preset, [0]);
  setRam(P.ESTADO.modo, [0]); // LIVE
  setRam(P.ESTADO.live, fabBank.slice(0, 16));
  setRam(0x80bf40, [0x31, 0x30, 0x56, 0x4d, 127, 0, 0, 0, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00]); // MV01 v0x00020000

  const hdr = new Uint8Array(32);
  const hdrDv = new DataView(hdr.buffer);
  hdrDv.setUint32(0, P.CB2_CTRL.magic, true);
  hdrDv.setUint32(4, P.CB2_CTRL.versao, true);
  hdr[9] = 2; // corte = 2
  hdr[13] = 1; // flashOk = 1
  hdrDv.setUint16(20, 410, true); // cpuN0Us
  hdrDv.setUint16(22, 390, true); // cpuN1Us
  hdrDv.setUint32(28, 1, true); // flashSeq
  setRam(P.CB2_CTRL.base, Array.from(hdr));
  setRam(P.CB2_CTRL.live, Array.from(P.encodeCb2Preset(P.cb2DefaultPreset(0))));
  for (let s = 0; s < 3; s++) setRam(P.CB2_CTRL.banco + s * 64, Array.from(P.encodeCb2Preset(P.cb2DefaultPreset(s))));

  const writes = [];
  let flash5fSaves = 0;
  function responderPedal(bytes) {
    const m = P.parse(bytes); if (!m) return null;
    const c = m.content;
    if (m.type === 0x11) return P.frame(0x11, [...Buffer.from('SINCO-CubeBaby'), 0, 1, 0x13]);
    if (m.type === 0x23) {
      const mem = c[0], a = le32(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16);
      let d;
      if (mem === 0 && a >= 0x72000 && a + n <= 0x73000) d = Array.from(flash72.slice(a - 0x72000, a - 0x72000 + n));
      else if (mem === 0 && up) d = Array.from(up.slice(0x100 + a, 0x100 + a + n));
      else if (mem === 0) d = new Array(n).fill(0);
      else if (mem === 5) d = fabBank.slice(a, a + n);
      else d = Array.from({ length: n }, (_, i) => ram.get((a + i) >>> 0) || 0);
      return P.frame(0x23, [mem, ...c.slice(1, 5), c[5], c[6], c[7], ...d]);
    }
    if (m.type === 0x22) {
      const mem = c[0], a = le32(c, 1), n = c[5] | (c[6] << 8) | (c[7] << 16), d = c.slice(8, 8 + n);
      if (mem === 4) {
        const abs = (P.ESTADO.base + a) >>> 0;
        writes.push({ abs, dados: d.slice() });
        d.forEach((v, i) => ram.set((a + i) >>> 0, v));
        if (abs <= P.CB2_CTRL.cmdOp && abs + n > P.CB2_CTRL.cmdOp && d[0] === 1) {
          // Simula gravacao assincrona 0x5F000 (cmdStatus=1 -> 0)
          flash5fSaves++;
          setRam(P.CB2_CTRL.base + 12, [1]);
          trackTimeout(() => {
            setRam(P.CB2_CTRL.base + 12, [0]);
            setRam(P.CB2_CTRL.base + 13, [1]);
            setRam(P.CB2_CTRL.base + 14, [flash5fSaves & 15]);
            setRam(P.CB2_CTRL.base + 28, [1 + flash5fSaves, 0, 0, 0]);
          }, 25);
        }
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
    window: null, document,
    navigator: { requestMIDIAccess: async () => ({ inputs: new Map([['in', entradaMidi]]), outputs: new Map([['out', saidaMidi]]), onstatechange: null }) },
    localStorage: { getItem: (k) => store.get(k) ?? null, setItem: (k, v) => store.set(k, String(v)) },
    fetch: async (url) => (url === '/firmware.up' && up) ? { ok: true, arrayBuffer: async () => up.buffer.slice(up.byteOffset, up.byteOffset + up.byteLength) } : { ok: false },
    URL: { createObjectURL: () => 'blob:fake', revokeObjectURL: () => {} },
    Blob: class { constructor(parts) { this.parts = parts; } },
    TextDecoder,
    location: { href: 'http://localhost/' },
    setTimeout: trackTimeout, clearTimeout: (id) => { timers.delete(id); clearTimeout(id); },
    setInterval: trackInterval, clearInterval: (id) => { intervals.delete(id); clearInterval(id); },
    Date, Math, Array, Uint8Array, Float32Array, Float64Array, DataView, ArrayBuffer, Map, Set, Proxy, Promise, Error, Number, String, Boolean, JSON, Object, RegExp, console,
  };
  sandbox.window = sandbox;
  sandbox.CubeProto = P;
  sandbox.CubeSimV2 = SimV2;
  vm.createContext(sandbox);
  vm.runInContext(js, sandbox, { filename: 'studio.html' });

  const st = sandbox.__studio;
  /* 8/12: o Studio conecta sozinho ao abrir; espera essa conexão e desconecta para a parte offline */
  for (let i = 0; i < 80 && (st.ocupado || !st.conectado()); i++) await new Promise((r) => setTimeout(r, 15));
  ok(st.conectado(), 'conexão automática ao abrir a página (sem clicar)');
  st.desconectar();
  ok(Boolean(st && st.curCb2 && st.moverBloco && st.toggleSaidaMono && st.tapTempo && st.exportarBancoJson),
    'studio.html: helpers CB2 expostos em window.__studio');

  // Offline: ordem livre + #stereoWarn
  st.reordenarBloco(2, 0); // move Mod (idx 2) para pos 0 (antes de Amp e IR)
  ok(st.curCb2().ordem.join(',') === '2,0,1,3,4' && !byId.get('stereoWarn').hidden && /Estéreo antes/.test(byId.get('stereoWarn').textContent),
    'UI offline: reordenar Mod estéreo antes do Amp exibe #stereoWarn');
  st.moverBloco(0, +2); // volta Mod depois do IR
  ok(st.curCb2().ordem.join(',') === '0,1,2,3,4' && byId.get('stereoWarn').hidden,
    'UI offline: moverBloco após IR oculta #stereoWarn');

  // Offline: Saída Mono global toggle
  st.toggleSaidaMono();
  ok((st.state.cb2GlobalFlags & 1) === 1 && byId.get('btnSaidaMono').getAttribute('aria-checked') === 'true',
    'UI offline: toggleSaidaMono alterna a flag global e a chavinha ST/MONO (#btnSaidaMono, aria-checked)');
  st.toggleSaidaMono();

  // Offline: Tap Tempo + figuras + switches Delay + Vol. preset DOM estável + Amp sem btnEqMode
  const dialVolAntes = byId.get('presetKnob').querySelector('.dial');
  st.setCb2Param('presetVol', 80);
  const dialVolDepois = byId.get('presetKnob').querySelector('.dial');
  ok(Boolean(dialVolAntes && dialVolAntes === dialVolDepois && st.curCb2().presetVol === 80),
    'UI offline: knob Vol. preset preserva mesmo nó DOM ao girar');

  ok(!byId.get('btnEqMode'), 'UI offline: Amp sem seletor de timbre (#btnEqMode), EQ 3 bandas direto');

  const oldNow = Date.now;
  let fakeT = 10000;
  sandbox.Date.now = () => fakeT;
  st.tapTempo();
  fakeT += 500; // 120 BPM
  st.tapTempo();
  sandbox.Date.now = oldNow;
  st.state.block = 'delay';
  st.render();
  const figBtns = byId.get('editor').querySelectorAll('.cb2-fig-btn');
  ok((st.curCb2().dlyFlags & 2) === 2 && st.curCb2().dlyBpm === 120 && figBtns.length === 5 && Boolean(byId.get('btnDlyStereo')) && Boolean(byId.get('btnDlySync')),
    'UI offline: tapTempo 120 BPM, chaves Normal/Ping-Pong e Normal(ms)/Tap Tempo e 5 botões de figura');

  // Offline: Export / Import JSON round-trip
  st.setCb2Param('revMix', 88);
  const exp = st.exportarBancoJson();
  st.setCb2Param('revMix', 12);
  st.importarBancoJson(JSON.stringify(exp));
  ok(exp.format === 'cubebaby-plus-200-bank' && st.curCb2().revMix === 88,
    'UI offline: exportarBancoJson / importarBancoJson preserva presets e revMix=88');

  // Conectado em pedal CB2 (MV01 0x00020000 + CB2_CTRL)
  await st.conectarAuto();
  for (let i = 0; i < 80 && (!st.conectado() || st.ocupado || !st.state.cb2Ativo); i++) await new Promise((r) => setTimeout(r, 15));
  ok(st.conectado() && st.state.cb2Ativo && st.state.cb2Header.suportado && st.state.cb2Header.cpuN0Us === 410,
    'CB2 conectado: detecta versao >= 0x00020000, ativa state.cb2Ativo e carrega CPU');

  // Telemetria VU + DSP
  st.atualizarVu({ inPeak: 1.0, outL: 0.5, outR: 0.0, inClip: true, outLClip: false, outRClip: false });
  st.atualizarDspMeter();
  ok(byId.get('vuIn').style.transform === 'scaleX(0)' && byId.get('clipIn').classList.contains('on') &&
     !byId.get('clipL').classList.contains('on') && byId.get('dspN0Txt').textContent === '15%',
    'UI telemetria: atualizarVu (clip IN) e atualizarDspMeter (N0 410us = 15%) atualizam barras');

  writes.length = 0;
  st.setCb2Param('revMix', 77);
  await new Promise((r) => setTimeout(r, 40));
  const liveWr = writes.find((w) => w.abs === P.CB2_CTRL.live);
  ok(Boolean(liveWr && liveWr.dados.length === 64 && liveWr.dados[43] === 77),
    'CB2 LIVE: setCb2Param("revMix", 77) escreve 64 B em 0x80BE20 com byte[43]=77');

  // salvarBancoCb2: grava globalFlags, banco[0..2], cmdOp=1 e relê 2x após cmdStatus 1->0
  writes.length = 0;
  st.state.cb2GlobalFlags = 1;
  st.state.cb2Banco[0] = P.decodeCb2Preset(P.encodeCb2Preset({ ...st.curCb2(), nome: 'Salvo Teste', revMix: 77 }));
  const hdrRes = await st.salvarBancoCb2(0);
  const wGlob = writes.some((w) => w.abs === P.CB2_CTRL.globalFlags && w.dados[0] === 1);
  const wBanco0 = writes.some((w) => w.abs === P.CB2_CTRL.banco && w.dados.length === 64 && w.dados[43] === 77);
  const wCmd = writes.some((w) => w.abs === P.CB2_CTRL.cmdOp && w.dados[0] === 1 && w.dados[1] === 0xff);
  const bancoFlashMem = P.decodeCb2Preset(getRam(P.CB2_CTRL.banco, 64));
  ok(flash5fSaves === 1 && wGlob && wBanco0 && wCmd && hdrRes.cmdStatus === 0 && hdrRes.flashSeq === 2 && bancoFlashMem.nome === 'Salvo Teste',
    'CB2 flash: salvarBancoCb2 escreve global + banco[0..2] + cmdOp=1, aguarda cmdStatus 1->0 e valida releitura 2x');

  st.desconectar();
  for (const t of timers) clearTimeout(t);
  for (const t of intervals) clearInterval(t);
}

(async () => {
  testarProtocolo();
  testarSimuladorV2();
  await testarStudioUiEPedalCb2();
  console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK');
  process.exit(falhas ? 1 : 0);
})().catch((e) => {
  console.error(e);
  process.exit(1);
});
