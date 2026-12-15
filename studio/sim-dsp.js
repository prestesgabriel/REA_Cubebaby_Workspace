// Blocos básicos de DSP (biquads, LFO, anel, Amp e IR) do simulador estéreo 48 kHz (Cube Baby Plus 2.0).
(function (root) {
  'use strict';

  const FS = 48000;
  const clamp = (x, lo, hi) => (Number.isFinite(x) ? (x > hi ? hi : (x < lo ? lo : x)) : 0);
  const dbLin = (db) => Math.pow(10, db / 20);
  const tanhSuave = (x) => (x > 3 ? 1 : (x < -3 ? -1 : x * (27 + x * x) / (27 + 9 * x * x)));

  function bqId() { return { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0, x1: 0, x2: 0, y1: 0, y2: 0 }; }
  function bqReset(q) { q.x1 = q.x2 = q.y1 = q.y2 = 0; }
  function bqStep(q, x) {
    const y = q.b0 * x + q.b1 * q.x1 + q.b2 * q.x2 - q.a1 * q.y1 - q.a2 * q.y2;
    q.x2 = q.x1; q.x1 = x; q.y2 = q.y1; q.y1 = y;
    return y;
  }
  function bqSet(q, b0, b1, b2, a0, a1, a2) {
    const inv = 1 / a0;
    q.b0 = b0 * inv; q.b1 = b1 * inv; q.b2 = b2 * inv; q.a1 = a1 * inv; q.a2 = a2 * inv;
  }
  function rbjLowShelf(q, fc, qv, db, fs) {
    if (Math.abs(db) < 0.05) { Object.assign(q, { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0 }); return; }
    const A = Math.pow(10, db / 40), sqA = Math.sqrt(A), w0 = (2 * Math.PI * fc) / fs;
    const cw = Math.cos(w0), sw = Math.sin(w0), al = sw / (2 * qv), t = 2 * sqA * al;
    bqSet(q, A * ((A + 1) - (A - 1) * cw + t), 2 * A * ((A - 1) - (A + 1) * cw), A * ((A + 1) - (A - 1) * cw - t),
      (A + 1) + (A - 1) * cw + t, -2 * ((A - 1) + (A + 1) * cw), (A + 1) + (A - 1) * cw - t);
  }
  function rbjPeaking(q, fc, qv, db, fs) {
    if (Math.abs(db) < 0.05) { Object.assign(q, { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0 }); return; }
    const A = Math.pow(10, db / 40), w0 = (2 * Math.PI * fc) / fs;
    const cw = Math.cos(w0), sw = Math.sin(w0), al = sw / (2 * qv);
    bqSet(q, 1 + al * A, -2 * cw, 1 - al * A, 1 + al / A, -2 * cw, 1 - al / A);
  }
  function rbjHighShelf(q, fc, qv, db, fs) {
    if (Math.abs(db) < 0.05) { Object.assign(q, { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0 }); return; }
    const A = Math.pow(10, db / 40), sqA = Math.sqrt(A), w0 = (2 * Math.PI * fc) / fs;
    const cw = Math.cos(w0), sw = Math.sin(w0), al = sw / (2 * qv), t = 2 * sqA * al;
    bqSet(q, A * ((A + 1) + (A - 1) * cw + t), -2 * A * ((A - 1) + (A + 1) * cw), A * ((A + 1) + (A - 1) * cw - t),
      (A + 1) - (A - 1) * cw + t, 2 * ((A - 1) - (A + 1) * cw), (A + 1) - (A - 1) * cw - t);
  }
  function rbjLowPass(q, fc, qv, fs) {
    const f = clamp(fc, 20, fs * 0.45), w0 = (2 * Math.PI * f) / fs;
    const cw = Math.cos(w0), sw = Math.sin(w0), al = sw / (2 * qv), uc = 1 - cw;
    bqSet(q, uc * 0.5, uc, uc * 0.5, 1 + al, -2 * cw, 1 - al);
  }
  function rbjHighPass(q, fc, qv, fs) {
    const f = clamp(fc, 20, fs * 0.45), w0 = (2 * Math.PI * f) / fs;
    const cw = Math.cos(w0), sw = Math.sin(w0), al = sw / (2 * qv), uc = 1 + cw;
    bqSet(q, uc * 0.5, -uc, uc * 0.5, 1 + al, -2 * cw, 1 - al);
  }
  function decimarPar(v0, v1, st) {
    const ant = st[0];
    const a = -st[1] * 0.26628807 + v0;
    const b = -st[2] * 0.74536455 + ant;
    const s1 = a * 0.26628807 + st[1];
    const s2 = b * 0.74536455 + st[2];
    st[1] = a; st[2] = b; st[0] = v1;
    return (s1 + s2) * 0.5;
  }

  const rdF32 = (b, o) => new DataView(Uint8Array.from(b.slice(o, o + 4)).buffer).getFloat32(0, true);
  function extrairAmp(bytes) {
    if (!bytes || bytes.length < 0x62c) return null;
    const mult = rdF32(bytes, 0x118);
    const pre = [], pos = [], cv = new Float64Array(256);
    for (let i = 0; i < 8; i++) { pre.push(rdF32(bytes, 0x0c + i * 4)); pos.push(rdF32(bytes, 0x2c + i * 4)); }
    for (let i = 0; i < 256; i++) cv[i] = rdF32(bytes, 0x11c + i * 4);
    const readBq = (off, n, str) => Array.from({ length: n }, (_, k) => Array.from({ length: 5 }, (__, j) => rdF32(bytes, off + k * str + j * 4)));
    return {
      mult, pre, pos, cv,
      fe: readBq(0x50, 10, 20), fp: readBq(0x51c, 10, 20), fd: readBq(0x5e8, 2, 28),
      outLvl: rdF32(bytes, 0x5e4), mixP: rdF32(bytes, 0x620), mixO: rdF32(bytes, 0x624), clipTh: rdF32(bytes, 0x628),
    };
  }
  function cascata(co, st, n, x) {
    for (let k = 0; k < n; k++) {
      const c = co[k], s = k * 4;
      const y = x * c[0] + st[s] * c[1] + st[s + 1] * c[2] - st[s + 2] * c[3] - st[s + 3] * c[4];
      st[s + 1] = st[s]; st[s] = x; st[s + 3] = st[s + 2]; st[s + 2] = y;
      x = y;
    }
    return x;
  }

  function lfoForma(forma100, fase) {
    let f = fase - Math.floor(fase);
    if (f < 0) f += 1;
    const seno = (Math.sin(2 * Math.PI * (f + 0.75)) + 1) * 0.5;
    if (forma100 <= 0) return seno;
    const tri = f < 0.5 ? f * 2 : 2 - f * 2;
    const w = clamp(forma100, 0, 100);
    if (w <= 50) {
      const t = w * 0.02;
      return seno + (tri - seno) * t;
    }
    const t = (w - 50) * 0.02;
    return tri + (f - tri) * t;
  }

  function lerAnel(lin, pos, tam, atr) {
    let d = pos - atr;
    while (d < 0) d += tam;
    const i = Math.trunc(d) % tam, j = (i + 1) % tam, fr = d - Math.trunc(d);
    return (1 - fr) * lin[i] + fr * lin[j];
  }

  function prepararEqETone(p, rec) {
    const eq = [bqId(), bqId(), bqId()];
    const eq3On = !!(p.ampFlags & 1);
    if (eq3On) {
      rbjLowShelf(eq[0], 120, Math.SQRT1_2, (clamp(p.ampBass, 0, 100) - 50) * 0.24, FS);
      rbjPeaking(eq[1], 750, 0.9, (clamp(p.ampMid, 0, 100) - 50) * 0.24, FS);
      rbjHighShelf(eq[2], 3000, Math.SQRT1_2, (clamp(p.ampTreble, 0, 100) - 50) * 0.24, FS);
    }
    let toneCo = [[1, 0, 0, 0, 0], [1, 0, 0, 0, 0]];
    if (!eq3On) {
      const idx = 15 - clamp(p.ampToneFab, 0, 15);
      if (rec.toneTab && rec.toneTab.length >= 16 * 14) {
        toneCo = [rec.toneTab.slice(idx * 14, idx * 14 + 5), rec.toneTab.slice(idx * 14 + 7, idx * 14 + 12)];
      } else if (rec.up && rec.up.length > 0x489c0 + 896) {
        const off = 0x489c0 + idx * 56;
        toneCo = [0, 1].map((k) => Array.from({ length: 5 }, (_, j) => rdF32(rec.up, off + k * 28 + j * 4)));
      }
    }
    return { eq, eq3On, toneCo };
  }

  function limitarAmp(y) {
    const ay = Math.abs(y);
    if (ay <= 0.9) return y;
    const ex = ay - 0.9, s = 0.9 + 0.0999 * (ex / (0.1 + ex));
    return y < 0 ? -s : s;
  }

  function rodarAmpFallback(bufL, n, p, eq, eq3On, toneCo, mg) {
    const drive = 1 + (clamp(p.ampGain, 0, 100) / 100) * (1.2 + p.ampType * 1.4);
    const tSt = new Float64Array(8);
    for (let i = 0; i < n; i++) {
      let y = tanhSuave(bufL[i] * drive) * 0.45;
      if (eq3On) { y = bqStep(eq[0], y); y = bqStep(eq[1], y); y = bqStep(eq[2], y); }
      else y = cascata(toneCo, tSt, 2, y);
      bufL[i] = limitarAmp(y * mg);
    }
  }

  function rodarAmpComBloco(bufL, n, p, amp, eq, eq3On, toneCo, mg) {
    const gpos = clamp(p.ampGain, 0, 100) * 0.07;
    const gi = Math.min(6, Math.floor(gpos)), gf = gpos - gi;
    const preG = ((1 - gf) * amp.pre[gi] + gf * amp.pre[gi + 1]) * amp.mult;
    const posG = (1 - gf) * amp.pos[gi] + gf * amp.pos[gi + 1];
    const sFe = new Float64Array(40), sFp = new Float64Array(40), sFd = new Float64Array(8), sT = new Float64Array(8);
    let ant = 0;
    for (let i = 0; i < n; i++) {
      const x = bufL[i];
      const sub = [ant, (ant + x) * 0.5]; ant = x;
      for (let k = 0; k < 2; k++) {
        let v = cascata(amp.fe, sFe, 10, sub[k] * preG);
        const neg = !(v > 0), t = v * (neg ? -256 : 256), idx = Math.trunc(t);
        let cv = idx > 254 ? amp.cv[255] : (idx < 0 ? amp.cv[0] : ((t - idx) * amp.cv[idx + 1] + (1 - (t - idx)) * amp.cv[idx]));
        v = (neg ? -cv : cv) * posG;
        v = cascata(amp.fp, sFp, 10, v);
        sub[k] = amp.outLvl * v;
      }
      let y = cascata(amp.fd, sFd, 2, (sub[0] + sub[1]) * 0.5);
      if (eq3On) { y = bqStep(eq[0], y); y = bqStep(eq[1], y); y = bqStep(eq[2], y); }
      else y = cascata(toneCo, sT, 2, y);
      y = x * amp.mixO + y * amp.mixP;
      const th = amp.clipTh, K = 0.9999;
      if (th + 1 < y) y = K;
      else if (th < y) y = th + (K - th) * Math.sqrt(y - th);
      else if (y < -(th + 1)) y = -K;
      else if (y < -th) y = -th - (K - th) * Math.sqrt(-y - th);
      bufL[i] = limitarAmp(y * 0.6 * mg);
    }
  }

  function rodarAmp(bufL, n, p, rec) {
    const hpf = [0.9980581, -1.996116, 0.9980581, -1.996112, 0.9961202];
    const hst = new Float64Array(4);
    for (let i = 0; i < n; i++) bufL[i] = cascata([hpf], hst, 1, bufL[i]);
    if (!(p.ativos & 1)) return;

    const ampRaw = rec.amps && rec.amps[p.ampType];
    const amp = ampRaw ? (ampRaw.cv ? ampRaw : extrairAmp(ampRaw)) : null;
    const { eq, eq3On, toneCo } = prepararEqETone(p, rec);
    const mdb = p.ampMaster <= 50 ? (p.ampMaster - 50) * 0.48 : (p.ampMaster - 50) * 0.24;
    const mg = dbLin(mdb);
    if (!amp) rodarAmpFallback(bufL, n, p, eq, eq3On, toneCo, mg);
    else rodarAmpComBloco(bufL, n, p, amp, eq, eq3On, toneCo, mg);
  }

  function rodarIr(bufL, n, p, rec) {
    if (!(p.ativos & 2) || p.cabSlot === 0) return;
    let irTaps = null, ganho = 0;
    const raw = rec.irs && rec.irs[p.cabSlot - 1];
    if (raw) {
      if (raw.amostras) { irTaps = raw.amostras; ganho = raw.ganho || 0; }
      else if (raw.length >= 2056) {
        ganho = rdF32(raw, 4);
        irTaps = new Float64Array(512);
        for (let i = 0; i < 512; i++) irTaps[i] = rdF32(raw, 8 + i * 4);
      }
    }
    if (!irTaps) {
      const lp1 = bqId(), lp2 = bqId(), hp = bqId();
      rbjHighPass(hp, 95, 0.707, FS); rbjLowPass(lp1, 4600, 0.75, FS); rbjLowPass(lp2, 6200, 0.7, FS);
      for (let i = 0; i < n; i++) bufL[i] = bqStep(lp2, bqStep(lp1, bqStep(hp, bufL[i])));
      return;
    }
    const hist = new Float64Array(512);
    const g = Math.max(0, 1 - ganho);
    let hp = 0;
    for (let i = 0; i < n; i++) {
      hist[hp] = bufL[i];
      let acc = 0;
      for (let k = 0; k < 512; k++) acc += irTaps[k] * hist[(hp - k + 512) & 511];
      hp = (hp + 1) & 511;
      bufL[i] = acc * g;
    }
  }

  const api = {
    FS, clamp, dbLin, tanhSuave, bqId, bqReset, bqStep, bqSet,
    rbjLowShelf, rbjPeaking, rbjHighShelf, rbjLowPass, rbjHighPass,
    decimarPar, rdF32, extrairAmp, cascata, lfoForma, lerAnel,
    rodarAmp, rodarIr,
  };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.CubeSimDsp = api;
})(typeof self !== 'undefined' ? self : this);
