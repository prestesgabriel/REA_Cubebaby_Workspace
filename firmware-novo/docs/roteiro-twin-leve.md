# Roteiro: teste do Twin leve no pedal — CONCLUÍDO (01/12)

> Executado e aprovado por Gabriel em 01/12/2026. Detalhes técnicos em `motor-amp.md`, `descobertas/07` e `descobertas/08`.

## Resultado do teste no pedal (01/12, VERIFICADO 2x)
- **Backup prévio (modo C):** `backup\rom-modo-c-studio-20261201-212114` (2 leituras idênticas, SHA256 `BBBD06C5…`; código = `.up` A exceto `0x50000` antigo).
- **Flash do pedal:** setores `0x50000-0x51000` = parte fria `motor-leve` (4.236 B, SHA256 `4993086C…`, **sem gancho**, inerte ao ligar normal); cópia antes em `backup\gravacoes\20261201-212358_patch_4993086C`.
- **Descoberta no meio do teste:** na 1ª rodada pela RAM, o fusível disparou no 57º bloco com `-4.385 µs` (`4294962911` u32) porque `0x800168` era `xNextTaskUnblockTime` do FreeRTOS (salta conforme tarefas dormem/acordam), e não `xTickCount`. Desmontagem da ROM (`0xB4A0`/`0xA3DC`/`0xA068`) provou que o `xTickCount` real é **`0x801528`**.
- **Rodada final corrigida (`twin_leve.bin` 1.320 B, `BB0D54134DFE72FE…`, 18/18 OK offline):** sem mexer na flash, carregado na RAM e tocado com guitarra real por **93.188 blocos (~4 min)**:
  - Início: `716 µs` | Média: **`934 µs`** (**35,0% da CPU** de 2.667 µs; ~65% de folga) | Menor: `356 µs` | Maior: `2.151 µs` | > 2.000 µs: `15` (0,016%) | Fusível: **0 disparos**.
  - **Som:** aprovado por Gabriel ("ficou bom").

## Próximos passos (atualizado 02/12)
- **Versão permanente (Etapa 5.1) — PRONTA OFFLINE (`02/12`):** `firmware-novo/versoes/cubebaby_plus_101/` (receita; código em `dsp/amp/` e `sistema/base/`) gera `saidas/cubebaby_plus_101/firmware.up` (gancho `0x49A60` -> `0xC50000`, autocópia para RAM `0x8359C0`, 21/21 OK em `testes/teste-cubebaby_plus_101.js`, pilha 248 B). Falta gravar no pedal com OK explícito de Gabriel.
- **Versão 1.0.1:** depois de gravar `cubebaby_plus_101` no pedal e confirmar tocando estável, backup novo pelo modo C (flash inteira lida 2x) = **firmware-novo 1.0.1** (registrar na L3 de `plano-firmware-novo.md`).
- **Studio — PRONTO OFFLINE (`02/12`):** painel do slot 1 (`TYPE 1` = Twin Reverb: Gain, Bass, Mid, Treble, Presence, Master, seletor do knob Tone no pedal, `liveExtraWriteRequest` para bytes 13-15 no LIVE e salvamento de 16 B nos presets).
- **Pendentes da lista:** EQ de 4 bandas nos amps 2-9 e efeitos customizados (Etapa 5); tap tempo (plano, item 9); 2ª porta micro-USB e mistura do áudio do PC (esquema AB763 já conferido em 02/12: C3 0,047 µF e pot Mid 10k A).
