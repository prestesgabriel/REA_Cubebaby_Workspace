# Cube Baby: engenharia reversa do firmware

Instruções e contexto deste projeto. Valem para qualquer tarefa sobre o pedal, arquivos .up, CubeSuite, SysEx, presets, IRs ou firmware. Estado consolidado em 2026-11-27 (noite). Registro detalhado das descobertas em `FINDINGS.md`; documento mestre na memória do Codex (`cube-baby-master.md`).

## Objetivo e usuário
- Melhorar os amps do Cube Baby no estilo do UltraRig (Tank-G). Gabriel escolheu firmware próprio, não só pré-processar IRs.
- Pedal: versão normal (não AC nem Bass), micro-USB, só modos LIVE e PRESET (sem EDIT), placa "Cube Baby MB V12".
- Gabriel se diz leigo em eletrônica e programação. Não tem ferramentas de bancada: consegue ligar o pedal no PC e tirar fotos.
- Responder em português, de forma concisa e com exemplos. Ele prefere delegar a implementação inteira. Explicar passos manuais um a um.

## Regras de segurança (valem sempre)
1. **Nenhuma escrita no pedal**: nada de gravar firmware, preset, IR ou parâmetro, e nada de "force upgrade". Isso só muda com pedido explícito de Gabriel e com os pré-requisitos da seção "Antes de qualquer gravação".
2. Antes do primeiro envio de qualquer SysEx, conferir o opcode no código-fonte da ferramenta de origem, mostrar os bytes a Gabriel e esperar o OK. Não adivinhar nem varrer opcodes.
3. Não atualizar o firmware do pedal antes de ter um dump do atual. O antigo (sem EDIT) pode não ser recuperável.
4. Não executar binários da fabricante nem baixar arquivos sem perguntar. A análise é estática, em cópias.
5. Não inventar protocolo, checksum, endereço ou chip. Marcar cada afirmação como [VERIFICADO], [RELATO] (fonte lida ou citada, não testada por nós) ou [SUPOSIÇÃO].
6. Não redistribuir binários da Cuvave. Publicar só código e patches próprios. O UltraRig é PolyForm Noncommercial e sem código-fonte publicado: serve de referência de método.

## Firmware: `CubeSuite/bin/up/cubebaby_A_20220706.up`
[VERIFICADO] no arquivo, 504.600 bytes:
- Sem sinais de criptografia ou compressão (entropia 3,8, strings legíveis).
- Magic `CONFIG\0\1` em 0x0; cabeçalho de 0x100 bytes; `55 AA` em 0xFE.
- Palavra em 0x0C = 9; em 0x10 = 0x7B218 (tamanho - 0x100); em 0x14 = 0xACDE.
- Tags: `HLKJ` em 0x100, `PMUCF` em 0x300, `VER-20191115` em 0x850.
- Padrões de Thumb-2 (cerca de 3500 pares BL, 890 push, 640 pop). Código a partir de ~0x4200, com rotina que zera registradores.
- Strings: nomes de tarefas de RTOS, `SL-BLE`, `USB-Audio`, `USB-Midi`, `CardReader`, `SINCO-CubeBaby`, comandos `AT+`; `0:\sl_update_root.bin` e `0:\sl_update.upd2` (região de 0x1FFA).
- Sem strings "AC" ou "Bass". Termina com floats 1.0, 12000.0, 16000.0.

[VERIFICADO] (análise offline de 2026-11-27, ver FINDINGS.md):
- **Base de carga = 0x00BFFF00** (arquivo inteiro). Deslocamento 0x100 = endereço 0x00C00000; endereço = deslocamento + 0xBFFF00. Prova: 66 ponteiros ímpares em PUSH (bases vizinhas: 1 a 4), 11 ponteiros exatos em textos (vizinhas: 0 a 1), e o Ghidra com essa base referencia 6 textos ("karaoke", "bt audio server", "task bth"...). A base 0x00800000 da suposição antiga está **errada** para o código.
- Mapa de memória do chip (pelos 3570 `ldr` literais do código): flash/código/constantes em 0x00C00000+; **RAM em 0x00800000-0x00840000** (não 0x2000xxxx); periféricos em 0x40000000; SCS/NVIC do Cortex-M em 0xE000xxxx. Constante 0x02DC6C00 = 48 MHz (provável clock).
- Núcleo Cortex-M (SCS em 0xE000xxxx), código Thumb-2 com **FPU de precisão simples** (instruções VFP). Variante exata ainda desconhecida.
- Código a partir do deslocamento 0x800 (endereço 0xC00700). Ponto de reset ainda não localizado.
- **DSP em ponto flutuante**: pico de VFP em 0xC0C300-0xC0D700 (desl. 0xC400-0xD800, 898 instruções no bloco 0xC000); outros em 0xC42F00, 0xC47300, 0xC2EC00 e 0xC0A.. .
- **IR de fábrica no .up**: 8 blocos de 0x1000 B em 0xC69000...0xC70000 (desl. 0x69100...). Cada bloco = u32 1 + float de ganho (0,69 a 0,78) + 512 amostras float32 (2052 B úteis, igual ao "IR ao vivo" do SysEx).
- Tabelas de float em 0xC60004-0xC68600 (curvas de parâmetros; cópias duplicadas).
- Tarefas de RTOS com nomes como "track task", "karaoke", "bt audio server", "task bth/btc".

[SUPOSIÇÃO]:
- 9 = número de seções; 0xACDE = checksum (não é soma simples de bytes nem de palavras de 16 bits; CRC16 ainda não testado). Com base única funcionando, as 9 "seções" talvez não sejam regiões de carga separadas.
- Discrepância aberta: mem0 @0x2100 do pedal tem configuração (`01 00 00 00 3e 4e ...`), mas no .up o deslocamento 0x2200 tem código. Já em 0x69000 o pedal TEM IR (mesmo formato do .up, conteúdo diferente). Ou seja, mem0 parece o flash só em parte (região de dados/usuário), ou o .up não é a imagem completa. Os blocos de IR do .up são "as cabines de fábrica" só como hipótese.
- `HLKJ` pode ser a sigla em pinyin de 慧联科技 (Hui Lian Ke Ji, a SmartLink). É uma pista, não prova.

Outros arquivos em `CubeSuite/bin/`: BFI, EAE, H8, MICRORIG, BBIF, BCIF, BFIN e MKB têm baixa entropia (parecem bancos de presets/parâmetros). `BOR.bin` começa com nomes de presets em ASCII. `Synth.bin`: entropia 7,3, floats. `up/PD10.bin`: entropia 7,9, provavelmente criptografado ou comprimido.

## Software da fabricante
- [VERIFICADO] **CubeSuite** (Qt5, 32 bits, exe de 2026-04-22): suporta Cube Baby, AC e Bass. Tem "Firmware Update" (arquivo local ou download). Strings: `http://47.107.244.214:7080`, `/resources/Update/Firmware/path.xml`, `/resources/Update/FirmwareList/` (conteúdo ainda não obtido). Mensagem "Use APP ota to upgrade".
- [VERIFICADO] **M-UPGRADE v3.11.0614** (Flutter + `upgrade_core.exe`): lê `.fwsc`, protocolo Jieli RCSP / `JieliHidOta` por HID/MIDI com autenticação. Sem firmware nem URLs; não cita o Cube Baby. "Force upgrade" pula a checagem de modelo e versão.

## Hardware (fotos do pedal de Gabriel)
- [VERIFICADO] U4, QFN-48: `WS102 / 00B.CN2 / A.PP2A3100 / A.2010.N48`.
- [VERIFICADO] Cristal de 24 MHz, antena Bluetooth impressa, bateria DTP603040 3,7 V 780 mAh, dois micro-USB.
- [VERIFICADO] HCF4051 (mux analógico de 8 canais) e 74HC595D (registrador de deslocamento).
- [VERIFICADO] CI de 8 pinos sem marcação ao lado do U4.
- [VERIFICADO] Serigrafia sob J12: 普通版本 / AC版本 / BASS版本.
- [SUPOSIÇÃO] WS102 é da SmartLink (慧联): o 52audio.com o lista nessa seção, sem especificações. Núcleo, SDK, RAM e mapa de memória são desconhecidos.
- [SUPOSIÇÃO] O CI de 8 pinos é a flash. O 74HC595D aciona LEDs ou endereça o mux.

**Jieli:** o projeto trata o chip como não Jieli, e por isso não aplica `.fwsc`, `jl-uboot-tool` nem as ferramentas do UltraRig e do FM-1. A base é a marcação WS102 e a pista da SmartLink. Como a marcação de um chip pode não revelar a origem dele, reabrir a questão se surgir evidência (VID:PID, disco "UBOOT"). Até lá, não usar ferramentas Jieli no pedal.

## Pedal de Gabriel no PC (testado por nós, 2026-11-27)
- [VERIFICADO] Enumera como **VID 0x301A, PID 0x5555**, composto: USB-Audio + USB-Midi; sem disco no modo normal. Exige cabo de dados (cabo só de carga não aparece).
- [VERIFICADO] Consulta 0x11 respondida: `SINCO-CubeBaby` + `01 13 14 15 16 17 18 19`, idêntica à captura da comunidade. Não revela target nem versão.
- [VERIFICADO] **Backup somente leitura feito** (só tipos 0x11 e 0x23, em PowerShell/winmm): `backup\20261127-185728` + zip com SHA256 no MANIFEST. Banco A+B+C (48 B), config @0x2100 (20 B, diferença de 2 bytes em 0x2104 versus o pedal da comunidade), loopback @0x3000, 9 setores de 4096 B da ROM de IR (**slots 0-7 têm dados; só o slot 8 @0x71000 é zero**; a nota antiga "todos zero" estava ERRADA) e leitura ao vivo @0x80000000 (48 B, zero). `backup\20261127-185720` é uma execução interrompida.
- [VERIFICADO] **Segunda e terceira leituras (20:29 e 20:30)**: `20261127-202940` e `20261127-203009` são idênticas entre si em todos os 14 arquivos (hash SHA256). Em relação à primeira (18:57): config, loopback, identidade, live e **todos os 9 slots de IR são idênticos**; só o **banco A+B+C mudou** (os 3 presets são diferentes; ver FINDINGS.md). Causa não confirmada: provavelmente Gabriel mexeu nos presets entre 18:57 e 20:29. Item "duas leituras idênticas" da checklist cumprido para IR e config; para o banco, só entre a 2ª e a 3ª leitura. Isto continua sendo backup de dados, não do firmware.
- [VERIFICADO] Slots de IR do pedal têm o mesmo formato do .up (u32 flag + float ganho + amostras float): slots 3-5 com flag 1 e ganho 0,66-0,70; slots 0-2, 6 e 7 com flag 0 e ganho 0,5 / 0,49. Mas os bytes **não são iguais** aos blocos do .up (3700-4040 bytes diferentes por slot): o pedal tem IR diferentes dos de fábrica do .up, ou o .up não é o conteúdo atual.
- [VERIFICADO] A mensagem tipo 0x12 que o CubeSuite envia ao abrir **não foi enviada por nós** (bloqueada: significado desconhecido). Só com OK de Gabriel.
- [VERIFICADO] Servidor 47.107.244.214 sem resposta em 2026-11-27 (portas 7080 e 80).
- Ferramentas: `ferramentas\cube-identify.ps1`, `ferramentas\cube-backup.ps1`, `ferramentas\analise\*.java` e `gh1.bat` (Ghidra headless, parâmetro = base).

## Recursos de fábrica
[RELATO] (manuais e dossiê): 9 modelos de amp, 8 slots de IR (mais uma posição de caixa fechada) com IRs de terceiros via CubeSuite, 2 modulações, delay, reverb, afinador, 3 presets.

## Protocolo USB-MIDI SysEx
[RELATO], não testado por nós. Fonte principal: https://www.breezy.com.br/cubebaby/

| Item | Valor |
|---|---|
| Msg 0x11 NameVersion | responde `SINCO-CubeBaby` |
| Seletor 0x05 @ 0x0 | banco persistente A+B+C (48 B) |
| Seletor 0x05 @ 0x80000000 | parâmetros ao vivo (RAM) |
| Seletor 0x04 @ 0x764 / 0x768 / 0x76C | IR: flag / Distance (float32) / dados |
| Seletor 0x00 @ 0x00069000 | ROM de IR, 8 setores de 4096 B (até 0x71000) |
| 0x3000 | loopback USB (citado do README do cuvave-midi) |
| Comando 0x24 | talvez escreva em registrador de DSP. Tratar como ESCRITA |
| 3 bytes sem nome por preset | talvez parâmetros ocultos |

- Uma escrita pode retornar `accepted=false` e mesmo assim ser aplicada. Sempre reler.
- O mapa muda entre modelos. O `cubebaby-editor` é do Cube Baby **AC**. **Atualização 2026-11-27:** os bytes do banco do pedal de Gabriel respeitam o mapa do `cubecontrol` (ver seção "Layout do preset") e violam o do editor AC; portanto, para este pedal vale o mapa do cubecontrol, ainda como RELATO+consistência, sem teste de escrita.
- Ler a flash de 0x0 a 0x69000 por SysEx é só uma inferência.

Repositórios (inspecionar o código antes de usar):
- https://github.com/pferreir/cuvave-midi
- https://github.com/MrGariZack/cubecontrol
- https://github.com/walbertfreitas/cubebaby-editor (ler a parte de "áreas perigosas" da memória)

## Atualização e recuperação
- [RELATO] Um guia de atualização descreve: escolher o arquivo no programa de gravação e ligar o pedal pisando num footswitch. https://www.scribd.com/document/672472557/Manual-de-atualizacao-Cuvave-Cube-Baby
- [RELATO] A comunidade cita um modo de recuperação "C + Power". Não confirmado como recuperação real.
- [SUPOSIÇÃO] A atualização usa disco USB + `sl_update.upd2`.
- [SUPOSIÇÃO] O "A" de `cubebaby_A` é o target A (de A/B/C), não "AC". Gravar target errado pode deixar LEDs e presets incoerentes ou travar o pedal. Não testar.

## Precedentes
- UltraRig (Tank-G/Tank-B, chip Jieli): https://github.com/manuaguirre9/ultrarig . Método a copiar: verificação só de leitura, dump duas vezes com comparação, backup completo, troca só da área de aplicação, volta ao firmware de fábrica.
- https://github.com/aroum/fm1-custom-fw (FM-1, Jieli AC791N). Outra plataforma.
- Nas buscas feitas até 2026-11-26 não apareceu firmware alternativo nem dump público do Cube Baby. Pedido na issue #243 do UltraRig.
- REA (https://github.com/morluto/rea), análise estática com Ghidra. Neste projeto o Ghidra 12.2 roda direto (não precisou do REA): base correta **0xBFFF00**, não 0x00800000. Instalação: Ghidra em `C:\Users\prest\tools\ghidra_12.2_PUBLIC`, JDK 21 em `tools\jdk-21.0.13.1+2` (junção `tools\jdk21`). **Obrigatório** `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:\ghset`; sem isso o Ghidra aborta com "The data file must be inside the data dir" (o Java não era a causa). Projeto pronto: `tools\proj\cube_0xbfff00`.

## Descartado ou sem valor de prova
- "A" = AC: improvável.
- Documentos do Gemini: a identificação do HCF4051, do 74HC595D e da serigrafia confere. As conclusões sobre núcleo RISC, SDK, FCC e SmartLink "confirmada" não são prova.
- "Mountain View DSP", flasher por UART/CH340/XMODEM a 115200 e exigência de CRC32: sem base no que foi analisado.
- "Sem RAM para captura neural (NAM)": hipótese não verificada. NAM fica fora do escopo por ora.

## Plano em escada de risco
1. **Offline** (sem risco): cabeçalho, seções, núcleo, endereços, código ou tabelas dos amps.
2. **Só leitura no pedal**: VID:PID, versão/target, backup de presets e ROM de IR.
3. **Som sem firmware** (risco baixo, mas há escrita: pedir OK): presets e IRs, depois do backup. Se usar o cubecontrol-app, exportar o banco antes e preferir gravar IR no Cabinet 8.
4. **Parâmetros ao vivo em RAM** (pedir OK): um valor por vez, relendo e ouvindo. Que desligar o pedal desfaz é uma expectativa não testada.
5. **Firmware modificado**: primeiro dados (curvas de saturação, EQ pré/pós, graves/médios/agudos se o EQ existir), depois código (usar o tempo de reverb/delay/modulação em oversampling e mais estágios).

## Próximas tarefas
Estado em 2026-11-27 (noite): feitas a 4 (VID:PID), a 3 em parte (Ghidra roda e a base foi achada) e a 2 em parte (picos de FPU, tabelas de float e IR localizados). Falta: testar CRC16 em 0xACDE, decodificar o cabeçalho 0x100-0x1A0, achar o ponto de reset, **ler as funções do DSP em 0xC0C300-0xC0D700 no Ghidra** (próximo passo combinado), tarefas 5 a 8. A 1 foi feita em Java (sem Python instalado).
1. Script offline: decodificar o cabeçalho, procurar as 9 seções (offset, tamanho, endereço de carga) e testar 0xACDE (soma de 16 bits, variantes de CRC16, XOR) em várias faixas. Um resultado que bate uma única vez em 16 bits pode ser coincidência: confirmar em outro .up ou em cada seção.
2. Procurar candidatos a DSP: tabelas de float, curvas monotônicas/simétricas (LUT de saturação, também em inteiro), biquads, blocos de IR. Listar offsets e justificativa.
3. Carregar no Ghidra/REA e verificar se o desmontado é coerente (testar base e variante).
4. Obter o VID:PID no modo normal. No Windows, com o pedal ligado, no PowerShell:
   `Get-PnpDevice -PresentOnly | Where-Object InstanceId -match '^USB\\VID' | Select-Object FriendlyName, Class, InstanceId`
   Comparar a lista com e sem o pedal. O VID:PID do modo update vem depois, só com OK e com o procedimento confirmado, sem abrir gravador.
5. Pedir a Gabriel o texto de `http://47.107.244.214:7080/resources/Update/Firmware/path.xml` (lista oficial, talvez com targets B/C).
6. Página única `index.html` (JS puro, Web MIDI com `sysex:true`), **somente leitura**: conectar, NameVersion, resposta em hex, backup do banco e da ROM de IR em `.bin`, log, timeout e permissão negada. Seguir a regra 2. Ler cada região duas vezes e comparar SHA-256.
7. Especificar uma curva de saturação melhor (tanh assimétrica, soft-clip polinomial) e como substituiria uma LUT, sem aplicar.
8. Atualizar as suposições.

## Antes de qualquer gravação (todos obrigatórios)
- [ ] Versão e target do pedal lidos e compatíveis com o arquivo
- [ ] Formato do .up e checksum entendidos
- [ ] Backup completo, com duas leituras idênticas
- [ ] Caminho de recuperação confirmado e testado, incluindo volta ao original
- [ ] OK explícito de Gabriel, ciente do risco de brick

Se não der para cumprir um item, parar e dizer qual. Backup de presets e IR não é backup do firmware.

## Perguntas em aberto
Target e versão do pedal (a identidade 0x11 não diz; significado dos bytes `01 13..19` e da mensagem 0x12 desconhecido); se o .up é a imagem completa gravada e como o pedal o recebe (disco USB? o pedal não mostra disco no modo normal); variante exata do Cortex-M e clock real; função do CI de 8 pinos; se os amps estão em tabelas ou em código (o DSP em ponto flutuante está em 0xC0C300-0xC0D700, ainda não lido); ponto de reset e tabela de vetores; se há assinatura ou verificação no boot; se aceita downgrade; por que os IR do pedal (mem0 0x69000) diferem dos blocos do .up; por que o banco A+B+C mudou entre 18:57 e 20:29.

## Extra opcional (hardware)
[RELATO] Numa unidade LEKATO, trocar o resistor de bias da entrada (~20 kΩ por 1 MΩ) abriu o som: https://ameblo.jp/kutakap/entry-12892069515.html . Pode ser particular daquela unidade. Testar antes com um buffer externo. Abrir o pedal envolve bateria de lítio e pode anular a garantia.

## Registro das descobertas
Manter `FINDINGS.md` na pasta do projeto, com data, afirmação, rótulo, fonte e como validar. Atualizar a cada descoberta. No claude.ai, o documento mestre é `Codex/m-upgrade-analysis.md`; ao fim da sessão, entregar um resumo para sincronizar.

## Funções identificadas no Ghidra (2026-11-27, base 0xBFFF00)
Projeto `tools\proj\cube_0xbfff00`: funções criadas em todos os 992 destinos de BL (1030 funções no total). Scripts: `ferramentas\analise\DspReport2.java`; decompilado salvo em `ferramentas\analise\dsp-decompilado-20261127.txt`.
- [VERIFICADO] `FUN_00c0d8f4` = **afinador** (compara frequência > 20 Hz com tabela de notas, busca binária em 32 entradas, contadores de estabilidade).
- [VERIFICADO] `FUN_00c0cf28` = leitura de linha de atraso de 900 amostras com interpolação linear; `FUN_00c0cff4` = efeito de modulação (LFO + mistura seco/molhado).
- [VERIFICADO] `FUN_00c0c184` = efeito com linha de atraso circular de 16384 amostras int16, duas leituras moduladas por LFO, saturação em ±32767, estéreo intercalado (chorus/eco).
- [VERIFICADO] `FUN_00c47670` (1310 B, 209 instruções VFP) = **processador de dinâmica** (limiares, razões, ataque/release; comandos 0x1000 processar e 0x1001 reiniciar). Provável gate/compressor.
- [VERIFICADO] Nenhuma das funções com mais FPU é o amp. O pico de FPU em 0xC0C300 era afinador + modulação.
- [VERIFICADO] 2042 de 3987 chamadas BL saem da imagem: 0x00068xxx (~270 chamadas; `0x68C24` é usado como memset, `0x68CAA` parece memcpy), 0x0000xxxx/0x0000Fxxx (142+; ROM do chip), 0x00804000-0x00807FFF (~320; RAM) e 0x00BE42xx (biblioteca de filtros, ex.: `func_0x00be429c`, `0x00be42fe`).
- [SUPOSIÇÃO] Os amps/cabines estão na ROM do chip (biblioteca de DSP) e/ou em código copiado para a RAM no boot, e não nas funções VFP do flash. Próximo passo: achar o código de inicialização (copia de seções para 0x804000-0x80FFFF) e o ponto de reset; olhar quem chama 0x806138 (65 chamadas, a partir de 0xC26128, 0xC26148, 0xC26168... em passo de 0x20, parecem stubs).

## Controles do pedal e layout do preset (2026-11-27)
- [RELATO de Gabriel] Controles físicos: **amp** com knobs de **ganho** e **tone** e chave seletora do amp; **modulação**, **delay**, **reverb** e **seletor de IR**. Gabriel afirma que NÃO mexeu nos presets entre 18:57 e 20:29.
- [RELATO] Layout de 16 bytes por preset (A/B/C, banco mem5 @0x0, 48 B), do `cubecontrol` (`packages/cube-baby-protocol/src/preset.ts` e `live.ts`): 0x00 type (amp, 0-8), 0x01 gain (0-7), 0x02 tone (0-15), 0x03 reverb (0-15), 0x04 feedback do delay (0-127), 0x05 volume (0-127), 0x06 time do delay (0-31), 0x07 mix do delay (0-118), 0x08 modulation (0-15; 0-6 chorus, 7-8 desligada, 9-15 phaser), 0x09 cabinet (0-8), 0x0A irSection (0/1), 0x0B delaySection (0/1), 0x0C toneSection (0/1), 0x0D-0x0F zero. Live: 0x80000000 + slot*16 + offset (slots A=0, B=0x10, C=0x20, 48 B). Nenhum repositório dá a lista dos 9 amps nem os tipos de delay/reverb.
- [VERIFICADO] Conferência com os nossos bytes: as 6 linhas (banco de 18:57 e banco de 20:29) respeitam TODOS os limites do mapa cubecontrol; o mapa do editor AC (`cubebaby-editor`, PROTOCOL.md s.6) é violado em 5 das 6 linhas (ex.: byte 0x04 = 40-52 contra máximo 15; byte 0x06 = 16-23 contra máximo 8) e o padrão de fábrica do AC viola o mapa cubecontrol (byte 0 = 9 > 8). Logo este pedal segue o mapa cubecontrol. Script: `ferramentas\analise\Dec.java`.
- [VERIFICADO] Banco 18:57 decodificado (A/B/C): A = amp 1, gain 3, tone 15, reverb 0, feedback 1, volume 59, delay time 0, mix 0, mod 8 (desligada), cab 1; B = amp 5, gain 3, tone 9, reverb 0, fb 40, vol 45, time 16, mix 36, mod 6 (chorus), cab 2, delay ligado; C = amp 6, gain 7, tone 9, reverb 0, fb 17, vol 26, time 16, mix 0, mod 6, cab 2, delay desligado. Banco 20:29/20:30: A = amp 7, gain 7, tone 9, reverb 5, fb 52, vol 65, time 20, mix 30, mod 7 (desligada), cab 4; B = amp 4, gain 2, tone 5, reverb 5, fb 44, vol 70, time 23, mix 30, mod 7, cab 5; C = amp 1, gain 7, tone 7, reverb 5, fb 52, vol 111, time 20, mix 12, mod 5 (chorus), cab 2. Ambos são presets válidos; tudo mudou entre as duas leituras, inclusive amp e cabinet.
- [SUPOSIÇÃO] A mudança não tem causa conhecida (Gabriel nega ter mexido). Hipóteses: o pedal grava sozinho o estado dos knobs/seletores ao sair do modo, ou ao ser ligado; ou alguém/algo mexeu nos controles; ou a primeira leitura pegou outro estado. Não houve nenhuma escrita nossa (scripts só enviam 0x11 e 0x23). Teste futuro: ler o banco de novo depois de ligar/desligar o pedal e depois de girar UM knob, anotando a posição.
- [VERIFICADO] A leitura do bloco ao vivo (0x80000000, 48 B) deu zeros nas 3 leituras, apesar de o cubecontrol descrevê-lo como o estado atual dos knobs. Causa desconhecida (modo do pedal? exige outro comando?). O README do cuvave-midi descreve outra coisa em mem5@0 ("Settings, bits 4-5 do LSB definem o preset"), em conflito com o layout acima; nos nossos bytes os bits 4-5 do byte 0 são zero.
- [SUPOSIÇÃO] Pista para o firmware: gain tem só 8 passos e tone 16 (valores discretos), amp 9 tipos, cab 9 valores. As tabelas de float em 0xC60004-0xC68600 (blocos de 0x1000) podem ser indexadas por esses valores (ex.: 9 amps x 8 gains); a verificar.

## Atualização sobre a mudança do banco (2026-11-27)
- [RELATO de Gabriel] Ele mudou o notebook de lugar com o pedal conectado e pode ter esbarrado nos controles entre 18:57 e 20:29. Passa a ser a causa mais provável, mas NÃO confirmada.
- [SUPOSIÇÃO] Ressalva: as 3 linhas (A, B e C) mudaram por inteiro, inclusive amp e cabinet. Um esbarrão costuma alterar um ou dois controles do preset ativo, não os três presets. Se foi isso, o pedal parece gravar no banco o estado dos controles; se não, houve outra causa (regravação ao ligar, outro programa). Para decidir: reler o banco sem tocar em nada (deve ficar igual) e depois girar UM knob e reler (deve mudar só um byte do preset ativo). Só leitura.
- Regra prática: o backup `20261127-185728` e o `20261127-203009` são ambos presets válidos de Gabriel; guardar os dois.
- [VERIFICADO] **Teste 1 feito (20:42, só leitura, sem mexer em nada):** `backup\20261127-204236` (sem IR) é idêntico ao `20261127-203009` em banco, config, identidade, live e loopback. O banco é estável entre leituras; a mudança de 18:57 para 20:29 aconteceu uma vez e não se repete sozinha. Falta o teste 2 (girar um knob e reler).
- [VERIFICADO] **Teste 2 (20:58, só leitura):** Gabriel girou o knob de ganho (quanto e em que modo, LIVE ou PRESET, não informado); releitura `backup\20261127-205814` (sem IR) = **idêntica** em banco e bloco ao vivo ao `20261127-204236`. Girar o ganho NÃO altera os 48 B do banco nem o bloco 0x80000000 (que segue todo zero). Conclusões: (1) o banco guarda presets salvos, não a posição dos knobs; (2) a leitura "ao vivo" não devolve o estado dos knobs neste pedal/modo; (3) um esbarrão num knob simples NÃO explica a mudança dos 3 presets entre 18:57 e 20:29. [SUPOSIÇÃO] A mudança veio de uma gravação de preset (ex.: pressionar footswitch para salvar, ou troca/salvamento de preset ao mexer no pedal ou no notebook) ou de outro programa; não identificada. Ressalva: o knob pode precisar de mais giro, ou o pedal só salva ao sair do modo/depois de um tempo.
- [VERIFICADO] **Correção do teste 2 e novo teste (21:00):** o giro de ganho das 20:58 foi feito em modo **PRESET** (Gabriel só avisou depois). Depois ele mudou para **LIVE**, ativou o amp e girou o ganho; releitura `backup\20261127-210033` (sem IR) = **idêntica** à `20261127-205922` em banco, bloco ao vivo (zero), config e loopback. Ou seja, girar o ganho nem em PRESET nem em LIVE altera o que o SysEx lê (banco @0x0 e live @0x80000000). Tone ainda não testado. [SUPOSIÇÃO] Os knobs só alteram o estado interno do DSP e o pedal só grava no banco ao salvar o preset (ou o live exige outro comando/endereço); a leitura 0x80000000 = zero pode significar que a RAM de parâmetros não é lida por esse caminho.

## Busca do código do amp: conclusão (2026-11-27, noite)
Decompilado completo (1068 funções) em `ferramentas\analise\decompilado-completo-20261127.c`. Ferramenta nova de leitura: `ferramentas\cube-read.ps1 -Ranges "0xEND:TAM,..."` (só opcode 0x23; Query12 existe na classe mas não é chamada).
- [VERIFICADO] O firmware é uma **cadeia de módulos**: 9 funções "enviar parâmetros alterados ao módulo" numa tabela em 0xC4C430 (c4bb30, c4bcc8, c4bda4, c4be2c, c4bea8, c4bf44, c4bfa6, c4bffc, c4c0ac). Cada uma checa um flag de "sujo", trava um mutex (callback em +0x18, comandos 1=travar, 2=destravar), chama o manipulador do módulo (callback em +0x2c) com comando 0x1000 (aplicar parâmetros) e destrava. Comandos vistos: 0x1000, 0x1001 (reiniciar), 0xa001/0xa002, 0xa100, 0xa200/0xa201, 0xa500. Outras tabelas de ponteiros: 0xC4C38C (12) e 0xC4C4C4 (10).
- [VERIFICADO] `FUN_00c3c4fc` calcula um **equalizador de 10 bandas**: ganho em dB por banda (int8, 10 por linha, linha escolhida por param_2), frequência central em int16, Q = f/raiz(2), coeficientes biquad de 5 floats por banda (shelf nas pontas, peaking no meio). Chama funções fora da imagem (0x5F9F0, 0x5FA30, 0x5D068).
- [VERIFICADO] **As tabelas e as funções de biblioteca que esse código usa NÃO estão no .up**: as constantes 0x6731C (frequências) e 0x67330 (ganhos) são endereços do espaço baixo da CPU, e no arquivo (com ou sem +0x100) esses lugares têm tabelas de float, não int16/int8; e não existe no arquivo nenhuma lista de int16 crescente (31, 62, 125...).
- [VERIFICADO] Leituras SysEx (mem0, só leitura, 2026-11-27 20:5x-21:xx): `0x6731C` e `0x67330` devolvem floats crescentes iguais ao .up no desloc.+0x100 (isto confirma flash SysEx = deslocamento do arquivo - 0x100 nessa região); mas `0x0` = `ef 00 00 00`, `0x100` = `ee 00 00 00`, `0x4CC` = `1f 00 00 00` (registros pequenos, não código; o .up tem código em 0x4CC+0x100), `0x68C24` e `0x5F9F0` ~ zeros. Ou seja, o código de biblioteca que a CPU chama em 0x5D068/0x5F9F0/0x68C24 não é lido pelo SysEx.
- [VERIFICADO] 0x00806138 / 0x008060BC (65 + 26 chamadas) NÃO são parâmetros de preset: são leitor/gravador de registradores do **gerenciamento de energia** (`FUN_00c262da` calcula tensões de reguladores: 1200 mV + 100 mV·n, 2700 mV etc.). A coincidência de índice 0x2C com o bloco SysEx era acaso.
- [SUPOSIÇÃO] O motor de amp/cabinet e as tabelas de "voz" dos amps (EQ) estão na **ROM de máscara do WS102** (endereços 0x0-0x7xxxx da CPU, incl. libc/matemática/biquad). O .up contém só a lógica de aplicação (módulos, afinador, modulação, atraso, dinâmica, EQ de 10 bandas, USB/BT) e os dados de flash (IR, curvas). Consequência: não dá para mudar o som do amp só editando dados do .up; seria preciso substituir chamadas à ROM por código próprio dentro do .up (espaço livre: deslocamentos 0x50000-0x5FFFF zerados, ~64 KB) = **gravar firmware, risco máximo**.
- [SUPOSIÇÃO] As tabelas de float em 0xC60004-0xC68600 não são referenciadas por nenhum literal do código do .up (0 referências); podem ser lidas por deslocamento via ROM ou ser dados de fábrica de módulos da ROM.
- Caminho sem gravar firmware (risco baixo, exige OK): trocar os 8 slots de IR e os presets via SysEx (opcodes de escrita ainda NÃO testados; ver regra 2).

## Firmware novo (pedido de Gabriel, 2026-11-27): viabilidade e plano
**Objetivo de Gabriel:** firmware próprio no estilo do UltraRig: melhorar o amp E o sistema inteiro (efeitos novos, gerenciamento do pedal, tudo o que o hardware permitir). Nenhuma gravação foi feita; este é o plano.

### Fatos novos
- [VERIFICADO, evidência forte] O campo 0x14 do cabeçalho (0xACDE) é o **CRC-16/CCITT-FALSE** (poly 0x1021, init 0xFFFF, sem reflexão, xorout 0) do corpo do arquivo, do deslocamento 0x100 até o fim (0x7B318). Intervalo e algoritmo são os naturais; ~60 mil testes dariam ~2 acertos por acaso, por isso não é prova absoluta, mas a combinação é a mais provável. Os 2 "acertos" em campos HLKJ (0xCF44, 0x81E6) caem em intervalos arbitrários e devem ser tratados como acaso. Scripts: `ferramentas\analise\Crc.java`, `Crc2.java`.
- [VERIFICADO] `CubeSuite.exe` contém a lógica de atualização: "File header checksum Error", "header crc mismatch", "Erase sector failed,address=0x%.8X", "%s address not follow the last flash", "Sector Size", "(Please enter update mode !)", "FLASH start/end address is empty", "Checksum error,calc=%.2X, got=%.2X" (soma de 8 bits do envelope SysEx). Logo a gravação provavelmente usa os comandos SysEx 0x21 (apagar) e 0x22 (escrever); NÃO testado.
- [VERIFICADO] Espaço livre no .up (zeros): ~68 KB em 0x4EFBC-0x60100 (CPU 0xC4EEBC-0xC60000) e ~43 KB em 0x70908-0x7B100 (este se sobrepõe ao setor de configurações 0x73000 e aos setores do cabeçalho 0x7A000-0x7F000; não usar sem mapear). Vários buracos de 2-8 KB entre módulos e 31 KB em 0x32523-0x3A100. Total ~257 KB de zeros em blocos >= 2 KB, mas zeros dentro da imagem não são necessariamente espaço livre.
- [VERIFICADO] RAM: o código referencia 0x800164 a 0x83EB40 (~250 KB de uns 256 KB). **RAM é o limite mais apertado** para novos efeitos (linhas de atraso, reverb, IR longos). Para ganhar RAM seria preciso remover funções (ex.: Bluetooth hands-free, karaokê, USB-Audio) ou reusar buffers.
- [VERIFICADO] CPU: Cortex-M com FPU de precisão simples; clock real desconhecido (constante 48.000.000 em 0x844). Taxa de amostragem provável 48 kHz (constante 384000 = 8 x 48000); falta confirmar.
- [SUPOSIÇÃO] Flash total 512 KB (setores do cabeçalho em 0x7A000-0x7F000); o app já ocupa quase tudo até 0x7B318.

### Abordagem realista (SUPOSIÇÃO de engenharia)
Reescrever do zero é inviável: não há SDK, documentação de periféricos, nem a ROM do chip (onde ficam biblioteca matemática, biquads e provavelmente o motor do amp). O caminho viável é **patch binário do .up original**: manter o que funciona (USB, BT, ROM, afinador), e (1) inserir módulos novos na cadeia de módulos (tabela 0xC4C430 e manipuladores 0x1000/0x1001), (2) escrever código novo em C para Cortex-M4F (compilador ARM gcc), colocado nos vazios, chamando as funções da ROM (endereços fixos, ex.: 0x5D068 biquad, 0x5F9F0, 0x5FA30), (3) trocar/estender tabelas e curvas, (4) recalcular o CRC-16 do cabeçalho. Candidatos de ganho: saturação/waveshaper novo e melhor, EQ pré/pós, noise gate melhor, IR mais longo (hoje 512 amostras), mais slots, delays/reverbs/modulações novos, melhor gestão de presets/footswitch via a lógica de módulos.

### Portões obrigatórios antes de QUALQUER gravação (Gabriel já exigiu)
1. **Dump completo da flash do pedal por leitura** (SysEx 0x23, mem0, 0x0-0x80000) e comparação com o .up: confirma se o .up é o que o pedal tem, mostra bootloader e configurações. Ainda não feito. Obs.: mem0 em 0x0/0x100/0x4CC devolve registros pequenos, não o código do .up; isso precisa ser explicado antes (versão diferente? área de dados?).
2. Entender o **modo de atualização** e o **caminho de recuperação** (o texto "Please enter update mode" e o relato "C + Power"); provar que o bootloader fica fora da área gravada e que o pedal recusa imagem com CRC errado. Sem programador SWD/bancada, o único recuperador é o próprio bootloader.
3. Target e versão do pedal conhecidos (mensagem 0x12 ainda não enviada; bytes `01 13..19` da identidade; cfg 0x2104).
4. Toolchain e pipeline de build (ARM gcc, script de CRC) e um primeiro "patch inofensivo" validado só offline.
5. Primeiro teste real só com patch mínimo, com OK explícito de Gabriel ciente do risco de brick e com o firmware original à mão para regravar.
### Riscos principais
Brick sem recuperação (sem acesso a SWD); RAM quase cheia; ROM opaca (não dá para ver nem mudar o motor do amp, só contorná-lo); sem depurador, cada teste é uma gravação.

## Dump da flash por SysEx (2026-11-27, 21:42, só leitura)
Arquivo: `backup\flash-dump-20261127-214232\mem00_0x00000000-0x00080000.bin` (524.288 B, 0 erros, 223 s; SHA256.txt na pasta). Script: `ferramentas\cube-dump.ps1` (só Read; tolerante a falhas). Corrigido bug: o parâmetro `$Out` colidia com a variável `$out` (porta MIDI) e criava a pasta `1\`; agora é `$OutDir`.
- [VERIFICADO] **O código NÃO é legível por SysEx.** De 0x00000 a 0x5FFFF o pedal devolve um preenchimento gerado (quase tudo 0xFF; um byte 0x9A repetido 3525 vezes e um valor que sobe ~0x8F por posição), em vez do código do .up. Pode ser proteção de leitura do chip ou regra do firmware; não identificado. Consequência: **não existe como fazer dump do firmware atual do pedal por este caminho**, e o portão "dump completo do firmware" NÃO pode ser cumprido assim.
- [VERIFICADO] 0x60000-0x68FFF (tabelas de float): 99-100% iguais ao .up no deslocamento +0x100 (confirma o deslocamento e indica que o .up é compatível com a versão do pedal nessa região). 0x69000-0x70FFF (IR): diferem (IR de Gabriel; slots 0x6C000-0x6E000 em parte iguais ao .up). 0x71000 e 0x73000-0x7A000: zeros, iguais ao .up. 0x7C000-0x7F000: 0xFF (flash existe até 0x80000; **flash >= 512 KB**).
- [VERIFICADO] **Os presets ficam num registro em anel no setor 0x72000**: cada gravação acrescenta 64 bytes = 48 B do banco + 12 B 0xFF + marca `78 56 34 12`. O setor tem 26 registros (cabem 64). Linha do tempo (script `Log.java`): o banco das 20:29 (banco #1) está no registro 0 (o primeiro), no 3 e no **25 (o último)**; entre eles há 22 bancos distintos, cada um com 1-2 campos mudados em relação ao anterior (histórico de edições de Gabriel), terminando no banco das 18:57 (#22, registro 24 em 0x72600). Então a mudança entre 18:57 e 20:29 foi um **novo registro (0x72640) idêntico ao inicial**.
- [SUPOSIÇÃO] Esse registro é uma **restauração dos padrões de fábrica** (o banco #1 aparece também no registro 3, quando o pedal já tinha voltado ao padrão uma vez): os presets #1 parecem de fábrica (reverb 5, delay ligado, mod desligada) e os de Gabriel (#22) são personalizados (tone 15, reverb 0). O que disparou não foi identificado (queda de energia/reconexão ao mover o notebook, combinação de footswitches ou verificação de configuração no boot). Os presets personalizados de Gabriel continuam na flash (registros 0-24) e no backup `20261127-185728`.
- [VERIFICADO] Os giros de ganho (PRESET e LIVE) não geraram novo registro (último registro continua o de 0x72640): knobs não salvam sozinhos.
- [VERIFICADO] A config de mem0 0x2100 (`01 00 00 00 3e 4e ...`) não aparece neste dump (região mascarada); o pedal a devolve por outro caminho.
- Restaurar os presets de Gabriel (banco #22) exigiria ESCRITA (SysEx 0x22 em mem5@0 ou no log); NÃO feito; pedir OK.

## Causa da mudança do banco: CONFIRMADA por Gabriel (2026-11-27)
- [RELATO de Gabriel, confirma a suposição] Ele abriu o CubeSuite e clicou em **reset de fábrica** (por isso o banco voltou ao padrão entre 18:57 e 20:29; antes ele não se lembrava). Explica o registro 25 do setor 0x72000 (idêntico ao registro 0). Descarta esbarrão em knob, queda de energia e escrita nossa (nossos scripts só enviam 0x11 e 0x23).
- [VERIFICADO + RELATO] O banco #1 é, portanto, o **padrão de fábrica do Cube Baby normal** (CubeSuite): A = amp 7, gain 7, tone 9, reverb 5, feedback 52, volume 65, delay time 20, mix 30, mod 7 (desligada), cab 4, seções 1/1/1; B = amp 4, gain 2, tone 5, reverb 5, fb 44, vol 70, time 23, mix 30, mod 7, cab 5; C = amp 1, gain 7, tone 7, reverb 5, fb 52, vol 111, time 20, mix 12, mod 5 (chorus), cab 2. Bytes: `07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00 | 04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00 | 01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00`.
- [VERIFICADO] Isso mostra que o CubeSuite escreve o banco por SysEx (um registro novo de 64 B no setor 0x72000 com marca 0x12345678) sem apagar o histórico; os presets personalizados de Gabriel (banco #22, registro 24) seguem na flash e no backup `20261127-185728`. Portanto a rotina de escrita de preset do CubeSuite é conhecida como funcional neste pedal (útil para o plano de restauração, ainda NÃO executada).

## Como o firmware grava flash e presets (2026-11-27, leitura do decompilado)
- [VERIFICADO] **Salvar preset** (`FUN_00c49f1c` e a cópia `FUN_00c0b50c`): procura o último registro válido de trás para a frente (índices 0x3F..0; marca de 4 bytes em `0x7203C + idx*0x40`), grava o banco de 0x30 bytes em `0x72000 + idx*0x40` e a marca `0x12345678` em `0x7203C + idx*0x40`; quando o setor enche (64 registros) **apaga 0x72000** e recomeça. Isto explica o log de 26 registros.
- [VERIFICADO] As primitivas de flash são **funções em RAM** (SDK, copiadas no boot): `0x00804030` = ler (dst, endereço, tamanho), `0x00804092` = gravar (origem, endereço, tamanho, 0|1, 1), `0x008040DA` = apagar setor (endereço, 1). Há uma segunda família em `0x00BDDD92` (gravar) e `0x00BDDDDA` (apagar), em endereço abaixo da imagem. Também em RAM: `0x00806138`/`0x008060BC` (registradores de energia).
- [VERIFICADO] Os envoltórios de gravação do app (`FUN_00c2023c`, `FUN_00c202c0`, `FUN_00c23818`) só gravam se `endereço >= constante` (piso de endereço), ou seja, o app normal grava só na parte de dados, não na de código. Há um bloco de configuração validado por **CRC-16 com semente 0x9527** (`FUN_00c20024`) e marca `0x534C` em +0xFE (`FUN_00c23b80`), e outro com marcas `0xAA55`/`0xBB` e `0xA5` (config salva, `FUN_00c202c0`, `FUN_00c2ac50`).
- [VERIFICADO] Destinos de BL externos à imagem (análise de 3987 chamadas; ~600 em faixas "outras" são ruído de falsos positivos): ROM baixa 0x0-0xFFFFF = 879; RAM 0x80xxxx = 440 (primitivas de flash, PMU); biblioteca 0xB02xxx-0xBE5xxx = 55 chamadas a 28 funções (ex.: 0xBE42FE x13 e 0xBE429C x4 = filtros/EQ; 0xBDDFB0 x7; 0xBDDD92/0xBDDDDA = gravar/apagar). Isto é código que NÃO está no .up.
- [SUPOSIÇÃO] A atualização de firmware não é feita pelo app normal (que tem piso de endereço) e sim por um **bootloader / modo de atualização** (texto "Please enter update mode" do CubeSuite; arquivos `0:\sl_update_root.bin`, `0:\sl_update.upd2` no .up). O bootloader provavelmente vive fora da janela 0xC00000+ do .up (região 0xB.. e ROM), o que seria bom para recuperação, mas NÃO está provado.
- O tratador SysEx 0x11/0x21-0x24 ainda não foi localizado no .up (busca por 0x59, 0xF0/0xF7 e caracteres '#', '!', '$' só achou o analisador de comandos AT do Bluetooth, `FUN_00c1b35c`). Hipótese: o SysEx fica em código que usa tabelas de ponteiros ou em bibliotecas fora do .up.
- Em andamento: análise estática do `CubeSuite.exe` (cópia em `C:\Users\prest\tools\csuite\CubeSuite_copy.exe`, projeto Ghidra `cube_cubesuite`) para extrair o protocolo de atualização: entrada no modo de atualização, apagar, gravar, checksum, reinício.

## Análise estática do CubeSuite.exe (2026-11-27, 22:10) — como ele atualiza o firmware
Cópia analisada: `C:\Users\prest\tools\csuite\CubeSuite_copy.exe` (x86, Qt5; o original não foi tocado nem executado). Projeto Ghidra `cube_cubesuite`. Saídas: `ferramentas\analise\cubesuite-decompilado-1/2/3.txt`. Título da janela do programa: "CubeSuite V2.8.6".
- [VERIFICADO] O pacote de firmware do CubeSuite é uma **tabela de entradas de 0x80 bytes**; cada entrada aponta para um bloco **codificado com XOR (chave de 16 bytes 0x59, `YYYYYYYYYYYYYYYYUpdateFirmware`) e depois comprimido com zlib** (daí `header crc mismatch`, que é mensagem do zlib, NÃO do .up). Campos de entrada: +0x40/+0x44 (offset e tamanho de uma parte em claro, usada para o texto/ini), +0x70 offset do bloco codificado, +0x4c tamanho codificado, +0x74 tamanho decodificado. O `up/PD10.bin` (entropia 7,9) é desse tipo; o `cubebaby_A_20220706.up` é texto/binário em claro (já decodificado ou formato diferente: ainda sem confirmar como o CubeSuite o carrega).
- [VERIFICADO] A rotina de atualizar (`FUN_005013d0`) usa um **arquivo ini temporário `~calcTemp.ini`** com seções "FLASH n" (início, fim, tipo, tamanho de setor; mensagens "FLASH start/end address is empty", "All FLASH should be same type", "%s address not follow the last flash"), apaga **setor por setor** ("Erase sector failed,address=0x%.8X"), mostra barra de progresso e grava `/Config/UpdateNotFinishedPath` (**retoma atualização interrompida**).
- [VERIFICADO] **Verificação de compatibilidade:** compara o id do arquivo (número decimal em +0x2C do cabeçalho do pacote, `FUN_004fd300`) com o do dispositivo conectado. Se diferem, mostra "File not match the connected device,please confirm" e **cancela, a menos que Ctrl esteja pressionado ou o parâmetro "forçar" seja verdadeiro**. NÃO usar esse desvio: gravar firmware de outro modelo pode inutilizar o pedal.
- [VERIFICADO] O checksum do envelope SysEx é a soma de 8 bits invertida (`~soma`), como já usado nos nossos scripts (`FUN_005037c0`). Estados do título: "No device connected", "Unknown device connected", "Connected - <nome>, Ver=V<versão>" e "Please enter update mode !" (quando `FUN_00502850` falha, isto é, o dispositivo está presente mas não em modo normal de aplicativo). Modelos reconhecidos incluem os ids 0x272B/0x272C. CubeSuite lê a **versão do pedal** e a mostra no título (no pedal de Gabriel o título mostrava versão? ainda NÃO verificado; ver mensagem 0x12).
- [SUPOSIÇÃO] O pedal tem dois modos USB: "aplicativo" (VID 301A PID 5555, áudio+MIDI) e "atualização" (provavelmente outro VID:PID, disco com `sl_update.upd2`). O CubeSuite só grava no modo de atualização.
- Não resolvido: quais bytes SysEx exatos o CubeSuite envia para entrar em modo de atualização, apagar, gravar e reiniciar (`FUN_00500b60`, `FUN_00501a00`, `FUN_004fe880` chamam a rotina de atualizar; falta ler o laço de envio). Próximo passo offline.

## Protocolo de gravação do CubeSuite e o opcode 0x24 (2026-11-27, 22:40)
Fonte: decompilado do CubeSuite (`ferramentas\analise\cubesuite-decompilado-4..7.txt`, funções FUN_00502560, 00503b20/00503b70, 005036a0, 00503550, 00503810, 005037c0).
- [VERIFICADO] Gravar uma região (FUN_00502560): divide em blocos (tamanho em DAT_00750a24), para cada bloco envia **0x22** (mem(1) + endereço(4) + tamanho(3) + dados), espera o ACK por até 10 s (o byte de estado precisa vir 0); no fim soma os bytes (16 bits) e envia **0x24** pedindo a soma da região, lê a resposta (30 s) e compara. Erros mostrados: "Write data failed", "Verify data failed", "Write data timeout".
- [VERIFICADO] **0x24 = soma de 16 bits de uma região.** Pedido: tipo 0x24, tamanho 9, carga = mem(1) + endereço(4, LE) + tamanho(4, LE), checksum ~soma8 (FUN_00503550). Resposta: tipo 0x24 com mem(1) + endereço(4) + tamanho(3) + soma16(2) (FUN_00503810). Isto **contradiz o `cubecontrol`** (que o chama de "escrever registrador/DSP") e concorda com o `cubebaby-editor` (`CMD_SUM = 0x24`, "usado depois de escritas"). Os dois pedidos 0x24 que o `cuvave-midi` lista como "Mystery1/2" (`04 64 07 00 00 | 01 00 00 00` e `04 68 07 00 00 | 04 08 00 00`) = mem 4, endereço 0x0764, tamanho 1 (flag do IR) e mem 4, endereço 0x0768, tamanho 0x0804 = 2052 (IR ao vivo): são verificações do IR enviado.
- [VERIFICADO] Antes da gravação o CubeSuite apaga setor a setor (0x21, com 30 s de espera por setor segundo o cubebaby-editor) e a atualização completa tem etapas de "FLASH n" (ini). Falta o byte exato de "entrar em modo de atualização" e de reiniciar.
- [PREPARADO, NÃO ENVIADO] `ferramentas\cube-sum.ps1`: gera o quadro 0x24 (modo "só mostrar", sem abrir a porta; `-Send` envia SOMENTE 0x24). Quadros do teste: (A) `0x6731C` tam 20 -> `f0 00 32 11 49 00 00 00 00 1c 66 19 00 40 02 00 00 00 2c 01 f7`, soma esperada 0x07FC (igual no dump e no .up); (B) código `0x4000` tam 4096 -> `f0 00 32 11 49 00 00 00 00 00 00 01 00 00 00 04 00 00 5e 02 f7`, soma esperada do .up = 0x440D. Tabela das somas esperadas por bloco de 0x1000: `ferramentas\analise\somas16-up-por-bloco.txt`.
- Uso pretendido: se o pedal responder ao 0x24 também sobre a região de código (que a leitura 0x23 mascara), dá para **conferir, sem gravar, se o firmware do pedal é igual ao .up** (portão do plano do firmware novo). Regra 2 do projeto: só enviar com OK de Gabriel.

## Teste do opcode 0x24 no pedal: RESULTADO (2026-11-27, 22:28-22:35) — CORREÇÃO da conclusão anterior
- [VERIFICADO] Com OK de Gabriel foi enviado SÓ o teste A (quadro `f0 00 32 11 49 00 00 00 00 1c 66 19 00 40 02 00 00 00 2c 01 f7`, mem 0, endereço 0x6731C, 20) e, como o 1º envio pareceu "sem resposta", **repetido uma vez** (mesmo quadro) com registro de qualquer resposta. O pedal respondeu **ACK**: `F0 00 32 01 08 00 00 40 00 7E 01 F7` = decodificado `00 59 00 | 01 00 00 | 01 | FE` (tipo 0x00, conteúdo `01` = aceito). **Não devolveu soma.** O 1º envio provavelmente recebeu o mesmo ACK, ignorado pelo script antigo (esperava tipo 0x24). Total: 2 envios de 0x24. O teste B NÃO foi enviado e **não deve ser enviado**.
- [VERIFICADO] Logo depois do 1º envio: banco, config, identidade, live e loopback idênticos aos de 21:00 (SHA256).
- [CONCLUSÃO REVISTA] No modo normal o pedal trata o 0x24 como mensagem de escrita-like (aceita e responde ACK), o que **concorda com o `cubecontrol`** ("register/DSP write", 9 bytes) e contradiz a leitura do CubeSuite. Hipótese: 0x24 tem dois significados conforme o modo (normal: escrever; atualização/bootloader: soma), ou o pedido do CubeSuite usa outra carga. O que o pedido A teria feito como "escrita" (mem 0, endereço 0x6731C, valor 20 = 0x14) é DESCONHECIDO. Verificar: ver abaixo o dump de comparação.
- **Lição / regra:** NÃO enviar mais 0x24 (nem outros opcodes não conhecidos) sem confirmar o efeito; um opcode lido num decompilado de outro modo não é prova do comportamento no modo normal. O critério "ler o código fonte de origem" não bastou porque as fontes (CubeSuite vs cubecontrol) divergiam; devia ter pedido a Gabriel que aceitasse o risco de escrita antes de enviar. Falha minha, sem efeito colateral conhecido até agora.
- [VERIFICADO] **Verificação após os 2 envios de 0x24** (dump completo `backup\flash-dump-20261127-222922` contra `backup\flash-dump-20261127-214232`, 524.288 B cada): **0 bytes diferentes** em 0x60000-0x80000 (tabelas, IR, log de presets do setor 0x72000, setores 0x73000-0x7FFFF). Banco/config/identidade/live/loopback também idênticos (SHA256). Nenhuma alteração persistente encontrada. O ACK pode ter afetado só estado volátil (RAM) ou nada.
- [VERIFICADO] **Correção sobre a região "mascarada" 0x0-0x5FFFF:** o conteúdo devolvido **não é estável**: 172.039 bytes diferiram entre os dois dumps, todos nessa metade (no dump de 21:42 ~99% 0xFF com bytes esparsos; no de 22:29 ~41% 0x00 e ~55% 0xFF), e não coincide com o .up além do acaso. Portanto não é "preenchimento fixo" nem código: é provavelmente **lixo de um buffer não preenchido** (o tratador de leitura só entrega dados de uma lista de regiões, a partir de 0x60000, e devolve o buffer anterior nas demais). Isso reforça que **o código do pedal não é lido por SysEx** e que a leitura dessa região não serve para nada. [SUPOSIÇÃO] causa do lixo = buffer reutilizado.
- Estado: nada a desfazer. 0x24 e qualquer opcode não confirmado ficam PROIBIDOS sem novo OK explícito de Gabriel após análise do efeito.

## Caminhos de atualização (2026-11-27, 22:50, só análise offline)
- [VERIFICADO] `up/PD10.bin` contém `AC791N_STORY`: é firmware de um chip **Jieli AC791N** de outro produto, não do Cube Baby e não um pacote do CubeSuite. Correção da suposição anterior.
- [VERIFICADO] **Formato do pacote do CubeSuite** (`FUN_004fcd80`): cabeçalho de 0x80 B com o texto `Data Number` em 0x70, número de entradas (1 B) em 0x7B e checksum de 4 B dos primeiros 0x7C bytes em 0x7C; depois N entradas de 0x80 B, cada uma com checksum em +0x7C ("Data%ul header checksum Error"); os blocos de dados são XOR 0x59 + zlib. O CubeSuite abre só **`*.dat`** ("Open firmware file", `DAT Files(*.dat)`) e baixa `~webfirmware.dat` do servidor (`/resources/Update/Firmware/path.xml`, `getFirmwareList`). **Não abre `.up`.**
- [VERIFICADO] O `.up` NÃO tem esse formato (começa com `CONFIG`; não tem `Data Number` em 0x70).
- [SUPOSIÇÃO] Dois caminhos de atualização: (1) **CubeSuite + `.dat`** por SysEx (0x21 apagar, 0x22 gravar, verificação) com o pedal em "modo de atualização"; (2) **app de celular, OTA por Bluetooth**: o firmware grava o que recebe em `0:\sl_update.upd2` (há também `0:\sl_update_root.bin`) e o bootloader aplica; o `.up` (cabeçalho `CONFIG` + CRC-16/CCITT-FALSE) seria a imagem desse caminho. A mensagem do CubeSuite "The current firmware version is too early. Use APP ota" sugere que versões antigas só sobem pelo app.
- [SUPOSIÇÃO] Como entrar no modo de atualização não está no CubeSuite (só "Please enter update mode !"); deve ser uma combinação de botões do pedal (relato "C + Power"). NÃO testar sem procedimento confirmado.
- Consequência para o plano: para um firmware novo seria preciso (a) um pacote `.dat` oficial do Cube Baby para entender o caminho do CubeSuite (layout de flash no ini "FLASH n", endereços, bootloader), ou (b) entender o caminho OTA (formato `.up`/`sl_update.upd2`). Nenhum dos dois exige mexer no pedal para ser estudado.

## Fontes de firmware na internet (2026-11-27, 23:00, só leitura de páginas)
- [VERIFICADO] Servidor da fabricante `47.107.244.214:7080` continua sem resposta (path.xml e FirmwareList, curl 20 s).
- [VERIFICADO] Página oficial M-VAVE (https://www.m-vave.com/download): para "CubeBaby, CubeBabyAc, CubeBabyBass, H8" só oferece o **CubeSuite** (Windows `CubeSuite.zip` e Mac `CubeSuite.dmg` em `yms-file-store.oss-cn-hongkong.aliyuncs.com/software/pc/`); não há arquivo de firmware do Cube Baby avulso. O M-UPGRADE da mesma página não cita o Cube Baby. Versão/tamanho não mostrados.
- [RELATO] Fórum Musiquiatra ("Cube Baby - Update Firmware", 2022-2023): CubeSuite 2.7.3 oferece uma **lista de 3 firmwares**; atualização com **arquivos `*.up`** por um "flash loader" ou pelo CubeSuite; um usuário conseguiu com CubeSuite e o pedal mostrou **"version B"**; modo de atualização = **ligar segurando o switch C**; há "vários modelos de hard" e firmwares que não servem para unidades antigas; um vídeo citado diz que gravar firmware do H8 trava o Cube Baby; usuário afirma que unidade M-VAVE não atualiza com o software Cuvave (não confirmado). Os guias do Scribd só mostram resumo (16 passos: ferramenta de gravação, segurar pedal ao ligar, não desconectar). Sites "gofirmware.com" descartados (agregadores genéricos de ROM Android).
- **CORREÇÃO:** o CubeSuite **usa `.up`**: a lista interna de firmwares vem de `bin\up` (onde está o `cubebaby_A_20220706.up`); o que não existe é filtro `.up` na janela de abrir arquivo (lá só `.dat`). S4 reforçada: "A"/"B" = variantes de hardware do Cube Baby normal. Gravar a variante errada pode travar o pedal.
- [SUPOSIÇÃO] O `CubeSuite.zip` oficial atual da M-VAVE pode trazer `.up` mais novos (variantes A e B) na pasta `bin\up`. Baixá-lo exige OK de Gabriel (download de arquivo); seria só extraído numa pasta nova para análise offline, sem executar.
- [VERIFICADO] O `Downloads\CubeSuite.zip` (14.785.970 B, baixado por Gabriel em 2026-11-27 19:21) é o pacote atual: **CubeSuite V2.8.10** (exe 3.945.984 B), enquanto a cópia da Área de Trabalho é **V2.8.6** (exe 3.923.456 B, de 2024; foi a analisada no Ghidra). Os dois trazem em `bin\up` **só** `cubebaby_A_20220706.up` (SHA256 d99a9bc4…bd743, idêntico) e `PD10.bin` (idêntico). Logo o firmware oficial disponível é só a variante A de 2022-07-06; não há variante B nem versão mais nova no pacote. A análise do CubeSuite feita na V2.8.6 pode diferir em detalhes da V2.8.10 (não comparado).
- [RELATO de Gabriel, 2026-11-27] Ele acredita que o pedal está com a versão de 2022 (o `cubebaby_A_20220706.up`). Coerente com as tabelas 0x60000-0x68FFF do pedal = .up em 99-100% (VERIFICADO), mas o código não foi comparado. Forma segura de confirmar: abrir o CubeSuite com o pedal ligado e ler o **título da janela**, que pelo código mostra "Connected - <nome>, Ver=V<versão>" (sem clicar em atualizar nem em reset).
- [RELATO de Gabriel, 2026-11-27] O CubeSuite em uso no PC é o **V2.8.10** (o do Downloads). Texto completo do título com o pedal conectado ainda não informado.
- [VERIFICADO, foto de Gabriel 2026-11-27, `backup\fotos\cubesuite-titulo-20261127.jpg`] Título com o pedal conectado: **`CubeSuite V2.8.10 - (Cube Baby, Ver=V0.0.1)`**; tela inicial mostra o botão "Cube Baby*". O CubeSuite reconheceu o pedal como modelo Cube Baby (não "Unknown device" nem "Please enter update mode").
- [SUPOSIÇÃO] "V0.0.1" vem da resposta à mensagem 0x12 que o CubeSuite envia ao abrir (resposta capturada `01 00 00 00 00 00`, ou seja 0.0.1). O pedal da comunidade (fixture 003) devolveu a MESMA resposta, então esse número provavelmente é igual em todos os Cube Baby e **não distingue** a versão de 2022 de outras nem a variante A/B. A versão de 2022 continua só como RELATO de Gabriel + tabelas 99-100% iguais ao .up.

## REA (morluto/rea): avaliado em 2026-11-27, NÃO usado
- [VERIFICADO, leitura do README e docs] REA é um servidor MCP + CLI (`rea`, pacote npm `rea-agents`) que usa motores existentes (Ghidra, IDA, Hopper...) para assistentes de IA: `analyze`, `search`, `function`, `decompile`, `xrefs` com `--provider ghidra --json`. Exige **Node.js 22+** e npm (não instalado aqui) e Ghidra 12.2 com JDK. Para firmware Cortex-M bruto **não há fluxo dedicado**: as opções `--architecture`, `--architecture-variant`, `--base-address` citadas antes neste arquivo **não existem** na documentação (correção); há só `REA_GHIDRA_LANGUAGE_ID=ARM:LE:32:Cortex` (marcado como "interino, não verificado", e com ele o carregamento bruto é recusado) e uma ferramenta de tabela de vetores que pede base conhecida.
- Decisão: seguir com Ghidra headless + scripts próprios (já fazem decompilar, referências, criação de funções; base 0xBFFF00 já achada). REA só seria conveniência e exigiria instalar Node.js (pedir OK).

## REA instalado e testado (2026-11-27, com OK de Gabriel)
- [VERIFICADO] Instalados, só em pastas próprias (sem instalador, sem admin, sem mexer no sistema): **Node.js 26.13.1 LTS** portátil em `C:\Users\prest\tools\node` (zip oficial nodejs.org, 41.166.246 B, SHA256 e2edda75…a2474f1f7 conferido) e **rea-agents 6.10.1** em `C:\Users\prest\tools\rea` (npm oficial; o npm bloqueou scripts de instalação de pacotes opcionais como `frida`, que não são necessários). Ambiente: `ferramentas\rea-env.ps1`. **`rea setup` NÃO foi rodado** (alteraria configurações de Codex, VS Code, Codex etc.).
- [VERIFICADO] `rea doctor`: provedor Ghidra **disponível** com JDK 25 (`tools\jdk-25.0.5.1+2`; com JDK 21 o REA recusa) + `JAVA_TOOL_OPTIONS=-Dapplication.settingsdir=C:\ghset`. Outros provedores (IDA, Hopper, JADX, Kuna) ausentes, irrelevante.
- [VERIFICADO] **O REA NÃO analisa o firmware do pedal neste PC**: `rea analyze ... --target-format raw-binary --architecture arm --entry-point 0xc00700` é recusado: "Windows Ghidra P0 accepts native PE, DOS MZ, and explicitly selected raw 6502 targets only" (cópia usada: `C:\Users\prest\tools\rea_work\cubebaby_A_codigo_0xC00700.bin`). Para o firmware continua o Ghidra direto (scripts em `ferramentas\analise`).
- [VERIFICADO] O REA **funciona com o CubeSuite.exe** (PE x86): `rea analyze` na cópia `tools\csuite\CubeSuite_copy.exe` levou 188 s e devolveu visão geral (base 0x400000, segmentos .text/.rdata/.data). Saída: `tools\rea_work\analyze_cubesuite.json`. Útil para seguir funções/referências do CubeSuite (`rea function`, `rea xrefs`, `rea decompile` com `--provider ghidra --json`).

## ONDE PARAMOS (fim de 2026-11-27) e roteiro para retomar
**Pronto:** base de carga 0xBFFF00; mapa de memória (flash 0xC00000+, RAM 0x800000-0x840000, periféricos); 1068 funções do app decompiladas (`ferramentas\analise\decompilado-completo-20261127.c`); identificados afinador, modulação/atraso, dinâmica, EQ de 10 bandas, cadeia de módulos, salvamento de presets; CRC-16 do cabeçalho do .up; dump de todos os dados legíveis do pedal; formato de pacote e fluxo de gravação do CubeSuite; Ghidra + REA funcionando (REA só para PE, ex.: CubeSuite).
**Não dá para decompilar:** o código que o app chama na ROM do chip (0x0-0x7xxxx), na biblioteca 0xB0xxxx-0xBE5xxx e as funções copiadas para a RAM (flash, energia). Não estão no .up nem são legíveis por SysEx. Provavelmente inclui o núcleo do amp/filtros.
**Falta, em ordem (nada disso grava no pedal até o item 6):**
1. Mapear a cadeia de áudio no app: achar o callback de áudio, a ordem dos módulos (gate, amp, cab/IR, EQ, mod, delay, reverb) e onde o preset (amp 0-8, gain 0-7, tone 0-15) vira parâmetro de DSP. Offline (Ghidra).
2. Protocolo completo de atualização no CubeSuite V2.8.10 (REA/Ghidra): como ele detecta o modo de atualização, qual VID:PID/dispositivo usa, comandos e ordem (apagar/gravar/verificar/reiniciar), layout de flash. Offline.
3. Confirmar o modo de atualização e a recuperação (relato: ligar segurando o switch C; CubeSuite retoma atualização interrompida). Só observação de enumeração USB com OK; sem gravar.
4. Instalar compilador ARM (arm-none-eabi-gcc) com OK; montar o fluxo: código C -> binário -> inserção nos vazios do .up (~68 KB em 0x4EFBC-0x60100) -> desvio de chamadas -> recálculo do CRC-16 do cabeçalho -> verificação offline.
5. Planejar RAM (só ~6 KB livres): decidir o que remover (ex.: Bluetooth hands-free, karaokê) para caber efeitos novos.
6. Primeiro patch mínimo e inofensivo (ex.: mudar um valor de tabela) gravado com OK explícito de Gabriel e risco aceito, para provar o ciclo gravar -> ligar -> voltar ao original. Só depois: amp novo (waveshaper/EQ), efeitos novos, gestão do pedal.
**Riscos que permanecem:** não há dump do firmware atual (código ilegível) nem programador de bancada; a recuperação depende do bootloader, não provada; RAM quase cheia; parte do DSP é ROM opaca.
