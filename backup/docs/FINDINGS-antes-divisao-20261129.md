# FINDINGS: registro das descobertas (Cube Baby)

Formato de cada item: data · rótulo; a afirmação; **Fonte**; **Estado / como validar**. Rótulos: [VERIFICADO] visto por nós; [RELATO] fonte lida, não testada por nós; [SUPOSIÇÃO] inferência.
Regra: nenhuma escrita no pedal sem pedido explícito de Gabriel (ver CLAUDE.md).

**Organização (refatorado em 2026-11-29):** por assunto; dentro de cada seção, em ordem de data. A afirmação, o rótulo e a fonte são os da data indicada; o campo "Estado" diz o que se soube depois (ou como validar, se ainda falta). Conclusões que deixaram de valer estão na seção "Conclusões superadas", com o que as substituiu. A versão anterior inteira, em ordem cronológica, está em `HISTORICO-FINDINGS.md`. Ao registrar algo novo: acrescentar o item na seção do assunto e, se ela corrige uma anterior, mover a anterior para "Conclusões superadas".

## 1. Pedal de Gabriel, identidade e backups

- **27/11** · `VERIFICADO`

  Pedal enumera como VID 0x301A PID 0x5555, USB-Audio + USB-Midi, sem disco

  - *Fonte:* Windows (Gerenciador de dispositivos), pedal de Gabriel
  - *Estado / como validar:* repetido em 29/11 depois do modo C (igual)

- **27/11** · `VERIFICADO`

  Identidade 0x11 = `SINCO-CubeBaby` + `01 13 14 15 16 17 18 19`, igual à da comunidade

  - *Fonte:* `cube-identify.ps1 -Send`
  - *Estado / como validar:* comparar com fixture 003 do cubecontrol; repetida em 29/11 (igual)

- **27/11** · `VERIFICADO`

  Backup de banco A+B+C, config @0x2100, loopback, 9 setores de IR. **Correção:** slots 0-7 têm dados, só o slot 8 (@0x71000) é zero (a nota anterior "todos zero" estava errada)

  - *Fonte:* `ferramentas\cube-backup.ps1`, `backup\20261127-185728\MANIFEST.txt`; contagem de bytes não zero
  - *Estado / como validar:* SHA256 no MANIFEST

- **27/11** · `VERIFICADO`

  2ª (20:29) e 3ª (20:30) leituras idênticas entre si nos 14 arquivos. Em relação à 1ª (18:57) só o banco A+B+C mudou; config, identidade, live, loopback e 9 IR iguais

  - *Fonte:* `backup\20261127-202940`, `backup\20261127-203009`, comparação de SHA256
  - *Estado / como validar:* causa da mudança do banco: reset de fábrica no CubeSuite (seção 5)

- **27/11** · `VERIFICADO`

  Config @0x2100 difere em 2 bytes (0x4e3e aqui, 0x4f06 na comunidade)

  - *Fonte:* backup versus fixture
  - *Estado / como validar:* comparar com outros pedais (S14); provável identificador de compilação (SUPOSIÇÃO)

- **28/11** · `VERIFICADO`

  Pedal roda este .up (config 0x2100 e identidade = constantes do .up)

  - *Fonte:* backup vs .up 0x48808/0x48824
  - *Estado / como validar:* comparação do código por leitura mem 4 feita (abaixo). Config e identidade são iguais em A, B e C: não distinguem a variante (seção 2)

- **28/11** · `VERIFICADO`

  Pedal = .up em todo o código e amps (0 bytes diferentes em 0x100-0x69100); diferenças só em IR e dados

  - *Fonte:* `Cmp4.java`
  - *Estado / como validar:* 3 dumps idênticos (seção 12)

## 2. Arquivo .up e firmwares A, B e C

- **27/11** · `VERIFICADO`

  0xACDE não é soma simples de bytes nem de palavras de 16 bits

  - *Fonte:* cálculo
  - *Estado / como validar:* resolvido: é CRC-16 (linha abaixo)

- **27/11** · `VERIFICADO (evidência forte, não prova)`

  0xACDE = CRC-16/CCITT-FALSE de [0x100, fim)

  - *Fonte:* `Crc.java`, `Crc2.java`
  - *Estado / como validar:* confirmado em 3 arquivos (A, B, C), 28/11

- **27/11** · `VERIFICADO (zeros) / SUPOSIÇÃO (livre)`

  ~68 KB livres em 0x4EFBC-0x60100 e ~43 KB em 0x70908-0x7B100

  - *Fonte:* `Free.java`
  - *Estado / como validar:* confirmar o que o bootloader grava; zeros reconferidos em 29/11

- **27/11** · `SUPOSIÇÃO`

  Patch binário do .up é o caminho realista; reescrita total é inviável sem SDK/ROM

  - *Estado / como validar:* continua o plano (CLAUDE.md, "Firmware novo")

- **28/11** · `VERIFICADO`

  Zip de Gabriel "10. Firmwares 7.6.22 (A, B and C)" (SHA256 9B12F474…): A, B, C .up + PDF da fabricante. Extraído em `firmwares-zip-20261128\`

  - *Fonte:* hashes; A = D99A9BC4… = .up do CubeSuite e do pedal
  - *Estado / como validar:* `Get-FileHash`

- **28/11** · `VERIFICADO (3 arquivos)`

  B e C: mesmo formato (CONFIG, 9, tamanho 0x7B218); CRC-16/CCITT-FALSE confere nos 3 (0xACDE, 0xC873, 0x97D1)

  - *Fonte:* `UpChk.java` (scratch)
  - *Estado / como validar:* recalculado em 29/11 (igual)

- **28/11** · `VERIFICADO`

  A x B: 56.467 B diferentes; A x C: 61.496 B; só em código (RAM1 direto/cifrado, RAM2, flash) e config 0x2100-0x21FF (C). **Amps, IRs e dados (0x60100-fim) idênticos nos 3**; tabela de tone igual, só deslocada (0x489C0 / 0x48974 / 0x48C08)

  - *Fonte:* `UpDiff.java`, `UpStr.java`
  - *Estado / como validar:* rodar de novo

- **28/11** · `RELATO (PDF da fabricante no zip)`

  A/B/C = firmwares para hardwares diferentes (troca de chip por falta no mercado); gravar o errado deixa o pedal anormal, e a correção é gravar outro dos 3 até funcionar

  - *Fonte:* CUBE_BABY.pdf
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO`

  CORREÇÃO: a constante de config (`01 00 00 00 3e 4e …`) e a identidade são IGUAIS em A, B e C: não distinguem a variante. A prova de que o pedal roda A são os 3 dumps do código (0 B dif. de A; B e C diferem em dezenas de milhares de bytes)

  - *Fonte:* dumps 0737/0748/0757 x A/B/C
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO 2x`

  Seção cifrada (arquivo 0x5200-0x9200) = XOR com sequência fixa por posição (mesma em A e C); B guarda a seção EM CLARO. Sequência = A cifrado XOR RAM1 lida do pedal; C decifrado igual pelas 2 leituras de RAM1

  - *Fonte:* `Cifra.java`, `MkRam1.java`
  - *Estado / como validar:* rodar de novo

- **28/11** · `VERIFICADO 3x (A, B, C)`

  Campo TB20 0x2214 = CRC-16/CCITT-FALSE do arquivo 0x4200-0x5200 (seção 0x806000)

  - *Fonte:* `SecCrc` (scratch)
  - *Estado / como validar:* recalculado em 29/11 no A (0x57D2)

- **28/11** · `VERIFICADO 2x (assinaturas de função + diferença de bytes concentrada em RAM2)`

  B x A: mudam efeitos/controle (amp, mod, delay, reverb, cab, nó 0x17, aplicar preset, LEDs, salvar preset): B acrescenta rampas lineares de entrada/saída (anti-clique) ao ligar/desligar cada efeito e muda a lógica dos LEDs (sem o aviso "knob alcançou o valor salvo")

  - *Fonte:* `sig_*.tsv`, `dec_A/B.c`
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO (decompilador)`

  C x A: efeitos iguais; muda o gerenciamento de energia (FUN_00c262da e vizinhas, pmu_isr_bh, periférico 0x40085000): C tem um modo novo, escolhido por um flag, com outra tabela de tensões dos reguladores (2,7-3,3 V em passos fixos; 0,95 V + 50 mV)

  - *Fonte:* `dec_C.c`
  - *Estado / como validar:* ler o flag

- **28/11** · `SUPOSIÇÃO`

  B = chip sem decifrador da seção / C = revisão do chip com outro regulador interno

  - *Fonte:* coerente com o PDF ("chip fora de produção")
  - *Estado / como validar:* —

## 3. Mapa de memória, código e decompilação

- **27/11** · `VERIFICADO`

  Código é Thumb-2 com FPU de precisão simples, núcleo Cortex-M

  - *Fonte:* padrões `70 47`, ~1000 destinos de BL, instruções VFP, 439 cargas de 0x40000000 e 37 de 0xE000xxxx
  - *Estado / como validar:* Ghidra

- **27/11** · `VERIFICADO`

  **Base de carga = 0xBFFF00** (deslocamento 0x100 = endereço 0xC00000)

  - *Fonte:* 66 ponteiros ímpares em PUSH (bases vizinhas 1 a 4); 11 ponteiros exatos em textos (vizinhas 0 a 1); Ghidra: 6 textos referenciados
  - *Estado / como validar:* `ferramentas\analise\Val.java` e `gh1.bat 0xbfff00`. Vale para a parte que roda na flash; trechos do arquivo rodam na RAM (linhas de 28/11)

- **27/11** · `VERIFICADO`

  Bases 0x800000, 0x826200 e 0x0 não se confirmam (0 a 1 textos referenciados)

  - *Fonte:* Ghidra, `CubeReport.java`
  - *Estado / como validar:* idem

- **27/11** · `VERIFICADO`

  RAM em 0x00800000-0x00840000, flash em 0xC00000+, periféricos em 0x40000000, SCS em 0xE000xxxx

  - *Fonte:* 3570 `ldr` literais (`Lit.java`, `Lit2.java`)
  - *Estado / como validar:* Ghidra. A RAM real termina perto de 0x838000 (0x83A000 não é RAM, seção 8)

- **27/11** · `VERIFICADO`

  Flash >= 512 KB (0x7C000-0x7F000 = FF)

  - *Fonte:* dump
  - *Estado / como validar:* flash inteira de 512 KB lida pelo modo C em 29/11

- **27/11** · `VERIFICADO`

  Cadeia de módulos com manipuladores por comando (0x1000 aplicar, 0x1001 reiniciar...) e 9 funções de envio na tabela 0xC4C430

  - *Fonte:* `decompilado-completo-20261127.c`

- **27/11** · `VERIFICADO (leitura)`

  FUN_00c3c4fc = EQ de 10 bandas (ganho int8, freq int16, Q = f/raiz 2, biquad 5 floats/banda)

  - *Fonte:* idem
  - *Estado / como validar:* nomeada `eq10_calcular_biquads` na v6

- **27/11** · `VERIFICADO`

  Tabelas e funções usadas por esse EQ (0x6731C, 0x67330, 0x5D068, 0x5F9F0, 0x68C24) não estão no .up nem aparecem como código no SysEx mem0

  - *Fonte:* `Fq.java`, `Eq2.java`, `cube-read.ps1`
  - *Estado / como validar:* estão na ROM do chip, lida em 28/11 (0x68C24 = memset)

- **27/11** · `VERIFICADO (leitura)`

  0x806138/0x8060BC = registradores de energia (PMU), não parâmetros

  - *Fonte:* FUN_00c262da

- **27/11** · `VERIFICADO (leitura do decompilado) / SUPOSIÇÃO (nome)`

  FUN_00c0d8f4 = afinador

  - *Fonte:* `dsp-decompilado-20261127.txt`
  - *Estado / como validar:* endereço lido com a base antiga; o real é 0x833BF4 (`afinador_achar_nota` na v6)

- **27/11** · `VERIFICADO (leitura) / SUPOSIÇÃO (qual efeito)`

  FUN_00c0cf28/00c0cff4/00c0c184 = modulação/atraso (linhas de 900 e 16384 amostras)

  - *Fonte:* idem
  - *Estado / como validar:* endereços reais 0x833228, 0x8332F4 (modulação) e 0x832484 (`delay_mod_processar`)

- **27/11** · `VERIFICADO (leitura) / SUPOSIÇÃO (gate ou compressor)`

  FUN_00c47670 = dinâmica (gate/compressor)

  - *Fonte:* idem
  - *Estado / como validar:* endereço na flash, correto

- **27/11** · `VERIFICADO`

  Pico de FPU em 0xC0C300 NÃO é o amp

  - *Fonte:* idem

- **27/11 22:05** · `VERIFICADO`

  Primitivas de flash em RAM: ler 0x804030, gravar 0x804092, apagar 0x8040DA; e 0xBDDD92/0xBDDDDA

  - *Fonte:* decompilado
  - *Estado / como validar:* as 3 primeiras confirmadas com a RAM lida; 0xBDDD92/0xBDDDDA caem na faixa que a v5 mostrou ser falso positivo (SUPOSIÇÃO)

- **27/11 22:05** · `VERIFICADO (existe a comparação) / SUPOSIÇÃO (valor do piso)`

  Gravadores do app têm piso de endereço (não gravam no código)

  - *Fonte:* FUN_00c2023c, c202c0, c23818
  - *Estado / como validar:* ler as constantes (o piso do SysEx, >= 0x60000, está confirmado: seção 4)

- **28/11** · `VERIFICADO`

  Arquivo 0x2200-0xA200 roda em RAM 0x804000-0x80C000

  - *Fonte:* `Ovl3.java`, `Ovl4.java`, `Ovl5.java`
  - *Estado / como validar:* refinado com a RAM lida (linhas abaixo): 0x2200-0x2230 = cabeçalho TB20 não carregado; 0x5200-0x9200 cifrado

- **28/11** · `VERIFICADO (base)`

  Arquivo 0xA200-0x12100 roda em RAM 0x830400+ (limite superior aproximado)

  - *Fonte:* `Ovl6.java`, `Ovl7.java`
  - *Estado / como validar:* confirmado pela RAM lida (0x830C00-0x834000 = arquivo)

- **28/11 08:40** · `VERIFICADO`

  ROM 0x0-0xDF732: 163 funções / 942 chamadas fora do .up; biblioteca 0xB0xxxx: 14

  - *Fonte:* `Miss.java`
  - *Estado / como validar:* ROM lida (940/942 cobertas); a "biblioteca 0xB0xxxx" eram falsos positivos

- **28/11 08:40** · `VERIFICADO`

  Arquivo 0x5200-0x9200 (16 KB, RAM 0x807000-0x80B000) cifrado/comprimido (entropia 7,8)

  - *Fonte:* `Ent.java`, `Slice.java`
  - *Estado / como validar:* é cifrado (XOR, seção 2); lido decifrado na RAM

- **28/11 08:40** · `VERIFICADO`

  CORREÇÃO: funções do Ghidra em 0x807000-0x80B000 eram lixo

  - *Fonte:* idem

- **28/11 08:40** · `VERIFICADO (bytes) / SUPOSIÇÃO (função)`

  Cabeçalho "TB20" em RAM 0x804000

  - *Fonte:* .up 0x2200
  - *Estado / como validar:* não é carregado na RAM (0x804000 lido = zeros); descreve as seções 0x806000 e 0x807000 (CRC 0x57D2 conferido)

- **28/11 08:35** · `VERIFICADO 2x`

  RAM1 lida 2x idêntica; código direto = arquivo; 0x807000-0x80B000 decifrado

  - *Fonte:* `RamCmp.java`, dumps 082838/082908

- **28/11 08:35** · `VERIFICADO 2x`

  RAM2 código 0x830C00-0x834000 = arquivo em 2 leituras

  - *Fonte:* dumps 082853/082923

- **28/11 08:35** · `VERIFICADO`

  CORREÇÃO: RAM 0x830400-0x830C00 é buffer em funcionamento; "tabela LFO 0x830790" não existe na RAM

  - *Fonte:* idem

- **28/11 08:35** · `VERIFICADO`

  Decompilação v3: 1409 funções, 0 falhas

  - *Fonte:* `decompilado-v3-com-secao-decifrada-20261128.c`
  - *Estado / como validar:* substituída pela v6

- **28/11 08:35** · `VERIFICADO 2x (código + dados)`

  Biquad 5 coef. (y=b0x+b1x1+b2x2-a1y1-a2y2) e decimação 7 floats/etapa

  - *Fonte:* FUN_0080a5ce, FUN_0080a59c

- **28/11 09:10** · `VERIFICADO 2x`

  ROM 0x0-0x70000 lida 2x idêntica (cada bloco de 64 KB 2x); conteúdo até 0x68DC0

  - *Fonte:* `backup\rom`
  - *Estado / como validar:* hashes reconferidos em 29/11

- **28/11 09:10** · `VERIFICADO`

  Tabela de vetores do Cortex-M na ROM: SP 0x806000, Reset 0x41

  - *Fonte:* ROM 0x0

- **28/11 09:10** · `VERIFICADO`

  940/942 chamadas à ROM cobertas

  - *Fonte:* `Hi.java`

- **28/11 09:10** · `VERIFICADO 2x`

  Arquivo 0x410-0x2100 roda em RAM 0x810000 (cabeçalho HLKJ + 74 x 8 chamadas)

  - *Fonte:* `Early.java`, cabeçalho

- **28/11 09:10** · `VERIFICADO`

  CORREÇÃO: não há biblioteca 0xB0xxxx faltando (eram falsos positivos)

  - *Fonte:* decompilado v4/v5

- **28/11 09:10** · `VERIFICADO`

  Decompilação v5: 2799 funções, 0 falhas, 2 erros

  - *Fonte:* `decompilado-v5-completo-20261128.c`
  - *Estado / como validar:* substituída pela v6

- **28/11 09:10** · `VERIFICADO`

  Decompilação v6: 2819 funções, 0 falhas, 2 erros; 34 funções validadas nomeadas

  - *Fonte:* `decompilado-v6-nomeado-20261128.c`
  - *Estado / como validar:* **versão a usar**

- **28/11 09:10** · `VERIFICADO (ausência) / SUPOSIÇÃO (carregado no boot)`

  6 chamadas para RAM 0x811DDC-0x814690 sem código em nenhum arquivo

  - *Fonte:* `Mid.java`
  - *Estado / como validar:* explicado: são para `sl_update_root.bin` carregado pelo boot (seção 9). A RAM 0x811CF0-0x815000 lida 2x é buffer (diferem)

- **28/11** · `VERIFICADO`

  FUN_0083568e = tarefa "tuner" (afinador), criada por FUN_00c4d748

  - *Fonte:* decompilado v2, nome em 0xC492D0

- **28/11 08:00** · `VERIFICADO (mudança) / SUPOSIÇÃO (firmware salva estado ao religar)`

  Setor 0x7D030-0x7D03C mudou 5 bytes entre 27/11 22:29 e hoje, sem escrita nossa

  - *Fonte:* `Y.java`
  - *Estado / como validar:* repetiu-se em 29/11 (5 B e 4 B nas leituras do modo C)

## 4. SysEx do modo normal

- **27/11** · `VERIFICADO`

  Mensagem 0x12 do CubeSuite não foi enviada por nós

  - *Fonte:* bloqueio do modo automático
  - *Estado / como validar:* só com OK de Gabriel; o tratador responde uma constante (`01 00 00 00 00 00`)

- **27/11** · `VERIFICADO`

  mem0 0x6731C/0x67330 = float, igual ao .up +0x100

  - *Fonte:* leitura SysEx

- **27/11 21:42** · `VERIFICADO`

  Dump 0x0-0x80000 lido sem erros (524.288 B)

  - *Fonte:* `backup\flash-dump-20261127-214232`
  - *Estado / como validar:* SHA256.txt

- **27/11 21:42** · `VERIFICADO`

  Região de código (0x0-0x5FFFF) não é legível: devolve preenchimento gerado

  - *Fonte:* `Low.java`, `Cmp.java`
  - *Estado / como validar:* o "preenchimento" é lixo instável do buffer (linhas abaixo)

- **27/11 22:40** · `VERIFICADO`

  Checksum SysEx = ~soma8

  - *Fonte:* FUN_005037c0
  - *Estado / como validar:* usado em todas as nossas ferramentas

- **27/11 22:35** · `VERIFICADO`

  A região 0x0-0x5FFFF devolve conteúdo instável (172.039 bytes diferem entre dumps), não é código nem preenchimento fixo

  - *Fonte:* `Dif.java`

- **27/11 22:35** · `SUPOSIÇÃO`

  Causa do conteúdo instável: buffer de resposta não preenchido

  - *Estado / como validar:* confirmado no código do tratador (28/11): abaixo de 0x60000 a leitura mem 0 não preenche a resposta

- **28/11** · `VERIFICADO`

  Tratador SysEx FUN_00c49cb8: escrita/apagamento/leitura de flash só >= 0x60000; mem 4 sem limite; 0x24 desconhecido (não faz nada)

  - *Fonte:* decompilado v2; resposta do pedal ao 0x24 = constante .up 0x4881c
  - *Estado / como validar:* nomeado `sysex_tratador` na v6

- **28/11** · `VERIFICADO (2026-11-28, com OK de Gabriel, pedal em LIVE)`

  **Leitura mem 4 alcança o código**: 0x23, mem 4, offset 0x003CC0A0 (= 0xC00700), 16 B devolveu `70 47 00 bf 78 01 80 00 60 15 80 00 84 01 80 00`, idêntico ao .up desl. 0x800; pedal continuou respondendo (identidade OK)

  - *Fonte:* `cube-read.ps1 -Mem 4`
  - *Estado / como validar:* dump completo feito (linha abaixo)

- **28/11** · `VERIFICADO`

  Dump completo 0xC00000-0xC7B218 via mem 4 (504.344 B, 0 erros)

  - *Fonte:* `backup\flash-dump-20261128-073728`
  - *Estado / como validar:* 3 dumps idênticos (seção 12)

- **28/11 08:00** · `VERIFICADO 2x`

  Limite >= 0x60000 para apagar/gravar/ler flash confirmado nas instruções de máquina

  - *Fonte:* `instrucoes-tratador-sysex-c49cb8.txt`

- **28/11 08:00** · `VERIFICADO`

  Gravação mem 0 não tem teto; mem 4 não tem limite

  - *Fonte:* idem
  - *Estado / como validar:* regra: nunca gravar mem 0 acima de 0x7FFFF

### Opcode 0x24 (proibido; só registro)

- **27/11 22:40** · `VERIFICADO (no código do CubeSuite)`

  0x24 = soma16 de uma região (pedido mem+end+tam; resposta mem+end+tam3+soma16)

  - *Fonte:* FUN_00503550, FUN_00503810, FUN_00502560
  - *Estado / como validar:* o firmware do pedal, no modo normal, não trata o 0x24 (28/11); provável outro modo/produto (SUPOSIÇÃO)

- **27/11 22:40** · `SUPOSIÇÃO forte (tamanhos batem)`

  "Mystery1/2" do cuvave-midi = soma da flag do IR (1 B) e do IR ao vivo (2052 B)

  - *Fonte:* parser.rs

- **27/11 22:40** · `VERIFICADO (cálculo)`

  Somas esperadas: teste A 0x07FC; bloco de código 0x4000 = 0x440D

  - *Fonte:* `somas16-up-por-bloco.txt`
  - *Estado / como validar:* o teste B nunca foi enviado e não deve ser

- **27/11 22:35** · `VERIFICADO`

  O pedal responde ACK (conteúdo 01) ao 0x24 de teste A; não devolve soma

  - *Fonte:* `cube-sum.ps1 -Send`, resposta `F0 00 32 01 08 00 00 40 00 7E 01 F7`
  - *Estado / como validar:* essa resposta é a de comando desconhecido (constante do .up, 28/11)

- **27/11 22:35** · `VERIFICADO`

  Dois envios de 0x24 foram feitos (mesmo quadro); estado do banco igual após o 1º

  - *Fonte:* backups 210033 vs 222845
  - *Estado / como validar:* dump completo posterior (linha abaixo)

- **27/11 22:35** · `VERIFICADO`

  Dois envios de 0x24: dump completo antes/depois idêntico em 0x60000-0x80000 (0 bytes); banco/config/live iguais

  - *Fonte:* `Dif.java`, dumps 214232 e 222922

- **28/11** · `VERIFICADO`

  CORREÇÃO 27/11: o 0x24 enviado não escreveu nada

  - *Fonte:* idem
  - *Estado / como validar:* 0x24 proibido (CLAUDE.md, limites de escrita)

## 5. Presets

- **27/11** · `VERIFICADO`

  Banco 1ª leitura: `01 03 0f 00 01 3b 00 00 08 01 01 00 01 00 00 00 / 05 03 09 00 28 2d 10 24 06 02 01 01 01 00 00 00 / 06 07 09 00 11 1a 10 00 06 02 01 00 01 00 00 00`; banco atual: `07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00 / 04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00 / 01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00`

  - *Fonte:* backups
  - *Estado / como validar:* "atual" = 27/11 20:29. A 1ª leitura = presets personalizados de Gabriel; a segunda = padrão de fábrica (reset no CubeSuite, linhas abaixo)

- **27/11** · `RELATO`

  Layout do preset do cubecontrol (type, gain, tone, reverb, feedback, volume, time, mix, modulation, cabinet, 3 chaves de seção)

  - *Fonte:* cubecontrol `preset.ts`/`live.ts`, lido por subagente
  - *Estado / como validar:* confirmado pelo código (`preset_aplicar_no_dsp`) e por leitura/escrita no pedal (28/11)

- **27/11** · `VERIFICADO`

  Os 6 presets lidos respeitam todos os limites do mapa cubecontrol; o mapa do editor AC é violado em 5 de 6

  - *Fonte:* `Dec.java` sobre `backup\20261127-185728` e `backup\20261127-203009`

- **27/11** · `VERIFICADO (mudança) / SUPOSIÇÃO (causa)`

  Os 3 presets mudaram inteiros (amp, cab, volume...) entre 18:57 e 20:29, com Gabriel negando ter mexido; sem escrita nossa

  - *Fonte:* backups
  - *Estado / como validar:* causa: reset de fábrica (linha de 21:42)

- **27/11** · `VERIFICADO`

  Bloco ao vivo 0x80000000 = zeros nas 3 leituras

  - *Fonte:* backups
  - *Estado / como validar:* explicado em 28/11: a leitura mem 5 não mascara o bit 31 e lê outro lugar

- **27/11** · `VERIFICADO`

  Teste 1: releitura sem tocar no pedal (20:42) idêntica à de 20:30 (banco, config, identidade, live, loopback)

  - *Fonte:* `backup\20261127-204236` vs `20261127-203009`, SHA256
  - *Estado / como validar:* feito o teste 2 (linha abaixo)

- **27/11** · `VERIFICADO`

  Teste 2: girar o ganho não altera banco nem bloco ao vivo (20:58, `backup\20261127-205814` vs `20261127-204236`)

  - *Fonte:* SHA256
  - *Estado / como validar:* explicado em 28/11: os knobs mudam só a RAM (0x80CB98 → 0x80CB74)

- **27/11** · `VERIFICADO (knob não altera) / SUPOSIÇÃO (causa real desconhecida)`

  Esbarrão em knob NÃO explica a mudança dos 3 presets; banco = presets salvos

  - *Fonte:* testes 1 e 2
  - *Estado / como validar:* causa real achada: reset de fábrica

- **27/11** · `VERIFICADO`

  Ganho girado em PRESET (20:58) e depois em LIVE com amp ativado (21:00): banco, live, config e loopback idênticos nas duas releituras

  - *Fonte:* `backup\20261127-205814`, `20261127-205922`, `20261127-210033`
  - *Estado / como validar:* explicado em 28/11: os knobs mudam só a RAM (0x80CB98 → 0x80CB74)

- **27/11 21:42** · `VERIFICADO`

  Presets em registros de 64 B no setor 0x72000, marca 0x12345678

  - *Fonte:* `Find.java`, `Log.java`

- **27/11 21:42** · `VERIFICADO`

  26 registros, 22 bancos distintos; banco das 20:29 = registro 0 = 3 = 25 (último)

  - *Fonte:* `Log.java`

- **27/11 21:42** · `SUPOSIÇÃO, depois RELATO (Gabriel confirmou)`

  O registro 25 é restauração de fábrica. Causa: Gabriel clicou em "reset de fábrica" no CubeSuite

  - *Fonte:* repetição do banco #1; Gabriel
  - *Estado / como validar:* —

- **27/11 21:42** · `VERIFICADO (conteúdo) + RELATO (origem)`

  Banco #1 = padrão de fábrica do Cube Baby normal

  - *Fonte:* log do setor 0x72000
  - *Estado / como validar:* também está no .up (desl. 0x48E88, 29/11)

- **27/11 22:05** · `VERIFICADO`

  Salvar preset: registro de 64 B em 0x72000+idx*0x40, marca 0x12345678 em +0x3C, apaga o setor ao encher (64 registros)

  - *Fonte:* FUN_00c49f1c, FUN_00c0b50c

- **28/11** · `VERIFICADO`

  Mapeamento preset->DSP (FUN_00831e9c): delay 2400+450*t amostras, fb e mix /128, tone = 16 conjuntos de 56 B em 0xC488C0

  - *Fonte:* decompilado v2
  - *Estado / como validar:* nomeado `preset_aplicar_no_dsp` na v6

- **28/11** · `SUPOSIÇÃO forte`

  FUN_008319cc controla os LEDs

  - *Fonte:* máscara de 16 bits por seção
  - *Estado / como validar:* nomeada `leds_atualizar` na v6

- **28/11** · `VERIFICADO (decompilado + constantes do .up)`

  Banco de presets na RAM 0x80CBB8; escrita mem 5 = memcpy sem limite; bit 31 = 0 salva registro no setor 0x72000, bit 31 = 1 só RAM (ao vivo); leitura mem 5 sem máscara (explica zeros em 0x80000000)

  - *Fonte:* sysex_tratador, FUN_00832458, FUN_0083244c, FUN_0083180c
  - *Estado / como validar:* testado no pedal (linhas abaixo)

- **28/11 16:28** · `VERIFICADO (Gabriel ouviu + releitura)`

  Ajuste ao vivo (mem 5 @0x80000000+campo) muda o som NA HORA; a leitura mem 5 @0 mostra a mudança

  - *Fonte:* Studio no pedal real, 2026-11-28 16:28
  - *Estado / como validar:* —

- **28/11 16:33** · `VERIFICADO (RAM 2x + flash)`

  Salvar presets (mem 5 @0, 48 B) grava registro novo no setor 0x72000 igual ao banco (registro 26)

  - *Fonte:* Studio no pedal real, 2026-11-28 16:33
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO (Gabriel ouviu no pedal)`

  Modulação (byte 8): intensidade cresce com a distância do meio (0 = chorus mais forte, 15 = phaser mais forte)

  - *Fonte:* Studio ao vivo, 2026-11-28
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO (código + leitura 2x + Gabriel confirmou LIVE)`

  RAM de estado: 0x80CB12 preset ativo, 0x80CB13 modo (0 LIVE, 1 PRESET), 0x80CB74 preset aplicado no LIVE, 0x80CB98 knobs, 0x80CB84 mult. de volume, 0x80CBB4 contador do log

  - *Fonte:* controle_laco_live_preset; backup de leitura 2026-11-28
  - *Estado / como validar:* PRESET confirmado (linha abaixo)

- **28/11** · `VERIFICADO (código + leitura 2x com Gabriel em PRESET B, tudo em 100%)`

  0x80CB04+5 = knob físico de volume (master, 0-127); no PRESET o volume final = preset/128 × 1,4 × master/128 × 1,4 (0x80CB84 = 1,378 com master 126); modo PRESET = 0x80CB13 = 1 com índice em 0x80CB12

  - *Fonte:* Studio no pedal real, 2026-11-28
  - *Estado / como validar:* —

- **28/11 17:36** · `VERIFICADO (RAM + ouvido)`

  Edição no LIVE por escrita mem 4 em 0x80CB74+campo muda o som na hora (reverb 0 → 8: ACK, releitura = 8, Gabriel ouviu)

  - *Fonte:* Studio v3 no pedal real, 2026-11-28 17:36
  - *Estado / como validar:* —

## 6. Amps

- **28/11** · `VERIFICADO`

  9 amps = blocos em flash 0x60000 + n*0x1000, lidos 0x62B B a partir de +1 (FUN_00831504); IR em 0x69000 + n*0x1000 (FUN_00831528)

  - *Fonte:* decompilado v2
  - *Estado / como validar:* nomeadas `amp_carregar_bloco_flash` e `ir_carregar_slot_flash` na v6

- **28/11** · `VERIFICADO`

  CORREÇÃO 27/11: amps NÃO estão na ROM

  - *Fonte:* idem

- **28/11** · `VERIFICADO`

  "Amp 0 diferente" era artefato da leitura mem 0 (bloco começando antes de 0x60000)

  - *Fonte:* `X.java`

- **28/11 08:05** · `VERIFICADO 2x (.up e cópia do pedal)`

  Curva do amp começa em +0x11C (valor 0) nos 9 amps

  - *Fonte:* `AmpRun.java`

- **28/11 08:05** · `VERIFICADO (reprovação)`

  CORREÇÃO: curva não é sempre 256 pontos crescentes; pré-ganho/compensação por posição não são regulares em todos os amps

  - *Fonte:* `AmpChk.java`
  - *Estado / como validar:* formato lido no código (linha abaixo)

- **28/11 08:30** · `VERIFICADO 2x (código + dados)`

  FUN_008328f0 = processador do amp (pré-ganho por knob, filtro 10 biquads, curva 256 pts com interpolação, filtro 10 biquads, saída, decimação, mistura, clipper suave; sobreamostragem 2x)

  - *Fonte:* decompilado v2, `AmpVal.java`
  - *Estado / como validar:* nomeado `amp_processar` na v6

- **28/11 08:30** · `VERIFICADO 2x (90/90 estáveis; deslocado 25/81 e 9/81)`

  Layout dos filtros 10x5 floats em +0x50 e +0x51C

  - *Fonte:* `Biq.java` em .up e cópia do pedal

- **28/11 08:30** · `VERIFICADO 2x`

  Curva: escala 256, ponto 0 = 0, ponto 255 (+0x518) ~1 nos 9 amps

  - *Fonte:* código + dados

- **28/11 08:30** · `VERIFICADO 2x`

  Limite automático (+0x4C) = 0 nos 9 amps

  - *Fonte:* dados (.up e pedal)

- **28/11 08:30** · `VERIFICADO 2x`

  Decimação: 2 etapas de 7 floats (passo 28 B) em +0x5E8..+0x61F, 18/18 estáveis em .up e pedal

  - *Fonte:* `Dec3.java`

- **28/11 08:30** · `VERIFICADO`

  CORREÇÃO: "amp 1 decimação fora" era leitura com passo errado

  - *Fonte:* idem

- **28/11 08:30** · `VERIFICADO 2x`

  Simulador do amp (AmpSim.java): fórmula x impulso 0,0000 dB nos 9 amps; .up = pedal

  - *Fonte:* `AmpSim.java`
  - *Estado / como validar:* comparar com o som real do pedal

- **28/11 08:30** · `VERIFICADO`

  Curva do amp é espelhada no código (simétrica)

  - *Fonte:* FUN_008327c8
  - *Estado / como validar:* distorção assimétrica só com firmware novo

- **28/11 08:30** · `VERIFICADO`

  Pré-ganho efetivo por amp (amp7 até 500x; amps 0/1 limpos; 6/8 fase invertida)

  - *Fonte:* `AmpSim.java`
  - *Estado / como validar:* valores reconferidos no .up em 29/11

- **28/11** · `VERIFICADO`

  O amp é lido da flash sem checksum e recarregado quando o amp escolhido muda

  - *Fonte:* `amp_carregar_bloco_flash` / `preset_aplicar_no_dsp` (v6)
  - *Estado / como validar:* confirmado na fase 4

- **28/11** · `VERIFICADO 2x (2 fontes)`

  Amp 3 do .up = amp 3 do dump do pedal

  - *Fonte:* `ferramentas\gravacao-teste`

- **28/11** · `VERIFICADO`

  Teste: +0x5E4 x 0,25 (-12,04 dB) muda 1 byte (+0x5E7 3C->3B)

  - *Fonte:* idem

- **28/11** · `RELATO + SUPOSIÇÃO`

  Nomes e ordem dos 9 amps (US Gold 50 B ... Gas Station Clean) e os amps reais (Friedman, Marshall, Mesa Mark III, Koch Powertone, Mesa JP-2C, Diezel Hagen)

  - *Fonte:* manual Sinco (manuals.plus), anúncios LEKATO, lista Micro Preamp da Mooer
  - *Estado / como validar:* ouvir cada posição do seletor; comparar ganhos do firmware

- **28/11** · `VERIFICADO 2x`

  Fase 4: gravar setor por SysEx (0x21 + 0x22, mem 0) funciona; amp 3 -12 dB gravado e restaurado, cada etapa relida 2x = arquivo; área de amps/IRs final = referência 080038 (2 leituras, 0 B dif.)

  - *Fonte:* `cube-write-sector.ps1`, `backup\gravacoes\20261128-1551..1556`, dumps 155625/155659
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO (ouvido por Gabriel)`

  O pedal relê o amp da flash ao trocar de amp; 4ª posição do seletor = amp 3

  - *Fonte:* teste da fase 4
  - *Estado / como validar:* testar outras posições

- **28/11** · `VERIFICADO 2x (pedal, só leitura)`

  Amp tocando na RAM: byte k do setor = estado + 0x10 + k (k=1 = índice do ganho, do knob)

  - *Fonte:* RAM x flash amp 0: 1 B dif. (k=1)
  - *Estado / como validar:* —

## 7. Cadeia de áudio, DSP, IR e efeitos

- **27/11** · `VERIFICADO`

  Formato do IR no .up: u32 1 + float ganho + 512 float32, 8 blocos em 0xC69000...0xC70000

  - *Fonte:* `Fl.java` (amostras múltiplas de 2^-15)
  - *Estado / como validar:* comparar com um IR exportado pelo CubeSuite

- **27/11** · `SUPOSIÇÃO`

  Esses 8 blocos são as cabines de fábrica

  - *Estado / como validar:* ouvir/exportar (exige escrita: pedir OK); iguais nos firmwares A, B e C

- **27/11** · `VERIFICADO`

  IR do pedal têm o mesmo formato do .up (flag + ganho + float), mas conteúdo diferente (3700-4040 bytes por slot); slots 3-5 flag 1, ganho 0,66-0,70; slots 0-2, 6, 7 flag 0, ganho 0,5/0,49

  - *Fonte:* `cmp` entre backup e .up
  - *Estado / como validar:* decidido: o .up é a imagem atual (dumps); os IRs do pedal são de Gabriel

- **28/11** · `VERIFICADO`

  Estado do DSP em 0x834660 (amp 0x10, mod 0x63C, delay 0x694, reverb 0x6E0, cab 0x764, volume 0xF6C)

  - *Fonte:* FUN_00831e9c, FUN_008319cc

- **28/11 08:30** · `VERIFICADO (ausência, 4 métodos) / SUPOSIÇÃO (onde está)`

  Amp e delay não são referenciados no .up; ordem da cadeia fica fora do arquivo

  - *Fonte:* `Any.java`, `Adr.java`, `MovW.java`, `Ptr2.java`
  - *Estado / como validar:* a cadeia foi achada pelos nós de áudio (linha abaixo); só a ordem entre os 2 nós segue em aberto

- **28/11** · `VERIFICADO`

  Bloco de IR na flash = 2056 B (flag 4 + ganho 4 + 512 floats), não 2052

  - *Fonte:* 8 slots do .up (zeros depois do byte 2056) + `ir_carregar_slot_flash` lê 0x807 B de +1
  - *Estado / como validar:* `teste-protocolo.js`

- **28/11** · `VERIFICADO (decompilador + instruções)`

  Cadeia de áudio: nó 0x17 = passa-alta + amp + tone; nó 0x13 = modulação → delay → reverb → cab/IR → volume → limite

  - *Fonte:* FUN_00c49934, FUN_00832c10, FUN_00832d24
  - *Estado / como validar:* `ins-cadeia-audio-20261128.txt`

- **28/11** · `VERIFICADO`

  Tone = 2 biquads depois do amp (taxa base), tabela 0xC488C0

  - *Fonte:* amp_processar 0x832A64 (coef. em 0x8173C8, escritos por preset_aplicar_no_dsp)
  - *Estado / como validar:* idem

- **28/11** · `VERIFICADO`

  Cab/IR = convolução 512 pontos × (1 − ganho do bloco)

  - *Fonte:* FUN_00833130 + FUN_0080a66a
  - *Estado / como validar:* `ins-cab-ir-20261128.txt`

- **28/11** · `SUPOSIÇÃO`

  Ordem nó 0x17 antes do 0x13

  - *Fonte:* ligação dos nós está na ROM/SDK
  - *Estado / como validar:* ler o grafo de áudio na ROM

- **28/11** · `VERIFICADO 2x`

  Simulador JS = referência Java (dif. 0 em 9 casos, 2 rodadas)

  - *Fonte:* `teste-simulador.js` + `AmpRender.java`
  - *Estado / como validar:* rodar de novo

- **28/11** · `VERIFICADO (desmontagem; pedal real 2x; pedal falso)`

  Reverb: abafamento e ganho lidos com sinal (ldrsb) → limite 127; Tone do reverb (3ª etapa do filtro de saída); ajustes que o knob reescreve viraram deslocamentos reaplicados pelo Studio

  - *Fonte:* `protocolo.js`, `studio.html`, `teste-fino.js` (51 OK 2x)
  - *Estado / como validar:* Gabriel confirmou de ouvido que os ajustes continuam ao girar o knob de reverb (28/11)

- **29/11** · `VERIFICADO`

  Endereços das funções de áudio como literais na flash, logo depois de FUN_00c49934: arquivo 0x49A5C (CPU 0xC4995C) = 0x809E71 (nó 0x13) e arquivo 0x49A60 (CPU 0xC49960) = 0x809E81 (nó 0x17); cada valor aparece uma única vez no arquivo

  - *Fonte:* busca no .up A + decompilado v6
  - *Estado / como validar:* FUN_00c49934 (38 B, 1 chamador) lê os literais com ldr r3,[pc] e grava em nó+0x28; gancho previsto para o firmware novo (CLAUDE.md, "PRÓXIMOS PASSOS", Etapa 3)

## 8. CPU e RAM

- **28/11** · `VERIFICADO (2 leituras) / SUPOSIÇÃO (livre de fato)`

  RAM medida 2x no pedal: ~59 KB em trechos parados/constantes, maior 28 KB zerados no fim (0x837FD8-0x83F000); folga de pilha ~9,6 KB (padrão A5); tick de 1 kHz e relógio de 1 MHz; carga de CPU ainda não medida

  - *Fonte:* `backup\ram-medicao-20261128\`, `RamCmp.java`
  - *Estado / como validar:* corrigido depois: os 28 KB do fim não são RAM e "parado" não é livre (linha "CORREÇÃO" abaixo); a carga foi medida

- **28/11** · `VERIFICADO (código + RAM)`

  Núcleo a 192 MHz no uso normal (app chama FUN_00c481b8(192 MHz); tabela 32/64/96/192 MHz com 920/920/980/1120 mV); FreeRTOS sem estatística de tempo por tarefa

  - *Fonte:* FUN_00c49aac, FUN_00c481b8, RAM 0x80C078, TCBs
  - *Estado / como validar:* —

- **28/11** · `SUPOSIÇÃO`

  Folga estimada: ~40-60% da CPU usada pela cadeia lida; EQ 4 bandas cabe; IR 1024 apertado

  - *Fonte:* contagem de multiplicações × 192 MHz
  - *Estado / como validar:* medido depois (linha "CPU medida")

- **28/11** · `SUPOSIÇÃO (contagem estática)`

  Contagem de ciclos (modelo M4F): amp ~2.000 + IR ~1.800 + reverb ~600 + delay ~380 ≈ 4.800 ciclos/amostra (> 4.000 disponíveis a 192 MHz/48 kHz) → modelo pessimista; com VMLA de 1 ciclo ≈ 3.300 (84%). EQ 4 bandas +3-4% provável; IR 1024 provavelmente não cabe

  - *Fonte:* `CycleCount.java`, ciclos.txt
  - *Estado / como validar:* instrumentar no firmware novo; confirmar taxa

- **28/11** · `VERIFICADO (.up + RAM 2x + Ghidra)`

  Áudio USB 48 kHz (descritores); ponteiros das funções de áudio na RAM 0x825ED8 (amp) e 0x825F18 (efeitos); medidor de CPU (DWT) preparado em 0x83A000, nada enviado

  - *Fonte:* descritores 0xC0A20A/0xC0A23C; ram-medicao; medidor_0x83A000.bin
  - *Estado / como validar:* 0x83A000 não é RAM e o DWT não tem contador de ciclos: o medidor usado foi outro, em 0x80BD00 (linhas abaixo)

- **28/11** · `VERIFICADO (medidor na RAM) / SUPOSIÇÃO (2º núcleo)`

  CPU medida no pedal: nó do amp 59% (tudo ligado; 2% desligado), blocos de 128 amostras a 48 kHz (375/s); nó dos efeitos ~84% medido com resolução de 1 ms, indicando 2º núcleo

  - *Fonte:* `cube-medidor.ps1`, medidor4_0x80BD00.bin
  - *Estado / como validar:* confirmar 2º núcleo

- **28/11** · `VERIFICADO`

  CORREÇÃO: 0x83A000 não é RAM; 0x818500 é buffer dos efeitos; sobras reais 0x80BC7C-0x80C000 e 0x805DA8-0x806000 (0 referências)

  - *Fonte:* escrita ignorada / medidor sobrescrito / busca de referências
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO`

  DWT sem contador de ciclos (NOCYCCNT); SysTick 1 MHz externo, LOAD 999

  - *Fonte:* leituras SCS 2x
  - *Estado / como validar:* —

- **29/11** · `VERIFICADO (decompilado v6 + constantes do .up + RAM lida em 28/11)`

  Nada do firmware grava na área do código novo (flash 0x50000-0x5FFFF): gravadores do app com piso 0x73000 e destinos da tabela RAM 0x80D530 (0x7D000, 0x7E000, 0x7F000); presets só em 0x72000; SysEx só >= 0x60000

  - *Fonte:* FUN_00c2023c, FUN_00c202c0, FUN_00c23818, FUN_00c23b80, FUN_0080b218, FUN_0080b25c, FUN_0080b2a0, FUN_0083180c
  - *Estado / como validar:* —

- **29/11** · `VERIFICADO (código da ROM)`

  Com o CRC do cabeçalho HLKJ errado, a ROM não inicia o app e fica em laço infinito; o footswitch C é lido antes da flash (modo C sempre disponível)

  - *Fonte:* FUN_00067718, FUN_00067b78, FUN_000679b4
  - *Estado / como validar:* confirmar no pedal na prova da Etapa 2.4

- **29/11** · `VERIFICADO (ausência na busca) / SUPOSIÇÃO (não existe)`

  Watchdog não identificado: nenhum texto nem chave típica no .up e na ROM

  - *Fonte:* busca de textos e de constantes
  - *Estado / como validar:* aberto

## 9. Boot e recuperação (modo C)

- **27/11 22:05** · `SUPOSIÇÃO`

  Atualização de código é feita por bootloader/modo de atualização, fora do app

  - *Fonte:* textos do CubeSuite e do .up
  - *Estado / como validar:* confirmado em parte em 29/11: o modo de gravação da ROM (modo C) grava a flash

- **27/11 22:10** · `SUPOSIÇÃO`

  Pedal tem modo de atualização separado (outro VID:PID)

  - *Fonte:* "Please enter update mode"
  - *Estado / como validar:* observado em 29/11: VID 301A PID 2800 (linha abaixo)

- **28/11** · `VERIFICADO (decompilado + CRCs em A/B/C) / SUPOSIÇÃO (chave de OTP)`

  Boot: ROM confere CRC-16 do cabeçalho HLKJ (0x4839) e da seção de boot (0xCF44); boot RAM3 confere a seção 0x806000 (0x57D2); a seção cifrada é copiada com chave lida do chip (0 = sem decifrar) e o campo 0x81E6 não é comparado

  - *Fonte:* FUN_00067b78, FUN_00811064, FUN_008064f8; `BootChk.java`
  - *Estado / como validar:* CRCs recalculados em 29/11 no A (iguais)

- **28/11** · `VERIFICADO (decompilado + strings) / SUPOSIÇÃO (mídia)`

  Boot RAM3 carrega `0:\sl_update_root.bin` de um disco (FatFs) para RAM 0x811CF0 e executa 0x811DDC; explica as 6 chamadas sem código; detecção por 2 pinos (SD/pendrive = SUPOSIÇÃO)

  - *Fonte:* FUN_00810150, FUN_008109d8, FUN_00810964
  - *Estado / como validar:* —

- **29/11** · `VERIFICADO (código da ROM + app + descritores na ROM)`

  Modo de gravação da ROM: pino 0x14800 = footswitch C; ligar segurando C → ROM vira disco USB VID 0x301A PID 0x6800 "SMTLINK DEVICE" (classe 8, sem mídia; comandos SCSI do fabricante 0xC0); independe da flash

  - *Fonte:* ROM `FUN_00067718`/`FUN_00068160`/`FUN_00006b00`, app `FUN_00831c9c`
  - *Estado / como validar:* observado no pedal (linha abaixo); o PID observado foi 0x2800

- **29/11** · `VERIFICADO (pedal real, só observação)`

  Modo de gravação observado no pedal: ligar segurando C → disco "SMTLINK DEVICE" (VID 301A PID 2800, série 20121120222017, D: removível sem mídia); religar normal → volta ao PID 5555 e identidade igual

  - *Fonte:* Get-PnpDevice + cube-identify -Send
  - *Estado / como validar:* —

- **29/11** · `VERIFICADO (leituras + comparação com .up)`

  Preparo da recuperação: área de dados lida 2x igual; backup em backup\pre-atualizacao-20261129; a atualização deve trocar amp 0, IR 0-7 e presets; ferramenta cube-restore-bank.ps1 (quadro = Studio)

  - *Fonte:* dumps 080615/080715
  - *Estado / como validar:* o que a atualização troca é SUPOSIÇÃO (comparação com o .up); `cube-restore-bank.ps1` nunca foi enviado

- **29/11** · `VERIFICADO no código da ROM (não testado no pedal)`

  Protocolo do modo C (ROM): CDB C0 sub tam(u32) end(u32); sub = índice da tabela SPI (0 ID, 1/2 gravar página, 3 apagar 4 KB, 6/20 apagar tudo, 7 ler), 0x82 CRC-16, 9 RAM, 10 executar

  - *Fonte:* FUN_00006b00, tabela 0x8A0C
  - *Estado / como validar:* leitura, CRC, apagar e gravar testados depois no pedal (linhas abaixo)

- **29/11** · `VERIFICADO (offline)`

  cube-rom.ps1: ferramenta só leitura (ID, ler, CRC) por SCSI pass-through, confere a unidade "SMTLINK DEVICE" antes; compila e recusa sem o pedal

  - *Fonte:* ferramentas\cube-rom.ps1
  - *Estado / como validar:* ganhou gravação de setor depois

- **29/11** · `VERIFICADO 2x (pedal real, só leitura)`

  Modo C lido pela ferramenta própria: configurar com C0 81 05 (clock da ROM) e depois CRC 0x4839/0x3C76 corretos; flash inteira lida 2x iguais; 0x0-0x60000 = .up (0 B), dados = backup exceto 5 B do setor 0x7D000

  - *Fonte:* cube-rom.ps1, backup\rom-modo-c-20261129
  - *Estado / como validar:* gravação implementada depois (linha abaixo)

- **29/11** · `VERIFICADO offline (+ leitura no pedal parou em "já igual")`

  cube-rom.ps1 gravar-setor: apagar (C0 03) + gravar (C0 01) + CRC (C0 82) + 2 releituras; travas: só 0x60000-0x70FFF, setor alinhado, 4096 B, frase; recusas testadas

  - *Fonte:* ferramentas\cube-rom.ps1
  - *Estado / como validar:* depois ganhou a trava de código (linha de 13:11)

- **29/11 08:51** · `VERIFICADO (pedal real, OK de Gabriel)`

  1ª gravação pelo modo C: amp 1 apagado (tudo FF) e regravado igual; CRC 0x3C76 e 2 releituras = arquivo; flash inteira relida = antes (SHA 2D190CBD…)

  - *Fonte:* cube-rom.ps1 gravar-setor
  - *Estado / como validar:* conferido no modo normal (linha abaixo)

- **29/11** · `VERIFICADO`

  Após a regravação do amp 1 pelo modo C (ROM), o pedal religado normal voltou ao modo normal, respondeu à identidade 0x11 e o TYPE 2 soa igual (relato de Gabriel). Ciclo completo de recuperação por setor de dados provado.

  - *Fonte:* identidade 0x11 + relato de Gabriel
  - *Estado / como validar:* —

- **29/11 13:11** · `VERIFICADO 2x`

  Modo C: setor de CÓDIGO 0x50000 (vazio, zeros) apagado (0 B != FF) e regravado com o conteúdo do .up A: CRC 0xEFDF = arquivo, 2 releituras = arquivo, flash inteira relida 2x = SHA256 12C08C5B... (igual a antes). cube-rom.ps1 ganhou trava de código (-Codigo, frase 'GRAVAR CODIGO 0x...', só conteúdo de fábrica do .up A, setor 0 proibido); 7 recusas testadas 2x offline.

  - *Fonte:* cube-rom.ps1 gravar-setor
  - *Estado / como validar:* depois, o pedal ligou normal e o som está igual (relato de Gabriel, 29/11)

- **29/11** · `VERIFICADO no .up, passo de 2 B`

  Nenhum ponteiro para 0xC50000-0xC50FFF (setor 0x50000); o setor é todo zero.

  - *Fonte:* busca no .up A
  - *Estado / como validar:* —

## 10. CubeSuite e fontes de firmware

- **27/11** · `VERIFICADO`

  Servidor 47.107.244.214 sem resposta (7080 e 80)

  - *Fonte:* teste do PC de Gabriel; depois curl (23:00)
  - *Estado / como validar:* 2 testes no mesmo dia; tentar outro dia

- **27/11** · `VERIFICADO`

  CubeSuite tem a lógica de atualização (erase, header crc, update mode)

  - *Fonte:* `Str.java` sobre CubeSuite.exe
  - *Estado / como validar:* rotina lida (linhas abaixo)

- **27/11 22:10** · `VERIFICADO (leitura do decompilado)`

  Pacote de firmware = tabela de entradas de 0x80 B; blocos XOR 0x59 + zlib

  - *Fonte:* FUN_004fd120
  - *Estado / como validar:* o PD10.bin não é desse tipo (é Jieli, linha abaixo)

- **27/11 22:10** · `VERIFICADO`

  `header crc mismatch` é do zlib, não do .up

  - *Fonte:* FUN_00401320/00401000

- **27/11 22:10** · `VERIFICADO`

  Atualização apaga setor por setor, usa ini "FLASH n", retoma interrupção

  - *Fonte:* FUN_005013d0, FUN_0050c140

- **27/11 22:10** · `VERIFICADO`

  Verificação de modelo pode ser ignorada com Ctrl/forçar (NÃO USAR)

  - *Fonte:* FUN_005013d0

- **27/11 22:40** · `VERIFICADO (CubeSuite)`

  Gravar = 0x22 em blocos + 0x24 de verificação; apagar = 0x21 por setor

  - *Fonte:* FUN_00502560
  - *Estado / como validar:* é o código do CubeSuite; no pedal, o 0x24 do modo normal não é tratado

- **27/11 22:50** · `VERIFICADO`

  PD10.bin é firmware Jieli AC791N de outro produto

  - *Fonte:* texto `AC791N_STORY`

- **27/11 22:50** · `VERIFICADO`

  Pacote do CubeSuite: cabeçalho 0x80 com "Data Number" em 0x70, contagem em 0x7B, checksum em 0x7C; entradas de 0x80 B; blocos XOR 0x59 + zlib; extensão .dat

  - *Fonte:* FUN_004fcd80, FUN_004fd120, strings
  - *Estado / como validar:* decodificar um .dat oficial

- **27/11 22:50** · `VERIFICADO`

  O .up não é pacote do CubeSuite

  - *Fonte:* cabeçalho

- **27/11 22:50** · `SUPOSIÇÃO`

  .up = imagem do caminho OTA do app (sl_update.upd2)

  - *Fonte:* strings do .up e do CubeSuite
  - *Estado / como validar:* obter o app/OTA ou um .dat

- **27/11 23:00** · `VERIFICADO`

  M-VAVE oficial só oferece o CubeSuite para Cube Baby (zip/dmg)

  - *Fonte:* m-vave.com/download

- **27/11 23:00** · `RELATO`

  CubeSuite atualiza com `.up` de `bin\up` (lista interna); "version B" existe; modo de atualização = segurar switch C ao ligar

  - *Fonte:* fórum Musiquiatra
  - *Estado / como validar:* modo C confirmado no código e no pedal (29/11); a janela "Firmware Update" não aparece para este pedal no CubeSuite V2.8.10 (29/11)

- **27/11 23:00** · RELATO + coerente com `bin\up`

  Correção: CubeSuite usa `.up` (não só `.dat`)

  - *Fonte:* fórum

- **27/11 23:00** · `VERIFICADO`

  CubeSuite.zip atual (V2.8.10) traz só cubebaby_A_20220706.up, idêntico ao da V2.8.6

  - *Fonte:* SHA256

- **29/11** · `VERIFICADO (decompilado)`

  CubeSuite atualiza achando a 1ª unidade removível e chamando rotina interna (ponteiro +0x64) com unidade + .up

  - *Fonte:* `FUN_004870e0`, `FUN_004f2990`
  - *Estado / como validar:* localizar a rotina

## 11. Ferramentas, editor e Cube Baby Studio

- **27/11** · `VERIFICADO`

  Ghidra 12.2 headless roda só com `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:\ghset`; o erro "data file must be inside the data dir" não era do Java (JDK 25 e 21 falhavam igual)

  - *Fonte:* execuções de teste
  - *Estado / como validar:* `gh1.bat`

- **27/11** · `VERIFICADO`

  JDK 21.0.13.1 extraído com OK de Gabriel em `tools\jdk-21.0.13.1+2` (junção `tools\jdk21`)

- **27/11** · `VERIFICADO`

  Não há Python instalado; scripts de análise em Java (modo arquivo único)

  - *Estado / como validar:* Node.js portátil instalado depois (REA, editor)

- **27/11 23:30** · `VERIFICADO`

  REA 6.10.1 + Node 26.13.1 instalados localmente; provedor Ghidra disponível com JDK 25

  - *Fonte:* rea doctor

- **27/11 23:30** · `VERIFICADO`

  REA no Windows recusa ARM cru (só PE, DOS MZ, 6502 cru) — não serve para o .up

  - *Fonte:* rea analyze (erro target_format_unsupported)

- **27/11 23:30** · `VERIFICADO`

  REA analisa o CubeSuite.exe (PE)

  - *Fonte:* rea analyze, 188 s

- **28/11** · `VERIFICADO 2x (instruções + construtor do CubeSuite)`

  Formato apagar (0x21) e gravar (0x22) com dados no byte 14

  - *Fonte:* `instrucoes-tratador-sysex-c49cb8.txt`
  - *Estado / como validar:* usado na fase 4 (seção 6)

- **28/11** · `VERIFICADO`

  Resposta de apagar/gravar é ACK fixo, não confirma a gravação

  - *Fonte:* tratador + constante .up 0x4884C
  - *Estado / como validar:* sempre reler

- **28/11** · `VERIFICADO 2x (offline)`

  `cube-write-sector.ps1` monta 65 quadros corretos (2 implementações e remontagem)

  - *Fonte:* testes
  - *Estado / como validar:* usado no pedal na fase 4

- **28/11** · `VERIFICADO 2x (offline)`

  Simulação da gravação (teste e restauração) 2x cada: OK

  - *Fonte:* `cube-write-sector.ps1`

- **28/11** · `VERIFICADO 2x`

  Biblioteca do editor decodifica os 9 amps igual ao simulador Java

  - *Fonte:* `teste-protocolo.js`, erro máx. 5e-5
  - *Estado / como validar:* rodado de novo em 29/11 (OK)

- **28/11** · `VERIFICADO (offline)`

  Editor mostra amps/IRs de fábrica sem erro

  - *Fonte:* painel do navegador, 0 NaN, console limpo
  - *Estado / como validar:* abrir http://localhost:8765

- **28/11 11:47** · `VERIFICADO 2x (2 leituras + comparação com dump 080038 e backup 080134)`

  Editor v0 lê o pedal corretamente (presets, 9 amps, 8 IRs; 2x iguais em 29 s)

  - *Fonte:* Chrome + Web MIDI, 2026-11-28 11:47
  - *Estado / como validar:* repetir "Ler tudo"

- **28/11** · `VERIFICADO 2x (offline)`

  Editor v1 grava amps/IRs (0x21/0x22) com travas; quadros = PowerShell usado no pedal (6 setores, 2 rodadas); fluxo testado contra flash falsa e no navegador com pedal falso

  - *Fonte:* `teste-gravacao.js`, `quadros-ps.ps1`
  - *Estado / como validar:* usado no pedal real (linha abaixo); teste rodado de novo em 29/11 (51 OK)

- **28/11 16:04** · `VERIFICADO 2x`

  Gravação pelo editor validada no pedal real: restaurar já igual não envia 0x21/0x22; nível -12 dB no amp 3 (Gabriel confirmou e ouviu); restaurado; amps+IRs lidos 2x = referência 080038 (SHA-256 29c1d980…)

  - *Fonte:* editor no Chrome de Gabriel, 2026-11-28 16:04-16:09
  - *Estado / como validar:* —

- **28/11** · `VERIFICADO (offline)`

  Cube Baby Studio (layout da demo de Gabriel) com salvar preset, ao vivo, IR de WAV, dados do amp; testado offline 2x e com pedal falso

  - *Fonte:* `studio.html`, `teste-gravacao.js`
  - *Estado / como validar:* usado no pedal real depois (presets, ao vivo, LIVE, amps)

- **28/11** · `VERIFICADO (pedal falso)`

  Painel de IR novo (gravar ao escolher WAV, knobs ao vivo na RAM do IR + gravação automática) testado com pedal falso: RAM e flash conferem, slot inativo não vai à RAM

  - *Fonte:* `studio.html`
  - *Estado / como validar:* a gravação automática foi tirada depois (botão "Salvar IR"); teste no pedal real pendente

- **28/11** · `VERIFICADO (offline/pedal falso)`

  Editor dos amps (Nível, Drive, Limpo, Limite, Grave pré, Presença) ao vivo + gravação automática; testado com pedal falso

  - *Fonte:* `studio.html`, `teste-gravacao.js`
  - *Estado / como validar:* nomes na tela viraram Volume, Range, Mix, Comp, Bass, Presence; a gravação automática foi tirada depois (botão "Salvar amp")

- **28/11** · `VERIFICADO (navegador, sem pedal)`

  Painel do amp no Studio: grupo GAIN = Gain (preset) + Range (multiplicador do pré-ganho +0x118, do modelo); grupos EQ [Bass, Tone, Presence] e VOLUME [Volume, Mix, Comp], sem "Avançado" (pedido de Gabriel 2026-11-28)

  - *Fonte:* `studio.html` (painelAmp/knobsModelo)
  - *Estado / como validar:* teste no pedal real com Gabriel ouvindo

- **28/11** · `VERIFICADO (pedal real, registro + ouvido)`

  Studio: ajustes ao vivo ficavam presos atrás da gravação do setor (fila única); corrigido com prioridade por mensagem; Range +12 dB ouvido na hora por Gabriel

  - *Fonte:* `studio.html` (xfer/adquirir/xferVivo)
  - *Estado / como validar:* Gabriel confirmar Bass/Presence de ouvido

- **28/11** · `VERIFICADO (pedal falso)`

  Studio: amp e IR sem gravação automática; botões Salvar amp / Salvar IR; Salvar no preset grava também amp/IR pendentes; reenvio à RAM ao voltar para o amp/IR

  - *Fonte:* `studio.html`
  - *Estado / como validar:* Gabriel testar no pedal real

- **28/11** · `VERIFICADO (código + teste-fino.js 2x + pedal falso)`

  Studio: ajuste fino temporário de mod/delay/reverb (RAM; lista fechada P.FX); chorus/phaser identificados pela tabela de saltos em RAM 0x80C39C

  - *Fonte:* `protocolo.js`, `studio.html`, `teste-fino.js`
  - *Estado / como validar:* reverb enviado ao pedal real com OK de Gabriel (ouvido); mod e delay ainda não

- **29/11** · `VERIFICADO (pedal falso)`

  Studio: editor da curva de distorção (formas + mistura) e do ganho por posição do knob (8 pré + 8 nível); ao vivo envia só o campo alterado

  - *Fonte:* `studio.html`
  - *Estado / como validar:* Gabriel ouvir no pedal real

- **29/11** · `VERIFICADO 2x (offline: desmontagem do .elf e do binário puro)`

  Compilador ARM oficial instalado (Arm GNU Toolchain 15.3.rel2, GCC 15.3.1; zip de gitlab.arm.com, 289.240.072 B, SHA256 conferido) e testado: embrulho do nó 0x17 compilado para 0xC50000 (32 B) soma 1 em 0x80BC80 e salta para 0x809E81 com r0-r3 intactos

  - *Fonte:* `ferramentas\firmware-novo\teste-compilador\gancho_teste.c`
  - *Estado / como validar:* nada gravado no pedal; núcleo Cortex-M4F = SUPOSIÇÃO

- **29/11** · `VERIFICADO 2x (offline: 2 rodadas idênticas; UpTool, cmp e desmontagem; teste-patch.js 2x com 10 recusas)`

  Ferramenta de patch `patch.js`: compila, insere o código na área livre (0xC50000-0xC5FFFF), troca o gancho, recalcula o CRC do CONFIG e confere que só mudaram bytes permitidos. Patch de teste: 33 B mudados (código 0x50100, gancho 0x49A60 = 0x00C50001, CRC 0xACDE → 0xBE7E); setores flash 0x49000 e 0x50000

  - *Fonte:* `ferramentas\firmware-novo\patch.js`, `teste-patch.js`
  - *Estado / como validar:* nada gravado no pedal; próximo: modo de gravação de firmware modificado no cube-rom.ps1

- **29/11** · `VERIFICADO 2x (offline, só frases erradas; 17 testes; ações antigas iguais)`

  `cube-rom.ps1 -Acao gravar-patch`: confere de novo o firmware.up contra o .up A (só CRC, ganchos e área livre podem mudar; gancho precisa apontar para o código novo com bit Thumb), grava o código primeiro e o setor do gancho por último, relê a área de código 0x0-0x60000 2x no fim; frase `GRAVAR PATCH <8 hex do SHA256>`

  - *Fonte:* `ferramentas\cube-rom.ps1`, `teste-gravar-patch.js`
  - *Estado / como validar:* nada gravado no pedal; uso real só na Etapa 4, depois da Etapa 2

- **29/11** · `VERIFICADO 2x (offline: teste-ponte-firmware.js 24 OK) + navegador (só leitura)`

  Studio: painel "Firmware do pedal" (verificar modo C, backup completo 2x, plano, gravar patch, voltar ao de fábrica) pela ponte do `servidor.js`, que roda o `cube-rom.ps1`; o navegador sozinho não acessa o disco do modo C. Travas: Origin, senha interna por sessão, JSON, ações fixas, nome de patch simples, frase conferida no servidor, uma operação por vez

  - *Fonte:* `studio.html`, `servidor.js`
  - *Estado / como validar:* o painel achou o pedal no modo C (29/11); backup, gravar e voltar pelo painel não testados no pedal

- **29/11 18:39** · `VERIFICADO 2x (painel + hashes e cmp por fora)`

  Backup completo pelo painel "Firmware do pedal" do Studio (1º uso real da ponte): flash inteira (512 KB) lida 2x, SHA256 12C08C5B… nas duas = backup de 13:11 (0 B dif.); área de código 0x0-0x60000 = .up A (0 B dif.)

  - *Fonte:* `backup\rom-modo-c-studio-20261129-183939`
  - *Estado / como validar:* backup pelo painel validado no pedal; gravar e voltar pelo painel ainda não testados

- **29/11** · `VERIFICADO 2x (offline, só frases erradas: 13 + 11 testes; navegador)`

  Restauração de fábrica completa: `cube-rom.ps1 -Acao restaurar-fabrica` (área de código 0x1000-0x5FFFF ou só o setor 0, conteúdo do .up A, ensaio com -Forcar, releitura 0x0-0x60000 2x no fim) e seção "Firmware de fábrica (recuperação)" no painel do Studio

  - *Fonte:* `ferramentas\cube-rom.ps1`, `servidor.js`, `studio.html`, `teste-restaurar.js`
  - *Estado / como validar:* não usado no pedal ainda (Etapa 2)

- **29/11** · `VERIFICADO 2x (239 e 249 verificações OK; ferramenta igual por SHA256; backups reais intactos)`

  Testes automatizados com pedal simulado (`cube-rom.ps1 -Simulador`, flash NOR + falhas injetadas): 12 suítes, inclusive integração com as frases certas (gravar patch, voltar, restaurar, corte de energia, falhas de gravação/apagar/leitura), ponta a ponta pela ponte do Studio e mutação (7 defeitos plantados, todos pegos); comando `node ferramentas\testes\rodar-todos.js`

  - *Fonte:* `ferramentas\testes`
  - *Estado / como validar:* simula o protocolo e a flash, não o chip: a recuperação no hardware segue não provada (Gabriel decidiu sem ensaio no pedal)

- **29/11** · `VERIFICADO (offline; nada enviado ao pedal; área de fábrica 2x: Node e sha256sum, 0743D385…)`

  Preparo do ensaio de restauração: 12 suítes / 249 verificações OK (389 s, com mutação); ferramenta e `backup\` sem mudança; backup 18:39 x .up A em 0x0-0x5FFFF = 0 setores diferentes; cabeçalho HLKJ CRC 0x4839; `node` fora do PATH (`C:\Users\prest\tools\node\node.exe`)

  - *Fonte:* `rodar-todos.js` e comparação direta dos arquivos
  - *Estado / como validar:* roteiro em `docs/referencia/plano-firmware-novo.md`, Etapa 2

## 12. Rodadas de validação dupla

- **28/11 08:00** · `VERIFICADO 2x`

  2º dump do firmware (07:48) idêntico ao 1º (SHA256 e2a30308…, 0 bytes diferentes)

  - *Fonte:* `backup\flash-dump-20261128-074837`

- **28/11 08:00** · `VERIFICADO 2x (2 métodos)`

  Releitura mem 0 alinhada de 0x60000-0x80000 (07:52) = dump mem 4 (0 dif.)

  - *Fonte:* `backup\flash-dump-20261128-075215`, `Y.java`

- **28/11 08:00** · `VERIFICADO 2x`

  CRC, base, blocos de RAM, config/identidade, SHA do .up recalculados

  - *Fonte:* scripts em `ferramentas\analise`
  - *Estado / como validar:* CRC, SHA e config/identidade recalculados de novo em 29/11 (base e blocos de RAM não)

- **28/11 08:05** · `VERIFICADO 3x`

  3 dumps do firmware idênticos (SHA256 e2a30308…)

  - *Fonte:* `flash-dump-20261128-073728/074837/075703`
  - *Estado / como validar:* hashes reconferidos em 29/11

- **28/11 08:05** · `VERIFICADO 2x`

  2 releituras alinhadas da área de dados idênticas (SHA256 d822dd66…)

  - *Fonte:* `flash-dump-20261128-075215/080038`

- **28/11 08:05** · `VERIFICADO`

  Backup novo = anteriores (exceto banco x 185728 pelo reset de fábrica); IR iguais por 2 caminhos; banco = último registro do log

  - *Fonte:* `backup\20261128-080134`

## 13. Conclusões superadas

Mantidas para registro; **não usar**. A coluna "Substituída por" diz o que vale hoje.

- **27/11** · `SUPOSIÇÃO`

  Constante 0x02DC6C00 = 48.000.000 em 0x844 (provável clock de 48 MHz)

  - *Fonte:* valor numérico
  - *Substituída por:* o núcleo roda a 192 MHz (seção 8)

- **27/11** · `VERIFICADO (localização) / SUPOSIÇÃO (função)`

  Motor de DSP provável em 0xC0C300-0xC0D700 (898 instruções VFP no bloco de 16 KB); outros em 0xC42F00, 0xC47300

  - *Fonte:* `Dsp.java`, `Dsp2.java`
  - *Substituída por:* o pico era afinador + modulação; o amp é `amp_processar` (0x8328F0, RAM)

- **27/11** · `VERIFICADO (discrepância)`

  mem0 @0x2100 do pedal é configuração, mas no .up (deslocamento 0x2200) há código: mem0 não é cópia direta do flash de código. Em 0x69000 o pedal tem IR no mesmo formato do .up (conteúdo diferente)

  - *Fonte:* backup versus .up
  - *Substituída por:* explicado pelo tratador SysEx: 0x2100 devolve uma constante; abaixo de 0x60000 a leitura não é da flash; os IRs são os de Gabriel

- **27/11** · `SUPOSIÇÃO`

  Tabelas de float 0xC60004-0xC68600 parecem curvas de parâmetros (rampas, tempos), com cópias duplicadas; `2.0, -1.97, 0.71` não é claramente um filtro

  - *Fonte:* `Dsp2.java`
  - *Substituída por:* são os blocos dos 9 amps (filtros, curva, ganhos)

- **27/11** · `VERIFICADO`

  2042 de 3987 BL saem da imagem (ROM 0x0xxxx, 0x68xxx, RAM 0x804000-0x807FFF, 0xBE42xx)

  - *Fonte:* `Ext.java`
  - *Substituída por:* contagem feita com o mapa antigo; inventário refeito com o mapa correto (seção 3)

- **27/11** · `SUPOSIÇÃO`

  Amps na ROM do chip ou em código copiado para a RAM

  - *Substituída por:* os amps são dados na flash (0x60000+) e o processador roda na RAM

- **27/11** · `RELATO`

  Nenhuma fonte lista os 9 amps nem os tipos de delay/reverb

  - *Fonte:* relatório do subagente
  - *Substituída por:* os nomes dos amps vieram do manual Sinco (seção 6); tipos de delay/reverb continuam sem lista

- **27/11** · `RELATO`

  Gabriel mexeu no notebook com o pedal conectado e pode ter esbarrado nos controles

  - *Fonte:* Gabriel
  - *Substituída por:* causa real: reset de fábrica no CubeSuite

- **27/11** · `SUPOSIÇÃO (explicação parcial: mudaram A, B e C inteiros)`

  Esbarrão explica a mudança dos 3 presets (inclusive amp e cabinet)

  - *Substituída por:* idem

- **27/11** · `VERIFICADO`

  mem0 0x0/0x100/0x4CC = registros pequenos (ef, ee, 1f), não código

  - *Fonte:* leitura SysEx
  - *Substituída por:* era lixo do buffer de resposta (seção 4)

- **27/11** · `SUPOSIÇÃO`

  Motor de amp e tabelas de voz na ROM de máscara do chip

  - *Fonte:* exclusão
  - *Substituída por:* amps em dados na flash; a ROM foi lida (seção 3)

- **27/11** · `SUPOSIÇÃO`

  Mudar o amp exige código novo no .up (~64 KB livres)

  - *Substituída por:* dá para mudar o amp gravando o setor de dados (fase 4)

- **27/11** · `SUPOSIÇÃO`

  Atualização por SysEx 0x21/0x22

  - *Fonte:* cubecontrol (flags de escrita) + strings
  - *Substituída por:* no modo normal, 0x21/0x22 só alcançam a flash >= 0x60000; o CubeSuite atualiza por unidade removível e o modo C grava a flash por SCSI (seção 9)

- **27/11** · `VERIFICADO (referências) / SUPOSIÇÃO (tamanho da RAM)`

  RAM usada ~250 KB de ~256 KB

  - *Fonte:* `Free.java`
  - *Substituída por:* uso real não medido; RAM termina perto de 0x838000 (seção 8)

- **27/11 21:42** · `VERIFICADO`

  0x60000-0x68FFF = .up (+0x100) em 99-100%

  - *Fonte:* `Cmp.java`
  - *Substituída por:* 0 B diferentes; a diferença era artefato da leitura do amp 0 (seção 6)

- **27/11 22:05** · `VERIFICADO`

  55 chamadas vão à biblioteca 0xB02xxx-0xBE5xxx (28 funções), fora do .up

  - *Fonte:* `Ext2.java`
  - *Substituída por:* falsos positivos; não há biblioteca faltando (seção 3)

- **27/11 22:40** · `VERIFICADO (contra o CubeSuite) / SUPOSIÇÃO (que o pedal se comporta igual)`

  cubecontrol está errado ao chamar 0x24 de "escrever registrador"

  - *Fonte:* requests.ts vs decompilado
  - *Substituída por:* o firmware normal não trata o 0x24 (nem escrita nem soma)

- **27/11 22:35** · `SUPOSIÇÃO (inferida do ACK; o efeito real é desconhecido)`

  0x24 no modo normal se comporta como escrita (concorda com o cubecontrol), e NÃO como checksum

  - *Substituída por:* idem: comando desconhecido, não fez nada

- **28/11** · `SUPOSIÇÃO forte`

  Bloco do amp: tabelas por ganho (8), filtros, curva de 256 pontos, filtros pós

  - *Fonte:* `AmpF.java`
  - *Substituída por:* confirmado e detalhado pelo código (`amp_processar`, seção 6)

- **28/11** · `NÃO ACHADA`

  Função de processamento de áudio / ordem dos efeitos

  - *Substituída por:* achada: nós 0x17 e 0x13 (seção 7)

- **28/11 08:30** · `NÃO validado (1/2 etapas fora do critério)`

  Filtro de decimação do amp 1

  - *Fonte:* `Biq.java`
  - *Substituída por:* passo certo é 28 B: 18/18 estáveis (seção 6)

- **28/11 08:30** · `VERIFICADO`

  Funções de filtro (0x80A59C/0x80A5CE) não estão no arquivo (região da RAM sem código no .up)

  - *Fonte:* decompilado v2
  - *Substituída por:* estão na seção cifrada, lida da RAM do pedal (seção 3)

- **28/11 08:30** · `VERIFICADO`

  Tabela 0x830790 = LFOs + 6 processadores de modulação

  - *Fonte:* `Ptr2.java` + decompilado
  - *Substituída por:* a tabela não existe na RAM em funcionamento (é buffer); os processadores são os mesmos

- **28/11** · `NÃO TESTADO`

  Leitura do pedal pelo editor

  - *Fonte:* —
  - *Substituída por:* testada às 11:47 (seção 11)

## 14. Documentação

- 2026-11-29 [VERIFICADO] CLAUDE.md reorganizado para trazer só o estado atual; a versão anterior inteira está em `HISTORICO.md` e em `backup\docs\CLAUDE-antes-refatoracao-20261129.md`. Conferência por script (endereços, funções, arquivos, bytes e links do original contra o novo).

- 2026-11-29 Revalidação da refatoração do CLAUDE.md (2 métodos): texto (original x novo) e fontes (código das travas, .up A/B/C, hashes dos dumps, testes offline do editor: gravação 51 OK, protocolo OK, ajuste fino 51 OK). Corrigido na refatoração: IR na RAM, mod e delay finos NÃO foram testados no pedal (estavam como validados); atualização trocar IRs/presets voltou a ser SUPOSIÇÃO; faixa do IR = [0x768, 0xF6C); gravação de IR = slots 0-7 (o texto antigo dizia 1-8); restaurados a regra da confirmação digitada, a lição do 0x24 e outras ressalvas.

- 2026-11-29 FINDINGS.md reorganizado por assunto (este arquivo); a versão anterior inteira, cronológica, está em `HISTORICO-FINDINGS.md` e em `backup\docs\FINDINGS-antes-refatoracao-20261129.md`.

- 2026-11-29 [VERIFICADO 2x] **Projeto reorganizado pelas boas práticas da Anthropic** (CLAUDE.md < 200 linhas; referência lida sob demanda; regras por pasta em `.claude/rules/`). CLAUDE.md: 526 → 99 linhas (111.610 → 15.491 caracteres); as seções técnicas foram movidas **sem alteração de texto** para 11 arquivos em `docs/referencia/` (índice no fim do CLAUDE.md); reescritas só as linhas 3 (introdução) e 5 (regra de manutenção). Movidos inteiros: `FINDINGS.md` → `docs/FINDINGS.md`; `HISTORICO.md`, `HISTORICO-FINDINGS.md` → `docs/historico/`; `AGENTS.md` antigo (27/11) → `docs/historico/AGENTS-20261127.md` (o `AGENTS.md` novo só aponta para o CLAUDE.md); decompilados v1-v5 → `ferramentas\analise\obsoletos\`. Cópia de tudo antes: `backup\docs\pre-reorganizacao-20261129\` (com a memória do Claude; SHA256.txt). Validação: (1) multiconjunto de linhas (PowerShell): das 457 linhas não vazias do original, só as 2 reescritas faltam; os 50 títulos aparecem 1x cada; (2) blocos contínuos (Node): 67/70 blocos achados inteiros, os 3 restantes = as 2 linhas reescritas + 1 bloco dividido entre dois arquivos (0 linhas sem par); arquivos movidos inteiros: SHA256 igual por Get-FileHash e certutil. Pastas `backup\`, `ferramentas\` e `firmwares-zip-20261128\` não foram movidas (caminhos fixos nos scripts e testes). Nota: nas linhas acima, `HISTORICO.md`/`HISTORICO-FINDINGS.md` agora ficam em `docs/historico/`.

- 2026-11-29 Decisões de Gabriel sobre o plano (CLAUDE.md, "PRÓXIMOS PASSOS"): sim à prova de recuperação com firmware quebrado de propósito (Etapa 2.4); sim ao compilador ARM na Etapa 3 (mostrar nome, fonte e tamanho antes de baixar); ordem dos recursos da Etapa 5 aprovada. Pendente: reverb plate.

- 2026-11-29 Decisão de Gabriel: reverb (plate) e os outros efeitos (modulação, delay) ficam para a customização do firmware novo (Etapa 5); os testes de ajuste fino de mod e delay no firmware atual saíram da Etapa 1.

- 2026-11-29 Decisão de Gabriel: foco 100% no firmware novo; não mexer mais no firmware original; o Cube Baby Studio é a ferramenta (inclusive para gravar firmware). Lista de lacunas de segurança e estabilidade no CLAUDE.md (L1-L11).

- 2026-11-29 Decisão de Gabriel: incluído no plano (`CLAUDE.md`, Etapa 5 e Pendências) investigar offline no decompilado v6 como funciona o Bluetooth do pedal (ligar/desligar, tipos de dados/perfis transmitidos e opções úteis) para permitir configuração pelo Cube Baby Studio. (Nota: todas as funções do `.up` já estão decompiladas na v6, mas até aqui só o analisador AT `FUN_00c1b35c` e os nomes das tarefas/TCBs foram identificados; o restante do código BT ainda não foi analisado.)

- 2026-11-29 Decisão de Gabriel: sem ensaio de recuperação no pedal; no lugar, testes automatizados com pedal simulado (CLAUDE.md, L12 e "Testes automatizados").

## 15. Bluetooth (análise offline de 2026-11-29)

- **29/11** · `VERIFICADO (código)`

  Bluetooth atual liga sempre no modo normal (modo 3 = `FUN_00c124ac` → `FUN_00c46c08` cria `bt audio server` via `FUN_00c20adc` e `bt_isr_bh`/`task bth`/`task btc` via `FUN_00c124d0`); ao sair do modo, `FUN_00c12564` e `FUN_00c20b7c` encerram as tarefas e desligam o bloco `0xb` (`FUN_00806294(0xb)`)

  - *Fonte:* `decompilado-v6-nomeado-20261128.c`, tabela de modos `0xC46F20`
  - *Estado / como validar:* testar desligamento controlado em firmware novo

- **29/11** · `VERIFICADO (código + strings)`

  Perfis/dados ativos: Bluetooth Clássico com nome `"CubeBaby"` (`0xC486A4`, `FUN_00c120c0`), **áudio A2DP** (`SL_A2DP`, `bt audio server` `FUN_00c20d6e` → decodifica e mistura via `FUN_00c240c2`), **HFP/AT** (`FUN_00c1b35c`, incl. volume `AT+VGS=` → `FUN_00c484fc`) e teste de fábrica `'slt'` (`FUN_00c12000`)

  - *Fonte:* `decompilado-v6` + `.up` A
  - *Estado / como validar:* confirmar controles de link (`FUN_00c12848`, `FUN_00c12720`, `FUN_00c126a4`)

- **29/11** · `VERIFICADO (ausência no .up e RAM1)`

  **BLE (`SL-BLE`) não está ativo no firmware:** string em `0x487AD` (`0xC486AD`) tem 0 referências no `.up` e na `RAM1`, e `FUN_00c12d54` / `FUN_00808fe8` não tratam eventos LE (`0x3E`) nem há GATT/BLE MIDI

  - *Fonte:* `.up` A, `mem04` RAM1, `decompilado-v6`
  - *Estado / como validar:* Web Bluetooth do Chrome só aceita BLE; portanto o pedal original não conecta no WebApp por BLE

- **29/11** · `VERIFICADO 2x (código + 2 dumps reais de RAM)`

  **SPP (`SL_SPP`) tem pilha e roteador, mas o callback de dados é NULO:** registro SDP `SL_SPP` (`0x10FA2`), `FUN_00c1a010` chama `FUN_00c1a1bc` para o canal SPP (`+0x66`), que salta para `*0x0080DD00`; esse ponteiro nunca é escrito no código e vale `0x00000000` nas 2 leituras reais de RAM do pedal

  - *Fonte:* `decompilado-v6`, `ram1`/`ram2_0x800000-0x83F000.bin`
  - *Estado / como validar:* `sysex_tratador` só tem 1 chamador (`FUN_008316f4`, USB-MIDI). Para usar o Studio por BT no firmware novo, candidato mais viável é registrar handler SysEx em `0x0080DD00` via SPP (acessado por porta COM / Web Serial / `servidor.js`), pendente testar conexão RFCOMM real
