// Teste de PONTA A PONTA da ponte do Studio (HTTP -> servidor.js -> cube-rom.ps1) contra o PEDAL SIMULADO, com as frases certas.
// Sobe o próprio servidor (porta 8798) com CUBE_ROM_SIMULADOR; nenhum hardware é acessado.
// Uso: node teste-ponte-simulador.js <pasta temporária>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawn } = require('child_process');
const RAIZ = path.resolve(__dirname, '..', '..');
const tmp = process.argv[2]; if (!tmp) { console.log('uso: node teste-ponte-simulador.js <pasta temporária>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const achar = (d, nome) => { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) { const x = achar(p, nome); if (x) return x; } else if (e.name === nome) return p; } return null; };
const UP = fs.readFileSync(achar(path.join(RAIZ, 'firmwares-zip-20261128'), 'cubebaby_A_20220706.up'));
const BASE_DIR = fs.readdirSync(path.join(RAIZ, 'backup')).filter((d) => d.startsWith('rom-modo-c-studio-')).sort().pop();
const BASE = fs.readFileSync(path.join(RAIZ, 'backup', BASE_DIR, 'flash_0x00000-0x80000_leitura1.bin'));
const IMG = path.join(tmp, 'pedal.bin'); fs.writeFileSync(IMG, BASE);
const PATCH = path.join(RAIZ, 'ferramentas', 'firmware-novo', 'saidas', 'teste-contador');
const FW = fs.readFileSync(path.join(PATCH, 'firmware.up')); const SHA8 = crypto.createHash('sha256').update(FW).digest('hex').slice(0, 8).toUpperCase();
const PORTA = 8798, B = 'http://127.0.0.1:' + PORTA;
const GRAV = path.join(RAIZ, 'backup', 'gravacoes'); const listaBackups = () => fs.readdirSync(GRAV).concat(fs.readdirSync(path.join(RAIZ, 'backup'))).sort().join('|'); const backupsAntes = listaBackups();
const srv = spawn(process.execPath, [path.join(RAIZ, 'ferramentas', 'editor', 'servidor.js'), '', String(PORTA)], { env: { ...process.env, CUBE_ROM_SIMULADOR: IMG }, stdio: ['ignore', 'pipe', 'pipe'] });
let saidaSrv = ''; srv.stdout.on('data', (d) => saidaSrv += d);
const dormir = (ms) => new Promise((r) => setTimeout(r, ms));
(async () => {
  for (let i = 0; i < 50 && !/http:\/\/localhost/.test(saidaSrv); i++) await dormir(100);
  ok(/MODO SIMULADOR/.test(saidaSrv), 'servidor anuncia o modo simulador');
  const tk = (await (await fetch(B + '/api/firmware/token')).json()).token;
  const post = async (nome, corpo) => { const r = await fetch(B + '/api/firmware/' + nome, { method: 'POST', headers: { 'Content-Type': 'application/json', 'X-Studio-Token': tk, Origin: B }, body: JSON.stringify(corpo || {}) }); return { cod: r.status, ...(await r.json()) }; };
  const img = () => fs.readFileSync(IMG);
  const st = await post('status'); ok(st.ok && /SIMULADOR/.test(st.saida), 'Verificar pedal: acha o pedal simulado');
  const bk = await post('backup'); const pasta = (bk.saida.match(/Pasta: (.+)$/m) || [])[1];
  ok(Boolean(bk.ok && /BACKUP OK/.test(bk.saida) && pasta && path.resolve(pasta.trim()).toLowerCase().startsWith(path.resolve(tmp).toLowerCase())),'Backup: 2 leituras iguais, salvo na pasta temporária (não em backup\\)');
  if (pasta) ok(fs.readFileSync(path.join(pasta, 'flash_0x00000-0x80000_leitura1.bin')).equals(BASE), 'Backup: conteúdo = imagem do pedal');
  // gravar e voltar com as frases certas
  const g = await post('gravar', { patch: 'teste-contador', frase: 'GRAVAR PATCH ' + SHA8 });
  ok(g.ok && /PATCH GRAVADO/.test(g.saida) && img().subarray(0, 0x60000).equals(FW.subarray(0x100, 0x60100)), 'Gravar patch pelo Studio: área de código = firmware.up');
  ok(img().subarray(0x60000).equals(BASE.subarray(0x60000)), 'Gravar patch: área de dados intacta');
  const v = await post('voltar', { patch: 'teste-contador', frase: 'VOLTAR FABRICA ' + SHA8 });
  ok(v.ok && /DE VOLTA AO CONTE/.test(v.saida) && img().equals(BASE), 'Voltar ao de fábrica pelo Studio: imagem = original');
  // restauração de fábrica
  const buf = img(); buf[0x33333] ^= 0xFF; buf[0x20] ^= 0x01; fs.writeFileSync(IMG, buf);
  const rc = await post('restaurar', { parte: 'codigo', frase: 'RESTAURAR CODIGO DE FABRICA' });
  ok(!rc.ok && /NAO bate/.test(rc.saida) && img()[0x33333] === BASE[0x33333], 'Restaurar código: conserta 0x33000 e acusa o setor 0 ainda estragado');
  const r0 = await post('restaurar', { parte: 'setor0', frase: 'GRAVAR SETOR 0 DE FABRICA' });
  ok(r0.ok && /CONCLUIDA/.test(r0.saida) && img().equals(BASE), 'Regravar setor 0: imagem = original');
  const re = await post('restaurar', { parte: 'codigo', forcar: true, frase: 'RESTAURAR CODIGO DE FABRICA' });
  ok(re.ok && /gravados e conferidos: 95/.test(re.saida) && img().equals(BASE), 'Ensaio pelo Studio: 95 setores regravados, imagem igual');
  // uma operação por vez
  const [a, b] = await Promise.all([post('restaurar', { parte: 'codigo' }), (async () => { await dormir(150); return post('status'); })()]);
  ok(a.ok && b.cod === 409 && /em andamento/.test(b.saida), 'Duas operações ao mesmo tempo: a segunda é recusada (409)');
  ok(listaBackups() === backupsAntes, 'Pasta de backups reais intacta');
})().catch((e) => { ok(false, 'erro: ' + e.message); }).finally(() => { srv.kill(); console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0); });
