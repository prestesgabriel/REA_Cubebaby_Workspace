# Cube Baby: engenharia reversa do firmware

Manual central do projeto para qualquer agente de IA (Claude, Codex etc.). O `CLAUDE.md` só importa este arquivo. Até 2026-12-02 este texto ficava no `CLAUDE.md`; por isso, nos registros antigos e no histórico, "CLAUDE.md" quer dizer este manual. Estas regras valem para qualquer tarefa sobre o pedal, arquivos `.up`, CubeSuite, SysEx, presets, IRs ou firmware.

Este manual guarda regras, decisões e o estado resumido. Detalhes técnicos ficam nos `docs/` de cada área e em `docs/descobertas/`; o histórico (só consulta) fica em `docs/historico/`. Reorganizado em 2026-11-29; estado em 2026-12-10.

## Como usar este manual

* **Ordem de leitura:** este manual → o `AGENTS.md` da pasta em que vai mexer → o documento do assunto (tabela "Onde está cada assunto"). Não abrir outros arquivos sem motivo.
* **Precedência:** em segurança, vale sempre a regra mais restritiva entre este manual e o `AGENTS.md` da pasta. No resto, o da pasta detalha este.
* **Numeração:** regras de segurança são S1–S8; travas de memória são T1–T10.
* **Datas:** sempre `AAAA-MM-DD`.
* **Faixas de endereço:** `[início, fim)` = fim excluído. Endereços em hexadecimal. Números sem separador de milhar (`2600 µs`).
* **Caminhos:** relativos à raiz do repositório. No PC de Gabriel, o terminal é o PowerShell.
* **Rótulos (obrigatórios em toda afirmação técnica):**
  
  * \[VERIFICADO\]: passou na validação dupla (seção "Validação dupla");
  * \[RELATO\]: fonte lida ou citada, não testada por nós;
  * \[SUPOSIÇÃO\]: hipótese ainda não testada.
* **⟨CONFIRMAR⟩:** trecho ainda não confirmado por Gabriel. Não usar como base para gravar.

## Glossário


| Termo              | Significado                                                                                                                            |
| ------------------ | -------------------------------------------------------------------------------------------------------------------------------------- |
| mem 0              | Flash acessada por SysEx (gravar e apagar). Ver T3.                                                                                    |
| mem 4              | Acesso por SysEx sem conferência de endereço; usado para a RAM e para leituras de flash e ROM. Ver T1 e T6.                            |
| mem 5              | Presets. Ver T2.                                                                                                                       |
| modo C             | Modo de gravação pela ROM, usado para recuperação, só pelo `ferramentas\cube-rom.ps1`. Não confundir com o firmware C.                 |
| firmware A / B / C | Variantes de fábrica (`.up`). O pedal é A; B e C nunca são gravados (T10).                                                             |
| Plus 2.0           | Firmware novo `cubebaby_plus_200`.                                                                                                     |
| `diag200_*`        | Builds de diagnóstico do Plus 2.0 (`diag200_fusivel`, `diag200_espera`), geradas por `diag200-construir.js`.                           |
| fusível            | Proteção das builds de diagnóstico: com ele ativo, o pedal toca o som de fábrica. Fica fora do firmware final (decisão de 2026-12-10). |
| Teste B            | A build `diag200_espera`.                                                                                                              |
| N0 / N1            | Os 2 núcleos (L7). `no17` roda no N0 e `no13` no N1.                                                                                   |
| CB2                | Controle e presets do Plus 2.0 (`CB2_CTRL` na RAM; presets no setor `0x5F000`).                                                        |
| trampolim          | Rotina na RAM (`0x80BC80`) que usa a ROM para gravar a flash `0x5F000` localmente (`cmdOp=1`).                                         |
| RAM2               | Área da RAM com o código de fábrica do nó 13 ⟨CONFIRMAR: faixa de endereços⟩.                                                          |
| XIP                | Execução de código direto da flash.                                                                                                    |
| WFE                | Instrução ARM "wait for event".                                                                                                        |
| L1–L12             | Lacunas do firmware novo, em `firmware-novo/docs/plano-firmware-novo.md`.                                                              |
| `estado`           | Base dos campos do DSP ⟨CONFIRMAR: é `0x834660`?⟩.                                                                                     |
| P.FX               | Campos de efeitos (reverb, mod, delay) ⟨CONFIRMAR: endereço base⟩.                                                                     |
| MV01               | Estrutura em `0x80BF40` ⟨CONFIRMAR: o que é⟩.                                                                                          |
| `sysex_tratador`   | Função do firmware que trata SysEx; define os opcodes permitidos ⟨CONFIRMAR: onde consultar a lista⟩.                                  |
| `SL_SPP`, WS102    | Termos de Bluetooth; ver `referencia/docs/bluetooth.md`.                                                                               |


## Usuário e objetivo

* **Objetivo:** melhorar timbres, efeitos e roteamento do Cube Baby com firmware próprio, no estilo do UltraRig.
* **Firmware novo:** Cube Baby Plus 2.0 (2026-12-07), reconstruído 100% sobre os blocos DSP originais do `.up` A. Tem cadeia livre de 5 blocos; Mod/Delay/Reverb mono ou estéreo, com chave global "Saída Mono"; 5 reverbs, 7 modulações e 3 delays (ms/BPM/Tap); Amp com EQ de 3 bandas, Tone e Master; presets na flash `0x5F000`. Especificação: `firmware-novo/docs/cubebaby-plus-200.md`.
* **Pedal:** versão normal (não AC nem Bass), micro-USB, só modos LIVE e PRESET (sem EDIT), placa "Cube Baby MB V12".
* **Gabriel** se diz leigo em eletrônica e programação. Não tem ferramentas de bancada: consegue ligar o pedal no PC e tirar fotos.
* Responder em português, de forma concisa e com exemplos. Explicar passos manuais um a um.
* Gabriel prefere delegar a implementação inteira. **Isso não autoriza gravação no pedal, commit nem push**: cada um exige pedido ou OK explícito dele (seção "OK explícito").

## Regras de segurança (valem sempre)

* **S1. Nenhuma escrita no pedal** sem OK explícito e sem cumprir a seção "Antes de qualquer gravação". Vale para firmware, preset, IR, parâmetro, RAM e "force upgrade".
* **S2. SysEx de tipo novo:** um tipo é novo se o opcode, a memória ou a faixa de endereço ainda não foram usados no pedal real (os já usados estão em T1). Vale também para leituras. Antes do primeiro envio: conferir o opcode no `sysex_tratador` (T7) ⟨CONFIRMAR: ou no código-fonte da ferramenta de onde ele veio?⟩, mostrar os bytes a Gabriel e esperar o OK. Não adivinhar nem varrer opcodes.
* **S3. Backup antes de gravar:** antes de cada gravação, fazer dump 2x do que está no pedal. O backup de fábrica (L3: `backup\rom-modo-c-studio-20261129-183939`) nunca é substituído nem alterado. Backup de presets e IR não é backup do firmware.
* **S4. Binários e downloads:** não executar binários da fabricante; a análise é só estática, em cópias. Não baixar arquivos sem perguntar. Exceção: `git clone`, `git pull` e `gh api` dos dois repositórios de Gabriel (S7).
* **S5. Não inventar** protocolo, checksum, endereço ou chip. Toda afirmação técnica leva rótulo (seção "Como usar este manual").
* **S6. UltraRig:** licença PolyForm Noncommercial, sem código-fonte publicado. Serve só como referência de método; não usar código, binário nem recurso dele ⟨CONFIRMAR⟩.
* **S7. GitHub:**
  
  * Esta pasta é o repositório `prestesgabriel/REA_Cubebaby_Workspace` (firmware novo, Studio, ferramentas, backups, dumps, `.up`/`.bin` da fabricante em `referencia\` e `.claude\`).
  * A decompilação e a reescrita do firmware original ficam em `prestesgabriel/REA_Cubebaby_Original`, público desde 2026-12-07 por decisão de Gabriel, com tudo o que veio da pasta, inclusive material da fabricante.
  * Visibilidade é decisão só de Gabriel. Em 2026-12-09 o Workspace estava público \[VERIFICADO pela API\]; não supor que continua assim.
  * Nunca mudar a visibilidade, adicionar colaboradores nem ligar o repositório a serviços sem pedido dele. Não criar outros repositórios.
  * Commit e push só quando ele pedir. Antes do push, conferir que nada tem senha, chave ou token, nem dado que identifique o aparelho (ex.: bytes de identidade `01 13..19`) ⟨CONFIRMAR⟩.
  * `C:\Users\prest\repos\REA_Cubebaby_Firmware` é cópia obsoleta: não usar.
* **S8. Onde o pedal pode ser usado:** leitura ou escrita no pedal só no PC de Gabriel, pelas ferramentas com trava e com o OK dele na hora.
  
  * O agente está no PC de Gabriel se existir `C:\Users\prest\tools\node\node.exe` ⟨CONFIRMAR⟩. Fora dele (online ou em outra ferramenta): só análise, código e documentação.
  * No PC, ao começar: `git status` e `git pull --ff-only`. Se houver mudança local não salva ou o pull falhar, parar e perguntar. Nunca sobrescrever trabalho feito online sem olhar.

## OK explícito

OK explícito = mensagem de Gabriel nesta sessão, depois de o agente mostrar:

1. a operação (ler, gravar ou apagar) e a ferramenta;
2. o alvo (memória, endereço ou arquivo);
3. os bytes ou o hash do que vai ser gravado;
4. como desfazer.

O OK vale para uma operação só: não passa para outra, nem para variações, nem para outra sessão.

A confirmação digitada nos editores é de Gabriel. O agente só pode digitá-la numa restauração que Gabriel autorizou nesta sessão, antes de começar ⟨CONFIRMAR⟩.

## Antes de qualquer gravação

Vale para firmware, preset, IR e RAM. Se não der para cumprir um passo, parar e dizer qual.

1. Ter o OK explícito para esta gravação.
2. Pedal no PC de Gabriel (S8). Escrever só pelas funções com trava do `protocolo.js` ou do `ferramentas\cube-rom.ps1` (modo C).
3. Ler a área-alvo 2x, com SHA256 iguais, e salvar numa pasta nova em `backup\`. Para apagar (`0x21`), ler o setor inteiro de 4 KB (T4).
4. Escrever.
5. Reler 2x: as duas leituras devem ser iguais entre si e iguais aos bytes esperados. Nas áreas que mudam sozinhas (T5), comparar fora delas e registrar o que foi excluído.
6. Se divergir: parar, achar a causa e revalidar (seção "Validação dupla").

### Checklist extra para firmware modificado

- [x] Variante do pedal conhecida: A, por dump do código.
- [x] Formato e checksums: CRCs entendidos; campo `0x81E6` resolvido (2026-12-01).
- [x] Backup de fábrica: flash de 512 KB pelo modo C, com duas leituras idênticas (L3).
- [x] Recuperação testada: no simulador e na área de código do hardware (2026-11-30); setor 0 e cabeçalho dispensados (2026-12-01).
- [ ] Backup do estado atual, lido 2x, nesta sessão (refazer a cada gravação).
- [ ] OK explícito de Gabriel para esta gravação, ciente do risco de brick.

Os dois últimos itens voltam a ficar em aberto depois de cada gravação.

## Validação dupla (regra de Gabriel)

Cada dado ou conclusão usado para avançar precisa de pelo menos duas validações com resultado idêntico ⟨CONFIRMAR a divisão abaixo⟩:

* dado binário: duas leituras com o mesmo SHA256 (0 bytes diferentes);
* conclusão: dois métodos diferentes chegando ao mesmo resultado.

Se discordarem: parar, achar a causa e revalidar até concordarem. Nada avança com dado divergente. Só \[VERIFICADO\] serve de base para gravar; \[RELATO\] e \[SUPOSIÇÃO\] só orientam a análise ⟨CONFIRMAR⟩.

## Travas de memória (T1–T10)

* **T1. mem 4 (RAM): o firmware não confere endereços**, nem na leitura nem na escrita. Um deslocamento errado pode travar o pedal até religar. Escrever só pelas funções com trava do `protocolo.js`.
  
  * Já enviadas ao pedal real: bloco do amp (`estado+0x10+k`, com `k` em `[0x2, 0x62C)`); 13 campos do LIVE (`0x80CB74`); campos de reverb de P.FX; presets (mem 5); medidor de CPU; Twin pela RAM (2026-11-30, linha encerrada).
  * Programadas offline e ainda não testadas no hardware (cada uma é tipo novo e exige OK com os bytes mostrados):
    
    * `CB2_CTRL` `[0x80BE00, 0x80BF30)`: cabeçalho, flags globais `0x80BE08`, `cmdOp` `0x80BE0A`, LIVE de 64 B em `0x80BE20`, `BANCO[3]` `[0x80BE60, 0x80BF20)`;
    * `MV01` (`0x80BF40`);
    * trampolim `[0x80BC80, 0x80BCEC)` (108 B) e buffer `[0x80BD00, 0x80BE00)` (256 B);
    * IR na RAM `[0x768, 0xF6C)` ⟨CONFIRMAR: relativo a qual base?⟩;
    * mod/delay em P.FX.
  * **Proibido: `0x805DA8` a `0x806000`** (reseta o pedal, 2026-11-30). Tratar `0x806000` como incluído até confirmar ⟨CONFIRMAR⟩.
* **T2. mem 5 (presets):** o firmware também não confere endereços. Mesmos cuidados de T1.
* **T3. mem 0 (flash por SysEx):** o firmware só confere o piso (`>= 0x60000`), não o teto.
  
  * `[0x60000, 0x72000)`: permitida, seguindo "Antes de qualquer gravação".
  * `[0x72000, 0x73000)` (presets): só pelo caminho de salvar preset.
  * `[0x73000, 0x80000)` (sistema): só com análise registrada em `docs/descobertas/` e OK.
  * `>= 0x80000`: nunca.
  * `0x5F000` (abaixo do piso): não se grava por mem 0. O Plus 2.0 grava ali os presets CB2 localmente, pelo trampolim, quando recebe `cmdOp=1` ⟨CONFIRMAR: o Studio só dispara o `cmdOp=1`?⟩.
* **T4. Apagar (`0x21`)** apaga um setor inteiro de 4 KB: antes, ter o setor salvo e lido 2x.
* **T5. O firmware grava sozinho:** `0x7D000` ao ligar; `0x72000` ao salvar preset; `0x5F000` ao salvar preset CB2 (Plus 2.0). Essas áreas, e a RAM em uso, mudam entre dumps.
* **T6. Leituras pela mem 4 podem travar o pedal.** Só ler faixas já lidas antes sem problema ⟨CONFIRMAR: onde está a lista dessas faixas⟩. Faixa nova (na flash do app, na RAM ou na ROM `[0x0, 0x70000)`) é tipo novo e exige OK. Nunca ler periféricos (`>= 0x40000000`).
* **T7. Opcodes:** só os do `sysex_tratador`. `0x24` é proibido (o firmware normal não o trata). Não varrer opcodes. `0x12` está no tratador, mas nunca foi enviado por nós: é tipo novo (S2).
* **T8. Modo C:** só pelo `ferramentas\cube-rom.ps1` e suas travas. Nunca formatar a unidade "SMTLINK DEVICE". Nunca apagar a flash inteira.
* **T9. Mudar uma trava** (`protocolo.js`, `gravar-patch` do `cube-rom.ps1` ou outra) exige OK próprio, antes de qualquer gravação que use a trava nova ⟨CONFIRMAR⟩.
* **T10. Nunca gravar os firmwares B ou C neste pedal.** Sem overclock (decisão de Gabriel).

## Estado atual (2026-12-10)


| \#  | Fase                                     | Situação                                                                                                                                                                                                                                                                       |
| --- | ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| 1   | Engenharia reversa e cópia do original   | **FEITO**: mapa completo, dumps 2x/3x, flash crua de 512 KB pelo modo C; pedal = `cubebaby_A_20220706.up`                                                                                                                                                                      |
| 2   | Decompilação completa                    | **FEITO (v6)**: 2819 funções, 0 falhas (`REA_Cubebaby_Original`)                                                                                                                                                                                                               |
| 3   | Ferramentas                              | **FEITO**: `UpTool.java` ⟨CONFIRMAR: está no Original ou aqui? `studio-e-ferramentas.md` também o cita⟩, `patch.js`, `cube-rom.ps1` (`gravar-patch`, `restaurar-fabrica`, simulador)                                                                                           |
| 4   | Primeiro ciclo de gravação mínimo        | **FEITO** (2026-11-28; `studio-e-ferramentas.md`)                                                                                                                                                                                                                              |
| 5   | Editor web (Cube Baby Studio 2.0)        | **FEITO offline**: cadeia livre, painéis Amp/Mod/Delay/Reverb/IR, estéreo/mono, audição em 48 kHz (`simulador-v2.js`), JSON e flash `0x5F000`                                                                                                                                  |
| 6   | Melhorias por dados no firmware original | **CANCELADA** (2026-11-29: foco 100% no firmware novo)                                                                                                                                                                                                                         |
| 7   | Firmware Cube Baby Plus 2.0              | **EM DIAGNÓSTICO**: no pedal, o Plus 2.0 ficou sem som por sobrecarga de CPU; DLY e REV ainda estão lentos. Hoje o pedal roda a `diag200_fusivel` `EEE270BA` ⟨CONFIRMAR: CRC32 ou início do SHA256?⟩, com o fusível ativo (som de fábrica). Detalhes: `17-plus-200-cpu-xip.md` |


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

## Registro de descobertas e documentação

1. Cada descoberta leva: data, afirmação, rótulo, fonte e forma de validação.
2. Acrescentá-la ao fim do arquivo do assunto em `docs/descobertas/` (índice em `docs/FINDINGS.md`). Se nenhum arquivo servir, perguntar a Gabriel antes de criar um novo.
3. Se ela mudar o estado atual, atualizar o documento da área (`firmware-novo/docs/` ou `studio/docs/`). `referencia/docs/` é cópia só leitura do Original: não editar.
4. Descoberta sobre o firmware original: o lugar dela é o `docs/descobertas/` do Original. Como aqui o Original é só leitura, registrar em `docs/descobertas/` deste repositório e avisar Gabriel para levá-la ao Original ⟨CONFIRMAR⟩.
5. Se uma decisão mudar: atualizá-la onde ela está e registrar a superada em `docs/descobertas/13-conclusoes-superadas.md`.
6. Este manual só muda quando houver mudança em regra, decisão, roteiro ou pendência. Mantê-lo curto: detalhe técnico vai para o documento da área.

## Regras para editar documentos `.md`

* O `docs\AGENTS.md` vale para todo `.md` do repositório ⟨CONFIRMAR⟩.
* Os limites dos `.md` são definidos só em `ferramentas/testes/checar-docs.js`. Não repetir esses números em outro lugar.
* Depois de editar qualquer `.md`, rodar a checagem:
  
  * no PC de Gabriel: `C:\Users\prest\tools\node\node.exe ferramentas\testes\checar-docs.js`;
  * em outro ambiente: `node ferramentas/testes/checar-docs.js`;
  * no Claude Code, o hook do `.claude\settings.json` já roda a checagem a cada Write/Edit: basta conferir a saída.
* Se a checagem falhar: corrigir o documento (encurtar ou mover detalhes para o documento da área). Não alterar o `checar-docs.js` para fazer a checagem passar, salvo pedido de Gabriel.

## Onde está cada assunto

Para achar um termo, buscar nos `docs/` das áreas e em `docs/descobertas/`.


| Arquivo                                          | Assunto                                                                                                                |
| ------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------- |
| `firmware-novo/docs/cubebaby-plus-200.md`        | Especificação do Cube Baby Plus 2.0 (`0xC50000`, `0x80BE00`, `0x5F000`, cadeia livre, DAC estéreo, DSP, efeitos e Amp) |
| `firmware-novo/docs/plano-firmware-novo.md`      | Lacunas L1–L12, recuperação, Etapas 3 e 4 e histórico da Etapa 5                                                       |
| `firmware-novo/docs/recuperacao-modo-c.md`       | Recuperação do firmware de fábrica pelo modo C; CubeSuite                                                              |
| `docs/descobertas/17-plus-200-cpu-xip.md`        | Diagnóstico de CPU do Plus 2.0, XIP, mapa da RAM2, Teste B e variações                                                 |
| `referencia/docs/memoria-up-boot-e-variantes.md` | Mapa de memória do `.up` A, formato do `.up`, cadeia de boot, firmwares A/B/C                                          |
| `referencia/docs/decompilacao-e-funcoes.md`      | Decompilação v6 (no `REA_Cubebaby_Original`), funções e módulos úteis                                                  |
| `referencia/docs/software-da-fabricante.md`      | Software da fabricante, CubeSuite, guias de terceiros \[RELATO\]                                                       |
| `referencia/docs/pedal-usb-sysex-presets.md`     | Hardware; leitura de código, RAM e ROM; SysEx normal; presets; LIVE/PRESET; `0x24` proibido                            |
| `referencia/docs/dsp-amps-ir-efeitos.md`         | Estado do DSP (`0x834660`), os 9 amps originais, IR, mod/delay/reverb                                                  |
| `referencia/docs/cpu-e-ram.md`                   | CPU e RAM                                                                                                              |
| `referencia/docs/bluetooth.md`                   | Bluetooth (análise offline de 2026-11-29) \[VERIFICADO\]                                                               |
| `referencia/docs/precedentes-e-fatos-menores.md` | Precedentes, pontos descartados e fatos menores                                                                        |
| `studio/docs/studio-e-ferramentas.md`            | Cube Baby Studio 2.0, `simulador-v2.js`, `UpTool.java`, Fase 4                                                         |
| `docs/FINDINGS.md`                               | Central do registro de descobertas: rótulos, formato e índice de `docs/descobertas/`                                   |
| `docs/descobertas/`                              | Registro datado por assunto (`01-...` a `17-...`)                                                                      |
| `docs/descobertas/13-conclusoes-superadas.md`    | Decisões e conclusões superadas                                                                                        |
| `docs/historico/`                                | Versões antigas (não usar como estado atual)                                                                           |


## Pastas e arquivos

* **Áreas:** `firmware-novo\` e `studio\`, cada uma com `LEIA-ME.md` e `AGENTS.md`. Na raiz: `backup\`, `docs\`, `ferramentas\` (`cube-*.ps1`, `caminhos.js`, `testes\`) e `referencia\`.
* **`referencia\`:** cópia mínima, só leitura, do firmware original: `fabrica\` (`.up` A/B/C), `dsp\amp\`, `sistema\base\`, `gravacao-teste\` (o que os testes usam) e `docs\` (os 8 documentos de estado; cópia de 2026-12-07, Original no commit `38ace78`). Este repositório não depende do Original.
* **`backup\`:** dados brutos do pedal. Só acrescentar: cada dump novo vai numa pasta nova, com MANIFEST/SHA256. Nunca alterar, mover nem apagar o que já existe (a reorganização de 2026-12-02, pedida por Gabriel, está descrita em `backup\LEIA-ME.md`). Os caminhos são fixos nos scripts; os backups de referência estão na L3.
* **Não mover** `backup\` nem `ferramentas\`. Ao mover outra pasta, corrigir `caminhos.js`, os `cube-*.ps1`, `.claude\` e os documentos.
* **Binários** (`.bin`, `.up`) não se leem como texto.
* **Decompilado v6** (`decompilado-v6-nomeado-20261128.c`, \~3 MB) e scripts do Ghidra ficam só no Original. Aqui há só a lista de funções: `referencia\sistema\base\funcoes-v6.txt`.
* **Testes offline:** `node ferramentas\testes\rodar-todos.js` (`--rapido` pula a mutação).
* **Regras por pasta:** há `AGENTS.md` em `firmware-novo\`, `studio\`, `ferramentas\` e `docs\`; ler o da pasta antes de mexer nela. O `CLAUDE.md` de cada pasta só importa o `AGENTS.md` ao lado.
* **`.claude\`:** o `settings.json` tem o hook do `checar-docs.js`. A pasta vai para o repositório (S7), para as outras ferramentas seguirem as mesmas regras.

## Consultar o Original

* Repositório público `prestesgabriel/REA_Cubebaby_Original`, independente deste: nada daqui o lê. A consulta é só leitura; commit ou push lá só com pedido de Gabriel.
* Clonar numa pasta temporária, ler e apagar:
  
  * PowerShell: `git clone --depth 1 https://github.com/prestesgabriel/REA_Cubebaby_Original "$env:TEMP\orig"`
  * bash: `git clone --depth 1 https://github.com/prestesgabriel/REA_Cubebaby_Original "$TMPDIR/orig"`
* Para um arquivo só: `gh api repos/prestesgabriel/REA_Cubebaby_Original/contents/<caminho>`.
* Decompilado: buscar (`rg` ou Grep), nunca ler inteiro.

