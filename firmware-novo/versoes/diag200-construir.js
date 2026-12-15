// Receita da versão de DIAGNÓSTICO de CPU do Plus 2.0 (08/12), 100% offline; nada vai ao pedal.
//   diag200_fusivel = Plus 2.0 inteiro (mesmas fontes e ganchos da receita cubebaby_plus_200) compilado com
//   CB2_DIAG = 1 (sistema/base/diag_200.h): contadores uint32_t em 0x835F90 (tempo de no17/no13/saída, de cada
//   bloco e intervalo entre blocos) e fusível que volta ao som de fábrica se no17 ou no13 passar de 2.600 us.
//   Variações do Teste B (09/12, valem com ou sem --espera; cada combinação gera uma pasta com sufixo):
//     --ativos=dly|rev|dlyrev  só DLY, só REV ou só DLY + REV ligados (AMP/IR/MOD desligados): isola o bloco lento
//     --mono                   DLY e REV em mono (ignora o estéreo do preset): mostra se o estéreo pesa
//     --n0fab                  (13/12) o N0 roda o nó 17 de fábrica inteiro (Amp de fábrica), sem fusível: mede o Amp
//                              de fábrica com o N1 trabalhando (A/B ligados) e quase parado (A e B desligados)
//                              14/12: controles na saída (F13), mutex solto durante o nó de fábrica e saída medida em
//                              partes. Usar SEM --espera (F15): o N0 gira no mutex como na produção, em vez do WFE sem SEV
//                              (que dormia até 1 ms) -> saidas/diag200_fusivel_n0fab
//     --trechos                tempo em µs por trecho dentro de DLY e REV (o chip não tem contador de ciclos) (exige --ativos; ver diag_200.h)
//   Exemplo: node diag200-construir.js --espera --ativos=dlyrev --trechos   -> saidas/diag200_espera_dlyrev_trechos
// Uso: node diag200-construir.js [--espera] [--ativos=dly|rev|dlyrev] [--mono] [--trechos] [--n0fab] [pasta de saída]
//   (padrão: firmware-novo/saidas/diag200_fusivel ou diag200_espera[_sufixo])
//   --espera (09/12, "Teste B"): gera diag200_espera = a mesma versão + (1) Núcleo 0 espera o mutex XIP dormindo (WFE)
//   em vez de girar no laço (ram_xip_lock.c com CB2_XIP_WFE=1) e (2) relógio exato do N1 (SysTick dele, sem interrupção).
//   Pergunta que responde: DLY/REV (~45/87 ms) ficam lentos porque o N0 gira esperando o mutex enquanto o N1 roda da flash?
// Precisa do ram_trampoline_bin.h gerado pelo construir.js da cubebaby_plus_200 (rodar aquele antes).
// 10/12: cada versão gera o seu blob do DLY/REV na RAM (ram_dsp_bin.h, ver sistema/base/ram_dsp.h) com os mesmos defines;
//   se não couber em 8.180 B (só com --trechos), compila o blob com -Oz e avisa no console.
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), crypto = require('crypto');
const { gerar } = require('../patch.js');
const externas = require('../../ferramentas/externas.js');

const NOME = 'diag200_fusivel';
const NOME_ESPERA = 'diag200_espera';
const RECEITA = path.join(__dirname, 'cubebaby_plus_200');
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex').toUpperCase();
const hex = (v) => '0x' + (v >>> 0).toString(16).toUpperCase();

const ATIVOS = { dly: 1, rev: 2, dlyrev: 3 };

function construir(saidaArg, espera = false, op = {}) {
  const ativos = op.ativos ? ATIVOS[op.ativos] : 0;
  if (op.ativos && !ativos) throw new Error('--ativos deve ser dly, rev ou dlyrev');
  if (op.trechos && !ativos) throw new Error('--trechos exige --ativos=dly|rev|dlyrev');
  if (op.n0fab && (ativos || op.trechos)) throw new Error('--n0fab não combina com --ativos/--trechos');
  const sufixo = (ativos ? '_' + op.ativos : '') + (op.mono ? '_mono' : '') + (op.trechos ? '_trechos' : '') + (op.n0fab ? '_n0fab' : '');
  const nome = (espera ? NOME_ESPERA : NOME) + sufixo;
  const defVar = [];
  if (ativos) defVar.push('CB2_DIAG_ATIVOS=' + ativos);
  if (op.mono) defVar.push('CB2_DIAG_MONO=1');
  if (op.trechos) defVar.push('CB2_DIAG_TRECHOS=1');
  if (op.n0fab) defVar.push('CB2_DIAG_N0FAB=1');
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
    /* blob do DLY/REV na RAM com os mesmos defines desta versão (CB2_DIAG, trechos...), num ram_dsp_bin.h só dela */
    const defines = (espera ? ['CB2_DIAG=1', 'CB2_RAM2=1', 'CB2_XIP_WFE=1', 'CB2_XIP_SEV=' + sev] : ['CB2_DIAG=1', 'CB2_RAM2=1']).concat(defVar);
    const { compilarRamDsp, compilarRam2Dly, compilarRam2Math } = require(path.join(RECEITA, 'construir.js'));
    const r2m = compilarRam2Math(path.join(tmp, 'blobmath'), { defines });
    /* 13/12: 0x832BE0..0x832E47 fica intacta (nós 0x17/0x13 de fábrica, boot e afinador); saída e biquad foram para o
       blob da RAM1 e para 0x832484 */
    const r2d = op.trechos ? null : compilarRam2Dly(path.join(tmp, 'blobram2'), { defines, justSyms: [r2m.elf] });
    const fontesDsp = op.trechos ? [
      path.join(RECEITA, '..', '..', 'sistema', 'base', 'ram_dsp.c'),
      path.join(RECEITA, '..', '..', 'dsp', 'delay', 'delay_orig.c'),
      path.join(RECEITA, '..', '..', 'dsp', 'reverb', 'reverb_orig.c'),
      path.join(RECEITA, '..', '..', 'dsp', 'comum', 'math_cb2.c'),
    ] : undefined;
    const justSyms = op.trechos ? [r2m.elf] : [r2m.elf, r2d.elf];
    /* com --trechos a instrumentação pode não caber em 8.180 B com -Os: tenta -Oz (como o mutex acima) */
    let rd = null, opRd = [];
    for (const extra of [[], ['-Oz']]) {
      try {
        rd = compilarRamDsp(path.join(tmp, 'blobdsp'), { defines, opcoes: extra, fontes: fontesDsp, justSyms, cabecalho: path.join(tmp, 'ram_dsp_bin.h') });
        opRd = extra;
        break;
      } catch (e) {
        if (!/excedeu/.test(e.message) || extra.length) throw e;
      }
    }
    console.log('DLY/REV RAM (0x81528C): ' + rd.tam + ' B / 8180 B' + (opRd.length ? ' (' + opRd.join(' ') + ')' : ''));
    if (r2d) console.log('DLY RAM2 (0x8331D4): ' + r2d.tam + ' B | Math RAM2 (0x832484): ' + r2m.tam + ' B');
    const abs = (f) => path.resolve(RECEITA, f);
    const proj = {
      ...base,
      nome: (espera ? 'DIAGNOSTICO de CPU do Plus 2.0 - Teste B: N0 espera com WFE + relogio exato do N1 (fusivel 2.600 us)'
                   : 'DIAGNOSTICO de CPU do Plus 2.0 (contadores em 0x835F90 + fusivel 2.600 us)') +
            (sufixo ? ' [variacao' + sufixo + ']' : ''),
      defines,
      incluir: [tmp, ...base.incluir.map(abs)], /* tmp primeiro: ram_dsp_bin.h (e, no Teste B, ram_trampoline_bin.h) desta versão */
      fontes: base.fontes.map((f) => path.relative(tmp, abs(f))),
    };
    const projPath = path.join(tmp, 'projeto.json');
    fs.writeFileSync(projPath, JSON.stringify(proj, null, 2));
    const saida = saidaArg ? path.resolve(saidaArg) : path.join(__dirname, '..', 'saidas', nome);
    fs.mkdirSync(path.dirname(saida), { recursive: true });
    fs.rmSync(saida, { recursive: true, force: true });
    const ram2 = r2d ? [
      { cpu: 0x008331D4, bin: r2d.bin },
      { cpu: 0x00832484, bin: r2m.bin },
    ] : [
      { cpu: 0x00832484, bin: r2m.bin },
    ];
    const r = gerar(projPath, saida, undefined, { ram2 });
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
  const ativosArg = args.find((a) => a.startsWith('--ativos='));
  const op = { ativos: ativosArg ? ativosArg.slice(9) : '', mono: args.includes('--mono'), trechos: args.includes('--trechos'), n0fab: args.includes('--n0fab') };
  const pastas = args.filter((a) => !a.startsWith('--'));
  try { construir(pastas[0], espera, op); } catch (e) { console.error('ERRO: ' + e.message); process.exit(1); }
}
