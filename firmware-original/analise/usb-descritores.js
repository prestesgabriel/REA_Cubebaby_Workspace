// Procura descritores USB (dispositivo e configuração completa) em uma imagem binária e decodifica interfaces, classes,
// endpoints e descritores de áudio (formato, canais, bits, taxa). Só leitura. Uso: node usb-descritores.js <arquivo> <base_hex>
'use strict';
const fs = require('fs');
const [arq, baseHex] = process.argv.slice(2); const d = fs.readFileSync(arq); const base = parseInt(baseHex || '0', 16);
const hex = (v, n = 4) => '0x' + v.toString(16).padStart(n, '0');
const CLASSE = { 1: 'áudio', 2: 'CDC', 3: 'HID', 8: 'armazenamento', 9: 'hub', 0xff: 'fabricante' };
const SUB_AUDIO = { 1: 'controle', 2: 'streaming', 3: 'MIDI streaming' };
// dispositivo: 12 01 bcd(2) classe sub proto mps vid(2) pid(2) rel(2) iMan iProd iSer nConf
for (let i = 0; i + 18 <= d.length; i++) {
  if (d[i] !== 0x12 || d[i + 1] !== 0x01) continue;
  const bcd = d.readUInt16LE(i + 2); if (![0x0100, 0x0110, 0x0200].includes(bcd)) continue;
  const mps = d[i + 7]; if (![8, 16, 32, 64].includes(mps)) continue;
  if (d[i + 17] < 1 || d[i + 17] > 4) continue;
  console.log(`DISPOSITIVO @${hex(base + i, 6)}: USB ${(bcd >> 8)}.${(bcd >> 4) & 15}, classe ${d[i + 4]}, VID ${hex(d.readUInt16LE(i + 8))} PID ${hex(d.readUInt16LE(i + 10))}, versão ${hex(d.readUInt16LE(i + 12))}, ${d[i + 17]} configuração(ões), pacote EP0 ${mps}`);
}
// configuração: 09 02 total(2) nIf cfg iCfg attr maxPower; depois percorre total bytes
for (let i = 0; i + 9 <= d.length; i++) {
  if (d[i] !== 0x09 || d[i + 1] !== 0x02) continue;
  const tot = d.readUInt16LE(i + 2), nIf = d[i + 4];
  if (tot < 18 || tot > 1024 || nIf < 1 || nIf > 8 || i + tot > d.length) continue;
  // confere se o bloco inteiro é uma sequência válida de descritores (bLength >= 2) somando exatamente tot
  let p = i, ok = true, n = 0; while (p < i + tot) { const L = d[p]; if (L < 2) { ok = false; break; } p += L; n++; }
  if (!ok || p !== i + tot || n < 3) continue;
  const attr = d[i + 7];
  console.log(`\nCONFIGURAÇÃO @${hex(base + i, 6)}: ${tot} B, ${nIf} interface(s), ${attr & 0x40 ? 'auto-alimentado' : 'alimentado pelo barramento'}, consumo máx. ${d[i + 8] * 2} mA`);
  let classe = 0, sub = 0;
  for (p = i + 9; p < i + tot; p += d[p]) {
    const L = d[p], t = d[p + 1];
    if (t === 0x04) { classe = d[p + 5]; sub = d[p + 6]; console.log(`  interface ${d[p + 2]} alt ${d[p + 3]}: ${d[p + 4]} endpoint(s), classe ${CLASSE[classe] || classe}${classe === 1 ? ' / ' + (SUB_AUDIO[sub] || sub) : ''}`); }
    else if (t === 0x05) { const a = d[p + 2], at = d[p + 3]; console.log(`    endpoint ${hex(a, 2)} ${a & 0x80 ? 'ENTRADA (pedal -> PC)' : 'SAÍDA (PC -> pedal)'}, ${['controle', 'isócrono', 'bulk', 'interrupção'][at & 3]}${(at & 3) === 1 ? ['', ' assíncrono', ' adaptativo', ' síncrono'][(at >> 2) & 3] : ''}, ${d.readUInt16LE(p + 4)} B por pacote`); }
    else if (t === 0x24 && classe === 1) {
      const st = d[p + 2];
      if (sub === 2 && st === 0x02 && L >= 8) { const ch = d[p + 4], sz = d[p + 5], bits = d[p + 6], nf = d[p + 7]; const fr = []; for (let k = 0; k < nf && 8 + 3 * k + 3 <= L; k++) fr.push(d[p + 8 + 3 * k] | (d[p + 9 + 3 * k] << 8) | (d[p + 10 + 3 * k] << 16)); console.log(`    formato: ${ch} canal(is), ${bits} bits (${sz} B por amostra), taxa(s) ${fr.join(', ')} Hz`); }
      else if (sub === 1 && st === 0x02 && L >= 12) console.log(`    terminal de ENTRADA id ${d[p + 3]}, tipo ${hex(d.readUInt16LE(p + 4))}, ${d[p + 7]} canal(is)`);
      else if (sub === 1 && st === 0x03 && L >= 9) console.log(`    terminal de SAÍDA id ${d[p + 3]}, tipo ${hex(d.readUInt16LE(p + 4))}, fonte ${d[p + 7]}`);
      else if (sub === 1 && st === 0x06) console.log(`    unidade de recurso (volume/mudo) id ${d[p + 3]}, fonte ${d[p + 4]}`);
      else if (sub === 1 && st === 0x04) console.log(`    mixer id ${d[p + 3]}, ${d[p + 4]} entradas`);
      else if (sub === 1 && st === 0x05) console.log(`    seletor id ${d[p + 3]}`);
    }
  }
}
