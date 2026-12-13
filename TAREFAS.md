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
| F09 | Se necessário, compilar o diagnóstico com `-mslow-flash-data`. | Bloqueada | P02 | não | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F11 | Testar o watchdog com ganchos ocupados por tempo crescente. | A fazer | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F12 | Implementar e validar a ponte Bluetooth `SL_SPP`. | A fazer | P05 | sim | `referencia/docs/bluetooth.md` |

## Testes no pedal

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| P02 | Fechar `no13` abaixo de 2600 µs: `548CA9EF` estourou ~23% dos blocos com IR+REV e deixou o Amp mudo (pedal voltou à fábrica em 13/12). Próximo: Amp de volta no N0, N1 só IR/Mod/Delay/Reverb, com orçamento calculado antes. | Em andamento | — | sim | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| P05 | Gravar o firmware final após `no17` e `no13` estarem abaixo do limite. | Bloqueada | P02 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P06 | Validar presets `0x5F000`, DAC estéreo e `SL_SPP`. | Bloqueada | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P07 | Ajustar Dimension, reverbs e delays de ouvido. | Bloqueada | P05 | sim | `firmware-novo/docs/cubebaby-plus-200.md` |

## Studio

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| S01 | Testar no pedal `salvarBancoCb2` em `0x5F000`. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |
| S02 | Exibir medidores reais N0/N1 no Studio. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |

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
