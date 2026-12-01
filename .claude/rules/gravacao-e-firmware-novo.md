---
paths:
  - "ferramentas/cube-rom.ps1"
  - "ferramentas/cube-write-sector.ps1"
  - "ferramentas/cube-restore-bank.ps1"
  - "ferramentas/cube-medidor.ps1"
  - "ferramentas/firmware-novo/**"
  - "ferramentas/testes/**"
  - "ferramentas/editor/servidor.js"
---
# Ferramentas de gravação e firmware novo
- Antes de mudar estes arquivos, ler `docs/referencia/estado-atual/recuperacao-modo-c.md` e `docs/referencia/estado-atual/plano-firmware-novo.md` (travas, frases de confirmação, ordem código → gancho).
- Depois de mudar, rodar `C:\Users\prest\tools\node\node.exe ferramentas\testes\rodar-todos.js` (sem hardware; no PC de Gabriel o `node` não está no PATH; fora dele, `node` e os programas de `ferramentas/externas.js`: sem compilador ARM 15.3.rel2 ou PowerShell, as suítes ficam PULADAS e o resultado não vale como teste completo) e registrar o resultado em `docs/referencia/descobertas/11-ferramentas-e-studio.md` (regras e índice em `docs/FINDINGS.md`).
- Nenhum envio ao pedal sem OK de Gabriel na hora (regras de segurança do `CLAUDE.md`).
