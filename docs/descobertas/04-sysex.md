# 4. SysEx do modo normal

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [pedal-usb-sysex-presets.md](../../../firmware-original/docs/pedal-usb-sysex-presets.md).

- **27/11** · `VERIFICADO` · Mensagem 0x12 do CubeSuite não foi enviada por nós
  - *Fonte:* bloqueio do modo automático
  - *Estado / como validar:* só com OK de Gabriel; o tratador responde uma constante (`01 00 00 00 00 00`)
- **27/11** · `VERIFICADO` · mem0 0x6731C/0x67330 = float, igual ao .up +0x100
  - *Fonte:* leitura SysEx
- **27/11 21:42** · `VERIFICADO` · Dump 0x0-0x80000 lido sem erros (524.288 B)
  - *Fonte:* `backup\flash-dump-20261127-214232`
  - *Estado / como validar:* SHA256.txt
- **27/11 21:42** · `VERIFICADO` · Região de código (0x0-0x5FFFF) não é legível: devolve preenchimento gerado
  - *Fonte:* `Low.java`, `Cmp.java`
  - *Estado / como validar:* o "preenchimento" é lixo instável do buffer (linhas abaixo)
- **27/11 22:40** · `VERIFICADO` · Checksum SysEx = ~soma8
  - *Fonte:* FUN_005037c0
  - *Estado / como validar:* usado em todas as nossas ferramentas
- **27/11 22:35** · `VERIFICADO` · A região 0x0-0x5FFFF devolve conteúdo instável (172.039 bytes diferem entre dumps), não é código nem preenchimento fixo
  - *Fonte:* `Dif.java`
- **27/11 22:35** · `SUPOSIÇÃO` · Causa do conteúdo instável: buffer de resposta não preenchido
  - *Estado / como validar:* confirmado no código do tratador (28/11): abaixo de 0x60000 a leitura mem 0 não preenche a resposta
- **28/11** · `VERIFICADO` · Tratador SysEx FUN_00c49cb8: escrita/apagamento/leitura de flash só >= 0x60000; mem 4 sem limite; 0x24 desconhecido (não faz nada)
  - *Fonte:* decompilado v2; resposta do pedal ao 0x24 = constante .up 0x4881c
  - *Estado / como validar:* nomeado `sysex_tratador` na v6
- **28/11** · `VERIFICADO (2026-11-28, com OK de Gabriel, pedal em LIVE)` · **Leitura mem 4 alcança o código**: 0x23, mem 4, offset 0x003CC0A0 (= 0xC00700), 16 B devolveu `70 47 00 bf 78 01 80 00 60 15 80 00 84 01 80 00`, idêntico ao .up desl. 0x800; pedal continuou respondendo (identidade OK)
  - *Fonte:* `cube-read.ps1 -Mem 4`
  - *Estado / como validar:* dump completo feito (linha abaixo)
- **28/11** · `VERIFICADO` · Dump completo 0xC00000-0xC7B218 via mem 4 (504.344 B, 0 erros)
  - *Fonte:* `backup\flash-dump-20261128-073728`
  - *Estado / como validar:* 3 dumps idênticos (seção 12)
- **28/11 08:00** · `VERIFICADO 2x` · Limite >= 0x60000 para apagar/gravar/ler flash confirmado nas instruções de máquina
  - *Fonte:* `instrucoes-tratador-sysex-c49cb8.txt`
- **28/11 08:00** · `VERIFICADO` · Gravação mem 0 não tem teto; mem 4 não tem limite
  - *Fonte:* idem
  - *Estado / como validar:* regra: nunca gravar mem 0 acima de 0x7FFFF

### Opcode 0x24 (proibido; só registro)

- **27/11 22:40** · `VERIFICADO (no código do CubeSuite)` · 0x24 = soma16 de uma região (pedido mem+end+tam; resposta mem+end+tam3+soma16)
  - *Fonte:* FUN_00503550, FUN_00503810, FUN_00502560
  - *Estado / como validar:* o firmware do pedal, no modo normal, não trata o 0x24 (28/11); provável outro modo/produto (SUPOSIÇÃO)
- **27/11 22:40** · `SUPOSIÇÃO forte (tamanhos batem)` · "Mystery1/2" do cuvave-midi = soma da flag do IR (1 B) e do IR ao vivo (2052 B)
  - *Fonte:* parser.rs
- **27/11 22:40** · `VERIFICADO (cálculo)` · Somas esperadas: teste A 0x07FC; bloco de código 0x4000 = 0x440D
  - *Fonte:* `somas16-up-por-bloco.txt`
  - *Estado / como validar:* o teste B nunca foi enviado e não deve ser
- **27/11 22:35** · `VERIFICADO` · O pedal responde ACK (conteúdo 01) ao 0x24 de teste A; não devolve soma
  - *Fonte:* `cube-sum.ps1 -Send`, resposta `F0 00 32 01 08 00 00 40 00 7E 01 F7`
  - *Estado / como validar:* essa resposta é a de comando desconhecido (constante do .up, 28/11)
- **27/11 22:35** · `VERIFICADO` · Dois envios de 0x24 foram feitos (mesmo quadro); estado do banco igual após o 1º
  - *Fonte:* backups 210033 vs 222845
  - *Estado / como validar:* dump completo posterior (linha abaixo)
- **27/11 22:35** · `VERIFICADO` · Dois envios de 0x24: dump completo antes/depois idêntico em 0x60000-0x80000 (0 bytes); banco/config/live iguais
  - *Fonte:* `Dif.java`, dumps 214232 e 222922
- **28/11** · `VERIFICADO` · CORREÇÃO 27/11: o 0x24 enviado não escreveu nada
  - *Fonte:* idem
  - *Estado / como validar:* 0x24 proibido (AGENTS.md, limites de escrita)
- **30/11** · `VERIFICADO (desmontagem da ROM)` · **Escrita 0x22 mem 4 = FUN_00068bc0(destino, origem, n)**: para n ≤ 31 copia byte a byte (ldrb/strb), do byte baixo para o alto; acima disso usa palavras se os endereços alinham. Consequência: trocar um ponteiro de 4 B em uso passa por valores inválidos (0x809E81 → 0xC50001 passaria por 0x809E01); trocar 1 byte só é atômico
  - *Fonte:* `backup/rom/rom_0x00000-0x70000_passada1.bin`, 0x68BC0; tratador em `decompilado-v6` (sysex_tratador, ramo 0x22)
  - *Estado / como validar:* usado pelo `cube-twin-ram.ps1` (troca só 0x825ED9)
