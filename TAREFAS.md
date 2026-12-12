# Tarefas do Cube Baby (backlog ativo)

Este documento contém somente trabalho pendente. Conclusões e decisões não ficam aqui:
quando uma tarefa termina, o resultado vai ao arquivo indicado na coluna `Destino` e a linha é removida deste backlog.

## Ciclo de vida

- **A fazer:** ainda não começou.
- **Em andamento:** já começou offline ou aguarda uma etapa conhecida.
- **Bloqueada:** espera uma dependência deste arquivo.
- **Decisão de Gabriel:** precisa da escolha dele antes da implementação ou gravação.
- **Precisa do pedal:** `sim` exige leitura ou gravação no PC de Gabriel, com OK explícito e backup 2x.
- Ao concluir uma tarefa: registrar o resultado no `Destino`, adicionar descoberta datada quando existir aprendizado novo e atualizar o estado vigente.
- Não manter a tarefa concluída nesta lista como histórico; o histórico técnico fica em `docs/descobertas/` ou no documento da área.
- Estado e regras vigentes continuam em `AGENTS.md`; em divergência, o manual central prevalece.

## Firmware

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| F06 | Fechar a revisão do Delay contra o original. | Em andamento | P01 | não | `firmware-novo/docs/cubebaby-plus-200.md` |
| F07 | Fechar a revisão do Reverb contra o original. | Em andamento | P01 | não | `firmware-novo/docs/cubebaby-plus-200.md` |
| F08 | Achar a causa da lentidão de DLY e REV. | Bloqueada | P01 | não | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F09 | Se necessário, compilar o diagnóstico com `-mslow-flash-data`. | Bloqueada | P01 | não | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F10 | Avaliar código na RAM2; exigir trava nova e OK próprio. | Bloqueada | P01 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F11 | Testar o watchdog com ganchos ocupados por tempo crescente. | A fazer | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F12 | Implementar e validar a ponte Bluetooth `SL_SPP`. | A fazer | P05 | sim | `referencia/docs/bluetooth.md` |
| F13 | Decidir se o Amp ganha Presence. | Decisão de Gabriel | — | não | `firmware-novo/docs/cubebaby-plus-200.md` |

## Testes no pedal

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| P01 | Gravar o Teste B e medir DLY/REV pelo `cube-diag200.ps1`. | A fazer | F01, F02 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P02 | Confirmar execução em `0x815xxx` e tempos abaixo de 2600 µs. | A fazer | F01 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P03 | Se o Teste B não fechar a causa, executar os comandos de variação. | Bloqueada | P01 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P04 | Voltar ao estado seguro com uma build `diag200_fusivel` aprovada. | Decisão de Gabriel | P01 | sim | `backup/` e `AGENTS.md` |
| P05 | Gravar o firmware final após DLY e REV estarem abaixo do limite. | Bloqueada | P01, F08 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P06 | Validar presets `0x5F000`, DAC estéreo e `SL_SPP`. | Bloqueada | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P07 | Ajustar Dimension, reverbs e delays de ouvido. | Bloqueada | P05 | sim | `firmware-novo/docs/cubebaby-plus-200.md` |

## Studio

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| S01 | Testar no pedal `salvarBancoCb2` em `0x5F000`. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |
| S02 | Exibir medidores reais N0/N1 no Studio. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |
| S03 | Rodar Playwright no PC com o Studio completo. | A fazer | F02 | não | `docs/descobertas/18-ferramentas-e-studio-dezembro.md` |
| S04 | Retirar ou isolar no `studio.html` os controles do Amp legado. | Decisão de Gabriel | F13 | não | `studio/studio.html` |
| S05 | Decidir manter, arquivar ou substituir `index.html` e `simulador.js`. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |
| S06 | Decidir juntar ou separar as duas pastas de fotos do Studio. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |

## Organização

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| O02 | Registrar o jeito de trabalhar de Gabriel no `AGENTS.md`. | A fazer | O01 | não | `AGENTS.md` |
| O05 | Resolver os pontos ainda marcados `⟨CONFIRMAR⟩`. | Decisão de Gabriel | — | não | `AGENTS.md` |
| O06 | Decidir o destino de setores duplicados e objetos gerados. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |
| O07 | Decidir o destino das pastas `legado/`. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |
| O09 | Atualizar `backup/LEIA-ME.md` com os backups recentes. | Decisão de Gabriel | — | não | `backup/LEIA-ME.md` |
| O10 | Decidir se `referencia/docs/` acompanha a divisão do Original. | Decisão de Gabriel | — | não | `referencia/docs/` |
| O11 | Decidir a visibilidade pública do Workspace. | Decisão de Gabriel | — | não | `AGENTS.md` |

## Ordem sugerida

1. F01 → F02 → P01.
2. Em paralelo: F03-F07 e O01-O02.
3. Após P01: P03 ou P05 conforme o resultado.
