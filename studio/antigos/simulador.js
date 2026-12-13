// Simulador offline do caminho amp -> tone -> cab do Cube Baby (navegador e Node).
// Reproduz as INSTRUCOES de maquina (REA_Cubebaby_Original: decompilacao/saidas-texto/ins-cadeia-audio-20261128.txt e ins-cab-ir-20261128.txt):
//   no 0x17 (FUN_00832c10): passa-alta fixo FUN_00832b80 -> amp_processar (0x8328F0) -> saturacao Q31
//   no 0x13 (FUN_00832d24): modulacao -> delay -> reverb -> cab/IR (FUN_00833130) -> volume -> limite +-0,9999 (FUN_0083563c)
// NAO simula: modulacao, delay, reverb (ainda nao portados); controle automatico de nivel (desligado de fabrica: +0x4C = 0).
// Taxa base suposta 48 kHz (SUPOSICAO); o amp roda 2 subamostras por amostra.
(function (root) {
  'use strict';
  const f32 = (b, o) => new DataView(Uint8Array.from(b.slice(o, o + 4)).buffer).getFloat32(0, true);
  const readCoefs = (b, off, n, stride) => { const c = new Float64Array(n * 5); for (let i = 0; i < n; i++) for (let j = 0; j < 5; j++) c[i * 5 + j] = f32(b, off + i * stride + j * 4); return c; };

  // cascata (biquad_cascata_5coef / _7floats): por etapa estado [x1,x2,y1,y2]; y = b0x+b1x1+b2x2-a1y1-a2y2; TODAS as etapas rodam
  function cascade(c, st, n, x) {
    for (let i = 0; i < n; i++) {
      const k = i * 5, s = i * 4;
      const y = c[k] * x + c[k + 1] * st[s] + c[k + 2] * st[s + 1] - c[k + 3] * st[s + 2] - c[k + 4] * st[s + 3];
      st[s + 1] = st[s]; st[s] = x; st[s + 3] = st[s + 2]; st[s + 2] = y; x = y;
    }
    return x;
  }
  // amp_curva_buscar: x>0 -> indice trunc(x*256); x<=0 -> indice trunc(x*-256) e resultado negado; indice > 254 -> ponto 255
  function curva(cv, x) {
    const neg = !(x > 0); const t = x * (neg ? -256 : 256); const i = Math.trunc(t);
    let v; if (i > 254) v = cv[255]; else { const fr = t - i; v = fr * cv[i + 1] + cv[i] * (1 - fr); }
    return neg ? -v : v;
  }
  // amp_clipper_suave (K = 0,9999 ; saida x 0,6)
  const K = 0.9999, KN = -0.9999, M = 0.6;
  function clipper(x, t) {
    let y;
    if (t + 1 < x) y = K;
    else if (t < x) y = t + (K - t) * Math.sqrt(x - t);
    else if (x < -(t + 1)) y = KN;
    else if (x < -t) y = -t - (K - t) * Math.sqrt(-x - t);
    else y = x;
    return y * M;
  }
  const sat = (x) => (x >= 1 ? 1 : (x < -1 ? -1 : x)); // vcvt.s32.f32 #31 satura

  // passa-alta fixo da entrada (FUN_00832b80): b0=b2=0,9980581 b1=-1,996116 a1=-1,996112 a2=0,9961202
  const HPF = Float64Array.from([0.9980581, -1.996116, 0.9980581, -1.996112, 0.9961202]);

  // amp: setor do amp (>= 0x62C B a partir do inicio do setor); tone: 56 B (2 etapas x 7 floats) ou null; ir: bloco de 2056 B ou null; master: multiplicador global (padrao 1)
  function criar(amp, ganho, tone, ir, volume, master) {
    const pre = readCoefs(amp, 0x50, 10, 20), post = readCoefs(amp, 0x51c, 10, 20), dec = readCoefs(amp, 0x5e8, 2, 28);
    const cv = new Float64Array(256); for (let i = 0; i < 256; i++) cv[i] = f32(amp, 0x11c + i * 4);
    const T = f32(amp, 0x0c + ganho * 4) * f32(amp, 0x118), G2 = f32(amp, 0x2c + ganho * 4);
    const OUT = f32(amp, 0x5e4), MP = f32(amp, 0x620), MO = f32(amp, 0x624), TH = f32(amp, 0x628);
    const tc = tone ? readCoefs(tone, 0, 2, 28) : null;
    let h = null, irG = 0;
    // o firmware copia o bloco a partir do byte 1 e liga o gabinete sempre que o cab != 0: o 1o campo do bloco ('flag') não é lido (ir_carregar_slot_flash, VERIFICADO 30/11)
    if (ir) { irG = f32(ir, 4); h = new Float64Array(512); for (let i = 0; i < 512; i++) h[i] = f32(ir, 8 + i * 4); }
    const sH = new Float64Array(4), sPre = new Float64Array(40), sPost = new Float64Array(40), sDec = new Float64Array(8), sTone = new Float64Array(8);
    const hist = new Float64Array(512); let hp = 0; let prev = 0; let g = T; // ganho ja no valor final (regime)
    const vol = volume === undefined ? 1 : volume;
    const mst = master === undefined ? 1 : master;
    function amostra(xin) {
      const x = cascade(HPF, sH, 1, xin);
      const sub = [prev, (prev + x) * 0.5]; prev = x;
      if (g < T) g = Math.min(g + 0.002, T); else if (g > T) g = Math.max(g - 0.002, T);
      for (let k = 0; k < 2; k++) {
        let v = cascade(pre, sPre, 10, sub[k] * g);
        v = curva(cv, v);
        v = cascade(post, sPost, 10, v * G2);
        sub[k] = OUT * v;
      }
      let d = cascade(dec, sDec, 2, (sub[0] + sub[1]) * 0.5);
      if (tc) d = cascade(tc, sTone, 2, d);
      let y = sat(clipper(d * MP + x * MO, TH)); // nivel automatico = 1,0 em regime
      if (h) { hist[hp] = y; let acc = 0; for (let k = 0; k < 512; k++) acc += h[k] * hist[(hp - k + 512) & 511]; hp = (hp + 1) & 511; y = (1 - irG) * acc; }
      y = y * vol * mst; return y > 0.9999 ? 0.9999 : (y < -0.9999 ? -0.9999 : y);
    }
    return { amostra, processar: (entrada) => { const o = new Float32Array(entrada.length); for (let i = 0; i < entrada.length; i++) o[i] = amostra(entrada[i]); return o; } };
  }
  // tabela do tone no .up: 16 conjuntos de 56 B em flash 0xC488C0 (arquivo 0x489C0); indice = 15 - tone
  const toneDoUp = (up, tone) => { const o = 0x489c0 + (15 - tone) * 0x38; return Array.from(up.slice(o, o + 0x38)); };

  // sinal de teste: notas dedilhadas (Karplus-Strong), deterministico
  function sinalTeste(fs, seg) {
    const n = Math.round(fs * seg), out = new Float32Array(n); let seed = 12345; const rnd = () => ((seed = (seed * 1103515245 + 12345) >>> 0) / 4294967296) * 2 - 1;
    const notas = [82.41, 110, 146.83, 196, 246.94, 329.63, 196, 110]; const passo = Math.floor(n / notas.length);
    notas.forEach((f, j) => { const L = Math.round(fs / f), buf = new Float64Array(L); for (let i = 0; i < L; i++) buf[i] = rnd(); let p = 0;
      for (let i = j * passo; i < n; i++) { const a = buf[p], b = buf[(p + 1) % L]; buf[p] = 0.996 * 0.5 * (a + b); out[i] += 0.25 * a; p = (p + 1) % L; } });
    return out;
  }
  const api = { criar, toneDoUp, sinalTeste, curva, clipper, cascade };
  if (typeof module !== 'undefined' && module.exports) module.exports = api; else root.CubeSim = api;
})(typeof self !== 'undefined' ? self : this);
