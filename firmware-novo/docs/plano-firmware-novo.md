# Referência técnica do firmware novo (Cube Baby Plus 2.0)

> Documento de referência técnica e decisões aprovadas para o firmware `cubebaby_plus_200`. Especificação detalhada de DSP e protocolo: [cubebaby-plus-200.md](cubebaby-plus-200.md). Recuperação em modo C: [recuperacao-modo-c.md](recuperacao-modo-c.md). Pendências ativas e ordem de execução: [TAREFAS.md](../../TAREFAS.md).

## Decisões técnicas vigentes

- **Arquitetura DSP (`2026-12-07`):** O Plus 2.0 (`versoes/cubebaby_plus_200`) é construído 100% sobre os blocos DSP originais do `.up` A, em conjunto com o Studio 2.0.
- **Saída de áudio (`2026-12-07`):** `saida_estereo.c` injeta L/R intercalado direto no fluxo do DAC (`0x821AC0` / `0x80D5D4`), com chave global "Saída Mono". A gravação USB permanece mono.
- **Cadeia livre (`2026-12-07`):** 5 blocos (`AMP, IR, MOD, DLY, REV`) nas 120 permutações com divisão minimax entre `no17` (N0) e `no13` (N1), mantendo `AMP` e `IR` em núcleos opostos. A entrada de `AMP`/`IR` soma o sinal estéreo anterior: `(L+R)*0.5f`.
- **Recuperação e fusível (`2026-12-10`):** O firmware final não inclui fusível de diagnóstico; a recuperação de travamento é feita pelo modo C. Builds de diagnóstico (`diag200_fusivel`) mantêm o fusível em `2.600 µs` até o fechamento do orçamento de CPU.
- **Estado seguro atual (`2026-12-13`):** Mantida a build `diag200_espera` (`SHA256 37EAF64A...`, com fusível ativo) no pedal até o fechamento de `no17`/`no13` abaixo de `2.600 µs`.
- **Uso de RAM2 e travas (`2026-12-10`):** O `cubebaby_plus_200` final pode sobrescrever o código de fábrica do nó 13 na RAM2 (~4,2 KB livres; mapa em [17-plus-200-cpu-xip.md](../../docs/descobertas/17-plus-200-cpu-xip.md)). Gravar código na RAM2 (`[0xA000, 0x12000)`) exige ampliar a trava do `gravar-patch` (T9) e OK explícito.

## Módulos aprovados (`cubebaby_plus_200`)

| # | Módulo | Implementação técnica |
|---|---|---|
| 1 | **Amp (9 originais) + EQ 3 bandas / Tone / Master** | Gain (`0..100`), modo EQ 3 bandas (±12 dB) ou Tone fábrica (`0xC488C0`, 16 pos.), Master (`-24..+12 dB`) e mapa knob `TONE` (`dsp/amp/amp_orig.c`) |
| 2 | **Volume geral (`MV01`)** | Controle em `0x80BF40` (`versao = 0x00020000`) + gancho de saída `0x46480` com rampa sem clique (`dsp/saida/saida_cb2.c`) |
| 3 | **Cadeia livre (5 blocos) + Saída DAC Estéreo** | Divisão minimax `N0`/`N1` (AMP/IR em núcleos opostos) e DAC estéreo intercalado `0x821AC0` (`cadeia.c`, `saida_estereo.c`) |
| 4 | **Modulação (7 tipos) Mono/Estéreo** | Flanger, Tremolo/Pan, Phaser (`2/4/6` estágios), Auto-Wah, Filtro Varrido, Chorus (180° L/R em estéreo) e Dimension (4 modos fixos) + Rate/Depth/Mix/Fb/LFO/Freq/mapa `MOD` (`mod_orig.c`) |
| 5 | **Delay (3 tipos) + BPM + Ping-Pong** | Digital/Analog/Tape, Mono (~511 ms) ou Ping-Pong (~255 ms/lado), `ms` ou `BPM + Figura + Tap Tempo`, Feedback/Mix (`delay_orig.c`) |
| 6 | **Reverb (5 tipos) + Modulação na cauda** | Room, Hall, Plate, Spring, Cloud; Mono/Estéreo, Decay, Mix, Tone, Modulação e mapa knob `REVERB` (`reverb_orig.c`) |
| 7 | **Persistência circular em flash `0x5F000`** | 16×256 B com CRC-16 e trampolim dual-core RAM `0x80BC80` via SysEx `cmdOp=1` (`presets_ext.c`, `ram_trampoline.c`) |
| 8 | **Bluetooth no firmware** | BT Clássico (A2DP + HFP/AT), áudio BT preservado em `saida_estereo.c`; ponte `SL_SPP` (`0x0080DD00`) especificada em `bluetooth.md` |

## Plataforma e recursos de memória

| Recurso | Especificação verificada |
|---|---|
| **CPU e FPU** | ARM Cortex-M4 r0p1 (`CPUID 0x410FC241`), FPv4-SP (`MVFR0/1 = 0x10110021 / 0x11000011`, precisão simples, sem `double`), `CPACR = 0x00F00000` |
| **Compilação** | `-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard` |
| **Dual-core** | Núcleo 0: FreeRTOS + nó `0x17` (amp); Núcleo 1: laço próprio sem FreeRTOS + nó `0x13` (efeitos), pilha de 1 KB |
| **Flash livre para código** | `0x4EEBC–0x5FFFF` (`69.956 B` zerados no `.up` A); `patch.js` aloca `0x50000–0x5FFFF` (`64 KB`) |
| **RAM livre comprovada** | `~2,8 KB`: `0x80BC7C–0x80C000` (`900 B`) e `0x8358A4–0x836000` (`1.884 B`) |

## Lacunas de segurança e estabilidade (L1–L12)

| # | Lacuna | Status | Referência técnica |
|---|---|---|---|
| L1 | Escrita do app em `0x50000–0x5FFFF` | **NÃO [VERIFICADO]** | Gravadores do app (`FUN_00c2023c`, `FUN_00c202c0`, `FUN_00c23818`, `FUN_00c23b80`, `FUN_0080b218`, `FUN_0080b25c`, `FUN_0080b2a0`) têm piso `0x73000` e destinos na tabela RAM `0x80D530` (`0x7D000`/`0x7E000`/`0x7F000`); presets em `0x72000` (`FUN_0083180c`); SysEx `>= 0x60000` |
| L2 | Cabeçalho HLKJ estragado | **[VERIFICADO na ROM]** | `FUN_00067718` lê footswitch C **antes** da flash (modo C sempre disponível). Se o CRC do cabeçalho falhar, `FUN_00067b78` trava a ROM em laço infinito; recuperação exige desligar e ligar segurando C |
| L3 | Backup de referência | **FEITO** | `firmware-original` = `backup\rom-modo-c-studio-20261129-183939` (flash inteira 2x = `12C08C5B…`; código = `.up` A) |
| L4 | Recuperação em modo C | **VALIDADO (código)** | `cube-rom.ps1 -Acao restaurar-fabrica -Parte codigo\|setor0 [-Forcar]` usa `.up` A com verificação de SHA256/CRC e releitura 2x. Área de código provada no pedal (`2026-11-30`); setor 0/cabeçalho dispensados por Gabriel (`2026-12-01`) |
| L5 | Watchdog | **ABERTO** | Falhas caem em laço infinito (`0x8063F0` é código morto), mas o hardware reinicia sozinho quando trava. Nenhuma alimentação de watchdog achada nos ganchos ou temporizadores. Mitigação atual: fusível de tempo por bloco nos builds de diagnóstico |
| L6 | Núcleo exato | **RESOLVIDA** | ARM Cortex-M4 r0p1 com FPv4-SP (ver tabela de plataforma acima) |
| L7 | 2º núcleo (efeitos) | **RESOLVIDA** | Núcleo 1 roda nó `0x13` em laço próprio (pilha 1 KB); núcleo 0 roda nó `0x17` |
| L8 | Orçamento de CPU | **EM DIAGNÓSTICO** | Orçamento do bloco de 128 amostras a 48 kHz: `2.667 µs` (limite do fusível: `2.600 µs`). Medições correntes em [17-plus-200-cpu-xip.md](../../docs/descobertas/17-plus-200-cpu-xip.md) |
| L9 | RAM livre | **RESOLVIDA** | `~2,8 KB` comprovados (ver tabela de plataforma). Proibido: `0x833E14–0x834214` (pilha N1) e `0x805DA8–0x806000` (reseta o pedal) |
| L10 | Pilha e contexto do áudio | **RESOLVIDA** | Pilhas de 1 KB (N0 FreeRTOS prioridade 9; N1 laço próprio); FPU preservada (`PendSV` da ROM). Regra: gancho do amp ≤ ~256 B, sem recursão, parâmetros atômicos 32 bits |
| L11 | Bytes 13–15 dos presets | **RESOLVIDA (Studio)** | O firmware grava os 48 B inteiros (`FUN_0083180c`, `0x30 B`); o Studio é a ferramenta oficial |
| L12 | Testes automatizados | **FEITO** | Suíte offline completa via `rodar-todos.js` (simulador de protocolo/flash NOR, sem tocar no hardware) |

## Validação offline (testes automatizados)

Comando único: `node ferramentas\testes\rodar-todos.js` (`--rapido` pula a suíte de mutação).

| Suíte | Escopo validado |
|---|---|
| **Pedal simulado (`cube-rom.ps1 -Simulador`)** | Simula modo C, config `0x81`, apagar (`FF`), gravar (E lógico NOR), CRC `0x82`, injeção de falhas e cortes |
| **Firmware novo e Studio 2.0** | `teste-cubebaby_plus_200.js` (build ARM `0xC50000`, 120 cadeias minimax, DSP C, `0x5F000`, ganchos), `teste-diag200-trechos.js`, `teste-cb2-studio.js` (codec 64 B, `simulador-v2.js` 48 kHz estéreo, UI), `teste-master.js`, `teste-arquitetura.js`, `teste-studio-navegador.js` |
| **Ferramentas e gravação** | `patch.js`, `gravar-patch`, `restaurar-fabrica`, ponte do Studio, `teste-integracao-flash.js`, `teste-ponte-simulador.js`, `teste-mutacao.js` |
| **Documentação** | `checar-docs.js` (limites de tamanho) e hook de documentação |
