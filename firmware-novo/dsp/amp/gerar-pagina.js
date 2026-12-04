// Monta saidas/pagina.html (relatório do protótipo: áudios, curvas dos knobs, saturação, aliasing) a partir de saidas/medicoes.json.
// Os WAVs ficam ao lado (publicados como arquivos da página). Uso: node gerar-pagina.js
'use strict';
const fs = require('fs'), path = require('path');
const SAI = path.join(__dirname, 'demos-audio');
const D = JSON.parse(fs.readFileSync(path.join(SAI, 'medicoes.json'), 'utf8'));
const dados = JSON.stringify({ freqs: D.freqs, eq: D.eq, entradaDb: D.entradaDb, sat: D.sat, alias: D.alias.map((a) => ({ f0: a.f0, db: a.db, h: a.maior_harmonico, r: a.maior_rebatida, fr: a.f_rebatida })) });
const esc = (s) => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
const audios = D.audios.map((a) => `
      <li class="faixa">
        <div class="faixa-txt"><span class="faixa-nome">${esc(a.titulo)}</span><span class="faixa-num">RMS ${a.rms_db} dBFS · pico ${a.pico}</span></div>
        <audio controls preload="none" src="audio/${a.arquivo}" id="au-${a.arquivo.slice(0, 2)}"></audio>
      </li>`).join('');

const html = `<title>Twin no Cube Baby</title>
<meta name="claude:viewport-fit-sides" content="cover">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@500;600;700&family=Source+Sans+3:wght@400;600&family=JetBrains+Mono:wght@400;500&display=swap">
<style>
/* Layout: uma coluna de leitura, gráficos em grade que vira coluna única no celular; visual de painel de amp (tolex escuro, placa clara, luz piloto) */
:root {
  --bg: #f3f2ee; --placa: #ffffff; --tinta: #1d1f22; --suave: #5b6068; --linha: #d9d8d2;
  --acento: #c8351f; --c0: #2f6fb3; --c5: #1d1f22; --c10: #c8351f; --ok: #2c7a3f; --aviso: #a86b00;
  --fonte-titulo: "Barlow Condensed", "Arial Narrow", sans-serif; --fonte-texto: "Source Sans 3", "Segoe UI", sans-serif; --fonte-num: "JetBrains Mono", Consolas, monospace;
}
@media (prefers-color-scheme: dark) { :root:not([data-theme="light"]) {
  --bg: #16171a; --placa: #1f2125; --tinta: #e9e8e3; --suave: #a3a7ae; --linha: #34373d;
  --acento: #ff6a4d; --c0: #6aa8ea; --c5: #e9e8e3; --c10: #ff6a4d; --ok: #6cc985; --aviso: #e2a73a; color-scheme: dark } }
:root[data-theme="dark"] {
  --bg: #16171a; --placa: #1f2125; --tinta: #e9e8e3; --suave: #a3a7ae; --linha: #34373d;
  --acento: #ff6a4d; --c0: #6aa8ea; --c5: #e9e8e3; --c10: #ff6a4d; --ok: #6cc985; --aviso: #e2a73a; color-scheme: dark }
body { background: var(--bg); color: var(--tinta); font-family: var(--fonte-texto); font-size: 16px; line-height: 1.5;
  padding-left: max(16px, env(safe-area-inset-left, 0px)); padding-right: max(16px, env(safe-area-inset-right, 0px)); padding-block: 24px 48px; }
.pagina { max-width: 1040px; margin: 0 auto; display: flex; flex-direction: column; gap: 40px; }
h1, h2 { font-family: var(--fonte-titulo); font-weight: 700; letter-spacing: 0.02em; text-wrap: balance; margin: 0; }
h1 { font-size: clamp(2.2rem, 6vw, 3.4rem); line-height: 1.02; text-transform: uppercase; }
h2 { font-size: 1.6rem; text-transform: uppercase; border-bottom: 2px solid var(--tinta); padding-bottom: 4px; }
p { margin: 0; max-width: 68ch; }
.topo { display: flex; flex-direction: column; gap: 12px; }
.luz { display: inline-block; width: 12px; height: 12px; border-radius: 50%; background: var(--acento); box-shadow: 0 0 10px var(--acento); margin-right: 10px; vertical-align: middle; }
.sub { color: var(--suave); font-size: 1.05rem; }
.chips { display: flex; flex-wrap: wrap; gap: 8px; }
.chip { font-family: var(--fonte-num); font-size: 0.8rem; padding: 4px 10px; border-radius: 999px; border: 1px solid var(--linha); background: var(--placa); }
.chip.ok { border-color: var(--ok); color: var(--ok); } .chip.aviso { border-color: var(--aviso); color: var(--aviso); }
section { display: flex; flex-direction: column; gap: 16px; }
.faixas { list-style: none; margin: 0; padding: 0; display: flex; flex-direction: column; gap: 10px; }
.faixa { display: grid; grid-template-columns: minmax(0, 1fr) minmax(0, 320px); gap: 12px; align-items: center; background: var(--placa); border: 1px solid var(--linha); border-radius: 6px; padding: 10px 14px; }
.faixa-txt { display: flex; flex-direction: column; min-width: 0; }
.faixa-nome { font-weight: 600; } .faixa-num { font-family: var(--fonte-num); font-size: 0.78rem; color: var(--suave); }
audio { width: 100%; max-width: 100%; }
.grade { display: grid; grid-template-columns: repeat(auto-fill, minmax(300px, 1fr)); gap: 16px; }
.grafico { background: var(--placa); border: 1px solid var(--linha); border-radius: 6px; padding: 12px; display: flex; flex-direction: column; gap: 6px; min-width: 0; }
.grafico h3 { font-family: var(--fonte-titulo); font-size: 1.15rem; margin: 0; text-transform: uppercase; letter-spacing: 0.04em; }
.grafico svg { width: 100%; height: auto; display: block; }
.legenda { display: flex; flex-wrap: wrap; gap: 12px; font-family: var(--fonte-num); font-size: 0.75rem; color: var(--suave); }
.legenda i { display: inline-block; width: 14px; height: 3px; vertical-align: middle; margin-right: 5px; }
.nota { font-size: 0.92rem; color: var(--suave); }
ul.lista { margin: 0; padding-left: 1.2em; display: flex; flex-direction: column; gap: 6px; max-width: 72ch; }
.num { font-family: var(--fonte-num); font-variant-numeric: tabular-nums; }
@media (max-width: 620px) { .faixa { grid-template-columns: minmax(0, 1fr); } }
</style>
<div class="pagina">
  <header class="topo">
    <h1><span class="luz" aria-hidden="true"></span>Twin no Cube Baby</h1>
    <p class="sub">Protótipo do motor de amp novo, perfil Fender Twin Reverb (AB763), para a posição 1 do seletor. Tudo medido no PC; nada foi gravado no pedal.</p>
    <div class="chips">
      <span class="chip aviso">Testes em C: 20/20 antes do ajuste de nível; refazer (Windows bloqueou)</span>
      <span class="chip ok">Cópia em JS = C: 8/8 medidas</span>
      <span class="chip ok">Tone stack = circuito: 0,00002 dB</span>
      <span class="chip aviso">Ainda não ouvido no pedal</span>
      <span class="chip aviso">Guitarra sintética (sem DI real)</span>
    </div>
  </header>

  <section>
    <h2>Ouvir</h2>
    <p>Mesmo sinal em todos: notas dedilhadas sintéticas (Karplus-Strong), passa-alta de entrada de fábrica, o IR que está no slot 1 do seu pedal (backup da flash de 29/11) e o mesmo volume de saída. A primeira comparação é o amp de fábrica da posição 1 contra o Twin com tudo em 5. O nível do Twin com tudo em 5 foi igualado ao da fábrica. Gain e Master sobem o volume de propósito; nenhum áudio corta (maior pico 0,69 em "quebrando").</p>
    <ul class="faixas">${audios}
    </ul>
  </section>

  <section>
    <h2>Knobs em 0, 5 e 10</h2>
    <p>Resposta da cadeia inteira em regime linear (curvas de saturação desligadas, sinal baixo), mudando um knob por vez com os outros em 5. Bass, Mid e Treble vêm do tone stack de 3ª ordem (Yeh &amp; Smith) com os componentes do Twin; em 5 a resposta não é plana, é a assinatura do amp.</p>
    <div class="legenda"><span><i style="background:var(--c0)"></i>0</span><span><i style="background:var(--c5)"></i>5</span><span><i style="background:var(--c10)"></i>10</span></div>
    <div class="grade" id="eq"></div>
  </section>

  <section>
    <h2>Gain e Master: saturação</h2>
    <p>Seno de 220 Hz, do nível baixo ao máximo. O Gain controla quanto o pré satura; o Master empurra o power amp. Distorção harmônica total (THD) em escala logarítmica.</p>
    <div class="legenda" id="leg-sat"></div>
    <div class="grade" id="sat"></div>
  </section>

  <section>
    <h2>Aliasing</h2>
    <p>Seno alto com Gain 10. Os harmônicos são esperados; componentes fora das posições harmônicas são rebatimento (aliasing). A sobreamostragem 2x com filtro de 55 coeficientes mantém o rebatimento baixo.</p>
    <div class="grade" id="alias"></div>
  </section>

  <section>
    <h2>Verificado e a conferir</h2>
    <ul class="lista">
      <li>O tone stack usa a fórmula de Yeh &amp; Smith (idêntica ao código do próprio autor) e bate com a solução direta do circuito em 343 ajustes. A ligação do pot de médios do Twin real e o capacitor de médios (0,047 ou 0,022 µF) ainda precisam ser conferidos num esquema.</li>
      <li>Estável em 729 combinações de knobs em 3 níveis, sem clipping digital, sem auto-oscilação; giro rápido dos knobs sem estalo; latência de 0,56 ms; estado do motor com 504 B (cabe na RAM livre comprovada).</li>
      <li>Ainda não medido: o consumo de CPU no processador do pedal (estimativa estática vem no port) e o som real no pedal, que exige a prova de recuperação antes de qualquer gravação.</li>
      <li>Master e Presence são extensões: o Twin não tem esses controles. Em 5, ficam neutros (volume de referência e realimentação original).</li>
    </ul>
  </section>
</div>
<script>
const D = ${dados};
const css = (v) => getComputedStyle(document.documentElement).getPropertyValue(v).trim();
function grafico(alvo, titulo, series, cfg) {
  const W = 420, H = 230, L = 44, R = 10, T = 10, B = 30;
  const x = (v) => L + (cfg.logx ? (Math.log10(v) - Math.log10(cfg.x0)) / (Math.log10(cfg.x1) - Math.log10(cfg.x0)) : (v - cfg.x0) / (cfg.x1 - cfg.x0)) * (W - L - R);
  const ylog = !!cfg.logy;
  const y = (v) => { const t = ylog ? (Math.log10(Math.max(v, cfg.y0)) - Math.log10(cfg.y0)) / (Math.log10(cfg.y1) - Math.log10(cfg.y0)) : (v - cfg.y0) / (cfg.y1 - cfg.y0); return T + (1 - Math.max(0, Math.min(1, t))) * (H - T - B); };
  let s = '<svg viewBox="0 0 ' + W + ' ' + H + '" role="img" aria-label="' + titulo + '">';
  for (const v of cfg.ty) s += '<line x1="' + L + '" x2="' + (W - R) + '" y1="' + y(v) + '" y2="' + y(v) + '" stroke="var(--linha)" stroke-width="1"/><text x="' + (L - 6) + '" y="' + (y(v) + 4) + '" text-anchor="end" font-size="10" fill="var(--suave)" font-family="JetBrains Mono, monospace">' + v + '</text>';
  for (const v of cfg.tx) s += '<line y1="' + T + '" y2="' + (H - B) + '" x1="' + x(v) + '" x2="' + x(v) + '" stroke="var(--linha)" stroke-width="1"/><text y="' + (H - B + 14) + '" x="' + x(v) + '" text-anchor="middle" font-size="10" fill="var(--suave)" font-family="JetBrains Mono, monospace">' + (cfg.fx ? cfg.fx(v) : v) + '</text>';
  s += '<text x="' + (W - R) + '" y="' + (H - 2) + '" text-anchor="end" font-size="10" fill="var(--suave)" font-family="JetBrains Mono, monospace">' + cfg.ux + '</text>';
  s += '<text x="4" y="' + (T + 8) + '" font-size="10" fill="var(--suave)" font-family="JetBrains Mono, monospace">' + cfg.uy + '</text>';
  for (const se of series) { const pts = se.xs.map((v, i) => x(v).toFixed(1) + ',' + y(se.ys[i]).toFixed(1)).join(' '); s += '<polyline points="' + pts + '" fill="none" stroke="' + se.cor + '" stroke-width="' + (se.larg || 1.8) + '" stroke-linejoin="round"/>'; }
  s += '</svg>';
  const d = document.createElement('div'); d.className = 'grafico'; d.innerHTML = '<h3>' + titulo + '</h3>' + s + (cfg.nota ? '<div class="nota">' + cfg.nota + '</div>' : ''); alvo.appendChild(d);
}
const kHz = (v) => v >= 1000 ? (v / 1000) + 'k' : v;
// EQ
const nomes = ['Gain', 'Bass', 'Mid', 'Treble', 'Presence', 'Master'];
for (const n of nomes) {
  const cs = D.eq.filter((c) => c.knob === n); const ref = cs.find((c) => c.valor === 5); const r1k = ref.db[D.freqs.findIndex((f) => f >= 1000)];
  const series = cs.map((c) => ({ xs: D.freqs, ys: c.db.map((v) => v - r1k), cor: 'var(--c' + c.valor + ')' }));
  const todos = series.flatMap((s) => s.ys); const lo = Math.floor(Math.min(...todos) / 10) * 10, hi = Math.ceil(Math.max(...todos) / 10) * 10;
  const ty = []; for (let v = lo; v <= hi; v += (hi - lo > 40 ? 20 : 10)) ty.push(v);
  grafico(document.getElementById('eq'), n, series, { logx: true, x0: 20, x1: 20000, y0: lo, y1: hi, tx: [20, 100, 1000, 10000, 20000], ty, fx: kHz, ux: 'Hz', uy: 'dB (0 = 1 kHz em 5)' });
}
// saturação
const cores = ['var(--c0)', '#7b8794', 'var(--c5)', '#d98b2b', 'var(--c10)'];
document.getElementById('leg-sat').innerHTML = [0, 2.5, 5, 7.5, 10].map((v, i) => '<span><i style="background:' + cores[i] + '"></i>knob ' + String(v).replace('.', ',') + '</span>').join('');
for (const n of ['Gain', 'Master']) {
  const ss = D.sat.filter((s) => s.knob === n);
  grafico(document.getElementById('sat'), n + ': distorção', ss.map((s, i) => ({ xs: D.entradaDb, ys: s.thd, cor: cores[i] })), { x0: -40, x1: 0, y0: 0.01, y1: 100, logy: true, tx: [-40, -30, -20, -10, 0], ty: [0.01, 0.1, 1, 10, 100], ux: 'entrada dBFS', uy: 'THD %' });
  grafico(document.getElementById('sat'), n + ': nível de saída', ss.map((s, i) => ({ xs: D.entradaDb, ys: s.saida, cor: cores[i] })), { x0: -40, x1: 0, y0: -60, y1: 0, tx: [-40, -30, -20, -10, 0], ty: [-60, -40, -20, 0], ux: 'entrada dBFS', uy: 'saída dB', nota: 'Linha reta = limpo; curva que achata = compressão.' });
}
// aliasing
for (const a of D.alias) {
  const xs = a.db.map((_, b) => Math.max(b * 50, 20));
  grafico(document.getElementById('alias'), 'Seno de ' + kHz(a.f0) + 'Hz', [{ xs, ys: a.db, cor: 'var(--acento)', larg: 1.2 }], { x0: 0, x1: 24000, y0: -120, y1: 0, tx: [0, 5000, 10000, 15000, 20000], ty: [-120, -90, -60, -30, 0], fx: kHz, ux: 'Hz', uy: 'dB', nota: 'Maior harmônico ' + a.h.toFixed(1) + ' dB; maior rebatida ' + a.r.toFixed(1) + ' dB em ' + a.fr + ' Hz.' });
}
</script>
`;
fs.writeFileSync(path.join(SAI, 'pagina.html'), html);
console.log('pagina.html', html.length, 'B');
