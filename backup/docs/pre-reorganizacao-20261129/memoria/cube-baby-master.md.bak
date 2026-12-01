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
