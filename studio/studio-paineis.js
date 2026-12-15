function drawChain() {
  const p = cur(), cb2 = curCb2(), c = $('#chain'), f = document.activeElement?.dataset?.k;
  if (!c) return;
  const ord = usaCb2Ui() ? P.cb2SanitizeOrder(cb2.ordem) : [0, 1, 2, 3, 4];
  c.replaceChildren(el('div', { class: 'jack' }, 'IN'), el('div', { class: 'cable' }));
  ord.forEach((blkIdx, pos) => {
    const b = blockById(CB2_ID[blkIdx]), on = b.on(p, cb2), sub = b.sub(p, cb2);
    const card = el('div', {
      class: `block g-${b.id === 'amp' || b.id === 'cab' ? b.id : 'pedal'}${state.block === b.id ? ' sel' : ''}${on ? '' : ' off'}`,
      style: `--c:${b.c}`, draggable: usaCb2Ui() ? 'true' : false,
      ondragstart: (ev) => { dragSrcPos = pos; ev.dataTransfer?.setData('text/plain', String(pos)); },
      ondragover: (ev) => { if (usaCb2Ui()) { ev.preventDefault(); card.classList.add('drag-over'); } },
      ondragleave: () => card.classList.remove('drag-over'),
      ondrop: (ev) => { ev.preventDefault(); card.classList.remove('drag-over'); if (dragSrcPos >= 0 && dragSrcPos !== pos) reordenarBloco(dragSrcPos, pos); dragSrcPos = -1; }
    },
      el('button', { class: 'pick', 'data-k': 'b' + b.id, 'aria-current': String(state.block === b.id), 'aria-label': `${b.name}, ${sub}`,
        onclick: () => { openBlock(b.id); render(); },
        ondblclick: () => { toggle(b.id); },
        /* 8/12: sem as setas ◀ ▶ embaixo do bloco (pedido de Gabriel); no teclado, Alt+← / Alt+→ move o bloco */
        onkeydown: (ev) => { if (!usaCb2Ui() || !ev.altKey || (ev.key !== 'ArrowLeft' && ev.key !== 'ArrowRight')) return; ev.preventDefault(); const d = ev.key === 'ArrowLeft' ? -1 : 1; if (pos + d < 0 || pos + d > 4) return; moverBloco(pos, d); $(`[data-k="b${b.id}"]`)?.focus({ preventScroll: true }); } },
        art(b.id, p, cb2), el('strong', {}, b.name), el('span', {}, sub)));
    c.append(card, el('div', { class: 'cable' }));
  });
  c.append(el('div', { class: 'jack' }, 'OUT'));
  const swWarn = $('#stereoWarn');
  if (swWarn) {
    const av = usaCb2Ui() ? P.cb2HasStereoBeforeMono(cb2) : { aviso: false };
    swWarn.hidden = !av.aviso;
    if (av.aviso) swWarn.textContent = `Aviso: ${av.blocos.join(' e ')} em Estéreo antes do ${av.destinoMono} será somado para mono (L+R)/2 ao entrar no ${av.destinoMono}.`;
  }
  const sw = $('#editor .power-box'); if (sw) paintPower(sw); if (f) c.querySelector(`[data-k="${f}"]`)?.focus({ preventScroll: true });
  atualizarDspMeter();
  const feet = $('#feet'); feet.hidden = !isPedal(); feet.replaceChildren('Footswitches no LIVE');
  for (const [k, l] of [['irSection', 'A: IR / Reverb'], ['delaySection', 'B: Delay / Mod'], ['toneSection', 'C: Tone / Amp']])
    feet.append(el('button', { class: 'foot', 'aria-pressed': String(p[k] === 1), onclick: () => { setP(k, p[k] ? 0 : 1); render(); } }, el('i'), l));
}

/* ---------- painéis (layout do design) ---------- */
/* Lista suspensa própria. grupos = [[nome|null, [[valor, texto, número?, textoNaLista?]]]]; com nome, cada grupo abre um submenu. */
let editorPendente = false;
const listasAbertas = new Set();
document.addEventListener('pointerdown', (ev) => { for (const l of [...listasAbertas]) if (!l.box.contains(ev.target) || !l.box.isConnected) l.fechar(); });
const ICONE = { campo: '<svg class="seta-campo" aria-hidden="true" width="12" height="8" viewBox="0 0 12 8" fill="none" stroke="currentColor" stroke-width="2"><path d="M1 1l5 5 5-5"/></svg>',
  lado: '<svg class="seta" aria-hidden="true" width="8" height="12" viewBox="0 0 8 12" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M1.5 1.5L6.5 6l-5 4.5"/></svg>',
  ok: '<svg class="ok" aria-hidden="true" width="14" height="11" viewBox="0 0 14 11" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M1.5 5.5L5 9l7.5-7.5"/></svg>' };
function dropdown(label, groups, value, pick, { key = 'dd', redesenhar = true } = {}) {
  const todos = groups.flatMap(([, itens]) => itens), igualA = (v) => String(v) === String(value);
  const atual = todos.find(([v]) => igualA(v)) || todos[0];
  const gat = el('button', { type: 'button', class: 'gat', 'data-k': key, 'aria-haspopup': 'true', 'aria-expanded': 'false', 'aria-label': label + ': ' + atual[1] }, el('span', {}, atual[1]));
  gat.insertAdjacentHTML('beforeend', ICONE.campo);
  const painel = el('div', { class: 'pop', role: 'group', 'aria-label': label, hidden: '' });
  const box = el('div', { class: 'dd sel' }, el('span', {}, label), gat, painel);
  let tFechar = 0, tGrupo = 0;
  const abrirGrupo = (g) => { clearTimeout(tGrupo); for (const x of painel.querySelectorAll('.grp')) { x.querySelector('.sub').hidden = x !== g; x.querySelector('[data-nivel=grupo]').setAttribute('aria-expanded', String(x === g)); } };
  const lista = { box, fechar() { clearTimeout(tFechar); clearTimeout(tGrupo); listasAbertas.delete(lista); if (painel.hidden) return; painel.hidden = true; abrirGrupo(null); box.classList.remove('aberto'); gat.setAttribute('aria-expanded', 'false');
    if (editorPendente) { editorPendente = false; setTimeout(drawEditor); } } };
  const abrir = () => { painel.hidden = false; box.classList.add('aberto'); gat.setAttribute('aria-expanded', 'true'); listasAbertas.add(lista); };
  const item = ([v, texto, numero, curto]) => { const b = el('button', { type: 'button', class: 'mi', 'data-nivel': 'item', 'aria-pressed': String(igualA(v)), onclick: () => { const adiado = editorPendente; editorPendente = false; lista.fechar(); pick(v);
        if (redesenhar) { render(); $('[data-k="' + key + '"]')?.focus({ preventScroll: true }); } else if (adiado) drawEditor(); } },
      numero != null ? el('span', { class: 'num' }, String(numero)) : null, el('span', { class: 'tx' }, curto ?? texto)); b.insertAdjacentHTML('beforeend', ICONE.ok); return b; };
  for (const [nome, itens] of groups) {
    if (!nome) { painel.append(...itens.map(item)); continue; }
    const pai = el('button', { type: 'button', class: 'mi pai', 'data-nivel': 'grupo', 'aria-haspopup': 'true', 'aria-expanded': 'false' }, el('span', { class: 'tx' }, nome), itens.some(([v]) => igualA(v)) ? el('span', { class: 'ponto', role: 'img', 'aria-label': 'contém o item escolhido' }) : null);
    pai.insertAdjacentHTML('beforeend', ICONE.lado);
    const sub = el('div', { class: 'sub', hidden: '' }, el('div', { class: 'caixa', role: 'group', 'aria-label': nome }, ...itens.map(item)));
    const g = el('div', { class: 'grp' }, pai, sub);
    pai.onclick = pai.onfocus = () => abrirGrupo(g);
    /* pequena espera ao trocar de grupo: não muda o submenu quando o mouse vai na diagonal até um item */
    g.onpointerenter = (ev) => { if (ev.pointerType !== 'mouse') return; clearTimeout(tGrupo); tGrupo = setTimeout(() => abrirGrupo(g), painel.querySelector('.sub:not([hidden])') ? 140 : 0); };
    sub.onpointerenter = () => clearTimeout(tGrupo);
    painel.append(g);
  }
  gat.onclick = () => (painel.hidden ? abrir() : lista.fechar());
  box.onpointerenter = () => clearTimeout(tFechar);
  box.onpointerleave = (ev) => { if (ev.pointerType !== 'mouse') return; clearTimeout(tFechar); tFechar = setTimeout(lista.fechar, 300); };
  box.onkeydown = (ev) => {
    if (ev.key === 'Escape') { if (painel.hidden) return; ev.preventDefault(); ev.stopPropagation(); gat.focus(); lista.fechar(); return; }
    if (ev.key === 'Tab') { lista.fechar(); return; }
    if (!['ArrowDown', 'ArrowUp', 'ArrowRight', 'ArrowLeft', 'Home', 'End'].includes(ev.key)) return;
    const nivel = ev.target.dataset.nivel;
    if (!nivel) { if (ev.key !== 'ArrowDown') return; ev.preventDefault(); abrir(); painel.querySelector('[data-nivel]')?.focus(); return; }
    ev.preventDefault();
    const grp = ev.target.closest('.grp');
    if (ev.key === 'ArrowRight') { if (nivel === 'grupo') grp.querySelector('.sub [data-nivel=item]')?.focus(); return; }
    if (ev.key === 'ArrowLeft') { if (nivel === 'item' && grp) grp.querySelector('[data-nivel=grupo]').focus(); return; }
    const area = nivel === 'item' && grp ? grp : painel, itens = [...area.querySelectorAll('[data-nivel=' + nivel + ']')], i = itens.indexOf(ev.target);
    itens[ev.key === 'Home' ? 0 : ev.key === 'End' ? itens.length - 1 : (i + (ev.key === 'ArrowDown' ? 1 : -1) + itens.length) % itens.length]?.focus();
  };
  return box;
}
function paintPower(box) { const on = blockById(state.block).on(cur(), curCb2()); box.querySelector('button').setAttribute('aria-checked', String(on)); box.querySelector('output').textContent = on ? 'ON' : 'OFF'; }
function powerSwitch() { const n = el('button', { class: 'power', role: 'switch', 'data-k': 'power', 'aria-label': `Ligar ou desligar ${blockById(state.block).name}`, onclick: () => { toggle(state.block); $('[data-k=power]')?.focus({ preventScroll: true }); } });
  n.innerHTML = '<span class="track" aria-hidden="true"><span class="thumb"></span></span>';
  const box = el('div', { class: 'knob power-box' }, n, el('label', {}, 'Módulo'), el('output')); paintPower(box); return box; }
const panel = (title, side, main) => { const row = main.find((n) => n && n.className === 'knobs'); row.prepend(powerSwitch());
  /* 8/12 (pedido de Gabriel): listas do painel (ex.: "Knob X no pedal") logo abaixo da lista de tipo, na coluna da esquerda; texto explicativo no pé dela */
  if (side.length) {
    const listas = main.filter((n) => n && /\b(cb2-row|curva-linha)\b/.test(n.className) && n.querySelector('.sel'));
    const caps = main.filter((n) => n && n.tagName === 'P' && n.className === 'cap');
    caps.forEach((c) => { c.title = c.textContent; }); /* em janela baixa o texto fica em 2 linhas; o completo aparece no mouse */
    if (listas.length || caps.length) { main = main.filter((n) => !listas.includes(n) && !caps.includes(n)); side = [side[0], ...listas, ...side.slice(1), ...caps]; }
  }
  return [el('h2', {}, title), el('div', { class: 'module' + (side.length ? '' : ' solo') }, side.length ? el('div', { class: 'side' }, ...side) : null, el('div', { class: 'params' }, ...main))]; };
const btn = (t, fn, cls = '') => el('button', { class: 'btn ' + cls, onclick: fn }, t);
const pillBtn = (id, label, ativo, txtOn, txtOff, onClick) => el('div', { class: 'dd' }, el('span', {}, label),
  el('button', { type: 'button', class: 'cb2-pill', id, 'aria-pressed': String(Boolean(ativo)), onclick: onClick }, ativo ? txtOn : txtOff));
const switchBtn = (id, label, ativo, txtOff, txtOn, onClick) => el('div', { class: 'dd' }, el('span', {}, label),
  el('button', { type: 'button', class: 'cb2-switch', id, role: 'switch', 'aria-checked': String(Boolean(ativo)), onclick: onClick },
    el('span', { class: 'sw-lbl' + (ativo ? '' : ' on') }, txtOff),
    el('span', { class: 'sw-track', 'aria-hidden': 'true' }, el('span', { class: 'sw-thumb' })),
    el('span', { class: 'sw-lbl' + (ativo ? ' on' : '') }, txtOn)));
const sdb = (d) => (Math.abs(d) < 0.05 ? '0.0' : (d > 0 ? '+' : '') + d.toFixed(1)) + ' dB';
const hzFmt = (x) => (x >= 1000 ? (x / 1000).toFixed(1) + ' kHz' : Math.round(x) + ' Hz');

function painelAmpCb2(cb2) {
  const titulo = el('h4', { class: 'tit-modelo' }, `TYPE ${cb2.ampType + 1}: ${AMPS[cb2.ampType][0]}`);
  const grupo = (t, ...ks) => el('div', { class: 'grupo' }, el('div', { class: 'gl' }, t), el('div', { class: 'gk' }, ...ks));
  const setEq = (k, v) => { cb2.ampFlags |= 1; setCb2Param(k, v); };
  const eqKnobs = [
    knob({ label: 'Bass', min: 0, max: 100, value: cb2.ampBass, def: 50, fmt: (v) => sdb((v - 50) * 0.24), onChange: (v) => setEq('ampBass', v) }),
    knob({ label: 'Middle', min: 0, max: 100, value: cb2.ampMid, def: 50, fmt: (v) => sdb((v - 50) * 0.24), onChange: (v) => setEq('ampMid', v) }),
    knob({ label: 'Treble', min: 0, max: 100, value: cb2.ampTreble, def: 50, fmt: (v) => sdb((v - 50) * 0.24), onChange: (v) => setEq('ampTreble', v) }),
  ];
  const selKnob = dropdown('Knob TONE no pedal', [[null, P.CB2_KNOB_MAPS.tone.map((t, k) => [k, t, k + 1])]], cb2.ampKnobMap, (v) => setCb2Param('ampKnobMap', Number(v)), { key: 'cb2-amp-knob', redesenhar: false });
  return [
    titulo,
    el('div', { class: 'knobs' },
      grupo('Pré', knob({ label: 'Gain', min: 0, max: 100, value: cb2.ampGain, def: 50, trimRingId: 'gainTrimRing', fmt: (v) => v + '%', onChange: (v) => setCb2Param('ampGain', v) })),
      grupo('EQ 3 Bandas (120 / 750 / 3k Hz)', ...eqKnobs),
      grupo('Power', knob({ label: 'Master', min: 0, max: 100, value: cb2.ampMaster, def: 50, fmt: (v) => sdb(v <= 50 ? (v - 50) * 0.48 : (v - 50) * 0.24), onChange: (v) => setCb2Param('ampMaster', v) }))),
    el('div', { class: 'cb2-row' }, selKnob),
    el('p', { class: 'cap' }, 'Plus 2.0 (base 100% original): sempre processado em mono com EQ de 3 bandas (±12 dB) e Master.')
  ];
}
const LFO_SVG = {
  sin: '<svg viewBox="0 0 18 12" aria-hidden="true"><path d="M1 6 Q5 1 9 6 T17 6"/></svg>',
  tri: '<svg viewBox="0 0 18 12" aria-hidden="true"><path d="M1 10 L9 2 L17 10"/></svg>',
  saw: '<svg viewBox="0 0 18 12" aria-hidden="true"><path d="M1 10 L13 2 L13 10 L17 7"/></svg>',
};
const fmtLfoForma = (v) => v <= 3 ? 'Seno' : (v >= 47 && v <= 53) ? 'Triângulo' : v >= 97 ? 'Serra' : (v < 50 ? `Seno→Tri ${v * 2}%` : `Tri→Serra ${(v - 50) * 2}%`);
function painelModCb2(cb2) {
  const grupo = (t, ...ks) => el('div', { class: 'grupo' }, el('div', { class: 'gl' }, t), el('div', { class: 'gk' }, ...ks));
  if (cb2.modTipo === 6) {
    // Dimension: sem Rate/Depth/Feedback; os 4 botões fixam taxa e profundidade (1 = sutil, 4 = máximo)
    const modo = (cb2.modFlags >> 4) & 3;
    const botoes = [0, 1, 2, 3].map((k) => el('button', {
      type: 'button', class: 'cb2-fig-btn', 'data-modo': k + 1, title: `Modo ${k + 1}`,
      'aria-pressed': String(modo === k),
      onclick: () => setCb2Param('modFlags', (cb2.modFlags & ~0x30) | (k << 4), { redrawEditor: true })
    }, String(k + 1)));
    return [
      el('div', { class: 'cb2-row' },
        el('div', { class: 'dd' }, el('span', {}, 'Modo (botões 1 a 4)'), el('div', { class: 'cb2-fig-bar', role: 'group', 'aria-label': 'Modo Dimension' }, ...botoes))),
      el('div', { class: 'knobs' }, grupo('Nível', knob({ label: 'Mix', min: 0, max: 100, value: cb2.modMix, def: 60, fmt: (v) => v + '%', onChange: (v) => setCb2Param('modMix', v) }))),
      el('div', { class: 'cb2-row' },
        dropdown('Knob MOD no pedal', [[null, P.CB2_KNOB_MAPS.mod.map((t, k) => [k, t, k + 1])]], cb2.modKnobMap,
          (v) => setCb2Param('modKnobMap', Number(v)), { key: 'cb2-mod-knob', redesenhar: false })),
      el('p', { class: 'cap' }, `Dimension (${cb2.modFlags & 1 ? 'Estéreo L/R' : 'Mono'}): estilo Dimension C/D, 4 modos fixos (1 = sutil, 4 = mais largo). Rate, Depth e Feedback não se aplicam. Soa melhor em Estéreo.`)
    ];
  }
  const kRate = knob({ label: 'Rate', min: 0, max: 100, value: cb2.modRate, def: 35, fmt: (v) => (0.05 + v * 0.08).toFixed(2) + ' Hz', onChange: (v) => setCb2Param('modRate', v) });
  const kDepth = knob({ label: 'Depth', min: 0, max: 100, value: cb2.modDepth, def: 50, fmt: (v) => v + '%', onChange: (v) => setCb2Param('modDepth', v) });
  const kMix = knob({ label: 'Mix', min: 0, max: 100, value: cb2.modMix, def: 60, fmt: (v) => v + '%', onChange: (v) => setCb2Param('modMix', v) });
  const kFb = knob({ label: 'Feedback', min: 0, max: 100, value: cb2.modFb, def: 15, fmt: (v) => v + '%', onChange: (v) => setCb2Param('modFb', v) });
  const lfoWrap = el('div', { class: 'lfo-wrap' },
    el('span', { class: 'lfo-sym s-sin', title: 'Seno' }),
    el('span', { class: 'lfo-sym s-tri', title: 'Triângulo' }),
    el('span', { class: 'lfo-sym s-saw', title: 'Serra' }),
    knob({ label: 'Forma LFO', min: 0, max: 100, value: cb2.modLfoForma ?? 0, def: 0, fmt: fmtLfoForma, onChange: (v) => setCb2Param('modLfoForma', v) }));
  lfoWrap.querySelector('.s-sin').innerHTML = LFO_SVG.sin;
  lfoWrap.querySelector('.s-tri').innerHTML = LFO_SVG.tri;
  lfoWrap.querySelector('.s-saw').innerHTML = LFO_SVG.saw;
  const grupos = [grupo('Controles principais', kRate, kDepth, kMix, kFb), grupo('Onda LFO', lfoWrap)];
  if (cb2.modTipo >= 2 && cb2.modTipo <= 4) {
    grupos.push(grupo('Varredura',
      knob({ label: 'Freq Mín', min: 0, max: 100, value: cb2.modFmin, def: 25, fmt: (v) => hzFmt(40 + v * 39.6), onChange: (v) => setCb2Param('modFmin', v) }),
      knob({ label: 'Freq Máx', min: 0, max: 100, value: cb2.modFmax, def: 75, fmt: (v) => hzFmt(200 + v * 118), onChange: (v) => setCb2Param('modFmax', v) })));
  }
  const estVal = Math.min(2, (cb2.modFlags >> 4) & 3);
  const extras = [
    cb2.modTipo === 2
      ? dropdown('Estágios', [[null, [[0, '2 estágios', 1], [1, '4 estágios', 2], [2, '6 estágios', 3]]]], estVal,
        (v) => setCb2Param('modFlags', (cb2.modFlags & ~0x30) | ((Number(v) & 3) << 4)), { key: 'cb2-mod-stages', redesenhar: false })
      : null,
    dropdown('Knob MOD no pedal', [[null, P.CB2_KNOB_MAPS.mod.map((t, k) => [k, t, k + 1])]], cb2.modKnobMap,
      (v) => setCb2Param('modKnobMap', Number(v)), { key: 'cb2-mod-knob', redesenhar: false }),
  ].filter(Boolean);
  return [
    el('div', { class: 'knobs' }, ...grupos),
    el('div', { class: 'cb2-row' }, ...extras),
    el('p', { class: 'cap' }, `Tipo ${P.CB2_MOD_TIPOS[cb2.modTipo]} (${cb2.modFlags & 1 ? 'Estéreo L/R' : 'Mono'}). LFO contínuo: Seno (esq) → Triângulo (meio) → Serra (dir).`)
  ];
}
function painelDelayCb2(cb2) {
  const grupo = (t, ...ks) => el('div', { class: 'grupo' }, el('div', { class: 'gl' }, t), el('div', { class: 'gk' }, ...ks));
  const eff = P.cb2DelayEffectiveMs(cb2), bpmMode = Boolean(cb2.dlyFlags & 2);
  const kTempo = bpmMode
    ? knob({ label: 'BPM', min: 40, max: 240, value: cb2.dlyBpm, def: 120, fmt: (v) => v + ' BPM', onChange: (v) => setCb2Param('dlyBpm', v) })
    : knob({ label: 'Time', min: 20, max: eff.tetoMs, value: Math.min(eff.tetoMs, cb2.dlyTimeMs), def: Math.min(eff.tetoMs, 320), fmt: (v) => v + ' ms', onChange: (v) => setCb2Param('dlyTimeMs', v) });
  const kFb = knob({ label: 'Feedback', min: 0, max: 100, value: cb2.dlyFb, def: 40, fmt: (v) => v + '%', onChange: (v) => setCb2Param('dlyFb', v) });
  const kMix = knob({ label: 'Mix', min: 0, max: 100, value: cb2.dlyMix, def: 25, fmt: (v) => v + '%', onChange: (v) => setCb2Param('dlyMix', v) });
  const kModRate = knob({ label: 'Rate', min: 0, max: 100, value: cb2.dlyModRate ?? 30, def: 30, fmt: (v) => (0.2 + v * 0.058).toFixed(1) + ' Hz', onChange: (v) => setCb2Param('dlyModRate', v) });
  const kModDepth = knob({ label: 'Depth', min: 0, max: 100, value: cb2.dlyModDepth ?? 0, def: 0, fmt: (v) => v + '%', onChange: (v) => setCb2Param('dlyModDepth', v) });
  const figBtns = P.CB2_DLY_FIGS.map((f) => el('button', {
    type: 'button', class: 'cb2-fig-btn', 'data-fig': f.id, title: f.nome,
    'aria-pressed': String(cb2.dlyFigura === f.id),
    onclick: () => setCb2Param('dlyFigura', f.id, { redrawEditor: true })
  }, f.curto));
  const rowBpm = bpmMode ? el('div', { class: 'cb2-row' },
    el('div', { class: 'dd' }, el('span', {}, 'Figura rítmica'), el('div', { class: 'cb2-fig-bar', role: 'group', 'aria-label': 'Figura rítmica' }, ...figBtns)),
    el('button', { type: 'button', class: 'btn', id: 'btnTapTempo', onclick: tapTempo }, 'Tap Tempo')) : null;
  return [
    el('div', { class: 'knobs' }, grupo('Delay', kTempo, kFb, kMix), grupo('Modulação', kModRate, kModDepth)),
    rowBpm,
    el('p', { class: 'cap' }, `Tempo efetivo: ${eff.ms} ms (máx. ${eff.tetoMs} ms em ${cb2.dlyFlags & 1 ? 'Ping-Pong' : 'Normal'}${eff.capado ? ` · limitado de ${eff.brutoMs} ms` : ''}).`)
  ].filter(Boolean);
}
function painelReverbCb2(cb2) {
  return [
    el('div', { class: 'knobs' },
      knob({ label: 'Decay', min: 0, max: 100, value: cb2.revDecay, def: 55, fmt: (v) => v + '%', onChange: (v) => setCb2Param('revDecay', v) }),
      knob({ label: 'Mix', min: 0, max: 100, value: cb2.revMix, def: 30, fmt: (v) => v + '%', onChange: (v) => setCb2Param('revMix', v) }),
      knob({ label: 'Tone', min: 0, max: 100, value: cb2.revTone, def: 65, fmt: (v) => v + '%', onChange: (v) => setCb2Param('revTone', v) }),
      knob({ label: 'Modulação', min: 0, max: 100, value: cb2.revMod, def: 35, fmt: (v) => v + '%', onChange: (v) => setCb2Param('revMod', v) })),
    el('div', { class: 'cb2-row' },
      dropdown('Knob REVERB no pedal', [[null, P.CB2_KNOB_MAPS.reverb.map((t, k) => [k, t, k + 1])]], cb2.revKnobMap,
        (v) => setCb2Param('revKnobMap', Number(v)), { key: 'cb2-rev-knob', redesenhar: false })),
    el('p', { class: 'cap' }, `Modelo ${P.CB2_REV_TIPOS[cb2.revTipo]} (${cb2.revFlags & 1 ? 'Estéreo' : 'Mono'}): modulação na cauda ajustável (0..100%).`)
  ];
}

function drawEditor() {
  if (document.querySelector('#editor .sel.aberto')) { editorPendente = true; return; }
  for (const l of [...listasAbertas]) if (!l.box.isConnected) listasAbertas.delete(l);
  const p = cur(), cb2 = curCb2(), e = $('#editor'), b = blockById(state.block); e.style.setProperty('--c', b.c); e.replaceChildren();
  if (usaCb2Ui()) {
    if (b.id === 'amp') e.append(...panel('Amp', [
      dropdown('Tipo de amp', Object.keys(KIND).map((k) => [KIND[k], AMPS.map(([nome, kk], i) => [i, `TYPE ${i + 1}: ${nome}`, i + 1, nome, kk]).filter((a) => a[4] === k)]), cb2.ampType, (v) => {
        const n = Number(v); setCb2Param('ampType', n, { redrawEditor: true }); if (isPedal() && conectado()) setP('type', n);
      }),
      fichaAmp(cb2.ampType)], painelAmpCb2(cb2)));
    if (b.id === 'mod') e.append(...panel('Modulação', [
      dropdown('Tipo de modulação', [[null, P.CB2_MOD_TIPOS.map((t, k) => [k, t, k + 1])]], cb2.modTipo, (v) => setCb2Param('modTipo', Number(v), { redrawEditor: true })),
      switchBtn('btnModStereo', 'Saída do bloco', Boolean(cb2.modFlags & 1), 'Mono', 'Estéreo', () => setCb2Param('modFlags', cb2.modFlags ^ 1, { redrawEditor: true }))],
      painelModCb2(cb2)));
    if (b.id === 'delay') e.append(...panel('Delay', [
      dropdown('Tipo de delay', [[null, P.CB2_DLY_TIPOS.map((t, k) => [k, t, k + 1])]], cb2.dlyTipo, (v) => setCb2Param('dlyTipo', Number(v), { redrawEditor: true })),
      switchBtn('btnDlyStereo', 'Modo de atraso', Boolean(cb2.dlyFlags & 1), 'Normal', 'Ping-Pong', () => setCb2Param('dlyFlags', cb2.dlyFlags ^ 1, { redrawEditor: true })),
      switchBtn('btnDlySync', 'Sincronismo', Boolean(cb2.dlyFlags & 2), 'Normal (ms)', 'Tap Tempo', () => setCb2Param('dlyFlags', cb2.dlyFlags ^ 2, { redrawEditor: true }))],
      painelDelayCb2(cb2)));
    if (b.id === 'reverb') e.append(...panel('Reverb', [
      dropdown('Tipo de reverb', [[null, P.CB2_REV_TIPOS.map((t, k) => [k, t, k + 1])]], cb2.revTipo, (v) => setCb2Param('revTipo', Number(v), { redrawEditor: true })),
      switchBtn('btnRevStereo', 'Saída do bloco', Boolean(cb2.revFlags & 1), 'Mono', 'Estéreo', () => setCb2Param('revFlags', cb2.revFlags ^ 1, { redrawEditor: true }))],
      painelReverbCb2(cb2)));
    if (b.id === 'cab') drawCab(e);
    return;
  }
  if (b.id === 'amp') e.append(...panel('Amp', [
    dropdown('Tipo de amp', Object.keys(KIND).map((k) => [KIND[k], AMPS.map(([nome, kk], i) => [i, `TYPE ${i + 1}: ${nome}`, i + 1, nome, kk]).filter((a) => a[4] === k)]), p.type, (v) => setP('type', Number(v))),
    fichaAmp(p.type)],
    painelAmp(p)));
  if (b.id === 'mod') { const m = p.modulation, lado = modLado(m), it = modIntens(m);
    e.append(...panel('Modulação', [
      dropdown('Tipo de modulação', [[null, [['chorus', 'Chorus'], ['phaser', 'Phaser']]]], lado === 'off' ? (modLado(parked[pidx()].modulation ?? 3) === 'phaser' ? 'phaser' : 'chorus') : lado,
        (v) => { const atual = cur().modulation, n = modIntens(atual) || modIntens(parked[pidx()].modulation ?? 3) || 4; setP('modulation', v === 'phaser' ? 8 + n : 7 - n); })],
      [el('div', { class: 'knobs' }, knob({ label: 'Intensidade', min: 1, max: 7, value: it || 4, def: 4, fmt: (v) => lado === 'off' ? 'Off' : pct(v, 7),
        onChange: (v) => { const l = modLado(cur().modulation); setP('modulation', l === 'phaser' ? 8 + v : 7 - v); } })), painelFino('mod')])); }
  if (b.id === 'delay') e.append(...panel('Delay', [],
    [el('div', { class: 'knobs' }, pk('time', 'Time', 12, (v) => msDelay(v)), pk('feedback', 'Feedback', 45), pk('mix', 'Mix', 30)), painelFino('delay')]));
  if (b.id === 'reverb') e.append(...panel('Reverb', [], [el('div', { class: 'knobs' }, pk('reverb', 'Reverb', 5)), painelFino('reverb')]));
  if (b.id === 'cab') drawCab(e);
}
/* ---------- AJUSTE FINO de mod/delay/reverb (pedido de Gabriel, 2026-11-28) ----------
   Só RAM e temporário: o firmware atual não tem onde salvar. preset_aplicar_no_dsp só reescreve estes campos quando o knob/preset
   do efeito muda (lido no código), então o ajuste vale até mexer no knob do efeito, trocar de preset, ligar/desligar a seção ou desligar.
   Campos e limites: lista fechada em protocolo.js (P.FX). Os valores mostrados são lidos da RAM do pedal. */
const fino = {};
const assinaturaFino = (id, p) => id === 'mod' ? [p.modulation, p.delaySection].join() : id === 'delay' ? [p.time, p.delaySection].join() : [p.reverb, p.irSection].join();
const f32de = (b, o) => new DataView(Uint8Array.from(b.slice(o, o + 4)).buffer).getFloat32(0, true);
async function lerFx(off, n) { const r = await xfer(P.fxRamReadRequest(off, n), (m) => m.type === 0x23 && m.content[0] === 4 && ((m.content[1] | (m.content[2] << 8) | (m.content[3] << 16) | (m.content[4] << 24)) >>> 0) === off, 1500); return r.content.slice(8, 8 + n); }
async function lerFino(id) {
  if (id === 'mod') { const b = await lerFx(0x63c, 0x50); return { tipo: b[1], v: { depth: f32de(b, 8), rate: f32de(b, 0xc), fb: f32de(b, 0x10), mix: f32de(b, 0x4c), prate: f32de(b, 8), lo: f32de(b, 0x10), hi: f32de(b, 0x14), level: f32de(b, 0x18) } }; }
  if (id === 'delay') { const b = await lerFx(0x694, 0x10); return { v: { size: b[2] | (b[3] << 8), wdepth: f32de(b, 8), wrate: f32de(b, 0xc) } }; }
  const b = await lerFx(0x6e0, 0x30), combs = [0, 1, 2, 3, 4, 5].map((k) => b[0xa + k * 2] | (b[0xb + k * 2] << 8)), damp = b.slice(3, 9);
  /* o firmware só põe este filtro no início do reverb (ligar a seção ou sair do 0): ele NÃO volta ao mexer no knob de reverb */
  const t = await lerFx(0x748, 20), lido = [0, 1, 2, 3, 4].map((j) => f32de(t, j * 4)), fab = lido.every((x, j) => Math.abs(x - TONE_FAB[j]) < 1e-5);
  return { ativo: b[0], v: { combs, damp, wet: f32de(b, 0x2c), tone: fab ? 100 : (fino.toneUltimo ?? 50) }, toneOrig: TONE_FAB };
}
/* 3ª etapa do filtro de saída do reverb no .up (tabela 0xC48C40 + 0x68), VERIFICADA igual na RAM do pedal */
const TONE_FAB = [0.841697, -0.221696, 0.154757, -0.429635, 0.204394].map((x) => Math.fround(x));
/* Tone do reverb: 100% = filtro original de fábrica; abaixo disso troca a 3ª etapa por um passa-baixa (RBJ, Q 0,707) de 16 kHz a 1 kHz.
   Frequência calculada para 48 kHz (taxa do reverb = SUPOSIÇÃO), por isso o knob mostra %. */
function toneReverb(x, orig) {
  if (x >= 100) return orig.slice();
  const fc = 1000 * 16 ** (x / 100), w = 2 * Math.PI * fc / 48000, al = Math.sin(w) / (2 * Math.SQRT1_2), c = Math.cos(w), a0 = 1 + al;
  return [(1 - c) / 2 / a0, (1 - c) / a0, (1 - c) / 2 / a0, -2 * c / a0, (1 - al) / a0];
}
const finoPend = new Map(); let finoRodando = false;
function enviarFino(chave, valor) { finoPend.set(chave, valor); if (finoRodando) return; finoRodando = true;
  (async () => { try { while (finoPend.size) { const [k, v] = finoPend.entries().next().value; finoPend.delete(k); const r = await xferVivo(P.fxRamWriteRequest(k, v)); if (!P.ackOk(r)) throw new Error('o pedal recusou o ajuste fino'); } } catch (e) { fail(e); } finally { finoRodando = false; } })(); }
const RAZAO_COMBS = [14612, 14519, 14436, 14350, 14271, 14172].map((g) => g / 14612), DAMP_DIF = [0, 2, 4, 6, 8, 10];
function painelFino(id) {
  const p = cur(), box = el('div', { class: 'fino' }), titulo = el('div', { class: 'grupo' }, el('div', { class: 'gl' }, 'Ajuste fino · temporário'));
  const aviso = (t) => { box.replaceChildren(titulo, el('p', { class: 'cap' }, t)); return box; };
  if (!conectado()) return aviso('Conecte o pedal para ajustar.');
  if (!isPedal()) return aviso('Disponível no LIVE.');
  const ligado = id === 'mod' ? p.delaySection && modLado(p.modulation) !== 'off' : id === 'delay' ? p.delaySection : p.irSection && p.reverb > 0;
  if (!ligado) return aviso('Ligue o efeito para ajustar.');
  const sig = assinaturaFino(id, p), c = fino[id];
  if (!c || c.sig !== sig) { aviso('Lendo os valores do pedal…'); const pedido = (fino[id] = { sig, lendo: true });
    setTimeout(() => run(() => lerFino(id)).then((r) => { if (fino[id] !== pedido) return; Object.assign(pedido, r, { lendo: false, base: JSON.parse(JSON.stringify(r.v)) });
      reaplicarDeslocamentos(id, pedido); if (state.block === id) atualizarFino(); }).catch(fail), 350); return box; }
  if (c.lendo) return aviso('Lendo os valores do pedal…');
  const v = c.v, d = deslocDe(id, c), hz = (x) => (x >= 1000 ? (x / 1000).toFixed(1) + ' kHz' : Math.round(x) + ' Hz');
  const kn = (label, min, max, step, value, fmt, envia) => knob({ label, min, max, step, value: Math.min(max, Math.max(min, value)), def: Math.min(max, Math.max(min, value)), fmt, onChange: envia });
  /* deslocamento: o knob do efeito escolhe a base; este knob soma (ou multiplica) e é reaplicado sempre que a base muda */
  const kd = (label, min, max, step, campo, neutro, fmt) => knob({ label, min, max, step, value: d[campo], def: neutro, fmt, onChange: (x) => { d[campo] = x; reaplicarDeslocamentos(id, c, campo); } });
  const mais = (x, u = '%') => (x > 0 ? '+' : '') + x + u, vezes = (x) => '×' + x.toFixed(2);
  let ks = [];
  if (id === 'mod' && c.tipo === 5) ks = [
    kd('Rate', 0.25, 4, 0.05, 'rate', 1, vezes), kd('Depth', -40, 110, 1, 'depth', 0, mais),
    kn('Feedback', 0, 80, 1, Math.round(v.fb * 100), (x) => x + '%', (x) => { v.fb = x / 100; enviarFino(0x64c, v.fb); }),
    kn('Mix', 0, 100, 1, Math.round(v.mix * 100), (x) => x + '%', (x) => { v.mix = x / 100; enviarFino(0x688, v.mix); })];
  else if (id === 'mod' && c.tipo === 2) ks = [
    kd('Rate', 0.25, 4, 0.05, 'rate', 1, vezes),
    kn('Low', 40, 4000, 10, Math.round(v.lo), hz, (x) => { v.lo = x; enviarFino(0x664c, x); }),
    kn('High', 200, 12000, 50, Math.round(v.hi), hz, (x) => { v.hi = x; enviarFino(0x6650, x); }),
    kn('Level', 0, 100, 1, Math.round(v.level * 100), (x) => x + '%', (x) => { v.level = x / 100; enviarFino(0x6654, v.level); })];
  else if (id === 'mod') return aviso('Tipo de modulação não reconhecido na memória do pedal.');
  else if (id === 'delay') ks = [
    kd('Time', -150, 150, 1, 'time', 0, (x) => mais(x, ' ms')),
    kn('Wobble', 0, 100, 1, Math.round(v.wdepth / 0.6 * 100), (x) => x + '%', (x) => { v.wdepth = x / 100 * 0.6; enviarFino(0x69c, v.wdepth); }),
    kn('Wobble Rate', 0, 100, 1, Math.round(v.wrate / 0.06 * 100), (x) => x + '%', (x) => { v.wrate = x / 100 * 0.06; enviarFino(0x6a0, v.wrate); })];
  else ks = [
    kd('Decay', -60, 40, 1, 'decay', 0, mais),
    /* byte lido com sinal pelo firmware: no máximo 127 */
    kn('Damping', 0, 100, 1, Math.round(Math.min(117, v.damp[0] > 127 ? 0 : v.damp[0]) / 117 * 100), (x) => x + '%', (x) => { v.damp = DAMP_DIF.map((dd) => Math.min(127, Math.round(x / 100 * 117) + dd)); enviarFino(0x6e3, v.damp); }),
    kn('Tone', 0, 100, 1, v.tone, (x) => (x >= 100 ? 'original' : x + '%'), (x) => { v.tone = x; fino.toneUltimo = x; enviarFino(0x748, toneReverb(x, c.toneOrig)); }),
    kd('Mix', -50, 50, 1, 'mix', 0, mais)];
  const relativos = id === 'reverb' ? 'Decay e Mix' : id === 'delay' ? 'Time' : c.tipo === 5 ? 'Rate e Depth' : 'Rate';
  box.replaceChildren(titulo, el('div', { class: 'knobs' }, ...ks),
    el('p', { class: 'cap' }, `${relativos} somam ao knob do efeito (no Studio ou no pedal) e acompanham quando ele muda. Nada fica salvo: some ao trocar de preset ou desligar o pedal (o firmware atual não tem onde guardar).`));
  return box;
}
/* deslocamentos guardados por efeito (e por tipo de modulação), enquanto o Studio estiver aberto */
const deslocamentos = {};
function deslocDe(id, c) { const k = id === 'mod' ? 'mod' + c.tipo : id; return (deslocamentos[k] = deslocamentos[k] || (id === 'reverb' ? { decay: 0, mix: 0 } : id === 'delay' ? { time: 0 } : { rate: 1, depth: 0 })); }
const lim = (x, a, b) => Math.min(b, Math.max(a, x));
/* base (lida do pedal logo depois do knob do efeito mudar) + deslocamento → valores enviados. campo = só o que mudou; sem campo = todos os não neutros */
function reaplicarDeslocamentos(id, c, campo) {
  if (!c.base || (id === 'mod' && c.tipo !== 5 && c.tipo !== 2)) return; const d = deslocDe(id, c), b = c.base, v = c.v, quer = (k, neutro) => (campo ? campo === k : d[k] !== neutro);
  if (id === 'reverb') {
    if (quer('decay', 0)) { const pb = b.combs[0] / 15500 * 100, alvo = lim(pb + d.decay, 0, 100), razao = b.combs[0] ? b.combs.map((g) => g / b.combs[0]) : RAZAO_COMBS;
      v.combs = razao.map((r) => lim(Math.round(alvo / 100 * 15500 * r), 0, 15500)); enviarFino(0x6ea, v.combs); }
    if (quer('mix', 0)) { v.wet = lim(b.wet + d.mix / 100, 0, 1.2); enviarFino(0x70c, v.wet); }
  } else if (id === 'delay') { if (quer('time', 0)) { v.size = lim(b.size + Math.round(d.time * 48), 48, 16000); enviarFino(0x696, v.size); } }
  else if (c.tipo === 5) {
    if (quer('rate', 1)) { v.rate = lim(b.rate * d.rate, 1e-6, 2e-4); enviarFino(0x648, v.rate); }
    if (quer('depth', 0)) { v.depth = lim(b.depth + d.depth / 100, 0, 1.5); enviarFino(0x644, v.depth); }
  } else if (quer('rate', 1)) { v.prate = lim(b.prate * d.rate, 1e-6, 2e-4); enviarFino(0x6644, v.prate); }
}

/* ---------- amp tocando agora na RAM (usado por restaurarFabrica) ---------- */
function ampAtivo() { const p = state.pedal; if (!p || !conectado()) return -1; if (p.modo === 0) return state.pedalLive ? state.pedalLive.type : -1; if (p.modo === 1) return state.presets[p.preset]?.type ?? -1; return -1; }
function ampAoVivoBloco(n) { if (ampAtivo() !== n || !state.amps[n]) return; const b = state.amps[n];
  run(async () => { try { for (let k = 2; k < 0x62c; k += 64) { const r = await xfer(P.ampRamWriteRequest(k, b.slice(k, Math.min(k + 64, 0x62c))), P.isAck, 1500); if (!P.ackOk(r)) throw new Error('recusado'); } } catch (e) { fail(e); } }); }
/* Painel do amp (Cube Baby Plus 1.0.4): todos os 9 slots usam Gain + EQ 4 bandas (Bass/Mid/Treble/Presence) + Master nos bytes 13-15. */
function painelAmp(p) {
  const n = p.type;
  const titulo = el('h4', { class: 'tit-modelo' }, `TYPE ${n + 1}: ${AMPS[n][0]}`);
  const grupo = (t, ...ks) => el('div', { class: 'grupo' }, el('div', { class: 'gl' }, t), el('div', { class: 'gk' }, ...ks));
  return [titulo, el('div', { class: 'knobs' }, grupo('Pré', pk('gain', 'Gain', 3), pk('tone', 'Tone', 8))),
    el('p', { class: 'cap' }, 'Controles básicos do firmware de fábrica. Para EQ 3 bandas, Master e cadeia livre, use o Cube Baby Plus 2.0.')];
}
/* ---------- IR ----------
   Pedido de Gabriel (2026-11-28): escolheu o WAV → grava no pedal; knobs do IR funcionando no pedal.
   - O IR que toca fica na RAM do DSP (estado+0x768 distance, +0x76C 512 amostras): VERIFICADO 2x (RAM = slot 8 da flash, 0 B dif.).
   - Girar um knob atualiza essa RAM na hora (só se o slot editado é o que o pedal está usando) e, depois de 2,5 s parado,
     grava o slot na flash sozinho (lê 2x antes, baixa a cópia na 1ª vez, apaga+grava, relê 2x e confere). */
