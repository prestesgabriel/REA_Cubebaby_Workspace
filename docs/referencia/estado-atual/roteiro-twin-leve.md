# Roteiro: teste do Twin leve no pedal — CONCLUÍDO (01/12)

> Executado e aprovado por Gabriel em 01/12/2026. Detalhes técnicos em `motor-amp.md`, `descobertas/07` e `descobertas/08`.

## Resultado do teste no pedal (01/12, VERIFICADO 2x)
- **Backup prévio (modo C):** `backup\rom-modo-c-studio-20261201-212114` (2 leituras idênticas, SHA256 `BBBD06C5…`; código = `.up` A exceto `0x50000` antigo).
- **Flash do pedal:** setores `0x50000-0x51000` = parte fria `motor-leve` (4.236 B, SHA256 `4993086C…`, **sem gancho**, inerte ao ligar normal); cópia antes em `backup\gravacoes\20261201-212358_patch_4993086C`.
- **Descoberta no meio do teste:** na 1ª rodada pela RAM, o fusível disparou no 57º bloco com `-4.385 µs` (`4294962911` u32) porque `0x800168` era `xNextTaskUnblockTime` do FreeRTOS (salta conforme tarefas dormem/acordam), e não `xTickCount`. Desmontagem da ROM (`0xB4A0`/`0xA3DC`/`0xA068`) provou que o `xTickCount` real é **`0x801528`**.
- **Rodada final corrigida (`twin_leve.bin` 1.320 B, `BB0D54134DFE72FE…`, 18/18 OK offline):** sem mexer na flash, carregado na RAM e tocado com guitarra real por **93.188 blocos (~4 min)**:
  - Início: `716 µs` | Média: **`934 µs`** (**35,0% da CPU** de 2.667 µs; ~65% de folga) | Menor: `356 µs` | Maior: `2.151 µs` | > 2.000 µs: `15` (0,016%) | Fusível: **0 disparos**.
  - **Som:** aprovado por Gabriel ("ficou bom").

## Próximos passos (decidir com Gabriel)
- **Versão permanente (Etapa 5.1):** projetar o patch com gancho na flash (setor `0x49000`) que copia o laço quente para a RAM (`0x8359C0`) na 1ª chamada e usa o estado em `0x8358A8` (sem precisar carregar via PC).
- **Versão 1.0.1:** depois de gravar a versão permanente e confirmar tocando estável, backup novo pelo modo C (flash inteira lida 2x) = **firmware-novo 1.0.1** (registrar na L3 de `plano-firmware-novo.md`).
- **Studio:** painel do slot 1 (Bass, Mid, Treble, Presence, Master e banda do knob Tone nos bytes 13-15 do preset).
- **Pendentes da lista:** EQ de 4 bandas nos amps 2-9; tap tempo (plano, item 9); conferir o esquema do Twin (C3 e ligação do pot de médios); 2ª porta micro-USB e mistura do áudio do PC.
