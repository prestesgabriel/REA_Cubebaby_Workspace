# 19. Plus 2.0: teste do `548CA9EF` no pedal (13/12)

> Registro de descobertas (parte do [FINDINGS](../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [cubebaby-plus-200.md](../../firmware-novo/docs/cubebaby-plus-200.md). Continuação do [17](17-plus-200-cpu-xip.md), que chegou ao limite de tamanho.

- **13/12** · `RELATO (Gabriel)` · **`548CA9EF` liga, mas não serve para tocar.** Sintomas:
  - som limpo com tudo desligado; picota e estala com efeitos ligados, em LIVE e em PRESET;
  - o footswitch C acende o LED, mas ligar ou desligar o Amp não muda o som;
  - girar o knob de amp não troca o amp, e nenhuma luz muda;
  - gain e tone sem efeito;
  - Delay: "chiado picotado, parecia sem memória"; Mod "não funciona direito" (sem detalhe).
  - *Fonte:* mensagens de Gabriel em 13/12
  - *Estado / como validar:* pedal restaurado para fábrica (entrada abaixo); Delay/Mod ainda sem diagnóstico
- **13/12** · `VERIFICADO 2x (pedal, só leitura 0x11/0x23 pelo cube-diag200.ps1)` · **Tempos por situação** (a contagem de estouros do N1 é artefato; ver o fim desta entrada). Por situação (cada linha = 2 leituras de ~85 blocos):

  | Situação | `no13` (relógio do N1) | IR | REV | Estouros |
  | --- | --- | --- | --- | --- |
  | tudo desligado | `654`/`691 µs` | 0 | 0 | 2 em ~85 (~2%) |
  | só Amp (footswitch C) | `315`/`475 µs` | 0 | 0 | 0 em ~88 |
  | Amp + footswitch A (IR + REV), 2 vezes | `1.975–2.213 µs` | `1.195 µs` | `325–365 µs` | 20–21 em ~85 (~23%) |

  - o footswitch A liga IR e REV juntos, por projeto (`presets_ext.c`, `cb2_sync_controls`); por isso a medição "Amp + IR" saiu igual à de "Amp + IR + REV";
  - **os estouros do N1 não provam sobrecarga:** o `no13` entra na contagem pelo `tempo_us()`, que no N1 só anda de 1 em 1 ms (`ganchos_200.c:54`, `sub = 0` com o SysTick do N1 em `0xFFFFFF`). Um bloco de 2,2 ms real é lido como 2.000 ou 3.000 µs, e 3.000 sai em ~20% dos blocos, como o observado. Pelo relógio exato do N1, o `no13` ficou em `1.975–2.213 µs`, abaixo de 2.600. Sobrecarga real nos cortes: não provada, mas também não descartada: o `cpuN0` (relógio exato do N0) leu `3.040 µs` (Amp + A) e `2.437 µs` (tudo desligado), com o Amp sem fazer nada. Segue suspeito o caminho rápido do `cb2_no13`, que roda código da flash sem o mutex (contenção XIP de 08/12);
  - o bloco AMP marca `318–587 µs` mesmo sem fazer nada (entrada abaixo): é custo de chamada e espera, não de áudio.
  - *Fonte:* saída do `ferramentas/cube-diag200.ps1` em 13/12, 18:22–18:47
  - *Estado / como validar:* com o Studio aberto, a leitura falha ("não respondeu à identidade"); fechar o Studio antes de ler
- **13/12** · `VERIFICADO (código + pedal)` · **Causa do Amp mudo:** `cb2_amp_processar` (flash, `amp_orig.c`) chama `cb2_ramdsp_amp_full`, que envia o `CB2_RAMDSP_OP_AMP_FULL` (4) ao blob `0x81528C`. A `cb2_ramdsp_entrada` (`ram_dsp.c`) não trata mais o 4: o pedido volta sem fazer nada e `cb2_ramdsp_amp_full` devolve 1. Com isso, HPF, `ORIG_AMP_RAM`, EQ3, master e clipper nunca rodam; gain, tone e tipo de amp mudam valores que ninguém usa. O `AMP_FULL` entrou no blob em 13/12 (F08) e saiu ao juntar o N1 em `NO13_TUDO`. O Amp já roda no N0: `cb2_calcular_corte` (`cb2_proto.h`) põe o corte entre Amp e IR, e o `no17` roda `[0, corte)`
  - *Fonte:* `amp_orig.c:220`, `ram_dsp_ponte.c:102`, `ram_dsp.c` (só trata `REV_PROC` e `NO13_TUDO`); teste de Gabriel (footswitch C não muda o som)
  - *Estado / como validar:* corrigir tratando o 4 no blob; conferir o orçamento do N0 (`no17` `1.097–1.616 µs` com o Amp sem fazer nada; o `6D35BE7F` mediu AMP `430 µs`)
- **13/12** · `VERIFICADO 2x (modo C, OK de Gabriel)` · **Restaurado para fábrica.**
  - backup antes, 2x: `backup\rom-modo-c-20261213-1905` (`737609B5…`). Diferenças para o pós-gravação das 16:23: só `0x5F000–0x5FFFF` (presets CB2) e 4 bytes em `0x7D038` (T5);
  - `restaurar-fabrica -Parte codigo`: 12 setores gravados e conferidos, 83 já iguais; `0x0–0x60000` lido 2x = `.up A`;
  - cópias dos setores anteriores em `backup\gravacoes\20261213-185358_fabrica_codigo`.
  - *Fonte:* saída do `cube-rom.ps1`
  - *Estado / como validar:* `RELATO (Gabriel)`: na 1ª ligada não funcionou normal; minutos depois voltou ao normal, sem nova gravação. A flash já era igual à de 16:23 (código = `.up A` = fábrica de 29/11; dados iguais, fora 4 bytes em `0x7D000`)
- **13/12** · `SUPOSIÇÃO` · **Os efeitos do Plus 2.0 nunca tinham sido ouvidos antes do `548CA9EF`:** nos testes anteriores o fusível devolvia o som de fábrica. Os cortes e o chiado do Delay podem vir do próprio áudio dos blocos (memória ou cálculo), e não da falta de CPU
  - *Fonte:* entradas de 08/12 e 13/12 no [17](17-plus-200-cpu-xip.md) ("fusível disparou"); relato de Gabriel
  - *Estado / como validar:* testar Delay, Reverb e Mod no PC (teste do DSP com gcc do w64devkit) e conferir se as áreas de RAM deles (`0x80F28A`, `0x8184C4`, `0x8194A0`) ficam livres com a fábrica em modo 2
- **13/12** · `VERIFICADO (host gcc 16.2 do w64devkit)` · **No PC, os algoritmos do DSP estão certos:** o teste C do `teste-cubebaby_plus_200.js` rodou pela 1ª vez no Windows (`w64devkit\w64devkit\bin` no PATH) e passou: 9 amps + IR, 6 modulações, 3 delays, 5 reverbs, 120 cadeias, presets e knobs. Ajustes só no teste: knobs lidos em 8 chamadas (o caminho rápido do F08 lê 1 bloco em 8) e casts para `double` (`-Wdouble-promotion` do gcc 16). Logo, o chiado do Delay e os cortes vêm do que só existe no pedal (endereços fixos, blobs, dois núcleos)
  - *Fonte:* saída do teste em 13/12; o Smart App Control às vezes bloqueia o `.exe` ("Permission denied"): recompilar resolve
  - *Estado / como validar:* teste no pedal de cada efeito sozinho, com OK de Gabriel
- **13/12** · `VERIFICADO (literais do .up A) / SUPOSIÇÃO (resto da fábrica)` · **Memória dos efeitos = a dos efeitos de fábrica:** o Delay de fábrica (`0x832484`) usa a linha `0x80F28A–0x81728A` e o estado `0x81728C–0x8172B7`; o Reverb, `0x819308–0x819388`; a Mod, `0x819306`, `0x819338–0x819488`. O blob `0x81528C` fica no fim da linha de fábrica, que só o Delay de fábrica usa (e ele não roda no modo 2). Nada nessas faixas é usado pelo nosso código fora do papel previsto
  - *Fonte:* busca de ponteiros nos literais do código de fábrica de Delay/Reverb/Mod no .up A (`caminhos.js` → `UP_A`)
  - *Estado / como validar:* a busca no .up inteiro dá muitos falsos positivos (cabeçalhos e tabelas); falta o decompilado do Original para fechar
- **13/12** · `VERIFICADO (build ARM + testes offline)` · **Correções do Amp e do Delay no N0:**
  - Amp: `amp_orig.c` não chama mais o blob; roda na flash com o mutex pego, como no `6D35BE7F` (AMP `430 µs`, N0 `1.286 µs`);
  - saíram as pontes dos pedidos 2, 3 e 4 (`no13_in`, `no13_out`, `amp_full`), que o blob não tratava; o caminho reserva do `cb2_no13` usa só a flash;
  - Delay na parte do N0: a ponte chamava `0x8331D5` com `(&a, 0, 0)`, mas ali começa `cb2_delay_processar` com 13 argumentos (lixo). Agora vai pelo blob (pedido 0). Só acontece se o Delay vier antes do Amp/IR na ordem;
  - saiu também a ponte morta do pedido 6 (`no17_tudo`); o `teste-arquitetura.js` agora confere que todo pedido da ponte é tratado no blob (pegaria o Amp mudo);
  - diagnóstico: as variações `--ativos` passaram a valer também no N1 (antes só em `cadeia.c`); na chamada 375 do `no17` (~1 s) os máximos e os estouros zeram, para o "maior" mostrar o pior bloco depois do boot;
  - builds: Plus `F3F7A15B…`, `diag200_espera` `E3B26273…`, `diag200_espera_dly` (só o Delay) `24AB1E99…`; `rodar-todos.js --rapido` com 485 verificações OK; plano do `gravar-patch` aceito (11 setores)
  - *Fonte:* `amp_orig.c`, `ram_dsp.{h,c}`, `ram_dsp_ponte.c`, `ganchos_200.c`
  - *Estado / como validar:* não explica o chiado do Delay com a ordem padrão (o Delay roda no N1); testar no pedal com OK
- **13/12** · `VERIFICADO (build)` / `SUPOSIÇÃO` · **Pilha do N1 e trechos:** com `-fstack-usage` (opções do blob), a cadeia mais funda do N1 dá ~`500 B`: `cb2_no13` `152` + `cb2_ramdsp_entrada` `120` + `cb2_mod_processar` `184` (+16); Reverb `160`, Delay `96`. O tamanho real da pilha do N1 não é conhecido (o código só supõe `sp >= 0x830000`). No `--trechos` o blob não leva o Delay (`compilarRamDsp` ignora `opc.fontes`; `3.204 B`): ali o Delay fica em bypass, então não usar o trechos para medir o Delay
  - *Fonte:* arquivos `.su` do gcc ARM 15.3 em 13/12; `construir.js`
  - *Estado / como validar:* achar onde a partida de fábrica define a pilha do N1
- **13/12** · `VERIFICADO 2x (modo C, OK de Gabriel)` / `RELATO` / `SUPOSIÇÃO` · **`E3B26273` (Amp de verdade) travou ao ligar; restaurado:**
  - backup antes `backup\rom-modo-c-20261213-2000` (`553D7C52…`, código = fábrica); 11 setores gravados e conferidos (`backup\gravacoes\20261213-202945_patch_E3B26273`); pós `…-2000-pos` (`8321E858…`, dados `0x60000+` iguais);
  - Gabriel: luzes acesas, nenhum comando; a leitura 0x11 não respondeu 2 vezes, também depois de religar;
  - backup do travado `…-2045` (`4120E759…`): o firmware gravou `0x5F000` ao ligar (como o `548CA9EF`); `restaurar-fabrica`: 12 setores, `0x0–0x60000` lido 2x = `.up A` (`backup\gravacoes\20261213-203926_fabrica_codigo`);
  - suspeita: o Amp de fábrica custa ~`2.060 µs` (`37EAF64A`) e, somado ao resto do `no17` (knobs, conversões, esperas), passa de `2.667 µs`: o N0 fica sem tempo para USB e botões. Os `430 µs` do `6D35BE7F` eram provavelmente do Amp desligado (o `548CA9EF` mediu `318–587 µs` sem fazer nada). O código do Amp de fábrica (`0x8328F0`) só chama `0x8327C8`, `0x832860`, `0x83276C` e `0x80A59C`/`0x80A5CE`: nenhum alvo nas nossas faixas da RAM2
  - *Fonte:* saídas do `cube-rom.ps1` e do `cube-diag200.ps1`; desmontagem do .up A
  - Gabriel confirmou que o pedal voltou ao normal depois da restauração
  - *Estado / como validar:* medir o custo do Amp sem gravar (contas pelo código) e fechar o orçamento do N0 antes de nova gravação
- **13/12** · `VERIFICADO (desmontagem + build + testes offline)` · **Etapa 1 do plano do N0 (Gabriel escolheu manter o nosso Amp com EQ3/Master):**
  - nó 17 de fábrica no modo 2 (`0x832C10`): int32→float (×2⁻³¹) no próprio buffer, HPF `0x832B80` por amostra, Amp `0x8328F0`(buf, n, `0x834670`), float→int32; tudo na RAM. A saída (int32 em `ibuf`) é o que o `NO13_TUDO` lê;
  - fusível só do N0 (`CB2_DIAG_N0`, com `CB2_RAM2`): 4 chamadas seguidas do `no17` acima de 2.600 µs → até religar, `cb2_no17` chama `NO17_ORIG` (`0x809E81`, conferido na desmontagem); o N1 segue no Plus;
  - tempos novos em pares de 16 bits (`+0x84` Amp de fábrica + volta do mutex, `+0x88` HPF, `+0x94` EQ3/Master, `+0x6C` espera do mutex); bit 20 de `+0xAC`; `cube-diag200.ps1` mostra a linha "Amp no N0";
  - `diag200_espera` `72DB3C9B…` (blob `8.096 B`); Plus sem mudança (`F3F7A15B…`); 485 verificações OK; plano do `gravar-patch` aceito
  - *Fonte:* `diag_200.h`, `ganchos_200.c`, `amp_orig.c`, `cube-diag200.ps1`; plano em `C:\Users\prest\.claude\plans\`
  - *Estado / como validar:* gravar com OK e ler nas 3 situações
- **13/12** · `VERIFICADO 2x (pedal, OK de Gabriel; leituras 0x11/0x23)` · **`72DB3C9B` no pedal: o Amp de fábrica custa `2.708 µs` dentro do nosso N0:**
  - gravação: backup `backup\rom-modo-c-20261213-2130` (`EBC2AABB…`, fábrica), 11 setores conferidos (`backup\gravacoes\20261213-205913_patch_72DB3C9B`), pós `…-2130-pos` (`EF9F73AA…`, dados iguais);
  - ligou e respondeu aos botões; o fusível do N0 disparou na 5ª chamada (`no17` `4.284 µs`; intervalo `4.058 µs`): Amp de fábrica + volta do mutex `2.708`, HPF `69`, EQ3/Master `319`, espera do mutex `47 µs`; N1 pelo relógio dele `2.305–2.531 µs` (IR `1.252`, MOD `221`, DLY `161`, REV `355`);
  - `RELATO (Gabriel)`: chiado altíssimo, mesmo depois do fusível (N0 no nó 17 de fábrica) e com só o footswitch C ligado. Com o fusível, `cb2_sync_controls` não roda mais (fica no `no17`): os footswitches não mudam os blocos do N1, que seguiu com IR/MOD/REV ligados (teste sem efeito);
  - `SUPOSIÇÃO`: na fábrica o mesmo Amp cabe no bloco; aqui algo o deixa mais lento, provavelmente o N1 executando código da flash sem o mutex (contenção XIP, como em 08/12);
  - achado no código: o Amp de fábrica usa o byte 0 do bloco `0x834670` (0 = parado, 1 = carregar o modelo pela flash `0xC13BF8`, 2 = processar); `amp_orig.c` grava 2 a cada bloco e apaga o 1 que a fábrica põe ao trocar de amp: por isso o tipo de amp não troca
  - *Fonte:* saídas do `cube-rom.ps1` e do `cube-diag200.ps1` (21:01 e 21:05); desmontagem de `0x8328F0`
  - restaurado para fábrica em 13/12: backup `backup\rom-modo-c-20261213-2115` 2x (`279C09C9…`; diferenças só em `0x5F000` e `0x7D000`), 12 setores, `0x0–0x60000` lido 2x = `.up A` (`backup\gravacoes\20261213-210615_fabrica_codigo`)
  - *Estado / como validar:* medir o nó 17 de fábrica sozinho no nosso firmware, com e sem carga no N1
- **13/12** · `VERIFICADO (build + desmontagem + testes offline)` · **Diagnóstico `diag200_espera_n0fab` e correção da troca de amp, nada gravado:**
  - `--n0fab` (`CB2_DIAG_N0FAB`): o `cb2_no17` pega o mutex, roda `cb2_sync_controls` (footswitches e knobs seguem valendo para o N1), chama o nó 17 de fábrica inteiro (`0x809E81`) com o mutex pego e o solta; sem fusível; máximos zeram a cada 750 chamadas (~2 s). Tempo do nó de fábrica em `+0x84`; bit 21 de `+0xAC`; `cube-diag200.ps1` mostra os campos
  - desmontagem: com o byte 0 = 1 o Amp põe 2 e salta para a flash `0xC13BF8` sem processar o bloco; com 0 não processa. `amp_orig.c`: só grava 2 quando o byte está 0 e, com 1, chama o Amp com o mutex pego
  - `diag200_espera_n0fab` `B240828B…` (`24.988 B`, 11 setores); Plus `24AA9662…`; 485 verificações OK; plano do `gravar-patch` aceito
  - *Estado / como validar:* gravar com OK e comparar o tempo do nó de fábrica com A e B desligados, só A e A+B
- **13/12** · `VERIFICADO 2x (pedal, OK de Gabriel; 2 leituras 0x23 por estado)` · **`B240828B` no pedal: o N1 pesa pouco no Amp de fábrica; o que estoura é o total do N0:**
  - gravação: backup `backup\rom-modo-c-20261213-2217` 2x (`A9E91554…`, código = `.up A`), 11 setores conferidos (`backup\gravacoes\20261213-221752_patch_B240828B`), pós `…-2217-pos` 2x (`8FFD8282…`, dados iguais). A pasta `…-2147` é inválida: faltou o `-Acao config` (`C0 81`) e a ROM devolveu o sense SCSI (`70 00 02 … 3A`) como dado
  - nó 17 de fábrica (último/maior em ~2 s): só C `1.480–1.520/2.900`; C+A `1.690–1.700/2.580`; tudo ligado `1.520–1.700/2.620 µs`. N1 (relógio exato): `~500`, `2.050–2.340`, `2.430/3.680 µs` (IR `1.241`, MOD `232`, DLY `176`, REV `361`)
  - `sync17` até `880–1.980 µs`, espera do mutex até `450–1.510 µs` (WFE sem SEV), saída `300–1.600 µs`; `no17` total até `3.600–3.800 µs`
  - intervalo entre blocos `3.100–4.100 µs` nos 3 estados; contagem: `98.410` chamadas em `301,9 s` = `326/s` (normal `375/s`): o N0 perde ~1 bloco em 7, com ou sem carga no N1
  - `SUPOSIÇÃO` descartada: a contenção do N1 não explica sozinha (+~13% no Amp). Causa: soma, no N0, do Amp com `cb2_sync_controls`, saída e espera do mutex, tudo da flash
  - *Estado / como validar:* tirar peso do N0 (controles fora do bloco de áudio, saída e EQ3/Master na RAM) e medir de novo; som e troca de amp ainda sem `RELATO` (Gabriel sem guitarra)
- **14/12** · `RELATO (Gabriel)` / `VERIFICADO 2x (registro + setores)` · **P08 com a guitarra no `B240828B`:**
  - firmware no pedal: os 11 setores do dump pós-gravação `…-2217-pos` (`8FFD8282…`, 2 leituras iguais) são idênticos aos do build `diag200_espera_n0fab` (`B240828B…`); nenhuma gravação depois;
  - Chorus estéreo sozinho funciona; Delay estéreo também, picotando um pouco; timbre de Chorus e Delay aprovado ("top"); com os outros efeitos o som "embola", fica chiado e para; knobs sem efeito;
  - `SUPOSIÇÃO`: bate com as medições de 13/12: com tudo ligado o N1 passa do bloco (`2.430 µs`, picos `3.680 µs`; IR `1.241 µs`) e o N0 já perde ~1 bloco em 7 (`no17` até `3.800 µs`), sem folga para o laço principal que lê knobs. Os knobs só valem no LIVE (`cb2_sync_controls`); Amp, gain e tone são os de fábrica no `n0fab`
  - depois: Mod + Reverb + Delay ligados (Amp e IR desligados) soam bem, em estéreo, e os knobs, o volume master e os efeitos respondem; ligar Amp e IR estraga o som. Bate com os pesados: Amp de fábrica no N0 (`~1.500 µs`) e IR no N1 (`1.241 µs`)
  - *Fonte:* mensagens de Gabriel em 14/12; `sha256sum` dos setores
  - *Estado / como validar:* não é bug novo; segue F13–F15/F17/F10 antes de novo teste
- **14/12** · `VERIFICADO (build ARM + 485 verificações + plano do gravar-patch)` / `SUPOSIÇÃO (efeito no pedal)` · **`diag200_fusivel_n0fab` `94F9C3AC…` (F13, F15; nada gravado):**
  - F15: gerado sem `--espera`: o N0 gira no mutex (como a produção) em vez do WFE sem SEV, que dormia até a próxima interrupção (≤ 1 ms) a cada espera, no `no17` e na saída;
  - F15: o `no17` solta o mutex antes do nó 17 de fábrica (todo na RAM) e só o segura se o byte 0 de `0x834670` = 1 (troca de modelo, salto à flash `0xC13BF8`);
  - F13: `cb2_sync_controls` roda no fim da saída, depois do `dac_write` (bloco já entregue), só fora de interrupção; marca `fus_motivo` (`+0x08`) = `SYNC`; senão o `no17` o roda como antes. Tempo segue em `+0x74/+0x78`;
  - saída medida em partes (pares de 16 bits): espera do mutex `+0x7C`, `dac_write` `+0x80`, intercalar + USB/PC `+0x94`; bit 22 de `+0xAC`; `cube-diag200.ps1` mostra a linha;
  - F14 adiado: não há RAM livre (blob `8.096/8.180 B`, RAM2 `2.424/2.464` e `744/748 B`, mutex `160/160 B`, `0x8358A4` cheia). A medição da saída em partes diz se vale liberar RAM (o `dac_write` pode ser só espera do DMA);
  - Plus de produção sem mudança (`24AA9662…`); mesmos 11 setores; `gravar-patch` aceita o plano (`GRAVAR PATCH 94F9C3AC`)
  - *Fonte:* `ganchos_200.c`, `saida_estereo.{c,h}`, `diag_200.h`, `cube-diag200.ps1`, `diag200-construir.js`
  - *Estado / como validar:* P09: gravar com OK e ler nos 3 estados; o IR no N1 (F17) não muda nesta versão
- **14/12** · `VERIFICADO 2x (modo C, OK de Gabriel)` · **`94F9C3AC` gravado:**
  - backup antes `backup\rom-modo-c-20261214-2228` 2x (`60FBD6C2…`); contra o pós de 13/12 só mudam `0x5F000` e `0x7D000` (T5): código = `B240828B`;
  - `gravar-patch`: 9 setores gravados e conferidos, 2 já iguais (`backup\gravacoes\20261214-222913_patch_94F9C3AC`);
  - a conferência final da ferramenta acusou "área 0x0–0x60000 não bate": a faixa inclui `0x5F000`, que o `B240828B` preencheu com os presets CB2 (T5) e o `.up` traz zerado. Pós `…-2228-pos` 2x (`B2C43EC4…`): fora de `0x5F000–0x5FFFF` (excluída, T5), `0x0–0x60000` = `firmware.up`
  - *Fonte:* saída do `cube-rom.ps1`; `cmp` do pós contra o `firmware.up`
  - *Estado / como validar:* a conferência do `gravar-patch` deveria excluir `0x5F000` (muda trava, T9: decisão de Gabriel); falta ligar e ler (P09)
- **14/12** · `VERIFICADO 2x (pedal, OK de Gabriel; 2 leituras 0x23 por estado)` / `RELATO (Gabriel)` · **P09 com `94F9C3AC`:**

  | Estado | `no17` | nó de fábrica | N1 (relógio exato) | Intervalo `no17` | Som |
  | --- | --- | --- | --- | --- | --- |
  | B (Mod+Dly) + Rev, sem Amp/IR | `292–681` | `54–57` | `1.110–1.125` (pico `3.592`) | `~1.870` | bom, estéreo, knobs ok |
  | só C | `1.635–1.671` (pico `3.154`) | `1.429–1.475` | `265–1.522` | `2.354–3.122` | picotado; knobs mudam o Amp |
  | C + A | `1.727–1.816` | `1.536–1.565` | `2.030–2.261` (pico `3.406`; IR `1.258`, REV `398`) | `3.019–3.254` (pico `6.666`) | horrível |

  - F15 funcionou: espera do mutex no `no17` `38–53 µs` (antes até `1.510`), na saída `5–22 µs`; blocos/s: `373` (Mod/Rev → só C, 71 s) e `351` (só C → C+A, 98 s), contra `326` em 13/12
  - saída: código (intercalar + USB/PC) `163–180 µs`; o resto é o `dac_write` esperando o DMA (`750–1.470 µs` com folga, `48–109 µs` com C+A): a F14 rende pouco
  - a saída roda dentro de interrupção: um tempo dela deu negativo (o tick de 1 ms não andou) e a marca `SYNC` nunca apareceu. Logo, a F13 não vale (os controles seguem no `no17`) e o `dac_write` pode interromper o `no17` por até ~1,4 ms (`SUPOSIÇÃO`: explica os picos de ~1,4 ms em todos os tempos do N0)
  - com C+A o N1 passa do bloco nos picos e o intervalo do N0 vai a ~3 ms: o IR (`1.258 µs`) é o maior custo; com só C o N0 fica perto do limite
  - *Estado / como validar:* próximo: F17 (IR) e orçamento do N0 com o Amp de fábrica
- **14/12** · `VERIFICADO 2x (modo C, OK de Gabriel)` · **Restaurado para fábrica depois da P09:** backup `backup\rom-modo-c-20261214-2236` 2x (`81D0BC3B…`; contra o pós das 22:28 só `0x5F000` e `0x7D000`, T5); `restaurar-fabrica -Parte codigo`: 12 setores gravados e conferidos, 83 já iguais; `0x0–0x60000` lido 2x = `.up A` (`backup\gravacoes\20261214-223617_fabrica_codigo`)
