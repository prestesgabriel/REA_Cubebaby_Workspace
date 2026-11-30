# Cube Baby: engenharia reversa do firmware

Instruções e contexto deste projeto. Valem para qualquer tarefa sobre o pedal, arquivos .up, CubeSuite, SysEx, presets, IRs ou firmware. **Estado consolidado em 2026-11-29** (reorganizado nessa data pelas boas práticas da Anthropic: este arquivo é carregado em toda sessão, então fica curto, com regras, decisões e estado; os detalhes técnicos ficam em `docs/referencia/estado-atual/` e são lidos quando o assunto aparece; ver "Onde está cada assunto" no fim). Registro das descobertas: central `docs/FINDINGS.md` (regras, formato e índice) e um arquivo por assunto em `docs/referencia/descobertas/` (itens datados; conclusões superadas em `13-conclusoes-superadas.md`). Histórico, só para consulta e **não** como estado atual: `docs/historico/` (`HISTORICO.md` = este arquivo antes de 29/11; `HISTORICO-FINDINGS.md` = FINDINGS cronológico; `AGENTS-20261127.md` = instruções antigas de 27/11). Documento mestre na memória do Claude (`cube-baby-master.md`). No claude.ai, o documento mestre é `claude/m-upgrade-analysis.md`; ao fim da sessão, entregar um resumo para sincronizar.

A cada descoberta (data, afirmação, rótulo, fonte e como validar): (1) achar o arquivo do assunto no índice de `docs/FINDINGS.md` e acrescentar o item no fim dele, em `docs/referencia/descobertas/`, seguindo as regras da central (a central não recebe descobertas e fica com menos de 80 linhas; arquivo de assunto com mais de 300 linhas vira subassuntos; assunto novo = arquivo novo + linha no índice); (2) se mudar o estado atual, atualizar também o arquivo do assunto em `docs/referencia/estado-atual/`; (3) atualizar este arquivo só quando mudar regra, decisão, roteiro, lacuna ou pendência, e mantê-lo com **menos de 200 linhas** (detalhe técnico novo vai para `docs/referencia/estado-atual/`). Corrigir o item no lugar em vez de acrescentar uma seção nova que o contradiga; no registro, o item corrigido vai para `13-conclusoes-superadas.md`. Ler só o arquivo de descobertas do assunto, nunca todos. Ao mover texto entre arquivos, conferir por 2 métodos que nenhuma linha se perdeu.

## Objetivo e usuário
- Melhorar os amps do Cube Baby no estilo do UltraRig (Tank-G). Gabriel escolheu firmware próprio, não só pré-processar IRs.
- Pedal: versão normal (não AC nem Bass), micro-USB, só modos LIVE e PRESET (sem EDIT), placa "Cube Baby MB V12".
- Gabriel se diz leigo em eletrônica e programação. Não tem ferramentas de bancada: consegue ligar o pedal no PC e tirar fotos.
- Responder em português, de forma concisa e com exemplos. Ele prefere delegar a implementação inteira. Explicar passos manuais um a um.

## Regras de segurança (valem sempre)
1. **Nenhuma escrita no pedal**: nada de gravar firmware, preset, IR ou parâmetro, e nada de "force upgrade". Isso só muda com pedido explícito de Gabriel e com os pré-requisitos da seção "Antes de qualquer gravação".
2. Antes do primeiro envio de qualquer SysEx, conferir o opcode no código-fonte da ferramenta de origem, mostrar os bytes a Gabriel e esperar o OK. Não adivinhar nem varrer opcodes.
3. Não atualizar o firmware do pedal antes de ter um dump do atual. O antigo (sem EDIT) pode não ser recuperável.
4. Não executar binários da fabricante nem baixar arquivos sem perguntar. A análise é estática, em cópias.
5. Não inventar protocolo, checksum, endereço ou chip. Marcar cada afirmação como [VERIFICADO], [RELATO] (fonte lida ou citada, não testada por nós) ou [SUPOSIÇÃO].
6. Não redistribuir binários da Cuvave. Publicar só código e patches próprios. O UltraRig é PolyForm Noncommercial e sem código-fonte publicado: serve de referência de método.
7. **Nenhum repositório no GitHub (nem outro local de publicação) por conta própria.** Gabriel decidiu (2026-11-28) publicar o firmware novo e o editor ele mesmo, só depois de tudo testado e seguro. Não criar repositório, nem público nem privado, sem pedido explícito dele. **Atualização 2026-11-29:** Gabriel pediu para salvar o progresso no repositório privado dele, `https://github.com/prestesgabriel/REA_Cubebaby_Firmware`. Cópia local do repositório: `C:\Users\prest\repos\REA_Cubebaby_Firmware`. Enviar só quando ele pedir; nunca enviar `.up`, `.bin`, dumps, `backup\`, binários da fabricante nem saídas de decompilação/desmontagem (ver `.gitignore` de lá); não mudar a visibilidade.

### Validação dupla (regra de Gabriel)
Cada dado ou conclusão usado para avançar precisa de **pelo menos duas validações com resultado idêntico** (mesmo SHA256 / 0 bytes diferentes / mesma conclusão por dois métodos). Se discordarem: parar, achar a causa, revalidar até concordarem. Nada avança com dado divergente.
Toda escrita: (a) ler/dump antes, (b) escrever, (c) reler 2x e comparar, (d) só então seguir.

### Limites e travas de escrita
1. **A memória 4 (RAM) não tem limite no firmware** (leitura e escrita): um deslocamento errado pode travar o pedal até religar. Escrever só pelas funções com trava do `protocolo.js` (ou da ferramenta citada). **Já enviadas ao pedal real:** bloco do amp (estado+0x10+k, k em [2, 0x62C)); 13 campos do LIVE (0x80CB74); campos de **reverb** da lista fechada `P.FX`; presets (mem 5); medidor de CPU (`cube-medidor.ps1`). **Programadas mas ainda NÃO testadas no pedal real:** IR na RAM (faixa [0x768, 0xF6C); 0xF6C já é o volume, fora da faixa) e os campos de mod e delay da `P.FX`. **Tipo de escrita novo exige OK explícito, com os bytes mostrados antes.** Mem 5 (presets) também não tem limite.
2. **Mem 0 por SysEx só tem piso (>= 0x60000), não tem teto:** nunca gravar/apagar acima de 0x7FFFF; nunca nos setores 0x72000 (presets, só pelo caminho de salvar preset) e 0x73000-0x7FFFF (sistema) sem análise.
3. **Apagar (0x21) apaga um setor inteiro de 4 KB:** antes, ter o setor salvo e lido 2x.
4. **O firmware grava sozinho** (0x7D000 ao ligar; 0x72000 ao salvar preset): essas áreas mudam entre dumps.
5. **Leituras mem 4 fora do que já foi lido** (flash do app, RAM, ROM 0x0-0x6FFFF) podem travar; **não ler periféricos** (0x40000000+).
6. **Opcodes:** usar só os que estão no `sysex_tratador` com o efeito lido nas instruções. **0x24 é proibido** (o firmware normal não o trata; no CubeSuite é soma de 16 bits, provavelmente de outro modo: SUPOSIÇÃO). Não varrer opcodes. **Lição do 0x24:** um opcode lido no código de outro modo ou de outra ferramenta não prova o efeito no modo normal; se as fontes divergem, parar e pedir OK explicando o risco de escrita. O tipo 0x12 está no tratador (resposta constante), mas nunca foi enviado por nós.
6b. **Confirmação digitada nos editores é de Gabriel;** o Claude só pode digitá-la numa restauração combinada antes (volta ao estado de referência).
7. **Modo C (ROM):** só pelo `ferramentas\cube-rom.ps1` e suas travas (seção "Recuperação"). **Nunca formatar** a unidade "SMTLINK DEVICE". Nunca apagar a flash inteira.
8. Nunca gravar os firmwares B ou C neste pedal. Sem overclock (decisão de Gabriel).

## PLANO ATUAL — roteiro oficial, em ordem
| # | Fase | Situação em 2026-11-29 |
|---|---|---|
| 1 | Engenharia reversa e cópia do original | **FEITO**: base, mapa de memória completo (flash, 3 blocos de RAM, seção cifrada, ROM), dump do firmware 3x, ROM 2x, RAMs 2x, flash crua inteira (512 KB) pelo modo C; pedal = `cubebaby_A_20220706.up` |
| 2 | Decompilação completa | **FEITO (v6)**: 2819 funções, 0 falhas, 34 nomes validados; pendências só no boot (3 funções) e 4 pontos menores da ROM |
| 3 | Ferramentas de ajuste | **FEITO para dados**: `UpTool.java`, `cube-write-sector.ps1`, `cube-restore-bank.ps1`, `cube-rom.ps1`. `cube-restore-bank.ps1` só foi testado no modo mostrar (nunca enviado). Falta (para firmware novo): compilador ARM (Gabriel adiou; instalar exige OK) e fluxo de patch de código |
| 4 | Primeiro ciclo de gravação mínimo | **FEITO** (2026-11-28, ver "Fase 4") |
| 5 | Editor web (estilo UltraRig, sem copiar código nem visual) | **FEITO o principal** (Cube Baby Studio). Falta: testes no pedal real (ver "Pendências"); simulador de áudio sem mod/delay/reverb |
| 6 | Melhorias por dados (sem firmware novo) | **Ferramentas prontas no Studio**; falta ajustar de ouvido (amps, IRs, parâmetros) |
| 7 | Firmware modificado com efeitos novos | A FAZER, por último (ver "Firmware novo") |

**Ordem decidida por Gabriel:** antes do firmware novo, ajustar tudo o que der no firmware atual (estável) e **garantir a recuperação do firmware de fábrica** (foco atual).

A tabela "O que dá para ajustar no firmware atual" (congelada pela decisão de 2026-11-29 abaixo) está em `docs/referencia/estado-atual/plano-firmware-novo.md`.

## PRÓXIMOS PASSOS (planejado em 2026-11-29)
**DECISÃO DE GABRIEL (2026-11-29): foco 100% no firmware novo.** Não mexer mais no firmware original (nada de ajustar amps, IRs, efeitos ou testar o Studio no firmware atual). O **Cube Baby Studio é a ferramenta** do projeto, inclusive para gravar o firmware. Prioridade: **fechar as lacunas de segurança e estabilidade** (tabela abaixo) antes de gravar qualquer código novo.
Ordem: Etapa 2 → (3 já feita) → 4 → 5 → 6. Toda gravação: OK de Gabriel, backup lido 2x antes, releitura 2x depois. Nenhuma etapa de código começa antes de a Etapa 2 estar concluída.

**Lacunas L1-L12, testes automatizados e Etapas 2-6: detalhes em `docs/referencia/estado-atual/plano-firmware-novo.md` (ler antes de qualquer trabalho no firmware novo).** Resumo em 2026-11-29: L1 (nada grava em 0x50000-0x5FFFF), L2 (cabeçalho HLKJ estragado = laço na ROM, sai pelo modo C), L3 (backup ouro `backup\rom-modo-c-studio-20261129-183939`) e L12 (testes automatizados) resolvidas; L4 (recuperação no hardware) com ferramenta pronta, **não usada no pedal**; L5 watchdog, L7 2º núcleo e L10 pilha/contexto ABERTOS; L6 CPUID A FAZER; L8 nó do amp 59% (~40% livre); L9 só ~1,5 KB de RAM comprovados; L11 baixa prioridade. Etapa 3 (compilador ARM, gancho, `patch.js`, `gravar-patch`, painel "Firmware do pedal" no Studio) feita e testada **offline**; Etapa 2 (recuperação no pedal) e Etapa 4 (primeiro patch) pendentes. Testes: `C:\Users\prest\tools\node\node.exe ferramentas\testes\rodar-todos.js` (`--rapido` pula a mutação; nenhum hardware é acessado).

**Decisões de Gabriel (2026-11-29):** (1) **sim** à prova de recuperação com firmware quebrado de propósito (Etapa 2.4 entra no critério de "recuperação confirmada"; cada gravação dela ainda com OK na hora); (2) **sim** ao compilador ARM na Etapa 3 (antes de baixar, mostrar nome, fonte e tamanho do arquivo); (3) **ordem da Etapa 5 aprovada** como está.
(4) **Reverb (plate) e os outros efeitos (modulação, delay) ficam para a customização do firmware novo** (Etapa 5); no firmware atual não se ajustam nem se testam mais efeitos (decisão de Gabriel, 2026-11-29).
(5) **Bluetooth (2026-11-29):** investigar o Bluetooth no decompilado para configurar pelo Studio e verificar conexão sem fio para o WebApp (investigação offline concluída; resta testar conexão SPP no pedal no momento oportuno).

## Pendências e perguntas em aberto
**Testes que faltam (pedal real, com Gabriel):** "Salvar amp" e "Salvar IR" no Studio (o clique foi bloqueado pela ferramenta de permissões do Claude); curva e ganho por posição; painel de IR (restaurar o IR original depois); (Intensidade da modulação e ajustes finos de mod e delay: adiados para o firmware novo). Áudio DI para ouvir IR: baixar arquivo exige OK (nome, fonte, tamanho).
**Recuperação:** ensaio de regravação de toda a área de código 0x1000-0x5FFFF com o .up A, setor a setor; por último o setor 0. Cada etapa com OK. **Próxima sessão começa no ensaio:** roteiro em `docs/referencia/estado-atual/plano-firmware-novo.md`, Etapa 2 (testes 249 OK em 29/11).
**Perguntas de Gabriel sem resposta final:** procurar offline um gatilho por software para entrar no modo C; verificar se o hardware/ROM do WS102 tem suporte real a BLE (não inicializado no `.up`) e testar futuramente se o `SL_SPP` do BT Clássico pareia como porta serial COM para uso no Studio.
**Em aberto:** se as saídas são estéreo; se o CubeSuite preserva os bytes 13-15 dos presets; se existe mesmo o 2º núcleo; ordem entre os nós de áudio 0x17 e 0x13; ordem completa dos amps no seletor (só a 4ª posição = amp 3 foi provada); se aceita downgrade; atualização OTA e uso de `sl_update_root.bin`/`sl_update.upd2`; campo 0x81E6; significado dos bytes `01 13..19` da identidade; função do CI de 8 pinos; variante exata do Cortex-M; nível de entrada do conversor.

### Checklist antes de gravar firmware MODIFICADO (todos obrigatórios)
- [x] Variante do pedal conhecida (A, por dump do código)
- [ ] Formato e checksums: CRC do .up, do cabeçalho HLKJ, da boot e da seção 0x806000 entendidos; falta o campo 0x81E6 e o que um atualizador confere
- [x] Backup completo com duas leituras idênticas (flash 512 KB pelo modo C; refazer antes de gravar)
- [ ] Recuperação confirmada e testada, incluindo volta ao original (parcial: ver Situação acima)
- [ ] OK explícito de Gabriel, ciente do risco de brick

Se não der para cumprir um item, parar e dizer qual. Backup de presets e IR não é backup do firmware.

## Onde está cada assunto
Ler o arquivo do assunto **antes** de mexer nele. Texto movido do CLAUDE.md sem alteração; para achar um termo, buscar em `docs/referencia/`.
| Arquivo | Seções |
|---|---|
| `docs/referencia/estado-atual/plano-firmware-novo.md` | Firmware novo (fase 7) |
| `docs/referencia/estado-atual/memoria-up-boot-e-variantes.md` | Mapa de memória (cubebaby_A_20220706.up) [VERIFICADO]; Arquivo `.up` [VERIFICADO]; Cadeia de boot e verificações; Firmwares A, B e C |
| `docs/referencia/estado-atual/decompilacao-e-funcoes.md` | Decompilação: usar a v6; Funções e módulos úteis; Anexo: outros códigos descobertos; Funções e filtros; Gravação de flash e configuração pelo app; Scripts de análise (`ferramentas\analise\`) |
| `docs/referencia/estado-atual/software-da-fabricante.md` | Software da fabricante; CubeSuite (laço de atualização ainda não lido); Guias de terceiros [RELATO] |
| `docs/referencia/estado-atual/pedal-usb-sysex-presets.md` | Hardware (fotos do pedal de Gabriel); Pedal de Gabriel no PC; Como ler código, RAM e ROM [VERIFICADO]; SysEx do modo normal; Presets: layout, flash e RAM; Preset → DSP (`FUN_00831e9c`); Estado do pedal na RAM (modo LIVE/PRESET e knobs físicos); Bytes de referência lidos do pedal (mem 4); Quadros 0x24 (SÓ REGISTRO: opcode proibido, não enviar) |
| `docs/referencia/estado-atual/dsp-amps-ir-efeitos.md` | Estado do DSP (RAM 0x834660 = base da "memória 4"; 0xF6C bytes); Os 9 amps [VERIFICADO]; Pré-ganho, simulador e valores de fábrica; Nomes dos amps; Bloco de IR; Cadeia de áudio; Parâmetros internos de mod/delay/reverb (RAM; temporários) |
| `docs/referencia/estado-atual/studio-e-ferramentas.md` | Cube Baby Studio e ferramentas; Editor web; UpTool.java (offline); cube-write-sector.ps1 (setor de amp/IR por SysEx); Fase 4: primeiro ciclo de gravação (2026-11-28) |
| `docs/referencia/estado-atual/recuperacao-modo-c.md` | Recuperação do firmware de fábrica (modo C = modo de gravação da ROM); CubeSuite e backup antes de uma regravação completa |
| `docs/referencia/estado-atual/cpu-e-ram.md` | CPU e RAM |
| `docs/referencia/estado-atual/bluetooth.md` | Bluetooth (análise offline de 2026-11-29) [VERIFICADO] |
| `docs/referencia/estado-atual/precedentes-e-fatos-menores.md` | Precedentes e pontos descartados; Evidências e fatos menores |
| `docs/FINDINGS.md` | central do registro de descobertas: rótulos, formato, como registrar e índice dos arquivos de `docs/referencia/descobertas/` |
| `docs/referencia/descobertas/` | registro das descobertas, um arquivo por assunto (`01-...` a `15-...`; números = "seção N" citada nos itens); conclusões superadas em `13-conclusoes-superadas.md` |
| `docs/historico/` | versões antigas (não usar como estado atual) |

## Pastas e arquivos grandes
- `ferramentas\` = scripts do pedal (`cube-*.ps1`, `UpTool.java`); `editor\` = Cube Baby Studio + ponte `servidor.js`; `firmware-novo\` = compilador/`patch.js`/saídas; `testes\` = testes automatizados; `analise\` = scripts Java/Ghidra e o decompilado. Caminhos fixos nos scripts e testes: **não mover** `backup\`, `ferramentas\` nem `firmwares-zip-20261128\`.
- `ferramentas\analise\decompilado-v6-nomeado-20261128.c` (~3 MB) é o único decompilado válido: buscar com Grep, não ler inteiro. Os v1-v5 (endereços errados) estão em `ferramentas\analise\obsoletos\`.
- `backup\` = dados brutos do pedal, **só leitura** (nunca alterar, mover nem apagar; MANIFEST/SHA256 nas pastas). Binários (`.bin`, `.up`) não se leem como texto.
- `.claude\rules\` = lembretes por pasta, carregados só quando arquivos daquela pasta são abertos.
