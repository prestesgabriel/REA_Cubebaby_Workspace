# Fase 4 — primeiro ciclo de gravação mínimo (FEITO em 2026-11-28)

> **Concluído:** roteiro executado em 28/11 (gravado, ouvido e restaurado, conferido 2x). Resultado em `docs/referencia/estado-atual/studio-e-ferramentas.md`, seção "Fase 4". O texto abaixo é o roteiro como foi preparado, guardado como registro. Não confundir com a **Etapa 4** do firmware novo (patch do contador, 30/11).

Objetivo: provar, com o menor risco possível, o ciclo completo **gravar → conferir → ouvir → restaurar → conferir** num setor de dados, sem tocar no código do pedal.

## O que muda
- **Amp 3** (setor de flash `0x63000-0x63FFF`; não usado nos presets atuais nem nos personalizados de antes).
- Campo `+0x5E4` (nível de saída do estágio do amp): `0,01524632 → 0,003811579` = **-12,04 dB** (mais baixo, nunca mais alto).
- Diferença no setor: **1 byte** (`+0x5E7: 3C → 3B`).
- O pedal lê o amp da flash sem checksum e o recarrega quando o amp escolhido muda (verificado no código: `amp_carregar_bloco_flash` em `preset_aplicar_no_dsp`).

## Arquivos (nesta pasta)
| Arquivo | Uso | SHA-256 (início) |
|---|---|---|
| `amp3_original.bin` | restauração (igual no .up e no dump do pedal) | 45105D090AAF92EE |
| `amp3_teste_menos12dB.bin` | teste | EE0BDBF83F662883 |

Simulação (sem enviar), 2x cada arquivo: 1 apagar + 64 gravar; quadros conferidos por 2 implementações; dados remontados = arquivo.

## Passo a passo (só com OK explícito de Gabriel, na hora)
1. **Referência de som (Gabriel):** pedal em LIVE, volume baixo, tocar passando pelas posições do seletor de amp e anotar o som da posição do amp 3 (SUPOSIÇÃO: 4ª posição, se a 1ª for o amp 0).
2. **Gravar o teste** (o script lê o setor 2x e guarda backup antes, apaga, grava, relê 2x):
   `powershell -ExecutionPolicy Bypass -File ferramentas\cube-write-sector.ps1 -Kind amp -N 3 -File firmware-original\gravacao-teste\amp3_teste_menos12dB.bin -Send -Confirm "GRAVAR amp 3"`
   Só segue se sair "GRAVADO E CONFERIDO".
3. **Ouvir (Gabriel):** girar o seletor para outro amp e voltar ao amp 3 (força recarregar); o amp 3 deve soar ~12 dB mais baixo, com o mesmo timbre. Os outros amps devem soar iguais.
4. **Restaurar:**
   `powershell -ExecutionPolicy Bypass -File ferramentas\cube-write-sector.ps1 -Kind amp -N 3 -File firmware-original\gravacao-teste\amp3_original.bin -Send -Confirm "GRAVAR amp 3"`
   Só segue se sair "GRAVADO E CONFERIDO".
5. **Conferência final (só leitura):** ler a área de dados `0x60000-0x80000` 2x e comparar com o dump de referência `backup\flash-dump-20261128-080038`: esperado 0 bytes diferentes nos amps e IRs (o setor de sistema `0x7D000` e o log de presets podem mudar sozinhos).
6. Ouvir o amp 3 de novo (girar o seletor e voltar): deve voltar ao som original.

## Parar imediatamente se
- qualquer releitura não bater; o pedal não responder; algum amp além do 3 mudar de som.
- Recuperação: regravar `amp3_original.bin` (passo 4). O código do pedal não é tocado por estes comandos (o firmware só aceita apagar/gravar a partir de 0x60000).

## Riscos conhecidos
- Se a gravação for interrompida entre apagar e gravar, o amp 3 fica vazio até ser regravado; comportamento do pedal com amp vazio é desconhecido (o setor não é usado por nenhum preset atual).
- Ainda não há prova de que apagar/gravar funcionam neste pedal: é exatamente o que este ciclo testa.
