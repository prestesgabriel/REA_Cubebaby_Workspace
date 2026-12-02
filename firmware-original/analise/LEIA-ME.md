# Scripts de análise: índice

Organizado em 2026-12-01. Descrições tiradas do comentário no topo de cada script; onde não há comentário, ver a descoberta que o cita. Os caminhos de Ghidra, JDK e do `.up` nos scripts são do PC de Gabriel (`C:\Users\prest\...`).

## Atuais (citados no estado atual ou usados por outro script/teste)
| Script | Para que serve |
|---|---|
| `BuildMap3.java` | preScript Ghidra: mapa de memória completo do .up A (versão mais nova; `BuildMap.java` e `BuildMap2.java` são as anteriores) |
| `AddRom.java` | preScript: acrescenta a ROM lida do pedal em 0x0 (o cabeçalho diz rodar depois do `BuildMap2`) |
| `AddRomFuncs.java`, `ApplyNames.java` | organizam o projeto Ghidra: criam funções nos destinos de chamada e aplicam os nomes validados |
| `DecompAll.java` | decompila todas as funções para texto (gerou o decompilado) |
| `DspReport2.java` | cria funções nos destinos de BL, lista por instruções VFP e decompila endereços dados |
| `ListIns2.java` | lista as instruções da função que contém cada endereço |
| `FuncSig.java`, `SigCmp.java` | assinatura de cada função e comparação entre variantes A/B/C |
| `CycleCount.java` | estimativa de ciclos (Cortex-M4F) por bloco básico |
| `BootChk.java` | confere as verificações que a ROM faz ao ligar |
| `Crc.java`, `Crc2.java` | CRCs do cabeçalho HLKJ |
| `Cifra.java`, `MkRam1.java` | seção cifrada (keystream) e imagem da RAM1 de uma variante |
| `Dec.java`, `Log.java` | banco de presets e linha do tempo do log no setor 0x72000 |
| `AmpChk.java`, `AmpRun.java`, `AmpSim.java`, `AmpRender.java` | amps: conferência, simulador offline e referência Java (o `AmpRender` é usado pelo teste do simulador do editor) |
| `RamCmp.java` | compara 2 leituras da RAM (memória livre, contadores) |
| `pilha-estatica.js` | pilha no pior caso a partir de uma função raiz; saídas em `pilha/` (usado pelo teste do motor) |
| `perifericos.py` | periféricos alcançados pelas rotinas periódicas (lacuna L5; precisa de llvm-objdump) |
| `ram-sobras.js` | referências estáticas a uma faixa de RAM (lacuna L9) |
| `usb-descritores.js` | descritores USB numa imagem binária |

## Scripts de uma vez, citados só no registro
Ficam aqui porque `docs/referencia/descobertas/` e `docs/historico/` citam este caminho: `Adr`, `AmpF`, `AmpVal`, `Any`, `Biq`, `Cmp`, `Cmp4`, `Dec3`, `Dif`, `Dsp`, `Dsp2`, `Early`, `Ent`, `Eq2`, `Ext`, `Ext2`, `Find`, `Fl`, `Fq`, `Free`, `Hi`, `Lit`, `Lit2`, `Low`, `Mid`, `Miss`, `MovW`, `Ovl3`-`Ovl7`, `Ptr2`, `Slice`, `Str`, `UpChk`, `UpDiff`, `Val`, `X`, `Y` (`.java`). Para saber o que cada um fez, buscar o nome em `docs/referencia/descobertas/`.

## `rascunhos/`
27 scripts sem nenhuma citação no repositório (conferido em 01/12 por nome de arquivo, nome entre crases e uso por `-preScript`/`-postScript`). Movidos sem alteração; não usar sem ler.

## Outros arquivos
- `decompilado-v6-nomeado-20261128.c`: **único decompilado válido** (~3 MB; buscar com Grep). Os antigos estão em `obsoletos/`.
- `cubesuite-decompilado-1..8.txt`, `dsp-decompilado-20261127.txt`, `ins-*.txt`, `instrucoes-tratador-sysex-c49cb8.txt`, `somas16-up-por-bloco.txt`: saídas de análises citadas nas descobertas.
- `gh1.bat`: chamada antiga do Ghidra sem interface (caminhos do PC de Gabriel).
