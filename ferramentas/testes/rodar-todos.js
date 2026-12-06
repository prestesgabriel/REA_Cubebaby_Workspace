// Roda TODAS as suítes de testes automatizados do projeto, em ordem, e mostra um resumo. Nenhum hardware é acessado:
// os testes de gravação usam o pedal SIMULADO (cube-rom.ps1 -Simulador) e os de recusa nunca usam a frase certa.
// Uso: node ferramentas/testes/rodar-todos.js            (código de saída 0 = tudo OK)
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), { spawnSync, spawn } = require('child_process');
const RAIZ = path.resolve(__dirname, '..', '..'), F = path.join(RAIZ, 'ferramentas'), NODE = process.execPath;
const achar = (d, nome) => { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) { const x = achar(p, nome); if (x) return x; } else if (e.name === nome) return p; } return null; };
const CAM = require('../caminhos.js'), ST = CAM.STUDIO, STT = path.join(ST, 'testes'), FN = CAM.FIRMWARE_NOVO, FNT = CAM.TESTES_FN; // studio/, studio/testes/, firmware-novo/ e firmware-novo/testes/
const UP = achar(CAM.FABRICA, 'cubebaby_A_20220706.up');
const externas = require('../externas.js'); // programas externos: PC de Gabriel ou variáveis CUBE_* (ver o arquivo)
const JAVA = externas.java();
const TMP = fs.mkdtempSync(path.join(os.tmpdir(), 'cube-testes-'));
const t = (nome) => { const d = path.join(TMP, nome); fs.mkdirSync(d, { recursive: true }); return d; };

const PATCH_TESTE = path.join(TMP, 'patch-teste');
const suites = [
  ['protocolo do editor (SysEx, amps, IRs)', [path.join(STT, 'teste-protocolo.js'), UP, path.join(CAM.RELATORIOS, 'amps-dados.json')]],
  ['gravação de setores pelo editor (quadros, travas, flash falsa)', [path.join(STT, 'teste-gravacao.js'), UP, t('gravacao')]],
  ['ajuste fino de efeitos', [path.join(STT, 'teste-fino.js')]],
  ['Studio no navegador com pedal falso: recuperação, importar IR, salvar no preset', [path.join(STT, 'teste-studio-navegador.js'), UP, t('studio-navegador')]],
  ['simulador de áudio x referência Java', JAVA ? [path.join(STT, 'teste-simulador.js'), UP, JAVA, t('simulador')] : null],
  ['firmware novo: arquitetura modular (dsp/, sistema/, versoes/ só receitas, protótipos fora da produção)', [path.join(FNT, 'teste-arquitetura.js')]],
  ['ferramenta de patch (patch.js) e recusas', [path.join(FNT, 'teste-patch.js'), t('patch')]],
  ['gerar o patch de teste', [path.join(FN, 'patch.js'), path.join(FNT, 'teste-compilador', 'projeto.json'), PATCH_TESTE]],
  ['gravar-patch: plano e recusas', [path.join(FNT, 'teste-gravar-patch.js'), PATCH_TESTE, t('gravar-patch')]],
  ['restaurar-fabrica: plano e recusas', [path.join(FNT, 'teste-restaurar.js')]],
  ['ponte do Studio: acesso, nomes e frases (servidor real, sem pedal)', 'ponte'],
  ['INTEGRAÇÃO no pedal simulado: gravar, voltar, restaurar e falhas', [path.join(__dirname, 'teste-integracao-flash.js'), t('integracao')]],
  ['PONTA A PONTA: Studio -> servidor -> ferramenta -> pedal simulado', [path.join(__dirname, 'teste-ponte-simulador.js'), t('ponte-sim')]],
  ['motor de amp: patch (gancho, setores, RAM, FPU, pilha <= 256 B)', [path.join(FNT, 'teste-patch-motor.js'), path.join(TMP, 'patch-motor')]],
  ['Twin leve pela RAM: partes fria/quente, gravar-patch e cube-twin-ram.ps1 (travas, quadros)', [path.join(FNT, 'teste-twin-leve.js'), path.join(TMP, 'twin-leve')]],
  ['Cube Baby Plus 1.0.1 permanente: RAM auto-carregada, pilha <= 256 B, gravar-patch e simulador', [path.join(FNT, 'teste-cubebaby_plus_101.js'), path.join(TMP, 'cubebaby_plus_101')]],
  ['Cube Baby Plus 1.0.2 permanente (Twin + EQ 4 bandas): pilha, DSP float32 e simulador', [path.join(FNT, 'teste-cubebaby_plus_102.js'), path.join(TMP, 'cubebaby_plus_102')]],
  ['Studio: master (protocolo, simulador, UI)', [path.join(STT, 'teste-master.js')]],
  ['Cube Baby Plus 1.0.3 (DSP/C)', [path.join(FNT, 'teste-cubebaby_plus_103.js'), '--so-dsp']],
  ['Cube Baby Plus 1.0.3 permanente (Twin + EQ4 + Master): pilha, objdump e simulador', [path.join(FNT, 'teste-cubebaby_plus_103.js'), path.join(TMP, 'cubebaby_plus_103')]],
  ['Cube Baby Plus 1.0.4 permanente (Twin + EQ4/Master por preset + Master global): pilha, objdump e simulador', [path.join(FNT, 'teste-cubebaby_plus_104.js'), path.join(TMP, 'cubebaby_plus_104')]],
  ['Cube Baby Plus 1.0.4 (Master por preset nos slots 2-9): DSP C no host e codificação', [path.join(FNT, 'teste-eq4-master.js')]],
  ['Cube Baby Plus 1.0.5 (DSP/C: HPF, LPF anti-fizz, joelho e nivelamento)', [path.join(FNT, 'teste-cubebaby_plus_105.js'), '--so-dsp']],
  ['Cube Baby Plus 1.0.5 permanente (Twin + EQ4 + Polish + Master): pilha, objdump e simulador', [path.join(FNT, 'teste-cubebaby_plus_105.js'), path.join(TMP, 'cubebaby_plus_105')]],
  ['motor de amp: cópia em JS x motor em C (pula se o Windows bloquear o teste em C)', [path.join(FNT, 'teste-motor-js.js')]],
  ['motor v2 (ADAA, falante, Twin v2): regressão com o leve, estabilidade, aliasing e JS = C (gcc do host)', [path.join(FNT, 'teste-motor2.js'), t('motor2')]],
  ['documentação dentro dos limites (checar-docs.js)', [path.join(__dirname, 'checar-docs.js'), '--so-projeto']],
  ['hook dos limites de documentação', [path.join(__dirname, 'teste-hook-docs.js')]],
  ['MUTAÇÃO: defeitos plantados no cube-rom.ps1 são pegos pelos testes', process.argv.includes('--rapido') ? null : [path.join(__dirname, 'teste-mutacao.js'), t('mutacao')]],
];

// o que cada suíte precisa além do Node; sem isso ela é PULADA (com o motivo), não FALHOU. No PC de Gabriel nada falta.
function faltando(nome) {
  const ps = /gravação de setores|gravar-patch|restaurar-fabrica|ponte do Studio|INTEGRAÇÃO|PONTA A PONTA|Twin leve|Cube Baby Plus 1\.0\.1|Cube Baby Plus 1\.0\.2|Cube Baby Plus 1\.0\.[345] permanente|MUTAÇÃO/.test(nome);
  const arm = /patch\.js|gerar o patch|gravar-patch|INTEGRAÇÃO|motor de amp: patch|Twin leve|Cube Baby Plus 1\.0\.1|Cube Baby Plus 1\.0\.2|Cube Baby Plus 1\.0\.[345] permanente|MUTAÇÃO/.test(nome);
  const f = []; if (arm && !externas.armBin()) f.push('sem o compilador ARM 15.3.rel2: CUBE_ARM_BIN'); if (ps && !externas.powershell()) f.push('sem PowerShell: CUBE_POWERSHELL');
  return f.join('; ');
}
function contar(saida) { const okN = (saida.match(/^OK\b/gm) || []).length; const m = saida.match(/(\d+) OK, (\d+) falhas/); return m ? +m[1] : okN; }
async function ponte() {
  const srv = spawn(NODE, [path.join(ST, 'servidor.js'), '', '8799'], { env: { ...process.env, CUBE_PATCHES_DIR: path.join(CAM.PROTOTIPOS, 'saidas') }, stdio: ['ignore', 'pipe', 'pipe'] }); let s = ''; srv.stdout.on('data', (d) => s += d);
  for (let i = 0; i < 50 && !/localhost/.test(s); i++) await new Promise((r) => setTimeout(r, 100));
  const r = spawnSync(NODE, [path.join(STT, 'teste-ponte-firmware.js'), '8799'], { encoding: 'utf8' }); srv.kill(); return r;
}
(async () => {
  const resumo = []; const t0 = Date.now();
  for (const [nome, args] of suites) {
    if (!args) { resumo.push([nome, 'PULADA', 0, /MUTAÇÃO/.test(nome) ? '(--rapido)' : '(java não encontrado)']); continue; }
    const falta = faltando(nome); if (falta) { resumo.push([nome, 'PULADA', 0, '(' + falta + ')']); continue; }
    const ini = Date.now(); const r = args === 'ponte' ? await ponte() : spawnSync(NODE, args, { encoding: 'utf8', cwd: path.dirname(args[0]) });
    const saida = (r.stdout || '') + (r.stderr || ''); const passou = r.status === 0;
    if (r.status === 3) { resumo.push([nome, 'PULADA', 0, '(' + ((saida.match(/PULADA: (.*)/) || [])[1] || 'sem o programa necessário').trim() + ')']); continue; } // 3 = falta Playwright/Chromium
    resumo.push([nome, passou ? 'OK' : 'FALHOU', contar(saida), ((Date.now() - ini) / 1000).toFixed(0) + ' s']);
    if (!passou) { console.log('\n----- saída de "' + nome + '" -----\n' + saida.split('\n').filter((l) => /FALHOU|Error|ERRO|erro/.test(l)).slice(0, 15).join('\n')); }
  }
  console.log('\nRESUMO DOS TESTES AUTOMATIZADOS');
  for (const [n, st, q, tempo] of resumo) console.log(`  ${st.padEnd(7)} ${String(q).padStart(4)} verificações  ${String(tempo).padStart(6)}  ${n}`);
  const falhou = resumo.filter((x) => x[1] === 'FALHOU').length; const total = resumo.reduce((a, x) => a + x[2], 0);
  const puladas = resumo.filter((x) => x[1] === 'PULADA' && x[3] !== '(--rapido)').length;
  console.log(`\n${falhou ? falhou + ' SUÍTE(S) FALHARAM' : (puladas ? 'AS SUÍTES QUE RODARAM PASSARAM, MAS ' + puladas + ' FORAM PULADAS (ver acima): o resultado NÃO vale como teste completo' : 'TODAS AS SUÍTES OK')}: ${total} verificações em ${((Date.now() - t0) / 1000).toFixed(0)} s. Temporários em ${TMP}`);
  process.exit(falhou ? 1 : 0);
})();
