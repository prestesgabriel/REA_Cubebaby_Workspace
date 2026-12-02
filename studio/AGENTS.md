# Regras da pasta studio (Cube Baby Studio e protocolo)

Valem junto com o `AGENTS.md` da raiz.
- Antes de mudar, ler `docs/referencia/estado-atual/studio-e-ferramentas.md` e `docs/referencia/estado-atual/pedal-usb-sysex-presets.md`; para amps, IR e efeitos, `docs/referencia/estado-atual/dsp-amps-ir-efeitos.md`.
- Escrever no pedal só pelas funções com trava do `protocolo.js`; 0x24 é proibido.
- `servidor.js` grava firmware: antes de mudá-lo, ler também `recuperacao-modo-c.md` e `plano-firmware-novo.md`, e depois rodar os testes (ver `ferramentas/AGENTS.md`).
- Nenhum envio ao pedal sem OK de Gabriel na hora (regras de segurança do `AGENTS.md` da raiz).
