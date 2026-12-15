// Efeitos de modulação, delay e reverb do simulador estéreo 48 kHz (Cube Baby Plus 2.0).
(function (root) {
  'use strict';

  const P = root.CubeProto || (typeof require === 'function' ? require('./protocolo.js') : null);
  const D = root.CubeSimDsp || (typeof require === 'function' ? require('./sim-dsp.js') : null);
  const { FS, clamp, tanhSuave, bqId, bqStep, rbjPeaking, rbjLowPass, rbjHighPass, decimarPar, lfoForma, lerAnel } = D;

  function rodarModDelay(bufL, bufR, n, { tipo, stOut, stIn, lfoF, passo, depth, mix, fb, preL, preR }) {
    const tam = (stOut && stIn) ? 450 : 900;
    const lin = new Float64Array(900);
    const centro = tipo === 5 ? (tam === 450 ? 180 : 380) : 4;
    const swing = depth * (tipo === 5 ? (tam === 450 ? 240 : 480) : (tam === 450 ? 400 : 800));
    let pos = 0, ph = 0;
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
  }

  function rodarModTremolo(bufL, bufR, n, { stOut, stIn, lfoF, passo, depth, mix }) {
    const ed = depth * mix;
    let ph = 0;
    for (let i = 0; i < n; i++) {
      ph = (ph + passo) % 1;
      const gl = 1 - lfoForma(lfoF, ph) * ed;
      bufL[i] *= gl;
      if (stOut) bufR[i] *= (1 - lfoForma(lfoF, ph + 0.5) * ed);
      else if (stIn) bufR[i] *= gl;
    }
  }

  function rodarModDimension(bufL, bufR, n, p, { stOut, stIn, lfoF, mix }) {
    const TAXA = [0.35, 0.45, 0.55, 0.70], SWING = [10, 19, 34, 53];
    const modo = (p.modFlags >> 4) & 3, passoD = TAXA[modo] / FS, swingD = SWING[modo];
    const tam = 450, centro = 264, hpA = 0.9683;
    const lin = new Float64Array(900), linB = lin.subarray(450);
    let pos = 0, ph = 0, hAx = 0, hAy = 0, hBx = 0, hBy = 0;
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
  }

  function rodarModFiltro(bufL, bufR, n, { tipo, stOut, stIn, lfoF, stages, passo, depth, mix, fb, fmin, fmax }) {
    const apl = new Float64Array(12), apr = new Float64Array(12), span = (fmax - fmin) * depth;
    const step4 = (x, co, st, base) => {
      const y = x * co[0] + st[base] * co[1] + st[base + 1] * co[2] - st[base + 2] * co[3] - st[base + 3] * co[4];
      st[base + 1] = st[base]; st[base] = x; st[base + 3] = st[base + 2]; st[base + 2] = y;
      return y;
    };
    const tPh = Math.tan(5000 * Math.PI / FS), aPh = (tPh - 1) / (tPh + 1);
    const qmul = 0.08 + (1 - fb) * 0.45;
    const coefs = (f) => {
      if (tipo === 2) { const b1 = -Math.cos(f * 2 * Math.PI / FS) * (1 - aPh); return [-aPh, b1, 1, b1, -aPh]; }
      if (tipo === 3) {
        const t = Math.tan((f * 0.5) * Math.PI / FS), a = (t - 1) / (t + 1), b0 = (a + 1) * 0.5;
        return [b0, 0, -b0, -Math.cos(f * 2 * Math.PI / FS) * (1 - a), -a];
      }
      const w = (f * 2 * Math.PI) / FS, k = Math.min(0.65, w * qmul), uk = 1 - k, b0 = k * uk;
      return [b0, 0, -b0, -2 * Math.cos(w) * uk, uk * uk];
    };
    let ph = 0;
    for (let i = 0; i < n; i++) {
      ph = (ph + passo) % 1;
      const cL = coefs(fmin + lfoForma(lfoF, ph) * span), xl = bufL[i];
      let yl = tipo === 2 ? xl + fb * 0.4 * apl[4 * (stages - 1) + 2] : xl;
      if (tipo === 2) { for (let k = 0; k < stages; k++) yl = step4(yl, cL, apl, k * 4); bufL[i] = mix * yl + (1 - mix * 0.45) * xl; }
      else { yl = step4(yl, cL, apl, 8); bufL[i] = mix * yl + (1 - mix) * xl; }
      if (stOut || stIn) {
        const cR = stOut ? coefs(fmin + lfoForma(lfoF, ph + (tipo === 2 ? 0.5 : 0.25)) * span) : cL, xr = bufR[i];
        let yr = tipo === 2 ? xr + fb * 0.4 * apr[4 * (stages - 1) + 2] : xr;
        if (tipo === 2) { for (let k = 0; k < stages; k++) yr = step4(yr, cR, apr, k * 4); bufR[i] = mix * yr + (1 - mix * 0.45) * xr; }
        else { yr = step4(yr, cR, apr, 8); bufR[i] = mix * yr + (1 - mix) * xr; }
      }
    }
  }

  function rodarMod(bufL, bufR, state, n, p) {
    if (!(p.ativos & 4)) return;
    const tipo = clamp(p.modTipo, 0, 6);
    const stOut = !!(p.modFlags & 1), stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }
    const lfoF = p.modLfoForma != null ? clamp(p.modLfoForma, 0, 100) : (((p.modFlags >> 1) & 3) * 50);
    const stages = clamp(((p.modFlags >> 4) & 3) + 1, 1, 3);
    const passo = (0.05 + p.modRate * 0.08) / FS;
    const depth = clamp(p.modDepth * 0.01, 0, 1);
    const mix = clamp(p.modMix * 0.01, 0, 1);
    const fb = clamp(p.modFb * 0.0085, 0, 0.85);
    const fmin = 40 + p.modFmin * 39.6;
    const fmax = Math.max(fmin + 50, 200 + p.modFmax * 118);
    const preL = bqId(), preR = bqId();
    rbjLowPass(preL, 6500, 0.7071, FS); rbjLowPass(preR, 6500, 0.7071, FS);
    const ctx = { tipo, stOut, stIn, lfoF, stages, passo, depth, mix, fb, fmin, fmax, preL, preR };
    if (tipo === 5 || tipo === 0) rodarModDelay(bufL, bufR, n, ctx);
    else if (tipo === 1) rodarModTremolo(bufL, bufR, n, ctx);
    else if (tipo === 6) rodarModDimension(bufL, bufR, n, p, ctx);
    else rodarModFiltro(bufL, bufR, n, ctx);
  }

  function configurarFiltrosDelay(f, tipo) {
    if (tipo === 0) rbjLowPass(f[0], 10000, 0.7071, 24000);
    else if (tipo === 1) { rbjHighPass(f[0], 110, 0.7071, 24000); rbjLowPass(f[1], 2400, 0.7071, 24000); }
    else { rbjHighPass(f[0], 170, 0.8, 24000); rbjLowPass(f[1], 3600, 0.9, 24000); }
  }

  function saturarDelay(y, tipo) {
    if (tipo === 1) return tanhSuave(y * 1.15) * 0.87;
    if (tipo === 2) return tanhSuave(y * 1.3) * 0.78;
    return y;
  }

  function rodarDelay(bufL, bufR, state, n, p) {
    if (!(p.ativos & 8)) return;
    const tipo = clamp(p.dlyTipo, 0, 2), stOut = !!(p.dlyFlags & 1), stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }
    const eff = P ? P.cb2DelayEffectiveMs(p) : { amostras: clamp(p.dlyTimeMs * 24, 24, stOut ? 6120 : 12264) };
    const tamAlvo = eff.amostras, fb = clamp(p.dlyFb * 0.0095, 0, 0.95), mix = clamp(p.dlyMix * 0.01, 0, 1);
    const seco = mix >= 0.5 ? -mix * 2 + 2 : 1, molh = mix >= 0.5 ? 1 : mix * 2;
    const wobV = (0.2 + clamp(p.dlyModRate != null ? p.dlyModRate : 30, 0, 100) * 0.058) / 24000;
    const wobAmp = clamp((p.dlyModDepth != null ? p.dlyModDepth : 0) * 0.01, 0, 1) * 84;
    const fL = [bqId(), bqId()], fR = [bqId(), bqId()];
    configurarFiltrosDelay(fL, tipo); configurarFiltrosDelay(fR, tipo);
    const linL = new Float64Array(stOut ? 6144 : 12288), linR = stOut ? new Float64Array(6144) : null;
    const dec = [0, 0, 0];
    let pL = 0, pR = 0, aL = 0, aR = 0, wob = 0;

    for (let k = 0; k + 1 < n; k += 2) {
      const xd = decimarPar(stIn ? (bufL[k] + bufR[k]) * 0.5 : bufL[k], stIn ? (bufL[k + 1] + bufR[k + 1]) * 0.5 : bufL[k + 1], dec);
      let atrL = tamAlvo, atrR = tamAlvo;
      if (wobAmp > 0) {
        wob = (wob + wobV) % 1;
        const ex = Math.min(wobAmp, tamAlvo * 0.35), teto = stOut ? 6142 : 12286;
        atrL = clamp(tamAlvo - ex + 2 * ex * lfoForma(0, wob), 2, teto);
        atrR = clamp(tamAlvo - ex + 2 * ex * lfoForma(0, wob + 0.5), 2, teto);
      }
      if (!stOut) {
        const y = saturarDelay(bqStep(fL[1], bqStep(fL[0], lerAnel(linL, pL, 12288, atrL))), tipo);
        linL[pL] = clamp(fb * y + xd, -1, 1); if (++pL >= 12288) pL = 0;
        const ant = aL; aL = y;
        bufL[k] = ((ant + y) * 0.5) * molh + seco * bufL[k]; bufL[k + 1] = y * molh + seco * bufL[k + 1];
        if (stIn) { bufR[k] = ((ant + y) * 0.5) * molh + seco * bufR[k]; bufR[k + 1] = y * molh + seco * bufR[k + 1]; }
      } else {
        const yL = saturarDelay(bqStep(fL[1], bqStep(fL[0], lerAnel(linL, pL, 6144, atrL))), tipo);
        const yR = saturarDelay(bqStep(fR[1], bqStep(fR[0], lerAnel(linR, pR, 6144, atrR))), tipo);
        linL[pL] = clamp(fb * yR + xd, -1, 1); linR[pR] = clamp(fb * yL, -1, 1);
        if (++pL >= 6144) pL = 0; if (++pR >= 6144) pR = 0;
        const al = aL, ar = aR; aL = yL; aR = yR;
        bufL[k] = ((al + yL) * 0.5) * molh + seco * bufL[k]; bufL[k + 1] = yL * molh + seco * bufL[k + 1];
        bufR[k] = ((ar + yR) * 0.5) * molh + seco * bufR[k]; bufR[k + 1] = yR * molh + seco * bufR[k + 1];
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

  function criarEstadoReverb(pf, tipo, p) {
    const tn = clamp(p.revTone * 0.01, 0, 1);
    const toneL = bqId(), toneR = bqId();
    if (tipo === 3) rbjPeaking(toneL, 1800, 1.2, 4 * (0.5 + 0.5 * tn), 24000);
    else rbjLowPass(toneL, 1200 * Math.pow(2, tn * 3.17), 0.7071, 24000);
    Object.assign(toneR, toneL);
    return {
      gComb: pf.gmin + (pf.gmax - pf.gmin) * clamp(p.revDecay * 0.01, 0, 1),
      damp: clamp(Math.round(pf.damp * (1.25 - 0.65 * tn)), 10, 440) / 512,
      modAmp: Math.min(14, clamp(p.revMod * 0.01, 0, 1) * 10 * pf.modm),
      modInc: tipo === 4 ? 3.8e-5 : 2.6e-5,
      toneL, toneR,
      combs: pf.combs.map((t) => new Float64Array(t)), cpos: new Int32Array(6), ab: new Float64Array(6),
      aps: pf.aps.map((t) => new Float64Array(t)), apos: new Int32Array(2),
      pre: pf.pre > 0 ? new Float64Array(pf.pre) : null,
    };
  }

  function rodarReverb(bufL, bufR, state, n, p) {
    if (!(p.ativos & 16)) return;
    const tipo = clamp(p.revTipo, 0, 4), pf = REV_PERFIS[tipo];
    const stOut = !!(p.revFlags & 1), stIn = state.isStereo;
    if (stOut && !stIn) { bufR.set(bufL); state.isStereo = true; }
    const mix = clamp(p.revMix * 0.01, 0, 1);
    const seco = mix <= 0.75 ? 1 - 0.15 * (mix / 0.75) : 0.85 * (1 - (mix - 0.75) * 4);
    const molh = (mix <= 0.75 ? (mix / 0.75) : (1 + 0.25 * (mix - 0.75) * 4)) * pf.wet;
    const rv = criarEstadoReverb(pf, tipo, p);
    const dec = [0, 0, 0];
    let pPos = 0, phMod = 0, antL = 0, antR = 0;

    const apStep = (k, mSamp, x) => {
      const tam = pf.aps[k], buf = rv.aps[k], pos = rv.apos[k];
      let d = pos - (tam - 18 + mSamp); while (d < 0) d += tam;
      const i = Math.trunc(d) % tam, j = (i + 1) % tam, fr = d - Math.trunc(d);
      const bo = (1 - fr) * buf[i] + fr * buf[j], vn = x + pf.apg * bo;
      buf[pos] = vn; rv.apos[k] = (pos + 1) % tam;
      return bo - pf.apg * vn;
    };

    for (let i = 0; i + 1 < n; i += 2) {
      const xd = decimarPar(stIn ? (bufL[i] + bufR[i]) * 0.5 : bufL[i], stIn ? (bufL[i + 1] + bufR[i + 1]) * 0.5 : bufL[i + 1], dec);
      phMod = (phMod + rv.modInc) % 1;
      const ml = Math.sin(2 * Math.PI * phMod) * rv.modAmp, mr = Math.sin(2 * Math.PI * (phMod + 0.5)) * rv.modAmp;
      let x = xd * 0.25;
      if (rv.pre) { x = rv.pre[pPos]; rv.pre[pPos] = xd * 0.25; if (++pPos >= pf.pre) pPos = 0; }
      let accL = 0, accR = 0;
      for (let k = 0; k < 6; k++) {
        const y = rv.combs[k][rv.cpos[k]];
        if (k & 1) accR += 0.625 * y; else accL += 0.625 * y;
        rv.ab[k] = (1 - rv.damp) * y + rv.damp * rv.ab[k];
        rv.combs[k][rv.cpos[k]] = clamp(x + rv.gComb * rv.ab[k], -1, 1);
        if (++rv.cpos[k] >= pf.combs[k]) rv.cpos[k] = 0;
      }
      if (stOut) {
        const sL = bqStep(rv.toneL, apStep(0, ml, clamp(accL * 2 + x, -1, 0.9999)));
        const sR = bqStep(rv.toneR, apStep(1, mr, clamp(accR * 2 + x, -1, 0.9999)));
        const al = antL, ar = antR; antL = sL; antR = sR;
        bufL[i] = bufL[i] * seco + ((sL + al) * 0.5) * molh; bufL[i + 1] = bufL[i + 1] * seco + sL * molh;
        bufR[i] = bufR[i] * seco + ((sR + ar) * 0.5) * molh; bufR[i + 1] = bufR[i + 1] * seco + sR * molh;
      } else {
        const s = bqStep(rv.toneL, apStep(1, mr, apStep(0, ml, clamp(accL + accR + x, -1, 0.9999))));
        const a = antL; antL = s;
        bufL[i] = bufL[i] * seco + ((s + a) * 0.5) * molh; bufL[i + 1] = bufL[i + 1] * seco + s * molh;
        if (stIn) { bufR[i] = bufR[i] * seco + ((s + a) * 0.5) * molh; bufR[i + 1] = bufR[i + 1] * seco + s * molh; }
      }
    }
  }

  const api = { rodarMod, rodarDelay, rodarReverb };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.CubeSimEfeitos = api;
})(typeof self !== 'undefined' ? self : this);
