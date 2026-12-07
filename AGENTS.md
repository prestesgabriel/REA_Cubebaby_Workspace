# Cube Baby: engenharia reversa do firmware

**Manual central do projeto para qualquer agente de IA** (Claude, Codex etc.); o `CLAUDE.md` só importa este arquivo. Até 02/12/2026 este texto ficava no `CLAUDE.md`: nos registros datados e no histórico, "CLAUDE.md" quer dizer este manual. Valem para qualquer tarefa sobre o pedal, arquivos .up, CubeSuite, SysEx, presets, IRs ou firmware. **Reorganizado em 2026-11-29; estado atualizado até 2026-12-06** (este arquivo é carregado em toda sessão, então fica curto, com regras, decisões e estado; os detalhes técnicos ficam em `docs/` de cada área (`referencia/docs/`, `firmware-novo/docs/`, `studio/docs/`) e são lidos quando o assunto aparece; ver "Onde está cada assunto" no fim). Registro das descobertas: `docs/FINDINGS.md` (regras e índice) e um arquivo por assunto em `docs/descobertas/`. Histórico (só consulta, **não** é estado atual): `docs/historico/`. A fonte de verdade é este arquivo + `docs/`.

A cada descoberta (data, afirmação, rótulo, fonte e como validar): (1) achar o arquivo do assunto no índice de `docs/FINDINGS.md` e acrescentar o item no fim dele, em `docs/descobertas/`, seguindo as regras da central (a central não recebe descobertas e fica com menos de 80 linhas; arquivo de assunto com mais de 300 linhas vira subassuntos; assunto novo = arquivo novo + linha no índice); (2) se mudar o estado atual, atualizar também o arquivo do assunto em `docs/` da área correspondente; (3) atualizar este arquivo só quando mudar regra, decisão, roteiro, lacuna ou pendência, e mantê-lo curto (detalhe técnico novo vai para o `docs/` da área). **Limites de tamanho de todo .md: só em `ferramentas/testes/checar-docs.js`** (com a fonte de cada um; no Claude Code, um hook avisa ao editar por Write/Edit); depois de editar qualquer .md, também por script ou `sed`, rodar `C:\Users\prest\tools\node\node.exe ferramentas\testes\checar-docs.js`. Ao mudar uma decisão, remover ou corrigir o texto que ela tornou falso. Corrigir o item no lugar em vez de acrescentar uma seção nova que o contradiga; no registro, o item corrigido vai para `13-conclusoes-superadas.md`. Ler só o arquivo de descobertas do assunto, nunca todos. Ao mover texto entre arquivos, conferir por 2 métodos que nenhuma linha se perdeu.

## Objetivo e usuário
- Melhorar os amps do Cube Baby no estilo do UltraRig (Tank-G). Gabriel escolheu firmware próprio, não só pré-processar IRs.
- **Firmware novo = "Cube Baby Plus"** (05/12); Twin Reverb é só o amp do slot 1; pastas `cubebaby_plus_10x`.
- Pedal: versão normal (não AC nem Bass), micro-USB, só modos LIVE e PRESET (sem EDIT), placa "Cube Baby MB V12".
- Gabriel se diz leigo em eletrônica e programação. Não tem ferramentas de bancada: consegue ligar o pedal no PC e tirar fotos.
- Responder em português, de forma concisa e com exemplos. Ele prefere delegar a implementação inteira. Explicar passos manuais um a um.

## Regras de segurança (valem sempre)
1. **Nenhuma escrita no pedal**: nada de gravar firmware, preset, IR ou parâmetro, e nada de "force upgrade". Isso só muda com pedido explícito de Gabriel e com os pré-requisitos da seção "Antes de qualquer gravação".
2. Antes do primeiro envio de qualquer SysEx, conferir o opcode no código-fonte da ferramenta de origem, mostrar os bytes a Gabriel e esperar o OK. Não adivinhar nem varrer opcodes.
3. Não atualizar o firmware do pedal antes de ter um dump do atual. O antigo (sem EDIT) pode não ser recuperável.
4. Não executar binários da fabricante nem baixar arquivos sem perguntar. A análise é estática, em cópias.
5. Não inventar protocolo, checksum, endereço ou chip. Marcar cada afirmação como [VERIFICADO], [RELATO] (fonte lida ou citada, não testada por nós) ou [SUPOSIÇÃO].
6. *(Regra removida por decisão de Gabriel em 07/12/2026: o `REA_Cubebaby_Original` é público e inclui material da fabricante.)* O UltraRig é PolyForm Noncommercial e sem código-fonte publicado: serve de referência de método.
7. **GitHub (decisão de Gabriel, 01/12/2026):** **esta pasta do projeto é o próprio repositório git**, ligado ao repositório **PRIVADO** `prestesgabriel/REA_Cubebaby_Workspace` (firmware novo, Studio, ferramentas, backups, dumps, `.up`/`.bin` da fabricante em `referencia\` e `.claude\`). Desde 07/12 a decompilação e a reescrita do firmware original estão no repositório `prestesgabriel/REA_Cubebaby_Original`, **PÚBLICO** por decisão de Gabriel (07/12), com tudo o que veio da pasta, inclusive material da fabricante; as regras abaixo de nunca tornar público valem para **este** repositório. Serve para Gabriel trabalhar online com outras ferramentas e LLMs. **Nunca tornar público, nunca mudar a visibilidade, nunca adicionar colaboradores nem ligar a serviços sem pedido dele.** Commit e envio (push) só quando ele pedir; antes de enviar, conferir que nada tem senha, chave ou token. O firmware para publicar irá num **repositório separado e limpo**, criado por Gabriel, sem nada da fabricante nem do pedal. Não criar outros repositórios por conta própria. A cópia antiga `C:\Users\prest\repos\REA_Cubebaby_Firmware` está obsoleta: não usar.
8. **Trabalho online ou por outra ferramenta (sem o pedal ligado):** só análise, código e documentação. Toda leitura ou escrita no pedal acontece só no PC de Gabriel, pelas ferramentas com trava e com o OK dele na hora. Mudanças feitas online chegam aqui por `git pull` antes de continuar; nunca sobrescrever trabalho de lá sem olhar.

### Validação dupla (regra de Gabriel)
Cada dado ou conclusão usado para avançar precisa de **pelo menos duas validações com resultado idêntico** (mesmo SHA256 / 0 bytes diferentes / mesma conclusão por dois métodos). Se discordarem: parar, achar a causa, revalidar até concordarem. Nada avança com dado divergente.
Toda escrita: (a) ler/dump antes, (b) escrever, (c) reler 2x e comparar, (d) só então seguir.

### Limites e travas de escrita
1. **A memória 4 (RAM) não tem limite no firmware** (leitura e escrita): um deslocamento errado pode travar o pedal até religar. Escrever só pelas funções com trava do `protocolo.js` (ou da ferramenta citada). **Já enviadas ao pedal real:** bloco do amp (estado+0x10+k, k em [2, 0x62C)); 13 campos do LIVE (0x80CB74); campos de **reverb** da lista fechada `P.FX`; presets (mem 5); medidor de CPU (`cube-medidor.ps1`); Twin pela RAM (`cube-twin-ram.ps1`, 30/11: código em 0x80BC80 e 0x8358A4-0x835FFF, contadores em 0x80BF00 e só 1 byte do ponteiro, 0x825ED9). **Nunca escrever em 0x805DA8-0x806000: reseta o pedal (30/11).** **Programadas mas ainda NÃO testadas no pedal real:** `liveExtraWriteRequest` (bytes 13-15 do Twin em `0x80CB81..0x80CB83`); IR na RAM (faixa [0x768, 0xF6C); 0xF6C já é o volume, fora da faixa) e os campos de mod e delay da `P.FX`. **Tipo de escrita novo exige OK explícito, com os bytes mostrados antes.** Mem 5 (presets) também não tem limite.
2. **Mem 0 por SysEx só tem piso (>= 0x60000), não tem teto:** nunca gravar/apagar acima de 0x7FFFF; nunca nos setores 0x72000 (presets, só pelo caminho de salvar preset) e 0x73000-0x7FFFF (sistema) sem análise.
3. **Apagar (0x21) apaga um setor inteiro de 4 KB:** antes, ter o setor salvo e lido 2x.
4. **O firmware grava sozinho** (0x7D000 ao ligar; 0x72000 ao salvar preset): essas áreas mudam entre dumps.
5. **Leituras mem 4 fora do que já foi lido** (flash do app, RAM, ROM 0x0-0x6FFFF) podem travar; **não ler periféricos** (0x40000000+).
6. **Opcodes:** usar só os que estão no `sysex_tratador` com o efeito lido nas instruções. **0x24 é proibido** (o firmware normal não o trata; no CubeSuite é soma de 16 bits, provavelmente de outro modo: SUPOSIÇÃO). Não varrer opcodes. **Lição do 0x24:** um opcode lido no código de outro modo ou de outra ferramenta não prova o efeito no modo normal; se as fontes divergem, parar e pedir OK explicando o risco de escrita. O tipo 0x12 está no tratador (resposta constante), mas nunca foi enviado por nós.
6b. **Confirmação digitada nos editores é de Gabriel;** o agente de IA só pode digitá-la numa restauração combinada antes (volta ao estado de referência).
7. **Modo C (ROM):** só pelo `ferramentas\cube-rom.ps1` e suas travas (seção "Recuperação"). **Nunca formatar** a unidade "SMTLINK DEVICE". Nunca apagar a flash inteira.
8. Nunca gravar os firmwares B ou C neste pedal. Sem overclock (decisão de Gabriel).

## PLANO ATUAL — roteiro oficial, em ordem
| # | Fase | Situação em 2026-12-01 |
|---|---|---|
| 1 | Engenharia reversa e cópia do original | **FEITO**: base, mapa de memória completo (flash, 3 blocos de RAM, seção cifrada, ROM), dump do firmware 3x, ROM 2x, RAMs 2x, flash crua inteira (512 KB) pelo modo C; pedal = `cubebaby_A_20220706.up` |
| 2 | Decompilação completa | **FEITO (v6)**: 2819 funções, 0 falhas, 34 nomes validados; pendências só no boot (3 funções) e 4 pontos menores da ROM |
| 3 | Ferramentas | **FEITO**: dados (`UpTool.java`, `cube-write-sector.ps1`, `cube-restore-bank.ps1` só no modo mostrar) e firmware novo (compilador ARM instalado, `patch.js`, `cube-rom.ps1` com `gravar-patch`/`restaurar-fabrica`/simulador) |
| 4 | Primeiro ciclo de gravação mínimo | **FEITO** (2026-11-28, ver "Fase 4") |
| 5 | Editor web (Cube Baby Studio) | **FEITO**, inclusive o painel "Firmware do pedal" (backup, gravar patch e restaurar código validados no pedal; botão "Voltar" só no simulador) |
| 6 | Melhorias por dados no firmware original | **CANCELADA** (decisão de 2026-11-29: foco 100% no firmware novo; a tabela congelada está em `firmware-novo/docs/plano-firmware-novo.md`) |
| 7 | Firmware modificado com efeitos novos | **EM ANDAMENTO** (ver "Próximos passos") |

## PRÓXIMOS PASSOS (planejado em 2026-11-29, atualizado em 2026-12-01)
**DECISÃO DE GABRIEL (2026-11-29): foco 100% no firmware novo.** Não mexer mais no firmware original (nada de ajustar amps, IRs, efeitos ou testar o Studio no firmware atual). O **Cube Baby Studio é a ferramenta** do projeto, inclusive para gravar o firmware. Prioridade: **fechar as lacunas de segurança e estabilidade** (tabela abaixo) antes de gravar qualquer código novo.
Ordem: Etapa 2 (encerrada em 01/12: Gabriel dispensou a prova do setor 0 e do cabeçalho quebrado) → 3 e 4 (feitas) → 5 → 6. Toda gravação: OK de Gabriel, backup lido 2x antes, releitura 2x depois.

**Lacunas L1-L12, testes e Etapas 2-6: detalhes em `firmware-novo/docs/plano-firmware-novo.md` (ler antes de mexer no firmware novo).** Resumo (01/12): L1, L2, L3 (**firmware-original** = `backup\rom-modo-c-studio-20261129-183939`) e L12 resolvidas; L4: área de código provada no pedal (30/11), setor 0/cabeçalho dispensados (01/12); L5 watchdog ABERTO (02/12: falha reinicia o pedal pelo hardware; o firmware só trava em laço); L6 (Cortex-M4 r0p1, FPv4-SP), L7 (2º núcleo = efeitos) e L10 (pilha 1 KB, FPU preservada) resolvidas; L8 Twin leve = 35% CPU (65% livre; `xTickCount = 0x801528`); L9 ~2,8 KB livres (`0x80BC7C-0x80C000`, `0x8358A4-0x836000`; `0x805DA8` reseta); L11 baixa prioridade. Etapas 2, 3 e 4 encerradas/feitas. Testes: `C:\Users\prest\tools\node\node.exe ferramentas\testes\rodar-todos.js` (`--rapido` pula mutação; sem hardware; `ferramentas/externas.js`).

**Decisões de Gabriel (2026-11-29):** (1) **Prova de recuperação no hardware do setor 0 e do cabeçalho quebrado (Etapas 2.3-2.4): DISPENSADA** (Gabriel, 01/12; em 30/11 estava adiada). Valem como prova: a área de código restaurada no pedal (30/11), o pedal simulado (L12) e a leitura da ROM (L2: o modo C é decidido antes de ler a flash). Risco aceito: a saída de um setor 0 ou cabeçalho estragado nunca foi feita no pedal. Cada gravação continua com OK na hora; (2) **sim** ao compilador ARM na Etapa 3 (antes de baixar, mostrar nome, fonte e tamanho do arquivo); (3) **ordem da Etapa 5 aprovada**; em 01/12 o motor de amp novo (Twin no slot 1) entrou no item 1, e o EQ de 4 bandas ficou para os amps 2-9, nos mesmos bytes 13-15 do preset (o significado depende do amp escolhido).
(4) **Reverb (plate) e os outros efeitos (modulação, delay) ficam para a customização do firmware novo** (Etapa 5); no firmware atual não se ajustam nem se testam mais efeitos (decisão de Gabriel, 2026-11-29).
(5) **Bluetooth (2026-11-29):** investigar o Bluetooth no decompilado para configurar pelo Studio e verificar conexão sem fio para o WebApp (investigação offline concluída; resta testar conexão SPP no pedal no momento oportuno).
(6) **Timbre (06/12):** perfis novos (Bassman, AC30 Top Boost, JCM800) em slots fixos e motor v2 com anti-aliasing e falante, inclusive no Twin; a 1.0.5 fica para A/B e a 1.0.6 só vai ao pedal depois da 1.0.5 gravada e ouvida; compensação por DI depois (`perfis-de-amp.md`).

## Pendências e perguntas em aberto
**Twin no pedal (02/12):** `0x50000-0x51000` = `motor-leve` inerte (`4993086C…`; aprovado pela RAM: **934 µs = 35% CPU**). **Prontos offline:** `saidas/cubebaby_plus_101` a `105` (Twin no slot 1; EQ4, Master e Polish nos slots 2–9; `eq-4-bandas.md`) e o Studio. **Próximo:** gravar a **1.0.5** no pedal (com OK) + backup + ouvir; só depois a 1.0.6 (perfis novos).
**Testes no firmware original:** **cancelados** (decisão de 2026-11-29).
**Recuperação:** testada no pedal simulado (`rodar-todos.js`) e, **em 30/11, no hardware para a área de código** (patch do contador desfeito pelo modo C, "Restaurar área de código", conferido 2x). Setor 0 e cabeçalho quebrado: prova no pedal dispensada (01/12); `restaurar-fabrica -Parte setor0` só testada no simulador.
**Perguntas de Gabriel sem resposta final:** (gatilho por software para o modo C: respondido em 30/11, não existe no firmware original; ver `descobertas/09`) verificar se o hardware/ROM do WS102 tem suporte real a BLE (não inicializado no `.up`) e testar futuramente se o `SL_SPP` do BT Clássico pareia como porta serial COM para uso no Studio.
**Em aberto:** se as saídas são estéreo (30/11: o áudio do PC entra estéreo e é misturado na saída, SUPOSIÇÃO forte de fone estéreo; ver "Conexões" em `pedal-usb-sysex-presets.md`); o que faz a 2ª porta micro-USB (o firmware só tem um dispositivo USB); se o CubeSuite preserva os bytes 13-15 dos presets; ordem completa dos amps no seletor (posições 1 = amp 0 e 4 = amp 3 provadas); se aceita downgrade; atualização OTA e uso de `sl_update_root.bin`/`sl_update.upd2`; significado dos bytes `01 13..19` da identidade; função do CI de 8 pinos; nível de entrada do conversor.

### Checklist antes de gravar firmware MODIFICADO (todos obrigatórios)
- [x] Variante do pedal conhecida (A, por dump do código)
- [x] Formato e checksums: CRC do .up, do cabeçalho HLKJ, da boot e da seção 0x806000 entendidos; campo 0x81E6 **dado por resolvido por Gabriel em 01/12** (não é comparado no boot, provado no código da ROM; os patches não o tocam; o que o atualizador do CubeSuite confere fica sem análise porque não o usamos para gravar)
- [x] Backup completo com duas leituras idênticas (flash 512 KB pelo modo C; refazer antes de gravar)
- [x] Recuperação confirmada e testada, incluindo volta ao original (no pedal simulado: sim; **no hardware: área de código sim, 30/11**; setor 0 e cabeçalho quebrado: **prova dispensada por Gabriel em 01/12, risco aceito**)
- [ ] OK explícito de Gabriel, ciente do risco de brick

Se não der para cumprir um item, parar e dizer qual. Backup de presets e IR não é backup do firmware.

## Onde está cada assunto
Ler o arquivo do assunto **antes** de mexer nele. Texto movido deste manual (então `CLAUDE.md`) em 29/11 e atualizado desde então; para achar um termo, buscar nos `docs/` das áreas e em `docs/descobertas/`.
| Arquivo | Seções |
|---|---|
| `firmware-novo/docs/plano-firmware-novo.md` | Firmware novo (fase 7) |
| `firmware-novo/docs/roteiro-twin-leve.md` | Roteiro e resultado do teste do Twin leve no pedal (01/12) e próximos passos |
| `firmware-novo/docs/motor-amp.md` | Motor de amp novo (Gain/Bass/Mid/Treble/Presence/Master; Twin no slot 1): viabilidade, arquitetura, perfil |
| `firmware-novo/docs/perfis-de-amp.md` | Perfis novos (Bassman, AC30, JCM800) e motor v2 (ADAA, falante); laboratório de timbre; estudo de 06/12 |
| `firmware-novo/docs/recuperacao-modo-c.md` | Recuperação do firmware de fábrica (modo C = modo de gravação da ROM); CubeSuite e backup antes de uma regravação completa |
| `referencia/docs/memoria-up-boot-e-variantes.md` | mapa de memória do `.up` A, formato do `.up`, cadeia de boot, firmwares A/B/C |
| `referencia/docs/decompilacao-e-funcoes.md` | decompilação v6 (o arquivo está no Original), funções e módulos úteis, scripts de análise |
| `referencia/docs/software-da-fabricante.md` | software da fabricante, CubeSuite, guias de terceiros [RELATO] |
| `referencia/docs/pedal-usb-sysex-presets.md` | hardware, pedal no PC, leitura de código/RAM/ROM, SysEx do modo normal, presets, estado LIVE/PRESET, bytes de referência, quadros 0x24 (proibido) |
| `referencia/docs/dsp-amps-ir-efeitos.md` | estado do DSP (RAM 0x834660), os 9 amps, pré-ganho e simulador, bloco de IR, cadeia de áudio, parâmetros de mod/delay/reverb |
| `referencia/docs/cpu-e-ram.md` | CPU e RAM |
| `referencia/docs/bluetooth.md` | Bluetooth (análise offline de 29/11) [VERIFICADO] |
| `referencia/docs/precedentes-e-fatos-menores.md` | precedentes, pontos descartados e fatos menores |
| `studio/docs/studio-e-ferramentas.md` | Cube Baby Studio e ferramentas; Editor web; UpTool.java (offline); cube-write-sector.ps1 (setor de amp/IR por SysEx); Fase 4: primeiro ciclo de gravação (2026-11-28) |
| `docs/FINDINGS.md` | central do registro de descobertas: rótulos, formato, como registrar e índice dos arquivos de `docs/descobertas/` |
| `docs/descobertas/` | registro das descobertas, um arquivo por assunto (`01-...` a `15-...`; números = "seção N" citada nos itens); conclusões superadas em `13-conclusoes-superadas.md` |
| `docs/historico/` | versões antigas (não usar como estado atual) |

## Pastas e arquivos grandes
- **Duas áreas + referência (07/12):** `firmware-novo\` e `studio\` (cada uma com `LEIA-ME.md` e `AGENTS.md`). Comuns, na raiz: `backup\`, `docs\`, `ferramentas\` (`cube-*.ps1`, `caminhos.js`, `testes\`) e `referencia\` (cópia mínima, só leitura, do firmware original: `fabrica\` com os `.up` A/B/C, `dsp\amp\`, `sistema\base\` e `gravacao-teste\` com o que os testes usam, e `docs\` com os 8 documentos de estado). **O firmware original (decompilação e reescrita) mora no repositório `REA_Cubebaby_Original`; este não depende dele.** **Não mover** `backup\` nem `ferramentas\`; ao mover outra, corrigir `caminhos.js`, os `cube-*.ps1`, `.claude\` e os documentos.
- **Decompilado v6** (`decompilado-v6-nomeado-20261128.c`, ~3 MB) e scripts do Ghidra ficam só no `REA_Cubebaby_Original` (consultar como em "Consultar o Original", abaixo). Aqui há só a lista de funções (`referencia\sistema\base\funcoes-v6.txt`).
- `backup\` = dados brutos do pedal, **só leitura** (nunca alterar, mover nem apagar; MANIFEST/SHA256 nas pastas; caminhos fixos nos scripts; backups de referência na L3 de `plano-firmware-novo.md`). Binários (`.bin`, `.up`) não se leem como texto.
- **Regras por pasta:** `AGENTS.md` em `firmware-novo\`, `studio\`, `ferramentas\` e `docs\` (este vale para todo .md); ler o da pasta antes de mexer nela. O `CLAUDE.md` de cada uma só importa o `AGENTS.md` ao lado, para o Claude Code. `.claude\settings.json` tem o hook que roda o `checar-docs.js` a cada Write/Edit. A pasta `.claude\` vai para o repositório privado (regra 7), para as outras ferramentas seguirem as mesmas regras.

## Consultar o Original (decompilação e reescrita do firmware de fábrica)
Repositório público `prestesgabriel/REA_Cubebaby_Original`, independente deste: nada daqui o lê. Consulta só leitura: `git clone --depth 1 https://github.com/prestesgabriel/REA_Cubebaby_Original "$TMPDIR/orig"` (ler e apagar a pasta) ou `gh api repos/prestesgabriel/REA_Cubebaby_Original/contents/<caminho>`. Decompilado: buscar com Grep, nunca ler inteiro. Descobertas novas sobre o original vão para `docs/descobertas/` de lá; `referencia/docs/` é cópia de 07/12/2026 (Original, commit `38ace78`).
