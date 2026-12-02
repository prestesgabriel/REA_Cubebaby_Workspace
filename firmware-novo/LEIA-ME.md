# Firmware novo

Onde se cria o firmware modificado (fase 7). Regras de gravação e estado atual: `AGENTS.md` na raiz. Nada daqui vai ao pedal sem o OK de Gabriel na hora.

- `patch.js`: monta o firmware modificado a partir do `.up` A de `firmware-original/fabrica/` (precisa do compilador ARM 15.3.rel2, ver `ferramentas/externas.js`).
- `motor/`: motor de amp novo (Twin no slot 1); `motor/leve/` é a versão leve; `motor/pc/` testa o motor no PC.
- `teste-compilador/`: patch de teste do gancho (contador).
- `saidas/`: patches gerados (`firmware.up` + relatório), que o Studio lista no painel "Firmware do pedal".

A gravação no pedal é feita por `ferramentas/cube-rom.ps1` (modo C), chamado pelo Studio (`studio/servidor.js`).

Documentos do assunto em `docs/referencia/estado-atual/`: `plano-firmware-novo.md`, `motor-amp.md`, `roteiro-twin-leve.md`, `recuperacao-modo-c.md`.
