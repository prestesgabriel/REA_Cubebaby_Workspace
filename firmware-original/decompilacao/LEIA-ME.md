# Scripts de análise do firmware original: índice

Organizado em 2026-12-01; desde 04/12 os scripts ficam por setor do pedal (`firmware-original/dsp/`, `sistema/`, `decompilacao/`; mapa em `firmware-original/LEIA-ME.md`) e este índice fica em `decompilacao/`. Caminhos abaixo relativos a `firmware-original/`. Descrições tiradas do comentário no topo de cada script; onde não há comentário, ver a descoberta que o cita. Os caminhos de Ghidra, JDK e do `.up` nos scripts são do PC de Gabriel (`C:\Users\prest\...`).

## Atuais (citados no estado atual ou usados por outro script/teste)
| Script | Pasta | Para que serve |
|---|---|---|
| `BuildMap3.java` | `sistema/base/` | preScript Ghidra: mapa de memória completo do .up A (versão mais nova; `BuildMap.java` e `BuildMap2.java` foram para `uso-unico/`) |
| `AddRom.java` | `sistema/base/` | preScript: acrescenta a ROM lida do pedal em 0x0 (o cabeçalho diz rodar depois do `BuildMap2`) |
| `AddRomFuncs.java`, `ApplyNames.java` | `sistema/base/` | organizam o projeto Ghidra: criam funções nos destinos de chamada e aplicam os nomes validados |
| `DecompAll.java` | `decompilacao/` | decompila todas as funções para texto (gerou o decompilado) |
| `DspReport2.java` | `decompilacao/` | cria funções nos destinos de BL, lista por instruções VFP e decompila endereços dados |
| `ListIns2.java` | `decompilacao/` | lista as instruções da função que contém cada endereço |
| `FuncSig.java`, `SigCmp.java` | `decompilacao/` | assinatura de cada função e comparação entre variantes A/B/C |
| `CycleCount.java` | `sistema/base/` | estimativa de ciclos (Cortex-M4F) por bloco básico |
| `BootChk.java` | `sistema/base/` | confere as verificações que a ROM faz ao ligar |
| `Crc.java`, `Crc2.java` | `sistema/base/` | CRCs do cabeçalho HLKJ |
| `Cifra.java`, `MkRam1.java` | `sistema/base/` | seção cifrada (keystream) e imagem da RAM1 de uma variante |
| `Dec.java`, `Log.java` | `sistema/presets/` | banco de presets e linha do tempo do log no setor 0x72000 |
| `AmpChk.java`, `AmpRun.java`, `AmpSim.java`, `AmpRender.java` | `dsp/amp/` | amps: conferência, simulador offline e referência Java (o `AmpRender` é usado pelo teste do simulador do editor) |
| `UpTool.java` | `sistema/comunicacao/` | inspeciona `.up`, extrai/insere setores de amp e IR recalculando CRC (offline) |
| `RamCmp.java` | `sistema/base/` | compara 2 leituras da RAM (memória livre, contadores) |
| `pilha-estatica.js` | `sistema/base/` | pilha no pior caso a partir de uma função raiz; saídas em `sistema/base/pilha/` (usado pelo teste do motor) |
| `perifericos.py` | `sistema/base/` | periféricos alcançados pelas rotinas periódicas (lacuna L5; precisa de llvm-objdump) |
| `ram-sobras.js` | `sistema/base/` | referências estáticas a uma faixa de RAM (lacuna L9) |
| `usb-descritores.js` | `sistema/comunicacao/` | descritores USB numa imagem binária |

## `uso-unico/` (scripts de uma vez, citados só no registro)
Movidos para `uso-unico/` (04/12) para manter a raiz limpa: `Adr`, `AmpF`, `AmpVal`, `Any`, `Biq`, `BuildMap`, `BuildMap2`, `Cmp`, `Cmp4`, `Dec3`, `Dif`, `Dsp`, `Dsp2`, `Early`, `Ent`, `Eq2`, `Ext`, `Ext2`, `Find`, `Fl`, `Fq`, `Free`, `Hi`, `Lit`, `Lit2`, `Low`, `Mid`, `Miss`, `MovW`, `Ovl3`-`Ovl7`, `Ptr2`, `Slice`, `Str`, `UpChk`, `UpDiff`, `Val`, `X`, `Y` (`.java`), além de `gh1.bat` e `rea-env.ps1`. Para saber o que cada um fez, buscar o nome em `docs/descobertas/`.

## `rascunhos/`
27 scripts sem nenhuma citação no repositório (conferido em 01/12 por nome de arquivo, nome entre crases e uso por `-preScript`/`-postScript`). Movidos sem alteração; não usar sem ler.

## Outros arquivos e `saidas-texto/`
- `decompilado-v6-nomeado-20261128.c`: **único decompilado válido** (~3 MB; buscar com Grep). Os antigos estão em `obsoletos/`.
- `saidas-texto/`: `cubesuite-decompilado-1..8.txt`, `dsp-decompilado-20261127.txt`, `ins-*.txt`, `instrucoes-tratador-sysex-c49cb8.txt` e `somas16-up-por-bloco.txt` (saídas de análises citadas nas descobertas).
