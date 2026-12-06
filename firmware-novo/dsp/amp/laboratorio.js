// Laboratório offline do timbre: compila pc/lab.c com o gcc do host (pasta temporária), mede os motores (fizz/aliasing,
// THD x nível, EQ, estabilidade, tempo) e os 9 amps de fábrica (pelo studio/simulador.js, mesma métrica de aliasing),
// e grava demos-audio/laboratorio/medicoes.json. Com --audio, gera WAVs com o DI de Gabriel (dsp/amp/di/*.wav, 48 kHz)
// ou, sem DI, com o sinal sintético do simulador; IR do slot 1 lido do backup de referência (2 leituras iguais).
// Só lê o .up A e o backup; nada vai ao pedal. Uso: node laboratorio.js [--audio] [--motores leve,ref2x,v2:twin,...]
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), { spawnSync } = require('child_process');
const S = require('../../../studio/simulador.js');
const CAM = require('../../../ferramentas/caminhos.js'), RAIZ = CAM.RAIZ;

const AQUI = __dirname, SAI = path.join(AQUI, 'demos-audio', 'laboratorio');
const FS = 48000, NF = 16384;
const arg = (n) => { const i = process.argv.indexOf(n); return i > 0 ? process.argv[i + 1] : null; };
const MOTORES = (arg('--motores') || 'leve,ref2x,v2:twin').split(',');
const t0 = Date.now(); const log = (s) => console.log(`[${((Date.now() - t0) / 1000).toFixed(0)} s] ${s}`);

// fontes C do laboratório: lab.c + o que cada motor usa (as mesmas fontes que vão ao pedal)
const FONTES = ['pc/lab.c', 'motor.c', 'perfil_twin.c', 'frio_101.c', 'motor2_frio.c', 'perfis2.c'];

function compilar(tmp) {
  const exe = path.join(tmp, 'lab' + (process.platform === 'win32' ? '.exe' : ''));
  const r = spawnSync('gcc', ['-O2', '-std=gnu11', '-ffp-contract=off', '-Wall', '-Wextra', '-Wno-int-to-pointer-cast', '-I' + AQUI,
    ...FONTES.map((f) => path.join(AQUI, f)), '-o', exe, '-lm'], { encoding: 'utf8' });
  if (r.status !== 0) throw new Error('gcc do host falhou: ' + (r.error ? r.error.message : r.stderr));
  return exe;
}
function lab(exe, args) {
  const r = spawnSync(exe, args, { encoding: 'utf8', maxBuffer: 64 << 20 });
  if (r.status !== 0) throw new Error('lab ' + args.join(' ') + ' falhou: ' + (r.stderr || r.error));
  return r.stdout.trim() ? JSON.parse(r.stdout) : null;
}
const binImpar = (f) => Math.round(f * NF / FS) | 1;
const seno = (k, amp, aq) => { const n = aq + NF, x = new Float32Array(n); for (let i = 0; i < n; i++) x[i] = amp * Math.sin(2 * Math.PI * k * (i % NF) / NF); return x; };
const escreverF32 = (arq, x) => fs.writeFileSync(arq, Buffer.from(Float32Array.from(x).buffer));

// amps de fábrica: setor n do .up A (0x60000 + n*0x1000, +0x100 do cabeçalho), tone 7, sem IR
function fabricaAlias(exe, tmp, UP) {
  const out = [];
  for (let n = 0; n < 9; n++) {
    const amp = Array.from(UP.slice(0x100 + 0x60000 + n * 0x1000, 0x100 + 0x61000 + n * 0x1000));
    for (const ganho of [4, 7]) for (const f0 of [1000, 3520, 7000]) {
      const k = binImpar(f0), aq = 24000, x = seno(k, 0.3, aq);
      const y = S.criar(amp, ganho, S.toneDoUp(UP, 7), null, 1).processar(x);
      const arq = path.join(tmp, 'fab.f32'); escreverF32(arq, y);
      out.push({ amp: n, ganho, f0: +(k * FS / NF).toFixed(1), ...lab(exe, ['espectro', arq, String(k)]) });
    }
  }
  return out;
}

// --- áudio (opcional) ---
function lerWav(arq) {
  const b = fs.readFileSync(arq), str = (o, n) => b.toString('latin1', o, o + n);
  if (str(0, 4) !== 'RIFF' || str(8, 4) !== 'WAVE') throw new Error(arq + ': não é WAV');
  let o = 12, fmt = null, data = null;
  while (o + 8 <= b.length) { const id = str(o, 4), n = b.readUInt32LE(o + 4); if (id === 'fmt ') fmt = o + 8; if (id === 'data') data = { o: o + 8, n: Math.min(n, b.length - o - 8) }; o += 8 + n + (n & 1); }
  let code = b.readUInt16LE(fmt); const ch = b.readUInt16LE(fmt + 2), rate = b.readUInt32LE(fmt + 4), bits = b.readUInt16LE(fmt + 14);
  if (code === 0xfffe) code = b.readUInt16LE(fmt + 24);
  if (rate !== FS) throw new Error(arq + ': ' + rate + ' Hz (o laboratório só aceita 48 kHz; converta antes)');
  const by = bits / 8, n = Math.floor(data.n / (by * ch)), x = new Float32Array(n);
  for (let i = 0; i < n; i++) { let s = 0; for (let c = 0; c < ch; c++) { const q = data.o + (i * ch + c) * by;
    s += code === 3 ? b.readFloatLE(q) : bits === 16 ? b.readInt16LE(q) / 32768 : bits === 24 ? b.readIntLE(q, 3) / 8388608 : b.readInt32LE(q) / 2147483648; } x[i] = s / ch; }
  return x;
}
function wav16(arq, y) {
  const n = y.length, b = Buffer.alloc(44 + n * 2); b.write('RIFF', 0); b.writeUInt32LE(36 + n * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22);
  b.writeUInt32LE(FS, 24); b.writeUInt32LE(FS * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(n * 2, 40);
  for (let i = 0; i < n; i++) b.writeInt16LE(Math.round(Math.max(-1, Math.min(1, y[i])) * 32767), 44 + i * 2);
  fs.writeFileSync(arq, b);
  let r = 0, p = 0; for (const v of y) { r += v * v; p = Math.max(p, Math.abs(v)); } return { rms_db: +(10 * Math.log10(r / n + 1e-20)).toFixed(1), pico: +p.toFixed(3) };
}
function irDoBackup() {
  const BKP = path.join(RAIZ, 'backup', 'rom-modo-c-studio-20261129-183939');
  const F1 = fs.readFileSync(path.join(BKP, 'flash_0x00000-0x80000_leitura1.bin')), F2 = fs.readFileSync(path.join(BKP, 'flash_0x00000-0x80000_leitura2.bin'));
  if (!F1.subarray(0x69000, 0x69808).equals(F2.subarray(0x69000, 0x69808))) throw new Error('as 2 leituras do IR 1 diferem');
  const g = F1.readFloatLE(0x69004), h = new Float64Array(512); for (let i = 0; i < 512; i++) h[i] = F1.readFloatLE(0x69008 + i * 4);
  return (y, vol) => { const o = new Float32Array(y.length); for (let n = 0; n < y.length; n++) { let a = 0; for (let k = 0; k < 512 && k <= n; k++) a += h[k] * y[n - k]; o[n] = Math.max(-0.9999, Math.min(0.9999, (1 - g) * a * vol)); } return o; };
}
// nível de entrada: o DI é escalado para pico 0,3 (o mesmo do sinal sintético); o nível real do conversor do pedal é desconhecido (SUPOSIÇÃO)
function entradas() {
  const dir = path.join(AQUI, 'di');
  const arqs = fs.existsSync(dir) ? fs.readdirSync(dir).filter((f) => /\.wav$/i.test(f)).sort() : [];
  if (!arqs.length) return [{ nome: 'sintetico', x: S.sinalTeste(FS, 8) }];
  return arqs.map((f) => { const x = lerWav(path.join(dir, f)); let p = 0; for (const v of x) p = Math.max(p, Math.abs(v)); const g = p ? 0.3 / p : 1; return { nome: f.replace(/\.wav$/i, ''), x: x.map((v) => v * g) }; });
}
const AJUSTES = [['tudo5', [5, 5, 5, 5, 5, 5]], ['gain8-master7', [8, 5, 5, 5, 5, 7]], ['gain10', [10, 5, 5, 5, 5, 5]]];
function audios(exe, tmp) {
  const comIR = irDoBackup(), lista = [];
  for (const e of entradas()) {
    escreverF32(path.join(tmp, 'ent.f32'), e.x);
    lista.push({ entrada: e.nome, motor: 'entrada', arquivo: e.nome + '-00-entrada.wav', ...wav16(path.join(SAI, e.nome + '-00-entrada.wav'), e.x) });
    for (const mo of MOTORES) for (const [nome, k] of AJUSTES) {
      const s = path.join(tmp, 'sai.f32'); lab(exe, [mo, 'render', path.join(tmp, 'ent.f32'), s, ...k.map(String)]);
      const y = new Float32Array(fs.readFileSync(s).buffer.slice(0)), arq = `${e.nome}-${mo.replace(/[^\w.-]+/g, '_')}-${nome}.wav`;   // sem ':' nem ',' (Windows)
      lista.push({ entrada: e.nome, motor: mo, knobs: k, arquivo: arq, ...wav16(path.join(SAI, arq), comIR(y, 0.2)) });
      log('áudio ' + arq);
    }
  }
  return lista;
}

function main() {
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cube-lab-'));
  fs.mkdirSync(SAI, { recursive: true });
  const exe = compilar(tmp); log('lab compilado (gcc do host)');
  const res = { gerado: new Date().toISOString(), fontes: FONTES, motores: {} };
  for (const mo of MOTORES) {
    res.motores[mo] = {};
    for (const c of ['alias', 'sat', 'eq', 'estab', 'tempo']) { res.motores[mo][c] = lab(exe, [mo, c]); }
    log('motor ' + mo + ' medido');
  }
  const UP = fs.readFileSync(CAM.UP_A);
  res.fabrica_alias = fabricaAlias(exe, tmp, UP); log('9 amps de fábrica medidos');
  if (process.argv.includes('--audio')) res.audios = audios(exe, tmp);
  fs.writeFileSync(path.join(SAI, 'medicoes.json'), JSON.stringify(res, null, 1));
  fs.rmSync(tmp, { recursive: true, force: true });
  // resumo
  console.log('\nFizz (aliasing / harmônicos, ponderado A) com seno de 0,3: quanto mais negativo, melhor');
  for (const mo of MOTORES) {
    const it = res.motores[mo].alias.itens, e = res.motores[mo].estab;
    console.log(`  ${mo.padEnd(8)} ` + [5, 8, 10].map((g) => `Gain ${g}: ` + it.filter((i) => i.gain === g).map((i) => `${Math.round(i.f0)}=${i.asr_a_db.toFixed(0)}`).join(' ')).join(' | '));
    console.log(`  ${''.padEnd(8)} estabilidade: ${e.casos - e.falhas}/${e.casos} OK (pior cauda ${e.pior_cauda_db} dB); ${res.motores[mo].tempo.ns_por_amostra} ns/amostra no PC`);
  }
  for (const g of [4, 7]) console.log(`  fábrica ganho ${g}: ` + [...Array(9).keys()].map((n) => 'amp' + n + ' ' + res.fabrica_alias.filter((i) => i.amp === n && i.ganho === g).map((i) => i.asr_a_db.toFixed(0)).join('/')).join(', '));
  log('medicoes.json em ' + path.relative(RAIZ, SAI));
}
main();
