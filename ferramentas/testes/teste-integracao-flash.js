// Testes de INTEGRAÇÃO do cube-rom.ps1 contra o PEDAL SIMULADO (-Simulador): fluxos completos COM a frase certa,
// inclusive falhas injetadas (corte de energia, gravação ruim, apagar ruim, leitura instável). Nenhum hardware é acessado.
// Uso: node teste-integracao-flash.js <pasta temporária>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { execFileSync } = require('child_process');
const RAIZ = path.resolve(__dirname, '..', '..'), PS = path.join(RAIZ, 'ferramentas', 'cube-rom.ps1');
const tmp = process.argv[2]; if (!tmp) { console.log('uso: node teste-integracao-flash.js <pasta temporária>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const achar = (d, nome) => { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) { const x = achar(p, nome); if (x) return x; } else if (e.name === nome) return p; } return null; };
const UP = fs.readFileSync(achar(path.join(RAIZ, 'firmwares-zip-20261128'), 'cubebaby_A_20220706.up'));
const FAB = UP.subarray(0x100, 0x60100);                                // imagem de fábrica da flash 0x0-0x5FFFF
// imagem base = backup real do pedal (código = .up A; dados = os de Gabriel)
const BASE_DIR = fs.readdirSync(path.join(RAIZ, 'backup')).filter((d) => d.startsWith('rom-modo-c-studio-')).sort().pop();
const BASE = fs.readFileSync(path.join(RAIZ, 'backup', BASE_DIR, 'flash_0x00000-0x80000_leitura1.bin'));
const sha = (b) => crypto.createHash('sha256').update(b).digest('hex');
let n = 0;
function imagem(mudar) { const f = path.join(tmp, `img${++n}.bin`); const b = Buffer.from(BASE); if (mudar) mudar(b); fs.writeFileSync(f, b); return f; }
function rodar(img, args, falha) {
  const env = { ...process.env }; delete env.CUBE_SIM_FALHA; if (falha) env.CUBE_SIM_FALHA = falha;
  try { return { saida: execFileSync(require('../externas.js').powershell(), ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', PS, ...args, '-Simulador', img], { encoding: 'utf8', env, stdio: ['ignore', 'pipe', 'pipe'] }), erro: false }; }
  catch (e) { return { saida: String(e.stdout || '') + String(e.stderr || ''), erro: true }; }
}
const ler = (img) => fs.readFileSync(img);
const log = (img) => (fs.existsSync(img + '.log') ? fs.readFileSync(img + '.log', 'utf8').trim().split('\n').filter((l) => l !== 'config') : []);
const codigoFab = (b) => b.subarray(0, 0x60000).equals(FAB);
const dadosIguais = (b) => b.subarray(0x60000).equals(BASE.subarray(0x60000));
const setoresMudados = (a, b) => { const s = []; for (let o = 0; o < 0x80000; o += 0x1000) if (!a.subarray(o, o + 0x1000).equals(b.subarray(o, o + 0x1000))) s.push(o); return s; };
const R = (parte, forcar) => ['-Acao', 'restaurar-fabrica', '-Parte', parte, ...(forcar ? ['-Forcar'] : []), '-Confirmar', parte === 'codigo' ? 'RESTAURAR CODIGO DE FABRICA' : 'GRAVAR SETOR 0 DE FABRICA'];

// a pasta de backups reais não pode mudar durante os testes
const GRAV = path.join(RAIZ, "backup", "gravacoes"); const listaBackups = () => fs.readdirSync(GRAV).concat(fs.readdirSync(path.join(RAIZ, "backup"))).sort().join("|"); const backupsAntes = listaBackups();
// pré-condições
ok(codigoFab(BASE), 'base: código do backup real = .up A (' + BASE_DIR + ')');
ok(rodar(imagem(), ['-Acao', 'info']).saida.includes('SIMULADOR'), 'simulador ativo só com -Simulador');
{ const f = path.join(tmp, 'pequena.bin'); fs.writeFileSync(f, Buffer.alloc(1000)); const r = rodar(f, ['-Acao', 'info']); ok(r.erro && /512 KB/.test(r.saida), 'imagem que não tem 512 KB: recusada'); }

// leitura e CRC pelo simulador
{ const img = imagem(), out = path.join(tmp, 'lido.bin'); rodar(img, ['-Acao', 'config']);
  const r = rodar(img, ['-Acao', 'ler', '-Inicio', '0x0', '-Tamanho', '0x80000', '-Saida', out]);
  ok(!r.erro && fs.readFileSync(out).equals(BASE), 'ler 512 KB = imagem');
  const c = rodar(img, ['-Acao', 'crc', '-Inicio', '0x61000', '-Tamanho', '0x1000']); ok(/= 0x3c76/i.test(c.saida), 'CRC do amp 1 = 0x3C76 (valor real do pedal)'); }

// S1: restaurar com tudo já igual: nada é gravado
{ const img = imagem(); const r = rodar(img, R('codigo')); ok(!r.erro && /gravados e conferidos: 0; ja iguais \(so lidos 2x\): 95/.test(r.saida) && log(img).length === 0 && ler(img).equals(BASE), 'restaurar código com tudo igual: 0 escritas, imagem intacta'); }
// S2: ensaio (-Forcar): 95 setores regravados em ordem; nada muda
{ const img = imagem(); const r = rodar(img, R('codigo', true)); const L = log(img);
  const esperado = []; for (let s = 0x1000; s < 0x60000; s += 0x1000) esperado.push('apagar 0x' + s.toString(16).padStart(5, '0'), 'gravar 0x' + s.toString(16).padStart(5, '0'));
  ok(!r.erro && /CONCLUIDA/.test(r.saida) && L.join() === esperado.join() && ler(img).equals(BASE), 'ensaio: 95 setores apagados e gravados em ordem; imagem final = antes'); }
// S3: ensaio do setor 0
{ const img = imagem(); const r = rodar(img, R('setor0', true)); ok(!r.erro && log(img).join() === 'apagar 0x00000,gravar 0x00000' && ler(img).equals(BASE), 'ensaio do setor 0: só o setor 0, imagem igual'); }
// S4: código corrompido em 3 setores: só eles são regravados
{ const img = imagem((b) => { b[0x10010] ^= 0xFF; b[0x33333] ^= 0x01; b[0x5FFFF] ^= 0x80; }); const r = rodar(img, R('codigo'));
  ok(!r.erro && log(img).join() === 'apagar 0x10000,gravar 0x10000,apagar 0x33000,gravar 0x33000,apagar 0x5f000,gravar 0x5f000' && ler(img).equals(BASE), 'código corrompido em 3 setores: só eles regravados; imagem = original'); }
// S5: cabeçalho estragado: restaurar código não toca o setor 0 e acusa; setor 0 conserta
{ const img = imagem((b) => { b[0x20] ^= 0x01; }); const r1 = rodar(img, R('codigo'));
  ok(r1.erro && /NAO bate/.test(r1.saida) && log(img).length === 0, 'cabeçalho estragado: restaurar código não grava nada e acusa a diferença');
  const r2 = rodar(img, R('setor0')); ok(!r2.erro && log(img).join() === 'apagar 0x00000,gravar 0x00000' && ler(img).equals(BASE), 'regravar setor 0 conserta o cabeçalho'); }
// S6: área de dados nunca é tocada por nada disso
{ const img = imagem((b) => { b[0x30000] ^= 0xFF; b[0x65000] ^= 0xFF; }); rodar(img, R('codigo')); const d = ler(img);
  ok(codigoFab(d) && d[0x65000] === (BASE[0x65000] ^ 0xFF), 'restaurar código não toca a área de dados (amp 5 alterado continua alterado)'); }

// patch de teste
const PATCH = path.join(tmp, 'patch'); execFileSync(process.execPath, [path.join(RAIZ, 'ferramentas', 'firmware-novo', 'patch.js'), path.join(RAIZ, 'ferramentas', 'firmware-novo', 'teste-compilador', 'projeto.json'), PATCH], { stdio: 'ignore' });
const FW = fs.readFileSync(path.join(PATCH, 'firmware.up')); const FRASE = 'GRAVAR PATCH ' + sha(FW).slice(0, 8).toUpperCase();
const GP = ['-Acao', 'gravar-patch', '-Pasta', PATCH, '-Confirmar', FRASE];
const comPatch = (b) => b.subarray(0, 0x60000).equals(FW.subarray(0x100, 0x60100));
// S7: gravar patch com a frase certa; depois voltar
{ const img = imagem(); const r = rodar(img, GP); const d = ler(img);
  ok(!r.erro && /PATCH GRAVADO/.test(r.saida) && comPatch(d) && dadosIguais(d), 'gravar patch: área de código = firmware.up; dados intactos');
  ok(log(img).join() === 'apagar 0x50000,gravar 0x50000,apagar 0x49000,gravar 0x49000', 'gravar patch: código (0x50000) antes do gancho (0x49000)');
  ok(setoresMudados(BASE, d).join() === [0x49000, 0x50000].join(), 'gravar patch: só os setores 0x49000 e 0x50000 mudaram');
  for (const s of [0x49000, 0x50000]) { const hx = '0x' + s.toString(16); const f = path.join(PATCH, 'gravacao', 'fabrica_0x' + s.toString(16).padStart(5, '0') + '.bin');
    const v = rodar(img, ['-Acao', 'gravar-setor', '-Codigo', '-Setor', hx, '-Arquivo', f, '-Confirmar', 'GRAVAR CODIGO ' + hx]); ok(!v.erro && /GRAVADO E CONFERIDO/.test(v.saida), 'voltar setor ' + hx + ' ao de fábrica'); }
  ok(ler(img).equals(BASE), 'depois de voltar: imagem = original'); }
// S8: gravação do código corrompe: para antes do gancho; restaurar conserta
{ const img = imagem(); const r = rodar(img, GP, 'gravar:0x50000'); const d = ler(img);
  ok(r.erro && /NAO conferiu/.test(r.saida) && !log(img).some((l) => l.endsWith('0x49000')) && d.subarray(0x49000, 0x4A000).equals(BASE.subarray(0x49000, 0x4A000)), 'falha ao gravar o código: para e NÃO grava o gancho (firmware original continua bootando)');
  ok(!rodar(img, R('codigo')).erro && ler(img).equals(BASE), 'depois da falha: restaurar código volta a imagem ao original'); }
// S9: energia cortada logo depois de apagar o código
{ const img = imagem(); const r = rodar(img, GP, 'cortar:1'); const d = ler(img);
  ok(r.erro && /energia cortada/.test(r.saida) && d.subarray(0x50000, 0x51000).every((x) => x === 0xFF) && d.subarray(0x49000, 0x4A000).equals(BASE.subarray(0x49000, 0x4A000)), 'corte de energia depois de apagar o código: setor 0x50000 vazio, gancho intacto');
  ok(!rodar(img, R('codigo')).erro && ler(img).equals(BASE), 'depois do corte: restaurar código volta ao original'); }
// S10: energia cortada com o setor do gancho apagado (pior caso: firmware quebrado)
{ const img = imagem(); const r = rodar(img, GP, 'cortar:3'); const d = ler(img);
  ok(r.erro && d.subarray(0x49000, 0x4A000).every((x) => x === 0xFF), 'corte depois de apagar o setor do gancho: setor 0x49000 vazio (firmware quebrado)');
  ok(!rodar(img, R('codigo')).erro && ler(img).equals(BASE), 'firmware quebrado: restaurar código volta ao original'); }
// S11: leitura instável: para antes de qualquer escrita
{ const img = imagem(); const r = rodar(img, GP, 'instavel:0x50000'); ok(r.erro && /diferem/.test(r.saida) && log(img).length === 0 && ler(img).equals(BASE), 'leitura instável: nada é gravado'); }
// S12: apagar falha no meio da restauração; rodar de novo conserta
{ const img = imagem((b) => { b[0x2000] ^= 0xFF; }); const r = rodar(img, R('codigo'), 'apagar:0x2000');
  ok(r.erro && /ATENCAO: setor 0x02000/.test(r.saida) && /NAO conferiu/.test(r.saida), 'apagar ruim: avisa e acusa a falha na conferência');
  ok(!rodar(img, R('codigo')).erro && ler(img).equals(BASE), 'rodar de novo (sem a falha): imagem = original'); }
// S12b: leitura instável durante a restauração: para antes de gravar aquele setor (a cópia "antes" nunca sai de leitura ruim)
{ const img = imagem((b) => { b[0x10010] ^= 0xFF; }); const r = rodar(img, R('codigo'), 'instavel:0x10000');
  ok(r.erro && /diferem/.test(r.saida) && log(img).length === 0, 'restaurar com leitura instável: para antes de gravar, nada é escrito'); }
// S12c: gancho apontando para fora do código novo é recusado pelo gravar-patch mesmo com a frase certa
{ const p2 = path.join(tmp, 'patch-ruim'); fs.mkdirSync(p2); const fw2 = Buffer.from(fs.readFileSync(path.join(PATCH, 'firmware.up'))); fw2.writeUInt32LE(0x00C40001, 0x49A60);
  const crc = (b) => { let c = 0xFFFF; for (const x of b) { c ^= x << 8; for (let i = 0; i < 8; i++) c = (c & 0x8000) ? ((c << 1) ^ 0x1021) & 0xFFFF : (c << 1) & 0xFFFF; } return c; };
  fw2.writeUInt32LE(crc(fw2.subarray(0x100)), 0x14); fs.writeFileSync(path.join(p2, 'firmware.up'), fw2);
  const img = imagem(); const r = rodar(img, ['-Acao', 'gravar-patch', '-Pasta', p2, '-Confirmar', 'GRAVAR PATCH ' + sha(fw2).slice(0, 8).toUpperCase()]);
  ok(r.erro && /fora do codigo novo/.test(r.saida) && log(img).length === 0 && ler(img).equals(BASE), 'patch com gancho fora do código novo: recusado com a frase certa, nada gravado'); }
// S13: patch por cima de patch já gravado: nada a regravar
{ const img = imagem(); rodar(img, GP); fs.rmSync(img + '.log'); const r = rodar(img, GP); ok(!r.erro && /ja igual, nao regravado/.test(r.saida) && log(img).length === 0, 'gravar o mesmo patch de novo: nada é regravado'); }
// S14: gravar-setor de dados (fluxo antigo) com a frase certa
{ const img = imagem(); const f = path.join(tmp, 'amp1.bin'); const b = Buffer.from(BASE.subarray(0x61000, 0x62000)); b[0x5E7] ^= 0x01; fs.writeFileSync(f, b);
  const r = rodar(img, ['-Acao', 'gravar-setor', '-Setor', '0x61000', '-Arquivo', f, '-Confirmar', 'GRAVAR 0x61000']);
  ok(!r.erro && /GRAVADO E CONFERIDO/.test(r.saida) && setoresMudados(BASE, ler(img)).join() === String(0x61000), 'gravar-setor de dados (amp 1): só o setor 0x61000 muda'); }
ok(listaBackups() === backupsAntes, 'pasta de backups reais intacta (cópias do simulador ficam na pasta temporária)');
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
