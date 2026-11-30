# Hardware, pedal no PC, SysEx do modo normal, presets e estado na RAM

> Parte do `CLAUDE.md` movida em 2026-11-29 **sem alteração de texto** (reorganização do projeto; original em `backup\docs\pre-reorganizacao-20261129\CLAUDE.md`). Regras de segurança, decisões e estado atual: `CLAUDE.md` na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `CLAUDE.md` ou por busca em `docs/referencia/`.

## Hardware (fotos do pedal de Gabriel)
- [VERIFICADO] U4, QFN-48: `WS102 / 00B.CN2 / A.PP2A3100 / A.2010.N48`.
- [VERIFICADO] Cristal de 24 MHz, antena Bluetooth impressa, bateria DTP603040 3,7 V 780 mAh, dois micro-USB.
- [VERIFICADO] HCF4051 (mux analógico de 8 canais) e 74HC595D (registrador de deslocamento).
- [VERIFICADO] CI de 8 pinos sem marcação ao lado do U4.
- [VERIFICADO] Serigrafia sob J12: 普通版本 / AC版本 / BASS版本.
- [SUPOSIÇÃO] WS102 é da SmartLink (慧联): o 52audio.com o lista nessa seção, sem especificações. Núcleo, SDK, RAM e mapa de memória são desconhecidos.
- [SUPOSIÇÃO] O CI de 8 pinos é a flash. O 74HC595D aciona LEDs ou endereça o mux.

**Jieli:** o projeto trata o chip como não Jieli, e por isso não aplica `.fwsc`, `jl-uboot-tool` nem as ferramentas do UltraRig e do FM-1. A base é a marcação WS102 e a pista da SmartLink. Como a marcação de um chip pode não revelar a origem dele, reabrir a questão se surgir evidência (VID:PID, disco "UBOOT"). Até lá, não usar ferramentas Jieli no pedal.
[RELATO] Numa unidade LEKATO, trocar o resistor de bias da entrada (~20 kΩ por 1 MΩ) abriu o som: https://ameblo.jp/kutakap/entry-12892069515.html . Pode ser particular daquela unidade. Testar antes com um buffer externo. Abrir o pedal envolve bateria de lítio e pode anular a garantia.

## Pedal de Gabriel no PC
- [VERIFICADO] Enumera como **VID 0x301A, PID 0x5555**, composto: USB-Audio + USB-Midi; sem disco no modo normal. Exige cabo de dados (cabo só de carga não aparece).
- [VERIFICADO] Consulta 0x11 respondida: `SINCO-CubeBaby` + `01 13 14 15 16 17 18 19`, idêntica à captura da comunidade. Não revela target nem versão.
- Versão **normal** com firmware A: provado pelos dumps do código (0 B diferentes de A; B e C diferem em dezenas de milhares de bytes). A identidade e a constante de configuração (mem 0 @0x2100, `01 00 00 00 3e 4e …`, = .up desl. 0x48808; identidade = desl. 0x48824) são iguais em A, B e C e não distinguem a variante.
- Backups principais (só leitura; MANIFEST/SHA256 nas pastas): `backup\20261127-185728` (inclui os presets personalizados de Gabriel daquela data), `backup\20261128-080134`, `backup\20261129-080816`; dumps `backup\flash-dump-20261128-073728` (código, mem 4), `-080038` (dados, referência), `backup\rom\` (ROM), `backup\rom-modo-c-20261129\` (flash inteira). Antes da atualização/recuperação: `backup\pre-atualizacao-20261129\`.
- [VERIFICADO + RELATO] Padrão de fábrica do banco (reset do CubeSuite; em 2026-11-27 Gabriel usou o reset, o que explicou a mudança do banco naquele dia): `07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00 | 04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00 | 01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00`.
- Ferramentas de leitura: `ferramentas\cube-identify.ps1`, `cube-backup.ps1`, `cube-read.ps1 -Ranges "0xEND:TAM,..." [-Mem 4]` (só 0x23), `cube-dump.ps1 [-Mem 4 -Start -End]`, `rom-dump.ps1`.

### Como ler código, RAM e ROM [VERIFICADO]
- SysEx 0x23 mem 4: deslocamento = endereço alvo − 0x834660 (mod 2^32). Dump do firmware (0xC00000-0xC7B218, 504.344 B): `cube-dump.ps1 -Mem 4 -Start 0x3cb9a0 -End 0x446bb8` (3 leituras idênticas, SHA256 e2a30308…).
- Teste de sanidade (16 B em 0xC00700, deslocamento 0x003CC0A0): quadro `f0 00 32 0d 41 00 00 00 02 20 01 73 01 00 02 00 00 4f 00 f7`, resposta `70 47 00 bf 78 01 80 00 60 15 80 00 84 01 80 00`.
- Pela mem 0, o código (< 0x60000) **não** é legível: o tratador não preenche a resposta (devolve lixo do buffer). Leitura mem 0 deve começar alinhada em 0x60000 ou acima (um bloco que começa antes devolve lixo).
- [VERIFICADO 2x, 2026-11-28 ~08:45, com OK de Gabriel] **A ROM do chip é legível por mem 4.** 16 B em 0x68C24 (deslocamento 0xFF8345C4), lidos 2 vezes, idênticos: `1f 2a f0 b5 03 46 1b d8 1a 44 93 42 1d d1 f0 bd` = `cmp r2,#31; push {r4-r7,lr}; mov r3,r0; bhi; add r2,r3; cmp r3,r2; bne; pop {r4-r7,pc}` (início típico de memset, como esperado pelo uso). Pedal seguiu normal.
- [VERIFICADO 2x] `backup\rom\rom_0x00000-0x70000_passada1.bin` e `..._passada2.bin` (458.752 B; SHA256 idênticos 67d2b2d6…). Cada bloco de 64 KB lido 2x com hashes iguais (log em `backup\rom\rom-dump-log.txt`). Conteúdo real até 0x68DC0; 0x70000-0xBFFFF lido = só zeros (área vazia/não mapeada). O bloco 0xC0000-0xDFFFF não foi lido (desnecessário). Pedal seguiu normal.
- [VERIFICADO] 940 de 942 chamadas do firmware para a ROM vão para < 0x70000 (cobertas); as 2 restantes (0x89B16, 0xDF732, 1x cada) caem em zeros: falsos positivos/código morto.

## SysEx do modo normal
Tratador = `FUN_00c49cb8` (`sysex_tratador`). [VERIFICADO no código]
- 0x11: responde constante (identidade). 0x12: responde constante `01 00 00 00 00 00` (só leitura, inofensivo).
- 0x23 ler: mem 4 = memcpy de (0x834660 + endereço), **sem limite**; mem 5 = presets; mem 0: 0x2100 = constante, 0x3000 = loopback, 0x30000 = banco, **>= 0x60000 = flash**; abaixo disso NÃO preenche a resposta (devolve lixo do buffer).
- 0x22 escrever: mem 4 = RAM (0x834660 + endereço), **sem limite**; mem 5 = presets; mem 0: >= 0x60000 grava flash; 0x3000 loopback; 0x30000 banco. 0x21 apagar: só mem 0 e **endereço >= 0x60000**. => **O SysEx normal não consegue apagar nem gravar o código.**
- Outros tipos (inclui 0x24): respondem `00 59 00 01 00 00 01 fe` e não fazem nada (idêntico ao que o pedal respondeu). ACK de sucesso = `... 00 ff`.
- Uma escrita pode parecer recusada e mesmo assim ser aplicada [RELATO]; o ACK é fixo e não prova a gravação: **sempre reler**.
- [VERIFICADO 2x nas instruções do `sysex_tratador`] Formato: apagar 0x21 = mem(1)=0 + endereço(4 LE), só mem 0 e >= 0x60000, apaga 4 KB; gravar 0x22 = mem(1) + endereço(4) + tamanho(3) + dados (dados no byte 14 da mensagem: `r5 = r4+6`, `r5+8`). A resposta é um **ACK fixo** (`00 59 00 01 00 00 00 FF`, constante no .up 0x4884C) que **não confirma** a gravação => o script relê 2x e compara.
- Repositórios de referência (inspecionar antes de usar): https://github.com/pferreir/cuvave-midi , https://github.com/MrGariZack/cubecontrol , https://github.com/walbertfreitas/cubebaby-editor (do modelo **AC**: o mapa dele não vale para este pedal). Fonte [RELATO]: https://www.breezy.com.br/cubebaby/

### Presets: layout, flash e RAM
Layout de 16 B por preset (banco A/B/C = 48 B), do `cubecontrol`, confirmado pelo código e pelo pedal:
0x00 amp (0-8) | 0x01 gain (0-7) | 0x02 tone (0-15) | 0x03 reverb (0-15) | 0x04 feedback do delay (0-127) | 0x05 volume (0-127) | 0x06 time do delay (0-31) | 0x07 mix do delay (0-118) | 0x08 modulação (0-15; 0-6 chorus, 7-8 desligada, 9-15 phaser) | 0x09 cabinet (0-8) | 0x0A seção reverb+cab | 0x0B seção delay+mod | 0x0C seção amp (0/1) | 0x0D-0x0F zero (não usados pelo firmware). No `cubecontrol` os nomes são irSection/delaySection/toneSection.
- [VERIFICADO no decompilado: `sysex_tratador` + FUN_00832458/FUN_0083244c/FUN_0083180c; constantes lidas no .up] O banco de presets fica na **RAM 0x80CBB8** (48 B). **Escrita mem 5:** memcpy(0x80CBB8 + (endereço & 0x7FFFFFFF), dados, n), **sem limite**; se o bit 31 do endereço é 0, em seguida grava o banco inteiro como registro novo no setor 0x72000 (contador em 0x80CBB4; apaga o setor ao passar de 63) = **SALVAR**; com bit 31 = 1 só muda a RAM = **AO VIVO** (não salva). **Leitura mem 5:** memcpy(dst, 0x80CBB8 + endereço) sem máscara: por isso ler 0x80000000 dava zeros (lia outro lugar). Ler em 0 devolve o banco da RAM (incluindo ajustes ao vivo).
- [VERIFICADO no pedal] A escrita ao vivo muda o som na hora e a leitura mem 5 @0 passa a mostrar o valor; salvar cria registro novo no setor 0x72000.
- [VERIFICADO] **Salvar preset** (`FUN_00c49f1c` e a cópia `FUN_00c0b50c`): procura o último registro válido de trás para a frente (índices 0x3F..0; marca de 4 bytes em `0x7203C + idx*0x40`), grava o banco de 0x30 bytes em `0x72000 + idx*0x40` e a marca `0x12345678` em `0x7203C + idx*0x40`; quando o setor enche (64 registros) **apaga 0x72000** e recomeça. Isto explica o log de 26 registros.

### Preset → DSP (`FUN_00831e9c`)
byte 12 = seção AMP: byte 0 amp, byte 1 ganho (estado+0x11), byte 2 tone (copia 56 B de tabela flash 0xC488C0 + (15-tone)*0x38: 16 conjuntos de coeficientes). byte 11 = seção DELAY+MOD: delay em amostras = 2400 + 450*byte6 (máx 16350, linha de 16384), feedback = byte4/128, mix = byte7/128; byte 8: 0-6 um tipo, >=9 outro, 7-8 desligado. byte 10 = seção REVERB+CAB: byte 3 reverb (15 ajustes), byte 9 cab (0 = desligado; 1-8 carrega IR). byte 5 = volume. (Os nomes toneSection/delaySection/irSection do cubecontrol = seções amp / delay+mod / reverb+cab.)
- Só reescreve um parâmetro do DSP quando o campo do preset/LIVE muda (cache em 0x80CB14).
- `FUN_008314e0` = laço de controle (LIVE ou PRESET A/B/C); `FUN_008319cc` = LEDs (74HC595) com indicação de "knob alcançou o valor salvo".

### Estado do pedal na RAM (modo LIVE/PRESET e knobs físicos)
- [VERIFICADO no código: `controle_laco_live_preset` 0x8314E0 + constantes do .up] Variáveis na RAM: **0x80CB12 = preset ativo (0-2; >=3 usa um preset fixo do firmware em 0xC48D58)**; **0x80CB13 = modo (0 = LIVE, 1 = PRESET, outro = afinador etc.)**; 0x80CB98 = 16 B lidos dos knobs físicos → copiados para 0x80CB88 (anterior) e **0x80CB74 (preset aplicado no LIVE)** quando mudam; 0x80CB14 = estrutura aplicada (volume em +5); 0x80CB84 = float que multiplica o volume (no PRESET vem de 0x80CB04+5: se < 5 → 0, senão valor/128 × 1,4); volume do DSP (estado+0xF6C) = volume/128 × 1,4 × 0x80CB84; 0x80CBB4 = contador do setor de presets; 0x80CBB8 = banco.
- [VERIFICADO 2x no pedal, 2026-11-28, mem 4 só leitura, `cube-read.ps1 -Mem 4 -Ranges "0xFFFD84A0:112,..."`] leituras iguais; modo = 0 com o pedal em LIVE (**Gabriel confirmou: LIVE, reverb zero, delay e mod desligados**); estrutura LIVE = TYPE 4, gain 3, tone 3, reverb 0, fb 103, vol 12, time 31, mix 0, mod 8, cab 1, seções 1/1/1; contador = 26 = último registro gravado; 0x80CB84 = 1,0.
- [VERIFICADO 2x, pedal real, 2026-11-28 ~16:55, Gabriel com volume do preset e knob master em 100%] **0x80CB04..0x80CB11 = posições dos knobs físicos (0-127); +5 = knob de volume (master): lido 126; 0x80CB84 = 1,378 = 126/128 × 1,4.** Logo, no modo PRESET o volume final = volume do preset/128 × 1,4 × (master/128 × 1,4); master < 5 → mudo. São dois volumes diferentes (Gabriel notou). Também confirmado o **modo PRESET: 0x80CB13 = 1 e 0x80CB12 = 1 com o pedal no PRESET B** (segunda validação do mapa de estado). 0x80CB14 = preset B aplicado (volume 127).
- Edição no LIVE = escrita mem 4 de 1 byte nos campos 0-12 de 0x80CB74 (`P.liveRamWriteRequest`); o laço aplica essa estrutura e só sobrescreve um campo quando o knob físico muda. **Validado no pedal** (reverb 8 em 0x80CB77 = mem 4 @0xFFFD8517; Gabriel ouviu). [SUPOSIÇÃO] ruído do ADC pode desfazer uma edição.

### Bytes de referência lidos do pedal (mem 4)
- 0x8073B8 (seção decifrada): `2d e9 f0 41 0c 46 15 46 ff f7 ce ff 07 46 d0 b9`
- 0x804030 (= arquivo 0x2230): `03 4b 5b 68 c3 f5 40 03 19 44 64 f4 c1 b5 00 bf`

### Quadros 0x24 (SÓ REGISTRO: opcode proibido, não enviar)
- [PREPARADO, NÃO ENVIADO] `ferramentas\cube-sum.ps1`: gera o quadro 0x24 (modo "só mostrar", sem abrir a porta; `-Send` envia SOMENTE 0x24). Quadros do teste: (A) `0x6731C` tam 20 -> `f0 00 32 11 49 00 00 00 00 1c 66 19 00 40 02 00 00 00 2c 01 f7`, soma esperada 0x07FC (igual no dump e no .up); (B) código `0x4000` tam 4096 -> `f0 00 32 11 49 00 00 00 00 00 00 01 00 00 00 04 00 00 5e 02 f7`, soma esperada do .up = 0x440D. Tabela das somas esperadas por bloco de 0x1000: `ferramentas\analise\somas16-up-por-bloco.txt`.
