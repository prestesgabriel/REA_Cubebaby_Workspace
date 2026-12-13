# FINDINGS: registro das descobertas (Cube Baby)

**Central do registro** (faz para as descobertas o que o `AGENTS.md` faz para o projeto): aqui ficam só os rótulos, o formato, as regras e o índice. **As descobertas ficam em `docs/descobertas/`**, um arquivo por assunto. Este arquivo não recebe descobertas; manter com menos de 80 linhas.

Regra: nenhuma escrita no pedal sem pedido explícito de Gabriel (ver AGENTS.md).

## Rótulos
- **[VERIFICADO]** visto por nós; **[RELATO]** fonte lida, não testada por nós; **[SUPOSIÇÃO]** inferência.

## Formato de um item
```
- **data** · `RÓTULO` · afirmação
  - *Fonte:* onde foi visto (script, arquivo, backup)
  - *Estado / como validar:* o que se soube depois, ou como validar se ainda falta
```
A afirmação, o rótulo e a fonte são os da data indicada; o "Estado" é atualizado depois. Em `13-conclusoes-superadas.md` o último campo é *Substituída por:*. Na `14-documentacao.md` os itens são frases datadas (`- 2026-11-29 ...`).

## Como registrar uma descoberta
1. Achar o arquivo do assunto no índice abaixo e ler **só esse arquivo** (para achar um termo em todos: Grep em `docs/descobertas/`).
2. Acrescentar o item no **fim** da lista do arquivo (ordem de data), no formato acima, com data, rótulo, fonte e como validar.
3. Se corrige um item anterior: mover o item antigo para `13-conclusoes-superadas.md`, com *Substituída por:* dizendo o que vale agora, e atualizar o "Estado" dos itens que dependiam dele. Não deixar no arquivo do assunto dois itens que se contradizem.
4. Se muda o que se sabe hoje: atualizar também o arquivo de "Estado atual" do assunto (última coluna do índice).
5. Assunto sem arquivo: criar `NN-assunto.md` com o próximo número e o mesmo cabeçalho dos outros, e acrescentar a linha no índice.
6. Arquivo com mais de 300 linhas: dividir em subassuntos (`06a-...`, `06b-...`) e atualizar o índice.
7. Mudança de organização, documentação ou decisão de Gabriel sobre o registro: item em `14-documentacao.md`.
8. Citações do tipo "seção 6" no texto dos itens = arquivo `06-...` (os números foram mantidos).

## Índice
| Arquivo (`docs/descobertas/`) | O que tem | Estado atual (no `docs/` de cada área) |
|---|---|---|
| [01-pedal-e-backups.md](descobertas/01-pedal-e-backups.md) | identidade USB/SysEx, backups de dados, prova de que o pedal roda o .up A | `referencia/docs/pedal-usb-sysex-presets.md` |
| [02-arquivo-up-e-variantes.md](descobertas/02-arquivo-up-e-variantes.md) | CRC do .up, firmwares A/B/C, seção cifrada | `referencia/docs/memoria-up-boot-e-variantes.md` |
| [03-memoria-codigo-e-decompilacao.md](descobertas/03-memoria-codigo-e-decompilacao.md) | base de carga, mapa de memória, blocos de RAM, ROM, versões da decompilação | `referencia/docs/memoria-up-boot-e-variantes.md`, `referencia/docs/decompilacao-e-funcoes.md` |
| [04-sysex.md](descobertas/04-sysex.md) | tratador SysEx, limites de leitura/escrita, dumps por SysEx, opcode 0x24 (proibido) | `referencia/docs/pedal-usb-sysex-presets.md` |
| [05-presets.md](descobertas/05-presets.md) | layout, setor 0x72000, preset → DSP, RAM de estado LIVE/PRESET | `referencia/docs/pedal-usb-sysex-presets.md` |
| [06-amps.md](descobertas/06-amps.md) | blocos dos 9 amps, `amp_processar`, curva, filtros, gravação de amp | `referencia/docs/dsp-amps-ir-efeitos.md` |
| [07-audio-dsp-ir-e-efeitos.md](descobertas/07-audio-dsp-ir-e-efeitos.md) | estado do DSP, IR, cadeia de áudio, nós 0x17/0x13, reverb, motor Twin, motor v2 e perfis de amp | `referencia/docs/dsp-amps-ir-efeitos.md`, `firmware-novo/docs/cubebaby-plus-200.md` (motor Twin, motor v2 e perfis: linhagem encerrada em 07/12; documentos removidos no commit `1fb03c2`) |
| [08-cpu-e-ram.md](descobertas/08-cpu-e-ram.md) | clock, carga de CPU medida, RAM livre, área do código novo, watchdog | `referencia/docs/cpu-e-ram.md` |
| [09-boot-e-recuperacao.md](descobertas/09-boot-e-recuperacao.md) | cadeia de boot, modo C (ROM), gravações pelo modo C | `firmware-novo/docs/recuperacao-modo-c.md`, `referencia/docs/memoria-up-boot-e-variantes.md` |
| [10-cubesuite-e-fontes.md](descobertas/10-cubesuite-e-fontes.md) | CubeSuite, pacotes de firmware, servidor da fabricante | `referencia/docs/software-da-fabricante.md` |
| [11-ferramentas-e-studio.md](descobertas/11-ferramentas-e-studio.md) | Ghidra/JDK/REA, scripts, editor e Cube Baby Studio, compilador ARM, `patch.js`, testes automatizados (27 a 30/11) | `studio/docs/studio-e-ferramentas.md`, `firmware-novo/docs/plano-firmware-novo.md`, `firmware-novo/docs/cubebaby-plus-200.md` (Master/`MV01`; o antigo `volume-master.md` foi removido no commit `1fb03c2`) |
| [18-ferramentas-e-studio-dezembro.md](descobertas/18-ferramentas-e-studio-dezembro.md) | continuação do 11 de 01/12 em diante: redesign e Studio 2.0, testes no PC, suíte completa (F02) | `studio/docs/studio-e-ferramentas.md`, `firmware-novo/docs/plano-firmware-novo.md`, `firmware-novo/docs/cubebaby-plus-200.md` (Master/`MV01`; o antigo `volume-master.md` foi removido no commit `1fb03c2`) |
| [12-validacao-dupla.md](descobertas/12-validacao-dupla.md) | rodadas de validação dupla dos dumps | — |
| [13-conclusoes-superadas.md](descobertas/13-conclusoes-superadas.md) | conclusões que deixaram de valer (**não usar**) e o que as substituiu | — |
| [14-documentacao.md](descobertas/14-documentacao.md) | reorganizações da documentação e decisões de Gabriel sobre o plano | `AGENTS.md` |
| [15-bluetooth.md](descobertas/15-bluetooth.md) | modos e perfis BT, BLE ausente, SPP | `referencia/docs/bluetooth.md` |
| [16-trava-1-0-5.md](descobertas/16-trava-1-0-5.md) | trava da Plus 1.0.5 no pedal e diagnóstico (separado do 11) | `firmware-novo/docs/plano-firmware-novo.md` |
| [17-plus-200-cpu-xip.md](descobertas/17-plus-200-cpu-xip.md) | Plus 2.0 no pedal: sobrecarga de CPU, Amp/IR na RAM, contenção XIP, mutex, DLY/REV lentos (separado do 08) | `firmware-novo/docs/cubebaby-plus-200.md` |
| [19-plus-200-teste-548CA9EF.md](descobertas/19-plus-200-teste-548CA9EF.md) | continuação do 17: teste do `548CA9EF` no pedal (cortes, Amp mudo) e volta à fábrica (13/12) | `firmware-novo/docs/cubebaby-plus-200.md` |

## Histórico deste registro
- Versão cronológica antiga: `docs/historico/HISTORICO-FINDINGS.md`.
- Arquivo único por assunto (antes da divisão de 2026-11-29) e versão em tabelas: estavam em `backup\docs\`, removidos de `backup/` no commit `51b0fae` (02/12); ler com `git show 51b0fae^:backup/docs/FINDINGS-antes-divisao-20261129.md` (ou `...-antes-formatacao-...`).
