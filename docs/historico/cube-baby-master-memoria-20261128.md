---
name: cube-baby-master
description: "Documento mestre da engenharia reversa do firmware do Cuvave/M-VAVE Cube Baby (fatos VERIFICADOS, SUPOSIÇÕES, plano, registro de alterações)"
metadata:
  node_type: memory
  type: project
  originSessionId: ca16e74e-3bd1-484f-a81f-a0c58268d62c
  modified: 2026-11-27T21:53:36.256Z
---

# Cube Baby: engenharia reversa do firmware (documento mestre)

Objetivo: melhorar os modelos de amp do pedal Cuvave/M-VAVE (Sinco) **Cube Baby** (versão normal, micro-USB, placa "Cube Baby MB V12"), no estilo do firmware UltraRig do Tank-G.
Perfil do usuário: Gabriel, leigo em eletrônica/programação, escreve em português, sem ferramentas de bancada; só liga o pedal no PC (Windows, LATITUDE-9420) e tira fotos.
Regra de manutenção: atualizar sempre que surgir descoberta nova (ver "Registro de alterações"). Regra de segurança: nunca gravar firmware, presets, IR ou qualquer dado no pedal sem pedido explícito do Gabriel.

Legenda: **[VERIFICADO]** = visto por nós em arquivo, foto ou fonte lida. **[SUPOSIÇÃO]** = inferência ou relato não confirmado.

## 1. Fatos verificados

### 1.1 Arquivo de firmware (.up), analisado offline
Local na máquina: `C:\Users\prest\OneDrive\Desktop\Musica\CubeSuite\bin\up\cubebaby_A_20220706.up` (504.600 B = 0x7b318). CubeSuite.exe na mesma pasta.
- [VERIFICADO] Não criptografado nem comprimido (entropia 3,8, strings legíveis, ~3500 BL, 890 push, 640 pop).
- [VERIFICADO] Cabeçalho (0x000-0x0ff): magic `CONFIG\0\1`; 0x0c=9; 0x10=0x7b218 (tamanho-0x100); 0x14=0xacde; 0x20=0x100 (início do corpo); 0x24=8; 0x40=0x00834000; 0x44=0x00834001; 0x48=0x0007b318 (= tamanho total do arquivo); `55 AA` em 0xfe; resto zero.
- [VERIFICADO] Bloco `HLKJ` em 0x100: 0x104=0x00810000, 0x108=0x00810101, 0x10c=0x310, 0x110=0x1cf0, 0x114=0xcf44, 0x118=9, 0x124=0xcf44, 0x12c=0x0101, 0x15c=0x4839, 0x170=0x5100, 0x174=0x4000, 0x178=0x00807000, 0x17c=0x81e6. `PMUCF\0\1\2` em 0x300 seguido de oito bytes 01. Em 0x840 há ponteiro 0x008182f8 e depois `VER-20191115` em 0x854.
- [VERIFICADO] 0xacde NÃO é soma simples de bytes do corpo (0x2ece), nem do arquivo sem o campo (0x34c0), nem soma de palavras de 16 bits LE (0x6346).
- [VERIFICADO] Censo de ponteiros 0x7c0000-0x8a0000: ~1920 palavras nesse intervalo, 410 ímpares; nenhuma base de carga testada (0x7c0000-0x840000, passo 0x100) faz os ponteiros ímpares caírem de forma clara em PUSH (máx. 61 acertos, ruído ~55). Base de carga continua desconhecida.
- [VERIFICADO] Strings: tarefas de RTOS, `SL-BLE`, `USB-Audio`, `USB-Midi`, `CardReader`, `SINCO-CubeBaby`, comandos `AT+` de BT hands-free, `0:\sl_update_root.bin` e `0:\sl_update.upd2` (0x1ffa). Sem "AC"/"Bass". Termina com floats (1.0, 12000.0, 16000.0).
- [VERIFICADO] Outros em `CubeSuite/bin/`: BFI/EAE/H8/MICRORIG/BBIF/BCIF/BFIN/MKB baixa entropia (bancos?); `BOR.bin` com nomes de presets; `Synth.bin` entropia 7,3; `up/PD10.bin` entropia 7,9.

### 1.2 Software da fabricante
- [VERIFICADO] M-UPGRADE v3.11.0614: Flutter + `upgrade_core.exe`, lê `.fwsc`, protocolo Jieli RCSP/JieliHidOta. Não cita Cube Baby.
- [VERIFICADO] CubeSuite (Qt5, 32 bits): suporta Cube Baby/AC/Bass; página Firmware Update; servidor `http://47.107.244.214:7080`, `/resources/Update/Firmware/path.xml`, `/resources/Update/FirmwareList/`; "Use APP ota to upgrade".
- [VERIFICADO] 2026-11-27: o servidor 47.107.244.214 não respondeu (timeout na 7080 e na 80) a partir do PC do Gabriel. Pode estar fora do ar ou bloqueado; tentar de novo outro dia ou pelo navegador.

### 1.3 Hardware (fotos)
- [VERIFICADO] U4 QFN-48 `WS102` / `00B.CN2` / `A.PP2A3100` / `A.2010.N48`; cristal 24 MHz; antena BT; bateria DTP603040 3,7 V 780 mAh; dois micro-USB; HCF4051 (mux 8 canais); 74HC595D; serigrafia 普通版本/AC版本/BASS版本 sob J12; CI de 8 pinos sem marcação ao lado do U4.

### 1.4 Protocolo USB-MIDI (repositórios da comunidade, lidos em 2026-11-27)
- [VERIFICADO] `MrGariZack/cubecontrol` (MIT, v0.1.0 de 2026-08-11, TypeScript/Node 22 + pnpm, CLI `tonehub-midi`, transporte `@julusian/midi`). Tem comandos somente leitura com `--confirm-read-only`: `identify`, `read-memory`, `backup-bank` (A+B+C), `scan-ir-rom`, `dump-ir-rom` (setor de 4096 B, slots 0-7), `export-ir-wav`. Escritas exigem flags `--confirm-write/-save/-restore/-ir-rom-persist`. App com interface: `MrGariZack/cubecontrol-app`.
- [VERIFICADO] Envelope: `F0` + 7-bit(`00 59 <tipo> <len LE24> <conteúdo> <checksum = ~soma8>`) + `F7`. Tipos: 0x11 identidade, 0x21 apagar, 0x22 escrever memória, 0x23 ler memória (memória(1)+endereço LE32+tamanho LE24), 0x24 escrever registrador, 0x00 ACK.
- [VERIFICADO] Consulta de identidade enviada pelo CubeSuite ao abrir: `F0 00 32 45 00 00 00 40 7F F7`. Resposta capturada (fixture 003) decodifica para `SINCO-CubeBaby` + 5 espaços + `01 13 14 15 16 17 18 19`. Não contém versão nem target em texto; o significado dos bytes 01 13..19 é desconhecido.
- [VERIFICADO] Mapa (cuvave-midi README + constantes do cubecontrol): mem 0x05 @0x0 = banco A+B+C; 0x05 @0x80000000 = parâmetros ao vivo; 0x04 @0x764 flag IR / @0x768 IR ao vivo (2052 B em blocos de 128); 0x00 @0x69000 ROM de IR (8 slots, passo 0x1000; base estendida 0x68000; upload em 0x70000 com 2056 B); 0x00 @0x3000 = USB loopback. Cabinet 1..8 = slot 0..7.
- [VERIFICADO] `pferreir/cuvave-midi` (Rust): parser de SysEx e exemplos `capture.rs` e `mem_dump.rs`.

### 1.5 Fontes externas lidas
- [VERIFICADO] 52audio lista WS102 sob SmartLink (慧联), sem specs. Dossiê Breezy Lab (breezy.com.br/cubebaby): MCU/DSP/flash não identificados; sem formato do .up nem VID/PID.
- [VERIFICADO] UltraRig (Tank-G, Jieli AC791N) e `aroum/fm1-custom-fw` (FM-1, Jieli): plataformas diferentes; ferramentas não se aplicam.
- [VERIFICADO] REA (morluto/rea): análise estática de binário Cortex-M com base configurável.

### 1.6 PC do Gabriel (LATITUDE-9420, Windows 11)
- [VERIFICADO] 2026-11-27: com o pedal "conectado", o Windows não mostrou nenhum dispositivo do Cube Baby (nem USB, nem MIDI, nem áudio, nem disco), nem no histórico de dispositivos USB. Única porta MIDI: Microsoft GS Wavetable Synth. Não há Python nem Node instalados; há PowerShell 5.1 e git.
- [VERIFICADO] 2026-11-27 (após trocar cabo/porta): pedal enumera como **VID 0x301A PID 0x5555 REV 0100**, número de série "USB-AUDIO", descrição "USB2.0 Device"; composto (usbccgp) com MI_00 "USB-Audio" (classe áudio, entradas "Linha (USB-Audio)" e "Alto-falantes (USB-Audio)") e MI_03 "USB-Midi" (portas MIDI "USB-Midi"). Nenhum disco/armazenamento apareceu no modo normal.
- [VERIFICADO] 2026-11-27: enviada SÓ a consulta 0x11. Resposta do pedal do Gabriel: `F0 00 32 45 58 01 00 40 29 49 1C 0D 7A 54 65 50 3A 62 4A 09 0A 26 2C 1E 10 20 40 00 01 12 60 04 0A 15 2C 5C 40 11 43 07 F7` = `SINCO-CubeBaby` + 5 espaços + `01 13 14 15 16 17 18 19`, idêntica byte a byte à captura da comunidade (fixture 003). Não revela target/versão.
- [VERIFICADO] 2026-11-27: CubeSuite ao abrir (captura 003 decodificada) faz, nesta ordem: 0x11 identidade; ler mem0 @0x2100 (20 B); tipo **0x12** com conteúdo vazio (resposta `01 00 00 00 00 00`, significado desconhecido; ainda NÃO enviado por nós); ler mem5 @0x0 (48 B, banco); ler mem0 @0x3000 (1 B).
- [VERIFICADO] 2026-11-27: **backup somente leitura feito** com `ferramentasbe-backup.ps1` (winmm, só tipos 0x11 e 0x23; o encoder gera bytes idênticos aos do CubeSuite). Salvo em `backup�61127-185728` (+ zip `backupbebaby-backup-20261127-185728.zip`, MANIFEST com SHA256). Conteúdo: identidade; cfg @0x2100 = `01 00 00 00 3e 4e 00 00 00 00 03 00 00 00 06 00 00 90 06 00` (o pedal da comunidade tinha `06 4f` no lugar de `3e 4e`; o resto igual; `00 90 06 00` = 0x69000, base da ROM de IR); loopback @0x3000 = 1; banco A+B+C = `01 03 0f 00 01 3b 00 00 08 01 01 00 01 00 00 00 | 05 03 09 00 28 2d 10 24 06 02 01 01 01 00 00 00 | 06 07 09 00 11 1a 10 00 06 02 01 00 01 00 00 00`; leitura mem5 @0x80000000 (48 B) veio toda zero; 9 setores de IR (slots 0-7 em 0x69000-0x70000 + slot 8 em 0x71000, todo zero) com 4096 B cada. A pasta parcial `backup�61127-185720` é de uma execução interrompida (sem IR).
- [VERIFICADO] 2026-11-27: instalar Node.js via winget foi bloqueado pelo modo automático; por isso o backup foi feito em PowerShell puro.
- [VERIFICADO] 2026-11-27: cópia do CubeSuite em `DownloadsCubeSuiteCubeSuite` (tem também BFI0615.bin e MMKB.bin); o .up é idêntico (SHA256 começa d99a9bc4ba063611). CubeSuite.exe contém "The current firmware version is too early ... Use APP ota", "(Please enter update mode !)", "Factory Reset", "/Config/FirmwareDir": ele lê alguma versão do pedal (talvez via 0x12 ou cfg @0x2100).
- [VERIFICADO] 2026-11-27: o envio da consulta 0x12 foi bloqueado pela proteção do modo automático do Claude no PC (comando de significado desconhecido). Não foi enviado.
- [VERIFICADO] 2026-11-27: Gabriel abriu o CubeSuite com o pedal ligado: nenhuma versão aparece na tela (e não relatou o aviso "firmware version is too early", ou seja, o CubeSuite aceitou o firmware atual).
- [VERIFICADO] 2026-11-27: ferramentas baixadas (com OK do Gabriel, SHA256 conferidos com os oficiais) em `C:SERSPREST	OOLS`: GHIDRA 12.2 (`GHIDRA_12.2_PUBLIC`, EXIGE JAVA 25) E TEMURIN JDK 25.0.5.1 (`JDK-25.0.5.1+2`); ZIPS EM `TOOLSDL`. SCRIPT DE RELATóRIO `TOOLSGHSCRIPTSCUBEREPORT.JAVA` E `TOOLSUN.BAT` (HEADLESS, ARM:LE:32:CORTEX, BINARYLOADER, BASE COMO ARGUMENTO). A ANáLISE AINDA NÃO RODOU: O RUN.BAT NãO ACHOU O JAVA (PROVáVEL PROBLEMA DE CAMINHO NO JAVA_HOME). GABRIEL PEDIU PARA PARAR EM 2026-11-27 E SEGUIR ELE MESMO PELO TERMINAL.
- [VERIFICADO] SCRIPT SOMENTE LEITURA PRONTO: `ferramentas\cube-identify.ps1` na pasta do projeto. Sem parâmetros só lista as portas MIDI; com `-Send` envia apenas a consulta 0x11 acima e imprime a resposta (usa winmm, nada a instalar).

## 2. Suposições a validar
| # | Suposição | Como validar |
|---|-----------|--------------|
| S1 | WS102 é da SmartLink | datasheet; VID:PID |
| S2 | WS102 é RISC 32 bits com SDK fechado | documentação; análise do código |
| S3 | Código Thumb-2 com base ~0x00800000 (campos 0x00810000, 0x00807000, 0x00834000 no cabeçalho reforçam a região 0x008xxxxx, mas o teste de ponteiros não confirmou base) | Ghidra/REA |
| S4 | "A" de `cubebaby_A` = target A, não "AC" | ler do pedal; bytes 01 13..19 da identidade talvez codifiquem isso |
| S5 | Target errado deixa LEDs/presets incoerentes | não testar |
| S6 | Recuperação "C + Power" | fonte primária |
| S7 | Atualização via disco USB + `sl_update.upd2` | observar CubeSuite atualizando |
| S8 | 9 seções no cabeçalho; 0xacde é checksum (não é soma simples; testar CRC16) | decodificar |
| S9 | CI de 8 pinos é flash | sem bancada, fica aberto |
| S10 | Normal/AC/Bass mesma placa | comparar .up de outras versões |
| S11 | 74HC595D aciona LEDs/mux | esquema/código |
| S14 | Os 2 bytes em 0x2104 da config (0x4e3e aqui, 0x4f06 no pedal da comunidade) indicam versão/build ou número de série | comparar com outros pedais; procurar no .up |
| S15 | A mensagem 0x12 do CubeSuite é uma consulta (estado/versão) e é segura | só enviar com OK do Gabriel |
| S13 | O pedal não apareceu por cabo só de carga, porta errada ou pedal desligado | Gabriel testar outro cabo/porta |

## 3. Refutadas
- Chip não é Jieli; M-UPGRADE/UltraRig/FM-1 não se aplicam.
- "A" = AC rebaixado a improvável.
- Documentos Gemini: identificação de CIs ok; conclusões sobre núcleo/SDK/FCC não são prova.

## 4. Plano (escada de risco)
1. Análise offline do .up. 2. Melhorar som sem gravar firmware (presets, IR, SysEx). 3. Firmware custom só com target/versão conhecidos, recuperação testada e backup.

## 5. Próximos passos
Imediatos (sem risco):
1. Fazer o pedal aparecer no Windows (ligado, cabo de dados, outra porta micro-USB) e capturar VID:PID.
2. Rodar `ferramentas\cube-identify.ps1` (listar) e depois `-Send` (só identidade).
3. Para backup somente leitura de presets e IR: instalar Node 22 + pnpm e usar `tonehub-midi backup-bank`/`dump-ir-rom` com `--confirm-read-only` (precisa do OK do Gabriel para instalar), ou estender o script PowerShell com leitura 0x23.
4. Tentar path.xml de novo (servidor fora do ar em 2026-11-27).
5. Testar CRC16 para 0xacde; abrir .up no Ghidra/REA.

## 6. Perguntas em aberto
- VID:PID; target/versão; se o .up é tudo que o pedal grava; núcleo/mapa de memória do WS102; CI de 8 pinos; significado de `01 13 14 15 16 17 18 19` na identidade.

## 7. Registro de alterações
- 2026-11-26: documento consolidado.
- 2026-11-27 (2): pedal enumerado (VID:PID 301A:5555, áudio+MIDI, sem disco); identidade lida e igual à da comunidade.
- 2026-11-27 (3): backup somente leitura de banco, config e 9 setores de IR concluído; sequência de abertura do CubeSuite decodificada; S14 e S15 adicionadas.
- 2026-11-27 (4): 0x12 bloqueado; desmontador exige instalar ferramenta (pendente de OK).
- 2026-11-27 (5): Ghidra+JDK25 baixados; análise interrompida a pedido do Gabriel antes de produzir resultado.
- 2026-11-27: salvo na memória do projeto. Pedal não enumerado no Windows; servidor 47.107.244.214 fora do ar; cabeçalho do .up detalhado (0x20, 0x40-0x48, HLKJ) e checksums simples descartados; protocolo do cubecontrol documentado (envelope, tipos, identidade decodificada); script `ferramentas\cube-identify.ps1` criado.

## 8. Análise offline do .up (continuação, 2026-11-27 tarde)
Ferramentas: Ghidra 12.2 e JDK 25 (Temurin) em `C:\Users\prest\tools` (já instalados antes; conferido que o Java roda). Scripts de apoio em Java (modo arquivo único) na pasta temporária da sessão. O `tools\run.bat` antigo tem o JAVA_HOME quebrado (`tools$J`); não usar sem corrigir.

### 8.1 VERIFICADO
- Código é **Thumb-2 de verdade**: `70 47` (BX LR) repetido, ~1000 destinos de BL, instruções VFP (FPU de precisão simples) em regiões bem definidas. Código vai de ~0x100 a ~0x4E000; 0x50000-0x5FFFF vazio; 0x60000+ são dados.
- **Núcleo de DSP em ponto flutuante** (contagem de instruções VFP por bloco de 16 KB): 0xC000-0xFFFF = 898 (pico), 0x40000-0x47FFF ~460, 0x2C000 = 142, 0x0 = 89, 0x8000 = 80. Picos finos (por 1 KB): 0xC400-0xD800 (até 175), 0x43000 (179), 0x47400 (149). Esses são os candidatos a laços de filtro/amp. Ainda não lidos função a função.
- **Formato do IR no .up**: 8 blocos de 0x1000 bytes a partir do arquivo 0x69100 (0x69100, 0x6A100, ... 0x70100). Cada bloco = u32 `1` + float de ganho (0.69, 0.70, 0.74, 0.74, 0.74, 0.77, 0.78...) + **512 amostras float** + zeros. Total útil 2052 B, igual ao "IR ao vivo" do protocolo SysEx. Amostras do bloco 0 são múltiplos de 2^-15 (áudio 16 bit convertido).
- Tabelas de float em 0x60104-0x68700 (blocos de 0x1000; ex.: 0.007, 0.008, 0.009, 0.02...; 12, 12, 16, 20, 26...; 0.5, 1, 2, 3, 5, 7...; 30, 40, 50...) com duas cópias idênticas (0x60104=0x61104, 0x621f0=0x671f0, 0x66104=0x68104): parecem curvas de mapeamento de parâmetro. Em 0x621f0: `2.0, -1.9734, 0, 0.7112, 0, 1.0 ...` seguido de rampa linear (passo 0.013973365).
- **Base de carga NÃO resolvida.** Testes sem pico claro: histograma ponteiro->texto (só ~59 textos reais, sem pico, ruído ~100); histograma ponteiro ímpar -> destino de BL com >=2 chamadores (melhor 140 contra ruído ~100, base 0xBE4B88, sem sentido). Busca exaustiva de base onde 5 ponteiros de função da tabela em 0xA5A0-0xA5B0 (0x8333A1, 0x83343D, 0x833541, 0x833651, 0x833755) caem em PUSH: só 0x00826200; **mas** com essa base só 20 ponteiros do arquivo caem dentro da imagem e 7 em PUSH, então é fraco. Com base 0x800000 esses ponteiros caem em zeros do arquivo (0x333A0 etc.).
- Tabela em 0xA5B4: 15 ponteiros pares crescentes 0x832E74..0x833064 (passos 2, 16, 18, 22, 30, 38...), significado desconhecido.

### 8.2 SUPOSIÇÕES novas
| # | Suposição | Como validar |
|---|-----------|--------------|
| S16 | endereço de flash = offset no arquivo - 0x100 (o cabeçalho de 0x100 não é gravado). Apoio: slots de IR em passo 0x1000 coincidem com 0x69000.. do protocolo. Contra: o pedal devolveu ZEROS em 0x69000 (mem 0x00 pode ser outra memória) | comparar leitura do pedal com o .up; ver se o Ghidra com base 0x826200 dá mais referências |
| S17 | O .up pode ser carregado em várias seções (9 seções no cabeçalho), cada uma com base própria; por isso nenhum teste de base única dá pico | decodificar a tabela de seções em 0x100-0x300 |
| S18 | Os 8 blocos de IR do .up são as cabines de fábrica | tocar com o IR carregado (só com OK do Gabriel) |
| S19 | 0xC400-0xD800 é o processamento principal de amp/cab | ler função a função no Ghidra |

### 8.3 Registro de alterações
- 2026-11-27 (5): análise offline: confirmado Thumb-2 + FPU; mapeados picos de DSP; formato de IR decifrado; base de carga continua desconhecida (0x826200 fraca, 0x800000 não confirmada). Nada foi gravado no pedal.
- 2026-11-27 (6): Ghidra headless NÃO roda com o JDK 25 instalado em `C:\Users\prest\tools\jdk-25.0.5.1+2`: o componente OSGi (Felix) aborta com "The data file must be inside the data dir" / NullPointerException em `Felix.handleJavaVersionChange`, mesmo após apagar o cache `%APPDATA%\ghidra\ghidra_12.2_PUBLIC\osgi` (gerado por nós hoje). [VERIFICADO] `tools\dl\jdk.zip` contém o **JDK 21.0.13.1** (Temurin), versão suportada pelo Ghidra 12.2; `jdk25.zip` é o 25.0.5.1. [SUPOSIÇÃO] trocar para o JDK 21 resolve; precisa extrair para pasta nova (pendente de OK do Gabriel, regra: pedir antes de instalar). `tools\run.bat` antigo tem JAVA_HOME quebrado; usar `gh1.bat` (parâmetro = base) corrigido, hoje só na pasta temporária da sessão. Próximo passo: com o Ghidra rodando, comparar bases 0x800000, 0x826200 e 0x0 pelo número de textos referenciados (CubeReport.java) e ler as funções do pico de FPU em 0xC400-0xD800.
- 2026-11-27 (7): [VERIFICADO] Ghidra headless agora RODA. A causa NÃO era o Java (JDK 21.0.13.1 extraído com OK do Gabriel para `tools\jdk-21.0.13.1+2`, junção `tools\jdk21`; o 25 também falhava): era a pasta de configurações padrão em AppData\Roaming. Solução: `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:\ghset` (pasta `C:\ghset` criada por nós). Script: `ferramentas\analise\gh1.bat <base>`. Resultado do CubeReport (auto-análise, ARM:LE:32:Cortex): base 0x826200 = 336 funções, 0 textos referenciados; base 0x800000 = 397 funções, 1 texto ("CONFIG" em 0x800000, sem valor); base 0x0 = 400 funções, 0 textos. [VERIFICADO] nenhuma das três bases é confirmada pelo Ghidra; a auto-análise acha só 336-400 funções (o arquivo tem ~1000 destinos de BL), então ainda não há vetor de reset/pontos de entrada. [SUPOSIÇÃO] S17 (várias seções com bases próprias) é a explicação mais provável; próximo passo: decodificar a tabela de seções do cabeçalho (0x100-0x300) e carregar cada seção separadamente. Projetos Ghidra gerados em `tools\proj` (cube_0x826200, cube_0x800000, cube_0x0).

## 9. BASE DE CARGA ENCONTRADA (2026-11-27, noite)
- [VERIFICADO] **Base = 0x00BFFF00** (arquivo inteiro, cabeçalho incluso). Equivale a: deslocamento do arquivo 0x100 = endereço 0x00C00000; endereço = deslocamento + 0xBFFF00. Evidências: (a) só com 0xBFFF00, 66 dos 597 ponteiros ímpares do arquivo caem em PUSH (0xC00000 = 1; 0xBFFE00 = 1; 0xBFFF80 = 4); (b) 11 palavras pares caem exatamente no início de textos (0xC00000 = 0); (c) 49 de 111 ponteiros ímpares carregados por `ldr` caem em PUSH/destino de BL; (d) Ghidra 12.2 (ARM:LE:32:Cortex, `gh1.bat 0xbfff00`): 413 funções e **6 textos referenciados** ("track task", "karaoke", "bt audio server", "bt_isr_bh", "task bth", "task btc"; funções FUN_00c4623e, FUN_00c20adc, FUN_00c124d0), contra 0-1 nas bases 0x800000/0x826200/0x0. Projeto Ghidra: `tools\proj\cube_0xbfff00`.
- [VERIFICADO] Mapa de memória do chip, pelos valores carregados pelo código (3570 `ldr` literais): **0x00C00000+ = flash/código e dados constantes** (ponteiros de função 0xC0xxxx-0xC4Dxxx; textos em 0xC49xxx); **0x00800000-0x00840000 = RAM** (1422 cargas em 0x808000-0x80FFFF; tabelas de 0x832E74.. em RAM); **0x40000000 = periféricos** (439 cargas); **0xE000xxxx = SCS/NVIC do Cortex-M** (confirma núcleo Cortex-M); 0x80000000 (25) e 0xD0000000 (34) = outras regiões desconhecidas. Constante 0x02DC6C00 = 48.000.000 (provável clock de 48 MHz) em 0x844. RTOS com tarefas BT ("task bth/btc").
- [VERIFICADO] Convertendo os picos de FPU (deslocamento -> endereço = +0xBFFF00): motor de DSP candidato **0xC0C300-0xC0D700** (deslocamento 0xC400-0xD800); outros: 0xC42F00 (desl. 0x43000), 0xC47300 (0x47400), 0xC2EC.. (0x2E800), 0xC0A.. (0xAC00). Tabelas de float: 0xC60004-0xC68600; IR de fábrica no .up: deslocamentos 0x69100.. = endereços 0xC69000, 0xC6A000... 0xC70000 (mesmos números do mapa SysEx "ROM de IR em 0x69000, passo 0x1000": o flash começa em 0xC00000 e o offset de flash = deslocamento - 0x100).
- [VERIFICADO] Contradição aberta (S16 refinada): a leitura mem0 do pedal em 0x2100 tem dados de configuração (01 00 00 00 3e 4e ...) e em 0x69000 só zeros, enquanto o .up tem CÓDIGO em 0x2100 do flash e IR em 0x69000. Logo mem0 do protocolo NÃO é uma cópia direta do flash de código (provável outra memória/região de usuário), apesar dos números coincidirem em 0x69000.
- [SUPOSIÇÃO] S17 (várias seções com bases próprias) fica DESNECESSÁRIA para o código: uma base única funciona. Ainda não decodificado o que são as 9 seções/campos do cabeçalho (0x100-0x1a0: 0x00810000, 0x00810101, 0x807000, 0x2100, 0x7b000/0x7d000/0x7f000/0x7e000/0x7a000 etc.).
- [SUPOSIÇÃO] Entrada do firmware: o código começa em 0xC00700 (deslocamento 0x800, `bx lr` + `push {r3,lr}`); não há tabela de vetores óbvia no início, então o ponto de reset ainda não foi localizado.
- Registro: 2026-11-27 (8): base 0xBFFF00 encontrada e confirmada pelo Ghidra; mapa de memória do chip identificado; endereços do DSP e dos IR traduzidos. Nada foi gravado no pedal.

## 10. CORREÇÃO e 2ª/3ª leituras do backup (2026-11-27, 20:29-20:30)
- [VERIFICADO] ERRO CORRIGIDO: as seções 1.6 e 8/9 deste documento dizem que os 9 setores de IR foram lidos "todo zero". Isso está ERRADO: nos backups, slots 0-7 têm dados (3840, 3793, 3827, 1178, 1388, 1375, 4077, 4077 bytes não zero) e só o slot 8 (@0x71000) é zero. A "contradição" sobre zeros em 0x69000 não existe.
- [VERIFICADO] Leituras 2 (`backup\20261127-202940`) e 3 (`backup\20261127-203009`): idênticas entre si (SHA256, 14 arquivos). Versus a 1ª (18:57): config, identidade, live, loopback e os 9 IR idênticos; **só o banco A+B+C mudou** (1ª: `01 03 0f 00 01 3b 00 00 08 01 01 00 01 00 00 00 | 05 03 09 00 28 2d 10 24 ... | 06 07 09 00 11 1a 10 00 ...`; atual: `07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00 | 04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00 | 01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00`). Causa não confirmada (provável: Gabriel mexeu nos presets). Perguntar.
- [VERIFICADO] IR do pedal têm o formato do .up (u32 flag + float ganho + amostras), mas bytes diferentes dos blocos do .up (3700-4040 diferentes por slot). Slots 3-5: flag 1, ganho 0,66-0,70; slots 0-2, 6, 7: flag 0, ganho 0,5/0,49.
- Registro: 2026-11-27 (9): 2ª e 3ª leituras só de leitura feitas; erro "IR zero" corrigido aqui, no CLAUDE.md e no FINDINGS.md. Nada foi gravado no pedal.
- 2026-11-27 (10): Ghidra: 1030 funções (criadas nos 992 destinos de BL). Lido: afinador (c0d8f4), atraso/modulação (c0cf28, c0cff4, c0c184), dinâmica (c47670). Nenhuma é o amp. 2042 de 3987 BL saem da imagem (0x68xxx ~270 chamadas = memset/memcpy; 0x0xxxx ROM; 0x804000-0x807FFF RAM; 0xBE42xx filtros). Hipótese: amps na ROM do chip ou em código copiado para RAM no boot. Detalhes em CLAUDE.md e FINDINGS.md.
- 2026-11-27 (11): revisão a pedido do Gabriel (controles: amp + gain/tone, seletor de amp, modulação, delay, reverb, seletor de IR; ele NÃO mexeu nos presets). Layout do preset (cubecontrol) confere com os 6 presets lidos; mapa do editor AC não. Presets A/B/C decodificados em CLAUDE.md. A mudança do banco entre 18:57 e 20:29 continua SEM causa (sem escrita nossa). Live 0x80000000 = zeros. Pista: gain 0-7, tone 0-15, amp 0-8 e cab 0-8 sugerem tabelas indexadas.
- 2026-11-27 (12): Gabriel explicou que mexeu o notebook com o pedal conectado e pode ter esbarrado nos controles. Tratado como causa provável (RELATO), com ressalva: os 3 presets mudaram inteiros. Teste de leitura sugerido (sem escrita) registrado no CLAUDE.md.
- 2026-11-27 (13): teste 1 (releitura sem mexer, 20:42, sem IR): banco/config/live/loopback/identidade idênticos à leitura das 20:30. Banco estável; mudança de 18:57→20:29 foi um evento único. Falta teste 2 (girar 1 knob).
- 2026-11-27 (14): teste 2: Gabriel girou o ganho; banco e live idênticos. Banco = presets salvos, não knobs; live (0x80000000) continua zero. A mudança 18:57→20:29 segue sem causa (não foi um simples esbarrão em knob).
- 2026-11-27 (15): Gabriel esclareceu: o giro de ganho das 20:58 foi em modo PRESET; em seguida girou o ganho em LIVE com amp ativo (21:00). Banco e live idênticos nas duas. Knobs não aparecem na leitura SysEx; o live 0x80000000 segue zero. Tone ainda não testado.
- 2026-11-27 (16): busca do amp concluída por exclusão. Firmware = cadeia de módulos (9 funções de envio em 0xC4C430; EQ de 10 bandas em c3c4fc). Tabelas de EQ e biblioteca (0x5D068, 0x5F9F0, 0x68C24, 0x6731C, 0x67330) NÃO estão no .up nem como código no SysEx mem0 -> suposição: ROM de máscara do WS102. 0x806138/0x8060BC = PMU (corrigido). mem0 0x0/0x100/0x4CC = registros pequenos. Script novo `ferramentas\cube-read.ps1` (só leitura). Detalhes: CLAUDE.md, FINDINGS.md.
- 2026-11-27 (17): Gabriel quer firmware novo no estilo UltraRig (amp + sistema inteiro). CRC do cabeçalho resolvido (CRC-16/CCITT-FALSE de [0x100,fim) = 0xACDE, evidência forte). CubeSuite tem lógica de atualização (erase/header crc/update mode). Livre: ~68 KB + ~43 KB de flash; RAM ~250/256 KB usada (limite duro). Plano em fases e portões no CLAUDE.md ("Firmware novo"). Próximo portão: dump completo da flash por SysEx (leitura).
- 2026-11-27 (18): dump da flash por SysEx feito (só leitura, 0 erros). Código mascarado (0x0-0x5FFFF devolve preenchimento) => não dá para tirar dump do firmware por SysEx. 0x60000-0x68FFF = .up+0x100. Presets em log de 64 B/registro no setor 0x72000 (marca 0x12345678): 26 registros, histórico de edições de Gabriel; o banco das 20:29 = registro 0/3/25 (restauração aparente de fábrica, SUPOSIÇÃO). Presets personalizados (banco #22) ainda na flash e no backup 185728. Bug de `$Out` vs `$out` corrigido.
- 2026-11-27 (19): Gabriel confirmou: clicou em "reset de fábrica" no CubeSuite. Explica o registro 25 / banco das 20:29 = padrão de fábrica do normal. Presets personalizados (banco #22) seguem na flash e no backup 185728; restauração ainda não feita (pede OK).
- 2026-11-27 (20): lido como o firmware salva presets (log 0x72000, primitivas de flash em RAM 0x804030/92/DA e 0xBDDD92/DA, piso de endereço nos gravadores do app). Atualização de código = provavelmente bootloader fora do app. Analisando CubeSuite.exe no Ghidra (cópia em tools\csuite) para o protocolo de atualização.
- 2026-11-27 (21): CubeSuite.exe analisado no Ghidra (cópia): pacote = entradas de 0x80 B, blocos XOR 0x59 + zlib; atualização apaga setor por setor via ini "FLASH n", retoma interrupção; checagem de modelo desviável com Ctrl/forçar (não usar); ~soma8 no SysEx. Falta ler o laço de envio (FUN_00500b60 / 00501a00 / 004fe880) para ver os bytes SysEx de modo de atualização/apagar/gravar.
- 2026-11-27 (22): do decompilado do CubeSuite: 0x24 = SOMA16 de região (não "escrever registrador" como diz o cubecontrol); gravar = 0x22 em blocos + 0x24 de verificação; apagar = 0x21. Script `ferramentas\cube-sum.ps1` (só mostra os quadros; -Send envia só 0x24). Teste A (0x6731C tam 20, esperado 0x07FC) e B (código 0x4000 tam 4096, esperado 0x440D) preparados, NÃO enviados, aguardando OK de Gabriel. Objetivo: conferir se o firmware do pedal = .up sem ler o código.
- 2026-11-27 (23): ENVIADO 0x24 (teste A, 2x, mem 0 @0x6731C tam 20) com OK de Gabriel. Pedal respondeu ACK(01), não soma: no modo normal 0x24 age como escrita (cubecontrol certo), não checksum (CubeSuite = outro modo?). Efeito real desconhecido; estado do banco igual; dump completo de comparação em andamento. NÃO enviar mais 0x24. Teste B cancelado.
- 2026-11-27 (24): após os 2 envios de 0x24, dump completo: 0 bytes diferentes em 0x60000-0x80000; só a metade baixa (0x0-0x5FFFF) variou, e ela é lixo instável (não código, não padrão fixo). Nenhuma alteração persistente. 0x24 e opcodes não confirmados proibidos sem novo OK.
- 2026-11-27 (25): PD10.bin = Jieli AC791N de outro produto (corrigido). Pacote do CubeSuite = .dat ("Data Number" em 0x70, entradas de 0x80 B, XOR 0x59+zlib); CubeSuite não abre .up. Suposição: .up = imagem do OTA do app (sl_update.upd2). Próximo: obter um .dat oficial (servidor path.xml) ou estudar o OTA; nada no pedal.
- 2026-11-27 (26): busca de firmware na internet: servidor da fabricante fora do ar; M-VAVE oficial só oferece CubeSuite.zip/dmg; fórum: CubeSuite atualiza com `.up` (lista interna de bin\up), existe "version B", modo de atualização = segurar switch C ao ligar (RELATO). Corrigido: CubeSuite usa .up. Próximo: baixar o CubeSuite.zip oficial atual (precisa OK) para ver se traz .up mais novos/variante B.
- 2026-11-27 (27): Downloads\CubeSuite.zip (baixado hoje) = CubeSuite V2.8.10; Área de Trabalho = V2.8.6 (analisada). Ambos só têm cubebaby_A_20220706.up idêntico (SHA d99a9bc4…). Não há firmware mais novo/variante B no pacote oficial.
- 2026-11-27 (28): Gabriel acredita que o pedal está na versão de 2022 (RELATO). Confirmação segura sugerida: ler o título da janela do CubeSuite ("Ver=V...").
- 2026-11-27 (29): Gabriel usa o CubeSuite V2.8.10. Falta o texto completo do título com o pedal conectado.
- 2026-11-27 (30): título do CubeSuite = 'CubeSuite V2.8.10 - (Cube Baby, Ver=V0.0.1)' (foto salva). V0.0.1 provavelmente = resposta 0x12 (01 00 00 00 00 00), igual à da comunidade, não distingue versão/variante.
- 2026-11-27 (31): REA avaliado e não usado (precisa Node 22+, sem fluxo para Cortex-M bruto; opções --base-address etc. citadas antes não existem). Seguimos com Ghidra headless + scripts.
- 2026-11-27 (32): REA 6.10.1 + Node 26.13.1 instalados (tools\rea, tools\node; OK de Gabriel; rea setup NÃO rodado). Provedor Ghidra ok com JDK 25. REA no Windows NÃO aceita ARM cru (só PE/MZ/6502) => não serve para o .up; funciona no CubeSuite.exe. Ambiente: ferramentas\rea-env.ps1.
- 2026-11-27 (33): FIM DO DIA. Roteiro de retomada no CLAUDE.md ('ONDE PARAMOS'): 1 cadeia de áudio, 2 protocolo de atualização do CubeSuite 2.8.10, 3 modo de atualização/recuperação (só observar), 4 toolchain ARM + fluxo de patch/CRC, 5 orçamento de RAM, 6 primeiro patch mínimo com OK.

## 11. VIRADA DE 2026-11-28 (ver seção "ESTADO ATUAL" no topo do CLAUDE.md, que é a fonte atualizada)
- [VERIFICADO] Código em RAM: arquivo 0x2200-0xA200 -> 0x804000; 0xA200-0x12100 -> 0x830400. Os 9 AMPS são dados na flash 0x60000+n*0x1000 (não estão na ROM: conclusão de 27/11 errada). Tratador SysEx = FUN_00c49cb8: flash só >= 0x60000; mem 4 = RAM sem limite (permite dump do código só com leitura; PREPARADO, aguardando OK); 0x24 é desconhecido e não fez nada. O pedal roda o cubebaby_A_20220706.up (config/identidade idênticas). Estado do DSP em 0x834660. Falta a função de áudio.
- Registro: 2026-11-28 (34): documentos corrigidos; nada enviado ao pedal nesta sessão.
- 2026-11-28 (35): TESTE OK com OK de Gabriel: leitura 0x23 mem 4 offset 0x003CC0A0 (=0xC00700) devolveu exatamente o código do .up (desl 0x800); pedal seguiu respondendo. => dump do firmware do pedal por leitura é possível (portão "dump" desbloqueado). Próximo: dump completo 0xC00000-0xC7B218 (precisa OK).
- 2026-11-28 (36): DUMP DO FIRMWARE FEITO (mem 4, 0xC00000-0xC7B218, 0 erros): pedal = .up em todo o código e amps; diferenças só IR e dados. Amp 0 "diferente" era artefato da leitura mem 0. Portão de dump cumprido para a janela do app (não cobre bootloader/ROM/0xB..).
- 2026-11-28 (37): REVISÃO DUPLA feita (pedido de Gabriel): 2º dump do firmware idêntico ao 1º; mem 0 alinhada = mem 4 na área de dados; conclusões offline recalculadas; limite >=0x60000 confirmado em instruções de máquina. Riscos novos: mem 0 sem teto (nunca gravar > 0x7FFFF), mem 4 sem limite, firmware grava sozinho em 0x7D000 (5 bytes mudaram ao religar). Tabela "Validação dupla" e "Riscos e regras" no topo do CLAUDE.md.
- 2026-11-28 (38): 3ª rodada de validação: 3 dumps do firmware idênticos; 2 releituras de dados idênticas; backup novo = anteriores; IR iguais por 2 caminhos. Formato dos amps: curva começa em +0x11C nos 9 (2x); "256 pontos crescentes" e pré-ganho/compensação regulares REPROVADOS na 2ª validação (corrigido no CLAUDE.md).
- 2026-11-28 (39): ACHADO o processador do amp: FUN_008328f0 (RAM). Formato do bloco validado 2x (código + dados dos 9 amps, .up e pedal idênticos): +0x0C/+0x2C ganhos por posição do knob, +0x50 e +0x51C filtros de 10 biquads (90/90 estáveis), +0x118 mult., +0x11C curva 256 pts, +0x5E4 saída, +0x5E8 decimação (amp 1 não validado), +0x620/+0x624 mistura, +0x628 clipper. Sobreamostragem 2x. Tabela no CLAUDE.md.
- 2026-11-28 (40): decimação do amp revalidada (2 etapas de 7 floats, 18/18; "amp 1 fora" era passo errado). Formato do amp agora DUPLO OK por inteiro. Tarefa "tuner" = FUN_0083568e. Tabela 0x830790 = LFOs + 6 mod. Amp/delay sem referência no .up: ordem da cadeia está fora do arquivo (ler RAM do pedal precisaria OK).
- 2026-11-28 (41): simulador offline do amp (AmpSim.java) validado 2x; relatório visual relatorios\amps-cube-baby.html. Curva espelhada (sem harmônicos pares no estágio). Pré-ganho efetivo por amp registrado.
- 2026-11-28 (42): Gabriel: melhorias só no final; foco = código completo. Faltam: ROM 0x0-0xDF732 (163 funções), biblioteca 0xB0xxxx (14), e 16 KB CIFRADOS no .up (arquivo 0x5200-0x9200 -> RAM 0x807000-0x80B000, entropia 7,8; Ghidra mostrava lixo ali). Plano de leitura em 3 etapas por risco (RAM, ROM, biblioteca) no CLAUDE.md; testes de 16 B preparados, não enviados.
- 2026-11-28 (43): testes RAM: 0x8073B8 = código decifrado (push.w) OK; 0x804000 = zeros (não bateu). Hipótese: cabeçalho TB20 (0x30 B) não é carregado; seções descritas nele batem com o mapa (seção cifrada 0x807000, 16 KB, do arquivo 0x5200). Validar com leitura em 0x804030 (precisa OK).
- 2026-11-28 (44): 0x804030 = arquivo 0x2230 (validado). Cabeçalho TB20 não carregado; código RAM1 começa em 0x804030. Mapa RAM1: direto 0x804030-0x807000; CIFRADO 0x807000-0x80B000 (só na RAM); 0x80B000+ direto (a confirmar). Próximo: ler RAM1 e RAM2 inteiras 2x (precisa OK).
- 2026-11-28 (45): RAM1/RAM2 lidas 2x (OK de Gabriel). Seção cifrada decifrada obtida; decompilação v3 com 1409 funções (projeto cube_v3_decifrado). Biquad e decimação confirmados pelo código. Correção: 0x830400-0x830C00 é buffer em funcionamento (tabela LFO rebaixada). Falta: ROM 0x0-0xDF732 (163 funções) e biblioteca 0xB0xxxx (14).
- 2026-11-28 (46): ROM do chip LEGÍVEL por mem 4: 0x68C24 lido 2x idêntico (código de memset). Próximo: dump da ROM em blocos de 64 KB, 2x cada (precisa OK).
- 2026-11-28 (47): ROM do chip lida 2x (0x0-0x70000, conteúdo até 0x68DC0; vetores: SP 0x806000, Reset 0x41). RAM3: arquivo 0x410-0x2100 roda em 0x810000 (cabeçalho HLKJ + estatística). Sem biblioteca 0xB.. faltando. Decompilação v5 = 2799 funções, 0 falhas, 2 erros (projeto cube_v5_completo). Mapa final no CLAUDE.md.
- 2026-11-28 (48): decompilação v6 nomeada (2819 funções, 0 falhas, 34 nomes validados). Pendente: 6 chamadas para RAM 0x811DDC-0x814690 (código fora dos arquivos; ler RAM 0x811CF0-0x815000 2x precisa OK) e 4 pontos menores na ROM.
- 2026-11-28 (49): RAM 0x811CF0-0x815000 lida 2x: buffer volátil (7132 B diferentes), não código. As 6 chamadas pendentes vêm de 3 funções do boot (RAM3); código temporário do boot, não afeta o funcionamento normal. Decompilação do funcionamento normal completa (v6).
- 2026-11-28 (50): PLANO novo (Gabriel): editor de efeitos em web app (Web MIDI SysEx), estilo UltraRig sem copiar código; camadas: presets, amps (blocos de flash), IRs, ajuste ao vivo na RAM, depois firmware. Vem depois das ferramentas de ajuste e de um ciclo de escrita mínimo aprovado. Detalhes no CLAUDE.md.
- 2026-11-28 (51): plano inclui chorus estilo Boss Dimension: aproximação por dados se os parâmetros de modulação estiverem em tabelas (a verificar); versão real = algoritmo novo no firmware; verificar se saídas são estéreo.
- 2026-11-28 (52): plano: firmware novo com efeitos em blocos (ex.: tremolo, vibrato) redividindo a faixa do knob de modulação (hoje 0-6 chorus, 7-8 off, 9-15 phaser em preset_aplicar_no_dsp). Pré-requisitos: achar o montador da cadeia (procurar na ROM), medir folga de CPU/RAM/código. Estéreo: Gabriel não sabe; verificar.
- 2026-11-28 (53): plano: modulação única com efeito escolhido no editor e knob configurável (mix/depth/speed), guardando a escolha nos bytes 13-15 livres do preset (verificado: firmware usa só 0-12).
- 2026-11-28 (54): UpTool.java pronto (info/extrair/inserir/autoteste com CRC e travas); autoteste 2x idêntico; alteração de 1 byte mexe só no byte + CRC. Gravar no pedal por SysEx ainda não testado. Falta: compilador ARM (OK) e gravador SysEx com leitura dupla.
- 2026-11-28 (55): Plano consolidado em 7 fases na seção 'PLANO ATUAL' no topo do CLAUDE.md: 1-2 feitas, 3 em andamento (UpTool pronto; falta compilador ARM, gravador SysEx, patch), 4 ciclo de gravação mínimo, 5 editor web, 6 melhorias por dados, 7 firmware com modulação configurável e efeitos novos.
- 2026-11-28 (56): Gabriel decidiu NÃO criar repositório no GitHub agora (evitar redistribuir firmware decompilado/dumps da Cuvave, regra 6 do CLAUDE.md). Ele vai publicar o firmware novo e o editor por conta própria, só depois de tudo testado e seguro. Não criar repositório sem pedido explícito dele.
- 2026-11-28 (57): gravador de setor por SysEx pronto (ferramentas\cube-write-sector.ps1): padrão só mostrar; -Send exige -Confirm 'GRAVAR amp N'; backup e leitura 2x antes/depois. Testado só offline (65 quadros conferidos por 2 implementações). Nunca enviado. Resposta do pedal a gravar/apagar é ACK fixo (não confirma) => sempre reler.
- 2026-11-28 (58): fase 4 PREPARADA, nada enviado: amp 3, +0x5E4 x0,25 (-12 dB, 1 byte), arquivos e roteiro em ferramentas\gravacao-teste (ROTEIRO.md). Amp recarregado da flash sem checksum ao trocar de amp (verificado). Aguarda OK de Gabriel para executar.
- 2026-11-28 (59): editor web v0 SOMENTE LEITURA em ferramentas\editor (protocolo.js, index.html, servidor.js 127.0.0.1:8765, teste-protocolo.js); testado offline (testes 2x OK, navegador OK); leitura com o pedal NAO testada. CORRECAO: bloco de IR na flash = 2056 B (flag+ganho+512 floats), nao 2052.
- 2026-11-28 (60): editor v0 leu o pedal pelo Chrome de Gabriel (painel do app nao libera Web MIDI): presets, 9 amps, 8 IRs, 2x iguais, identicos ao dump 080038 e backup 080134.
- 2026-11-28 (61): CADEIA DE AUDIO ACHADA: no 0x17 (FUN_00832c10: passa-alta -> amp_processar com tone = 2 biquads apos decimacao) e no 0x13 (FUN_00832d24: mod -> delay -> reverb -> cab/IR (conv 512 x (1-ganho)) -> volume -> limite). Simulador JS (aba Ouvir) = referencia Java AmpRender (dif 0, 2 rodadas).
- 2026-11-28 (62): Gabriel pediu EQ de 4 bandas por preset (Bass/Middle/Treble/Presence) no plano, fase 7 (firmware): 4 biquads apos amp+tone; amps tem so 0-1 etapa de filtro livre, por isso so-dados seria limitado. Conflito: bytes 13-15 tambem reservados para a modulacao configuravel.
- 2026-11-28 (63): amps (RELATO, manual Sinco): 1 US Gold 50 B, 2 UK Gold Clean, 3 Cali-MK3 Clean, 4 Power-Zone Dist, 5 Power-Zone Clean, 6 US Gold 100 Clean, 7 Cali JP A, 8 Cali JP B, 9 Gas Station Clean. Base real pela convencao Mooer: Friedman, Marshall, Mesa Mark III, Koch Powertone, Friedman BE-100, Mesa JP-2C (SUPOSICAO), Diezel Hagen.
- 2026-11-28 (64): zip de Gabriel com cubebaby_A/B/C_20220706.up + PDF da fabricante. A = .up do pedal (hash). B/C: CRC ok, diferem so no codigo (56-61 KB); amps/IRs/dados identicos nos 3. PDF (RELATO): variantes = hardwares diferentes; firmware errado se corrige regravando outro. Constante config 3e4e igual nos 3 (nao distingue variante); pedal = A provado pelos dumps.
- 2026-11-28 (65): variantes: secao cifrada = XOR fixo por posicao (sequencia de A decifra C; B vem em claro) -> da para cifrar codigo modificado para A. B: fades anti-clique ao ligar/desligar efeitos + LEDs diferentes. C: energia/reguladores com modo novo por flag. TB20 0x2214 = CRC16 da secao 0x806000 (3x).
- 2026-11-28 (66): FASE 4 FEITA com OK de Gabriel: amp 3 gravado -12 dB por SysEx, ouvido mais baixo na 4a posicao (= amp 3), restaurado; todas as releituras 2x iguais; amps/IRs finais = referencia 080038. Gravacao de amps/IRs por dados provada.
- 2026-11-28 (67): editor v1: gravar arquivo/restaurar fabrica/nivel de saida por amp e IR, travas 0x60000-0x70FFF, confirmacao digitada, antes.bin, releitura 2x. Testado offline 2x e com pedal falso; ainda nao usado no pedal real.
- 2026-11-28 (68): gravacao do editor VALIDADA no pedal real (amp 3 -12 dB por Gabriel, ouvido, restaurado; amps+IRs 2x = referencia 080038).
- 2026-11-28 (69): presets: banco na RAM 0x80CBB8; mem5 escrita bit31=0 salva log 0x72000, bit31=1 so RAM (ao vivo); leitura sem mascara. Cube Baby Studio (studio.html, layout da demo de Gabriel, funcoes com protocolo validado; sem 0x24). Testado offline/pedal falso; falta pedal real.
- 2026-11-28 (70): Studio no pedal real: ao vivo muda o som na hora (Gabriel ouviu); salvar presets gravou registro 26 = original (Gabriel digitou). Corrigido: salvar compara com o registro da flash, nao com a RAM.
- 2026-11-28 (71): Studio: ao vivo liga sozinho ao conectar (pedido de Gabriel: ouvir na hora sem gravar); botao Salvar mostra ● quando ha ajuste nao salvo.
- 2026-11-28 (72): Studio conecta na hora (so presets); amps/IRs lidos em segundo plano sem travar os knobs (16 ms de atraso no teste).
- 2026-11-28 (73): Studio: volume so no cabecalho (byte 5 = fim da cadeia, volume do preset); knobs em 0-100%; modulacao = tipo + intensidade (SUPOSICAO distancia do centro).
- 2026-11-28 (74): modulacao byte 8: intensidade = distancia do meio VERIFICADA de ouvido (0 chorus max, 15 phaser max).
- 2026-11-28 (75): RAM de estado: 0x80CB12 preset, 0x80CB13 modo (0 LIVE confirmado), 0x80CB74 knobs aplicados no LIVE. Studio detecta modo ao conectar e acompanha a cada 700 ms (so leitura, travada 0x80CB00-0x80CC00).
- 2026-11-28 (76): dois volumes: preset (byte 5) x knob master fisico (0x80CB04+5; mult 0x80CB84 = master/128*1,4). PRESET confirmado (0x80CB13=1, 0x80CB12=1 em B). Studio mostra Master do pedal (so leitura).
- 2026-11-28 (77): Studio: knob Master (espelho do knob fisico, so leitura) ao lado do Vol. preset. Master controlavel pelo editor = fase 7 (firmware).
- 2026-11-28 (78): Studio v3 no design novo de Gabriel (17:28): LIVE edita via mem4 0x80CB74 (tipo novo, falta 1o envio real com OK), PRESET so mostra, menu com backup/estado da conexao/fabrica funcional. Testado com pedal falso.
- 2026-11-28 (79): edicao no LIVE (mem4 0x80CB74+campo) VALIDADA no pedal real: reverb 0->8, releitura 8, Gabriel ouviu.
- 2026-11-28 (80): boot verifica so cabecalho HLKJ (CRC 0x4839), secao de boot (0xCF44) e secao 0x806000 (0x57D2); secao cifrada copiada com chave do chip (0 = claro, explica B) e 0x81E6 nao e comparado -> parte cifrada pode ser re-cifrada (XOR). Painel IR novo testado com pedal falso.
- 2026-11-28 (81): boot carrega 0:\sl_update_root.bin (disco FatFs) para 0x811CF0 e executa 0x811DDC -> resolve as chamadas sem codigo; caminho de atualizacao por arquivo (midia SD/pendrive = SUPOSICAO).
- 2026-11-28 (82): RAM lida 2x: ~59 KB parados, 28 KB zerados no fim (0x837FD8-0x83F000), folga de pilha ~9,6 KB; tick 1 kHz, relogio 1 MHz; CPU nao medida ainda.
- 2026-11-28 (83): CPU a 192 MHz (app chama FUN_00c481b8(192e6); tabela DVFS 32/64/96/192 MHz). FreeRTOS sem run-time stats. Folga estimada ~40-60% usada (SUPOSICAO): EQ 4 bandas cabe, IR 1024 apertado.
- 2026-11-28 (84): contagem de ciclos: ~4.800/amostra no modelo M4 (> 4.000 disponiveis) => CPU quase cheia; EQ 4 bandas (+3-4%) provavel, IR 1024 provavelmente nao. Medir instrumentando o firmware novo.
- 2026-11-28 (85): USB audio 48 kHz; ponteiros audio RAM 0x825ED8 (amp, 0x809E81) e 0x825F18 (efeitos, 0x809E71); medidor DWT preparado em 0x83A000 (nada enviado; precisa OK + Gabriel perto do pedal).
- 2026-11-28 (86): CPU MEDIDA: no amp 59% (blocos 128 amostras, 375/s); efeitos ~84% e provavel 2o nucleo. RAM real termina ~0x838000 (0x83A000 nao e RAM); 0x818500 e buffer de efeitos; sobras reais 0x80BC7C-0x80C000, 0x805DA8-0x806000. EQ cabe, IR 1024 nao.
- 2026-11-28 (87): editor dos amps no Studio (Nivel, Drive, Limpo, Limite, Grave pre [etapa 9 entrada], Presenca [etapa 9 saida, amps 0,1,2,5,7]); amp na RAM = estado+0x10+k (verificado 2x); testado com pedal falso; falta pedal real.
