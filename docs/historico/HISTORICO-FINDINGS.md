# Histórico: FINDINGS.md anterior à refatoração de 2026-11-29

Cópia integral, em ordem cronológica, só para consulta. **Não é o estado atual**: várias linhas foram corrigidas depois (ver a seção "Conclusões superadas" do `FINDINGS.md`). O que vale está no `FINDINGS.md` e no `CLAUDE.md`. Nenhuma instrução daqui deve ser seguida.

---

# FINDINGS: registro das descobertas (Cube Baby)

Formato: data | afirmação | rótulo | fonte | como validar. Mais recente embaixo. Rótulos: [VERIFICADO] visto por nós; [RELATO] fonte lida, não testada por nós; [SUPOSIÇÃO] inferência.
Regra: nenhuma escrita no pedal sem pedido explícito de Gabriel (ver CLAUDE.md).

## 2026-11-27: pedal no PC e backup (somente leitura)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Pedal enumera como VID 0x301A PID 0x5555, USB-Audio + USB-Midi, sem disco | VERIFICADO | Windows (Gerenciador de dispositivos), pedal de Gabriel | repetir com o pedal ligado por cabo de dados |
| Identidade 0x11 = `SINCO-CubeBaby` + `01 13 14 15 16 17 18 19`, igual à da comunidade | VERIFICADO | `cube-identify.ps1 -Send` | comparar com fixture 003 do cubecontrol |
| Backup de banco A+B+C, config @0x2100, loopback, 9 setores de IR. **Correção:** slots 0-7 têm dados, só o slot 8 (@0x71000) é zero (a nota anterior "todos zero" estava errada) | VERIFICADO | `ferramentas\cube-backup.ps1`, `backup\20261127-185728\MANIFEST.txt`; contagem de bytes não zero | SHA256 no MANIFEST |
| 2ª (20:29) e 3ª (20:30) leituras idênticas entre si nos 14 arquivos. Em relação à 1ª (18:57) só o banco A+B+C mudou; config, identidade, live, loopback e 9 IR iguais | VERIFICADO | `backup\20261127-202940`, `backup\20261127-203009`, comparação de SHA256 | repetir depois de mexer no pedal |
| Banco 1ª leitura: `01 03 0f 00 01 3b 00 00 08 01 01 00 01 00 00 00 / 05 03 09 00 28 2d 10 24 06 02 01 01 01 00 00 00 / 06 07 09 00 11 1a 10 00 06 02 01 00 01 00 00 00`; banco atual: `07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00 / 04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00 / 01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00` | VERIFICADO | backups | perguntar a Gabriel o que mudou |
| IR do pedal têm o mesmo formato do .up (flag + ganho + float), mas conteúdo diferente (3700-4040 bytes por slot); slots 3-5 flag 1, ganho 0,66-0,70; slots 0-2, 6, 7 flag 0, ganho 0,5/0,49 | VERIFICADO | `cmp` entre backup e .up | decidir se o .up é a imagem atual |
| Config @0x2100 difere em 2 bytes (0x4e3e aqui, 0x4f06 na comunidade) | VERIFICADO | backup versus fixture | comparar com outros pedais (S14) |
| Mensagem 0x12 do CubeSuite não foi enviada por nós | VERIFICADO | bloqueio do modo automático | só com OK de Gabriel |
| Servidor 47.107.244.214 sem resposta (7080 e 80) | VERIFICADO | teste do PC de Gabriel | tentar outro dia |

## 2026-11-27: análise offline do cubebaby_A_20220706.up
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Código é Thumb-2 com FPU de precisão simples, núcleo Cortex-M | VERIFICADO | padrões `70 47`, ~1000 destinos de BL, instruções VFP, 439 cargas de 0x40000000 e 37 de 0xE000xxxx | Ghidra |
| **Base de carga = 0xBFFF00** (deslocamento 0x100 = endereço 0xC00000) | VERIFICADO | 66 ponteiros ímpares em PUSH (bases vizinhas 1 a 4); 11 ponteiros exatos em textos (vizinhas 0 a 1); Ghidra: 6 textos referenciados | `ferramentas\analise\Val.java` e `gh1.bat 0xbfff00` |
| Bases 0x800000, 0x826200 e 0x0 não se confirmam (0 a 1 textos referenciados) | VERIFICADO | Ghidra, `CubeReport.java` | idem |
| RAM em 0x00800000-0x00840000, flash em 0xC00000+, periféricos em 0x40000000, SCS em 0xE000xxxx | VERIFICADO | 3570 `ldr` literais (`Lit.java`, `Lit2.java`) | Ghidra |
| Constante 0x02DC6C00 = 48.000.000 em 0x844 (provável clock de 48 MHz) | SUPOSIÇÃO | valor numérico | achar quem a usa |
| Motor de DSP provável em 0xC0C300-0xC0D700 (898 instruções VFP no bloco de 16 KB); outros em 0xC42F00, 0xC47300 | VERIFICADO (localização) / SUPOSIÇÃO (função) | `Dsp.java`, `Dsp2.java` | ler as funções no Ghidra |
| Formato do IR no .up: u32 1 + float ganho + 512 float32, 8 blocos em 0xC69000...0xC70000 | VERIFICADO | `Fl.java` (amostras múltiplas de 2^-15) | comparar com um IR exportado pelo CubeSuite |
| Esses 8 blocos são as cabines de fábrica | SUPOSIÇÃO | | ouvir/exportar (exige escrita: pedir OK) |
| mem0 @0x2100 do pedal é configuração, mas no .up (deslocamento 0x2200) há código: mem0 não é cópia direta do flash de código. Em 0x69000 o pedal tem IR no mesmo formato do .up (conteúdo diferente) | VERIFICADO (discrepância) | backup versus .up | explicar a diferença |
| Tabelas de float 0xC60004-0xC68600 parecem curvas de parâmetros (rampas, tempos), com cópias duplicadas; `2.0, -1.97, 0.71` não é claramente um filtro | SUPOSIÇÃO | `Dsp2.java` | ver quem lê as tabelas |
| 0xACDE não é soma simples de bytes nem de palavras de 16 bits | VERIFICADO | cálculo | testar CRC16 |

## 2026-11-27: ferramentas
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Ghidra 12.2 headless roda só com `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:\ghset`; o erro "data file must be inside the data dir" não era do Java (JDK 25 e 21 falhavam igual) | VERIFICADO | execuções de teste | `gh1.bat` |
| JDK 21.0.13.1 extraído com OK de Gabriel em `tools\jdk-21.0.13.1+2` (junção `tools\jdk21`) | VERIFICADO | | |
| Não há Python instalado; scripts de análise em Java (modo arquivo único) | VERIFICADO | | |

## 2026-11-27 (noite): leitura das funções de DSP no Ghidra
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| FUN_00c0d8f4 = afinador | VERIFICADO (leitura do decompilado) / SUPOSIÇÃO (nome) | `dsp-decompilado-20261127.txt` | ver quem a chama |
| FUN_00c0cf28/00c0cff4/00c0c184 = modulação/atraso (linhas de 900 e 16384 amostras) | VERIFICADO (leitura) / SUPOSIÇÃO (qual efeito) | idem | |
| FUN_00c47670 = dinâmica (gate/compressor) | VERIFICADO (leitura) / SUPOSIÇÃO (gate ou compressor) | idem | |
| Pico de FPU em 0xC0C300 NÃO é o amp | VERIFICADO | idem | |
| 2042 de 3987 BL saem da imagem (ROM 0x0xxxx, 0x68xxx, RAM 0x804000-0x807FFF, 0xBE42xx) | VERIFICADO | `Ext.java` | |
| Amps na ROM do chip ou em código copiado para a RAM | SUPOSIÇÃO | | achar a rotina de boot que copia seções |

## 2026-11-27 (noite): layout do preset (revisão)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Layout do preset do cubecontrol (type, gain, tone, reverb, feedback, volume, time, mix, modulation, cabinet, 3 chaves de seção) | RELATO | cubecontrol `preset.ts`/`live.ts`, lido por subagente | testar leitura/escrita só com OK |
| Os 6 presets lidos respeitam todos os limites do mapa cubecontrol; o mapa do editor AC é violado em 5 de 6 | VERIFICADO | `Dec.java` sobre `backup\20261127-185728` e `backup\20261127-203009` | |
| Os 3 presets mudaram inteiros (amp, cab, volume...) entre 18:57 e 20:29, com Gabriel negando ter mexido; sem escrita nossa | VERIFICADO (mudança) / SUPOSIÇÃO (causa) | backups | reler após ligar/desligar e após girar 1 knob |
| Bloco ao vivo 0x80000000 = zeros nas 3 leituras | VERIFICADO | backups | |
| Nenhuma fonte lista os 9 amps nem os tipos de delay/reverb | RELATO | relatório do subagente | achar no firmware (tabelas por tipo) |

## 2026-11-27 (noite): causa provável da mudança do banco
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Gabriel mexeu no notebook com o pedal conectado e pode ter esbarrado nos controles | RELATO | Gabriel | |
| Esbarrão explica a mudança dos 3 presets (inclusive amp e cabinet) | SUPOSIÇÃO (explicação parcial: mudaram A, B e C inteiros) | | reler sem tocar; girar 1 knob e reler (só leitura) |
| Teste 1: releitura sem tocar no pedal (20:42) idêntica à de 20:30 (banco, config, identidade, live, loopback) | VERIFICADO | `backup\20261127-204236` vs `20261127-203009`, SHA256 | teste 2: girar 1 knob e reler |
| Teste 2: girar o ganho não altera banco nem bloco ao vivo (20:58, `backup\20261127-205814` vs `20261127-204236`) | VERIFICADO | SHA256 | repetir com giro grande/outros controles/seletor; ver se há salvamento por footswitch |
| Esbarrão em knob NÃO explica a mudança dos 3 presets; banco = presets salvos | VERIFICADO (knob não altera) / SUPOSIÇÃO (causa real desconhecida) | testes 1 e 2 | |
| Ganho girado em PRESET (20:58) e depois em LIVE com amp ativado (21:00): banco, live, config e loopback idênticos nas duas releituras | VERIFICADO | `backup\20261127-205814`, `20261127-205922`, `20261127-210033` | testar tone, seletor de amp, footswitch/salvar preset |

## 2026-11-27 (noite): busca do código do amp
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Cadeia de módulos com manipuladores por comando (0x1000 aplicar, 0x1001 reiniciar...) e 9 funções de envio na tabela 0xC4C430 | VERIFICADO | `decompilado-completo-20261127.c` | |
| FUN_00c3c4fc = EQ de 10 bandas (ganho int8, freq int16, Q = f/raiz 2, biquad 5 floats/banda) | VERIFICADO (leitura) | idem | |
| Tabelas e funções usadas por esse EQ (0x6731C, 0x67330, 0x5D068, 0x5F9F0, 0x68C24) não estão no .up nem aparecem como código no SysEx mem0 | VERIFICADO | `Fq.java`, `Eq2.java`, `cube-read.ps1` | |
| mem0 0x6731C/0x67330 = float, igual ao .up +0x100 | VERIFICADO | leitura SysEx | |
| mem0 0x0/0x100/0x4CC = registros pequenos (ef, ee, 1f), não código | VERIFICADO | leitura SysEx | |
| 0x806138/0x8060BC = registradores de energia (PMU), não parâmetros | VERIFICADO (leitura) | FUN_00c262da | |
| Motor de amp e tabelas de voz na ROM de máscara do chip | SUPOSIÇÃO | exclusão | só com dump da ROM (não disponível) |
| Mudar o amp exige código novo no .up (~64 KB livres) | SUPOSIÇÃO | | |

## 2026-11-27 (noite): viabilidade do firmware novo
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| 0xACDE = CRC-16/CCITT-FALSE de [0x100, fim) | VERIFICADO (evidência forte, não prova) | `Crc.java`, `Crc2.java` | testar em outro .up |
| CubeSuite tem a lógica de atualização (erase, header crc, update mode) | VERIFICADO | `Str.java` sobre CubeSuite.exe | ler a rotina |
| Atualização por SysEx 0x21/0x22 | SUPOSIÇÃO | cubecontrol (flags de escrita) + strings | só com OK, e só leitura da rotina |
| ~68 KB livres em 0x4EFBC-0x60100 e ~43 KB em 0x70908-0x7B100 | VERIFICADO (zeros) / SUPOSIÇÃO (livre) | `Free.java` | confirmar o que o bootloader grava |
| RAM usada ~250 KB de ~256 KB | VERIFICADO (referências) / SUPOSIÇÃO (tamanho da RAM) | `Free.java` | mapa de memória do chip |
| Patch binário do .up é o caminho realista; reescrita total é inviável sem SDK/ROM | SUPOSIÇÃO | | |

## 2026-11-27 (21:42): dump da flash por SysEx
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Dump 0x0-0x80000 lido sem erros (524.288 B) | VERIFICADO | `backup\flash-dump-20261127-214232` | SHA256.txt |
| Região de código (0x0-0x5FFFF) não é legível: devolve preenchimento gerado | VERIFICADO | `Low.java`, `Cmp.java` | achar a rotina de leitura 0x23 no .up |
| 0x60000-0x68FFF = .up (+0x100) em 99-100% | VERIFICADO | `Cmp.java` | |
| Presets em registros de 64 B no setor 0x72000, marca 0x12345678 | VERIFICADO | `Find.java`, `Log.java` | |
| 26 registros, 22 bancos distintos; banco das 20:29 = registro 0 = 3 = 25 (último) | VERIFICADO | `Log.java` | |
| O registro 25 é restauração de fábrica | SUPOSIÇÃO | repetição do banco #1 | procurar a rotina de restauração no .up |
| Flash >= 512 KB (0x7C000-0x7F000 = FF) | VERIFICADO | dump | |
| Causa do registro 25: Gabriel clicou em "reset de fábrica" no CubeSuite | RELATO (confirma a suposição anterior) | Gabriel | |
| Banco #1 = padrão de fábrica do Cube Baby normal | VERIFICADO (conteúdo) + RELATO (origem) | log do setor 0x72000 | |

## 2026-11-27 (22:05): gravação de flash no firmware
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Salvar preset: registro de 64 B em 0x72000+idx*0x40, marca 0x12345678 em +0x3C, apaga o setor ao encher (64 registros) | VERIFICADO | FUN_00c49f1c, FUN_00c0b50c | |
| Primitivas de flash em RAM: ler 0x804030, gravar 0x804092, apagar 0x8040DA; e 0xBDDD92/0xBDDDDA | VERIFICADO | decompilado | |
| Gravadores do app têm piso de endereço (não gravam no código) | VERIFICADO (existe a comparação) / SUPOSIÇÃO (valor do piso) | FUN_00c2023c, c202c0, c23818 | ler as constantes |
| Atualização de código é feita por bootloader/modo de atualização, fora do app | SUPOSIÇÃO | textos do CubeSuite e do .up | análise do CubeSuite |
| 55 chamadas vão à biblioteca 0xB02xxx-0xBE5xxx (28 funções), fora do .up | VERIFICADO | `Ext2.java` | |

## 2026-11-27 (22:10): CubeSuite.exe, formato e fluxo de atualização
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Pacote de firmware = tabela de entradas de 0x80 B; blocos XOR 0x59 + zlib | VERIFICADO (leitura do decompilado) | FUN_004fd120 | decodificar o PD10.bin offline |
| `header crc mismatch` é do zlib, não do .up | VERIFICADO | FUN_00401320/00401000 | |
| Atualização apaga setor por setor, usa ini "FLASH n", retoma interrupção | VERIFICADO | FUN_005013d0, FUN_0050c140 | |
| Verificação de modelo pode ser ignorada com Ctrl/forçar (NÃO USAR) | VERIFICADO | FUN_005013d0 | |
| Checksum SysEx = ~soma8 | VERIFICADO | FUN_005037c0 | |
| Pedal tem modo de atualização separado (outro VID:PID) | SUPOSIÇÃO | "Please enter update mode" | observar com o pedal em modo de atualização (só leitura da enumeração USB) |

## 2026-11-27 (22:40): opcode 0x24 e protocolo de gravação
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| 0x24 = soma16 de uma região (pedido mem+end+tam; resposta mem+end+tam3+soma16) | VERIFICADO (no código do CubeSuite) | FUN_00503550, FUN_00503810, FUN_00502560 | enviar o quadro de teste A (precisa de OK) |
| cubecontrol está errado ao chamar 0x24 de "escrever registrador" | VERIFICADO (contra o CubeSuite) / SUPOSIÇÃO (que o pedal se comporta igual) | requests.ts vs decompilado | teste A |
| "Mystery1/2" do cuvave-midi = soma da flag do IR (1 B) e do IR ao vivo (2052 B) | SUPOSIÇÃO forte (tamanhos batem) | parser.rs | |
| Gravar = 0x22 em blocos + 0x24 de verificação; apagar = 0x21 por setor | VERIFICADO (CubeSuite) | FUN_00502560 | |
| Somas esperadas: teste A 0x07FC; bloco de código 0x4000 = 0x440D | VERIFICADO (cálculo) | `somas16-up-por-bloco.txt` | |

## 2026-11-27 (22:35): teste do 0x24 no pedal
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| O pedal responde ACK (conteúdo 01) ao 0x24 de teste A; não devolve soma | VERIFICADO | `cube-sum.ps1 -Send`, resposta `F0 00 32 01 08 00 00 40 00 7E 01 F7` | |
| 0x24 no modo normal se comporta como escrita (concorda com o cubecontrol), e NÃO como checksum | SUPOSIÇÃO (inferida do ACK; o efeito real é desconhecido) | | comparar dumps antes/depois |
| Dois envios de 0x24 foram feitos (mesmo quadro); estado do banco igual após o 1º | VERIFICADO | backups 210033 vs 222845 | dump completo posterior |
| Dois envios de 0x24: dump completo antes/depois idêntico em 0x60000-0x80000 (0 bytes); banco/config/live iguais | VERIFICADO | `Dif.java`, dumps 214232 e 222922 | |
| A região 0x0-0x5FFFF devolve conteúdo instável (172.039 bytes diferem entre dumps), não é código nem preenchimento fixo | VERIFICADO | `Dif.java` | |
| Causa do conteúdo instável: buffer de resposta não preenchido | SUPOSIÇÃO | | achar o tratador de leitura 0x23 |

## 2026-11-27 (22:50): caminhos de atualização
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| PD10.bin é firmware Jieli AC791N de outro produto | VERIFICADO | texto `AC791N_STORY` | |
| Pacote do CubeSuite: cabeçalho 0x80 com "Data Number" em 0x70, contagem em 0x7B, checksum em 0x7C; entradas de 0x80 B; blocos XOR 0x59 + zlib; extensão .dat | VERIFICADO | FUN_004fcd80, FUN_004fd120, strings | decodificar um .dat oficial |
| O .up não é pacote do CubeSuite | VERIFICADO | cabeçalho | |
| .up = imagem do caminho OTA do app (sl_update.upd2) | SUPOSIÇÃO | strings do .up e do CubeSuite | obter o app/OTA ou um .dat |

## 2026-11-27 (23:00): fontes de firmware
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Servidor 47.107.244.214:7080 sem resposta | VERIFICADO | curl | tentar outro dia |
| M-VAVE oficial só oferece o CubeSuite para Cube Baby (zip/dmg) | VERIFICADO | m-vave.com/download | |
| CubeSuite atualiza com `.up` de `bin\up` (lista interna); "version B" existe; modo de atualização = segurar switch C ao ligar | RELATO | fórum Musiquiatra | ver `bin\up` do CubeSuite novo; não testar o modo sem OK |
| Correção: CubeSuite usa `.up` (não só `.dat`) | RELATO + coerente com `bin\up` | fórum | |
| CubeSuite.zip atual (V2.8.10) traz só cubebaby_A_20220706.up, idêntico ao da V2.8.6 | VERIFICADO | SHA256 | |

## 2026-11-27 (23:30): REA
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| REA 6.10.1 + Node 26.13.1 instalados localmente; provedor Ghidra disponível com JDK 25 | VERIFICADO | rea doctor | |
| REA no Windows recusa ARM cru (só PE, DOS MZ, 6502 cru) — não serve para o .up | VERIFICADO | rea analyze (erro target_format_unsupported) | |
| REA analisa o CubeSuite.exe (PE) | VERIFICADO | rea analyze, 188 s | |

## 2026-11-28: mapa correto, amps e SysEx (tudo offline; nada enviado ao pedal)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Arquivo 0x2200-0xA200 roda em RAM 0x804000-0x80C000 | VERIFICADO | `Ovl3.java`, `Ovl4.java`, `Ovl5.java` | dump mem 4 da RAM (precisa OK) |
| Arquivo 0xA200-0x12100 roda em RAM 0x830400+ (limite superior aproximado) | VERIFICADO (base) | `Ovl6.java`, `Ovl7.java` | idem |
| Pedal roda este .up (config 0x2100 e identidade = constantes do .up) | VERIFICADO | backup vs .up 0x48808/0x48824 | comparar código por leitura mem 4 |
| Tratador SysEx FUN_00c49cb8: escrita/apagamento/leitura de flash só >= 0x60000; mem 4 sem limite; 0x24 desconhecido (não faz nada) | VERIFICADO | decompilado v2; resposta do pedal ao 0x24 = constante .up 0x4881c | |
| CORREÇÃO 27/11: o 0x24 enviado não escreveu nada | VERIFICADO | idem | |
| 9 amps = blocos em flash 0x60000 + n*0x1000, lidos 0x62B B a partir de +1 (FUN_00831504); IR em 0x69000 + n*0x1000 (FUN_00831528) | VERIFICADO | decompilado v2 | |
| CORREÇÃO 27/11: amps NÃO estão na ROM | VERIFICADO | idem | |
| Bloco do amp: tabelas por ganho (8), filtros, curva de 256 pontos, filtros pós | SUPOSIÇÃO forte | `AmpF.java` | ler a função de áudio; alterar e ouvir |
| Estado do DSP em 0x834660 (amp 0x10, mod 0x63C, delay 0x694, reverb 0x6E0, cab 0x764, volume 0xF6C) | VERIFICADO | FUN_00831e9c, FUN_008319cc | |
| Mapeamento preset->DSP (FUN_00831e9c): delay 2400+450*t amostras, fb e mix /128, tone = 16 conjuntos de 56 B em 0xC488C0 | VERIFICADO | decompilado v2 | |
| FUN_008319cc controla os LEDs | SUPOSIÇÃO forte | máscara de 16 bits por seção | |
| Função de processamento de áudio / ordem dos efeitos | NÃO ACHADA | | |
| **Leitura mem 4 alcança o código**: 0x23, mem 4, offset 0x003CC0A0 (= 0xC00700), 16 B devolveu `70 47 00 bf 78 01 80 00 60 15 80 00 84 01 80 00`, idêntico ao .up desl. 0x800; pedal continuou respondendo (identidade OK) | VERIFICADO (2026-11-28, com OK de Gabriel, pedal em LIVE) | `cube-read.ps1 -Mem 4` | dump completo |
| Dump completo 0xC00000-0xC7B218 via mem 4 (504.344 B, 0 erros) | VERIFICADO | `backup\flash-dump-20261128-073728` | |
| Pedal = .up em todo o código e amps (0 bytes diferentes em 0x100-0x69100); diferenças só em IR e dados | VERIFICADO | `Cmp4.java` | |
| "Amp 0 diferente" era artefato da leitura mem 0 (bloco começando antes de 0x60000) | VERIFICADO | `X.java` | |

## 2026-11-28 (08:00): revisão com validação dupla (pedido de Gabriel)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| 2º dump do firmware (07:48) idêntico ao 1º (SHA256 e2a30308…, 0 bytes diferentes) | VERIFICADO 2x | `backup\flash-dump-20261128-074837` | |
| Releitura mem 0 alinhada de 0x60000-0x80000 (07:52) = dump mem 4 (0 dif.) | VERIFICADO 2x (2 métodos) | `backup\flash-dump-20261128-075215`, `Y.java` | |
| Setor 0x7D030-0x7D03C mudou 5 bytes entre 27/11 22:29 e hoje, sem escrita nossa | VERIFICADO (mudança) / SUPOSIÇÃO (firmware salva estado ao religar) | `Y.java` | |
| Limite >= 0x60000 para apagar/gravar/ler flash confirmado nas instruções de máquina | VERIFICADO 2x | `instrucoes-tratador-sysex-c49cb8.txt` | |
| Gravação mem 0 não tem teto; mem 4 não tem limite | VERIFICADO | idem | |
| CRC, base, blocos de RAM, config/identidade, SHA do .up recalculados | VERIFICADO 2x | scripts em `ferramentas\analise` | |

## 2026-11-28 (08:05): 3ª rodada de validação (pedido de Gabriel)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| 3 dumps do firmware idênticos (SHA256 e2a30308…) | VERIFICADO 3x | `flash-dump-20261128-073728/074837/075703` | |
| 2 releituras alinhadas da área de dados idênticas (SHA256 d822dd66…) | VERIFICADO 2x | `flash-dump-20261128-075215/080038` | |
| Backup novo = anteriores (exceto banco x 185728 pelo reset de fábrica); IR iguais por 2 caminhos; banco = último registro do log | VERIFICADO | `backup\20261128-080134` | |
| Curva do amp começa em +0x11C (valor 0) nos 9 amps | VERIFICADO 2x (.up e cópia do pedal) | `AmpRun.java` | |
| CORREÇÃO: curva não é sempre 256 pontos crescentes; pré-ganho/compensação por posição não são regulares em todos os amps | VERIFICADO (reprovação) | `AmpChk.java` | ler a função de áudio |

## 2026-11-28 (08:30): processador do amp (validação dupla código x dados)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| FUN_008328f0 = processador do amp (pré-ganho por knob, filtro 10 biquads, curva 256 pts com interpolação, filtro 10 biquads, saída, decimação, mistura, clipper suave; sobreamostragem 2x) | VERIFICADO 2x (código + dados) | decompilado v2, `AmpVal.java` | |
| Layout dos filtros 10x5 floats em +0x50 e +0x51C | VERIFICADO 2x (90/90 estáveis; deslocado 25/81 e 9/81) | `Biq.java` em .up e cópia do pedal | |
| Curva: escala 256, ponto 0 = 0, ponto 255 (+0x518) ~1 nos 9 amps | VERIFICADO 2x | código + dados | |
| Limite automático (+0x4C) = 0 nos 9 amps | VERIFICADO 2x | dados (.up e pedal) | |
| Filtro de decimação do amp 1 | NÃO validado (1/2 etapas fora do critério) | `Biq.java` | |
| Funções de filtro (0x80A59C/0x80A5CE) não estão no arquivo (região da RAM sem código no .up) | VERIFICADO | decompilado v2 | ler RAM 0x80A5xx do pedal (precisa OK) |
| Decimação: 2 etapas de 7 floats (passo 28 B) em +0x5E8..+0x61F, 18/18 estáveis em .up e pedal | VERIFICADO 2x | `Dec3.java` | |
| CORREÇÃO: "amp 1 decimação fora" era leitura com passo errado | VERIFICADO | idem | |
| FUN_0083568e = tarefa "tuner" (afinador), criada por FUN_00c4d748 | VERIFICADO | decompilado v2, nome em 0xC492D0 | |
| Tabela 0x830790 = LFOs + 6 processadores de modulação | VERIFICADO | `Ptr2.java` + decompilado | |
| Amp e delay não são referenciados no .up; ordem da cadeia fica fora do arquivo | VERIFICADO (ausência, 4 métodos) / SUPOSIÇÃO (onde está) | `Any.java`, `Adr.java`, `MovW.java`, `Ptr2.java` | ler RAM do pedal (precisa OK) |
| Simulador do amp (AmpSim.java): fórmula x impulso 0,0000 dB nos 9 amps; .up = pedal | VERIFICADO 2x | `AmpSim.java` | comparar com o som real do pedal |
| Curva do amp é espelhada no código (simétrica) | VERIFICADO | FUN_008327c8 | |
| Pré-ganho efetivo por amp (amp7 até 500x; amps 0/1 limpos; 6/8 fase invertida) | VERIFICADO | `AmpSim.java` | |

## 2026-11-28 (08:40): inventário do código faltante
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| ROM 0x0-0xDF732: 163 funções / 942 chamadas fora do .up; biblioteca 0xB0xxxx: 14 | VERIFICADO | `Miss.java` | |
| Arquivo 0x5200-0x9200 (16 KB, RAM 0x807000-0x80B000) cifrado/comprimido (entropia 7,8) | VERIFICADO | `Ent.java`, `Slice.java` | ler RAM do pedal |
| CORREÇÃO: funções do Ghidra em 0x807000-0x80B000 eram lixo | VERIFICADO | idem | |
| Cabeçalho "TB20" em RAM 0x804000 | VERIFICADO (bytes) / SUPOSIÇÃO (função) | .up 0x2200 | |

## 2026-11-28 (08:35): RAM lida 2x e decompilação v3
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| RAM1 lida 2x idêntica; código direto = arquivo; 0x807000-0x80B000 decifrado | VERIFICADO 2x | `RamCmp.java`, dumps 082838/082908 | |
| RAM2 código 0x830C00-0x834000 = arquivo em 2 leituras | VERIFICADO 2x | dumps 082853/082923 | |
| CORREÇÃO: RAM 0x830400-0x830C00 é buffer em funcionamento; "tabela LFO 0x830790" não existe na RAM | VERIFICADO | idem | |
| Decompilação v3: 1409 funções, 0 falhas | VERIFICADO | `decompilado-v3-com-secao-decifrada-20261128.c` | |
| Biquad 5 coef. (y=b0x+b1x1+b2x2-a1y1-a2y2) e decimação 7 floats/etapa | VERIFICADO 2x (código + dados) | FUN_0080a5ce, FUN_0080a59c | |

## 2026-11-28 (09:10): ROM e decompilação v5
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| ROM 0x0-0x70000 lida 2x idêntica (cada bloco de 64 KB 2x); conteúdo até 0x68DC0 | VERIFICADO 2x | `backup\rom` | |
| Tabela de vetores do Cortex-M na ROM: SP 0x806000, Reset 0x41 | VERIFICADO | ROM 0x0 | |
| 940/942 chamadas à ROM cobertas | VERIFICADO | `Hi.java` | |
| Arquivo 0x410-0x2100 roda em RAM 0x810000 (cabeçalho HLKJ + 74 x 8 chamadas) | VERIFICADO 2x | `Early.java`, cabeçalho | |
| CORREÇÃO: não há biblioteca 0xB0xxxx faltando (eram falsos positivos) | VERIFICADO | decompilado v4/v5 | |
| Decompilação v5: 2799 funções, 0 falhas, 2 erros | VERIFICADO | `decompilado-v5-completo-20261128.c` | |
| Decompilação v6: 2819 funções, 0 falhas, 2 erros; 34 funções validadas nomeadas | VERIFICADO | `decompilado-v6-nomeado-20261128.c` | |
| 6 chamadas para RAM 0x811DDC-0x814690 sem código em nenhum arquivo | VERIFICADO (ausência) / SUPOSIÇÃO (carregado no boot) | `Mid.java` | ler RAM 0x811CF0-0x815000 (precisa OK) |

## 2026-11-28 (tarde): gravador de setor (offline)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Formato apagar (0x21) e gravar (0x22) com dados no byte 14 | VERIFICADO 2x (instruções + construtor do CubeSuite) | `instrucoes-tratador-sysex-c49cb8.txt` | ciclo de gravação mínimo (fase 4, com OK) |
| Resposta de apagar/gravar é ACK fixo, não confirma a gravação | VERIFICADO | tratador + constante .up 0x4884C | |
| `cube-write-sector.ps1` monta 65 quadros corretos (2 implementações e remontagem) | VERIFICADO 2x (offline) | testes | |

## 2026-11-28 (tarde): fase 4 preparada
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| O amp é lido da flash sem checksum e recarregado quando o amp escolhido muda | VERIFICADO | `amp_carregar_bloco_flash` / `preset_aplicar_no_dsp` (v6) | ciclo da fase 4 |
| Amp 3 do .up = amp 3 do dump do pedal | VERIFICADO 2x (2 fontes) | `ferramentas\gravacao-teste` | |
| Teste: +0x5E4 x 0,25 (-12,04 dB) muda 1 byte (+0x5E7 3C->3B) | VERIFICADO | idem | |
| Simulação da gravação (teste e restauração) 2x cada: OK | VERIFICADO 2x (offline) | `cube-write-sector.ps1` | |

## 2026-11-28 — Editor web v0 (somente leitura)
| Afirmação | Rótulo | Fonte | Como validar |
|---|---|---|---|
| Bloco de IR na flash = 2056 B (flag 4 + ganho 4 + 512 floats), não 2052 | VERIFICADO | 8 slots do .up (zeros depois do byte 2056) + `ir_carregar_slot_flash` lê 0x807 B de +1 | `teste-protocolo.js` |
| Biblioteca do editor decodifica os 9 amps igual ao simulador Java | VERIFICADO 2x | `teste-protocolo.js`, erro máx. 5e-5 | rodar de novo |
| Editor mostra amps/IRs de fábrica sem erro | VERIFICADO (offline) | painel do navegador, 0 NaN, console limpo | abrir http://localhost:8765 |
| Leitura do pedal pelo editor | NÃO TESTADO | — | com OK de Gabriel: Conectar + Ler tudo (só 0x11/0x23) |
| Editor v0 lê o pedal corretamente (presets, 9 amps, 8 IRs; 2x iguais em 29 s) | VERIFICADO 2x (2 leituras + comparação com dump 080038 e backup 080134) | Chrome + Web MIDI, 2026-11-28 11:47 | repetir "Ler tudo" |
| Cadeia de áudio: nó 0x17 = passa-alta + amp + tone; nó 0x13 = modulação → delay → reverb → cab/IR → volume → limite | VERIFICADO (decompilador + instruções) | FUN_00c49934, FUN_00832c10, FUN_00832d24 | `ins-cadeia-audio-20261128.txt` |
| Tone = 2 biquads depois do amp (taxa base), tabela 0xC488C0 | VERIFICADO | amp_processar 0x832A64 (coef. em 0x8173C8, escritos por preset_aplicar_no_dsp) | idem |
| Cab/IR = convolução 512 pontos × (1 − ganho do bloco) | VERIFICADO | FUN_00833130 + FUN_0080a66a | `ins-cab-ir-20261128.txt` |
| Ordem nó 0x17 antes do 0x13 | SUPOSIÇÃO | ligação dos nós está na ROM/SDK | ler o grafo de áudio na ROM |
| Simulador JS = referência Java (dif. 0 em 9 casos, 2 rodadas) | VERIFICADO 2x | `teste-simulador.js` + `AmpRender.java` | rodar de novo |
| Nomes e ordem dos 9 amps (US Gold 50 B ... Gas Station Clean) e os amps reais (Friedman, Marshall, Mesa Mark III, Koch Powertone, Mesa JP-2C, Diezel Hagen) | RELATO + SUPOSIÇÃO | manual Sinco (manuals.plus), anúncios LEKATO, lista Micro Preamp da Mooer | ouvir cada posição do seletor; comparar ganhos do firmware |
| Zip de Gabriel "10. Firmwares 7.6.22 (A, B and C)" (SHA256 9B12F474…): A, B, C .up + PDF da fabricante. Extraído em `firmwares-zip-20261128\` | VERIFICADO | hashes; A = D99A9BC4… = .up do CubeSuite e do pedal | `Get-FileHash` |
| B e C: mesmo formato (CONFIG, 9, tamanho 0x7B218); CRC-16/CCITT-FALSE confere nos 3 (0xACDE, 0xC873, 0x97D1) | VERIFICADO (3 arquivos) | `UpChk.java` (scratch) | recalcular |
| A x B: 56.467 B diferentes; A x C: 61.496 B; só em código (RAM1 direto/cifrado, RAM2, flash) e config 0x2100-0x21FF (C). **Amps, IRs e dados (0x60100-fim) idênticos nos 3**; tabela de tone igual, só deslocada (0x489C0 / 0x48974 / 0x48C08) | VERIFICADO | `UpDiff.java`, `UpStr.java` | rodar de novo |
| A/B/C = firmwares para hardwares diferentes (troca de chip por falta no mercado); gravar o errado deixa o pedal anormal, e a correção é gravar outro dos 3 até funcionar | RELATO (PDF da fabricante no zip) | CUBE_BABY.pdf | — |
| CORREÇÃO: a constante de config (`01 00 00 00 3e 4e …`) e a identidade são IGUAIS em A, B e C: não distinguem a variante. A prova de que o pedal roda A são os 3 dumps do código (0 B dif. de A; B e C diferem em dezenas de milhares de bytes) | VERIFICADO | dumps 0737/0748/0757 x A/B/C | — |
| Seção cifrada (arquivo 0x5200-0x9200) = XOR com sequência fixa por posição (mesma em A e C); B guarda a seção EM CLARO. Sequência = A cifrado XOR RAM1 lida do pedal; C decifrado igual pelas 2 leituras de RAM1 | VERIFICADO 2x | `Cifra.java`, `MkRam1.java` | rodar de novo |
| Campo TB20 0x2214 = CRC-16/CCITT-FALSE do arquivo 0x4200-0x5200 (seção 0x806000) | VERIFICADO 3x (A, B, C) | `SecCrc` (scratch) | — |
| B x A: mudam efeitos/controle (amp, mod, delay, reverb, cab, nó 0x17, aplicar preset, LEDs, salvar preset): B acrescenta rampas lineares de entrada/saída (anti-clique) ao ligar/desligar cada efeito e muda a lógica dos LEDs (sem o aviso "knob alcançou o valor salvo") | VERIFICADO 2x (assinaturas de função + diferença de bytes concentrada em RAM2) | `sig_*.tsv`, `dec_A/B.c` | — |
| C x A: efeitos iguais; muda o gerenciamento de energia (FUN_00c262da e vizinhas, pmu_isr_bh, periférico 0x40085000): C tem um modo novo, escolhido por um flag, com outra tabela de tensões dos reguladores (2,7-3,3 V em passos fixos; 0,95 V + 50 mV) | VERIFICADO (decompilador) | `dec_C.c` | ler o flag |
| B = chip sem decifrador da seção / C = revisão do chip com outro regulador interno | SUPOSIÇÃO | coerente com o PDF ("chip fora de produção") | — |
| Fase 4: gravar setor por SysEx (0x21 + 0x22, mem 0) funciona; amp 3 -12 dB gravado e restaurado, cada etapa relida 2x = arquivo; área de amps/IRs final = referência 080038 (2 leituras, 0 B dif.) | VERIFICADO 2x | `cube-write-sector.ps1`, `backup\gravacoes\20261128-1551..1556`, dumps 155625/155659 | — |
| O pedal relê o amp da flash ao trocar de amp; 4ª posição do seletor = amp 3 | VERIFICADO (ouvido por Gabriel) | teste da fase 4 | testar outras posições |
| Editor v1 grava amps/IRs (0x21/0x22) com travas; quadros = PowerShell usado no pedal (6 setores, 2 rodadas); fluxo testado contra flash falsa e no navegador com pedal falso | VERIFICADO 2x (offline) | `teste-gravacao.js`, `quadros-ps.ps1` | 1º uso com o pedal real pendente |
| Gravação pelo editor validada no pedal real: restaurar já igual não envia 0x21/0x22; nível -12 dB no amp 3 (Gabriel confirmou e ouviu); restaurado; amps+IRs lidos 2x = referência 080038 (SHA-256 29c1d980…) | VERIFICADO 2x | editor no Chrome de Gabriel, 2026-11-28 16:04-16:09 | — |
| Banco de presets na RAM 0x80CBB8; escrita mem 5 = memcpy sem limite; bit 31 = 0 salva registro no setor 0x72000, bit 31 = 1 só RAM (ao vivo); leitura mem 5 sem máscara (explica zeros em 0x80000000) | VERIFICADO (decompilado + constantes do .up) | sysex_tratador, FUN_00832458, FUN_0083244c, FUN_0083180c | testar ao vivo e salvar no pedal |
| Cube Baby Studio (layout da demo de Gabriel) com salvar preset, ao vivo, IR de WAV, dados do amp; testado offline 2x e com pedal falso | VERIFICADO (offline) | `studio.html`, `teste-gravacao.js` | uso no pedal real pendente |
| Ajuste ao vivo (mem 5 @0x80000000+campo) muda o som NA HORA; a leitura mem 5 @0 mostra a mudança | VERIFICADO (Gabriel ouviu + releitura) | Studio no pedal real, 2026-11-28 16:28 | — |
| Salvar presets (mem 5 @0, 48 B) grava registro novo no setor 0x72000 igual ao banco (registro 26) | VERIFICADO (RAM 2x + flash) | Studio no pedal real, 2026-11-28 16:33 | — |
| Modulação (byte 8): intensidade cresce com a distância do meio (0 = chorus mais forte, 15 = phaser mais forte) | VERIFICADO (Gabriel ouviu no pedal) | Studio ao vivo, 2026-11-28 | — |
| RAM de estado: 0x80CB12 preset ativo, 0x80CB13 modo (0 LIVE, 1 PRESET), 0x80CB74 preset aplicado no LIVE, 0x80CB98 knobs, 0x80CB84 mult. de volume, 0x80CBB4 contador do log | VERIFICADO (código + leitura 2x + Gabriel confirmou LIVE) | controle_laco_live_preset; backup de leitura 2026-11-28 | confirmar PRESET no pedal |
| 0x80CB04+5 = knob físico de volume (master, 0-127); no PRESET o volume final = preset/128 × 1,4 × master/128 × 1,4 (0x80CB84 = 1,378 com master 126); modo PRESET = 0x80CB13 = 1 com índice em 0x80CB12 | VERIFICADO (código + leitura 2x com Gabriel em PRESET B, tudo em 100%) | Studio no pedal real, 2026-11-28 | — |
| Edição no LIVE por escrita mem 4 em 0x80CB74+campo muda o som na hora (reverb 0 → 8: ACK, releitura = 8, Gabriel ouviu) | VERIFICADO (RAM + ouvido) | Studio v3 no pedal real, 2026-11-28 17:36 | — |
| Boot: ROM confere CRC-16 do cabeçalho HLKJ (0x4839) e da seção de boot (0xCF44); boot RAM3 confere a seção 0x806000 (0x57D2); a seção cifrada é copiada com chave lida do chip (0 = sem decifrar) e o campo 0x81E6 não é comparado | VERIFICADO (decompilado + CRCs em A/B/C) / SUPOSIÇÃO (chave de OTP) | FUN_00067b78, FUN_00811064, FUN_008064f8; `BootChk.java` | — |
| Painel de IR novo (gravar ao escolher WAV, knobs ao vivo na RAM do IR + gravação automática) testado com pedal falso: RAM e flash conferem, slot inativo não vai à RAM | VERIFICADO (pedal falso) | `studio.html` | teste no pedal real pendente |
| Boot RAM3 carrega `0:\sl_update_root.bin` de um disco (FatFs) para RAM 0x811CF0 e executa 0x811DDC; explica as 6 chamadas sem código; detecção por 2 pinos (SD/pendrive = SUPOSIÇÃO) | VERIFICADO (decompilado + strings) / SUPOSIÇÃO (mídia) | FUN_00810150, FUN_008109d8, FUN_00810964 | — |
| RAM medida 2x no pedal: ~59 KB em trechos parados/constantes, maior 28 KB zerados no fim (0x837FD8-0x83F000); folga de pilha ~9,6 KB (padrão A5); tick de 1 kHz e relógio de 1 MHz; carga de CPU ainda não medida | VERIFICADO (2 leituras) / SUPOSIÇÃO (livre de fato) | `backup\ram-medicao-20261128\`, `RamCmp.java` | confirmar em outros modos |
| Núcleo a 192 MHz no uso normal (app chama FUN_00c481b8(192 MHz); tabela 32/64/96/192 MHz com 920/920/980/1120 mV); FreeRTOS sem estatística de tempo por tarefa | VERIFICADO (código + RAM) | FUN_00c49aac, FUN_00c481b8, RAM 0x80C078, TCBs | — |
| Folga estimada: ~40-60% da CPU usada pela cadeia lida; EQ 4 bandas cabe; IR 1024 apertado | SUPOSIÇÃO | contagem de multiplicações × 192 MHz | medir |
| Contagem de ciclos (modelo M4F): amp ~2.000 + IR ~1.800 + reverb ~600 + delay ~380 ≈ 4.800 ciclos/amostra (> 4.000 disponíveis a 192 MHz/48 kHz) → modelo pessimista; com VMLA de 1 ciclo ≈ 3.300 (84%). EQ 4 bandas +3-4% provável; IR 1024 provavelmente não cabe | SUPOSIÇÃO (contagem estática) | `CycleCount.java`, ciclos.txt | instrumentar no firmware novo; confirmar taxa |
| Áudio USB 48 kHz (descritores); ponteiros das funções de áudio na RAM 0x825ED8 (amp) e 0x825F18 (efeitos); medidor de CPU (DWT) preparado em 0x83A000, nada enviado | VERIFICADO (.up + RAM 2x + Ghidra) | descritores 0xC0A20A/0xC0A23C; ram-medicao; medidor_0x83A000.bin | executar com OK de Gabriel |
| CPU medida no pedal: nó do amp 59% (tudo ligado; 2% desligado), blocos de 128 amostras a 48 kHz (375/s); nó dos efeitos ~84% medido com resolução de 1 ms, indicando 2º núcleo | VERIFICADO (medidor na RAM) / SUPOSIÇÃO (2º núcleo) | `cube-medidor.ps1`, medidor4_0x80BD00.bin | confirmar 2º núcleo |
| CORREÇÃO: 0x83A000 não é RAM; 0x818500 é buffer dos efeitos; sobras reais 0x80BC7C-0x80C000 e 0x805DA8-0x806000 (0 referências) | VERIFICADO | escrita ignorada / medidor sobrescrito / busca de referências | — |
| DWT sem contador de ciclos (NOCYCCNT); SysTick 1 MHz externo, LOAD 999 | VERIFICADO | leituras SCS 2x | — |
| Amp tocando na RAM: byte k do setor = estado + 0x10 + k (k=1 = índice do ganho, do knob) | VERIFICADO 2x (pedal, só leitura) | RAM x flash amp 0: 1 B dif. (k=1) | — |
| Editor dos amps (Nível, Drive, Limpo, Limite, Grave pré, Presença) ao vivo + gravação automática; testado com pedal falso | VERIFICADO (offline/pedal falso) | `studio.html`, `teste-gravacao.js` | teste no pedal com Gabriel |
| Painel do amp no Studio: grupo GAIN = Gain (preset) + Range (multiplicador do pré-ganho +0x118, do modelo); grupos EQ [Bass, Tone, Presence] e VOLUME [Volume, Mix, Comp], sem "Avançado" (pedido de Gabriel 2026-11-28) | VERIFICADO (navegador, sem pedal) | `studio.html` (painelAmp/knobsModelo) | teste no pedal real com Gabriel ouvindo |
| Studio: ajustes ao vivo ficavam presos atrás da gravação do setor (fila única); corrigido com prioridade por mensagem; Range +12 dB ouvido na hora por Gabriel | VERIFICADO (pedal real, registro + ouvido) | `studio.html` (xfer/adquirir/xferVivo) | Gabriel confirmar Bass/Presence de ouvido |
| Studio: amp e IR sem gravação automática; botões Salvar amp / Salvar IR; Salvar no preset grava também amp/IR pendentes; reenvio à RAM ao voltar para o amp/IR | VERIFICADO (pedal falso) | `studio.html` | Gabriel testar no pedal real |
| Studio: ajuste fino temporário de mod/delay/reverb (RAM; lista fechada P.FX); chorus/phaser identificados pela tabela de saltos em RAM 0x80C39C | VERIFICADO (código + teste-fino.js 2x + pedal falso) | `protocolo.js`, `studio.html`, `teste-fino.js` | 1º envio no pedal real com OK de Gabriel |
| Reverb: abafamento e ganho lidos com sinal (ldrsb) → limite 127; Tone do reverb (3ª etapa do filtro de saída); ajustes que o knob reescreve viraram deslocamentos reaplicados pelo Studio | VERIFICADO (desmontagem; pedal real 2x; pedal falso) | `protocolo.js`, `studio.html`, `teste-fino.js` (51 OK 2x) | Gabriel ouvir deslocamentos no pedal |
| Studio: editor da curva de distorção (formas + mistura) e do ganho por posição do knob (8 pré + 8 nível); ao vivo envia só o campo alterado | VERIFICADO (pedal falso) | `studio.html` | Gabriel ouvir no pedal real |
| Modo de gravação da ROM: pino 0x14800 = footswitch C; ligar segurando C → ROM vira disco USB VID 0x301A PID 0x6800 "SMTLINK DEVICE" (classe 8, sem mídia; comandos SCSI do fabricante 0xC0); independe da flash | VERIFICADO (código da ROM + app + descritores na ROM) | ROM `FUN_00067718`/`FUN_00068160`/`FUN_00006b00`, app `FUN_00831c9c` | observar no pedal (ligar segurando C, listar USB) com OK |
| CubeSuite atualiza achando a 1ª unidade removível e chamando rotina interna (ponteiro +0x64) com unidade + .up | VERIFICADO (decompilado) | `FUN_004870e0`, `FUN_004f2990` | localizar a rotina |
| Modo de gravação observado no pedal: ligar segurando C → disco "SMTLINK DEVICE" (VID 301A PID 2800, série 20121120222017, D: removível sem mídia); religar normal → volta ao PID 5555 e identidade igual | VERIFICADO (pedal real, só observação) | Get-PnpDevice + cube-identify -Send | — |
| Preparo da recuperação: área de dados lida 2x igual; backup em backup\pre-atualizacao-20261129; a atualização deve trocar amp 0, IR 0-7 e presets; ferramenta cube-restore-bank.ps1 (quadro = Studio) | VERIFICADO (leituras + comparação com .up) | dumps 080615/080715 | executar a gravação com OK |
| Protocolo do modo C (ROM): CDB C0 sub tam(u32) end(u32); sub = índice da tabela SPI (0 ID, 1/2 gravar página, 3 apagar 4 KB, 6/20 apagar tudo, 7 ler), 0x82 CRC-16, 9 RAM, 10 executar | VERIFICADO no código da ROM (não testado no pedal) | FUN_00006b00, tabela 0x8A0C | teste só leitura com cube-rom.ps1 |
| cube-rom.ps1: ferramenta só leitura (ID, ler, CRC) por SCSI pass-through, confere a unidade "SMTLINK DEVICE" antes; compila e recusa sem o pedal | VERIFICADO (offline) | ferramentas\cube-rom.ps1 | teste no pedal |
| Modo C lido pela ferramenta própria: configurar com C0 81 05 (clock da ROM) e depois CRC 0x4839/0x3C76 corretos; flash inteira lida 2x iguais; 0x0-0x60000 = .up (0 B), dados = backup exceto 5 B do setor 0x7D000 | VERIFICADO 2x (pedal real, só leitura) | cube-rom.ps1, backup\rom-modo-c-20261129 | implementar gravação com OK |
| cube-rom.ps1 gravar-setor: apagar (C0 03) + gravar (C0 01) + CRC (C0 82) + 2 releituras; travas: só 0x60000-0x70FFF, setor alinhado, 4096 B, frase; recusas testadas | VERIFICADO offline (+ leitura no pedal parou em "já igual") | ferramentas\cube-rom.ps1 | regravar amp 1 igual com OK |
| 1ª gravação pelo modo C: amp 1 apagado (tudo FF) e regravado igual; CRC 0x3C76 e 2 releituras = arquivo; flash inteira relida = antes (SHA 2D190CBD…) | VERIFICADO (pedal real, OK de Gabriel) | cube-rom.ps1 gravar-setor | conferir no modo normal |

- 2026-11-29 [VERIFICADO] Após a regravação do amp 1 pelo modo C (ROM), o pedal religado normal voltou ao modo normal, respondeu à identidade 0x11 e o TYPE 2 soa igual (relato de Gabriel). Ciclo completo de recuperação por setor de dados provado.
- 2026-11-29 13:11 [VERIFICADO 2x] Modo C: setor de CÓDIGO 0x50000 (vazio, zeros) apagado (0 B != FF) e regravado com o conteúdo do .up A: CRC 0xEFDF = arquivo, 2 releituras = arquivo, flash inteira relida 2x = SHA256 12C08C5B... (igual a antes). cube-rom.ps1 ganhou trava de código (-Codigo, frase 'GRAVAR CODIGO 0x...', só conteúdo de fábrica do .up A, setor 0 proibido); 7 recusas testadas 2x offline.

## 2026-11-29: CLAUDE.md refatorado
- [VERIFICADO] CLAUDE.md reorganizado para trazer só o estado atual; a versão anterior inteira está em `HISTORICO.md` e em `backup\docs\CLAUDE-antes-refatoracao-20261129.md`. Conferência por script (endereços, funções, arquivos, bytes e links do original contra o novo).
- [VERIFICADO no .up, passo de 2 B] Nenhum ponteiro para 0xC50000-0xC50FFF (setor 0x50000); o setor é todo zero.

## 2026-11-29: revalidacao da refatoracao do CLAUDE.md (2 metodos)
- Texto (original x novo) e fontes (codigo das travas, .up A/B/C, hashes dos dumps, testes offline do editor: gravacao 51 OK, protocolo OK, ajuste fino 51 OK).
- Corrigido na refatoracao: IR na RAM, mod e delay finos NAO foram testados no pedal (estavam como validados); atualizacao trocar IRs/presets voltou a ser SUPOSICAO; faixa do IR = [0x768, 0xF6C); gravacao de IR = slots 0-7 (o texto antigo dizia 1-8); restaurados a regra da confirmacao digitada, a licao do 0x24 e outras ressalvas.
