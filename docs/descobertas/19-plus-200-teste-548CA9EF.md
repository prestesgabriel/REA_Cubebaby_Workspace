# 19. Plus 2.0: teste do `548CA9EF` no pedal (13/12)

> Registro de descobertas (parte do [FINDINGS](../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [cubebaby-plus-200.md](../../firmware-novo/docs/cubebaby-plus-200.md). Continuação do [17](17-plus-200-cpu-xip.md), que chegou ao limite de tamanho.

- **13/12** · `RELATO (Gabriel)` · **`548CA9EF` liga, mas não serve para tocar.** Sintomas:
  - som limpo com tudo desligado; picota e estala com efeitos ligados, em LIVE e em PRESET;
  - o footswitch C acende o LED, mas ligar ou desligar o Amp não muda o som;
  - girar o knob de amp não troca o amp, e nenhuma luz muda;
  - gain e tone sem efeito;
  - Delay e Mod "não funcionam direito" (sem detalhe).
  - *Fonte:* mensagens de Gabriel em 13/12
  - *Estado / como validar:* pedal restaurado para fábrica (entrada abaixo); Delay/Mod ainda sem diagnóstico
- **13/12** · `VERIFICADO 2x (pedal, só leitura 0x11/0x23 pelo cube-diag200.ps1)` · **Os estouros crescem com os efeitos no N1.** Por situação (cada linha = 2 leituras de ~85 blocos):

  | Situação | `no13` (relógio do N1) | IR | REV | Estouros |
  | --- | --- | --- | --- | --- |
  | tudo desligado | `654`/`691 µs` | 0 | 0 | 2 em ~85 (~2%) |
  | só Amp (footswitch C) | `315`/`475 µs` | 0 | 0 | 0 em ~88 |
  | Amp + footswitch A (IR + REV), 2 vezes | `1.975–2.213 µs` | `1.195 µs` | `325–365 µs` | 20–21 em ~85 (~23%) |

  - o footswitch A liga IR e REV juntos, por projeto (`presets_ext.c`, `cb2_sync_controls`); por isso a medição "Amp + IR" saiu igual à de "Amp + IR + REV";
  - a média do `no13` fica abaixo de 2.600 µs, mas ~1 em 4 blocos passa dele: alguns blocos demoram muito mais que outros. A causa dessa variação ainda é `SUPOSIÇÃO` (espera pelo mutex XIP);
  - o bloco AMP marca `318–587 µs` mesmo sem fazer nada (entrada abaixo): é custo de chamada e espera, não de áudio.
  - *Fonte:* saída do `ferramentas/cube-diag200.ps1` em 13/12, 18:22–18:47
  - *Estado / como validar:* com o Studio aberto, a leitura falha ("não respondeu à identidade"); fechar o Studio antes de ler
- **13/12** · `VERIFICADO (código + pedal)` · **Causa do Amp mudo:** `cb2_amp_processar` (flash, `amp_orig.c`) chama `cb2_ramdsp_amp_full`, que envia o `CB2_RAMDSP_OP_AMP_FULL` (4) ao blob `0x81528C`. A `cb2_ramdsp_entrada` (`ram_dsp.c`) não trata mais o 4: o pedido volta sem fazer nada e `cb2_ramdsp_amp_full` devolve 1. Com isso, HPF, `ORIG_AMP_RAM`, EQ3, master e clipper nunca rodam; gain, tone e tipo de amp mudam valores que ninguém usa. O `AMP_FULL` entrou no blob em 13/12 (F08) e saiu ao juntar o N1 em `NO13_TUDO`
  - *Fonte:* `amp_orig.c:220`, `ram_dsp_ponte.c:102`, `ram_dsp.c` (só trata `REV_PROC` e `NO13_TUDO`); teste de Gabriel (footswitch C não muda o som)
  - *Estado / como validar:* não corrigir só religando o 4: o amp somaria tempo ao N1, que já estoura sem ele. Proposta: Amp de volta no N0 (como na fábrica; `no17` mediu `1.097–1.616 µs`) e N1 só com IR/Mod/Delay/Reverb, com conta de orçamento antes de mexer
- **13/12** · `VERIFICADO 2x (modo C, OK de Gabriel)` · **Restaurado para fábrica.**
  - backup antes, 2x: `backup\rom-modo-c-20261213-1905` (`737609B5…`). Diferenças para o pós-gravação das 16:23: só `0x5F000–0x5FFFF` (presets CB2) e 4 bytes em `0x7D038` (T5);
  - `restaurar-fabrica -Parte codigo`: 12 setores gravados e conferidos, 83 já iguais; `0x0–0x60000` lido 2x = `.up A`;
  - cópias dos setores anteriores em `backup\gravacoes\20261213-185358_fabrica_codigo`.
  - *Fonte:* saída do `cube-rom.ps1`
  - *Estado / como validar:* `RELATO (Gabriel)`: na 1ª ligada não funcionou normal; minutos depois voltou ao normal, sem nova gravação. A flash já era igual à de 16:23 (código = `.up A` = fábrica de 29/11; dados iguais, fora 4 bytes em `0x7D000`)
