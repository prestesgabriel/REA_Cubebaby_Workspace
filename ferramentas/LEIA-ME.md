# Ferramentas comuns do projeto

Scripts e utilitários compartilhados pelas três áreas (`firmware-original/`, `firmware-novo/` e `studio/`). Regras de segurança e testes: `AGENTS.md` (ao lado e na raiz).

## Raiz (`ferramentas/`) — uso atual
- `caminhos.js`: mapa central das pastas do projeto (importado pelos scripts Node e pelo Studio).
- `externas.js`: localização de ferramentas externas (`CUBE_ARM_BIN`, `CUBE_POWERSHELL`, `JAVA`).
- `cube-rom.ps1`: leitura, backup e gravação pelo **modo C (ROM)** + simulador offline (`-Simulador`), usado pelo painel "Firmware do pedal" do Studio.
- `cube-read.ps1`: leitura por SysEx (`0x23`) e classe MIDI C# base reutilizada pelos demais scripts.
- `cube-backup.ps1`: backup rápido de presets, amps e IRs por SysEx.
- `cube-dump.ps1`: dump de faixas de memória por SysEx.
- `cube-identify.ps1`: leitura da identidade USB/SysEx do pedal.
- `cube-medidor.ps1`: medição de CPU por bloco nos nós `0x17` e `0x13`.
- `testes/`: suíte automatizada (`rodar-todos.js`), integração/mutação do modo C e verificador de limites da documentação (`checar-docs.js`).

## `legado/` — sondas pontuais e scripts superados
- `cube-twin-ram.ps1`: protótipo do Twin pela RAM (superado pelas versões permanentes `cubebaby_plus_10x`).
- `cube-ram-sonda.ps1`, `rom-dump.ps1`: sondas únicas de RAM livre e dump da ROM (28–30/11).
- `cube-write-sector.ps1`, `cube-restore-bank.ps1`: gravação SysEx da Fase 4/6 (cancelada; hoje concentrada no Studio).
- `cube-sum.ps1`: gerador de quadros `0x24` (**opcode proibido no modo normal — só registro, nunca enviar com `-Send`**).
