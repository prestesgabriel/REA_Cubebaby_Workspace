# Cube Baby: engenharia reversa do firmware

**Manual central do projeto para qualquer agente de IA** (Claude, Codex etc.); o `CLAUDE.md` só importa este arquivo. Até 02/12/2026 este texto ficava no `CLAUDE.md`: nos registros datados e no histórico, "CLAUDE.md" quer dizer este manual. Valem para qualquer tarefa sobre o pedal, arquivos .up, CubeSuite, SysEx, presets, IRs ou firmware. **Reorganizado em 2026-11-29; estado atualizado até 2026-12-10** (carregado em toda sessão: regras, decisões e estado; detalhes técnicos em `docs/` de cada área e em `docs/descobertas/`). Registro das descobertas: `docs/FINDINGS.md` e `docs/descobertas/`. Histórico (só consulta): `docs/historico/`.

### Registro de descobertas e documentação

Para cada descoberta, registre **data, afirmação, rótulo, fonte e forma de validação**:

1. Acrescente-a ao fim do arquivo correspondente em `docs/descobertas/` (consulte `docs/FINDINGS.md`).
2. Se a descoberta mudar o estado atual, atualize o documento da área em `docs/`.
3. Atualize este arquivo somente se houver mudança em regra, decisão, roteiro ou pendência; mantenha-o curto.

### Regras para editar documentos

- O único local autorizado para definir limites de arquivos `.md` é `ferramentas/testes/checar-docs.js`.
- Após editar qualquer arquivo `.md`, execute: ```C:\Users\prest\tools\node\node.exe ferramentas\testes\checar-docs.js``` 
- Ao mudar uma decisão, atualize-a no local correspondente e registre a decisão superada em 13-conclusoes-superadas.md.
- Leia somente o arquivo relacionado ao assunto.

## Objetivo e usuário
- Melhorar timbres, efeitos e roteamento do Cube Baby com firmware próprio no estilo do UltraRig.
- **Firmware novo = "Cube Baby Plus 2.0"** (`cubebaby_plus_200`, 07/12): reconstruído 100% sobre os blocos DSP originais do `.up` A, com cadeia livre de 5 blocos, Mod/Delay/Reverb mono ou estéreo + saída global mono, 5 reverbs, 7 modulações, 3 delays (ms/BPM/Tap), EQ 3 bandas/Tone/Master no Amp e persistência em flash `0x5F000`. Substituiu `cubebaby_plus_101..105` / Twin / motor v2.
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
7. **GitHub (decisão de Gabriel, 01/12/2026; atualizada em 07/12/2026):** **esta pasta do projeto é o próprio repositório git**, ligado ao repositório `prestesgabriel/REA_Cubebaby_Workspace` (firmware novo, Studio, ferramentas, backups, dumps, `.up`/`.bin` da fabricante em `referencia\` e `.claude\`). Desde 07/12 a decompilação e a reescrita do firmware original estão no repositório `prestesgabriel/REA_Cubebaby_Original`, **PÚBLICO** por decisão de Gabriel (07/12), com tudo o que veio da pasta, inclusive material da fabricante. **Este repositório (Workspace) estava PÚBLICO no GitHub em 09/12/2026** [VERIFICADO pela API]; a visibilidade de ambos é decisão só de Gabriel. **Nunca mudar a visibilidade, nunca adicionar colaboradores nem ligar a serviços sem pedido dele.** Commit e envio (push) só quando ele pedir; antes de enviar, conferir que nada tem senha, chave ou token. Não criar outros repositórios por conta própria. A cópia antiga `C:\Users\prest\repos\REA_Cubebaby_Firmware` está obsoleta: não usar.
8. **Trabalho online ou por outra ferramenta (sem o pedal ligado):** só análise, código e documentação. Toda leitura ou escrita no pedal acontece só no PC de Gabriel, pelas ferramentas com trava e com o OK dele na hora. Mudanças feitas online chegam aqui por `git pull` antes de continuar; nunca sobrescrever trabalho de lá sem olhar.

### Validação dupla (regra de Gabriel)
Cada dado ou conclusão usado para avançar precisa de **pelo menos duas validações com resultado idêntico** (mesmo SHA256 / 0 bytes diferentes / mesma conclusão por dois métodos). Se discordarem: parar, achar a causa, revalidar até concordarem. Nada avança com dado divergente.
Toda escrita: (a) ler/dump antes, (b) escrever, (c) reler 2x e comparar, (d) só então seguir.

### Limites e travas de escrita
1. **A memória 4 (RAM) não tem limite no firmware** (leitura e escrita): um deslocamento errado pode travar o pedal até religar. Escrever só pelas funções com trava do `protocolo.js` (ou da ferramenta citada). **Já enviadas ao pedal real:** bloco do amp (`estado+0x10+k`, `k` em `[2, 0x62C)`); 13 campos do LIVE (`0x80CB74`); campos de **reverb** de `P.FX`; presets (mem 5); medidor de CPU; Twin pela RAM (30/11). **Travas programadas (offline, falta testar no hardware):** controle CB2 em `0x80BE00..0x80BF2F` (`CB2_CTRL`: cabeçalho, flags globais `0x80BE08`, `cmdOp 0x80BE0A`, `LIVE 64B 0x80BE20`, `BANCO[3] 0x80BE60..0x80BF1F`), `MV01` (`0x80BF40`), trampolim flash (`0x80BC80`, `108 B`) + buffer `0x80BD00` (`256 B`); IR na RAM (`[0x768, 0xF6C)`); mod/delay em `P.FX`. **Nunca escrever em 0x805DA8-0x806000: reseta o pedal (30/11).** **Tipo de escrita novo exige OK explícito, com os bytes mostrados antes.** Mem 5 (presets) também não tem limite.
2. **Mem 0 por SysEx só tem piso (>= 0x60000), não tem teto:** nunca gravar/apagar acima de `0x7FFFF`; nunca nos setores `0x72000` (presets, só pelo caminho de salvar preset) e `0x73000-0x7FFFF` (sistema) sem análise. No Plus 2.0, o setor `0x5F000` grava presets CB2 localmente via trampolim ROM/RAM (`cmdOp=1`).
3. **Apagar (0x21) apaga um setor inteiro de 4 KB:** antes, ter o setor salvo e lido 2x.
4. **O firmware grava sozinho** (`0x7D000` ao ligar; `0x72000` ao salvar preset): essas áreas mudam entre dumps.
5. **Leituras mem 4 fora do que já foi lido** (flash do app, RAM, ROM `0x0-0x6FFFF`) podem travar; **não ler periféricos** (`0x40000000+`).
6. **Opcodes:** usar só os que estão no `sysex_tratador`. **0x24 é proibido** (o firmware normal não o trata). Não varrer opcodes. O tipo `0x12` está no tratador, mas nunca foi enviado por nós.
6b. **Confirmação digitada nos editores é de Gabriel;** o agente de IA só pode digitá-la numa restauração combinada antes.
7. **Modo C (ROM):** só pelo `ferramentas\cube-rom.ps1` e suas travas. **Nunca formatar** a unidade "SMTLINK DEVICE". Nunca apagar a flash inteira.
8. Nunca gravar os firmwares B ou C neste pedal. Sem overclock (decisão de Gabriel).

## PLANO ATUAL — roteiro oficial, em ordem
| # | Fase | Situação em 2026-12-09 |
|---|---|---|
| 1 | Engenharia reversa e cópia do original | **FEITO**: mapa completo, dumps 2x/3x, flash crua 512 KB pelo modo C; pedal = `cubebaby_A_20220706.up` |
| 2 | Decompilação completa | **FEITO (v6)**: 2819 funções, 0 falhas (`REA_Cubebaby_Original`) |
| 3 | Ferramentas | **FEITO**: `UpTool.java` (no `REA_Cubebaby_Original`), `patch.js`, `cube-rom.ps1` (`gravar-patch`/`restaurar-fabrica`/simulador) |
| 4 | Primeiro ciclo de gravação mínimo | **FEITO** (`2026-11-28`, `studio-e-ferramentas.md`) |
| 5 | Editor web (Cube Baby Studio 2.0) | **FEITO offline**: cadeia livre, painéis Amp/Mod/Delay/Reverb/IR, estéreo/mono, audição 48 kHz (`simulador-v2.js`), JSON e flash `0x5F000` |
| 6 | Melhorias por dados no firmware original | **CANCELADA** (2026-11-29: foco 100% no firmware novo) |
| 7 | Firmware Cube Baby Plus 2.0 | **EM DIAGNÓSTICO (08/12)**: no pedal, sem som por sobrecarga de CPU; hoje roda a `diag200_fusivel` `EEE270BA` (fusível = som de fábrica); `DLY`/`REV` ainda lentos (`17-plus-200-cpu-xip.md`) |

## PRÓXIMOS PASSOS (atualizado em 2026-12-09)
**DECISÃO DE GABRIEL (2026-12-07): Cube Baby Plus 2.0 construído 100% sobre os blocos DSP originais**, encerrando a linhagem experimental `101..105` / Twin / motor v2. Foco único em `versoes/cubebaby_plus_200` e no Cube Baby Studio 2.0.
Toda gravação exige: OK explícito de Gabriel na hora, backup lido 2x antes e releitura 2x depois.

**Lacunas L1-L12 e segurança (`firmware-novo/docs/plano-firmware-novo.md`):** L1, L2, L3 (**firmware-original** = `backup\rom-modo-c-studio-20261129-183939`), L6 (Cortex-M4 r0p1 FPv4-SP), L7 (2 núcleos), L10 (pilha 1 KB) e L12 resolvidas; L4: área de código provada no pedal (30/11), setor 0/cabeçalho dispensados (01/12); L5 watchdog ABERTO (hardware reinicia em trava). Testes offline: `node ferramentas\testes\rodar-todos.js` (`--rapido` pula mutação).

**Decisões recentes (07/12):** (1) **Saída estéreo/mono:** `saida_estereo.c` injeta L/R intercalado direto no fluxo DAC (`0x821AC0`/`0x80D5D4`) com chave global `Saída Mono`, mantendo gravação USB em mono e semáforo `+0x62C` exclusivo do áudio PC; (2) **Cadeia livre (5 blocos):** divisão minimax entre `no17` (N0) e `no13` (N1) mantendo `AMP` e `IR` em núcleos opostos nas 120 permutações; entrada de `AMP`/`IR` soma estéreo anterior `(L+R)*0.5f`; (3) **Modulação (7 tipos, com Dimension), Delay (3 tipos, ms ou BPM+Figura/Tap, Ping-Pong ~255 ms, mono ~511 ms desde 10/12), Reverb (Room/Hall/Plate/Spring/Cloud + Modulação), Amp (EQ 3 bandas ±12 dB ou Tone fábrica 16 pos. + Gain/Master)** detalhados em `firmware-novo/docs/cubebaby-plus-200.md`.

**Decisão de Gabriel (10/12): fusível fora do firmware final.** A recuperação de travamento é o modo C (ROM; usado em 30/11 e 08/12). O `cubebaby_plus_200` final pode sobrescrever o código de fábrica do nó 13 na RAM2 (≈ 4,2 KB livres, mapa em `17-plus-200-cpu-xip.md`, 10/12); a `diag200_fusivel` mantém o fusível até o Teste B. Gravar código na RAM2 (setores `0xA000–0x11FFF`) é tipo novo de gravação: exige ampliar a trava do `gravar-patch` e OK de Gabriel.

## Pendências e perguntas em aberto
**Próximo passo (09/12; 10/12: DLY/REV agora rodam da RAM, `17-plus-200-cpu-xip.md`, refazer o build antes):** **gravar e ler o Teste B `diag200_espera`** (`diag200-construir.js --espera`: N0 espera o mutex com WFE + relógio exato do N1); a auditoria offline de 09/12 não achou erro de lógica em DLY/REV e o bloco lento muda de lugar conforme o que o N0 faz ao mesmo tempo (`17-plus-200-cpu-xip.md`, 09/12). Diagnóstico até 08/12 (memset refutado, `DLY` 45 ms e `REV` 87 ms no N1, Amp ~2 ms no N0): `17-plus-200-cpu-xip.md`. **Variações já prontas no PC (09/12, `17-plus-200-cpu-xip.md`):** `diag200-construir.js --espera [--ativos=dly|rev|dlyrev] [--mono] [--trechos]` (só DLY/REV, mono, µs por trecho; corrigido em 10/12, o chip não tem contador de ciclos). **Depois do Teste B:** (1) se a causa não fechar, gravar as variações (`--trechos` dá os ciclos por trecho de DLY/REV); (2) só então gravar de novo (`diag200_fusivel`), e quando `no17`/`no13` fecharem < `2.600 µs`, gravar `cubebaby_plus_200` e validar `0x5F000`, DAC estéreo e `SL_SPP`. Pedal hoje está com `diag200_fusivel` `EEE270BA` (fusível ativo = som de fábrica).
**Recuperação:** testada no simulador e **em 30/11 no hardware (área de código)**; setor 0/cabeçalho dispensados (01/12).
**Em aberto:** se a 2ª porta micro-USB tem função além de energia/carga; suporte real do WS102 a BLE e pareamento `SL_SPP`; se aceita downgrade; OTA (`sl_update_root.bin`/`sl_update.upd2`); bytes `01 13..19` da identidade; CI de 8 pinos; nível de entrada do conversor.

### Checklist antes de gravar firmware MODIFICADO (todos obrigatórios)
- [x] Variante do pedal conhecida (A, por dump do código)
- [x] Formato e checksums: CRCs entendidos; campo `0x81E6` dado por resolvido (01/12)
- [x] Backup completo com duas leituras idênticas (flash 512 KB pelo modo C; refazer antes de gravar)
- [x] Recuperação confirmada e testada (simulador + área de código no hardware em 30/11; setor 0 dispensado em 01/12)
- [ ] OK explícito de Gabriel, ciente do risco de brick

Se não der para cumprir um item, parar e dizer qual. Backup de presets e IR não é backup do firmware.

## Onde está cada assunto
Ler o arquivo do assunto **antes** de mexer nele; para achar um termo, buscar nos `docs/` das áreas e em `docs/descobertas/`.
| Arquivo | Seções |
|---|---|
| `firmware-novo/docs/cubebaby-plus-200.md` | **Especificação do Cube Baby Plus 2.0** (`0xC50000`, `0x80BE00`, `0x5F000`, cadeia livre, DAC estéreo, DSP) |
| `firmware-novo/docs/plano-firmware-novo.md` | Lacunas L1–L12, recuperação, Etapa 3/4 e histórico da Etapa 5 |
| `firmware-novo/docs/recuperacao-modo-c.md` | Recuperação do firmware de fábrica (modo C = modo de gravação da ROM); CubeSuite |
| `referencia/docs/memoria-up-boot-e-variantes.md` | mapa de memória do `.up` A, formato do `.up`, cadeia de boot, firmwares A/B/C |
| `referencia/docs/decompilacao-e-funcoes.md` | decompilação v6 (está no `REA_Cubebaby_Original`), funções e módulos úteis |
| `referencia/docs/software-da-fabricante.md` | software da fabricante, CubeSuite, guias de terceiros [RELATO] |
| `referencia/docs/pedal-usb-sysex-presets.md` | hardware, leitura de código/RAM/ROM, SysEx normal, presets, LIVE/PRESET, `0x24` proibido |
| `referencia/docs/dsp-amps-ir-efeitos.md` | estado do DSP (`0x834660`), os 9 amps originais, IR, mod/delay/reverb |
| `referencia/docs/cpu-e-ram.md` | CPU e RAM |
| `referencia/docs/bluetooth.md` | Bluetooth (análise offline de 29/11) [VERIFICADO] |
| `referencia/docs/precedentes-e-fatos-menores.md` | precedentes, pontos descartados e fatos menores |
| `studio/docs/studio-e-ferramentas.md` | Cube Baby Studio 2.0, `simulador-v2.js`, `UpTool.java`, Fase 4 |
| `docs/FINDINGS.md` | central do registro de descobertas: rótulos, formato e índice de `docs/descobertas/` |
| `docs/descobertas/` | registro datado por assunto (`01-...` a `17-...`); superadas em `13-conclusoes-superadas.md` |
| `docs/historico/` | versões antigas (não usar como estado atual) |

## Pastas e arquivos grandes
- **Duas áreas + referência (07/12):** `firmware-novo\` e `studio\` (cada uma com `LEIA-ME.md` e `AGENTS.md`). Comuns, na raiz: `backup\`, `docs\`, `ferramentas\` (`cube-*.ps1`, `caminhos.js`, `testes\`) e `referencia\` (cópia mínima, só leitura, do firmware original: `fabrica\` com os `.up` A/B/C, `dsp\amp\`, `sistema\base\` e `gravacao-teste\` com o que os testes usam, e `docs\` com os 8 documentos de estado). **O firmware original (decompilação e reescrita) mora no repositório `REA_Cubebaby_Original`; este não depende dele.** **Não mover** `backup\` nem `ferramentas\`; ao mover outra, corrigir `caminhos.js`, os `cube-*.ps1`, `.claude\` e os documentos.
- **Decompilado v6** (`decompilado-v6-nomeado-20261128.c`, ~3 MB) e scripts do Ghidra ficam só no `REA_Cubebaby_Original` (consultar como em "Consultar o Original", abaixo). Aqui há só a lista de funções (`referencia\sistema\base\funcoes-v6.txt`).
- `backup\` = dados brutos do pedal, **só leitura** (nunca alterar, mover nem apagar; única exceção: a reorganização de 02/12 pedida por Gabriel, descrita em `backup\LEIA-ME.md`; MANIFEST/SHA256 nas pastas; caminhos fixos nos scripts; backups de referência na L3 de `plano-firmware-novo.md`). Binários (`.bin`, `.up`) não se leem como texto.
- **Regras por pasta:** `AGENTS.md` em `firmware-novo\`, `studio\`, `ferramentas\` e `docs\` (este vale para todo .md); ler o da pasta antes de mexer nela. O `CLAUDE.md` de cada uma só importa o `AGENTS.md` ao lado, para o Claude Code. `.claude\settings.json` tem o hook que roda o `checar-docs.js` a cada Write/Edit. A pasta `.claude\` vai para este repositório (regra 7), para as outras ferramentas seguirem as mesmas regras.

## Consultar o Original (decompilação e reescrita do firmware de fábrica)
Repositório público `prestesgabriel/REA_Cubebaby_Original`, independente deste: nada daqui o lê. Consulta só leitura: `git clone --depth 1 https://github.com/prestesgabriel/REA_Cubebaby_Original "$TMPDIR/orig"` (ler e apagar a pasta) ou `gh api repos/prestesgabriel/REA_Cubebaby_Original/contents/<caminho>`. Decompilado: buscar com Grep, nunca ler inteiro. Descobertas novas sobre o original vão para `docs/descobertas/` de lá; `referencia/docs/` é cópia de 07/12/2026 (Original, commit `38ace78`).
