# Cube Baby Studio

Editor do pedal no navegador (Web MIDI com SysEx, Chrome ou Edge). Regras e estado atual: `AGENTS.md` na raiz.

- Abrir: `node studio/servidor.js "referencia/fabrica/10. Firmwares 7.6.22 (A, B and C)/cubebaby_A_20220706.up"` e acessar http://localhost:8765/studio.html (no PC de Gabriel, `C:\Users\prest\tools\node\node.exe` no lugar de `node`).
- `studio.html` (o Studio), `index.html` (editor técnico), `protocolo.js` (SysEx, com as travas de escrita), `simulador.js` (aba Ouvir do `index.html`), `simulador-v2.js` (audição estéreo 48 kHz do `studio.html`), `servidor.js` (ponte para o `ferramentas/cube-rom.ps1` e os patches de `firmware-novo/saidas/`).
- `testes/`: testes offline (`teste-*.js` e `quadros-ps.ps1`), rodados por `ferramentas/testes/rodar-todos.js`.
- `imagens/`: fotos do Studio usadas no `README.md`. `antigos/`: versões antigas, só registro. `fotos/` e `testes/fotos/`: capturas do cabeçalho em 5 larguras de tela (08/12), só registro visual; nenhum código as usa.

- `docs/`: `studio-e-ferramentas.md` (e protocolo do pedal em `referencia/docs/pedal-usb-sysex-presets.md`).
