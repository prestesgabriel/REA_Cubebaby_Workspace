# FINDINGS: registro das descobertas (Cube Baby)

**Central do registro** (faz para as descobertas o que o `AGENTS.md` faz para o projeto): aqui ficam só os rótulos, o formato, as regras e o índice. **As descobertas ficam em `docs/referencia/descobertas/`**, um arquivo por assunto. Este arquivo não recebe descobertas; manter com menos de 80 linhas.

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
1. Achar o arquivo do assunto no índice abaixo e ler **só esse arquivo** (para achar um termo em todos: Grep em `docs/referencia/descobertas/`).
2. Acrescentar o item no **fim** da lista do arquivo (ordem de data), no formato acima, com data, rótulo, fonte e como validar.
3. Se corrige um item anterior: mover o item antigo para `13-conclusoes-superadas.md`, com *Substituída por:* dizendo o que vale agora, e atualizar o "Estado" dos itens que dependiam dele. Não deixar no arquivo do assunto dois itens que se contradizem.
4. Se muda o que se sabe hoje: atualizar também o arquivo de "Estado atual" do assunto (última coluna do índice).
5. Assunto sem arquivo: criar `NN-assunto.md` com o próximo número e o mesmo cabeçalho dos outros, e acrescentar a linha no índice.
6. Arquivo com mais de 300 linhas: dividir em subassuntos (`06a-...`, `06b-...`) e atualizar o índice.
7. Mudança de organização, documentação ou decisão de Gabriel sobre o registro: item em `14-documentacao.md`.
8. Citações do tipo "seção 6" no texto dos itens = arquivo `06-...` (os números foram mantidos).

## Índice
| Arquivo (`docs/referencia/descobertas/`) | O que tem | Estado atual (no `docs/` de cada área) |
|---|---|---|
| [01-pedal-e-backups.md](referencia/descobertas/01-pedal-e-backups.md) | identidade USB/SysEx, backups de dados, prova de que o pedal roda o .up A | `firmware-original/docs/pedal-usb-sysex-presets.md` |
| [02-arquivo-up-e-variantes.md](referencia/descobertas/02-arquivo-up-e-variantes.md) | CRC do .up, firmwares A/B/C, seção cifrada | `firmware-original/docs/memoria-up-boot-e-variantes.md` |
| [03-memoria-codigo-e-decompilacao.md](referencia/descobertas/03-memoria-codigo-e-decompilacao.md) | base de carga, mapa de memória, blocos de RAM, ROM, versões da decompilação | `firmware-original/docs/memoria-up-boot-e-variantes.md`, `firmware-original/docs/decompilacao-e-funcoes.md` |
| [04-sysex.md](referencia/descobertas/04-sysex.md) | tratador SysEx, limites de leitura/escrita, dumps por SysEx, opcode 0x24 (proibido) | `firmware-original/docs/pedal-usb-sysex-presets.md` |
| [05-presets.md](referencia/descobertas/05-presets.md) | layout, setor 0x72000, preset → DSP, RAM de estado LIVE/PRESET | `firmware-original/docs/pedal-usb-sysex-presets.md` |
| [06-amps.md](referencia/descobertas/06-amps.md) | blocos dos 9 amps, `amp_processar`, curva, filtros, gravação de amp | `firmware-original/docs/dsp-amps-ir-efeitos.md` |
| [07-audio-dsp-ir-e-efeitos.md](referencia/descobertas/07-audio-dsp-ir-e-efeitos.md) | estado do DSP, IR, cadeia de áudio, nós 0x17/0x13, reverb, motor Twin | `firmware-original/docs/dsp-amps-ir-efeitos.md`, `firmware-novo/docs/motor-amp.md` |
| [08-cpu-e-ram.md](referencia/descobertas/08-cpu-e-ram.md) | clock, carga de CPU medida, RAM livre, área do código novo, watchdog | `firmware-original/docs/cpu-e-ram.md` |
| [09-boot-e-recuperacao.md](referencia/descobertas/09-boot-e-recuperacao.md) | cadeia de boot, modo C (ROM), gravações pelo modo C | `firmware-novo/docs/recuperacao-modo-c.md`, `firmware-original/docs/memoria-up-boot-e-variantes.md` |
| [10-cubesuite-e-fontes.md](referencia/descobertas/10-cubesuite-e-fontes.md) | CubeSuite, pacotes de firmware, servidor da fabricante | `firmware-original/docs/software-da-fabricante.md` |
| [11-ferramentas-e-studio.md](referencia/descobertas/11-ferramentas-e-studio.md) | Ghidra/JDK/REA, scripts, editor e Cube Baby Studio, compilador ARM, `patch.js`, testes automatizados | `studio/docs/studio-e-ferramentas.md`, `firmware-novo/docs/plano-firmware-novo.md` |
| [12-validacao-dupla.md](referencia/descobertas/12-validacao-dupla.md) | rodadas de validação dupla dos dumps | — |
| [13-conclusoes-superadas.md](referencia/descobertas/13-conclusoes-superadas.md) | conclusões que deixaram de valer (**não usar**) e o que as substituiu | — |
| [14-documentacao.md](referencia/descobertas/14-documentacao.md) | reorganizações da documentação e decisões de Gabriel sobre o plano | `AGENTS.md` |
| [15-bluetooth.md](referencia/descobertas/15-bluetooth.md) | modos e perfis BT, BLE ausente, SPP | `firmware-original/docs/bluetooth.md` |

## Histórico deste registro
- Versão cronológica antiga: `docs/historico/HISTORICO-FINDINGS.md`.
- Arquivo único por assunto (antes da divisão de 2026-11-29): `backup\docs\FINDINGS-antes-divisao-20261129.md`; em tabelas (antes da formatação em lista): `backup\docs\FINDINGS-antes-formatacao-20261129.md`.
