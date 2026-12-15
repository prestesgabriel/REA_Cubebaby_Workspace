function enviarVivo(campo, valor) {
  vivoFila.set(campo, valor);
  if (campo === 'master') ultimaEdicaoMaster = Date.now();
  else if (typeof campo === 'string' && campo.startsWith('cb2')) ultimaEdicaoCb2 = Date.now();
  else ultimaEdicao = Date.now();
  if (vivoRodando) return; vivoRodando = true;
  (async () => {
    try { while (vivoFila.size) { const [k, v] = vivoFila.entries().next().value; vivoFila.delete(k);
      let req;
      if (k === 'master') req = P.masterRamWriteRequest(v);
      else if (k === 'twin') req = P.liveExtraWriteRequest(v);
      else if (k === 'cb2Live') req = P.cb2WriteLiveRequest(v);
      else if (k === 'cb2Banco') req = P.cb2WriteBancoRequest(v.slot, v.bytes);
      else if (k === 'cb2Global') req = P.cb2WriteGlobalRequest(v);
      else req = P.liveRamWriteRequest(k, v);
      const r = await xferVivo(req);
      if (!P.ackOk(r)) throw new Error(k === 'master' ? 'ajuste do Master recusado pelo pedal' : 'edição no LIVE recusada pelo pedal');
      if (k === 'master') ultimaEdicaoMaster = Date.now();
      else if (typeof k === 'string' && k.startsWith('cb2')) { ultimaEdicaoCb2 = Date.now(); marcarNaoSalvo(true); }
      else { ultimaEdicao = Date.now(); marcarNaoSalvo(true); }
    } }
    catch (e) { fail(e); } finally { vivoRodando = false; }
  })();
}
function sincronizarLegadoCb2(c, leg) {
  leg.type = c.ampType; leg.cabinet = c.cabSlot; leg.volume = c.presetVol;
  leg.toneSection = (c.ativos & 1) ? 1 : 0;
  leg.irSection = ((c.ativos & 2) || (c.ativos & 16)) ? 1 : 0;
  leg.delaySection = ((c.ativos & 4) || (c.ativos & 8)) ? 1 : 0;
}
const cb2UndoStack = [];
let cb2UndoStamp = 0;
function pushCb2Undo(debounceMs = 0) {
  const agora = Date.now();
  if (debounceMs && agora - cb2UndoStamp < debounceMs && cb2UndoStack.length) { cb2UndoStamp = agora; return; }
  cb2UndoStamp = agora;
  cb2UndoStack.push({ slot: state.slot, live: isPedal(), snap: Array.from(P.encodeCb2Preset(curCb2())) });
  if (cb2UndoStack.length > 30) cb2UndoStack.shift();
  const bu = $('#btnUndo'); if (bu) bu.disabled = false;
}
function doCb2Undo() {
  if (!cb2UndoStack.length) return;
  const item = cb2UndoStack.pop();
  const dec = P.decodeCb2Preset(item.snap);
  if (item.live) state.cb2Live = dec; else { state.slot = item.slot; state.cb2Banco[state.slot] = dec; }
  sincronizarLegadoCb2(dec, cur());
  if (state.cb2Ativo && conectado()) {
    const bytes = Array.from(P.encodeCb2Preset(dec));
    if (isPedal()) enviarVivo('cb2Live', bytes); else enviarVivo('cb2Banco', { slot: state.slot, bytes });
  }
  const bu = $('#btnUndo'); if (bu) bu.disabled = cb2UndoStack.length === 0;
  render();
  toast('Alteração desfeita (Ctrl+Z).');
}
function setCb2Param(chave, valor, { redrawEditor = false, semUndo = false } = {}) {
  const c = curCb2();
  if (!semUndo) pushCb2Undo(typeof valor === 'number' ? 400 : 0);
  c[chave] = valor;
  if (chave === 'ordem') c.ordem = P.cb2SanitizeOrder(valor);
  sincronizarLegadoCb2(c, cur());
  ultimaEdicaoCb2 = Date.now();
  if (state.cb2Ativo && conectado()) {
    const bytes = Array.from(P.encodeCb2Preset(c));
    if (isPedal()) enviarVivo('cb2Live', bytes);
    else enviarVivo('cb2Banco', { slot: state.slot, bytes });
    marcarNaoSalvo(true);
  }
  drawTop(); drawChain();
  if (redrawEditor) drawEditor();
}
function moverBloco(pos, delta) {
  const c = curCb2(), ord = P.cb2SanitizeOrder(c.ordem), dst = pos + delta;
  if (pos < 0 || pos >= 5 || dst < 0 || dst >= 5 || pos === dst) return;
  const [it] = ord.splice(pos, 1); ord.splice(dst, 0, it);
  setCb2Param('ordem', ord, { redrawEditor: false });
}
function reordenarBloco(dePos, paraPos) {
  if (dePos === paraPos || dePos < 0 || paraPos < 0 || dePos >= 5 || paraPos >= 5) return;
  const ord = P.cb2SanitizeOrder(curCb2().ordem), [it] = ord.splice(dePos, 1); ord.splice(paraPos, 0, it);
  setCb2Param('ordem', ord, { redrawEditor: false });
}
function toggleSaidaMono() {
  state.cb2GlobalFlags = state.cb2GlobalFlags ^ 1;
  ultimaEdicaoCb2 = Date.now();
  if (state.cb2Ativo && conectado()) {
    enviarVivo('cb2Global', state.cb2GlobalFlags);
    marcarNaoSalvo(true);
  }
  drawTop();
}
const tapTiempos = [];
function tapTempo() {
  const agora = Date.now();
  while (tapTiempos.length && agora - tapTiempos[0] > 2500) tapTiempos.shift();
  tapTiempos.push(agora);
  const c = curCb2();
  c.dlyFlags |= 2;
  if (tapTiempos.length >= 2) {
    let soma = 0;
    for (let i = 1; i < tapTiempos.length; i++) soma += tapTiempos[i] - tapTiempos[i - 1];
    const avg = soma / (tapTiempos.length - 1);
    const bpm = Math.max(40, Math.min(240, Math.round(60000 / avg)));
    setCb2Param('dlyBpm', bpm, { redrawEditor: true });
    toast(`Tap Tempo: ${bpm} BPM`);
  } else {
    setCb2Param('dlyFlags', c.dlyFlags, { redrawEditor: true });
  }
}
/* LIVE: edita o pedal na hora. PRESET: só mostra no firmware original. */
function setP(field, value) {
  if (!isPedal()) { toast(conectado() ? 'No PRESET o Studio só mostra os parâmetros. Para editar, ponha o pedal em LIVE.' : 'Conecte o pedal e ponha-o em LIVE para editar.', true); render(); return; }
  if (cur()[field] === value) return;
  const antes = BLOCKS.map((b) => b.on(cur())).join();
  cur()[field] = value; if (conectado()) enviarVivo(FIELDS.indexOf(field), value);
  const c = curCb2();
  if (field === 'type') c.ampType = value;
  else if (field === 'cabinet') c.cabSlot = value;
  else if (field === 'volume') c.presetVol = value;
  if (state.cb2Ativo && conectado()) enviarVivo('cb2Live', Array.from(P.encodeCb2Preset(c)));
  drawChain();
  if (BLOCKS.map((b) => b.on(cur())).join() !== antes) drawEditor(); else atualizarFino();
}
/* o pedal reaplica os valores do efeito quando o knob muda: relê só a caixa do ajuste fino (sem redesenhar o knob sendo girado) */
function atualizarFino() { const box = document.querySelector('#editor .fino'); if (box && ['mod', 'delay', 'reverb'].includes(state.block)) box.replaceWith(painelFino(state.block)); }
let naoSalvo = false;
function marcarNaoSalvo(v) { naoSalvo = v; atualizarBotaoSave(); }
/* IR (slot) com ajustes só na RAM; o preset guarda só o número do IR, por isso "Salvar no preset" grava esse também */
const irsSujos = () => irs.map((ir, i) => (ir && (ir.estado === 'ram' || ir.estado === 'erro') && ir.samples ? i : -1)).filter((i) => i >= 0);
function atualizarBotaoSave() { const b = $('#btnSave'); const s = naoSalvo || irsSujos().length;
  const dd = $('#dirtyDot'); if (dd) dd.hidden = !s;
  if (!b) return;
  b.textContent = s ? 'SAVE ●' : 'SAVE'; b.title = s ? 'Salvar no preset: há ajustes que estão só na memória do pedal (somem ao desligar).' : 'Salvar no preset (A, B ou C)'; }

/* ---------- gravação de setor (amp / IR) — fluxo validado no pedal ---------- */
async function lerSetor2x(tipo, n) { return ler2x(0, P.setorAlvo(tipo, n), P.SETOR, (tipo === 'amp' ? 'amp ' + n : 'IR ' + (n + 1))); }
async function gravarSetor(tipo, n, montar, desc, progresso = () => {}, semFrase = false, { confirmado = false, antes: lido = null, silencioso = false } = {}) {
  progresso = progresso || (() => {});
  const nome = tipo === 'amp' ? 'amp ' + n : 'IR ' + (n + 1), frase = 'GRAVAR ' + nome;
  const antes = lido || await lerSetor2x(tipo, n); const novo = Array.from(await montar(antes)); const { quadros } = P.quadrosSetor(tipo, n, novo);
  const mudam = novo.reduce((s, v, i) => s + (v !== antes[i] ? 1 : 0), 0);
  if (!mudam) { toast(nome + ': já está igual, nada a gravar.'); return false; }
  if (!confirmado && !await ask('Gravar ' + nome + ' no pedal', desc + `<ul><li>${mudam} de 4096 bytes mudam.</li><li>A cópia do setor atual é baixada antes.</li><li>Depois de gravar, relê 2x e confere.</li></ul>`, 'Gravar', semFrase ? undefined : frase)) { toast('Gravação cancelada. Nada foi enviado.'); return false; }
  if (!silencioso) baixar(`antes_${tipo}${tipo === 'ir' ? n + 1 : n}_${carimbo()}.bin`, Uint8Array.from(antes), 'application/octet-stream');
  if (tipo === 'ir') irs[n].backup = antes.slice();
  const agora = await ler(0, P.setorAlvo(tipo, n), P.SETOR); if (!igual(agora, antes)) throw new Error('O setor mudou desde a leitura; nada foi gravado.');
  const r0 = await xfer(quadros[0].frame, P.isAck, 30000); if (!P.ackOk(r0)) throw new Error('Apagar recusado.');
  for (let i = 1; i < quadros.length; i++) { const r = await xfer(quadros[i].frame, P.isAck, 10000); if (!P.ackOk(r)) throw new Error(quadros[i].desc + ' recusado.'); progresso(i / (quadros.length - 1) * 0.7); }
  const d1 = await ler(0, P.setorAlvo(tipo, n), P.SETOR); progresso(0.85); const d2 = await ler(0, P.setorAlvo(tipo, n), P.SETOR); progresso(1);
  if (!(igual(d1, novo) && igual(d2, novo))) throw new Error('As releituras NÃO batem.');
  if (tipo === 'amp') state.amps[n] = d1.slice(0, P.MAP.ampLen); else { state.irs[n] = d1.slice(0, P.MAP.irLen); baseDoPedal(irs[n], d1); }
  mon('info', null, nome + ': GRAVADO E CONFERIDO'); if (!silencioso) toast(nome + ' gravado e conferido (2 releituras iguais).'); return true;
}
async function obterUp() { if (state.up) return state.up; const r = await fetch('/firmware.up'); if (!r.ok) throw new Error('O servidor não entregou o firmware (.up).'); const up = new Uint8Array(await r.arrayBuffer()); if (String.fromCharCode(...up.slice(0, 6)) !== 'CONFIG') throw new Error('Arquivo não é um .up.'); state.up = up; return up; }
async function setorFabrica(tipo, n) { const up = await obterUp(), a = P.setorAlvo(tipo, n) + P.MAP.upOffset; return Array.from(up.slice(a, a + P.SETOR)); }
function escolherArquivo(accept) { return new Promise((res) => { const i = el('input', { type: 'file', accept }); i.onchange = async () => { const f = i.files[0]; res(f ? { nome: f.name, bytes: Array.from(new Uint8Array(await f.arrayBuffer())) } : null); }; i.click(); }); }

/* ---------- presets salvos (mem 5 @0, banco inteiro; conferido na RAM 2x e no registro da flash) ---------- */
async function lerSalvo() { const log = await ler2x(0, 0x72000, 0x1000, 'setor de presets'); for (let i = 63; i >= 0; i--) if (log[i * 64 + 0x3c] === 0x78 && log[i * 64 + 0x3d] === 0x56 && log[i * 64 + 0x3e] === 0x34 && log[i * 64 + 0x3f] === 0x12) return { idx: i, bytes: log.slice(i * 64, i * 64 + 48) }; return null; }
async function gravarBanco(img, titulo, desc, frase, { confirmado = false, avisarIgual = true } = {}) {
  const atual = await ler2x(5, 0, 48, 'presets'); P.conferirBanco(img); const salvo = await lerSalvo(); const ref = salvo ? salvo.bytes : atual;
  if (igual(ref, img) && igual(atual, img)) { if (avisarIgual) toast('Os presets já estão salvos assim no pedal. Nada foi gravado.'); return null; } /* null = já igual; false = cancelado */
  const mud = []; for (let s = 0; s < 3; s++) {
    for (let k = 0; k < 13; k++) if (ref[s * 16 + k] !== img[s * 16 + k]) mud.push(`${'ABC'[s]}.${FIELDS[k]}: ${ref[s * 16 + k]} → ${img[s * 16 + k]}`);
    if ([13, 14, 15].some((k) => ref[s * 16 + k] !== img[s * 16 + k])) mud.push(`${'ABC'[s]}.${img[s * 16] === 0 ? 'twin' : 'eq4'} (bytes 13-15): ${hex(ref.slice(s * 16 + 13, s * 16 + 16))} → ${hex(img.slice(s * 16 + 13, s * 16 + 16))}`);
  }
  if (!mud.length) mud.push('nenhuma em relação ao salvo (a memória de trabalho volta a ficar igual ao salvo)');
  if (!confirmado && !await ask(titulo, desc + `<ul>${mud.slice(0, 14).map((t) => `<li>${t}</li>`).join('')}${mud.length > 14 ? `<li>… e mais ${mud.length - 14}</li>` : ''}</ul><p style="margin-top:8px;color:var(--mute);font-size:13px">O pedal grava um registro novo no setor de presets (como o CubeSuite). A cópia dos presets atuais é baixada antes.</p>`, 'Gravar', frase)) { toast('Cancelado. Nada foi enviado.'); return false; }
  baixar(`presets_antes_${carimbo()}.json`, JSON.stringify({ format: 'cubebaby-bank', bytes: ref, ram: atual }), 'application/json');
  const r = await xfer(P.saveBankRequest(img), P.isAck, 5000); if (!P.ackOk(r)) throw new Error('Gravação dos presets recusada.');
  await new Promise((s) => setTimeout(s, 250));
  const b1 = await ler(5, 0, 48), b2 = await ler(5, 0, 48);
  if (!(igual(b1, img) && igual(b2, img))) throw new Error('A releitura dos presets não confere. Restaure com o arquivo presets_antes_….json.');
  const s2 = await lerSalvo(); if (!(s2 && igual(s2.bytes, img))) throw new Error('A memória confere, mas o registro da flash não. Não desligue; restaure com o arquivo baixado.');
  mon('info', null, `presets gravados: RAM 2x = novo; registro ${s2.idx} = novo`);
  for (let s = 0; s < 3; s++) state.presets[s] = fromBytes(img.slice(s * 16, s * 16 + 16), state.presets[s].name);
  return true;
}

/* ---------- knob (design) ---------- */
function knob({ label, min = 0, max, value, def, fmt = (v) => `${v} / ${max}`, color = 'var(--c)', step = 1, trimRingId = null, onChange, onDrag }) {
  const dial = el('div', { class: 'dial', role: 'slider', tabindex: 0, 'aria-label': label, 'aria-valuemin': min, 'aria-valuemax': max });
  const out = el('output', { title: 'Clique para digitar valor exato' }), box = el('div', { class: 'knob' }, dial, el('label', {}, label), out); let v = value;
  const pt = (a, r) => [40 + r * Math.sin(a * Math.PI / 180), 40 - r * Math.cos(a * Math.PI / 180)].map((n) => n.toFixed(2)).join(' ');
  const arc = (a, b, r = 35) => `M ${pt(a, r)} A ${r} ${r} 0 ${b - a > 180 ? 1 : 0} 1 ${pt(b, r)}`;
  const draw = () => { const a = -135 + 270 * (v - min) / ((max - min) || 1);
    const trimSvg = trimRingId ? `<path id="${trimRingId}" class="trim-ring" d="" style="stroke:var(--ok)"/>` : '';
    dial.innerHTML = `<svg viewBox="0 0 80 80">${trimSvg}<path d="${arc(-135, 135)}" class="k-track"/>${a > -134.5 ? `<path d="${arc(-135, a)}" class="k-value" style="stroke:${color}"/>` : ''}<circle cx="40" cy="40" r="26" class="k-cap"/><path d="M ${pt(a, 8)} L ${pt(a, 21)}" class="k-pointer"/></svg>`;
    out.textContent = fmt(v); dial.setAttribute('aria-valuenow', v); dial.setAttribute('aria-valuetext', fmt(v)); };
  const set = (n) => { n = Math.max(min, Math.min(max, Math.round(n / step) * step)); if (n !== v) { v = n; draw(); onChange(v); } };
  let drag = null;
  dial.onpointerdown = (e) => { e.preventDefault(); dial.focus(); dial.setPointerCapture?.(e.pointerId); drag = { y: e.clientY, x: e.clientX, v }; onDrag?.(true); };
  dial.onpointermove = (e) => { if (drag) { const fine = e.shiftKey || Math.abs(e.clientX - drag.x) > 36; set(drag.v + (drag.y - e.clientY) / (fine ? 600 : 170) * (max - min)); } };
  dial.onpointerup = dial.onpointercancel = () => { drag = null; onDrag?.(false); };
  let tap = 0; dial.addEventListener('pointerup', (e) => { if (e.pointerType === 'touch') { const n = Date.now(); if (n - tap < 300) set(def); tap = n; } });
  dial.ondblclick = () => set(def);
  dial.onwheel = (e) => { if (document.activeElement === dial) { e.preventDefault(); set(v - Math.sign(e.deltaY) * step); } };
  dial.onkeydown = (e) => { const d = { ArrowUp: step, ArrowRight: step, ArrowDown: -step, ArrowLeft: -step, PageUp: step * 5, PageDown: -step * 5 }[e.key]; if (d) { e.preventDefault(); set(v + d); } else if (e.key === 'Home') { e.preventDefault(); set(min); } else if (e.key === 'End') { e.preventDefault(); set(max); } };
  out.onclick = () => {
    const inp = el('input', { type: 'number', min, max, step, value: v, class: 'knob-inp' });
    out.replaceWith(inp); inp.focus(); inp.select?.();
    const done = () => { const nv = Number(inp.value); if (Number.isFinite(nv)) set(nv); inp.replaceWith(out); draw(); };
    inp.onblur = done;
    inp.onkeydown = (ev) => { if (ev.key === 'Enter') done(); if (ev.key === 'Escape') { inp.replaceWith(out); draw(); } };
  };
  dial._syncValue = (n) => { n = Math.max(min, Math.min(max, Math.round(n / step) * step)); if (n !== v) { v = n; draw(); } };
  draw(); return box;
}
const pct = (v, m) => Math.round(v / m * 100) + '%';
const pk = (field, label, def, fmt) => knob({ label, max: MAX[field], value: cur()[field], def, fmt: fmt || ((v) => pct(v, MAX[field])), onChange: (v) => setP(field, v) });
/* modulação (byte 8): 0-6 chorus, 7-8 desligado, 9-15 phaser; intensidade = distância do meio (VERIFICADO de ouvido) */
const modLado = (v) => v <= 6 ? 'chorus' : v >= 9 ? 'phaser' : 'off';
const modIntens = (v) => v <= 6 ? 7 - v : v >= 9 ? v - 8 : 0;
const modText = (v) => modLado(v) === 'off' ? 'Desligado' : `${modLado(v) === 'chorus' ? 'Chorus' : 'Phaser'} ${pct(modIntens(v), 7)}`;
const msDelay = (t) => Math.round((2400 + 450 * t) / 48) + ' ms'; /* 2400 + 450 × passo amostras (código); ms supondo 48 kHz */

/* ---------- master (MV01 editável no firmware novo; espelho do knob físico no original) ---------- */
const MASTER_TITLE_PADRAO = 'Volume geral = knob de volume físico do pedal (vale para todos os amps). Multiplica o volume do preset (abaixo de 4% o pedal fica mudo). Acompanha o pedal; só pode ser girado no pedal.';
let masterModoRenderizado = null;
function atualizarTitleMaster() {
  const box = $('#masterKnob'); if (!box) return;
  const conn = conectado(), ctrl = conn && state.masterCtrl?.suportado ? state.masterCtrl : null;
  if (!ctrl) { box.title = MASTER_TITLE_PADRAO; return; }
  const v = Number.isInteger(ctrl.valor) ? ctrl.valor : 127;
  const m = state.pedal ? state.pedal.master : null;
  const studioTxt = v === 0 ? 'mudo' : pct(v, 127);
  const fisicoTxt = m == null ? '—' : (m < 5 ? 'mudo' : pct(m, 127));
  let t = `Volume geral (Studio): ${studioTxt}. Knob físico no pedal: ${fisicoTxt}.`;
  if (state.pedal?.modo === 1 && m != null && m < 5 && v > 0) t += ' Aviso: no modo PRESET o knob físico no pedal está mudo (< 4%).';
  box.title = t;
}
function desenharMaster() {
  const box = $('#masterKnob'); if (!box) return;
  const conn = conectado(), ctrl = conn && state.masterCtrl?.suportado ? state.masterCtrl : null;
  const m = state.pedal && conn ? state.pedal.master : null;
  const modoMaster = !conn ? 'off' : (ctrl ? 'ctrl' : 'fisico');
  box.classList.toggle('mestre', !ctrl);
  atualizarTitleMaster();
  const dialAtual = box.querySelector('.dial');
  const editandoMaster = Date.now() - ultimaEdicaoMaster < 1500 || vivoRodando || masterEmArraste;
  const temFoco = Boolean(dialAtual && (dialAtual === document.activeElement || box.contains?.(document.activeElement)));
  if (dialAtual && masterModoRenderizado === modoMaster && (masterEmArraste || (ctrl && editandoMaster) || temFoco)) {
    if (!masterEmArraste && !(ctrl && editandoMaster)) {
      const alvo = ctrl ? (Number.isInteger(ctrl.valor) ? ctrl.valor : 127) : (m ?? 0);
      dialAtual._syncValue?.(alvo);
    }
    return;
  }
  masterModoRenderizado = modoMaster;
  if (ctrl) {
    const val = Number.isInteger(ctrl.valor) ? ctrl.valor : 127;
    box.replaceChildren(knob({
      label: 'Volume geral', max: 127, value: val, def: 127, color: 'var(--ink)',
      fmt: (v) => (v === 0 ? 'mudo' : pct(v, 127)),
      onDrag: (ativo) => { masterEmArraste = ativo; },
      onChange: (v) => {
        if (!state.masterCtrl) return;
        state.masterCtrl.valor = v;
        ultimaEdicaoMaster = Date.now();
        if (conectado()) enviarVivo('master', v);
        const mf = state.pedal ? state.pedal.master : null;
        if (mf != null && mf >= 5) avisouMasterFisicoMudo = false;
        else if (state.pedal?.modo === 1 && mf != null && mf < 5 && v > 0 && !avisouMasterFisicoMudo) {
          avisouMasterFisicoMudo = true;
          toast('No modo PRESET, o knob físico Master no pedal está mudo (< 4%). Aumente-o no pedal para ouvir.');
        }
        atualizarTitleMaster();
      }
    }));
    return;
  }
  box.replaceChildren(knob({
    label: 'Volume geral', max: 127, value: m ?? 0, def: m ?? 0, color: 'var(--ink)',
    fmt: (v) => !(state.pedal && conectado()) ? '—' : (v < 5 ? 'mudo' : pct(v, 127)),
    onChange: () => {
      const mf = state.pedal && conectado() ? state.pedal.master : null;
      toast(mf == null ? 'Conecte o pedal para ver o Master.' : 'O Master é o knob físico do pedal: gire no pedal e este knob acompanha. (Controlar pelo Studio exige o firmware novo.)', true);
      desenharMaster();
    }
  }));
}

/* ---------- cadeia de sinal ---------- */
const CB2_ID = ['amp', 'cab', 'mod', 'delay', 'reverb'];
const CB2_IDX = { amp: 0, cab: 1, mod: 2, delay: 3, reverb: 4 };
const usaCb2Ui = () => state.cb2Ativo || !conectado();
const cb2On = (id, cb2) => {
  const idx = CB2_IDX[id];
  if (!(cb2.ativos & (1 << idx))) return false;
  if (id === 'cab' && cb2.cabSlot === 0) return false;
  return true;
};
const BLOCKS = [
  { id: 'amp', name: 'AMP / Drive', c: 'var(--amp)',
    sub: (p, cb2) => usaCb2Ui() ? (cb2On('amp', cb2) ? `${cb2.ampType + 1}. ${AMPS[cb2.ampType][0]}` : 'Desligado') : (p.toneSection ? `${p.type + 1}. ${AMPS[p.type][0]}` : 'Desligado'),
    on: (p, cb2) => usaCb2Ui() ? cb2On('amp', cb2) : p.toneSection === 1 },
  { id: 'cab', name: 'IR CAB', c: 'var(--cab)',
    sub: (p, cb2) => usaCb2Ui() ? (cb2On('cab', cb2) ? `${cb2.cabSlot}. ${state.slotNames[cb2.cabSlot - 1]}` : 'Desligado') : (p.cabinet ? `${p.cabinet}. ${state.slotNames[p.cabinet - 1]}` : 'Desligado'),
    on: (p, cb2) => usaCb2Ui() ? cb2On('cab', cb2) : p.cabinet > 0 },
  { id: 'mod', name: 'MOD', c: 'var(--mod)',
    sub: (p, cb2) => usaCb2Ui() ? (cb2On('mod', cb2) ? `${P.CB2_MOD_TIPOS[cb2.modTipo]} · ${cb2.modFlags & 1 ? 'Estéreo' : 'Mono'}` : 'Desligado') : modText(p.modulation),
    on: (p, cb2) => usaCb2Ui() ? cb2On('mod', cb2) : (p.modulation < 7 || p.modulation > 8) },
  { id: 'delay', name: 'DELAY', c: 'var(--dly)',
    sub: (p, cb2) => usaCb2Ui() ? (cb2On('delay', cb2) ? `${P.CB2_DLY_TIPOS[cb2.dlyTipo]} · ${P.cb2DelayEffectiveMs(cb2).ms} ms${cb2.dlyFlags & 1 ? ' · PP' : ''}` : 'Desligado') : (p.mix ? `${msDelay(p.time)} · mix ${pct(p.mix, MAX.mix)}` : 'Desligado'),
    on: (p, cb2) => usaCb2Ui() ? cb2On('delay', cb2) : p.mix > 0 },
  { id: 'reverb', name: 'REVERB', c: 'var(--rev)',
    sub: (p, cb2) => usaCb2Ui() ? (cb2On('reverb', cb2) ? `${P.CB2_REV_TIPOS[cb2.revTipo]} · ${cb2.revFlags & 1 ? 'Estéreo' : 'Mono'}` : 'Desligado') : (p.reverb ? `Nível ${pct(p.reverb, MAX.reverb)}` : 'Desligado'),
    on: (p, cb2) => usaCb2Ui() ? cb2On('reverb', cb2) : p.reverb > 0 }];
const blockById = (id) => BLOCKS.find((b) => b.id === id);

function toggleCb2Bloco(id) {
  const cb2 = curCb2(), idx = CB2_IDX[id], bit = 1 << idx;
  if (id === 'cab') {
    const ativo = cb2On('cab', cb2);
    if (ativo) { cb2.ativos &= ~bit; }
    else { cb2.ativos |= bit; if (!cb2.cabSlot) cb2.cabSlot = state.irSel + 1; }
  } else {
    cb2.ativos ^= bit;
  }
  setCb2Param('ativos', cb2.ativos, { redrawEditor: true });
}
function toggle(id) {
  if (usaCb2Ui()) {
    toggleCb2Bloco(id);
    if (isPedal() && conectado()) {
      const p = cur(), cb2 = curCb2();
      if (id === 'amp') enviarVivo(12, cb2On('amp', cb2) ? 1 : 0);
      else if (id === 'cab') enviarVivo(9, cb2On('cab', cb2) ? cb2.cabSlot : 0);
    }
    render();
    return;
  }
  const p = cur();
  if (id === 'amp') setP('toneSection', p.toneSection ? 0 : 1);
  else { const [f, off, fb] = { mod: ['modulation', 8, 3], delay: ['mix', 0, 30], reverb: ['reverb', 0, 5], cab: ['cabinet', 0, state.irSel + 1] }[id];
    if (blockById(id).on(p, curCb2())) { parked[pidx()][f] = p[f]; setP(f, off); } else setP(f, parked[pidx()][f] ?? fb); }
  render();
}
const rng = (n, f) => Array.from({ length: n }, (_, i) => f(i)).join('');
const gdial = (x, y, r, a) => `<circle cx="${x}" cy="${y}" r="${r}" class="g-knob"/><path d="M${x} ${y}l${(r * Math.sin(a)).toFixed(1)} ${(-r * Math.cos(a)).toFixed(1)}" class="g-mark"/>`;
const MOTIF = { mod: '<path d="M20 63q7-11 14 0t14 0t14 0"/>', delay: [0, 1, 2, 3].map((i) => `<path d="M${24 + i * 10} ${55 + i * 2}v${16 - i * 4}"/>`).join(''), reverb: [4, 9, 14].map((r) => `<path d="M${41 - r} 69a${r} ${r} 0 0 1 ${r * 2} 0"/>`).join('') };
function gear(id, p, cb2) {
  const t = usaCb2Ui() ? cb2.ampType : p.type;
  const cab = usaCb2Ui() ? (cb2On('cab', cb2) ? cb2.cabSlot : 0) : p.cabinet;
  if (id === 'amp') return `<svg viewBox="0 0 150 116"><path d="M55 16v-6q0-4 4-4h32q4 0 4 4v6" class="g-handle"/><rect x="4" y="14" width="142" height="96" rx="8" class="g-shell"/><rect x="11" y="21" width="128" height="30" rx="3" class="g-paint"/>${rng(4, (i) => gdial(27 + i * 22, 36, 7, -1.8 + i * 1.1))}<circle cx="122" cy="36" r="4" class="g-lamp"/><rect x="11" y="57" width="128" height="46" rx="3" class="g-cloth"/>${rng(21, (i) => `<path d="M${14 + i * 6} 59v42" class="g-weave"/>`)}<rect x="45" y="71" width="60" height="17" rx="3" class="g-badge"/><text x="75" y="83.5" class="g-text">TYPE ${t + 1}</text><path d="M18 110v4M132 110v4" class="g-handle"/></svg>`;
  if (id === 'cab') return `<svg viewBox="0 0 110 116"><rect x="4" y="8" width="102" height="102" rx="8" class="g-shell"/><rect x="11" y="15" width="88" height="88" rx="4" class="g-cloth"/>${[[33, 37], [77, 37], [33, 81], [77, 81]].map(([x, y]) => `<circle cx="${x}" cy="${y}" r="18" class="g-cone"/><circle cx="${x}" cy="${y}" r="12" class="g-ring"/><circle cx="${x}" cy="${y}" r="5" class="g-paint"/>`).join('')}<rect x="44" y="50" width="22" height="18" rx="3" class="g-badge"/><text x="55" y="63" class="g-text">${cab || 'off'}</text><path d="M18 110v4M92 110v4" class="g-handle"/></svg>`;
  return `<svg viewBox="0 0 82 116"><path d="M0 62h6M76 62h6" class="g-handle"/><rect x="6" y="4" width="70" height="108" rx="9" class="g-paint g-edge"/><rect x="10" y="8" width="62" height="100" rx="6" class="g-bevel"/>${gdial(23, 25, 8, -1.2)}${gdial(41, 33, 8, .3)}${gdial(59, 25, 8, 1.4)}<rect x="15" y="48" width="52" height="30" rx="4" class="g-badge"/><g class="g-motif">${MOTIF[id]}</g><circle cx="41" cy="95" r="12" class="g-metal"/></svg>`;
}
function openBlock(id) { state.block = id; const cab = usaCb2Ui() ? curCb2().cabSlot : cur().cabinet; if (id === 'cab' && cab) state.irSel = cab - 1; }
function art(id, p, cb2) { const n = el('span', { class: 'art', 'aria-hidden': 'true' }); n.innerHTML = gear(id, p, cb2); return n; }
let dragSrcPos = -1;
