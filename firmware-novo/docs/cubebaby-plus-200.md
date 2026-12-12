# Cube Baby Plus 2.0 (`cubebaby_plus_200`)

Documentação técnica da geração **2.0** do firmware (`07/12/2026`), construída **100% sobre os blocos DSP originais** do `cubebaby_A_20220706.up`, substituindo a linha anterior (`101..105` / Twin / motor v2).

**Estado no pedal (09/12):** ainda não toca: a cadeia estoura o tempo do bloco (2.667 µs). Amp e IR já chamam as funções de fábrica na RAM e um mutex em RAM (`ram_xip_lock.c`) reduziu a disputa dos 2 núcleos pela flash `0xC50000`, mas `DLY` (~45 ms) e `REV` (~87 ms) seguem lentos, com causa aberta (Teste B de 09/12 descartou a espera do N0). O pedal roda a `diag200_espera_dlyrev_trechos_us` `A6AAB15C` (fusível = som de fábrica). Medições: `docs/descobertas/17-plus-200-cpu-xip.md`.

## Arquitetura e mapa de memória

- **Código ARM na flash (`0xC50000`, setor `0x50000–0x5EFFF`):** `18.424 B / 61.440 B` livres (~30% usados), zero `.data`/`.bss` (`-ffreestanding -nostdlib -fstack-usage`), compilado por `node firmware-novo/versoes/cubebaby_plus_200/construir.js`.
- **Ganchos no `.up` A (`patch.js` + `sistema/base/ganchos_200.c`):**
  - `0x49A60` (`no17`, Núcleo 0 / FreeRTOS): aponta para `cb2_no17 | 1`.
  - `0x49A5C` (`no13`, Núcleo 1 / laço de efeitos): aponta para `cb2_no13 | 1`.
  - `0x46480` (`saida`): aponta para `cb2_saida | 1` (saída DAC estéreo).
- **RAM reservada:**
  - `0x80BC80..0x80BCEF` (`108 B`): trampolim `ram_trampoline.c` (`+0x0` estacionar Núcleo 1 durante gravação de flash, `+0x18` gravar/apagar `0x5F000`).
  - `0x80BD00..0x80BDFF` (`256 B`): buffer temporário `cb2_flash_rec_t` (fora das pilhas de 1 KB).
  - `0x80BE00..0x80BF2F` (`304 B`): bloco de controle `CB2_CTRL` (cabeçalho `32 B` com magic `0x32504243`, versão `0x00020000`, flags globais, comando flash `cmdOp/cmdArg/cmdStatus`, contadores CPU `N0/N1` em µs; + `LIVE 64 B` @ `0x80BE20` + `BANCO[3] 192 B` @ `0x80BE60..0x80BF1F`).
  - `0x80BF30..0x80BF37` (`8 B`): telemetria ao vivo `cb2_meter_t` (picos `IN/L/R` 0..255 + `corte` + `cpu_n0_us/cpu_n1_us`).
  - `0x80BF40..0x80BF4F` (`16 B`): controle `MV01` (`Volume geral` global via SysEx, versão `0x00020000`).
  - `0x8358A4..0x835FFF` (`1.884 B`): estado DSP contínuo em tempo real (`est`).
  - `0x81528C..0x817289` (10/12): código do DLY/REV copiado da flash (`sistema/base/ram_dsp.h`) + magic e flags; a linha do Delay ficou `0x80F28A..0x815289` (12.288 amostras).
- **Pilha estática (`-fstack-usage`):** `cb2_no17 = 88 B`, `cb2_no13 = 88 B`, `cb2_saida = 48 B`, `flash_save = 48 B`, `flash_load = 48 B` (~376 B no pior caso para pilha de 1 KB).

## Saída DAC estéreo (`sistema/base/saida_estereo.c`) [VERIFICADO no binário]

- O fluxo DAC original `0x821AC0` roda em **estéreo intercalado (`ch=2, bps=4` float32)** via objeto `0x80D5D4` (`*(dac + 4u) = 0x00805AEF`) e buffer de 1024 B em `karaoke_ctx + 0x000` (`0x820E00`).
- `cb2_saida` grava L/R intercalados no DAC, respeita o flag `Saída Mono` (`globalFlags & 1` → `(L+R)*0.5f`), protege o semáforo `+0x62C` exclusivamente para áudio USB do PC (`k608 == 0u`), e preserva o caminho de mix Bluetooth (`k609 != 0u`). A gravação USB de saída continua mono.

## Cadeia livre e divisão minimax entre os núcleos (`sistema/base/cadeia.c`)

- Os **5 blocos** (`0=AMP`, `1=IR`, `2=MOD`, `3=DLY`, `4=REV`) podem ser reordenados livremente entre as **120 permutações** possíveis (`ordem[0..4]`).
- **Regra fixa do divisor (`corte` `1..4`):** minimiza o pico de custo entre o Núcleo 0 (`no17`, executa `0..corte-1`) e o Núcleo 1 (`no13`, executa `corte..4`), mantendo **`AMP` e `IR` sempre em núcleos opostos** quando ambos existem na cadeia.
- **Regras estéreo/mono:** `AMP` e `IR` processam apenas mono. Qualquer bloco estéreo posicionado **antes** de `AMP` ou `IR` ativo tem L/R somado para `(L+R)*0.5f` ao entrar no bloco mono (com alerta visual `#stereoWarn` no Studio).

## Blocos DSP e controles por preset (`64 B`)

| Bloco | Arquivo | Tipos | Controles e mapeamento de knob físico |
|---|---|---|---|
| **Amp** | `dsp/amp/amp_orig.c` | 9 modelos do `.up` | `Gain (0..100)`, `EQ 3 bandas` padrão (120/750/3k Hz ±12 dB), `Master (-24..+12 dB)`, mapa knob `TONE` (`Bass/Middle/Treble/Master`) |
| **IR Cab** | `dsp/ir/ir_orig.c` | Slots `1..8` | Convolução 512 taps mono da flash/RAM (padrão após Amp) |
| **Mod** | `dsp/modulacao/mod_orig.c` | 7 (`Flanger`, `Tremolo/Pan`, `Phaser`, `Auto-Wah`, `Filtro Varrido`, `Chorus`, `Dimension`) | `Mono/Estéreo` (Chorus L/R 180°), `Rate`, `Depth`, `Mix`, `Feedback`, knob LFO contínuo (`Seno` 0 → `Tri` 50 → `Serra` 100), `Freq Mín/Máx`, `Estágios`, mapa knob `MOD`. **Dimension** (estilo Boss Dimension C): só `Mix` e 4 botões de modo (`modFlags` bits 4..5); 2 linhas de ~5,5 ms em oposição de fase, cruzadas L/R com passa-altas ~250 Hz; taxa 0,35/0,45/0,55/0,70 Hz e swing 10/19/34/53 amostras por modo = **SUPOSIÇÃO** (ajustar de ouvido) |
| **Delay** | `dsp/delay/delay_orig.c` | 3 (`Digital`, `Analog`, `Tape`) | `Normal (~511 ms)` / `Ping-Pong (~255 ms/canal)` (até 09/12: 682/341; a linha encolheu para o código ir à RAM), `Normal (ms)` / `Tap Tempo` (`BPM 40..240` + botões `1/4..1/16`), `Feedback`, `Mix`, modulação `Rate`/`Depth` |
| **Reverb** | `dsp/reverb/reverb_orig.c` | 5 (`Room`, `Hall`, `Plate`, `Spring`, `Cloud`) | `Mono/Estéreo`, `Decay`, `Mix` (0–75% sobe cauda mantendo seco; 75–100% crossfade), `Tone`, `Modulação` na cauda, mapa knob `REVERB` |

### Fechamento offline Amp/IR/Modulação (2026-12-12)

- **F03 · Amp/EQ/Tone/Master [VERIFICADO no código e no binário]**
  - As 9 curvas usam `amp_processar` da fábrica via `0x008328F1`: passa-alta 20 Hz, ganho, 10 biquads de entrada/saída, decimação e mix continuam os mesmos blocos originais.
  - `Gain` 0..100 interpola continuamente as 8 posições originais de pré-ganho e pós-curva; não substitui nem renomeia os 9 amps.
  - `EQ 3 bandas` é uma extensão RBJ: Bass 120 Hz, Middle 750 Hz, Treble 3000 Hz, ±12 dB. Ela troca o par de Tone quando ativa.
  - `Tone` usa a tabela fábrica de 16 conjuntos de 2 biquads em `0x00C488C0`, mantida como alternativa à EQ.
  - `Master` é uma extensão própria de -24..+12 dB com rampa suave por bloco e limite de segurança.
  - O som real ainda não foi fechado por ouvido no pedal. \[SUPOSIÇÃO: a resposta dos extras, principalmente EQ e Master, coincide com o objetivo previsto\]

- **F04 · IR e posição na cadeia [VERIFICADO no código e nos testes host]**
  - IR usa 512 taps, o mesmo ganho `(1 − ganho)` e a mesma convolução direta do firmware original. `cab_slot=0` é bypass; slots 1..8 carregam os dados de fábrica do bloco.
  - Diferente da cadeia original fixa, o Plus 2.0 permite 120 permutações. IR é mono e, se houver estéreo antes dele, a cadeia soma L/R como `(L+R)*0.5f`.
  - A posição não é fixa: ela pode ocupar qualquer um dos cinco blocos da permutação. A divisão minimax mantém AMP e IR em núcleos opostos.
  - A sequência de ganho/limite do bloco é fechada offline; a diferença entre slots reais e a memória dos aparelhos continua sem comparação auditiva.

- **F05 · 7 modulações [VERIFICADO no código; cobertura host parcial]**
  - São fechados: Flanger, Tremolo/Auto-Pan, Phaser 1..3 estágios, Auto-Wah, Filtro Varrido, Chorus e Dimension.
  - Flanger/Chorus usam linhas de atraso; Tremolo usa ganho e pode virar pan em estéreo; Phaser, Wah e Filtro usam filtros varridos; Mono/Estéreo, Rate, Depth, Mix, Feedback, forma do LFO e faixa de frequência seguem a API do preset.
  - Chorus usa duas vozes defasadas em 180° em estéreo; Flanger/Tremolo/Phaser/Wah/Filtro seguem defasagem L/R compatível com o bloco original ou com a extensão estéreo do Plus.
  - Os seis tipos derivados do original têm estrutura confirmada no código; os parâmetros internos exatos e o som não são considerados confirmados até o teste auditivo no pedal.
  - Dimension é uma extensão própria: 4 modos, duas linhas curtas em oposição de fase e passagem de graves. Taxas, swings e resposta cruzada estão marcados como \[SUPOSIÇÃO\] na especificação e dependem de ajuste de ouvido.

## Persistência em flash `0x5F000` (`sistema/base/presets_ext.c`)

- Registro circular de **16 × 256 B** (`0x5F000..0x5FFFF`) com magic, sequência monotônica, `globalFlags`, `BANCO[3]` (192 B) e CRC-16, evitando desgaste de setor.
- Disparo seguro via SysEx `cmdOp = 1` (`0x80BE0A`): o Núcleo 0 estaciona o Núcleo 1 no trampolim da RAM (`0x80BC80`) antes de chamar o apagamento/escrita da ROM e retoma após concluir.

## Build e testes offline

```bash
node firmware-novo/versoes/cubebaby_plus_200/construir.js
node firmware-novo/testes/teste-cubebaby_plus_200.js
node studio/testes/teste-cb2-studio.js
```
*(No Linux com GCC ARM instalado fora do caminho padrão Windows, prefixar com `CUBE_ARM_BIN=/usr/bin`.)*

**Build de 2026-12-12 (gcc 15.3.rel2, DLY/REV na RAM) [VERIFICADO: 2 builds do Plus com SHA256 igual, testes host OK]:** Plus 21.080 B, SHA256 `b06430c2126db057b02e4ec49a1c6f62d993c3fdc73f75d47ec8cea09a1e2c16`; blob DLY/REV 6.276 B de 8.180 B (`0x81528C`); Teste B (`diag200_espera`) 22.444 B, SHA256 `37EAF64A1B8248343474990E95BAD13758B02FD09C086AC9CF267A23A1D66495`. Execução em `0x815xxx` e tempos < 2600 µs seguem [SUPOSIÇÃO] até P01/P02. Nada gravado no pedal.
