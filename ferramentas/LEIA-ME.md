# Ferramentas comuns do projeto

Scripts e utilitários compartilhados pelas duas áreas (`firmware-novo/` e `studio/`) e pela `referencia/`. Regras de segurança e testes: `AGENTS.md` (ao lado e na raiz).

## Raiz (`ferramentas/`) — uso atual
- `caminhos.js`: mapa central das pastas do projeto (importado pelos scripts Node e pelo Studio).
- `externas.js`: localização de ferramentas externas (`CUBE_ARM_BIN`, `CUBE_POWERSHELL`, `CUBE_JAVA`).
- `cube-rom.ps1`: leitura, backup e gravação pelo **modo C (ROM)** + simulador offline (`-Simulador`), usado pelo painel "Firmware do pedal" do Studio.
- `cube-read.ps1`: leitura por SysEx (`0x23`) e classe MIDI C# base reutilizada pelos demais scripts.
- `cube-backup.ps1`: backup rápido de presets, amps e IRs por SysEx.
- `cube-dump.ps1`: dump de faixas de memória por SysEx.
- `cube-identify.ps1`: leitura da identidade USB/SysEx do pedal.
- `cube-medidor.ps1`: medição de CPU por bloco nos nós `0x17` e `0x13`.
- `cube-diag200.ps1`: leitura (só leitura) dos contadores e do fusível das versões de diagnóstico `diag200_*` do Plus 2.0.
- `testes/`: suíte automatizada (`rodar-todos.js`), integração/mutação do modo C e verificador de limites da documentação (`checar-docs.js`). Também: `teste-hook-docs.js` (hook dos limites de documentação) e `teste-ponte-simulador.js` (Studio → servidor → pedal simulado).

## Rodar os testes fora do PC de Gabriel (nuvem, Linux, Codespaces)
- Node 22 ou mais novo no PATH: `node ferramentas/testes/rodar-todos.js --rapido`. Não há `package.json`: nada a instalar para as suítes básicas.
- Studio no navegador: Playwright com Chromium (`require('playwright')`); sem ele a suíte é PULADA.
- Simulador × referência Java: `java` no PATH ou `CUBE_JAVA`.
- Build e gravação simulada: `CUBE_ARM_BIN` = pasta `bin` do Arm GNU Toolchain **15.3.rel2** (só essa versão) e `CUBE_POWERSHELL` (ou `pwsh` no PATH). Sem eles, 9 suítes ficam PULADAS e o resultado não vale como teste completo (`externas.js`).

## `legado/` — sondas pontuais e scripts superados
- `cube-twin-ram.ps1`: protótipo do Twin pela RAM (**inutilizável desde 07/12**: o patch `prototipos/motor-leve` foi removido; o script para logo no início).
- `cube-ram-sonda.ps1`, `rom-dump.ps1`: sondas únicas de RAM livre e dump da ROM (28–30/11).
- `cube-write-sector.ps1`, `cube-restore-bank.ps1`: gravação SysEx da Fase 4/6 (cancelada; hoje concentrada no Studio).
- `cube-sum.ps1`: gerador de quadros `0x24` (**opcode proibido no modo normal — só mostra os quadros; o `-Send` foi desativado em 09/12/2026**).
- `cube-diag105.ps1`: leitura dos contadores da `diag105_*` (linhagem 1.0.5 encerrada; movido para cá em 09/12/2026).
