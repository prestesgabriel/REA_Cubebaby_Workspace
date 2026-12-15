function openMenu(open) { $('#cfgMenu').hidden = !open; $('#btnMenu').setAttribute('aria-expanded', String(open)); }
$('#btnMenu').onclick = () => openMenu($('#cfgMenu').hidden);
document.addEventListener('pointerdown', (e) => { if (!e.target.closest('.cfg')) openMenu(false); });
document.addEventListener('keydown', (e) => { if (e.key === 'Escape' && !$('#cfgMenu').hidden) { openMenu(false); $('#btnMenu').focus(); } });
$('.cfg').addEventListener('focusout', (e) => { if (e.relatedTarget && !e.relatedTarget.closest('.cfg')) openMenu(false); });
$('#cfgMenu').addEventListener('click', (e) => { if (e.target.closest('button')) openMenu(false); });
$('#btnBackup').onclick = () => { if (!bankBackup) return; baixar(`presets_backup_${carimbo()}.json`, JSON.stringify({ format: 'cubebaby-bank', bytes: bankBackup }), 'application/json'); toast('Backup dos 3 presets baixado.'); };

$('#btnRestore').onclick = () => { if (!precisaPedal() || !bankBackup) return; busy(async () => { if (await gravarBanco(bankBackup.slice(), 'Voltar ao estado da conexão', 'Regrava os 3 presets que estavam salvos no pedal quando ele foi conectado:', 'GRAVAR presets')) { render(); toast('Presets restaurados e conferidos.'); } }); };
$('#btnFactory').onclick = () => { if (!precisaPedal()) return; if (fundo) return toast('Aguarde o fim da leitura dos amps e IRs (veja ao lado de "Conectado").', true); busy(restaurarFabrica); };

function exportarBancoJson() {
  const obj = {
    format: 'cubebaby-plus-200-bank',
    version: 2,
    globalFlags: state.cb2GlobalFlags & 1,
    live: { ...state.cb2Live, ordem: P.cb2SanitizeOrder(state.cb2Live.ordem) },
    banco: state.cb2Banco.map((p) => ({ ...p, ordem: P.cb2SanitizeOrder(p.ordem) })),
    slotNames: state.slotNames.slice(),
  };
  if (typeof URL !== 'undefined' && typeof URL.createObjectURL === 'function') {
    baixar(`banco_cb2_${carimbo()}.json`, JSON.stringify(obj, null, 2), 'application/json');
  }
  return obj;
}
function importarBancoJson(data) {
  const obj = typeof data === 'string' ? JSON.parse(data) : data;
  if (!obj || obj.format !== 'cubebaby-plus-200-bank' || !Array.isArray(obj.banco) || obj.banco.length !== 3) {
    throw new Error('Arquivo JSON inválido (esperado formato cubebaby-plus-200-bank com 3 presets).');
  }
  state.cb2GlobalFlags = Number(obj.globalFlags || 0) & 1;
  state.cb2Banco = obj.banco.map((p, s) => {
    const d = P.decodeCb2Preset(P.encodeCb2Preset(p));
    if (!d.nome) d.nome = 'Preset ' + 'ABC'[s];
    return d;
  });
  if (obj.live) state.cb2Live = P.decodeCb2Preset(P.encodeCb2Preset(obj.live));
  if (Array.isArray(obj.slotNames)) obj.slotNames.slice(0, 8).forEach((n, i) => { state.slotNames[i] = String(n).slice(0, 40); });
  for (let s = 0; s < 3; s++) {
    sincronizarLegadoCb2(state.cb2Banco[s], state.presets[s]);
    state.presets[s].name = state.cb2Banco[s].nome || state.presets[s].name;
  }
  if (state.pedalLive) sincronizarLegadoCb2(state.cb2Live, state.pedalLive);
  if (state.cb2Ativo && conectado()) {
    const gf = state.cb2GlobalFlags, bCopy = state.cb2Banco.map((p) => Array.from(P.encodeCb2Preset(p))), lCopy = Array.from(P.encodeCb2Preset(state.cb2Live));
    run(async () => {
      await xferVivo(P.cb2WriteGlobalRequest(gf));
      for (let s = 0; s < 3; s++) await xferVivo(P.cb2WriteBancoRequest(s, bCopy[s]));
      if (isPedal()) await xferVivo(P.cb2WriteLiveRequest(lCopy));
    }).catch(fail);
  }
  marcarNaoSalvo(true); persist(); render();
  return obj;
}

const btnSaidaMono = $('#btnSaidaMono');
if (btnSaidaMono) btnSaidaMono.onclick = () => toggleSaidaMono();
const btnExportJson = $('#btnExportJson');
if (btnExportJson) btnExportJson.onclick = () => { exportarBancoJson(); toast('Banco CB2 exportado (.json).'); };
const btnImportJson = $('#btnImportJson');
if (btnImportJson) btnImportJson.onclick = async () => {
  try {
    const arq = await escolherArquivo('.json,application/json'); if (!arq) return;
    importarBancoJson(new TextDecoder().decode(Uint8Array.from(arq.bytes)));
    toast('Banco CB2 importado. Use "SAVE" para gravar no pedal.');
  } catch (e) { fail(e); }
};

/* ---------- Audição estéreo offline (Web Audio 48 kHz + simulador-v2.js) ---------- */
const btnPreview = $('#btnPreview'), previewDlg = $('#previewDlg');
if (btnPreview && previewDlg) {
  const prev = { ctx: null, src: null, wav: null, nome: 'Riff interno', dry: false, raf: 0 };
  const prevStop = () => {
    if (prev.raf) { cancelAnimationFrame(prev.raf); prev.raf = 0; }
    prevPlaying = false;
    try { prev.src?.stop(); } catch (e) {}
    prev.src = null;
    atualizarVu();
  };
  const updPrevInfo = (res) => {
    const pL = res ? Math.min(100, Math.round(res.peakL * 100)) : 0;
    const pR = res ? Math.min(100, Math.round(res.peakR * 100)) : 0;
    if ($('#prevBarL')) $('#prevBarL').style.width = pL + '%';
    if ($('#prevBarR')) $('#prevBarR').style.width = pR + '%';
    if ($('#prevValL')) $('#prevValL').textContent = pL + '%';
    if ($('#prevValR')) $('#prevValR').textContent = pR + '%';
    if ($('#prevInfo')) $('#prevInfo').textContent = !res ? 'Pronto para simular a cadeia livre em 48 kHz.'
      : (prev.dry ? 'Bypass seco (sinal mono idêntico em L e R).'
        : `Renderizado em ${res.isStereo ? 'Estéreo (L/R)' : 'Mono'}${res.stereoAntesMono ? ' · bloco estéreo antes de Amp/IR foi somado em (L+R)/2.' : '.'}`);
  };
  btnPreview.onclick = () => { updPrevInfo(null); previewDlg.showModal(); };
  if ($('#prevFechar')) $('#prevFechar').onclick = () => { prevStop(); previewDlg.close(); };
  previewDlg.oncancel = () => prevStop();
  if ($('#prevDry')) $('#prevDry').onclick = () => { prev.dry = !prev.dry; $('#prevDry').setAttribute('aria-pressed', String(prev.dry)); };
  if ($('#prevWavInput')) $('#prevWavInput').onchange = async (ev) => {
    const f = ev.target.files?.[0]; if (!f) return;
    try {
      const w = readWav(await f.arrayBuffer());
      const x = await to48k(w.samples, w.rate);
      prev.wav = x.subarray(0, Math.min(x.length, 48000 * 6));
      prev.nome = f.name;
      if ($('#prevSrcTxt')) $('#prevSrcTxt').textContent = `${f.name} (${(prev.wav.length / 48000).toFixed(1)} s)`;
    } catch (e) { fail(e); }
  };
  if ($('#prevPlay')) $('#prevPlay').onclick = async () => {
    try {
      if (!SimV2) throw new Error('Simulador v2 não carregado.');
      prevStop();
      const entrada = prev.wav || SimV2.gerarRiffTeste(2.4, 48000);
      let res;
      if (prev.dry) {
        const pkDry = entrada.reduce((m, s) => Math.max(m, Math.abs(s)), 0);
        res = { L: entrada, R: entrada, peakL: pkDry, peakR: pkDry, stereoAntesMono: false, isStereo: false };
      } else {
        res = SimV2.processar(entrada, curCb2(), { amps: state.amps, irs: state.irs, up: state.up }, {
          saidaMono: Boolean(state.cb2GlobalFlags & 1),
          master: state.masterCtrl?.suportado ? state.masterCtrl.valor : 127,
        });
      }
      updPrevInfo(res);
      const Ctx = window.AudioContext || window.webkitAudioContext;
      if (!Ctx) return toast('Simulação calculada; Web Audio API indisponível neste ambiente.', true);
      if (!prev.ctx) prev.ctx = new Ctx({ sampleRate: 48000 });
      if (prev.ctx.state === 'suspended') await prev.ctx.resume();
      const buf = prev.ctx.createBuffer(2, res.L.length, 48000);
      buf.copyToChannel(res.L, 0);
      buf.copyToChannel(res.R, 1);
      const src = prev.ctx.createBufferSource();
      src.buffer = buf; src.connect(prev.ctx.destination);
      const t0 = prev.ctx.currentTime;
      prevPlaying = true;
      src.onended = () => { if (prev.src === src) prevStop(); };
      src.start();
      prev.src = src;
      const anim = () => {
        if (!prevPlaying || prev.src !== src) return;
        const idx = Math.floor((prev.ctx.currentTime - t0) * 48000);
        if (idx >= res.L.length) { prevStop(); return; }
        const fim = Math.min(res.L.length, idx + 1024);
        let pIn = 0, pL = 0, pR = 0;
        for (let i = Math.max(0, idx); i < fim; i++) {
          const ai = Math.abs(entrada[i] || 0), al = Math.abs(res.L[i]), ar = Math.abs(res.R[i]);
          if (ai > pIn) pIn = ai; if (al > pL) pL = al; if (ar > pR) pR = ar;
        }
        atualizarVu({ inPeak: pIn, outL: pL, outR: pR, inClip: pIn >= 0.98, outLClip: pL >= 0.98, outRClip: pR >= 0.98 });
        if ($('#prevBarL')) $('#prevBarL').style.width = Math.min(100, Math.round(pL * 100)) + '%';
        if ($('#prevBarR')) $('#prevBarR').style.width = Math.min(100, Math.round(pR * 100)) + '%';
        prev.raf = requestAnimationFrame(anim);
      };
      if (typeof requestAnimationFrame === 'function') prev.raf = requestAnimationFrame(anim);
    } catch (e) { fail(e); }
  };
}

/* ---------- Firmware do pedal (modo C) — pela ponte do servidor local, que roda o cube-rom.ps1 validado ---------- */
const fw = { token: null, patches: [], rodando: false };
async function fwApi(nome, corpo) {
  if (!fw.token) { const r = await fetch('/api/firmware/token'); if (!r.ok) throw new Error('o servidor do Studio não tem a ponte do firmware (atualize o servidor.js)'); fw.token = (await r.json()).token; }
  const r = await fetch('/api/firmware/' + nome, { method: 'POST', headers: { 'Content-Type': 'application/json', 'X-Studio-Token': fw.token }, body: JSON.stringify(corpo || {}) });
  return r.json();
}
function fwLog(titulo, texto) { const l = $('#fwLog'); l.textContent = (l.textContent ? l.textContent + '\n\n' : '') + `[${new Date().toLocaleTimeString('pt-BR')}] ${titulo}\n${texto || ''}`.trim(); l.scrollTop = l.scrollHeight; }
function fwTravar(sim) { fw.rodando = sim; ['#fwStatus', '#fwBackup', '#fwPlano', '#fwGravar', '#fwVoltar', '#fwPatch'].forEach((s) => { $(s).disabled = sim || (s !== '#fwStatus' && s !== '#fwBackup' && !fw.patches.length); });
  ['#fwFabPlano', '#fwFabCodigo', '#fwFabSetor0', '#fwFabForcar'].forEach((s) => { $(s).disabled = sim; }); $('#fwFechar').disabled = sim; }
async function fwRodar(titulo, nome, corpo) {
  if (fw.rodando) return null; fwTravar(true); fwLog(titulo + '…');
  try { const r = await fwApi(nome, corpo); fwLog(titulo + (r.ok ? ': OK' : ': NÃO concluído'), r.saida || ''); return r; }
  catch (e) { fwLog(titulo + ': erro', e.message); return null; } finally { fwTravar(false); }
}
const fwPatchSel = () => fw.patches.find((p) => p.nome === $('#fwPatch').value);
async function fwCarregar() {
  try { const r = await fwApi('patches'); fw.patches = r.patches || []; } catch (e) { fw.patches = []; fwLog('Lista de patches: erro', e.message); }
  const s = $('#fwPatch'); s.innerHTML = ''; if (!fw.patches.length) s.append(el('option', { value: '' }, 'nenhum patch em firmware-novo\\saidas'));
  fw.patches.forEach((p) => s.append(el('option', { value: p.nome }, `${p.nome} (${p.sha8})`))); fwMostrarRel(); fwTravar(false);
}
function fwMostrarRel() { const p = fwPatchSel(); $('#fwRel').textContent = p ? p.relatorio : ''; }
$('#fwPatch').onchange = fwMostrarRel;
$('#btnFirmware').onclick = () => { $('#fwDlg').showModal(); fwCarregar(); };
$('#fwFechar').onclick = () => { if (!fw.rodando) $('#fwDlg').close(); };
$('#fwDlg').oncancel = (e) => { if (fw.rodando) e.preventDefault(); };
$('#fwStatus').onclick = async () => { const r = await fwRodar('Verificar pedal', 'status'); const t = $('#fwStatusTxt');
  if (r && r.ok) { t.textContent = 'pedal no modo de gravação (SMTLINK DEVICE)'; t.className = 'fwst ok'; } else { t.textContent = 'modo de gravação não encontrado: ligue o pedal segurando o C'; t.className = 'fwst bad'; } };
$('#fwBackup').onclick = () => fwRodar('Backup completo (2 leituras)', 'backup');
$('#fwPlano').onclick = () => { const p = fwPatchSel(); if (p) fwRodar('Plano do patch ' + p.nome, 'plano', { patch: p.nome }); };
$('#fwGravar').onclick = async () => { const p = fwPatchSel(); if (!p || fw.rodando) return; const frase = 'GRAVAR PATCH ' + p.sha8;
  if (!await ask('Gravar patch no pedal', `<p>Patch <b>${p.nome}</b>. A ferramenta confere de novo o firmware, grava o código novo e por último o setor do gancho, relê cada setor 2x e a área de código inteira 2x.</p><ul><li>Faça o backup completo antes.</li><li>Se algo falhar, use "Voltar ao de fábrica" (o modo C continua disponível).</li><li>Não desligue o pedal durante a gravação.</li></ul>`, 'Gravar', frase)) return;
  fwRodar('Gravar patch ' + p.nome, 'gravar', { patch: p.nome, frase }); };
$('#fwFabPlano').onclick = () => fwRodar('Plano da restauração de fábrica', 'restaurar', { parte: 'codigo', forcar: $('#fwFabForcar').checked });
$('#fwFabCodigo').onclick = async () => { if (fw.rodando) return; const forcar = $('#fwFabForcar').checked, frase = 'RESTAURAR CODIGO DE FABRICA';
  if (!await ask('Restaurar área de código de fábrica', `<p>Regrava a área de código (flash 0x1000-0x5FFFF, 95 setores) com o firmware original A${forcar ? ', <b>inclusive os setores que já estão iguais (ensaio)</b>' : '; os setores já iguais são só lidos 2x'}.</p><ul><li>Faça o backup completo antes.</li><li>Não desligue o pedal durante a gravação; se for interrompida, rode de novo (o modo C continua disponível).</li><li>No fim, a área 0x0-0x60000 é lida 2x e comparada com o original.</li></ul>`, 'Restaurar', frase)) return;
  fwRodar('Restaurar área de código de fábrica' + (forcar ? ' (ensaio)' : ''), 'restaurar', { parte: 'codigo', forcar, frase }); };
$('#fwFabSetor0').onclick = async () => { if (fw.rodando) return; const forcar = $('#fwFabForcar').checked, frase = 'GRAVAR SETOR 0 DE FABRICA';
  if (!await ask('Regravar o setor 0 (cabeçalho e boot)', `<p>Regrava só o setor 0 da flash com o original A${forcar ? ' (mesmo se já estiver igual: ensaio)' : ' (se já estiver igual, nada é gravado)'}.</p><ul><li>É o setor mais sensível: se a gravação for interrompida, o pedal não liga normal até ser regravado pelo modo C (ligar segurando C).</li><li>Faça o backup completo antes.</li></ul>`, 'Regravar', frase)) return;
  fwRodar('Regravar setor 0 de fábrica' + (forcar ? ' (ensaio)' : ''), 'restaurar', { parte: 'setor0', forcar, frase }); };
$('#fwVoltar').onclick = async () => { const p = fwPatchSel(); if (!p || fw.rodando) return; const frase = 'VOLTAR FABRICA ' + p.sha8;
  if (!await ask('Voltar ao firmware de fábrica', `<p>Regrava os setores do patch <b>${p.nome}</b> com o conteúdo original do firmware A (setor do gancho primeiro), relendo cada um 2x.</p>`, 'Voltar', frase)) return;
  fwRodar('Voltar ao de fábrica (' + p.nome + ')', 'voltar', { patch: p.nome, frase }); };

/* ---------- Stage View, Undo, Escala e Atalhos (Rodada 1) ---------- */
let stageLocked = false, uiScale = 100;
function desenharStageGrid() {
  const sg = $('#stageGrid'); if (!sg) return;
  const cards = [0, 1, 2].map((i) => {
    const ativo = !isPedal() && state.slot === i;
    const nome = usaCb2Ui() ? (state.cb2Banco[i]?.nome || state.presets[i].name) : state.presets[i].name;
    return el('button', {
      type: 'button', class: 'stage-btn', role: 'radio', 'aria-checked': String(ativo),
      disabled: stageLocked,
      onclick: () => { if (stageLocked) return; state.mode = 'preset'; state.slot = i; const cab = usaCb2Ui() ? curCb2().cabSlot : cur().cabinet; if (cab) state.irSel = cab - 1; render(); }
    }, el('strong', {}, 'PRESET ' + 'ABC'[i]), el('span', {}, nome || ('Slot ' + 'ABC'[i])));
  });
  sg.replaceChildren(...cards);
}
function setUiScale(v) {
  uiScale = Math.max(75, Math.min(150, v));
  if (document.body && document.body.style) document.body.style.zoom = uiScale === 100 ? '' : (uiScale + '%');
  const sv = $('#scaleVal'); if (sv) sv.textContent = uiScale + '%';
}
if ($('#btnUndo')) $('#btnUndo').onclick = () => doCb2Undo();
if ($('#btnDspPop')) $('#btnDspPop').onclick = (e) => {
  e.stopPropagation();
  const p = $('#dspPop'); if (!p) return;
  p.hidden = !p.hidden;
  if (!p.hidden) atualizarDspMeter();
};
if ($('#chkBigKnobs')) $('#chkBigKnobs').onchange = (e) => {
  if (document.body && document.body.classList) document.body.classList.toggle('big-knobs', !!e.target.checked);
};
if ($('#btnScaleDown')) $('#btnScaleDown').onclick = () => setUiScale(uiScale - 10);
if ($('#btnScaleUp')) $('#btnScaleUp').onclick = () => setUiScale(uiScale + 10);
if ($('#btnBoardTap')) $('#btnBoardTap').onclick = () => {
  tapTempo();
  const dot = $('#tapPulse');
  if (dot && dot.classList) { dot.classList.remove('beat'); void dot.offsetWidth; dot.classList.add('beat'); }
};
if ($('#btnStage')) $('#btnStage').onclick = () => {
  const sm = $('#stageModal'); if (!sm) return;
  sm.hidden = false;
  desenharStageGrid();
};
if ($('#btnStageLock')) $('#btnStageLock').onclick = () => {
  stageLocked = !stageLocked;
  const b = $('#btnStageLock'); if (b) b.textContent = stageLocked ? 'Destravar' : 'Travar';
  const c = $('#btnStageClose'); if (c) c.disabled = stageLocked;
  desenharStageGrid();
};
if ($('#btnStageClose')) $('#btnStageClose').onclick = () => {
  if (stageLocked) return;
  const sm = $('#stageModal'); if (sm) sm.hidden = true;
};
if (typeof document !== 'undefined' && document.addEventListener) {
  document.addEventListener('click', (e) => {
    const p = $('#dspPop'), btn = $('#btnDspPop');
    if (p && !p.hidden && btn && !p.contains(e.target) && !btn.contains(e.target)) p.hidden = true;
  });
  document.addEventListener('keydown', (e) => {
    const tag = e.target && e.target.tagName;
    if (tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT') return;
    if ((e.ctrlKey || e.metaKey) && (e.key === 'z' || e.key === 'Z')) { e.preventDefault(); doCb2Undo(); return; }
    if ((e.ctrlKey || e.metaKey) && (e.key === '=' || e.key === '+')) { e.preventDefault(); setUiScale(uiScale + 10); return; }
    if ((e.ctrlKey || e.metaKey) && e.key === '-') { e.preventDefault(); setUiScale(uiScale - 10); return; }
    if (e.code === 'Space' && e.target && e.target.closest && e.target.closest('[role=switch]')) return; /* Espaço aciona a chavinha focada (ST/MONO, ON/OFF) */
    if (e.code === 'Space' && state.block) { e.preventDefault(); toggle(state.block); }
  });
}

/* ---------- início: amps e IRs de fábrica do .up até o pedal ser lido ---------- */
(async () => { try { const up = await obterUp(); const o = P.MAP.upOffset;
  if (!state.amps.length) { state.amps = Array.from({ length: 9 }, (_, n) => Array.from(up.slice(o + P.MAP.amp(n), o + P.MAP.amp(n) + P.MAP.ampLen))); state.irs = Array.from({ length: 8 }, (_, n) => Array.from(up.slice(o + P.MAP.ir(n), o + P.MAP.ir(n) + P.MAP.irLen))); irs.forEach((x, i) => { if (!x.pedalBase && !x.source) baseDoPedal(x, state.irs[i]); }); if (state.block === 'cab') drawEditor(); } }
  catch (e) { mon('erro', null, 'dados de fábrica indisponíveis: ' + e.message); } })();
render(); showConn(); conectarAuto();
window.__studio = { state, conectarAuto, get autoErro() { return autoErro; }, irs, P, render, ask, aplicarEstado, iniciarPoll, lerEstadoPedal, lerMasterCtrl, lerAmpsIrs, setorComIr, bytesIr, conectado: () => conectado(), set midiOutTeste(v) { midiOut = v; }, get pendente() { return pending; },
  /* teste-studio-navegador.js (1/12): estado de ocupado e edição do amp, só leitura/edição na memória da página */
  get ocupado() { return working || !!fundo; }, cur, curCb2, setP, setCb2Param, doCb2Undo, moverBloco, reordenarBloco, toggleCb2Bloco, toggleSaidaMono, tapTempo, exportarBancoJson, importarBancoJson, lerCb2Estado, salvarBancoCb2, enviarVivo, desconectar, desenharMaster, atualizarVu, atualizarDspMeter };
