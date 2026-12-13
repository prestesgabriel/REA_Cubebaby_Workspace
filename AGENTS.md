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
* **Rótulos (obrigatórios em toda afirmação técnica):** \[VERIFICADO\] = passou na validação dupla (seção "Validação dupla"); \[RELATO\] = fonte lida ou citada, não testada por nós; \[SUPOSIÇÃO\] = hipótese ainda não testada.
* **⟨CONFIRMAR⟩:** trecho ainda não confirmado por Gabriel. Não usar como base para gravar.

## Glossário

Termos (mem 0/4/5, modo C, firmware A/B/C, Plus 2.0, `diag200_*`, fusível, Teste B, N0/N1, CB2, trampolim, RAM2, XIP, WFE, L1–L12, `estado`, P.FX, MV01, `sysex_tratador`, `SL_SPP`): `docs/glossario.md`. Ler antes de usar um termo desconhecido.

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
a (1) operação (ler, gravar ou apagar) e ferramenta; (2) alvo (memória, endereço ou arquivo); (3) bytes ou hash do que vai ser gravado; (4) como desfazer.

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

- [x] Feitos: variante A conhecida; CRCs e campo `0x81E6` resolvidos (2026-12-01); backup de fábrica de 512 KB pelo modo C, lido 2x (L3); recuperação testada (2026-11-30; setor 0 e cabeçalho dispensados em 2026-12-01).
- [ ] Backup do estado atual, lido 2x, nesta sessão.
- [ ] OK explícito de Gabriel para esta gravação, ciente do risco de brick.

Os dois últimos itens voltam a ficar em aberto depois de cada gravação.

## Validação dupla (regra de Gabriel)

Cada dado ou conclusão usado para avançar precisa de pelo menos duas validações com resultado idêntico ⟨CONFIRMAR a divisão abaixo⟩:
Dado binário: duas leituras com o mesmo SHA256 (0 bytes diferentes). Conclusão: dois métodos diferentes chegando ao mesmo resultado.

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

| \# | Fase | Situação |
| --- | --- | --- |
| 1 | Engenharia reversa e cópia do original | **FEITO**: mapa completo, dumps 2x/3x, flash crua de 512 KB pelo modo C; pedal = `cubebaby_A_20220706.up` |
| 2 | Decompilação completa | **FEITO (v6)**: 2819 funções, 0 falhas (`REA_Cubebaby_Original`) |
| 3 | Ferramentas | **FEITO**: `UpTool.java` ⟨CONFIRMAR: está no Original ou aqui? `studio-e-ferramentas.md` também o cita⟩, `patch.js`, `cube-rom.ps1` (`gravar-patch`, `restaurar-fabrica`, simulador) |
| 4 | Primeiro ciclo de gravação mínimo | **FEITO** (2026-11-28; `studio-e-ferramentas.md`) |
| 5 | Editor web (Cube Baby Studio 2.0) | **FEITO offline**: cadeia livre, painéis Amp/Mod/Delay/Reverb/IR, estéreo/mono, audição em 48 kHz (`simulador-v2.js`), JSON e flash `0x5F000` |
| 6 | Melhorias por dados no firmware original | **CANCELADA** (2026-11-29: foco 100% no firmware novo) |
| 7 | Firmware Cube Baby Plus 2.0 | **EM DIAGNÓSTICO**: DLY (`325 µs`) e REV (`1.130 µs`) já rodam na RAM, mas `conv13` (`11.000 µs`) e `no17` (`3.442 µs`) ainda estouram. Hoje o pedal roda a `diag200_espera` `37EAF64A` (início do SHA256), aprovada como estado seguro com fusível ativo (som de fábrica). Detalhes: `17-plus-200-cpu-xip.md` |

**Lacunas** (L1–L12, em `firmware-novo/docs/plano-firmware-novo.md`): só a L5 (watchdog) está ABERTA; o hardware reinicia quando trava.

**Decisões vigentes** (texto completo em `firmware-novo/docs/plano-firmware-novo.md`, seção "Decisões, próximos passos e perguntas"):

* 2026-12-07: o Plus 2.0 é 100% sobre os blocos DSP originais; as linhagens `plus_101..105`/Twin/motor v2 estão encerradas. Foco: `versoes/cubebaby_plus_200` e Studio 2.0.
* 2026-12-10: o fusível fica fora do firmware final (recuperação = modo C). Código na RAM2 é tipo novo: exige ampliar a trava do `gravar-patch` (T9) e OK da gravação.
* Saída estéreo, cadeia livre, efeitos e Amp: `firmware-novo/docs/cubebaby-plus-200.md`.

**Próximos passos e perguntas em aberto:** backlog e ordem em `TAREFAS.md` (hoje: F08 → P02 → P05); cada gravação segue "Antes de qualquer gravação". Perguntas em aberto: `plano-firmware-novo.md`.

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

| Arquivo | Assunto |
| --- | --- |
| `firmware-novo/docs/cubebaby-plus-200.md` | Especificação do Cube Baby Plus 2.0 (`0xC50000`, `0x80BE00`, `0x5F000`, cadeia livre, DAC estéreo, DSP, efeitos e Amp) |
| `firmware-novo/docs/plano-firmware-novo.md` | Lacunas L1–L12, recuperação, Etapas 3 e 4 e histórico da Etapa 5 |
| `firmware-novo/docs/recuperacao-modo-c.md` | Recuperação do firmware de fábrica pelo modo C; CubeSuite |
| `docs/descobertas/17-plus-200-cpu-xip.md` | Diagnóstico de CPU do Plus 2.0, XIP, mapa da RAM2, Teste B e variações |
| `referencia/docs/memoria-up-boot-e-variantes.md` | Mapa de memória do `.up` A, formato do `.up`, cadeia de boot, firmwares A/B/C |
| `referencia/docs/decompilacao-e-funcoes.md` | Decompilação v6 (no `REA_Cubebaby_Original`), funções e módulos úteis |
| `referencia/docs/software-da-fabricante.md` | Software da fabricante, CubeSuite, guias de terceiros \[RELATO\] |
| `referencia/docs/pedal-usb-sysex-presets.md` | Hardware; leitura de código, RAM e ROM; SysEx normal; presets; LIVE/PRESET; `0x24` proibido |
| `referencia/docs/dsp-amps-ir-efeitos.md` | Estado do DSP (`0x834660`), os 9 amps originais, IR, mod/delay/reverb |
| `referencia/docs/cpu-e-ram.md` | CPU e RAM |
| `referencia/docs/bluetooth.md` | Bluetooth (análise offline de 2026-11-29) \[VERIFICADO\] |
| `referencia/docs/precedentes-e-fatos-menores.md` | Precedentes, pontos descartados e fatos menores |
| `studio/docs/studio-e-ferramentas.md` | Cube Baby Studio 2.0, `simulador-v2.js`, `UpTool.java`, Fase 4 |
| `TAREFAS.md` | Backlog ativo somente de pendências; conclusões vão aos destinos indicados e removem a linha |
| `docs/glossario.md` | Glossário dos termos do projeto |
| `docs/FINDINGS.md` | Central do registro de descobertas: rótulos, formato e índice de `docs/descobertas/` |
| `docs/descobertas/` | Registro datado por assunto (`01-...` a `18-...`) |
| `docs/descobertas/13-conclusoes-superadas.md` | Decisões e conclusões superadas |
| `docs/historico/` | Versões antigas (não usar como estado atual) |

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

* Repositório público `prestesgabriel/REA_Cubebaby_Original`, independente deste e só leitura; commit ou push lá só com pedido de Gabriel.
* Clonar numa pasta temporária, ler e apagar: `git clone --depth 1 https://github.com/prestesgabriel/REA_Cubebaby_Original "$env:TEMP\orig"` (bash: `$TMPDIR/orig`). Um arquivo só: `gh api repos/prestesgabriel/REA_Cubebaby_Original/contents/<caminho>`.
* Decompilado: buscar (`rg` ou Grep), nunca ler inteiro.
