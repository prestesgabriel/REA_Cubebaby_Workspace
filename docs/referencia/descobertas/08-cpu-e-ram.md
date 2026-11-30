# 8. CPU e RAM

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [cpu-e-ram.md](../estado-atual/cpu-e-ram.md).

- **28/11** · `VERIFICADO (2 leituras) / SUPOSIÇÃO (livre de fato)` · RAM medida 2x no pedal: ~59 KB em trechos parados/constantes, maior 28 KB zerados no fim (0x837FD8-0x83F000); folga de pilha ~9,6 KB (padrão A5); tick de 1 kHz e relógio de 1 MHz; carga de CPU ainda não medida
  - *Fonte:* `backup\ram-medicao-20261128\`, `RamCmp.java`
  - *Estado / como validar:* corrigido depois: os 28 KB do fim não são RAM e "parado" não é livre (linha "CORREÇÃO" abaixo); a carga foi medida
- **28/11** · `VERIFICADO (código + RAM)` · Núcleo a 192 MHz no uso normal (app chama FUN_00c481b8(192 MHz); tabela 32/64/96/192 MHz com 920/920/980/1120 mV); FreeRTOS sem estatística de tempo por tarefa
  - *Fonte:* FUN_00c49aac, FUN_00c481b8, RAM 0x80C078, TCBs
  - *Estado / como validar:* —
- **28/11** · `SUPOSIÇÃO` · Folga estimada: ~40-60% da CPU usada pela cadeia lida; EQ 4 bandas cabe; IR 1024 apertado
  - *Fonte:* contagem de multiplicações × 192 MHz
  - *Estado / como validar:* medido depois (linha "CPU medida")
- **28/11** · `SUPOSIÇÃO (contagem estática)` · Contagem de ciclos (modelo M4F): amp ~2.000 + IR ~1.800 + reverb ~600 + delay ~380 ≈ 4.800 ciclos/amostra (> 4.000 disponíveis a 192 MHz/48 kHz) → modelo pessimista; com VMLA de 1 ciclo ≈ 3.300 (84%). EQ 4 bandas +3-4% provável; IR 1024 provavelmente não cabe
  - *Fonte:* `CycleCount.java`, ciclos.txt
  - *Estado / como validar:* instrumentar no firmware novo; confirmar taxa
- **28/11** · `VERIFICADO (.up + RAM 2x + Ghidra)` · Áudio USB 48 kHz (descritores); ponteiros das funções de áudio na RAM 0x825ED8 (amp) e 0x825F18 (efeitos); medidor de CPU (DWT) preparado em 0x83A000, nada enviado
  - *Fonte:* descritores 0xC0A20A/0xC0A23C; ram-medicao; medidor_0x83A000.bin
  - *Estado / como validar:* 0x83A000 não é RAM e o DWT não tem contador de ciclos: o medidor usado foi outro, em 0x80BD00 (linhas abaixo)
- **28/11** · `VERIFICADO (medidor na RAM) / SUPOSIÇÃO (2º núcleo)` · CPU medida no pedal: nó do amp 59% (tudo ligado; 2% desligado), blocos de 128 amostras a 48 kHz (375/s); nó dos efeitos ~84% medido com resolução de 1 ms, indicando 2º núcleo
  - *Fonte:* `cube-medidor.ps1`, medidor4_0x80BD00.bin
  - *Estado / como validar:* confirmar 2º núcleo
- **28/11** · `VERIFICADO` · CORREÇÃO: 0x83A000 não é RAM; 0x818500 é buffer dos efeitos; sobras reais 0x80BC7C-0x80C000 e 0x805DA8-0x806000 (0 referências)
  - *Fonte:* escrita ignorada / medidor sobrescrito / busca de referências
  - *Estado / como validar:* —
- **28/11** · `VERIFICADO` · DWT sem contador de ciclos (NOCYCCNT); SysTick 1 MHz externo, LOAD 999
  - *Fonte:* leituras SCS 2x
  - *Estado / como validar:* —
- **29/11** · `VERIFICADO (decompilado v6 + constantes do .up + RAM lida em 28/11)` · Nada do firmware grava na área do código novo (flash 0x50000-0x5FFFF): gravadores do app com piso 0x73000 e destinos da tabela RAM 0x80D530 (0x7D000, 0x7E000, 0x7F000); presets só em 0x72000; SysEx só >= 0x60000
  - *Fonte:* FUN_00c2023c, FUN_00c202c0, FUN_00c23818, FUN_00c23b80, FUN_0080b218, FUN_0080b25c, FUN_0080b2a0, FUN_0083180c
  - *Estado / como validar:* —
- **29/11** · `VERIFICADO (código da ROM)` · Com o CRC do cabeçalho HLKJ errado, a ROM não inicia o app e fica em laço infinito; o footswitch C é lido antes da flash (modo C sempre disponível)
  - *Fonte:* FUN_00067718, FUN_00067b78, FUN_000679b4
  - *Estado / como validar:* confirmar no pedal na prova da Etapa 2.4
- **29/11** · `VERIFICADO (ausência na busca) / SUPOSIÇÃO (não existe)` · Watchdog não identificado: nenhum texto nem chave típica no .up e na ROM
  - *Fonte:* busca de textos e de constantes
  - *Estado / como validar:* aberto
