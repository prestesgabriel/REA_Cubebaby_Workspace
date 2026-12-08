// Receita da versão de DIAGNÓSTICO de CPU do Plus 2.0 (08/12), 100% offline; nada vai ao pedal.
//   diag200_fusivel = Plus 2.0 inteiro (mesmas fontes e ganchos da receita cubebaby_plus_200) compilado com
//   CB2_DIAG = 1 (sistema/base/diag_200.h): contadores uint32_t em 0x835F90 (tempo de no17/no13/saída, de cada
//   bloco e intervalo entre blocos) e fusível que volta ao som de fábrica se no17 ou no13 passar de 2.600 us.
// Uso: node diag200-construir.js [pasta de saída]   (padrão: firmware-novo/saidas/diag200_fusivel)
// Precisa do ram_trampoline_bin.h gerado pelo construir.js da cubebaby_plus_200 (rodar aquele antes).
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../patch.js');
const externas = require('../../ferramentas/externas.js');

const NOME = 'diag200_fusivel';
const RECEITA = path.join(__dirname, 'cubebaby_plus_200');
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function construir(saidaArg) {
  if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
  if (!fs.existsSync(path.join(RECEITA, 'ram_trampoline_bin.h'))) throw new Error('falta ram_trampoline_bin.h: rode antes versoes/cubebaby_plus_200/construir.js');
  const base = JSON.parse(fs.readFileSync(path.join(RECEITA, 'projeto.json'), 'utf8'));
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cb2_diag_'));
  try {
    const abs = (f) => path.resolve(RECEITA, f);
    const proj = {
      ...base,
      nome: 'DIAGNOSTICO de CPU do Plus 2.0 (contadores em 0x835F90 + fusivel 2.600 us)',
      defines: ['CB2_DIAG=1'],
      incluir: base.incluir.map(abs),
      fontes: base.fontes.map((f) => path.relative(tmp, abs(f))),
    };
    const projPath = path.join(tmp, 'projeto.json');
    fs.writeFileSync(projPath, JSON.stringify(proj, null, 2));
    const saida = saidaArg ? path.resolve(saidaArg) : path.join(__dirname, '..', 'saidas', NOME);
    fs.mkdirSync(path.dirname(saida), { recursive: true });
    fs.rmSync(saida, { recursive: true, force: true });
    const r = gerar(projPath, saida);
    const up = fs.readFileSync(path.join(saida, 'firmware.up'));
    console.log(NOME + ': ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up) +
      '; no13 ' + hex(up.readUInt32LE(0x49A5C)) + '; no17 ' + hex(up.readUInt32LE(0x49A60)) + '; saida ' + hex(up.readUInt32LE(0x46480)));
    return r;
  } finally {
    fs.rmSync(tmp, { recursive: true, force: true });
  }
}

module.exports = { construir, NOME };
if (require.main === module) {
  try { construir(process.argv[2]); } catch (e) { console.error('ERRO: ' + e.message); process.exit(1); }
}
