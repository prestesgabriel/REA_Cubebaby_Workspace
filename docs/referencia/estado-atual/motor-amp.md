# Motor de amp novo (slot 1: Fender Twin Reverb)

> Estado atual do projeto do motor de amp do firmware novo. Pedido de Gabriel (30/11): trocar Gain + Tone de fábrica por **Gain, Bass, Mid, Treble, Presence e Master (0-10)**, com um motor comum e um perfil por amp. Primeiro perfil: **Fender Twin Reverb na posição 1** do seletor (no lugar do "Power-Zone Clean"); as posições 2-9 continuam de fábrica. Plano aprovado: `C:\Users\prest\.claude\plans\curried-sleeping-pike-of-f79f6792-dbb8-41dd-bee5-8b306384cf11.md`. Registro datado: `docs/referencia/descobertas/07-audio-dsp-ir-e-efeitos.md`.

## Relatório de viabilidade (30/11)

### Verificado
| Item | Fato | Fonte |
|---|---|---|
| CPU | núcleo 0 a 192 MHz; 48 kHz → ~4.000 ciclos/amostra. O nó do amp mede 59% com tudo ligado (a maior parte é `amp_processar`, que no slot 1 deixa de rodar). Orçamento do motor: **≤ ~2.000 ciclos/amostra** | `cpu-e-ram.md` (medidor 28/11) |
| FPU | existe e é preservada na troca de tarefa: o firmware executa VFP, o PendSV da ROM salva s16-s31 | `cpu-e-ram.md` |
| Pilha | ~624 B livres no ponto do gancho; regra do motor ≤ 256 B, sem recursão | `descobertas/08` (pilha estática) |
| RAM | comprovados: 900 B em 0x80BC7C-0x80C000 e 600 B em 0x805DA8-0x806000; candidata (testar no pedal): 1.884 B em 0x8358A4 | `cpu-e-ram.md` |
| Latência | blocos de 128 amostras (2,67 ms), já existentes; o motor só soma o atraso dos filtros de sobreamostragem (a medir) | medidor 28/11 |
| Nó do amp | `FUN_00832c10`, modo em estado+0 (0x834660): 1 = reinício (cala e zera flags), **2 = normal**: Q31 × 2^-31 (0x30000000) → passa-alta `FUN_00832b80` (memória em 0x8174A8) → `amp_processar(buf, n, 0x834670)` → float→Q31 saturado; 3/4 = afinador (cala) | decompilado + RAM (2 leituras) |
| Seção amp | `preset_aplicar_no_dsp` guarda o que aplicou em 0x80CB14: **[0] = índice do amp, [12] = seção amp**; seção desligada → estado+0x10 = 0 | decompilado `FUN_00831e9c` |
| Knobs crus | 0x80CB04+ (`DAT_00831e94`), 0-127: +0 seletor de amp, **+1 Gain, +2 Tone**, +5 Volume. Conversão de fábrica: gain = cru>>4, tone = cru>>3. Conferido nas 2 leituras: cru 62/57 → LIVE 3/7 | `FUN_00831e3c` + RAM |
| Seletor | limiares 11, 30, 40, 56, 70, 85, 100, 115 (0x80C060, iguais no .up e nas 2 leituras) → índice 0-8; tensão monotônica + "4ª posição = amp 3" provado no pedal → **posição 1 = amp 0** (confirmar com uma leitura) | `FUN_00831e1c` |
| Preset | 16 B; bytes 13-15 livres (o firmware grava os 16 B inteiros); LIVE em 0x80CB74, banco em 0x80CBB8, modo 0x80CB13, índice 0x80CB12 | `pedal-usb-sysex-presets.md` |

### Suposição ou a confirmar
- Se o CubeSuite preserva os bytes 13-15 (baixa prioridade: o Studio é a ferramenta).
- Núcleo exato (CPUID, L6): até lá, só precisão simples (`fpv4-sp-d16`).
- A 1.884 B candidata aceita escrita (teste no pedal).
- Nível de entrada do conversor (quanto vale 1,0 em volts): define onde o "Gain 5" do Twin começa a quebrar; o ajuste final é por ouvido.

### O que muda no slot 1 (aviso)
O tone de 16 posições e Range/Comp/Mix do setor do amp de fábrica deixam de valer no slot 1; o knob Tone controla a banda escolhida no preset. Posições 2-9 não mudam. O IR de gabinete continua no nó 0x13.

## Estado do protótipo (30/11)
Código em `ferramentas/firmware-novo/motor/` (C para o pedal + cópia em JS conferida). Testes em C 20/20 antes do ajuste de nível; JS = C em 8/8 medidas. Página com áudios, curvas, saturação e aliasing: https://claude.ai/artifact/9HKqGAkoGkK6N21dkZXMbd. Áudios com o IR do slot 1 do pedal; Gabriel aprovou o som "por enquanto" e quer testar com a guitarra real no pedal. **Port offline feito:** `motor/gancho_motor.c` + `motor/projeto.json` (patch gerado, 3.724 B no setor 0x50000 + gancho 0x49000; estado em 0x805DA8; pilha do gancho 232 B; CPU estimada ~1.900-2.000 ciclos/amostra, código roda da flash). Falta: refazer os testes em C (Smart App Control bloqueou), conferir o esquema do Twin, Studio (painel do slot 1 e bytes 13-15), e, **depois da prova de recuperação (Etapa 2) e com OK na hora**, gravar, medir CPU e ouvir com a guitarra.

## Arquitetura
- **Gancho:** `motor_no_17` no literal do nó 0x17. Usa o motor só se modo = 2, 0x80CB14[12] ≠ 0 e 0x80CB14[0] = 0 (slot 1); senão chama 0x809E81. Repete a conversão Q31 e o passa-alta de fábrica (chama `FUN_00832b80`) e troca só o `amp_processar`.
- **Cadeia:** sobreamostragem 2x → triodo V1 → tone stack (Yeh & Smith, 3ª ordem) → triodo V2 → inversor → Master → power push-pull com realimentação e Presence → decimação → normalização de nível e limite suave.
- **Controles:** rampas de ~20 ms em todos os knobs; coeficientes do tone stack recalculados uma vez por bloco.
- **Gravação no preset:** Gain em 7 bits (byte 1 = bits altos 0-7, byte 2 = bits baixos 0-15, dentro das faixas que o código de fábrica aceita); Bass, Mid, Treble, Presence e Master em 4 bits cada + banda do knob Tone (3 bits) nos bytes 13-15.

## Perfil Twin Reverb (AB763)
[RELATO, esquema AB763 a citar com fonte] tone stack: Treble 250k, Bass 250k, Middle 10k (potenciômetros), C 250 pF, 0,1 µF, 0,047 µF, R 100k (valores a conferir no esquema antes do protótipo). **Extensões** (o Twin não tem): Master (em 5 = Twin no volume de referência) e Presence (em 5 = realimentação original).
