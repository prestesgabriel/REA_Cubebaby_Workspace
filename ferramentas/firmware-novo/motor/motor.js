// Cópia em JavaScript do motor.c (mesma aritmética em float32, cada operação arredondada com Math.fround, na mesma ordem do C).
// Serve para medir no PC sem executável novo (Smart App Control) e para a prévia do Studio. Constantes lidas dos fontes em C
// (perfil_twin.c e meiabanda.h), para não haver duas cópias. Qualquer mudança no motor.c tem de ser repetida aqui.
'use strict';
const fs = require('fs'), path = require('path');
const fr = Math.fround;
const mul = (...v) => v.reduce((a, b) => fr(a * b));         // a*b*c... da esquerda para a direita, como no C
const add = (...v) => v.reduce((a, b) => fr(a + b));

function lerPerfil(arq) {
  const t = fs.readFileSync(arq, 'utf8'); const p = {};
  for (const m of t.matchAll(/\.(\w+)\s*=\s*([^,\n}]+)/g)) { const v = m[2].trim(); if (m[1] === 'nome') p.nome = v.replace(/"/g, ''); else if (v.startsWith('TAPER_')) p[m[1]] = v === 'TAPER_LOG' ? 1 : 0; else p[m[1]] = fr(parseFloat(v)); }
  return p;
}
function lerMeiaBanda(arq) {
  const t = fs.readFileSync(arq, 'utf8');
  const centro = fr(parseFloat(t.match(/MB_CENTRO ([-0-9.e]+)f/)[1]));
  const imp = [...t.slice(t.indexOf('{')).matchAll(/(-?[0-9.]+e?-?[0-9]*)f/g)].map((m) => fr(parseFloat(m[1])));
  return { centro, imp };
}
const DIR = __dirname;
const PERFIL_TWIN = lerPerfil(path.join(DIR, 'perfil_twin.c'));
const MB = lerMeiaBanda(path.join(DIR, 'meiabanda.h'));
const FS = fr(48000), FS2 = fr(96000), TS_PASSO = 16;
const K_GAIN = 0, K_BASS = 1, K_MID = 2, K_TREBLE = 3, K_PRESENCE = 4, K_MASTER = 5, K_N = 6;

function mt_exp2(x) {
  x = fr(x);
  if (x < -126) return 0;
  if (x > 126) x = fr(126);
  let i = Math.trunc(x); if (i > x) i--;
  const f = fr(x - i);
  const C = [0.693147182, 0.240226507, 0.0555041087, 0.00961812911, 0.00133335581, 0.000154035304].map(fr);
  let p = fr(add(C[4], mul(f, C[5])));
  p = add(C[3], mul(f, p)); p = add(C[2], mul(f, p)); p = add(C[1], mul(f, p)); p = add(C[0], mul(f, p)); p = add(1, mul(f, p));
  return fr(p * Math.pow(2, i));
}
const mt_db = (db) => mt_exp2(mul(db, fr(0.166096405)));
const coef_exp = (fc, fs) => mt_exp2(mul(fr(fr(mul(fr(-6.28318531), fc)) / fs), fr(1.44269504)));
function motor_taper(k, tipo) {
  let p = mul(k, fr(0.1)); if (p < 0) p = 0; if (p > 1) p = 1;
  if (tipo === 1) return mul(fr(mt_exp2(mul(fr(6.64385619), p)) - 1), fr(1 / 99));
  return p;
}
function ts_analogico(P, t, m, l) {
  t = fr(t); m = fr(m); l = fr(l);
  const { R1, R2, R3, R4, C1, C2, C3 } = P; const m2 = mul(m, m);
  const b = [0, 0, 0, 0], a = [1, 0, 0, 0];
  b[1] = add(mul(t, C1, R1), mul(m, C3, R3), mul(l, add(mul(C1, R2), mul(C2, R2))), add(mul(C1, R3), mul(C2, R3)));
  b[2] = add(fr(mul(t, add(mul(C1, C2, R1, R4), mul(C1, C3, R1, R4))) - mul(m2, add(mul(C1, C3, R3, R3), mul(C2, C3, R3, R3)))),
    mul(m, add(mul(C1, C3, R1, R3), mul(C1, C3, R3, R3), mul(C2, C3, R3, R3))),
    mul(l, add(mul(C1, C2, R1, R2), mul(C1, C2, R2, R4), mul(C1, C3, R2, R4))),
    mul(l, m, add(mul(C1, C3, R2, R3), mul(C2, C3, R2, R3))),
    add(mul(C1, C2, R1, R3), mul(C1, C2, R3, R4), mul(C1, C3, R3, R4)));
  {
    let s = fr(mul(l, m, add(mul(C1, C2, C3, R1, R2, R3), mul(C1, C2, C3, R2, R3, R4))) - mul(m2, add(mul(C1, C2, C3, R1, R3, R3), mul(C1, C2, C3, R3, R3, R4))));
    s = add(s, mul(m, add(mul(C1, C2, C3, R1, R3, R3), mul(C1, C2, C3, R3, R3, R4))));
    s = add(s, mul(t, C1, C2, C3, R1, R3, R4));
    s = fr(s - mul(t, m, C1, C2, C3, R1, R3, R4));
    b[3] = add(s, mul(t, l, C1, C2, C3, R1, R2, R4));
  }
  a[1] = add(add(mul(C1, R1), mul(C1, R3), mul(C2, R3), mul(C2, R4), mul(C3, R4)), mul(m, C3, R3), mul(l, add(mul(C1, R2), mul(C2, R2))));
  {
    let s = mul(m, add(fr(mul(C1, C3, R1, R3) - mul(C2, C3, R3, R4)), mul(C1, C3, R3, R3), mul(C2, C3, R3, R3)));
    s = add(s, mul(l, m, add(mul(C1, C3, R2, R3), mul(C2, C3, R2, R3))));
    s = fr(s - mul(m2, add(mul(C1, C3, R3, R3), mul(C2, C3, R3, R3))));
    s = add(s, mul(l, add(mul(C1, C2, R2, R4), mul(C1, C2, R1, R2), mul(C1, C3, R2, R4), mul(C2, C3, R2, R4))));
    a[2] = add(s, add(mul(C1, C2, R1, R4), mul(C1, C3, R1, R4), mul(C1, C2, R3, R4), mul(C1, C2, R1, R3), mul(C1, C3, R3, R4), mul(C2, C3, R3, R4)));
  }
  {
    let s = fr(mul(l, m, add(mul(C1, C2, C3, R1, R2, R3), mul(C1, C2, C3, R2, R3, R4))) - mul(m2, add(mul(C1, C2, C3, R1, R3, R3), mul(C1, C2, C3, R3, R3, R4))));
    s = add(s, mul(m, fr(add(mul(C1, C2, C3, R3, R3, R4), mul(C1, C2, C3, R1, R3, R3)) - mul(C1, C2, C3, R1, R3, R4))));
    s = add(s, mul(l, C1, C2, C3, R1, R2, R4));
    a[3] = add(s, mul(C1, C2, C3, R1, R3, R4));
  }
  return { b, a };
}
function ts_preparar(f, b, a, fs) {
  let s = 0;
  for (let it = 0; it < 30; it++) {
    const D = add(1, mul(s, add(a[1], mul(s, add(a[2], mul(s, a[3]))))));
    const Dp = add(a[1], mul(s, add(mul(2, a[2]), mul(3, a[3], s))));
    const ds = fr(D / Dp); s = fr(s - ds);
    if (mul(ds, ds) < mul(fr(1e-12), s, s)) break;
  }
  const p1 = fr(-s);
  const c2 = a[3], c1 = fr(a[2] - mul(a[3], p1)), c0 = fr(1 / p1);
  const w = fr(Math.sqrt(fr(c0 / c2))), k = fr(c1 / mul(c2, w));
  f.g1 = fr(p1 / mul(2, fs)); f.h1 = fr(f.g1 / add(1, f.g1));
  f.g = fr(w / mul(2, fs)); f.k = k; f.hh = fr(1 / add(1, mul(k, f.g), mul(f.g, f.g)));
  f.cH = fr(b[3] / c2); f.cB = fr(b[2] / mul(c2, w)); f.cL = fr(b[1] / mul(c2, w, w));
}
function ts_amostra(f, x) {
  const v = mul(fr(x - f.s0), f.h1), lp1 = add(v, f.s0); f.s0 = add(lp1, v);
  const y = fr(x - lp1);
  const hp = mul(fr(fr(y - mul(add(f.k, f.g), f.s1)) - f.s2), f.hh);
  const v1 = mul(f.g, hp), bp = add(v1, f.s1); f.s1 = add(bp, v1);
  const v2 = mul(f.g, bp), lp = add(v2, f.s2); f.s2 = add(lp, v2);
  return add(mul(f.cH, hp), mul(f.cB, bp), mul(f.cL, lp));
}
const novoF1 = () => ({ x1: 0, y1: 0 });
function hp(f, a, x) { const y = mul(a, fr(add(f.y1, x) - f.x1)); f.x1 = x; f.y1 = y; return y; }
function lp(f, a, x) { f.y1 = add(f.y1, mul(a, fr(x - f.y1))); return f.y1; }
const sat_tri = (x, a, b) => (x >= 0 ? fr(x / add(1, mul(a, x))) : fr(x / fr(1 - mul(b, x))));
const triodo = (x, a, b, bias) => fr(sat_tri(add(x, bias), a, b) - sat_tri(bias, a, b));

class Motor {
  constructor(P = PERFIL_TWIN) {
    this.p = P; this.linear = false;
    this.alvo = new Array(K_N).fill(0); this.k = new Array(K_N).fill(0);
    this.suav = coef_exp(fr(1 / mul(fr(6.28318531), fr(0.020))), FS);
    this.a_hp1 = coef_exp(P.hp1, FS2); this.a_lp1 = fr(1 - coef_exp(P.lp1, FS2));
    this.a_hp2 = coef_exp(P.hp2, FS2); this.a_lp2 = fr(1 - coef_exp(P.lp2, FS2));
    this.a_hpp = coef_exp(P.pres_fc, FS2);
    this.a_hps = coef_exp(P.hp_saida, FS2); this.a_lps = fr(1 - coef_exp(P.lp_saida, FS2));
    this.sag_at = fr(1 - coef_exp(fr(1 / mul(fr(6.28318531), fr(0.005))), FS2));
    this.sag_rel = fr(1 - coef_exp(fr(1 / mul(fr(6.28318531), fr(0.150))), FS2));
    this.ts = { g1: 0, h1: 0, g: 0, k: 0, hh: 0, cH: 0, cB: 0, cL: 0, s0: 0, s1: 0, s2: 0 }; this.ts_cont = 0;
    for (const n of ['hp1', 'lp1', 'hp2', 'lp2', 'hpp', 'hps', 'lps']) this['f_' + n] = novoF1();
    this.fb = 0; this.env = 0;
    this.hin = new Array(28).fill(0); this.iin = 0; this.hpar = new Array(28).fill(0); this.himp = new Array(14).fill(0); this.ipar = 0; this.iimp = 0;
    this.knobsJa([5, 5, 5, 5, 5, 5]);
  }
  knobs(k) { for (let i = 0; i < K_N; i++) this.alvo[i] = k[i] < 0 ? 0 : k[i] > 10 ? 10 : fr(k[i]); }
  knobsJa(k) { this.knobs(k); for (let i = 0; i < K_N; i++) this.k[i] = this.alvo[i]; this.tsAtualizar(); }
  tsAtualizar() {
    const P = this.p; const { b, a } = ts_analogico(P, motor_taper(this.k[K_TREBLE], P.taper_treble), motor_taper(this.k[K_MID], P.taper_mid), motor_taper(this.k[K_BASS], P.taper_bass));
    ts_preparar(this.ts, b, a, FS2);
  }
  cadeia(x, gv, gm, pres) {
    const P = this.p, lin = this.linear;
    let s = mul(P.g1, x);
    s = lin ? s : triodo(s, P.a1, P.b1, P.bias1);
    s = lp(this.f_lp1, this.a_lp1, hp(this.f_hp1, this.a_hp1, s));
    const y = ts_amostra(this.ts, s);
    s = mul(P.g2, gv, y);
    s = lin ? s : triodo(s, P.a2, P.b2, P.bias2);
    s = lp(this.f_lp2, this.a_lp2, hp(this.f_hp2, this.a_hp2, s));
    if (!lin) s = fr(s / add(1, mul(P.c_pi, Math.abs(s))));
    s = mul(s, gm);
    const u = fr(s - mul(P.beta, this.fb));
    let g = P.gp;
    if (!lin) g = fr(g / add(1, mul(P.sag, this.env)));
    let v = mul(g, u);
    if (!lin) v = fr(v / fr(Math.sqrt(add(1, mul(v, v)))));
    const alto = hp(this.f_hpp, this.a_hpp, v);
    this.fb = fr(v - mul(pres, alto));
    const av = Math.abs(v);
    this.env = add(this.env, mul(av > this.env ? this.sag_at : this.sag_rel, fr(av - this.env)));
    return lp(this.f_lps, this.a_lps, hp(this.f_hps, this.a_hps, v));
  }
  processar(buf, n = buf.length, ini = 0) {   // buf: Float32Array (no lugar), 48 kHz
    const P = this.p;
    for (let j = ini; j < ini + n; j++) {
      for (let i = 0; i < K_N; i++) this.k[i] = add(this.alvo[i], mul(this.suav, fr(this.k[i] - this.alvo[i])));
      if (++this.ts_cont >= TS_PASSO) { this.ts_cont = 0; this.tsAtualizar(); }
      const gdb = add(P.gain_db0, mul(fr(P.gain_db10 - P.gain_db0), this.k[K_GAIN], fr(0.1)));
      const gref = add(P.gain_db0, mul(fr(0.5), fr(P.gain_db10 - P.gain_db0)));
      const gv = mt_db(gdb), comp = mt_db(mul(fr(-P.gain_comp), fr(gdb - gref)));
      const gm = mt_db(add(P.master_db0, mul(fr(P.master_db10 - P.master_db0), this.k[K_MASTER], fr(0.1))));
      const dp = mul(fr(this.k[K_PRESENCE] - 5), fr(0.2)), pres = dp >= 0 ? mul(P.pres_alto, dp) : mul(P.pres_baixo, dp);
      this.hin[this.iin] = fr(buf[j]);
      let par = 0, idx = this.iin;
      for (let t = 0; t < MB.imp.length; t++) { par = add(par, mul(MB.imp[t], this.hin[idx])); idx = idx ? idx - 1 : 27; }
      let i13 = this.iin - 13; if (i13 < 0) i13 += 28;
      const imp = mul(2, MB.centro, this.hin[i13]);
      this.iin = this.iin === 27 ? 0 : this.iin + 1;
      const v0 = this.cadeia(mul(2, par), gv, gm, pres);
      const v1 = this.cadeia(imp, gv, gm, pres);
      this.hpar[this.ipar] = v0;
      let z = 0; idx = this.ipar;
      for (let t = 0; t < MB.imp.length; t++) { z = add(z, mul(MB.imp[t], this.hpar[idx])); idx = idx ? idx - 1 : 27; }
      this.ipar = this.ipar === 27 ? 0 : this.ipar + 1;
      z = add(z, mul(MB.centro, this.himp[this.iimp]));
      this.himp[this.iimp] = v1; this.iimp = this.iimp === 13 ? 0 : this.iimp + 1;
      z = mul(z, mul(P.nivel, comp));
      let az = Math.abs(z);
      if (az > fr(0.9)) { const e = fr(az - fr(0.9)); az = add(fr(0.9), fr(e / add(1, mul(10, e)))); z = z < 0 ? -az : az; }
      buf[j] = z;
    }
  }
}
// processa em blocos de 128 (como o pedal)
function rodar(m, x) { for (let i = 0; i < x.length; i += 128) m.processar(x, Math.min(128, x.length - i), i); return x; }

module.exports = { Motor, rodar, PERFIL_TWIN, MB, ts_analogico, ts_preparar, ts_amostra, motor_taper, mt_exp2, K_GAIN, K_BASS, K_MID, K_TREBLE, K_PRESENCE, K_MASTER };
