// Servidor local do editor (sem dependencias). So escuta em 127.0.0.1.
// Uso: node servidor.js [caminho do .up de fabrica] [porta]
// O .up (opcional) e servido SOMENTE neste computador, em /firmware.up, para o modo offline do editor.
//
// Ponte do FIRMWARE (painel "Firmware do pedal" do Studio): o navegador nao fala com o disco do modo C
// (o Chrome bloqueia acesso a discos USB), entao o Studio pede aqui e este servidor roda a ferramenta ja
// validada ferramentas\cube-rom.ps1. Travas da ponte:
//  - so pedidos POST vindos do proprio Studio (Origin = este servidor) e com a senha interna (/api/token);
//  - so acoes de uma lista fechada, com argumentos montados aqui (nada do navegador vira comando);
//  - patches so de firmware-novo\saidas\<nome> (nome simples, sem caminhos);
//  - gravar e voltar exigem a frase exata, conferida aqui contra o SHA256 do firmware.up;
//  - uma operacao por vez.
const http = require('http'), fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawn } = require('child_process');
const dir = __dirname;
const upPath = process.argv[2] || 'C:/Users/prest/OneDrive/Desktop/Musica/CubeSuite/bin/up/cubebaby_A_20220706.up';
const port = parseInt(process.argv[3] || '8765', 10);
const types = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.json': 'application/json', '.png': 'image/png' };

const CAM = require('../ferramentas/caminhos.js'); // pastas do projeto (studio/, ferramentas/, firmware-novo/, backup/)
const RAIZ = CAM.RAIZ;
const CUBE_ROM = CAM.CUBE_ROM;
const PATCHES = process.env.CUBE_PATCHES_DIR ? path.resolve(process.env.CUBE_PATCHES_DIR) : path.join(CAM.FIRMWARE_NOVO, 'saidas');
const TOKEN = crypto.randomBytes(16).toString('hex');
const ORIGENS = new Set(['http://localhost:' + port, 'http://127.0.0.1:' + port]);
// Testes automatizados: com a variável CUBE_ROM_SIMULADOR = imagem de 512 KB, toda chamada usa o pedal SIMULADO
// (cube-rom.ps1 -Simulador) e os backups vão para a pasta da imagem. Sem a variável, nada muda.
const SIMULADOR = process.env.CUBE_ROM_SIMULADOR ? path.resolve(process.env.CUBE_ROM_SIMULADOR) : null;
if (SIMULADOR) console.log('MODO SIMULADOR: o firmware vai para a imagem ' + SIMULADOR + ' (nenhum pedal é acessado)');
let ocupado = false;

const aspas = (s) => "'" + String(s).replace(/'/g, "''") + "'";
// roda o cube-rom.ps1 com argumentos montados aqui; devolve { ok, saida }
function cubeRom(args, limiteMs = 15 * 60 * 1000) {
  if (SIMULADOR) args = [...args, '-Simulador', SIMULADOR];
  return new Promise((res) => {
    // nomes de parâmetro (só os fixos deste arquivo, ex.: -Acao) vão sem aspas; valores sempre entre aspas simples
    const cmd = '[Console]::OutputEncoding=[Text.Encoding]::UTF8; & ' + aspas(CUBE_ROM) + ' ' + args.map((a) => /^-(Acao|Inicio|Tamanho|Saida|Pasta|Confirmar|Setor|Arquivo|Codigo|Parte|Forcar|Simulador)$/.test(a) ? a : aspas(a)).join(' ') + '; exit 0';
    const exe = require('../ferramentas/externas.js').powershell();
    if (!exe) return res({ ok: false, saida: 'PowerShell não encontrado neste computador: o cube-rom.ps1 não pode rodar (nada foi enviado ao pedal).' });
    const p = spawn(exe, ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command', cmd], { cwd: path.dirname(CUBE_ROM), windowsHide: true });
    // sem isto, um erro ao iniciar o PowerShell derrubava o servidor inteiro
    p.on('error', (e) => { clearTimeout(t); res({ ok: false, saida: 'não foi possível iniciar o PowerShell: ' + e.message + ' (nada foi enviado ao pedal)' }); });
    let out = ''; p.stdout.on('data', (d) => out += d.toString('utf8')); p.stderr.on('data', (d) => out += d.toString('utf8'));
    const t = setTimeout(() => { p.kill(); out += '\n[tempo esgotado]'; }, limiteMs);
    p.on('close', () => { clearTimeout(t); const erro = /FullyQualifiedErrorId|^\s*\+ |Exception|\[tempo esgotado\]/m.test(out); res({ ok: !erro, saida: out.replace(/\r/g, '').trim() }); });
  });
}
function sha8(f) { return crypto.createHash('sha256').update(fs.readFileSync(f)).digest('hex').slice(0, 8).toUpperCase(); }
function pastaPatch(nome) {
  if (typeof nome !== 'string' || !/^[A-Za-z0-9._-]{1,64}$/.test(nome) || nome.startsWith('.')) throw new Error('nome de patch inválido');
  const p = path.join(PATCHES, nome); if (path.dirname(p) !== PATCHES || !fs.existsSync(path.join(p, 'firmware.up'))) throw new Error('patch não encontrado: ' + nome);
  return p;
}
function listarPatches() {
  if (!fs.existsSync(PATCHES)) return [];
  return fs.readdirSync(PATCHES, { withFileTypes: true }).filter((e) => e.isDirectory() && /^[A-Za-z0-9._-]{1,64}$/.test(e.name) && fs.existsSync(path.join(PATCHES, e.name, 'firmware.up')))
    .map((e) => { const p = path.join(PATCHES, e.name); const rel = path.join(p, 'relatorio.txt');
      return { nome: e.name, sha8: sha8(path.join(p, 'firmware.up')), relatorio: fs.existsSync(rel) ? fs.readFileSync(rel, 'utf8') : '' }; });
}
function carimbo() { const d = new Date(), z = (n) => String(n).padStart(2, '0'); return `${d.getFullYear()}${z(d.getMonth() + 1)}${z(d.getDate())}-${z(d.getHours())}${z(d.getMinutes())}${z(d.getSeconds())}`; }

const ACOES = {
  // modo C presente? (só lê a identidade do disco)
  async status() { return cubeRom(['-Acao', 'info']); },
  // backup da flash inteira (512 KB) lido 2x; só leitura
  async backup() {
    const c = await cubeRom(['-Acao', 'config']); if (!c.ok) return c;
    const pasta = SIMULADOR ? path.join(path.dirname(SIMULADOR), 'backup-sim-' + carimbo()) : path.join(RAIZ, 'backup', 'rom-modo-c-studio-' + carimbo()); fs.mkdirSync(pasta, { recursive: true });
    const saidas = [];
    for (const k of [1, 2]) { const f = path.join(pasta, `flash_0x00000-0x80000_leitura${k}.bin`); const r = await cubeRom(['-Acao', 'ler', '-Inicio', '0x0', '-Tamanho', '0x80000', '-Saida', f]); saidas.push(r.saida); if (!r.ok) return { ok: false, saida: saidas.join('\n') }; }
    const h = [1, 2].map((k) => crypto.createHash('sha256').update(fs.readFileSync(path.join(pasta, `flash_0x00000-0x80000_leitura${k}.bin`))).digest('hex'));
    const ok = h[0] === h[1]; fs.writeFileSync(path.join(pasta, 'SHA256.txt'), h.map((x, i) => `${x}  leitura${i + 1}`).join('\r\n') + '\r\n');
    return { ok, saida: saidas.join('\n') + `\n\n${ok ? 'BACKUP OK: as 2 leituras são iguais' : 'ATENÇÃO: as 2 leituras DIFEREM'} (SHA256 ${h[0].slice(0, 16)}…)\nPasta: ${pasta}` };
  },
  async patches() { return { ok: true, patches: listarPatches() }; },
  async plano(c) { return cubeRom(['-Acao', 'gravar-patch', '-Pasta', pastaPatch(c.patch)]); },
  async gravar(c) {
    const p = pastaPatch(c.patch), frase = 'GRAVAR PATCH ' + sha8(path.join(p, 'firmware.up'));
    if (String(c.frase || '').trim().replace(/\s+/g, ' ').toUpperCase() !== frase) return { ok: false, saida: 'Frase não confere. Nada foi enviado.' };
    return cubeRom(['-Acao', 'gravar-patch', '-Pasta', p, '-Confirmar', frase]);
  },
  // recuperação: regrava a área de código (0x1000-0x5FFFF) ou só o setor 0 com o conteúdo do .up A.
  // Sem frase = só mostra o plano; com frase = precisa ser exatamente a da parte escolhida.
  async restaurar(c) {
    const FRASES = { codigo: 'RESTAURAR CODIGO DE FABRICA', setor0: 'GRAVAR SETOR 0 DE FABRICA' };
    if (!Object.prototype.hasOwnProperty.call(FRASES, c.parte)) return { ok: false, saida: 'Parte inválida (codigo ou setor0). Nada foi enviado.' };
    const args = ['-Acao', 'restaurar-fabrica', '-Parte', c.parte]; if (c.forcar === true) args.push('-Forcar');
    if (c.frase === undefined || c.frase === null || c.frase === '') return cubeRom(args);
    if (String(c.frase).trim().replace(/\s+/g, ' ').toUpperCase() !== FRASES[c.parte]) return { ok: false, saida: 'Frase não confere. Nada foi enviado.' };
    return cubeRom([...args, '-Confirmar', FRASES[c.parte]]);
  },
  // volta os setores do patch ao conteúdo de fábrica (gancho primeiro), pelo gravar-setor -Codigo já validado
  async voltar(c) {
    const p = pastaPatch(c.patch), frase = 'VOLTAR FABRICA ' + sha8(path.join(p, 'firmware.up'));
    if (String(c.frase || '').trim().replace(/\s+/g, ' ').toUpperCase() !== frase) return { ok: false, saida: 'Frase não confere. Nada foi enviado.' };
    const g = path.join(p, 'gravacao'); if (!fs.existsSync(g)) return { ok: false, saida: 'Veja o plano do patch antes (ele prepara as cópias de fábrica). Nada foi enviado.' };
    const ehGancho = (s) => s === 0x46000 || s === 0x49000;
    const setores = fs.readdirSync(g).map((f) => f.match(/^fabrica_0x([0-9a-f]{5})\.bin$/)).filter(Boolean).map((m) => parseInt(m[1], 16))
      .sort((a, b) => (ehGancho(a) && !ehGancho(b)) ? -1 : (!ehGancho(a) && ehGancho(b)) ? 1 : b - a);
    if (!setores.length) return { ok: false, saida: 'Nenhuma cópia de fábrica no patch. Nada foi enviado.' };
    const saidas = [];
    for (const s of setores) { const hx = '0x' + s.toString(16);
      const r = await cubeRom(['-Acao', 'gravar-setor', '-Codigo', '-Setor', hx, '-Arquivo', path.join(g, 'fabrica_0x' + s.toString(16).padStart(5, '0') + '.bin'), '-Confirmar', 'GRAVAR CODIGO ' + hx]);
      saidas.push(`== setor ${hx}\n` + r.saida); if (!r.ok) return { ok: false, saida: saidas.join('\n') + '\nParei neste setor.' }; }
    return { ok: true, saida: saidas.join('\n') + '\n\nSETORES DO PATCH DE VOLTA AO CONTEÚDO DE FÁBRICA.' };
  },
};

function api(req, res, nome) {
  const responder = (cod, obj) => { res.writeHead(cod, { 'Content-Type': 'application/json; charset=utf-8', 'Cache-Control': 'no-store' }); res.end(JSON.stringify(obj)); };
  if (nome === 'token' && req.method === 'GET') return responder(200, { token: TOKEN });
  if (req.method !== 'POST') return responder(405, { ok: false, saida: 'método não permitido' });
  if (!ORIGENS.has(req.headers.origin) || req.headers['x-studio-token'] !== TOKEN || !/^application\/json/.test(req.headers['content-type'] || '')) return responder(403, { ok: false, saida: 'pedido recusado (só o Studio deste computador pode usar a ponte)' });
  const acao = ACOES[nome]; if (!acao) return responder(404, { ok: false, saida: 'ação desconhecida' });
  let corpo = ''; req.on('data', (d) => { corpo += d; if (corpo.length > 4096) req.destroy(); });
  req.on('end', async () => {
    if (ocupado) return responder(409, { ok: false, saida: 'Outra operação de firmware está em andamento.' });
    ocupado = true;
    try { responder(200, await acao(JSON.parse(corpo || '{}'))); }
    catch (e) { responder(400, { ok: false, saida: 'Erro: ' + e.message + '. Nada foi enviado.' }); }
    finally { ocupado = false; }
  });
}

http.createServer((req, res) => {
  // endereço com % malformado (ex.: /%E0) fazia o decodeURIComponent lançar URIError e derrubava o servidor (09/12)
  let url;
  try { url = decodeURIComponent((req.url || '/').split('?')[0]); }
  catch (e) { res.writeHead(400, { 'Content-Type': 'text/plain; charset=utf-8' }); return res.end('endereco invalido'); }
  if (url.startsWith('/api/firmware/')) return api(req, res, url.slice('/api/firmware/'.length));
  if (url === '/firmware.up') {
    if (!fs.existsSync(upPath)) { res.writeHead(404); return res.end('firmware .up nao encontrado'); }
    res.writeHead(200, { 'Content-Type': 'application/octet-stream', 'Cache-Control': 'no-store' }); return fs.createReadStream(upPath).pipe(res);
  }
  const file = path.normalize(path.join(dir, url === '/' ? 'studio.html' : url));
  if (!file.startsWith(dir) || !fs.existsSync(file) || fs.statSync(file).isDirectory()) { res.writeHead(404); return res.end('nao encontrado'); }
  res.writeHead(200, { 'Content-Type': types[path.extname(file)] || 'application/octet-stream', 'Cache-Control': 'no-store' });
  fs.createReadStream(file).pipe(res);
}).listen(port, '127.0.0.1', () => console.log('Editor Cube Baby em http://localhost:' + port + '  (Ctrl+C para parar)'));
