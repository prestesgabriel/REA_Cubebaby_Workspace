// Servidor local do editor (sem dependencias). So escuta em 127.0.0.1.
// Uso: node servidor.js [caminho do .up de fabrica] [porta]
// O .up (opcional) e servido SOMENTE neste computador, em /firmware.up, para o modo offline do editor.
const http = require('http'), fs = require('fs'), path = require('path');
const dir = __dirname;
const upPath = process.argv[2] || 'C:/Users/prest/OneDrive/Desktop/Musica/CubeSuite/bin/up/cubebaby_A_20220706.up';
const port = parseInt(process.argv[3] || '8765', 10);
const types = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.json': 'application/json' };
http.createServer((req, res) => {
  const url = decodeURIComponent((req.url || '/').split('?')[0]);
  if (url === '/firmware.up') {
    if (!fs.existsSync(upPath)) { res.writeHead(404); return res.end('firmware .up nao encontrado'); }
    res.writeHead(200, { 'Content-Type': 'application/octet-stream', 'Cache-Control': 'no-store' }); return fs.createReadStream(upPath).pipe(res);
  }
  const file = path.normalize(path.join(dir, url === '/' ? 'index.html' : url));
  if (!file.startsWith(dir) || !fs.existsSync(file) || fs.statSync(file).isDirectory()) { res.writeHead(404); return res.end('nao encontrado'); }
  res.writeHead(200, { 'Content-Type': types[path.extname(file)] || 'application/octet-stream', 'Cache-Control': 'no-store' });
  fs.createReadStream(file).pipe(res);
}).listen(port, '127.0.0.1', () => console.log('Editor Cube Baby em http://localhost:' + port + '  (Ctrl+C para parar)'));
