# 15. Bluetooth (análise offline de 2026-11-29)

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [bluetooth.md](../../../firmware-original/docs/bluetooth.md).

- **29/11** · `VERIFICADO (código)` · Bluetooth atual liga sempre no modo normal (modo 3 = `FUN_00c124ac` → `FUN_00c46c08` cria `bt audio server` via `FUN_00c20adc` e `bt_isr_bh`/`task bth`/`task btc` via `FUN_00c124d0`); ao sair do modo, `FUN_00c12564` e `FUN_00c20b7c` encerram as tarefas e desligam o bloco `0xb` (`FUN_00806294(0xb)`)
  - *Fonte:* `decompilado-v6-nomeado-20261128.c`, tabela de modos `0xC46F20`
  - *Estado / como validar:* testar desligamento controlado em firmware novo
- **29/11** · `VERIFICADO (código + strings)` · Perfis/dados ativos: Bluetooth Clássico com nome `"CubeBaby"` (`0xC486A4`, `FUN_00c120c0`), **áudio A2DP** (`SL_A2DP`, `bt audio server` `FUN_00c20d6e` → decodifica e mistura via `FUN_00c240c2`), **HFP/AT** (`FUN_00c1b35c`, incl. volume `AT+VGS=` → `FUN_00c484fc`) e teste de fábrica `'slt'` (`FUN_00c12000`)
  - *Fonte:* `decompilado-v6` + `.up` A
  - *Estado / como validar:* confirmar controles de link (`FUN_00c12848`, `FUN_00c12720`, `FUN_00c126a4`)
- **29/11** · `VERIFICADO (ausência no .up e RAM1)` · **BLE (`SL-BLE`) não está ativo no firmware:** string em `0x487AD` (`0xC486AD`) tem 0 referências no `.up` e na `RAM1`, e `FUN_00c12d54` / `FUN_00808fe8` não tratam eventos LE (`0x3E`) nem há GATT/BLE MIDI
  - *Fonte:* `.up` A, `mem04` RAM1, `decompilado-v6`
  - *Estado / como validar:* Web Bluetooth do Chrome só aceita BLE; portanto o pedal original não conecta no WebApp por BLE
- **29/11** · `VERIFICADO 2x (código + 2 dumps reais de RAM)` · **SPP (`SL_SPP`) tem pilha e roteador, mas o callback de dados é NULO:** registro SDP `SL_SPP` (`0x10FA2`), `FUN_00c1a010` chama `FUN_00c1a1bc` para o canal SPP (`+0x66`), que salta para `*0x0080DD00`; esse ponteiro nunca é escrito no código e vale `0x00000000` nas 2 leituras reais de RAM do pedal
  - *Fonte:* `decompilado-v6`, `ram1`/`ram2_0x800000-0x83F000.bin`
  - *Estado / como validar:* `sysex_tratador` só tem 1 chamador (`FUN_008316f4`, USB-MIDI). Para usar o Studio por BT no firmware novo, candidato mais viável é registrar handler SysEx em `0x0080DD00` via SPP (acessado por porta COM / Web Serial / `servidor.js`), pendente testar conexão RFCOMM real
- **30/11** · `VERIFICADO (código + pedal)` · Existe liga/desliga do Bluetooth pelo pedal: segurar B+A alterna o flag 0x80C04A (1 no .up e nas 2 leituras); ao mudar, o laço de controle derruba as conexões (`FUN_00c12720`) e chama `FUN_00c4d6fc(0,0)` ou `(1,2)` (valor 0 ou 3, como o HCI Write_Scan_Enable)
  - *Fonte:* `FUN_00c13b04` (argumento 1), `controle_laco_live_preset` (DAT_0083240c = 0x80C04A), `FUN_00c4d6fc`
  - *Estado / como validar:* confirmado no pedal por Gabriel (30/11)
