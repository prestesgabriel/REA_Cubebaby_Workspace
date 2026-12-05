// Protocolo SysEx do Cube Baby e leitura dos dados (funciona no navegador e no Node para testes).
// Monta os tipos 0x11 (identidade), 0x23 (ler memoria) e, desde a fase 4 (validada no pedal em 2026-11-28),
// 0x21 (apagar setor) e 0x22 (gravar) SOMENTE nos setores de amp (0x60000-0x68FFF) e IR (0x69000-0x70FFF).
// Fontes: tratador do firmware `sysex_tratador` (0xC49CB8) e scripts ja testados no pedal (ver AGENTS.md).
(function (root) {
  'use strict';

  // ---------- envelope: F0 + 7bit(00 59 tipo tamanho24 conteudo ~soma8) + F7 ----------
  function enc7(bytes) {
    const out = []; let acc = 0, bits = 0;
    for (const b of bytes) { acc |= (b & 0xff) << bits; bits += 8; while (bits >= 7) { out.push(acc & 0x7f); acc >>>= 7; bits -= 7; } }
    if (bits > 0) out.push(acc & 0x7f);
    return out;
  }
  function dec7(sevens) {
    const out = []; let acc = 0, bits = 0;
    for (const b of sevens) { acc |= (b & 0x7f) << bits; bits += 7; if (bits >= 8) { out.push(acc & 0xff); acc >>>= 8; bits -= 8; } }
    return out;
  }
  function sum8inv(bytes) { let s = 0; for (const b of bytes) s = (s + b) & 0xff; return (~s) & 0xff; }
  function frame(type, content) {
    const n = content.length;
    const payload = [0x00, 0x59, type, n & 0xff, (n >> 8) & 0xff, (n >> 16) & 0xff, ...content, sum8inv(content)];
    return [0xf0, ...enc7(payload), 0xf7];
  }
  // decodifica uma mensagem recebida; devolve {type, content} ou null se invalida
  function parse(msg) {
    if (!msg || msg.length < 4 || msg[0] !== 0xf0 || msg[msg.length - 1] !== 0xf7) return null;
    const p = dec7(Array.from(msg.slice(1, msg.length - 1)));
    if (p.length < 7 || p[0] !== 0x00 || p[1] !== 0x59) return null;
    const n = p[3] | (p[4] << 8) | (p[5] << 16);
    if (p.length < 7 + n) return null;
    const content = p.slice(6, 6 + n);
    if (p[6 + n] !== sum8inv(content)) return null;
    return { type: p[2], content };
  }
  const le32 = (v) => [v & 0xff, (v >>> 8) & 0xff, (v >>> 16) & 0xff, (v >>> 24) & 0xff];
  function identityRequest() { return frame(0x11, []); }
  function readRequest(mem, addr, len) { return frame(0x23, [mem & 0xff, ...le32(addr >>> 0), len & 0xff, (len >> 8) & 0xff, (len >> 16) & 0xff]); }

  // ---------- mapas (VERIFICADOS) ----------
  const MAP = {
    readChunk: 112,                 // maior bloco usado com sucesso nos backups
    amp: (n) => 0x60000 + n * 0x1000, ampLen: 0x62c,   // setor do amp n (0-8), lido a partir do inicio do setor
    ir: (n) => 0x69000 + n * 0x1000, irLen: 0x808,     // slot de IR n (0-7): flag 4 + ganho 4 + 512 floats = 2056 B (codigo le 0x807 B a partir de +1)
    bank: { mem: 5, addr: 0, len: 48 },                // presets A/B/C (16 B cada)
    upOffset: 0x100,                                   // no arquivo .up: deslocamento = endereco de flash + 0x100
  };

  // ---------- preset (layout cubecontrol, conferido com os bytes do pedal) ----------
  function decodePreset(b) {
    const mod = b[8];
    return {
      amp: b[0], ganho: b[1], tone: b[2], reverb: b[3], delayFeedback: b[4], volume: b[5], delayTempo: b[6], delayMix: b[7],
      modulacao: mod, modulacaoTipo: mod <= 6 ? 'chorus' : (mod <= 8 ? 'desligada' : 'phaser'), cab: b[9],
      secaoReverbCab: b[10], secaoDelayMod: b[11], secaoAmp: b[12], livres: [b[13], b[14], b[15]],
      delayAmostras: 2400 + 450 * b[6],               // preset_aplicar_no_dsp
    };
  }

  // ---------- bloco de amp (formato validado 2x: codigo de amp_processar + dados) ----------
  function f32(bytes, o) { const dv = new DataView(Uint8Array.from(bytes.slice(o, o + 4)).buffer); return dv.getFloat32(0, true); }
  function biquads(bytes, o, n, stride) { const s = []; for (let i = 0; i < n; i++) { const c = []; for (let j = 0; j < 5; j++) c.push(f32(bytes, o + i * stride + j * 4)); s.push(c); } return s; }
  function decodeAmp(sec) {
    const mult = f32(sec, 0x118); const pre = [], post = [], curva = [];
    for (let i = 0; i < 8; i++) { pre.push(f32(sec, 0x0c + i * 4) * mult); post.push(f32(sec, 0x2c + i * 4)); }
    for (let i = 0; i < 256; i++) curva.push(f32(sec, 0x11c + i * 4));
    return {
      cabecalho: [sec[0], sec[1]], preGanho: pre, posGanho: post, multiplicador: mult, limiteNivel: f32(sec, 0x4c),
      filtroEntrada: biquads(sec, 0x50, 10, 20), curva, filtroSaida: biquads(sec, 0x51c, 10, 20),
      saida: f32(sec, 0x5e4), decimacao: biquads(sec, 0x5e8, 2, 28),
      mixProcessado: f32(sec, 0x620), mixOriginal: f32(sec, 0x624), limiarClipper: f32(sec, 0x628),
    };
  }
  // resposta em frequencia de uma cascata (y = b0x + b1x1 + b2x2 - a1y1 - a2y2), em dB
  function cascadeDb(sections, f, fs) {
    const w = 2 * Math.PI * f / fs; let re = 1, im = 0;
    for (const c of sections) {
      if (c.every((v) => v === 0)) continue;
      const nr = c[0] + c[1] * Math.cos(w) + c[2] * Math.cos(2 * w), ni = -c[1] * Math.sin(w) - c[2] * Math.sin(2 * w);
      const dr = 1 + c[3] * Math.cos(w) + c[4] * Math.cos(2 * w), di = -c[3] * Math.sin(w) - c[4] * Math.sin(2 * w);
      const den = dr * dr + di * di, hr = (nr * dr + ni * di) / den, hi = (ni * dr - nr * di) / den;
      const tr = re * hr - im * hi; im = re * hi + im * hr; re = tr;
    }
    return 20 * Math.log10(Math.hypot(re, im) + 1e-12);
  }

  // ---------- IR (u32 flag + float ganho + 512 amostras float) ----------
  function decodeIr(b) {
    const flag = b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24); const amostras = [];
    for (let i = 0; i < 512; i++) amostras.push(f32(b, 8 + i * 4));
    return { flag, ganho: f32(b, 4), amostras };
  }

  // ---------- gravacao (mesmo formato do cube-write-sector.ps1, validado no pedal na fase 4) ----------
  // Travas: so setores inteiros de 4 KB de amp 0-8 ou IR 0-7; qualquer quadro fora de 0x60000-0x70FFF e recusado.
  const AREA_INI = 0x60000, AREA_FIM = 0x71000, SETOR = 0x1000;
  function setorAlvo(tipo, n) {
    if (tipo === 'amp' && Number.isInteger(n) && n >= 0 && n <= 8) return MAP.amp(n);
    if (tipo === 'ir' && Number.isInteger(n) && n >= 0 && n <= 7) return MAP.ir(n);
    throw new Error('alvo proibido: ' + tipo + ' ' + n + ' (so amp 0-8 ou IR 0-7)');
  }
  function conferirEndereco(addr, len) {
    if (!(addr >= AREA_INI && addr + len <= AREA_FIM)) throw new Error('endereco proibido 0x' + (addr >>> 0).toString(16) + ' (+' + len + ')');
  }
  function eraseRequest(addr) {
    if (addr % SETOR) throw new Error('apagar so em inicio de setor'); conferirEndereco(addr, SETOR);
    return frame(0x21, [0, ...le32(addr)]);
  }
  function writeRequest(addr, bytes) {
    const n = bytes.length; if (n < 1 || n > 64) throw new Error('bloco de gravacao deve ter 1-64 B'); conferirEndereco(addr, n);
    return frame(0x22, [0, ...le32(addr), n & 0xff, (n >> 8) & 0xff, 0, ...bytes]);
  }
  // ACK do firmware: tipo 0x00, conteudo [0] = aceito ([1] = comando desconhecido). NAO prova a gravacao: sempre reler.
  const isAck = (m) => m && m.type === 0x00 && m.content.length >= 1;
  const ackOk = (m) => isAck(m) && m.content[0] === 0;
  // Monta 1 apagar + 64 gravar para um setor de 4096 B e confere offline (decodifica e remonta = dados).
  function quadrosSetor(tipo, n, dados, bloco) {
    bloco = bloco || 64; const addr = setorAlvo(tipo, n);
    if (!dados || dados.length !== SETOR) throw new Error('o setor deve ter exatamente 4096 B');
    const q = [{ desc: 'apagar 0x' + addr.toString(16), frame: eraseRequest(addr), tipo: 0x21 }];
    for (let o = 0; o < SETOR; o += bloco) q.push({ desc: 'gravar 0x' + (addr + o).toString(16), frame: writeRequest(addr + o, Array.from(dados.slice(o, o + bloco))), tipo: 0x22 });
    const remontado = new Array(SETOR).fill(-1);
    for (const x of q) {
      const p = dec7(x.frame.slice(1, -1)), len = p[3] | (p[4] << 8) | (p[5] << 16), c = p.slice(6, 6 + len);
      if (p[0] !== 0 || p[1] !== 0x59 || p[2] !== x.tipo || p[6 + len] !== sum8inv(c) || c[0] !== 0) throw new Error('quadro invalido: ' + x.desc);
      const a = (c[1] | (c[2] << 8) | (c[3] << 16) | (c[4] << 24)) >>> 0;
      if (a < addr || a >= addr + SETOR) throw new Error('quadro fora do setor: ' + x.desc);
      if (x.tipo === 0x22) { const wl = c[5] | (c[6] << 8) | (c[7] << 16); for (let i = 0; i < wl; i++) remontado[a - addr + i] = c[8 + i]; }
    }
    for (let i = 0; i < SETOR; i++) if (remontado[i] !== dados[i]) throw new Error('conferencia offline falhou no byte ' + i);
    return { addr, quadros: q };
  }

  // ---------- presets (mem 5) — lido no codigo do firmware (sysex_tratador + FUN_00832458, 2026-11-28) ----------
  // escrita mem 5: memcpy(0x80CBB8 + (endereco & 0x7FFFFFFF), dados, n) SEM limite no firmware;
  //   bit 31 = 0 -> depois grava o banco inteiro (48 B) como registro novo no setor 0x72000 (FUN_0083180c) = SALVAR;
  //   bit 31 = 1 -> so muda o banco na RAM (nao salva) = AO VIVO.
  // leitura mem 5: memcpy(dst, 0x80CBB8 + endereco) SEM mascara (por isso 0x80000000 devolvia zeros); ler em 0 mostra o banco da RAM.
  // Travas: salvar so o banco inteiro (endereco 0, 48 B); ao vivo so 1 byte dentro dos 13 campos de um preset, com valor no limite do campo.
  const LIMITES = [8, 7, 15, 15, 127, 127, 31, 118, 15, 8, 1, 1, 1];
  function conferirBanco(img) {
    if (!img || img.length !== 48) throw new Error('o banco deve ter 48 B');
    for (let s = 0; s < 3; s++) for (let k = 0; k < 13; k++) { const v = img[s * 16 + k]; if (!(Number.isInteger(v) && v >= 0 && v <= LIMITES[k])) throw new Error('preset ' + 'ABC'[s] + ' campo ' + k + ' fora do limite: ' + v); }
  }
  function saveBankRequest(img) { conferirBanco(img); return frame(0x22, [5, 0, 0, 0, 0, 48, 0, 0, ...img]); }
  function liveParamRequest(slot, campo, valor) {
    if (!(Number.isInteger(slot) && slot >= 0 && slot <= 2)) throw new Error('preset invalido');
    if (!(Number.isInteger(campo) && campo >= 0 && campo <= 12)) throw new Error('campo invalido');
    if (!(Number.isInteger(valor) && valor >= 0 && valor <= LIMITES[campo])) throw new Error('valor fora do limite');
    return frame(0x22, [5, ...le32((0x80000000 + slot * 16 + campo) >>> 0), 1, 0, 0, valor]);
  }

  // ---------- estado do pedal (RAM, so LEITURA por mem 4) — controle_laco_live_preset (0x8314E0), constantes lidas no .up ----------
  // 0x80CB12 preset ativo (0-2) | 0x80CB13 modo (0 = LIVE, 1 = PRESET, outro = afinador etc.) | 0x80CB74 16 B aplicados no LIVE
  // 0x80CB84 float multiplicador do volume | 0x80CB98 16 B lidos dos knobs | 0x80CBB4 contador do setor de presets | 0x80CBB8 banco
  // VERIFICADO 2x no pedal (2026-11-28): modo 0 com o pedal em LIVE; contador = 26 = ultimo registro gravado.
  const ESTADO = { base: 0x834660, ini: 0x80cb00, fim: 0x80cc00, modo: 0x80cb13, preset: 0x80cb12, live: 0x80cb74, mestre: 0x80cb84 };
  function ramReadRequest(addr, len) {
    if (!(addr >= ESTADO.ini && addr + len <= ESTADO.fim && len >= 1 && len <= 112)) throw new Error('leitura de RAM fora da area de estado: 0x' + (addr >>> 0).toString(16));
    return readRequest(4, (addr - ESTADO.base) >>> 0, len);
  }

  // ---------- Master global no firmware novo (RAM livre 0x80BF40, 16 B, magic "MV01") ----------
  // +0x00 u32 magic (0x4D563031), +0x04 u8 valor (0..127, escrita atomica 1 B), +0x05 u8 flags,
  // +0x08 u32 versao, +0x0C u32 atual_q16. Endereco relativo a ESTADO.base (0x834660).
  const MASTER_CTRL = { addr: 0x80bf40, len: 16, magic: 0x4d563031, valorOff: 4, versaoOff: 8, max: 127 };
  function masterRamReadRequest() {
    return readRequest(4, (MASTER_CTRL.addr - ESTADO.base) >>> 0, MASTER_CTRL.len);
  }
  function decodeMasterCtrl(bytes) {
    if (!bytes || bytes.length < MASTER_CTRL.len) {
      return { suportado: false, magic: 0, valor: MASTER_CTRL.max, flags: 0, versao: 0, atualQ16: 65536 };
    }
    const u32 = (o) => ((bytes[o] | (bytes[o + 1] << 8) | (bytes[o + 2] << 16) | (bytes[o + 3] << 24)) >>> 0);
    const magic = u32(0);
    const rawValor = bytes[MASTER_CTRL.valorOff] & 0xff;
    const clamped = rawValor > MASTER_CTRL.max ? MASTER_CTRL.max : rawValor;
    const flags = bytes[5] & 0xff;
    const versao = u32(MASTER_CTRL.versaoOff);
    const atualQ16 = u32(12);
    const suportado = magic === MASTER_CTRL.magic;
    return { suportado, magic, valor: suportado ? clamped : MASTER_CTRL.max, flags, versao, atualQ16 };
  }
  function masterRamWriteRequest(valor) {
    if (!(Number.isInteger(valor) && valor >= 0 && valor <= MASTER_CTRL.max)) {
      throw new Error('master fora do limite (0..127)');
    }
    return frame(0x22, [4, ...le32((MASTER_CTRL.addr + MASTER_CTRL.valorOff - ESTADO.base) >>> 0), 1, 0, 0, valor]);
  }

  // ---------- edição no modo LIVE (escrita mem 4 = RAM) ----------
  // No LIVE o laço de controle aplica 0x80CB74 (13 campos) a cada volta e só sobrescreve um campo quando o knob
  // físico correspondente muda (compara 0x80CB98 com 0x80CB88). Escrever ali muda o som até o knob físico ser girado.
  // Trava: só 1 byte, só os 13 campos de 0x80CB74..0x80CB80, valor dentro do limite do campo.
  function liveRamWriteRequest(campo, valor) {
    if (!(Number.isInteger(campo) && campo >= 0 && campo <= 12)) throw new Error('campo invalido');
    if (!(Number.isInteger(valor) && valor >= 0 && valor <= LIMITES[campo])) throw new Error('valor fora do limite');
    return frame(0x22, [4, ...le32((ESTADO.live + campo - ESTADO.base) >>> 0), 1, 0, 0, valor]);
  }
  // Slot 1 Twin Reverb (bytes 13..15 do preset/LIVE):
  // bits 0..3 Bass, 4..7 Mid, 8..11 Treble, 12..15 Presence, 16..19 Master (4 bits cada, 0..15 -> 0..10),
  // bits 20..22 banda do knob físico Tone (0=bass..4=master), bit 23 = 1 (configurado).
  const TWIN_BANDAS = ['bass', 'mid', 'treble', 'presence', 'master'];
  function encodeTwinBytes(twin) {
    const q4 = (v) => Math.max(0, Math.min(15, Math.round((Number.isFinite(v) ? v : 8) * 1)));
    const raw = (k, def) => (Number.isInteger(twin[k]) && twin[k] >= 0 && twin[k] <= 15) ? twin[k] : q4(def);
    const bd = Number.isInteger(twin.banda) && twin.banda >= 0 && twin.banda <= 4 ? twin.banda : 2;
    const ativo = twin.ativo !== false ? 1 : 0;
    const x = (raw('bass4', 8) | (raw('mid4', 8) << 4) | (raw('treble4', 8) << 8) | (raw('presence4', 8) << 12) |
      (raw('master4', 8) << 16) | (bd << 20) | (ativo << 23)) >>> 0;
    return [x & 0xff, (x >>> 8) & 0xff, (x >>> 16) & 0xff];
  }
  function decodeTwinBytes(livres) {
    const b = livres || [0, 0, 0];
    const x = ((b[0] || 0) | ((b[1] || 0) << 8) | ((b[2] || 0) << 16)) >>> 0;
    if (!(x & (1 << 23))) return { ativo: false, bass4: 8, mid4: 8, treble4: 8, presence4: 8, master4: 8, banda: 2 };
    const bd = (x >>> 20) & 7;
    return {
      ativo: true,
      bass4: x & 15, mid4: (x >>> 4) & 15, treble4: (x >>> 8) & 15, presence4: (x >>> 12) & 15, master4: (x >>> 16) & 15,
      banda: bd <= 4 ? bd : 2,
    };
  }
  function twinGainToPresetBytes(gain10) {
    const g7 = Math.max(0, Math.min(127, Math.round((Number.isFinite(gain10) ? gain10 : 5) * 12.7)));
    return [(g7 >> 4) & 7, g7 & 15];
  }
  function twinGainFromPresetBytes(b1, b2, ativo) {
    return ativo ? ((((b1 & 7) << 4) | (b2 & 15)) * (10 / 127)) : ((b1 & 7) * (10 / 7));
  }
  // Trava: só os 3 bytes extras do LIVE (0x80CB81..0x80CB83), dentro da área de estado [0x80CB00, 0x80CC00).
  function liveExtraWriteRequest(bytes) {
    if (!(Array.isArray(bytes) && bytes.length === 3 && bytes.every((v) => Number.isInteger(v) && v >= 0 && v <= 255))) {
      throw new Error('bytes extras LIVE invalidos');
    }
    return frame(0x22, [4, ...le32((ESTADO.live + 13 - ESTADO.base) >>> 0), 3, 0, 0, ...bytes]);
  }
  // Slots 2..9 EQ 4 bandas + Master por preset (bytes 13..15 do preset/LIVE): nibbles 0..14 (7 = 0 dB, +-12 dB),
  // bits 16..19 Master (0 = nao configurado = neutro, como nos presets 1.0.2; 1..15 = indice 0..14, 7 = 0 dB, +-16 dB; firmware 1.0.4),
  // bits 20..22 banda do knob físico Tone (0=bass, 1=mid, 2=treble, 3=presence, 4=master), bit 23 = 1 (ativo).
  const EQ4_BANDAS = ['bass', 'mid', 'treble', 'presence', 'master'];
  function encodeEq4Bytes(eq) {
    const clamp14 = (v) => (Number.isInteger(v) ? Math.max(0, Math.min(14, v)) : 7);
    const bd = Number.isInteger(eq.banda) && eq.banda >= 0 && eq.banda <= 4 ? eq.banda : 2;
    const ativo = eq.ativo !== false ? 1 : 0;
    const ms = Number.isInteger(eq.master4) ? Math.max(0, Math.min(14, eq.master4)) + 1 : 0;
    const x = (clamp14(eq.bass4) | (clamp14(eq.mid4) << 4) | (clamp14(eq.treble4) << 8) |
      (clamp14(eq.presence4) << 12) | (ms << 16) | (bd << 20) | (ativo << 23)) >>> 0;
    return [x & 0xff, (x >>> 8) & 0xff, (x >>> 16) & 0xff];
  }
  function decodeEq4Bytes(livres) {
    const b = livres || [0, 0, 0];
    const x = ((b[0] || 0) | ((b[1] || 0) << 8) | ((b[2] || 0) << 16)) >>> 0;
    if (!(x & (1 << 23))) return { ativo: false, bass4: 7, mid4: 7, treble4: 7, presence4: 7, master4: 7, masterAtivo: false, banda: 2 };
    const clamp14 = (v) => (v > 14 ? 14 : v);
    const bd = (x >>> 20) & 7;
    const ms = (x >>> 16) & 15;
    return {
      ativo: true,
      bass4: clamp14(x & 15), mid4: clamp14((x >>> 4) & 15), treble4: clamp14((x >>> 8) & 15),
      presence4: clamp14((x >>> 12) & 15), master4: ms === 0 ? 7 : ms - 1, masterAtivo: ms !== 0, banda: bd <= 4 ? bd : 2,
    };
  }
  function eq4NibbleToDb(n) {
    const c = Math.max(0, Math.min(14, Number.isFinite(n) ? n : 7));
    return ((c - 7) * 12) / 7;
  }
  // Master por preset: indice 0..14, 7 = 0 dB, -16..+16 dB (mostrado como 0..10 no Studio: 5 = neutro).
  function eq4MasterDb(n) {
    const c = Math.max(0, Math.min(14, Number.isFinite(n) ? n : 7));
    return ((c - 7) * 16) / 7;
  }

  // ---------- IR tocando agora (RAM do DSP, estado 0x834660) ----------
  // ir_carregar_slot_flash copia 0x807 B da flash (setor do slot, a partir de +1) para estado+0x765: o "distance" (float,
  // saída × (1 − valor)) fica em estado+0x768 e as 512 amostras em estado+0x76C (FUN_00833130 faz a convolução lendo dali).
  // Escrever ali muda o IR que está tocando, até o pedal recarregar o cab da flash. Trava: só [0x768, 0x76C + 2048), blocos de até 64 B.
  const IR_RAM = { ini: 0x768, amostras: 0x76c, fim: 0x76c + 2048 };
  function irRamWriteRequest(off, bytes) {
    const n = bytes.length; if (!(n >= 1 && n <= 64 && off >= IR_RAM.ini && off + n <= IR_RAM.fim)) throw new Error('escrita fora da area do IR na RAM');
    return frame(0x22, [4, ...le32(off), n & 0xff, 0, 0, ...bytes]);
  }
  function irRamReadRequest(off, n) {
    if (!(n >= 1 && n <= 112 && off >= IR_RAM.ini && off + n <= IR_RAM.fim)) throw new Error('leitura fora da area do IR na RAM');
    return readRequest(4, off, n);
  }

  // ---------- amp tocando agora (RAM do DSP) ----------
  // amp_carregar_bloco_flash copia o setor do amp (bytes 1..0x62B) para estado+0x11: byte k do setor = estado + 0x10 + k.
  // VERIFICADO 2x no pedal (2026-11-28): RAM = setor do amp 0 da flash, exceto k = 1 (índice do ganho, vem do knob).
  // Trava: só k em [2, 0x62C) (nunca o flag em estado+0x10 nem o índice do ganho), blocos de até 64 B.
  function ampRamWriteRequest(k, bytes) {
    const n = bytes.length; if (!(Number.isInteger(k) && n >= 1 && n <= 64 && k >= 2 && k + n <= 0x62c)) throw new Error('escrita fora do bloco do amp na RAM');
    return frame(0x22, [4, ...le32(0x10 + k), n & 0xff, 0, 0, ...bytes]);
  }

  // ---------- ajuste fino dos efeitos (RAM do DSP; temporário) ----------
  // Lido no código (2026-11-28): preset_aplicar_no_dsp só reescreve estes campos quando o knob/preset do efeito muda.
  // Lista fechada: deslocamento no estado (0x834660 + off) → [tipo, mín, máx]. Nada fora desta lista é aceito.
  // Mod (estado+0x63C; a struct é compartilhada, por isso cada campo diz para qual tipo vale: 5 = chorus, 2 = phaser).
  const FX = {
    0x644: ['f32', 0, 1.5, 'chorus'],        // chorus: profundidade (fábrica 0,4)
    0x648: ['f32', 1e-6, 2e-4, 'chorus'],    // chorus: velocidade (incremento por amostra)
    0x64c: ['f32', 0, 0.8, 'chorus'],        // chorus: realimentação (fábrica 0)
    0x688: ['f32', 0, 1, 'chorus'],          // chorus: mistura (fábrica 0,85)
    // phaser: +8 velocidade, +0x10/+0x14 faixa (Hz), +0x18 nível
    0x6644: ['f32', 1e-6, 2e-4, 'phaser'], 0x664c: ['f32', 40, 4000, 'phaser'], 0x6650: ['f32', 200, 12000, 'phaser'], 0x6654: ['f32', 0, 1, 'phaser'],
    0x696: ['u16', 48, 16000],               // delay: tamanho em amostras (máx. do preset 16350; linha de 16384)
    0x69c: ['f32', 0, 0.6],                  // delay: profundidade do wobble (fábrica 0,1)
    0x6a0: ['f32', 0, 0.06],                 // delay: velocidade do wobble (fábrica 0,01)
    0x6e1: ['u8', 0, 127],                   // reverb: ganho dos combs (fábrica 0x50)
    // abafamento dos 6 combs (de 512; fábrica 40..50). O firmware lê com SINAL (ldrsb em 0x8339EC, VERIFICADO na desmontagem):
    // acima de 127 vira negativo e o filtro clareia em vez de abafar (aconteceu no pedal real em 2026-11-28; corrigido). Máx. 127.
    0x6e3: ['u8x6', 0, 127],
    0x6ea: ['i16x6', 0, 15500],              // reverb: ganho de realimentação dos 6 combs (Q14) = decaimento
    0x70c: ['f32', 0, 1.2],                  // reverb: nível do molhado (fábrica 0,2..0,9)
    0x748: ['biq5', -4, 4],                  // reverb: 3ª etapa do filtro de saída (b0 b1 b2 a1 a2; fábrica = corte de agudos suave) = Tone
  };
  /* biquad estável (y = b0x + b1x1 + b2x2 − a1y1 − a2y2): polos dentro do círculo unitário com folga */
  const biquadEstavel = (c) => Array.isArray(c) && c.length === 5 && c.every((x) => Number.isFinite(x) && Math.abs(x) <= 4) && Math.abs(c[4]) < 0.995 && Math.abs(c[3]) < 1 + c[4] - 0.001;
  function fxRamWriteRequest(chave, valor) {
    const d = FX[chave]; if (!d) throw new Error('campo de efeito não permitido');
    const off = chave > 0x6000 ? chave - 0x6000 : chave, [t, mn, mx] = d; let bytes;
    const ok = (v) => typeof v === 'number' && Number.isFinite(v) && v >= mn && v <= mx;
    if (t === 'f32') { if (!ok(valor)) throw new Error('valor fora do limite'); const dv = new DataView(new ArrayBuffer(4)); dv.setFloat32(0, valor, true); bytes = [0, 1, 2, 3].map((i) => dv.getUint8(i)); }
    else if (t === 'u16') { if (!ok(valor) || !Number.isInteger(valor)) throw new Error('valor fora do limite'); bytes = [valor & 0xff, valor >> 8]; }
    else if (t === 'u8') { if (!ok(valor) || !Number.isInteger(valor)) throw new Error('valor fora do limite'); bytes = [valor]; }
    else if (t === 'u8x6') { if (!(Array.isArray(valor) && valor.length === 6 && valor.every((v) => ok(v) && Number.isInteger(v)))) throw new Error('valor fora do limite'); bytes = valor.slice(); }
    else if (t === 'biq5') { if (!biquadEstavel(valor)) throw new Error('filtro instável ou fora do limite'); bytes = valor.flatMap((x) => { const dv = new DataView(new ArrayBuffer(4)); dv.setFloat32(0, x, true); return [0, 1, 2, 3].map((i) => dv.getUint8(i)); }); }
    else if (t === 'i16x6') { if (!(Array.isArray(valor) && valor.length === 6 && valor.every((v) => ok(v) && Number.isInteger(v)))) throw new Error('valor fora do limite'); bytes = valor.flatMap((v) => [v & 0xff, v >> 8]); }
    return frame(0x22, [4, ...le32(off), bytes.length, 0, 0, ...bytes]);
  }
  const fxPara = (chave) => (FX[chave] ? FX[chave][3] || null : undefined);
  /* leitura só dentro das structs de mod/delay/reverb */
  function fxRamReadRequest(off, n) {
    if (!(Number.isInteger(off) && Number.isInteger(n) && n >= 1 && n <= 112 && off >= 0x63c && off + n <= 0x764)) throw new Error('leitura fora dos efeitos');
    return readRequest(4, off, n);
  }

  const api = { enc7, dec7, sum8inv, frame, parse, identityRequest, readRequest, MAP, decodePreset, decodeAmp, cascadeDb, decodeIr, f32, ampRamWriteRequest,
    SETOR, setorAlvo, eraseRequest, writeRequest, quadrosSetor, isAck, ackOk, LIMITES, conferirBanco, saveBankRequest, liveParamRequest, ESTADO, ramReadRequest, liveRamWriteRequest,
    MASTER_CTRL, masterRamReadRequest, decodeMasterCtrl, masterRamWriteRequest,
    TWIN_BANDAS, encodeTwinBytes, decodeTwinBytes, twinGainToPresetBytes, twinGainFromPresetBytes, liveExtraWriteRequest,
    EQ4_BANDAS, encodeEq4Bytes, decodeEq4Bytes, eq4NibbleToDb, eq4MasterDb,
    IR_RAM, irRamWriteRequest, irRamReadRequest, FX, fxRamWriteRequest, fxRamReadRequest, fxPara };
  if (typeof module !== 'undefined' && module.exports) module.exports = api; else root.CubeProto = api;
})(typeof self !== 'undefined' ? self : this);
