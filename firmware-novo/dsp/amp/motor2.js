// Cópia em JavaScript do motor v2 (motor2.h + motor2_frio.c): mesma aritmética em float32 (Math.fround a cada operação,
// na mesma ordem do C compilado com -ffp-contract=off). Perfis lidos de perfis2.c e perfil_twin.c (uma cópia só dos
// valores). Tone stack, mt_exp2 e taper vêm do motor.js. Qualquer mudança no C tem de ser repetida aqui; o teste
// firmware-novo/testes/teste-motor2.js compara as duas saídas bit a bit.
'use strict';
const fs = require('fs'), path = require('path');
const M1 = require('./motor.js');
const { ts_analogico, ts_preparar, ts_amostra, motor_taper, mt_exp2 } = M1;
const fr = Math.fround;
const mul = (...v) => v.reduce((a, b) => fr(a * b));
const add = (...v) => v.reduce((a, b) => fr(a + b));
const sub = (a, b) => fr(a - b), div = (a, b) => fr(a / b);
const K_GAIN = 0, K_BASS = 1, K_MID = 2, K_TREBLE = 3, K_PRESENCE = 4, K_MASTER = 5, K_N = 6;
const FS = fr(48000), PASSO = 16, MAX_EST = 4;
const CONST = { M2_TS_FMV: 0, M2_PRES_NFB: 0, M2_PRES_CUT: 1, M2_ADAA_PI: 16, M2_ADAA_POWER: 32, M2_ADAA_TUDO: 0x3F, TAPER_LIN: 0, TAPER_LOG: 1 };

// ---------- perfis (lidos dos fontes em C) ----------
function lerPerfisC(dir) {
  const um = (t) => { t = t.trim(); const x = t in CONST ? CONST[t] : parseFloat(t.replace(/f$/, '')); if (Number.isNaN(x)) throw new Error('valor: ' + t); return x; };
  const valor = (v) => (v.includes('|') ? v.split('|').reduce((acc, t) => acc | um(t), 0) : um(v));
  const semComent = (t) => t.replace(/\/\*[\s\S]*?\*\//g, '').replace(/\/\/[^\n]*/g, '');
  const campos = (txt) => { const p = {}; for (const m of txt.matchAll(/\.(\w+)\s*=\s*([^,\n}]+)/g)) p[m[1]] = m[2].trim(); return p; };
  const rc = {};                                                      // perfil_t (tone stack): só os campos numéricos e tapers
  const t1 = semComent(fs.readFileSync(path.join(dir, 'perfil_twin.c'), 'utf8'));
  for (const m of t1.matchAll(/const perfil_t (\w+) = \{([\s\S]*?)\n\};/g)) {
    const c = campos(m[2]), p = {};
    for (const [k, v] of Object.entries(c)) if (k !== 'nome') p[k] = /TAPER_/.test(v) ? CONST[v] : fr(parseFloat(v));
    rc[m[1]] = p;
  }
  const out = {};
  const t2 = semComent(fs.readFileSync(path.join(dir, 'perfis2.c'), 'utf8'));
  for (const m of t2.matchAll(/const perfil2_t (\w+) = \{([\s\S]*?)\n\};/g)) {
    let corpo = m[2]; const est = [];
    const me = corpo.match(/\.est\s*=\s*\{([\s\S]*?\})\s*\}/);
    if (me) { for (const e of me[1].matchAll(/\{([^}]*)\}/g)) { const c = campos(e[1]), q = {}; for (const k of ['g', 'a', 'b', 'bias', 'hp', 'lp']) q[k] = fr(c[k] !== undefined ? valor(c[k]) : 0); est.push(q); } corpo = corpo.replace(me[0], ''); }
    const c = campos(corpo), p = { est };
    for (const [k, v] of Object.entries(c)) {
      if (k === 'nome') p.nome = v.replace(/"/g, '');
      else if (k === 'ts_rc') { const n = v.replace('&', '').trim(); if (!rc[n]) throw new Error('ts_rc desconhecido: ' + n); p.ts_rc = rc[n]; }
      else p[k] = /^(ts_tipo|n_est|ts_pos|gain_pos|adaa|pres_tipo)$/.test(k) ? valor(v) : fr(valor(v));
    }
    for (const k of ['ts_lmin', 'gain_db0', 'gain_db10', 'gain_comp', 'c_pi', 'master_db0', 'master_db10', 'gp', 'beta', 'sag', 'pres_fc', 'pres_alto', 'pres_baixo',
      'fb_lp', 'cut_fc0', 'cut_fc10', 'eq_fc', 'eq_q', 'eq_db', 'spk_fres', 'spk_qms', 'spk_res_re', 'spk_fle', 'spk_zout_re', 'hp_saida', 'lp_saida', 'nivel',
      'ts_tipo', 'n_est', 'ts_pos', 'gain_pos', 'adaa', 'pres_tipo']) if (p[k] === undefined) p[k] = 0;
    while (p.est.length < MAX_EST) p.est.push({ g: 0, a: 0, b: 0, bias: 0, hp: 0, lp: 0 });
    out[m[1]] = p;
  }
  return out;
}
const PERFIS = lerPerfisC(__dirname);

// ---------- funções (= motor2_frio.c e motor2.h) ----------
const coef = (fc) => mt_exp2(mul(div(mul(fr(-6.28318531), fc), FS), fr(1.44269504)));
const F32 = new Float32Array(1), U32 = new Uint32Array(F32.buffer);
function m2_ln(x) {
  F32[0] = x; let e = ((U32[0] >>> 23) & 255) - 127;
  U32[0] = (U32[0] & 0x007FFFFF) | 0x3F800000;
  let n = F32[0]; if (n > fr(1.41421356)) { n = mul(n, 0.5); e++; }
  const s = div(sub(n, 1), add(n, 1)), w = mul(s, s);
  const p = add(1, mul(w, add(fr(0.333333333), mul(w, add(fr(0.2), mul(w, add(fr(0.142857143), mul(w, fr(0.111111111)))))))));
  return add(mul(fr(e), fr(0.693147181)), mul(mul(2, s), p));
}
function m2_tan(x) { const w = mul(x, x); return mul(x, add(1, mul(w, add(fr(0.333333333), mul(w, add(fr(0.133333333), mul(w, fr(0.0539682540)))))))); }
const novoF1 = () => ({ x1: 0, y1: 0 });
const novoSvf = () => ({ g: 0, k: 0, hh: 0, mix: 0, s1: 0, s2: 0 });
function svf_pico(f, fc, k, mix) { f.g = m2_tan(div(mul(fr(3.14159265), fc), FS)); f.k = k; f.hh = div(1, add(add(1, mul(k, f.g)), mul(f.g, f.g))); f.mix = mix; }
function hp(f, a, x) { const y = mul(a, sub(add(f.y1, x), f.x1)); f.x1 = x; f.y1 = y; return y; }
function lp(f, a, x) { f.y1 = add(f.y1, mul(a, sub(x, f.y1))); return f.y1; }
const sat = (x, a, b) => (x >= 0 ? div(x, add(1, mul(a, x))) : div(x, sub(1, mul(b, x))));
function pico(f, x) {
  const h = mul(sub(sub(x, mul(add(f.k, f.g), f.s1)), f.s2), f.hh);
  const v1 = mul(f.g, h), bp = add(v1, f.s1); f.s1 = add(bp, v1);
  const v2 = mul(f.g, bp), l = add(v2, f.s2); f.s2 = add(l, v2);
  return add(x, mul(f.mix, bp));
}
const phi = (w) => add(fr(0.333328728), mul(w, add(fr(0.200574874), mul(w, add(fr(0.131887021), mul(w, fr(0.17461246)))))));
function antider(t, a, ia2) {
  const x = mul(a, t);
  if (x <= 2) { const s = div(x, add(2, x)), w = mul(s, s); return mul(ia2, sub(mul(s, x), mul(mul(mul(2, s), w), phi(w)))); }
  return mul(ia2, sub(x, m2_ln(add(1, x))));
}
function media(t0, t1, a, ia2) {
  const m = mul(0.5, add(t0, t1)), d = mul(0.5, sub(t1, t0)), q = div(1, add(1, mul(a, m))), z = mul(mul(a, d), q), w = mul(z, z);
  if (w < 0.25) return mul(q, sub(m, mul(mul(mul(z, d), q), phi(w))));
  return div(sub(antider(t1, a, ia2), antider(t0, a, ia2)), sub(t1, t0));
}
function sat_media(u0, u1, a, b, ia2, ib2) {
  if (u0 >= 0) { if (u1 >= 0) return media(u0, u1, a, ia2); }
  else if (u1 < 0) return -media(-u0, -u1, b, ib2);
  const p1 = u1 >= 0;
  const c1 = p1 ? a : b, c0 = p1 ? b : a, i1 = p1 ? ia2 : ib2, i0 = p1 ? ib2 : ia2;
  const x1 = mul(c1, Math.abs(u1)), x0 = mul(c0, Math.abs(u0)), dl = sub(u1, u0);
  if (x1 <= 2 && x0 <= 2 && Math.abs(dl) > fr(1e-15)) {
    const D1 = add(2, x1), D0 = add(2, x0), P = mul(D1, D0), r = div(1, mul(P, dl)), dr = mul(dl, r);
    const s1 = mul(mul(x1, D0), dr), s0 = mul(mul(x0, D1), dr), w1 = mul(s1, s1), w0 = mul(s0, s0);
    const S1 = mul(mul(i1, s1), sub(x1, mul(mul(2, w1), phi(w1)))), S0 = mul(mul(i0, s0), sub(x0, mul(mul(2, w0), phi(w0))));
    return mul(mul(sub(S1, S0), P), r);
  }
  const s1 = p1 ? antider(u1, a, ia2) : antider(-u1, b, ib2);
  const s0 = p1 ? antider(-u0, b, ib2) : antider(u0, a, ia2);
  return div(sub(s1, s0), dl);
}

class Motor2 {
  constructor(P) {
    if (typeof P === 'string') { if (!PERFIS[P]) throw new Error('perfil desconhecido: ' + P); P = PERFIS[P]; }
    this.p = P;
    this.alvo = new Array(K_N).fill(0); this.k = new Array(K_N).fill(0);
    this.suav = mt_exp2(mul(div(mul(fr(-6.28318531), div(1, mul(fr(6.28318531), fr(0.020)))), div(FS, PASSO)), fr(1.44269504)));
    this.n_est = Math.min(P.n_est, MAX_EST); this.ts_pos = P.ts_pos;
    this.adaa_pi = (P.adaa & CONST.M2_ADAA_PI) !== 0; this.adaa_pot = (P.adaa & CONST.M2_ADAA_POWER) !== 0;
    this.e = [];
    for (let i = 0; i < this.n_est; i++) {
      const s = P.est[i];
      this.e.push({ gv: 0, bias: s.bias, t: sat(s.bias, s.a, s.b), a: s.a, b: s.b, ia2: div(1, mul(s.a, s.a)), ib2: div(1, mul(s.b, s.b)),
        hp_on: s.hp > 0, a_hp: coef(s.hp), lp_on: s.lp > 0, a_lp: sub(1, coef(s.lp)), hp: novoF1(), lp: novoF1(), u1: s.bias, adaa: ((P.adaa >> i) & 1) === 1 });
    }
    this.c_pi = P.c_pi; this.ic2 = div(1, mul(P.c_pi, P.c_pi)); this.pi_u1 = 0;
    this.beta = P.beta; this.gp = P.gp; this.sag = P.sag;
    this.a_hpp = coef(P.pres_fc);
    this.fb_on = P.fb_lp > 0; this.a_fb = sub(1, coef(P.fb_lp));
    this.a_hps = coef(P.hp_saida); this.a_lps = sub(1, coef(P.lp_saida));
    this.sag_at = sub(1, coef(div(1, mul(fr(6.28318531), fr(0.005)))));
    this.sag_rel = sub(1, coef(div(1, mul(fr(6.28318531), fr(0.150)))));
    this.ts = { g1: 0, h1: 0, g: 0, k: 0, hh: 0, cH: 0, cB: 0, cL: 0, s0: 0, s1: 0, s2: 0 };
    for (const n of ['hpp', 'hps', 'lps', 'cutf', 'le', 'fbf']) this[n] = novoF1();
    this.eq = novoSvf(); this.res = novoSvf();
    this.fb = 0; this.env = 0; this.x1 = 0; this.r1 = 1; this.pres = 0; this.a_cut = 0; this.cut_l2 = 0;
    this.cut = P.pres_tipo === CONST.M2_PRES_CUT;
    if (this.cut) this.cut_l2 = mul(m2_ln(div(P.cut_fc10, P.cut_fc0)), fr(1.44269504));
    this.eq_on = P.eq_db !== 0;
    if (this.eq_on) svf_pico(this.eq, P.eq_fc, div(1, P.eq_q), 0);
    this.spk_on = P.spk_fres > 0; this.a_le = 0; this.le_mix = 0;
    if (this.spk_on) {
      const zo = P.spk_zout_re, rs = P.spk_res_re, kap = div(rs, add(1, zo)), K = div(mul(zo, rs), add(add(1, zo), rs));
      const k = div(add(1, kap), P.spk_qms);
      svf_pico(this.res, P.spk_fres, k, mul(K, k));
      this.le_mix = zo; this.a_le = coef(mul(P.spk_fle, add(1, zo)));
    }
    this.knobsJa([5, 5, 5, 5, 5, 5]);
  }
  knobs(k) { for (let i = 0; i < K_N; i++) this.alvo[i] = k[i] < 0 ? 0 : k[i] > 10 ? 10 : fr(k[i]); }
  knobsJa(k) { this.knobs(k); for (let i = 0; i < K_N; i++) this.k[i] = this.alvo[i]; this.controle(); }
  controle() {
    const P = this.p, rc = P.ts_rc;
    for (let i = 0; i < K_N; i++) this.k[i] = add(this.alvo[i], mul(this.suav, sub(this.k[i], this.alvo[i])));
    let l = motor_taper(this.k[K_BASS], rc.taper_bass); if (l < P.ts_lmin) l = P.ts_lmin;
    const { b, a } = ts_analogico(rc, motor_taper(this.k[K_TREBLE], rc.taper_treble), motor_taper(this.k[K_MID], rc.taper_mid), l);
    ts_preparar(this.ts, b, a, FS);
    const gdb = add(P.gain_db0, mul(sub(P.gain_db10, P.gain_db0), this.k[K_GAIN], fr(0.1)));
    const gref = add(P.gain_db0, mul(0.5, sub(P.gain_db10, P.gain_db0)));
    const gg = M1.mt_exp2(mul(gdb, fr(0.166096405)));
    for (let i = 0; i < this.n_est; i++) this.e[i].gv = i === P.gain_pos ? mul(P.est[i].g, gg) : P.est[i].g;
    this.saida = mul(P.nivel, mt_exp2(mul(mul(fr(-P.gain_comp), sub(gdb, gref)), fr(0.166096405))));
    this.gm = mt_exp2(mul(add(P.master_db0, mul(sub(P.master_db10, P.master_db0), this.k[K_MASTER], fr(0.1))), fr(0.166096405)));
    if (this.cut) { this.pres = 0; this.a_cut = sub(1, coef(mul(P.cut_fc0, mt_exp2(mul(this.cut_l2, this.k[K_PRESENCE], fr(0.1)))))); }
    else { const dp = mul(sub(this.k[K_PRESENCE], 5), fr(0.2)); this.pres = dp >= 0 ? mul(P.pres_alto, dp) : mul(P.pres_baixo, dp); }
    if (this.eq_on) {
      const A = mt_exp2(mul(mul(mul(mul(0.5, P.eq_db), sub(this.k[K_MID], 5)), fr(0.2)), fr(0.166096405))), k = div(1, mul(P.eq_q, A));
      this.eq.k = k; this.eq.mix = mul(sub(mul(A, A), 1), k); this.eq.hh = div(1, add(add(1, mul(k, this.eq.g)), mul(this.eq.g, this.eq.g)));
    }
  }
  amostra(x) {
    let s = fr(x);
    for (let i = 0; i < this.n_est; i++) {
      const e = this.e[i];
      if (i === this.ts_pos) { s = ts_amostra(this.ts, s); if (this.eq_on) s = pico(this.eq, s); }
      const u = add(mul(e.gv, s), e.bias); let y;
      if (e.adaa) { y = sat_media(e.u1, u, e.a, e.b, e.ia2, e.ib2); e.u1 = u; } else y = sat(u, e.a, e.b);
      s = sub(y, e.t);
      if (e.hp_on) s = hp(e.hp, e.a_hp, s);
      if (e.lp_on) s = lp(e.lp, e.a_lp, s);
    }
    if (this.ts_pos >= this.n_est) { s = ts_amostra(this.ts, s); if (this.eq_on) s = pico(this.eq, s); }
    if (this.adaa_pi) { const u = s; s = sat_media(this.pi_u1, u, this.c_pi, this.c_pi, this.ic2, this.ic2); this.pi_u1 = u; }
    else s = div(s, add(1, mul(this.c_pi, Math.abs(s))));
    s = mul(s, this.gm);
    if (this.cut) s = lp(this.cutf, this.a_cut, s);
    const u = sub(s, mul(this.beta, this.fb));
    const x1 = mul(div(this.gp, add(1, mul(this.sag, this.env))), u); let v;
    if (this.adaa_pot) { const r = fr(Math.sqrt(add(1, mul(x1, x1)))); v = div(add(x1, this.x1), add(r, this.r1)); this.x1 = x1; this.r1 = r; }
    else v = div(x1, fr(Math.sqrt(add(1, mul(x1, x1)))));
    let vs = v;
    if (this.spk_on) { vs = pico(this.res, vs); vs = add(vs, mul(this.le_mix, hp(this.le, this.a_le, vs))); }
    const alto = hp(this.hpp, this.a_hpp, vs);
    this.fb = sub(vs, mul(this.pres, alto));
    if (this.fb_on) this.fb = lp(this.fbf, this.a_fb, this.fb);
    const av = Math.abs(v);
    this.env = add(this.env, mul(av > this.env ? this.sag_at : this.sag_rel, sub(av, this.env)));
    let z = mul(lp(this.lps, this.a_lps, hp(this.hps, this.a_hps, vs)), this.saida);
    let az = Math.abs(z);
    if (az > fr(0.9)) { const d = sub(az, fr(0.9)); az = add(fr(0.9), div(d, add(1, mul(10, d)))); z = z < 0 ? -az : az; }
    return z;
  }
  // bloco no lugar (Float32Array), passo de controle a cada 16 amostras desde o início do bloco (= laço quente do pedal)
  processar(buf, n = buf.length, ini = 0) {
    let i = 0;
    while (i < n) { const q = Math.min(PASSO, n - i); this.controle(); for (let j = ini + i; j < ini + i + q; j++) buf[j] = this.amostra(buf[j]); i += q; }
  }
}
// passa-alta de fábrica (FUN_00832b80, nó 0x17) e limite da conversão para inteiro, como no pc/lab.c
function passaAlta() {
  const s = { x1: 0, x2: 0, y1: 0, y2: 0 };
  return (x) => {
    const y = sub(add(add(sub(mul(fr(0.9980581), x), mul(fr(1.996116), s.x1)), mul(fr(0.9980581), s.x2)), mul(fr(1.996112), s.y1)), mul(fr(0.9961202), s.y2));
    s.x2 = s.x1; s.x1 = x; s.y2 = s.y1; s.y1 = y; return y;
  };
}
const limitar = (y) => (y > fr(0.99999994) ? fr(0.99999994) : y < -1 ? -1 : y);
// render igual ao "lab v2:<perfil> render": passa-alta + motor + limite, blocos de 128
function render(perfil, x, k) {
  const m = new Motor2(perfil); m.knobsJa(k); const pa = passaAlta(); const y = Float32Array.from(x);
  for (let b = 0; b < y.length; b += 128) {
    const n = Math.min(128, y.length - b); let i = 0;
    while (i < n) { const q = Math.min(PASSO, n - i); m.controle(); for (let j = b + i; j < b + i + q; j++) y[j] = limitar(m.amostra(pa(y[j]))); i += q; }
  }
  return y;
}

module.exports = { Motor2, PERFIS, render, m2_ln, sat_media, K_GAIN, K_BASS, K_MID, K_TREBLE, K_PRESENCE, K_MASTER };
