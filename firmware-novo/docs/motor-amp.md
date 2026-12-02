# Motor de amp novo (slot 1: Fender Twin Reverb)

> Estado atual do projeto do motor de amp do firmware novo. Pedido de Gabriel (30/11): trocar Gain + Tone de fábrica por **Gain, Bass, Mid, Treble, Presence e Master (0-10)**, com um motor comum e um perfil por amp. Primeiro perfil: **Fender Twin Reverb na posição 1** do seletor (no lugar do "US GOLD 50 B", nome impresso no pedal de Gabriel, conferido em 01/12); as posições 2-9 continuam de fábrica. Plano aprovado: `C:\Users\prest\.claude\plans\curried-sleeping-pike-of-f79f6792-dbb8-41dd-bee5-8b306384cf11.md`. Registro datado: `docs/referencia/descobertas/07-audio-dsp-ir-e-efeitos.md`.

## Relatório de viabilidade (30/11)

### Verificado
| Item | Fato | Fonte |
|---|---|---|
| CPU | núcleo 0 a 192 MHz; 48 kHz → ~4.000 ciclos/amostra. O nó do amp mede 59% com tudo ligado (a maior parte é `amp_processar`, que no slot 1 deixa de rodar). Orçamento do motor: **≤ ~2.000 ciclos/amostra** | `cpu-e-ram.md` (medidor 28/11) |
| FPU | existe e é preservada na troca de tarefa: o firmware executa VFP, o PendSV da ROM salva s16-s31 | `cpu-e-ram.md` |
| Pilha | ~624 B livres no ponto do gancho; regra do motor ≤ 256 B, sem recursão | `descobertas/08` (pilha estática) |
| RAM | comprovados: 900 B em 0x80BC7C-0x80C000 e 1.884 B em 0x8358A4-0x836000 (testada no pedal em 30/11); **0x805DA8-0x806000 reseta o pedal** (30/11) | `cpu-e-ram.md` |
| Latência | blocos de 128 amostras (2,67 ms), já existentes; o motor só soma o atraso dos filtros de sobreamostragem (a medir) | medidor 28/11 |
| Nó do amp | `FUN_00832c10`, modo em estado+0 (0x834660): 1 = reinício (cala e zera flags), **2 = normal**: Q31 × 2^-31 (0x30000000) → passa-alta `FUN_00832b80` (memória em 0x8174A8) → `amp_processar(buf, n, 0x834670)` → float→Q31 saturado; 3/4 = afinador (cala) | decompilado + RAM (2 leituras) |
| Seção amp | `preset_aplicar_no_dsp` guarda o que aplicou em 0x80CB14: **[0] = índice do amp, [12] = seção amp**; seção desligada → estado+0x10 = 0 | decompilado `FUN_00831e9c` |
| Knobs crus | 0x80CB04+ (`DAT_00831e94`), 0-127: +0 seletor de amp, **+1 Gain, +2 Tone**, +5 Volume. Conversão de fábrica: gain = cru>>4, tone = cru>>3. Conferido nas 2 leituras: cru 62/57 → LIVE 3/7 | `FUN_00831e3c` + RAM |
| Seletor | limiares 11, 30, 40, 56, 70, 85, 100, 115 (0x80C060, iguais no .up e nas 2 leituras) → índice 0-8; tensão monotônica + "4ª posição = amp 3" provado no pedal → **posição 1 = amp 0** [VERIFICADO 2x em 01/12: FUN_00831e3c usa o índice direto; `descobertas/06`] | `FUN_00831e1c` |
| Preset | 16 B; bytes 13-15 livres (o firmware grava os 16 B inteiros); LIVE em 0x80CB74, banco em 0x80CBB8, modo 0x80CB13, índice 0x80CB12 | `pedal-usb-sysex-presets.md` |

### Suposição ou a confirmar
- Se o CubeSuite preserva os bytes 13-15 (baixa prioridade: o Studio é a ferramenta).
- Nível de entrada do conversor (quanto vale 1,0 em volts): define onde o "Gain 5" do Twin começa a quebrar; o ajuste final é por ouvido (no teste de 01/12 Gabriel aprovou o som).
- Esquema exato do Twin AB763 (C3 0,047 x 0,022 µF e ligação do pot de médios). *(Nota: núcleo L6 Cortex-M4 r0p1 FPv4-SP e RAM 0x8358A4-0x836000 já foram verificados no pedal em 30/11 e usados em 01/12.)*

### O que muda no slot 1 (aviso)
O tone de 16 posições e Range/Comp/Mix do setor do amp de fábrica deixam de valer no slot 1; o knob Tone controla a banda escolhida no preset. Posições 2-9 não mudam. O IR de gabinete continua no nó 0x13.

## Estado do protótipo (atualizado 01/12)
**Twin LEVE aprovado no pedal com guitarra real (01/12, VERIFICADO 2x):** parte fria (`firmware-novo/motor/leve/`, patch `saidas/motor-leve`, 4.236 B, SHA256 `4993086C…`, sem gancho, inerte) gravada na flash `0x50000-0x51000` (backup prévio `backup\rom-modo-c-studio-20261201-212114`, cópia antes em `backup\gravacoes\20261201-212358_patch_4993086C`); parte quente na RAM `0x8359C0` (`twin_leve.bin`, 1.320 B, SHA256 `BB0D54134DFE72FE…`), estado em `0x8358A8`, ferramenta `ferramentas/cube-twin-ram.ps1` (18/18 OK em `motor/teste-twin-leve.js`). Na 1ª tentativa, o fusível disparou no 57º bloco (`-4.385 µs` = `4294962911` u32) porque `agora()` lia `0x800168` (`xNextTaskUnblockTime` do FreeRTOS). Corrigido `TICK` para `0x801528` (`xTickCount` real, provado na ROM `0xA3DC`/`0xA068`), **rodou 93.188 blocos (~4 min tocando guitarra) sem nenhum disparo do fusível**: início `716 µs`, média **`934 µs`** por bloco de 2.667 µs (**35,0% CPU**, ~65% de folga), menor `356 µs`, maior `2.151 µs`, 15 blocos > 2.000 µs (0,016%). Gabriel tocou e aprovou o som ("ficou bom"). **Próximo passo:** versão permanente com gancho na flash (`0x49000`) que copia o laço quente para a RAM na 1ª chamada + backup `firmware-novo 1.0.1` + painel do slot 1 no Studio (Bass/Mid/Treble/Presence/Master e bytes 13-15). **Histórico (30/11):** o motor 2x antigo rodando da flash (com o mesmo bug do `0x800168`) disparava o fusível em 2.083 a >2.600 µs; escrever o estado em `0x805DA8` resetou o pedal (retirado do `patch.js`). Página de áudios offline: https://claude.ai/artifact/9HKqGAkoGkK6N21dkZXMbd. Falta conferir o esquema do Twin (C3 e ligação do pot de médios).

## Arquitetura
- **Gancho:** `motor_no_17` no literal do nó 0x17. Usa o motor só se modo = 2, 0x80CB14[12] ≠ 0 e 0x80CB14[0] = 0 (slot 1); senão chama 0x809E81. Repete a conversão Q31 e o passa-alta de fábrica (chama `FUN_00832b80`) e troca só o `amp_processar`.
- **Cadeia:** sobreamostragem 2x → triodo V1 → tone stack (Yeh & Smith, 3ª ordem) → triodo V2 → inversor → Master → power push-pull com realimentação e Presence → decimação → normalização de nível e limite suave.
- **Controles:** rampas de ~20 ms em todos os knobs; coeficientes do tone stack recalculados uma vez por bloco.
- **Gravação no preset:** Gain em 7 bits (byte 1 = bits altos 0-7, byte 2 = bits baixos 0-15, dentro das faixas que o código de fábrica aceita); Bass, Mid, Treble, Presence e Master em 4 bits cada + banda do knob Tone (3 bits) nos bytes 13-15.

## Perfil Twin Reverb (AB763)
[RELATO, esquema AB763 a citar com fonte] tone stack: Treble 250k, Bass 250k, Middle 10k (potenciômetros), C 250 pF, 0,1 µF, 0,047 µF, R 100k (valores a conferir no esquema antes do protótipo). **Extensões** (o Twin não tem): Master (em 5 = Twin no volume de referência) e Presence (em 5 = realimentação original).
