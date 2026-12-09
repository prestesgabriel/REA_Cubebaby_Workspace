// Receita da versão de DIAGNÓSTICO de CPU do Plus 2.0 (08/12), 100% offline; nada vai ao pedal.
//   diag200_fusivel = Plus 2.0 inteiro (mesmas fontes e ganchos da receita cubebaby_plus_200) compilado com
//   CB2_DIAG = 1 (sistema/base/diag_200.h): contadores uint32_t em 0x835F90 (tempo de no17/no13/saída, de cada
//   bloco e intervalo entre blocos) e fusível que volta ao som de fábrica se no17 ou no13 passar de 2.600 us.
// Uso: node diag200-construir.js [--espera] [pasta de saída]   (padrão: firmware-novo/saidas/diag200_fusivel)
//   --espera (09/12, "Teste B"): gera diag200_espera = a mesma versão + (1) Núcleo 0 espera o mutex XIP dormindo (WFE)
//   em vez de girar no laço (ram_xip_lock.c com CB2_XIP_WFE=1) e (2) relógio exato do N1 (SysTick dele, sem interrupção).
//   Pergunta que responde: DLY/REV (~45/87 ms) ficam lentos porque o N0 gira esperando o mutex enquanto o N1 roda da flash?
// Precisa do ram_trampoline_bin.h gerado pelo construir.js da cubebaby_plus_200 (rodar aquele antes).
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../patch.js');
const externas = require('../../ferramentas/externas.js');

const NOME = 'diag200_fusivel';
const NOME_ESPERA = 'diag200_espera';
const RECEITA = path.join(__dirname, 'cubebaby_plus_200');
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

function construir(saidaArg, espera = false) {
  const nome = espera ? NOME_ESPERA : NOME;
  if (!externas.armBin()) throw new Error(externas.ARM_FALTA);
  if (!fs.existsSync(path.join(RECEITA, 'ram_trampoline_bin.h'))) throw new Error('falta ram_trampoline_bin.h: rode antes versoes/cubebaby_plus_200/construir.js');
  const base = JSON.parse(fs.readFileSync(path.join(RECEITA, 'projeto.json'), 'utf8'));
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cb2_diag_'));
  let sev = 1;
  try {
    if (espera) {
      /* blob do mutex com WFE, num ram_trampoline_bin.h só desta versão (a pasta tmp vem antes no -I) */
      const { compilarTrampolim } = require(path.join(RECEITA, 'construir.js'));
      const xt = path.join(tmp, 'blob');
      fs.mkdirSync(xt);
      /* o mutex tem de caber em 160 B (0x80BF50..0x80BFEF); se não couber, tenta -Oz e depois sem o SEV (o N0 acorda
         pela próxima interrupção, até 1 ms depois). A variante usada sai no console e no diagnóstico (espera_modo). */
      const tentativas = [
        { sev: 1, opcoes: [] }, { sev: 1, opcoes: ['-Oz'] }, { sev: 0, opcoes: [] }, { sev: 0, opcoes: ['-Oz'] },
      ];
      let r = null, erro = null;
      for (const t of tentativas) {
        try {
          r = compilarTrampolim(xt, { definesXip: ['CB2_XIP_WFE=1', 'CB2_XIP_SEV=' + t.sev], opcoesXip: t.opcoes,
            cabecalho: path.join(tmp, 'ram_trampoline_bin.h') });
          sev = t.sev;
          console.log('XIP Lock RAM com WFE (0x80BF50): ' + r.xipTam + ' B, SEV ' + (t.sev ? 'sim' : 'não') +
            (t.opcoes.length ? ', ' + t.opcoes.join(' ') : '') + ' (lock +0x' + r.lockOff.toString(16) + ', unlock +0x' + r.unlockOff.toString(16) + ')');
          break;
        } catch (e) {
          if (!/excedeu 160 B/.test(e.message)) throw e;
          erro = e;
        }
      }
      if (!r) throw erro;
    }
    const abs = (f) => path.resolve(RECEITA, f);
    const proj = {
      ...base,
      nome: espera ? 'DIAGNOSTICO de CPU do Plus 2.0 - Teste B: N0 espera com WFE + relogio exato do N1 (fusivel 2.600 us)'
                   : 'DIAGNOSTICO de CPU do Plus 2.0 (contadores em 0x835F90 + fusivel 2.600 us)',
      defines: espera ? ['CB2_DIAG=1', 'CB2_XIP_WFE=1', 'CB2_XIP_SEV=' + sev] : ['CB2_DIAG=1'],
      incluir: espera ? [tmp, ...base.incluir.map(abs)] : base.incluir.map(abs),
      fontes: base.fontes.map((f) => path.relative(tmp, abs(f))),
    };
    const projPath = path.join(tmp, 'projeto.json');
    fs.writeFileSync(projPath, JSON.stringify(proj, null, 2));
    const saida = saidaArg ? path.resolve(saidaArg) : path.join(__dirname, '..', 'saidas', nome);
    fs.mkdirSync(path.dirname(saida), { recursive: true });
    fs.rmSync(saida, { recursive: true, force: true });
    const r = gerar(projPath, saida);
    const up = fs.readFileSync(path.join(saida, 'firmware.up'));
    console.log(nome + ': ' + r.codigo.length + ' B; setores ' + r.setores.map(hex).join(', ') + '; firmware.up SHA256 ' + sha(up) +
      '; no13 ' + hex(up.readUInt32LE(0x49A5C)) + '; no17 ' + hex(up.readUInt32LE(0x49A60)) + '; saida ' + hex(up.readUInt32LE(0x46480)));
    return r;
  } finally {
    fs.rmSync(tmp, { recursive: true, force: true });
  }
}

module.exports = { construir, NOME, NOME_ESPERA };
if (require.main === module) {
  const args = process.argv.slice(2);
  const espera = args.includes('--espera');
  try { construir(args.filter((a) => a !== '--espera')[0], espera); } catch (e) { console.error('ERRO: ' + e.message); process.exit(1); }
}
