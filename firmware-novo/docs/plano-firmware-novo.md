# Plano do firmware novo: lacunas, etapas, testes e recursos

> Parte do `CLAUDE.md` movida em 2026-11-29 (reorganização do projeto; original (removido de `backup/` no commit `51b0fae`; ler com `git show 51b0fae^:backup/docs/pre-reorganizacao-20261129/CLAUDE.md`)). Regras de segurança, decisões e estado atual: `AGENTS.md` (então `CLAUDE.md`) na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `AGENTS.md` ou por busca nos `docs/` das áreas e em `docs/descobertas/`.

## Ajustes no firmware atual (congelados em 2026-11-29; Fase 6 cancelada: "falta testar" abaixo é só registro, não pendência)

| Item | Como | Situação |
|---|---|---|
| Presets A/B/C | Studio: LIVE edita, "Salvar no preset" grava | Validado no pedal |
| IR (Low Cut, High Cut, Volume, Distance, cortar silêncio, normalizar; importar WAV) | Studio: RAM do IR ao vivo; botão "Salvar IR" | Painel de IR falta testar no pedal real |
| Amps por TYPE: Gain, Range, Bass, Tone, Presence, Volume, Mix, Comp | Studio: RAM ao vivo; "Salvar amp" grava o setor | Knobs ao vivo medidos no pedal e gravação do setor ouvida (Range, ainda na versão com gravação automática); o botão "Salvar amp" não tem teste registrado (o amp 0 de 29/11 aparece com Bass/Presence salvo por Gabriel, sem registro de por qual caminho) |
| Curva de distorção e ganho por posição do knob Gain | Idem | Falta ouvir no pedal real |
| Mod/delay/reverb finos | Studio: "Ajuste fino · temporário" (só RAM) | Reverb validado de ouvido; mod e delay faltam |
| Tabelas do tone e dos efeitos | Ficam na área de código (< 0x60000): o SysEx não grava | Só no firmware novo |

## Lacunas de segurança e estabilidade (L1–L12)

| # | Lacuna | Status | Detalhes e evidências |
|---|---|---|---|
| L1 | Algo grava em `0x50000–0x5FFFF`? | **NÃO [VERIFICADO]** | Código + constantes do `.up` + RAM lida: gravadores do app (`FUN_00c2023c`, `FUN_00c202c0`, `FUN_00c23818`, `FUN_00c23b80`, `FUN_0080b218`, `FUN_0080b25c`, `FUN_0080b2a0`) têm piso `0x73000` e destinos na tabela RAM `0x80D530` (`+8 = 0x7D000`, `+0xC = 0x7E000`, `+0x10 = 0x7F000`; `0x7D000` bate com bytes que mudam sozinhos); presets só em `0x72000` (`FUN_0083180c`); SysEx só `>= 0x60000` |
| L2 | Cabeçalho HLKJ estragado | **[VERIFICADO na ROM]** | `FUN_00067718` lê footswitch C **antes** de ler a flash (modo C sempre disponível); se o CRC do cabeçalho falha, `FUN_00067b78` não inicia o app e a ROM entra em laço infinito (pedal "morto", sem reinício nem modo C automático). Saída: desligar e ligar segurando C |
| L3 | Backup de referência e versões | **FEITO** | **Nomes (01/12):** `firmware-original` = `backup\rom-modo-c-studio-20261129-183939` (flash inteira 2x = `12C08C5B…`; código = `.up` A; estado ouro). Versões novas: `1.0.1`, `1.0.2`… com backup lido 2x após estabilizar. **`1.0.1`** = Twin leve estável no pedal (backup ainda não existe); Twin 2x inerte de 30/11 não ganha número. Backup de 30/11 21:07 **não** tem o Twin (código = `.up` A, conferido 2x em 01/12; lido antes da gravação) |
| L4 | Recuperação completa provada | **PARCIAL (dispensado)** | **Área de código provada no pedal (30/11); setor 0 e cabeçalho quebrado dispensados por Gabriel (01/12).** Ferramenta `cube-rom.ps1 -Acao restaurar-fabrica -Parte codigo\|setor0 [-Forcar]` (conteúdo do `.up` A, SHA256/CRC conferidos; frases `RESTAURAR CODIGO DE FABRICA` e `GRAVAR SETOR 0 DE FABRICA`; `-Forcar` = ensaio; cada setor: 2 leituras, cópia, apagar+FF, gravar, CRC + 2 releituras; fim: `0x0–0x60000` lido 2x = `.up` A; setor 0 tem entrada separada no C#, `gravar-setor` recusa setor 0). Studio: seção "4. Firmware de fábrica (recuperação)" (ação `restaurar`). [VERIFICADO 2x offline, frases erradas]: `teste-restaurar.js` 13 OK; `teste-ponte-firmware.js` +11 OK; navegador OK. No pedal: só `-Parte codigo` (30/11); `setor0` nunca usado no pedal |
| L5 | Watchdog | **ABERTO (comportamento conhecido, 02/12)** | Falhas caem em laço infinito (`0x8063F0` é código morto), mas o pedal reinicia na hora (visto em 30/11): reinício vem do **hardware** (watchdog ou reset por travamento; SUPOSIÇÃO). Nenhuma alimentação de watchdog achada nos ganchos, nos 4 temporizadores nem nos periféricos das rotinas periódicas (`descobertas/08`, 02/12). Falha no código novo = reinício sozinho; falha sempre ao ligar = reinício em laço (sair pelo modo C). Mitigação: fusível de tempo por bloco e medição. Fecharia com teste de gancho ocupado por tempo crescente (precisa de OK) |
| L6 | Núcleo exato | **RESOLVIDA (30/11, 2x pedal)** | `CPUID 0x410FC241` = **ARM Cortex-M4 r0p1**; `MVFR0/1 = 0x10110021 / 0x11000011` = **FPv4-SP** (precisão simples, divisão, raiz, FMA; **sem double**); `CPACR = 0x00F00000` (FPU ligada). Opções `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16` confirmadas |
| L7 | 2º núcleo (efeitos) | **RESOLVIDA (30/11, 3 métodos)** | Existe; roda nó `0x13` (efeitos) em laço próprio, sem FreeRTOS, pilha de 1 KB; nó `0x17` (amp) roda no núcleo 0. Ver `cpu-e-ram.md` |
| L8 | Folga de CPU | **MEDIDA** | Fábrica (amp): 59% em 28/11 (com ruído de `0x800168` = `xNextTaskUnblockTime`). **Twin leve (01/12, `xTickCount = 0x801528`): média 934 µs = 35,0% CPU (~65% livre) em 93.188 blocos.** Medir após cada recurso |
| L9 | RAM livre para estado novo | **~2,8 KB comprovados** | `0x80BC7C–0x80C000` (900 B) e `0x8358A4–0x836000` (1.884 B; 30/11, pedal com todos os efeitos ligados: zerada em 2 leituras, escrita e releitura 2x em 3 pontos, zeros devolvidos, `legado/cube-ram-sonda.ps1`). **Não usar:** `0x833E14–0x834214` (pilha do 2º núcleo) e `0x805DA8–0x806000` (reseta o pedal em 30/11; retirada do `patch.js`) |
| L10 | Pilha e contexto do áudio | **RESOLVIDA no código (30/11)** | Amp = FreeRTOS "karaoke" (prioridade 9, pilha 1 KB, ~564 B nunca usados); efeitos = núcleo 1 (pilha 1 KB, 188 B usados); FPU preservada (`PendSV` da ROM). Pior caso estático: áudio 192 B, tarefa inteira 472 B, núcleo 1 312 B c/ interrupção; sobram ~624 B. Regra: gancho do amp ≤ ~256 B, sem recursão, parâmetros atômicos 32 bits. Reavaliado com tudo ligado (30/11): 460 B e 188 B |
| L11 | Bytes 13–15 dos presets | **Baixa prioridade** | O firmware grava os 48 B inteiros (`FUN_0083180c`, `0x30 B`). Como o Studio é a ferramenta, o CubeSuite fica fora |
| L12 | Testes automatizados | **FEITO (2026-11-29)** | Pedido de Gabriel ("sem ensaio no pedal, testes automatizados igual um dev sênior"). Limite: simulador imita protocolo e flash NOR, não o chip; no hardware, só área de código provada (30/11) |

## Testes automatizados (2026-11-29, atualizado em 01/12)

Comando único: `node ferramentas\testes\rodar-todos.js` (`--rapido` pula a mutação). Nenhum hardware é acessado.

| Componente / Suíte | O que cobre |
|---|---|
| **Pedal simulado** (`cube-rom.ps1 -Simulador <512 KB>`) | Imita modo C: ler antes de `0x81` devolve lixo; config persiste via `<imagem>.cfg`; apagar = `FF`; gravar = E lógico (flash NOR); CRC `0x82`; log em `<imagem>.log`. Injeta falhas via `CUBE_SIM_FALHA` (`apagar:0xS`, `gravar:0xS`, `instavel:0xS`, `cortar:N`). Cópias "antes" vão para `gravacoes-sim\` (nunca `backup\`). No `servidor.js`, usa `CUBE_ROM_SIMULADOR` |
| **12 suítes de 29/11** | Protocolo, gravação pelo editor, ajuste fino, simulador áudio x Java, `patch.js`, `gravar-patch` (recusas), `restaurar-fabrica` (recusas), ponte (acesso/nomes/frases), integração (`teste-integracao-flash.js`), ponta a ponta (`teste-ponte-simulador.js`), mutação (`teste-mutacao.js`) |
| **+5 suítes de 01/12 (total 17)** | Patch do motor de amp (gancho, setores, RAM, FPU, pilha), Twin leve pela RAM, motor em JS x C, limites da documentação (`checar-docs.js`), hook da documentação |
| **+8 suítes de 02–05/12** | `teste-cubebaby_plus_101..104.js`, `teste-eq4-master.js`, `teste-master.js`, `teste-arquitetura.js` e `teste-studio-navegador.js` (05/12: 26/26 OK) |
| **Geração 2.0 (`07/12`)** | `teste-cubebaby_plus_200.js` (build ARM `0xC50000`, 120 cadeias minimax, DSP C, `0x5F000`, 3 ganchos), `teste-cb2-studio.js` (codec 64 B, `simulador-v2.js` 48 kHz estéreo, UI/banco), `teste-master.js` e `teste-arquitetura.js` atualizados (suítes `101..105`/`motor2` removidas junto com os legados) |
| **Integração** (`testes\teste-integracao-flash.js`, base = backup 18:39) | Restaurar tudo igual = 0 escritas; ensaio 95 setores em ordem; setor 0; 3 setores corrompidos; cabeçalho estragado; dados intocados; `gravar-patch` (código antes do gancho); voltar; falhas e cortes de energia; leitura instável; backups reais intactos |
| **Ponta a ponta** (`testes\teste-ponte-simulador.js`) | HTTP → servidor → ferramenta → simulador com frases certas (`cubebaby_plus_200`): verificar, backup, gravar, voltar, restaurar código, setor 0, ensaio, `409` |
| **Mutação** (`testes\teste-mutacao.js`) | Planta 7 defeitos no `cube-rom.ps1`; todos pegos; restaura original (SHA256 conferido) |

## Etapa 2 e Etapas 3–4 (ENCERRADAS/FEITAS em 30/11–01/12)

> Itens 3 e 4 da Etapa 2 **dispensados por Gabriel em 01/12** (setor 0/cabeçalho lidos na ROM e testados no simulador). Etapa 3 (compilador ARM, `patch.js`, `cube-rom.ps1`, ponte Studio) e Etapa 4 (patch mínimo de contador validado no hardware em 30/11) **FEITAS**.

## Etapa 5. Cube Baby Plus 2.0 (`cubebaby_plus_200`, 07/12/2026)

> **Decisão de 07/12:** a arquitetura experimental `101..105` / Twin / motor v2 foi encerrada e substituída pela geração **Cube Baby Plus 2.0**, construída **100% sobre os blocos DSP originais**. Especificação detalhada em [cubebaby-plus-200.md](cubebaby-plus-200.md).

| # | Recurso | Situação em 07/12 (offline; no pedal, em diagnóstico de CPU desde 08/12: `17-plus-200-cpu-xip.md`) | Resumo |
|---|---|---|---|
| 1 | **Amp (9 originais) + EQ 3 bandas / Tone / Master** | **Pronto offline** | Gain (`0..100`), modo EQ 3 bandas (±12 dB) ou Tone fábrica (`0xC488C0`, 16 pos.), Master (`-24..+12 dB`) e mapa knob `TONE` (`dsp/amp/amp_orig.c`) |
| 2 | **Volume geral (`MV01`)** | **Pronto offline** | `0x80BF40` (`versao = 0x00020000`) + gancho de saída `0x46480` com rampa sem clique (`dsp/saida/saida_cb2.c`) |
| 3 | **Cadeia livre (5 blocos) + Saída DAC Estéreo** | **Pronto offline** | `AMP, IR, MOD, DLY, REV` nas 120 ordens com divisão minimax `N0`/`N1` (AMP/IR em núcleos opostos) e DAC estéreo intercalado `0x821AC0` (`cadeia.c`, `saida_estereo.c`) |
| 4 | **Modulação (7 tipos) Mono/Estéreo** | **Pronto offline** | Flanger, Tremolo/Pan, Phaser (`2/4/6` estágios), Auto-Wah, Filtro Varrido, Chorus (180° L/R em estéreo) e Dimension (4 modos fixos, estilo Boss Dimension C; valores = SUPOSIÇÃO a ajustar de ouvido) + Rate/Depth/Mix/Fb/LFO/Freq/mapa `MOD` (`mod_orig.c`) |
| 5 | **Delay (3 tipos) + BPM + Ping-Pong** | **Pronto offline** | Digital/Analog/Tape, Mono (~511 ms) ou Ping-Pong (~255 ms/lado), `ms` ou `BPM + Figura + Tap Tempo`, Feedback/Mix (`delay_orig.c`) |
| 6 | **Reverb (5 tipos) + Modulação na cauda** | **Pronto offline** | Room, Hall, Plate, Spring, Cloud; Mono/Estéreo, Decay, Mix, Tone, Modulação e mapa knob `REVERB` (`reverb_orig.c`) |
| 7 | **Persistência circular em flash `0x5F000`** | **Pronto offline** | 16×256 B com CRC-16 e trampolim dual-core RAM `0x80BC80` via SysEx `cmdOp=1` (`presets_ext.c`, `ram_trampoline.c`) |
| 8 | **Bluetooth no firmware + Studio** | Investigação offline (29/11) | `bluetooth.md`: só BT Clássico (A2DP + HFP/AT), áudio BT preservado em `saida_estereo.c`; ponte `SL_SPP` (`0x0080DD00`) pendente |

### Pré-requisitos (situação em 01/12)

| Pré-requisito | Situação |
|---|---|
| Cadeia de efeitos e folga de CPU | Achada e medida (L8) |
| Espaço de código em flash | **Confirmado:** `0x4EEBC–0x5FFFF` zerada no `.up` A (`69.956 B`, conferido 2x em 01/12 por Python e `cmp`); `patch.js` usa os 64 KB inteiros `0x50000–0x5FFFF` |
| RAM livre | ~2,8 KB comprovados (L9) |
| Compilador ARM | Instalado (Etapa 3) |
| Recuperação | Dada por confirmada (Etapa 2, decisão de Gabriel em 01/12) |


## Decisões, próximos passos e perguntas

Movido do `AGENTS.md` em 2026-12-12 (tarefa O01), como estava em 2026-12-10. O backlog vigente fica em `TAREFAS.md`.

**Lacunas** (`firmware-novo/docs/plano-firmware-novo.md`):

* Resolvidas: L1, L2, L3 (firmware original = `backup\rom-modo-c-studio-20261129-183939`), L6 (Cortex-M4 r0p1 FPv4-SP), L7 (2 núcleos), L10 (pilha de 1 KB) e L12.
* L4: área de código provada no pedal (2026-11-30); setor 0 e cabeçalho dispensados (2026-12-01).
* L5 (watchdog): ABERTA; o hardware reinicia quando trava.
* L8, L9 e L11: ⟨CONFIRMAR: situação⟩.

**Decisões vigentes:**

* 2026-12-07: o Plus 2.0 é construído 100% sobre os blocos DSP originais. A linhagem `cubebaby_plus_101..105` / Twin / motor v2 está encerrada. Foco único em `versoes/cubebaby_plus_200` e no Studio 2.0.
* 2026-12-07, saída: `saida_estereo.c` injeta L/R intercalado direto no fluxo do DAC (`0x821AC0` / `0x80D5D4`), com chave global Saída Mono. A gravação USB segue mono, e o semáforo `+0x62C` ⟨CONFIRMAR: base⟩ é exclusivo do áudio do PC.
* 2026-12-07, cadeia livre (5 blocos): divisão minimax entre `no17` (N0) e `no13` (N1), com AMP e IR em núcleos opostos nas 120 permutações. A entrada de AMP/IR soma o estéreo anterior: `(L+R)*0.5f`.
* Efeitos e Amp (tipos, tempos, EQ): `firmware-novo/docs/cubebaby-plus-200.md`.
* 2026-12-10: o fusível fica fora do firmware final; a recuperação de travamento é o modo C (usado em 2026-11-30 e 2026-12-08). O `cubebaby_plus_200` final pode sobrescrever o código de fábrica do nó 13 na RAM2 (cerca de 4,2 KB livres; mapa em `17-plus-200-cpu-xip.md`). A `diag200_fusivel` mantém o fusível até o Teste B.
* 2026-12-10: gravar código na RAM2 (setores `[0xA000, 0x12000)` ⟨CONFIRMAR: são setores da flash cujo conteúdo vai para a RAM2?⟩) é tipo novo: exige ampliar a trava do `gravar-patch` (T9) e OK da gravação.

**Próximos passos**, em ordem (cada gravação segue "Antes de qualquer gravação"):

1. Refazer o build: desde 2026-12-10, DLY e REV rodam da RAM.
2. Gravar o Teste B: `diag200-construir.js --espera` (o N0 espera o mutex com WFE; relógio exato do N1). Motivo: a auditoria offline de 2026-12-09 não achou erro de lógica em DLY/REV, e o bloco lento muda de lugar conforme o que o N0 faz ao mesmo tempo. Diagnóstico até 2026-12-08 (memset refutado; DLY 45 ms e REV 87 ms no N1; Amp \~2 ms no N0): `17-plus-200-cpu-xip.md`.
3. Ler o resultado ⟨CONFIRMAR: o que ler e com qual ferramenta⟩.
4. Se a causa não fechar: gravar as variações `--espera [--ativos=dly|rev|dlyrev] [--mono] [--trechos]`. O `--trechos` mede µs por trecho de DLY/REV (o chip não tem contador de ciclos; corrigido em 2026-12-10).
5. Gravar de novo a `diag200_fusivel` ⟨CONFIRMAR: a mesma `EEE270BA`, como estado seguro, ou uma nova com a correção?⟩.
6. Quando `no17` e `no13` ficarem abaixo de `2600 µs` ⟨CONFIRMAR: pior caso ou média?⟩: gravar o `cubebaby_plus_200` e validar `0x5F000`, o DAC estéreo e o `SL_SPP`.

**Perguntas em aberto:**

* se a 2ª porta micro-USB tem função além de energia e carga;
* suporte real do WS102 a BLE e ao pareamento `SL_SPP`;
* se o pedal aceita downgrade;
* OTA (`sl_update_root.bin` / `sl_update.upd2`);
* bytes `01 13..19` da identidade;
* CI de 8 pinos;
* nível de entrada do conversor.
