// Simulador estéreo 48 kHz em JS do Cube Baby Plus 2.0 (navegador e Node).
// Espelha o DSP em C (firmware-novo/dsp/): cadeia livre de 5 blocos (Amp/EQ3/Master, IR 512 taps,
// 6 Modulações Mono/Estéreo, 3 Delays Mono/Ping-Pong + BPM/figuras, 5 Reverbs Mono/Estéreo, Saída Mono).
(function (root) {
  'use strict';

  const P = root.CubeProto || (typeof require === 'function' ? require('./protocolo.js') : null);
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

  function rodarAmp(bufL, n, p, rec) {
    // Passa-alta 20 Hz sempre roda
    const hpf = [0.9980581, -1.996116, 0.9980581, -1.996112, 0.9961202];
    const hst = new Float64Array(4);
    for (let i = 0; i < n; i++) bufL[i] = cascata([hpf], hst, 1, bufL[i]);
    if (!(p.ativos & 1)) return;

    const ampRaw = rec.amps && rec.amps[p.ampType];
    const amp = ampRaw ? (ampRaw.cv ? ampRaw : extrairAmp(ampRaw)) : null;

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
    const mdb = p.ampMaster <= 50 ? (p.ampMaster - 50) * 0.48 : (p.ampMaster - 50) * 0.24;
    const mg = dbLin(mdb);

    if (!amp) {
      // Fallback simplificado quando nenhum bloco .up/backup foi carregado (ainda simula Gain, EQ3 e Master)
      const drive = 1 + (clamp(p.ampGain, 0, 100) / 100) * (1.2 + p.ampType * 1.4);
      const tSt = new Float64Array(8);
      for (let i = 0; i < n; i++) {
        let y = tanhSuave(bufL[i] * drive) * 0.45;
        if (eq3On) { y = bqStep(eq[0], y); y = bqStep(eq[1], y); y = bqStep(eq[2], y); }
        else y = cascata(toneCo, tSt, 2, y);
        y *= mg;
        const ay = Math.abs(y);
        if (ay > 0.9) { const ex = ay - 0.9, s = 0.9 + 0.0999 * (ex / (0.1 + ex)); y = y < 0 ? -s : s; }
        bufL[i] = y;
      }
      return;
    }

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
      y *= 0.6 * mg;
      const ay = Math.abs(y);
      if (ay > 0.9) { const ex = ay - 0.9, s = 0.9 + 0.0999 * (ex / (0.1 + ex)); y = y < 0 ? -s : s; }
      bufL[i] = y;
    }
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
      // Fallback de gabinete 1x12 suave caso IR ainda nao tenha sido carregado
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

  function rodarMod(bufL, bufR, state, n, p) {
    if (!(p.ativos & 4)) return;
    const tipo = clamp(p.modTipo, 0, 6);
    const stOut = !!(p.modFlags & 1);
    const lfoF = p.modLfoForma != null ? clamp(p.modLfoForma, 0, 100) : (((p.modFlags >> 1) & 3) * 50);
    const stages = clamp(((p.modFlags >> 4) & 3) + 1, 1, 3);
    const stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }

    const passo = (0.05 + p.modRate * 0.08) / FS;
    const depth = clamp(p.modDepth * 0.01, 0, 1);
    const mix = clamp(p.modMix * 0.01, 0, 1);
    const fb = clamp(p.modFb * 0.0085, 0, 0.85);
    const fmin = 40 + p.modFmin * 39.6;
    const fmax = Math.max(fmin + 50, 200 + p.modFmax * 118);

    const preL = bqId(), preR = bqId();
    rbjLowPass(preL, 6500, 0.7071, FS); rbjLowPass(preR, 6500, 0.7071, FS);
    let ph = 0;

    if (tipo === 5 || tipo === 0) {
      const tam = (stOut && stIn) ? 450 : 900;
      const lin = new Float64Array(900);
      const centro = tipo === 5 ? (tam === 450 ? 180 : 380) : 4;
      const swing = depth * (tipo === 5 ? (tam === 450 ? 240 : 480) : (tam === 450 ? 400 : 800));
      let pos = 0;
      for (let i = 0; i < n; i++) {
        ph = (ph + passo) % 1;
        const l1 = lfoForma(lfoF, ph), l2 = lfoForma(lfoF, ph + 0.5);
        const xl = bufL[i], xr = stIn ? bufR[i] : xl;
        if (stOut) {
          const wl = bqStep(preL, lerAnel(lin, pos, tam, centro + l1 * swing));
          const wr = bqStep(preR, lerAnel(tam === 450 ? lin.subarray(450) : lin, pos, tam, centro + l2 * swing));
          lin[pos] = xl + fb * wl;
          if (tam === 450) lin[450 + pos] = xr + fb * wr;
          bufL[i] = mix * wl + (1 - mix) * xl;
          bufR[i] = mix * wr + (1 - mix) * xr;
        } else {
          const r1 = lerAnel(lin, pos, tam, centro + l1 * swing), r2 = lerAnel(lin, pos, tam, centro + l2 * swing);
          const w = bqStep(preL, tipo === 5 ? (r1 + r2) * 0.5 : r1);
          lin[pos] = xl + fb * w;
          bufL[i] = mix * w + (1 - mix) * xl;
          if (stIn) bufR[i] = mix * bqStep(preR, r2) + (1 - mix) * xr;
        }
        if (++pos >= tam) pos = 0;
      }
    } else if (tipo === 1) {
      const ed = depth * mix;
      for (let i = 0; i < n; i++) {
        ph = (ph + passo) % 1;
        const gl = 1 - lfoForma(lfoF, ph) * ed;
        bufL[i] *= gl;
        if (stOut) bufR[i] *= (1 - lfoForma(lfoF, ph + 0.5) * ed);
        else if (stIn) bufR[i] *= gl;
      }
    } else if (tipo === 6) {
      // DIMENSION (espelho de mod_orig.c): 2 linhas curtas (~5,5 ms) em oposicao de fase, 4 modos fixos
      // (modFlags bits 4..5 = botao 1..4), cada linha volta ao proprio canal (+) e ao oposto (-, passa-altas).
      const TAXA = [0.35, 0.45, 0.55, 0.70], SWING = [10, 19, 34, 53];
      const modo = (p.modFlags >> 4) & 3, passoD = TAXA[modo] / FS, swingD = SWING[modo];
      const tam = 450, centro = 264, hpA = 0.9683;
      const lin = new Float64Array(900), linB = lin.subarray(450);
      let pos = 0, hAx = 0, hAy = 0, hBx = 0, hBy = 0;
      for (let i = 0; i < n; i++) {
        ph = (ph + passoD) % 1;
        const l1 = lfoForma(lfoF, ph), l2 = lfoF <= 50 ? 1 - l1 : lfoForma(lfoF, ph + 0.5);
        const xl = bufL[i], xr = stIn ? bufR[i] : xl;
        const vA = lerAnel(lin, pos, tam, centro + (l1 * 2 - 1) * swingD);
        const vB = lerAnel(linB, pos, tam, centro + (l2 * 2 - 1) * swingD);
        lin[pos] = xl; linB[pos] = xr;
        const hA = hpA * (hAy + vA - hAx); hAx = vA; hAy = hA;
        const hB = hpA * (hBy + vB - hBx); hBx = vB; hBy = hB;
        const oL = xl + mix * (vA - 0.5 * hB), oR = xr + mix * (vB - 0.5 * hA);
        if (stOut) { bufL[i] = oL; bufR[i] = oR; }
        else { const om = (oL + oR) * 0.5; bufL[i] = om; if (stIn) bufR[i] = om; }
        if (++pos >= tam) pos = 0;
      }
    } else {
      const apl = new Float64Array(12), apr = new Float64Array(12), span = (fmax - fmin) * depth;
      const step4 = (x, co, st, base) => {
        const y = x * co[0] + st[base] * co[1] + st[base + 1] * co[2] - st[base + 2] * co[3] - st[base + 3] * co[4];
        st[base + 1] = st[base]; st[base] = x; st[base + 3] = st[base + 2]; st[base + 2] = y;
        return y;
      };
      const tPh = Math.tan(5000 * Math.PI / FS), aPh = (tPh - 1) / (tPh + 1);
      const qmul = 0.08 + (1 - fb) * 0.45;
      const coefs = (f) => {
        if (tipo === 2) {
          const b1 = -Math.cos(f * 2 * Math.PI / FS) * (1 - aPh);
          return [-aPh, b1, 1, b1, -aPh];
        }
        if (tipo === 3) {
          const t = Math.tan((f * 0.5) * Math.PI / FS), a = (t - 1) / (t + 1), b0 = (a + 1) * 0.5;
          return [b0, 0, -b0, -Math.cos(f * 2 * Math.PI / FS) * (1 - a), -a];
        }
        const w = (f * 2 * Math.PI) / FS, k = Math.min(0.65, w * qmul), uk = 1 - k, b0 = k * uk;
        return [b0, 0, -b0, -2 * Math.cos(w) * uk, uk * uk];
      };
      for (let i = 0; i < n; i++) {
        ph = (ph + passo) % 1;
        const cL = coefs(fmin + lfoForma(lfoF, ph) * span);
        const xl = bufL[i];
        let yl = tipo === 2 ? xl + fb * 0.4 * apl[4 * (stages - 1) + 2] : xl;
        if (tipo === 2) { for (let k = 0; k < stages; k++) yl = step4(yl, cL, apl, k * 4); bufL[i] = mix * yl + (1 - mix * 0.45) * xl; }
        else { yl = step4(yl, cL, apl, 8); bufL[i] = mix * yl + (1 - mix) * xl; }
        if (stOut || stIn) {
          const cR = stOut ? coefs(fmin + lfoForma(lfoF, ph + (tipo === 2 ? 0.5 : 0.25)) * span) : cL;
          const xr = bufR[i];
          let yr = tipo === 2 ? xr + fb * 0.4 * apr[4 * (stages - 1) + 2] : xr;
          if (tipo === 2) { for (let k = 0; k < stages; k++) yr = step4(yr, cR, apr, k * 4); bufR[i] = mix * yr + (1 - mix * 0.45) * xr; }
          else { yr = step4(yr, cR, apr, 8); bufR[i] = mix * yr + (1 - mix) * xr; }
        }
      }
    }
  }

  function rodarDelay(bufL, bufR, state, n, p) {
    if (!(p.ativos & 8)) return;
    const tipo = clamp(p.dlyTipo, 0, 2);
    const stOut = !!(p.dlyFlags & 1), stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }
    const eff = P ? P.cb2DelayEffectiveMs(p) : { amostras: clamp(p.dlyTimeMs * 24, 24, stOut ? 6143 : 12287) };
    const tamAlvo = eff.amostras;
    const fb = clamp(p.dlyFb * 0.0095, 0, 0.95), mix = clamp(p.dlyMix * 0.01, 0, 1);
    const seco = mix >= 0.5 ? -mix * 2 + 2 : 1, molh = mix >= 0.5 ? 1 : mix * 2;
    const wobV = (0.2 + clamp(p.dlyModRate != null ? p.dlyModRate : 30, 0, 100) * 0.058) / 24000;
    const wobAmp = clamp((p.dlyModDepth != null ? p.dlyModDepth : 0) * 0.01, 0, 1) * 84;

    const fL = [bqId(), bqId()], fR = [bqId(), bqId()];
    const cfg = (f) => {
      if (tipo === 0) rbjLowPass(f[0], 10000, 0.7071, 24000);
      else if (tipo === 1) { rbjHighPass(f[0], 110, 0.7071, 24000); rbjLowPass(f[1], 2400, 0.7071, 24000); }
      else { rbjHighPass(f[0], 170, 0.8, 24000); rbjLowPass(f[1], 3600, 0.9, 24000); }
    };
    cfg(fL); cfg(fR);
    // linha do Delay igual à do firmware desde 10/12: 12.288 mono, 6.144 por lado no Ping-Pong (delay_orig.h)
    const linL = new Float64Array(stOut ? 6144 : 12288), linR = stOut ? new Float64Array(6144) : null;
    const dec = [0, 0, 0];
    let pL = 0, pR = 0, aL = 0, aR = 0, wob = 0;

    for (let k = 0; k + 1 < n; k += 2) {
      const v0 = stIn ? (bufL[k] + bufR[k]) * 0.5 : bufL[k];
      const v1 = stIn ? (bufL[k + 1] + bufR[k + 1]) * 0.5 : bufL[k + 1];
      const xd = decimarPar(v0, v1, dec);
      let atrL = tamAlvo, atrR = tamAlvo;
      if (wobAmp > 0) {
        wob = (wob + wobV) % 1;
        const ex = Math.min(wobAmp, tamAlvo * 0.35);
        const mL = lfoForma(0, wob);
        const mR = lfoForma(0, wob + 0.5);
        const teto = stOut ? 6142 : 12286;
        atrL = clamp(tamAlvo - ex + 2 * ex * mL, 2, teto);
        atrR = clamp(tamAlvo - ex + 2 * ex * mR, 2, teto);
      }

      if (!stOut) {
        let y = bqStep(fL[1], bqStep(fL[0], lerAnel(linL, pL, 12288, atrL)));
        if (tipo === 1) y = tanhSuave(y * 1.15) * 0.87;
        else if (tipo === 2) y = tanhSuave(y * 1.3) * 0.78;
        linL[pL] = clamp(fb * y + xd, -1, 1);
        if (++pL >= 12288) pL = 0;
        const ant = aL; aL = y;
        bufL[k] = ((ant + y) * 0.5) * molh + seco * bufL[k];
        bufL[k + 1] = y * molh + seco * bufL[k + 1];
        if (stIn) { bufR[k] = ((ant + y) * 0.5) * molh + seco * bufR[k]; bufR[k + 1] = y * molh + seco * bufR[k + 1]; }
      } else {
        let yL = bqStep(fL[1], bqStep(fL[0], lerAnel(linL, pL, 6144, atrL)));
        let yR = bqStep(fR[1], bqStep(fR[0], lerAnel(linR, pR, 6144, atrR)));
        if (tipo === 1) { yL = tanhSuave(yL * 1.15) * 0.87; yR = tanhSuave(yR * 1.15) * 0.87; }
        else if (tipo === 2) { yL = tanhSuave(yL * 1.3) * 0.78; yR = tanhSuave(yR * 1.3) * 0.78; }
        linL[pL] = clamp(fb * yR + xd, -1, 1);
        linR[pR] = clamp(fb * yL, -1, 1);
        if (++pL >= 6144) pL = 0;
        if (++pR >= 6144) pR = 0;
        const al = aL, ar = aR; aL = yL; aR = yR;
        bufL[k] = ((al + yL) * 0.5) * molh + seco * bufL[k];
        bufL[k + 1] = yL * molh + seco * bufL[k + 1];
        bufR[k] = ((ar + yR) * 0.5) * molh + seco * bufR[k];
        bufR[k + 1] = yR * molh + seco * bufR[k + 1];
      }
    }
  }

  const REV_PERFIS = [
    { combs: [487, 557, 619, 677, 739, 797], aps: [191, 251], pre: 120, damp: 140, gmin: 0.25, gmax: 0.78, apg: 0.62, wet: 1.65, modm: 0.6 },
    { combs: [1193, 1277, 1361, 1433, 1487, 1511], aps: [347, 449], pre: 480, damp: 160, gmin: 0.35, gmax: 0.90, apg: 0.70, wet: 1.85, modm: 1.0 },
    { combs: [751, 829, 911, 997, 1069, 1151], aps: [389, 509], pre: 48, damp: 80, gmin: 0.30, gmax: 0.89, apg: 0.75, wet: 1.90, modm: 1.0 },
    { combs: [521, 593, 661, 743, 811, 883], aps: [211, 277], pre: 72, damp: 110, gmin: 0.28, gmax: 0.84, apg: 0.68, wet: 1.80, modm: 1.2 },
    { combs: [1297, 1367, 1427, 1481, 1543, 1597], aps: [419, 521], pre: 580, damp: 210, gmin: 0.50, gmax: 0.95, apg: 0.78, wet: 2.10, modm: 1.6 },
  ];

  function rodarReverb(bufL, bufR, state, n, p) {
    if (!(p.ativos & 16)) return;
    const tipo = clamp(p.revTipo, 0, 4), pf = REV_PERFIS[tipo];
    const stOut = !!(p.revFlags & 1), stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }

    const gComb = pf.gmin + (pf.gmax - pf.gmin) * clamp(p.revDecay * 0.01, 0, 1);
    const mix = clamp(p.revMix * 0.01, 0, 1);
    const seco = mix <= 0.75 ? 1 - 0.15 * (mix / 0.75) : 0.85 * (1 - (mix - 0.75) * 4);
    const molh = (mix <= 0.75 ? (mix / 0.75) : (1 + 0.25 * (mix - 0.75) * 4)) * pf.wet;
    const tn = clamp(p.revTone * 0.01, 0, 1);
    const damp = clamp(Math.round(pf.damp * (1.25 - 0.65 * tn)), 10, 440) / 512;
    const modAmp = Math.min(14, clamp(p.revMod * 0.01, 0, 1) * 10 * pf.modm);
    const modInc = tipo === 4 ? 3.8e-5 : 2.6e-5;

    const toneL = bqId(), toneR = bqId();
    if (tipo === 3) rbjPeaking(toneL, 1800, 1.2, 4 * (0.5 + 0.5 * tn), 24000);
    else rbjLowPass(toneL, 1200 * Math.pow(2, tn * 3.17), 0.7071, 24000);
    Object.assign(toneR, toneL);

    const combs = pf.combs.map((t) => new Float64Array(t)), cpos = new Int32Array(6), ab = new Float64Array(6);
    const aps = pf.aps.map((t) => new Float64Array(t)), apos = new Int32Array(2);
    const pre = pf.pre > 0 ? new Float64Array(pf.pre) : null;
    const dec = [0, 0, 0];
    let pPos = 0, phMod = 0, antL = 0, antR = 0;

    const apStep = (k, mSamp, x) => {
      const tam = pf.aps[k], buf = aps[k], pos = apos[k];
      let d = pos - (tam - 18 + mSamp);
      while (d < 0) d += tam;
      const i = Math.trunc(d) % tam, j = (i + 1) % tam, fr = d - Math.trunc(d);
      const bo = (1 - fr) * buf[i] + fr * buf[j];
      const vn = x + pf.apg * bo, y = bo - pf.apg * vn;
      buf[pos] = vn; apos[k] = (pos + 1) % tam;
      return y;
    };

    for (let i = 0; i + 1 < n; i += 2) {
      const v0 = stIn ? (bufL[i] + bufR[i]) * 0.5 : bufL[i];
      const v1 = stIn ? (bufL[i + 1] + bufR[i + 1]) * 0.5 : bufL[i + 1];
      const xd = decimarPar(v0, v1, dec);
      phMod = (phMod + modInc) % 1;
      const ml = Math.sin(2 * Math.PI * phMod) * modAmp, mr = Math.sin(2 * Math.PI * (phMod + 0.5)) * modAmp;

      let x = xd * 0.25;
      if (pre) { x = pre[pPos]; pre[pPos] = xd * 0.25; if (++pPos >= pf.pre) pPos = 0; }

      let accL = 0, accR = 0;
      for (let k = 0; k < 6; k++) {
        const y = combs[k][cpos[k]];
        if (k & 1) accR += 0.625 * y; else accL += 0.625 * y;
        ab[k] = (1 - damp) * y + damp * ab[k];
        combs[k][cpos[k]] = clamp(x + gComb * ab[k], -1, 1);
        if (++cpos[k] >= pf.combs[k]) cpos[k] = 0;
      }

      if (stOut) {
        let sL = clamp(accL * 2 + x, -1, 0.9999), sR = clamp(accR * 2 + x, -1, 0.9999);
        sL = bqStep(toneL, apStep(0, ml, sL));
        sR = bqStep(toneR, apStep(1, mr, sR));
        const al = antL, ar = antR; antL = sL; antR = sR;
        bufL[i] = bufL[i] * seco + ((sL + al) * 0.5) * molh;
        bufL[i + 1] = bufL[i + 1] * seco + sL * molh;
        bufR[i] = bufR[i] * seco + ((sR + ar) * 0.5) * molh;
        bufR[i + 1] = bufR[i + 1] * seco + sR * molh;
      } else {
        let s = clamp(accL + accR + x, -1, 0.9999);
        s = bqStep(toneL, apStep(1, mr, apStep(0, ml, s)));
        const a = antL; antL = s;
        bufL[i] = bufL[i] * seco + ((s + a) * 0.5) * molh;
        bufL[i + 1] = bufL[i + 1] * seco + s * molh;
        if (stIn) { bufR[i] = bufR[i] * seco + ((s + a) * 0.5) * molh; bufR[i + 1] = bufR[i + 1] * seco + s * molh; }
      }
    }
  }

  function processar(entrada, preset, recursos = {}, opcoes = {}) {
    const p = preset || (P ? P.cb2DefaultPreset(0) : null);
    const n = entrada.length;
    const L = Float32Array.from(entrada);
    const R = Float32Array.from(entrada);
    const st = { isStereo: false };
    const ord = P ? P.cb2SanitizeOrder(p.ordem) : p.ordem;
    const stAntes = P ? P.cb2HasStereoBeforeMono(p) : { aviso: false, blocos: [], destinoMono: '' };

    const colapsar = () => {
      if (st.isStereo) {
        for (let i = 0; i < n; i++) L[i] = (L[i] + R[i]) * 0.5;
        st.isStereo = false;
      }
    };

    for (const blk of ord) {
      if (blk === 0) { colapsar(); rodarAmp(L, n, p, recursos); }
      else if (blk === 1) { colapsar(); rodarIr(L, n, p, recursos); }
      else if (blk === 2) rodarMod(L, R, st, n, p);
      else if (blk === 3) rodarDelay(L, R, st, n, p);
      else if (blk === 4) rodarReverb(L, R, st, n, p);
    }

    const saidaMono = !!opcoes.saidaMono;
    const master = opcoes.master != null ? clamp(opcoes.master, 0, 1) : 1;
    const vol = opcoes.ignorarVolume ? 1 : (clamp(p.presetVol != null ? p.presetVol : 100, 0, 127) / 127) * 1.4;
    const g = master * vol;
    let peakL = 0, peakR = 0;
    for (let i = 0; i < n; i++) {
      let l = st.isStereo ? L[i] : L[i], r = st.isStereo ? R[i] : L[i];
      if (saidaMono) l = r = (l + r) * 0.5;
      l = clamp(l * g, -0.9999, 0.9999);
      r = clamp(r * g, -0.9999, 0.9999);
      L[i] = l; R[i] = r;
      if (Math.abs(l) > peakL) peakL = Math.abs(l);
      if (Math.abs(r) > peakR) peakR = Math.abs(r);
    }
    return { L, R, peakL, peakR, stereoAntesMono: stAntes, isStereo: st.isStereo && !saidaMono };
  }

  function gerarRiffTeste(duracaoSeg = 3.0, fs = FS) {
    const n = Math.round(duracaoSeg * fs), out = new Float32Array(n);
    let seed = 12345;
    const rnd = () => ((seed = (seed * 1103515245 + 12345) >>> 0) / 4294967296) * 2 - 1;
    const notas = [110, 164.81, 220, 277.18, 329.63, 277.18, 196, 146.83];
    const passo = Math.floor(n / notas.length);
    notas.forEach((f, j) => {
      const L = Math.round(fs / f), buf = new Float64Array(L);
      for (let i = 0; i < L; i++) buf[i] = rnd();
      let p = 0;
      for (let i = j * passo; i < n; i++) {
        const a = buf[p], b = buf[(p + 1) % L];
        buf[p] = 0.995 * 0.5 * (a + b);
        out[i] += 0.22 * a;
        p = (p + 1) % L;
      }
    });
    return out;
  }

  function gerarImpulso(n = FS) {
    const b = new Float32Array(n);
    b[0] = 1.0;
    return b;
  }

  const api = { processar, gerarRiffTeste, gerarImpulso };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.CubeSimV2 = api;
})(typeof self !== 'undefined' ? self : this);
