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

Situação em 13/12: o pedal roda o diagnóstico `B240828B` (nó 17 de fábrica no N0). O N0 perde ~1 bloco em 7 em qualquer estado (`cb2_sync_controls`, saída e espera do mutex rodando da flash); o N1 com tudo ligado fica em `2.430 µs`, com picos de `3.680 µs`. Detalhes: `docs/descobertas/19-plus-200-teste-548CA9EF.md`.

## Firmware

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| F09 | Se necessário, compilar o diagnóstico com `-mslow-flash-data`. | Bloqueada | P09 | não | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F10 | Mover `MOD` (`cb2_mod_processar`, hoje `232 µs` no N1) para a RAM, junto com a F17. | A fazer | — | não | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F11 | Testar o watchdog com ganchos ocupados por tempo crescente. | A fazer | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| F12 | Implementar e validar a ponte Bluetooth `SL_SPP`. | A fazer | P05 | sim | `referencia/docs/bluetooth.md` |
| F13 | Tirar `cb2_sync_controls` do bloco de áudio do N0 (hoje até `880–1.980 µs` a cada 8 blocos): dividir em pedaços pequenos ou rodar fora do `no17`. | A fazer | — | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| F14 | N0 enxuto: nó 17 de fábrica + EQ3/Master/clipper e a nossa saída (`cb2_saida`, `300–1.600 µs`) na RAM, em vez da flash. | A fazer | — | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| F15 | Espera do mutex no N0 (até `1.510 µs`): trocar o WFE sem SEV (acorda até 1 ms depois) por laço ou SEV no próximo diagnóstico. | A fazer | — | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| F16 | `cube-rom.ps1`: recusar leitura que devolve o sense SCSI (`70 00 02 … 3A`) e exigir o `config` (`C0 81`) antes de ler; mexe numa trava (T9). | Decisão de Gabriel | — | não | `docs/descobertas/18-ferramentas-e-studio-dezembro.md` |
| F17 | Aliviar o N1 com tudo ligado (IR `1.241 µs` é metade do tempo): estudar IR mais curto ou mais rápido. | A fazer | — | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| F18 | Troca de amp no modo PRESET: o preset CB2 pedir à fábrica o modelo certo (byte 0 = 1 do bloco `0x834670` e índice do modelo); estudar o carregador `0xC13BF8`. | A fazer | P08 | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| F19 | Investigar o chiado do Delay e o problema da Modulação de `548CA9EF`. | Bloqueada | P09 | não | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |

## Testes no pedal

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| P02 | Fechar o `no13` (N1) abaixo de `2.600 µs` com tudo ligado, também nos picos. | Bloqueada | F17, F10 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P05 | Gravar o firmware final quando N0 e N1 estiverem abaixo do limite. | Bloqueada | P09, P02 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P06 | Validar presets `0x5F000`, DAC estéreo e `SL_SPP`. | Bloqueada | P05 | sim | `docs/descobertas/17-plus-200-cpu-xip.md` |
| P07 | Ajustar Dimension, reverbs e delays de ouvido. | Bloqueada | P05 | sim | `firmware-novo/docs/cubebaby-plus-200.md` |
| P08 | Com a guitarra, no `B240828B` atual: avaliar o som (só C, C+A, tudo) e se o knob troca o tipo de amp. Se o som estiver ruim, restaurar a fábrica pelo modo C. | Em andamento | — | sim | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| P09 | Gravar e medir o diagnóstico com o N0 enxuto nos 3 estados; meta: 375 blocos/s e `no17` abaixo de `2.600 µs`. | Bloqueada | F13, F14, F15 | sim | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |
| P10 | Testar o Delay sozinho (`diag200_espera_dly`) depois da correção da F19. | Bloqueada | F19 | sim | `docs/descobertas/19-plus-200-teste-548CA9EF.md` |

## Studio

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| S01 | Testar no pedal `salvarBancoCb2` em `0x5F000`. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |
| S02 | Exibir medidores reais N0/N1 no Studio. | Bloqueada | P05 | sim | `studio/docs/studio-e-ferramentas.md` |
| S03 | Impedir uso do pedal ao mesmo tempo pelo servidor do Studio e por outra ferramenta (avisar ou travar enquanto um deles usa). | A fazer | — | não | `studio/docs/studio-e-ferramentas.md` |
| S04 | Portar o redesign do Studio (IR importado grava sozinho no slot); decidir antes os pontos de segurança. | Decisão de Gabriel | — | não | `studio/docs/studio-e-ferramentas.md` |

## Organização

| ID | Tarefa | Status | Depende de | Precisa do pedal | Destino |
|---|---|---|---|---|---|
| O02 | Registrar o jeito de trabalhar de Gabriel no `AGENTS.md`. | A fazer | — | não | `AGENTS.md` |
| O05 | Resolver os pontos ainda marcados `⟨CONFIRMAR⟩`. | Decisão de Gabriel | — | não | `AGENTS.md` |
| O06 | Decidir o destino de setores duplicados e objetos gerados. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |
| O07 | Decidir o destino das pastas `legado/`. | Decisão de Gabriel | — | não | `docs/descobertas/14-documentacao.md` |
| O09 | Atualizar `backup/LEIA-ME.md` com os backups recentes (inclusive a pasta inválida `rom-modo-c-20261213-2147`). | Decisão de Gabriel | — | não | `backup/LEIA-ME.md` |
| O10 | Decidir se `referencia/docs/` acompanha a divisão do Original. | Decisão de Gabriel | — | não | `referencia/docs/` |
| O11 | Decidir a visibilidade pública do Workspace. | Decisão de Gabriel | — | não | `AGENTS.md` |
| O12 | Commit das mudanças de 13/12 (diagnóstico N0FAB, correção do byte 0 do Amp, doc 19, builds e backups). | Decisão de Gabriel | — | não | repositório |
| O13 | Levar ao `REA_Cubebaby_Original` as descobertas sobre o firmware original (byte 0 do Amp, nó 17 de fábrica, `config` do modo C). | Decisão de Gabriel | — | não | `docs/descobertas/` do Original |

## Ordem recomendada

1. **Agora:** P08 (som e troca de amp com a guitarra; restaurar a fábrica se precisar).
2. **N0 (offline):** F13 → F14 → F15, num diagnóstico só; depois P09 no pedal.
3. **N1 (offline):** F17 + F10; depois P02 no pedal.
4. **Em paralelo, sem pedal:** F18, F16 (com OK da trava), S03, O12, O13.
5. **Firmware final:** P05 → P06, S01, S02 → F19/P10 → P07.
6. **Depois do final:** F11, F12; F09 só se a P09 não fechar; organização restante (O02, O05–O07, O09–O11, S04) quando Gabriel decidir.
