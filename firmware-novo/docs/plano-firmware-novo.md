# Plano do firmware novo: lacunas, etapas, testes e recursos

> Parte do `CLAUDE.md` movida em 2026-11-29 (reorganização do projeto; original em `backup\docs\pre-reorganizacao-20261129\CLAUDE.md`). Regras de segurança, decisões e estado atual: `AGENTS.md` (então `CLAUDE.md`) na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `AGENTS.md` ou por busca nos `docs/` das áreas e em `docs/descobertas/`.

## Ajustes no firmware atual (congelados em 2026-11-29)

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
| **+8 suítes de 02–05/12 (total 26)** | `teste-cubebaby_plus_101..104.js`, `teste-eq4-master.js`, `teste-master.js`, `teste-arquitetura.js` e `teste-studio-navegador.js` (**05/12:** 26/26 suítes OK, **580 verificações** c/ Playwright + ARM + mutação, 0 puladas) |
| **Integração** (`testes\teste-integracao-flash.js`, base = backup 18:39) | Restaurar tudo igual = 0 escritas; ensaio 95 setores em ordem; setor 0; 3 setores corrompidos; cabeçalho estragado; dados intocados; `gravar-patch` (código antes do gancho, só `0x49000`/`0x50000` mudam); voltar; falha de gravação para antes do gancho; corte de energia após apagar código/gancho = restaurar conserta; leitura instável = nada gravado; apagar ruim; patch repetido; gancho fora recusado; backups reais intactos |
| **Ponta a ponta** (`testes\teste-ponte-simulador.js`) | HTTP → servidor → ferramenta → simulador com frases certas: verificar, backup, gravar, voltar, restaurar código, setor 0, ensaio, `409` para operações simultâneas |
| **Mutação** (`testes\teste-mutacao.js`) | Planta 7 defeitos no `cube-rom.ps1` (gancho antes do código, sem conferência por setor no patch/restauração, gancho fora aceito, sem leitura 2x, sem conferência final, setor 0 junto com código); todos pegos; restaura original (SHA256 conferido) |

- **[VERIFICADO 2x] Resultados de 29/11:** rodada 1: 11 suítes / 239 verificações OK; rodada 2 (com mutação): 12 suítes / 249 verificações OK em 321 s; `cube-rom.ps1` intacto (`SHA256 b42e78f9…`); `backup\` sem nada novo.
- **Defeitos corrigidos pelos testes:** simulador esquecia config entre chamadas; cópias do simulador iam para `backup\gravacoes` (44 pastas de teste apagadas; backups reais intactos); faltava teste para leitura dupla na restauração.

## Etapa 2. Recuperação completa (ENCERRADA em 01/12)

> Itens 3 e 4 **dispensados por Gabriel em 01/12** (adiados em 30/11). Risco aceito: saída de setor 0 ou cabeçalho estragado lida na ROM (L2) e testada no simulador, mas nunca feita no pedal.

| Item | Descrição | Situação |
|---|---|---|
| 1 | Ferramenta `cube-rom.ps1` regrava faixa de código travada no `.up` A; testes offline 2x | **FEITO** |
| 2 | Regravar `0x1000–0x5FFFF` (95 setores) com CRC por setor e leitura 2x no fim | **FEITO no pedal (30/11)** (volta do patch do contador; mesmo caminho com conteúdo diferente) |
| 3 | Setor 0 (cabeçalho HLKJ + boot) com mesmo conteúdo (modo C vem antes na ROM) | **Dispensado (01/12)** |
| 4 | Prova real: estragar 1 byte do CRC HLKJ, confirmar falha no boot e recuperar no modo C | **Dispensado (01/12)** |
| 5 | Opcional: regravar `.up` inteiro e devolver IRs, amp 0 e presets do backup | Opcional |

**Roteiro do ensaio (itens 2–4, preparado em 29/11; nada enviado ao pedal; guardado se Gabriel voltar atrás):**
- **Verificações offline:** `rodar-todos.js` (com mutação): 12 suítes / 249 OK em 389 s; `cube-rom.ps1` (`B42E78F9…`) e `backup\` (391 arquivos) intactos. Node fora do PATH: usar `C:\Users\prest\tools\node\node.exe` (no PowerShell: `$env:PATH = "C:\Users\prest\tools\node;$env:PATH"`). Backup 18:39 (`12C08C5B…`) x `.up` A (`D99A9BC4…`) em `0x0–0x5FFFF`: 0 setores diferentes (`0743D385…`); CRC HLKJ `0x4839`; CRC setor 0 `0x709D`; 37 dos 95 setores zerados.
- **Lógica lida em `restaurar-fabrica`:** 95 setores `0x1000–0x5FFFF` em ordem (ler 2x → `antes_*.bin` → apagar + FF → gravar → CRC + 2 releituras; para no 1º erro; sobra de FF só avisa), fim `0x0–0x5FFFF` 2x = `.up` A. Sem "Ensaio", com estado das 18:39 seriam 0 setores gravados.
- **Passos:** (1) abrir Studio (`node studio\servidor.js`, Chrome, `http://localhost:8765/studio.html`); (2) ligar segurando C (nunca formatar); (3) engrenagem → "Firmware do pedal" → "Verificar pedal"; (4) backup pelo painel (código = `.up` A); (5) marcar "Ensaio" → "Ver plano" (95 setores); (6) com OK na hora, digitar `RESTAURAR CODIGO DE FABRICA`; (7) aguardar 95 gravados e "CONCLUIDA"; (8) novo backup no modo C = passo 4; (9) religar e ouvir. (Bateria carregada; não desligar/desconectar durante os 95 setores; se cair, ligar no modo C e rodar sem "Ensaio".)

## Etapa 3. Infraestrutura do firmware novo

| Item | Componente | Situação e especificações |
|---|---|---|
| 1 | **Compilador ARM** | **FEITO (29/11, OK de Gabriel):** `C:\Users\prest\tools\arm-gnu-toolchain-15.3.rel2\extraido\bin` (GCC 15.3.1, zip oficial `gitlab.arm.com` `289.240.072 B`, SHA256 `0daff414…21db8cb9e` em `download\`, 1,1 GB extraído via `C:\Windows\System32\tar.exe`). Flags: `-mcpu=cortex-m4 -mthumb -mfloat-abi=soft -Os -ffreestanding -nostdlib -fno-builtin` (`"fpu": true` usa `-mfloat-abi=hard -mfpu=fpv4-sp-d16`). **Teste offline 2x:** `gancho_teste.c` em `0xC50000` (32 B, `94feae84…`): soma 1 em `0x80BC80` e `bx ip` p/ `0x809E81` com `r0–r3` intactos (literal `0x00C50001`). Setor `0x50000` vazio e `0x80BC7C–0x80BFFF` sem ref. no `.up` |
| 2 | **Gancho (`FUN_00c49934`)** | **[VERIFICADO no .up + decompilado, 29/11]:** literais na flash logo após `FUN_00c49934` (38 B, 1 chamador): arquivo `0x49A5C` (CPU `0xC4995C`) = `0x809E71` (nó `0x13`, efeitos) e `0x49A60` (`0xC49960`) = `0x809E81` (nó `0x17`, amp), lidos via `ldr r3,[pc,#…]` (`4b06`/`4b02`) e gravados em `nó+0x28`. Setor `0x49000` também guarda o tratador SysEx (recuperável pelo modo C) |
| 3 | **Área de código livre** | Flash `0x4EEBC–0x5FFFF` (~68 KB, CPU `0xC4EEBC–0xC5FFFF`), executa direto da flash; chama ROM/funções por endereço fixo |
| 4 | **`firmware-novo\patch.js`** | **FEITO (29/11):** uso `node patch.js <projeto.json> <saída> [.up A]`. Confere `.up` A (SHA256/CRC), compila com `-Werror`, recusa `.data/.bss`, insere só em área zerada, valida literal antigo antes de trocar por `símbolo \| 1`, recalcula CRC do CONFIG, garante intocados HLKJ/boot/TB20/`0x806000`/seção cifrada, gera `firmware.up`, `.bin` por setor e `relatorio.txt`. **Teste `teste-patch.js` 2x OK** (bom + 10 recusas): patch teste `eb0637ea…`, 33 B mudados (28 código + 3 gancho `0x49A60`→`0x00C50001` + 2 CRC `0xACDE→0xBE7E`), setores `0x49000`/`0x50000`; conferido por `UpTool.java info`, `cmp` e desmontagem |
| 5 | **`cube-rom.ps1 -Acao gravar-patch`** | **FEITO (29/11, v3-patch):** revalida `.up` A, tamanho, CRC, bytes só em `0x14`, `0x49A5C/0x49A60` e `0x50100–0x600FF`; gancho com bit Thumb apontando para `0xC50000–0xC5FFFF` não vazio; setores só `0x49000` e `0x50000–0x5F000`. Grava código antes e gancho **por último** (ler 2x, `antes_*.bin`, apagar+FF, gravar, CRC + 2 releituras; fim `0x0–0x60000` 2x). Frase: `GRAVAR PATCH <sha8>`. Salva `novo_*.bin`/`fabrica_*.bin`. **`teste-gravar-patch.js` 2x: 17 OK** (ordem `0x50000→0x49000`, CRCs `0x102D/0xDCD7`, 9 recusas) |
| 5b | **Painel "Firmware do pedal" (Studio)** | **FEITO (29/11):** engrenagem do Studio → ponte `servidor.js` → `cube-rom.ps1`. Ações: `status` (`info`), `backup` (`backup\rom-modo-c-studio-<data>\`), `patches` (`saidas\<nome>`), `plano`, `gravar` (`GRAVAR PATCH <sha8>`), `voltar` (`VOLTAR FABRICA <sha8>`, gancho 1º). Travas: POST mesmo Origin, token `/api/firmware/token`, JSON, lista fechada, 1 op por vez. Patch `teste-contador` (`EB0637EA`). **`teste-ponte-firmware.js` 2x: 24 OK** (bug aspas em `'-Acao'` corrigido). **No pedal:** backup (`12C08C5B…` em `backup\rom-modo-c-studio-20261129-183939`), gravar patch (`teste-contador`, `motor-leve`) e restaurar código testados; "Voltar" só no simulador. Cosmético: acentos ANSI no log do PS 5.1 |
| 6 | **RAM para estado novo** | Só sobras comprovadas: `0x80BC7C–0x80C000` (900 B) e `0x8358A4–0x836000` (1.884 B); `0x805DA8` reseta. Basta p/ EQ e controles; buffers grandes exigem achar mais RAM |

## Etapa 4. Primeiro patch mínimo — FEITA no pedal em 30/11 [VERIFICADO 2x]

- **Objetivo:** embrulho no nó `0x17` que chama o original e soma contador na RAM (~375/s via SysEx mem 4, sem mudar o som) para provar ciclo completo.
- **Execução no pedal (30/11):** patch `teste-contador` (`EB0637EA`) gravado pelo painel às 20:38 (antes da Etapa 2); backups 20:40/20:42 com `0x49000`/`0x50000` = patch; 1ª tentativa "não ligou", 2ª ligou (causa não identificada); som normal; `0x80BC80` subindo **377,9/s** entre 2 leituras e **374,6/s** desde o boot. Desfeito no modo C via "Restaurar área de código" (2 setores regravados, 93 iguais, `0x0–0x60000` 2x = `.up` A); backup 20:55 = `.up` A (só `0x7D000` difere). Pedal ligou normal depois.

## Etapa 5. Recursos novos

> Fluxo por recurso: simulador/offline → gravar → ouvir → manter ou voltar → medir CPU depois de cada um.

| # | Recurso | Situação | Detalhes, restrições e desenho técnico |
|---|---|---|---|
| 1 | **Motor Twin (slot 1) + EQ 4 bandas (slots 2–9)** | **Pronto offline (02/12)** | Twin (Gain/Bass/Mid/Treble/Presence/Master; `motor-amp.md`, `roteiro-twin-leve.md`) + EQ 4 bandas (Bass/Middle/Treble/Presence no lugar do tone nos amps 2–9, ~40% CPU livres; `cubebaby_plus_102` + Studio em `eq-4-bandas.md`). Dividem byte do tone e bytes `13–15` do preset (01/12): slot 1 = Twin, slots 2–9 = EQ. **05/12:** `cubebaby_plus_104` unifica os controles (mesmos bytes 13–15 do Twin em todos os slots) e soma o Master nos slots 2–9 (`eq-4-bandas.md` §6; pronto offline). **06/12:** `cubebaby_plus_105` (Polish nos slots 2–9, `eq-4-bandas.md` §7) é a 1ª a gravar e ouvir no pedal |
| 2 | **Volume master pelo editor** | **Pronto offline no DSP/Studio (04/12, `cubebaby_plus_103`)** | RAM `0x80BF40` (`MV01`, `16 B`) + gancho nó `0x13` (`master_no_13`) com rampa anti-clique (~20 ms) e bypass bit-exato em `127`; `#masterKnob` no Studio autodetecta `MV01` (`LIVE`+`PRESET`). Ver `volume-master.md`. Build ARM/pilha/`-Simulador` validados (05/12); falta gravar/ouvir no pedal |
| 3 | **Rampas anti-clique** | Pendente | Ao ligar/desligar efeitos, portadas do firmware B |
| 4 | **Distorção assimétrica nos amps** | Coberta pelo motor v2 (06/12) | Triodo assimétrico com ADAA e bias por estágio no motor v2 (`perfis-de-amp.md`); os slots 5–9 seguem de fábrica |
| 4a | **Perfis novos + motor v2** (plano de 06/12) | **Fase 2 pronta offline (06/12)** | Motor v2 = ADAA + falante no laço (Twin v2: fizz 16–28 dB menor; regressão bit a bit com a 1.0.5); Fase 3: Bassman 5F6-A, AC30 Top Boost e JCM800 2203 nos slots 2–4 + página A/B; Fase 4: RAM/CPU (código quente ~2,8 KB); Fase 5: `cubebaby_plus_106`; pedal só depois da 1.0.5 gravada e ouvida. Ver `perfis-de-amp.md` |
| 4b | **"IR Bakery" no Studio** | Depois | Filtros antes do corte em 512, fase mínima, janela Tukey, nível por RMS, aviso de dupla contagem (`perfis-de-amp.md`) |
| 5 | **Modulação configurável** | Pendente | Chorus, phaser, tremolo, vibrato, Dimension; função do knob no editor; núcleo dos efeitos tem só ~16% livres |
| 6 | **Reverb melhor (plate)** | Pendente | Provavelmente substituindo o atual, por falta de CPU |
| 7 | **Bluetooth no firmware + Studio** | Investigação offline feita (29/11) | `bluetooth.md`: só BT Clássico (A2DP + HFP/AT), sem BLE (`SL-BLE` ausente) e callback SPP (`0x0080DD00`) nulo. Definir: (a) liga/desliga BT no boot/ao vivo; (b) volume áudio BT / desconectar / renomear; (c) testar `SL_SPP` via RFCOMM ligando `0x0080DD00` ao `sysex_tratador` (Studio via COM/Web Serial/`servidor.js`; Web Bluetooth exigiria BLE) |
| 8 | **Telas novas no Studio** | Pendente (EQ/Twin/Master feitos) | Telas para modulação, reverb e configurações de Bluetooth (EQ, Twin e `#masterKnob` feitos) |
| 9 | **Tap tempo do delay** | Desenhado (30/11, deixado p/ depois) | Caminho A (Studio por enquanto). Linha do delay = `16.384` amostras = máx. ~341 ms [VERIFICADO]; subdivisões > 341 ms desativadas. Studio: botão Tap (média toques, zera após 2 s) grava em `estado+0x696` via `P.FX`. **LED footswitch B (firmware novo):** palavra LEDs = `u16` em `0x80CB70` (`leds_atualizar` `0x8319CC` → `FUN_00831868` p/ 74HC595; tabela `0x80C069` bits `3, 0, 10` → **B = bit 0**). Trocar `bl 0x8319CC` em `0x83233C` (RAM2; arq. `0xC13C`, setor `0xC000`, sem CRC no boot) p/ acender bit 0 no 1º quarto da batida c/ delay ligado; exige estender `patch.js` e `gravar-patch` (setor `0xC000` + `0xC13C–0xC13F`) com testes/mutação. Pendente: manter tempo ao mexer no knob/preset (bytes livres já usados pelo Twin) |
| 10 | **Biblioteca local + seletor de banco (Studio)** | A validar viabilidade (02/12) | Acervo no Studio (ex.: ~20 modelos de amp além dos 9 slots) com lista suspensa de banco/slot destino. Validar: (a) IRs (8 slots) e amps originais (`0x60000–0x68FFF`) já aceitam SysEx; no motor novo, perfis graváveis em flash/slot sem recompilar `.up`; (b) mod/delay/reverb hoje só têm RAM (`P.FX`) ou tabelas `< 0x60000`: validar persistência, RAM, flash e CPU p/ carregar por banco |

## Etapa 6. Publicação (só quando Gabriel decidir)

- Publicar só código e patches próprios aplicados sobre o `.up` oficial do usuário; nenhum binário da Cuvave. Versões para B e C depois, refazendo os ganchos nesses firmwares.

## Firmware novo (fase 7): arquitetura, decisões e requisitos

- **Caminho:** patch binário do `.up` A (sem SDK; reescrever do zero é inviável), código em C (ARM gcc) nos espaços livres, chamando a ROM, recalculando CRCs e cifrando a seção quando alterada.
- **Decisões de Gabriel:**
  1. **EQ dentro do amp (slots 2–9):** 2 biquads do tone viram EQ no núcleo do amp (Bass, Middle, Treble, Presence por preset; prévia no editor; opção de knob tone controlar 1 banda; reusar ou não `eq10_calcular_biquads`; byte do tone + bytes livres). Slot 1 usa motor Twin (01/12).
  2. **IR maior descartado:** não cabe (+~45% no núcleo dos efeitos). Basta configurar o IR no Studio.

| Recurso pedido | Detalhes e restrições |
|---|---|
| **Modulação única configurável** | Editor escolhe efeito (chorus, phaser, tremolo, vibrato, chorus estilo Boss Dimension) e função do knob (mix, profundidade ou velocidade) por preset. Armazenamento a definir (bytes `13–15` ficaram com amp/EQ em 01/12). Dimension = 2 linhas chorus com LFO oposto e mistura cruzada (conhecimento geral, não verificado; rende mais em estéreo) |
| **Distorção assimétrica** | Nos amps (hoje a curva é espelhada) |
| **Reverb melhor** | Cauda atual soa "digitalizada" (causa provável no código: Schroeder simples em ponto fixo 16 bits); pergunta aberta sobre plate |
| **Volume master pelo editor** | Hoje vem só do knob físico (`0x80CB04+5` → `0x80CB84`); **`cubebaby_plus_103` (04/12):** multiplicador pós-efeitos no nó `0x13` via `0x80BF40` (`MV01`, volátil na RAM; knob físico preservado). Persistência em flash se desejada depois |
| **Rampas anti-clique** | Portar do firmware B para o A |
| **Bluetooth pelo Studio** | Ligar/desligar (inclusive no boot), volume áudio BT, conexão/nome e possível ponte sem fio via SPP (`0x0080DD00` → `sysex_tratador`) para o Studio (sem BLE no original) |
| **Biblioteca local com seletor de banco** | Amps (~20 modelos), modulações, delays, reverbs e IRs gravando no banco escolhido via lista suspensa (Etapa 5.10) |

### Pré-requisitos (situação em 01/12)

| Pré-requisito | Situação |
|---|---|
| Cadeia de efeitos e folga de CPU | Achada e medida (L8) |
| Espaço de código em flash | **Confirmado:** `0x4EEBC–0x5FFFF` zerada no `.up` A (`69.956 B`, conferido 2x em 01/12 por Python e `cmp`); `patch.js` usa os 64 KB inteiros `0x50000–0x5FFFF` |
| RAM livre | ~2,8 KB comprovados (L9) |
| Compilador ARM | Instalado (Etapa 3) |
| Recuperação | Dada por confirmada (Etapa 2, decisão de Gabriel em 01/12) |
