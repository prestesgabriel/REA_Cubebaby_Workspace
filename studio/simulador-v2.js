// Simulador estéreo 48 kHz em JS do Cube Baby Plus 2.0 (navegador e Node).
// Espelha o DSP em C (firmware-novo/dsp/): cadeia livre de 5 blocos (Amp/EQ3/Master, IR 512 taps,
// 6 Modulações Mono/Estéreo, 3 Delays Mono/Ping-Pong + BPM/figuras, 5 Reverbs Mono/Estéreo, Saída Mono).
(function (root) {
  'use strict';

  const P = root.CubeProto || (typeof require === 'function' ? require('./protocolo.js') : null);
  const D = root.CubeSimDsp || (typeof require === 'function' ? require('./sim-dsp.js') : null);
  const E = root.CubeSimEfeitos || (typeof require === 'function' ? require('./sim-efeitos.js') : null);
  const { FS, clamp, rodarAmp, rodarIr } = D;
  const { rodarMod, rodarDelay, rodarReverb } = E;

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
      let l = L[i], r = st.isStereo ? R[i] : L[i];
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
