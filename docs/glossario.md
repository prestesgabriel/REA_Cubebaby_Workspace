# Glossário do projeto

Movido do `AGENTS.md` em 2026-12-12 (tarefa O01). Os `⟨CONFIRMAR⟩` seguem pendentes (tarefa O05).

| Termo | Significado |
| --- | --- |
| mem 0 | Flash acessada por SysEx (gravar e apagar). Ver T3. |
| mem 4 | Acesso por SysEx sem conferência de endereço; usado para a RAM e para leituras de flash e ROM. Ver T1 e T6. |
| mem 5 | Presets. Ver T2. |
| modo C | Modo de gravação pela ROM, usado para recuperação, só pelo `ferramentas\cube-rom.ps1`. Não confundir com o firmware C. |
| firmware A / B / C | Variantes de fábrica (`.up`). O pedal é A; B e C nunca são gravados (T10). |
| Plus 2.0 | Firmware novo `cubebaby_plus_200`. |
| `diag200_*` | Builds de diagnóstico do Plus 2.0 (`diag200_fusivel`, `diag200_espera`), geradas por `diag200-construir.js`. |
| fusível | Proteção das builds de diagnóstico: com ele ativo, o pedal toca o som de fábrica. Fica fora do firmware final (decisão de 2026-12-10). |
| Teste B | A build `diag200_espera`. |
| N0 / N1 | Os 2 núcleos (L7). `no17` roda no N0 e `no13` no N1. |
| CB2 | Controle e presets do Plus 2.0 (`CB2_CTRL` na RAM; presets no setor `0x5F000`). |
| trampolim | Rotina na RAM (`0x80BC80`) que usa a ROM para gravar a flash `0x5F000` localmente (`cmdOp=1`). |
| RAM2 | Área da RAM com o código de fábrica do nó 13 ⟨CONFIRMAR: faixa de endereços⟩. |
| XIP | Execução de código direto da flash. |
| WFE | Instrução ARM "wait for event". |
| L1–L12 | Lacunas do firmware novo, em `firmware-novo/docs/plano-firmware-novo.md`. |
| `estado` | Base dos campos do DSP ⟨CONFIRMAR: é `0x834660`?⟩. |
| P.FX | Campos de efeitos (reverb, mod, delay) ⟨CONFIRMAR: endereço base⟩. |
| MV01 | Estrutura em `0x80BF40` ⟨CONFIRMAR: o que é⟩. |
| `sysex_tratador` | Função do firmware que trata SysEx; define os opcodes permitidos ⟨CONFIRMAR: onde consultar a lista⟩. |
| `SL_SPP`, WS102 | Termos de Bluetooth; ver `referencia/docs/bluetooth.md`. |
