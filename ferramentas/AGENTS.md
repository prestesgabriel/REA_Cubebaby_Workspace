# Regras da pasta ferramentas

Valem junto com o `AGENTS.md` da raiz. **Não mover esta pasta** (os scripts e testes usam caminhos fixos; ver `caminhos.js`).
- **Gravação** (`cube-rom.ps1`, `cube-write-sector.ps1`, `cube-restore-bank.ps1`, `cube-medidor.ps1`) e **testes** (`testes/`): antes de mudar, ler `docs/referencia/estado-atual/recuperacao-modo-c.md` e `docs/referencia/estado-atual/plano-firmware-novo.md` (travas, frases de confirmação, ordem código → gancho).
- **Leitura do pedal** (`cube-read.ps1`, `cube-dump.ps1`, `cube-backup.ps1`, `cube-identify.ps1`): antes de mudar, ler `docs/referencia/estado-atual/studio-e-ferramentas.md` e `docs/referencia/estado-atual/pedal-usb-sysex-presets.md`.
- Depois de mudar um script de gravação, um teste, `firmware-novo/` ou `studio/servidor.js`, rodar `C:\Users\prest\tools\node\node.exe ferramentas\testes\rodar-todos.js` (sem hardware; no PC de Gabriel o `node` não está no PATH; fora dele, `node` e os programas de `externas.js`: sem compilador ARM 15.3.rel2 ou PowerShell, as suítes ficam PULADAS e o resultado não vale como teste completo) e registrar o resultado em `docs/referencia/descobertas/11-ferramentas-e-studio.md` (regras e índice em `docs/FINDINGS.md`).
- Nenhum envio ao pedal sem OK de Gabriel na hora (regras de segurança do `AGENTS.md` da raiz).
