# Cube Baby Studio, UpTool, cube-write-sector e Fase 4

> Parte do `CLAUDE.md` movida em 2026-11-29 (na época sem alteração de texto; atualizada desde então) (reorganização do projeto; original em `backup\docs\pre-reorganizacao-20261129\CLAUDE.md`). Regras de segurança, decisões e estado atual: `CLAUDE.md` na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `CLAUDE.md` ou por busca em `docs/referencia/`.

## Cube Baby Studio e ferramentas

### Editor web
- Pasta `studio\`: `studio.html` (**Cube Baby Studio**, o editor do usuário), `index.html` (editor técnico), `protocolo.js` (envelope SysEx e travas), `simulador.js` (usado pelo `index.html`), `servidor.js` (Node sem dependências, só 127.0.0.1:8765; entrega o .up em `/firmware.up`); testes em `studio\testes\` (`teste-protocolo.js`, `teste-gravacao.js`, `teste-fino.js`, `teste-simulador.js`, `teste-ponte-firmware.js`, `teste-studio-navegador.js` e `quadros-ps.ps1`).
- Abrir: `C:\Users\prest\tools\node\node.exe studio\servidor.js` e acessar http://localhost:8765/studio.html no **Chrome** (o painel de navegador do app do Claude não libera Web MIDI). `.claude\launch.json`: "editor-cube-baby".
- Visual: base no design de Gabriel de 28/11 (cópia `antigos/design-studio-20261128-1728.html`, contém código de comunicação da demo: não publicar) + **redesign de 2026-12-01** feito com Gabriel numa maquete privada (https://claude.ai/artifact/DX8PBdpgKb3CQx71wwZCpG). Cópia do Studio anterior: `antigos/studio-antes-redesign-20261201.html`. Funções com o protocolo validado; sem 0x24. **O redesign ainda não foi conferido na tela nem no pedal.**
- Redesign: topo sem subtítulo; sem o aviso "Sem pedal"; listas suspensas próprias em todas as telas (menos a de patch no diálogo de firmware), com teclado e fechamento ao tirar o mouse; amps em Clean/Crunch/Hi-Gain (agrupados pelo nome, não confirmado) com submenu (até 900 px, abaixo do grupo); ficha de referência dos 9 amps (RELATO/SUPOSIÇÃO). Responsivo em 900 e 760 px.

**Comportamento atual:**
- Conectar: identidade + presets 2x (~1 s); IRs e amps lidos em segundo plano, 2x cada (até 3 tentativas). Lê modo/preset 2x e depois a cada 700 ms (travado em 0x80CB00-0x80CC00).
- **LIVE edita** (RAM, na hora); **PRESET só mostra** (o modo segue o pedal). "Salvar no preset…" grava o som em A/B/C com confirmação digitada, confere RAM 2x e o último registro do setor 0x72000 (compara com o preset **salvo** na flash, não com a RAM).
- Cabeçalho: "Vol. preset" (byte 5, aplicado no fim da cadeia) e knob "Master (pedal)", só espelho do knob físico.
- Knobs em % (o pedal continua em passos: gain 8, tone 16, reverb 16, time 32; ms ao lado, delay ms = (2400+450·passo)/48, 48 kHz verificado em 01/12). Modulação = tipo + intensidade 1-7: chorus = 7−intensidade, phaser = 8+intensidade, off = 8 [VERIFICADO de ouvido].
- **Slot 1 Twin Reverb e slots 2–9 EQ 4 bandas (02/12, offline):** para `TYPE 1`, `painelTwin` mostra Gain, Bass, Mid, Treble, Presence, Master e seletor `Knob Tone no pedal` (`P.TWIN_BANDAS`), escondendo Range/Mix/Comp/Curva. Para `TYPE 2–9`, `controlesEq4` substitui o knob `Tone` único por **EQ (4 bandas)** (`Bass/Middle/Treble/Presence`, `−12..+12 dB`, `0..14` com `7 = 0 dB`) + seletor `Knob Tone no pedal` (`0..3`), mantendo Range/Mix/Comp/Curva. Ambos usam `P.liveExtraWriteRequest` (`0x80CB81..0x80CB83`) no LIVE, sincronizam `LIVE[2]` e gravam todos os `16 B` em `#btnSave` / `gravarBanco` (Gain 7 bits só no slot 1). Falta testar no pedal real (OK de Gabriel antes de enviar).
- **No plano (`plano-firmware-novo.md`, Etapa 5.10):** validar biblioteca no Studio (amps, modulações, delays, reverbs e IRs) com lista suspensa para escolher o banco de gravação no pedal.
- Menu: Baixar backup, Voltar ao estado da conexão (presets; frase `GRAVAR presets`; volta em 1/12), Restaurar de fábrica, Firmware do pedal, Modo técnico. A frase de confirmação ignora maiúsculas e espaços e aceita Enter. **Restaurar de fábrica (1/12; a única que volta tudo de uma vez): presets A/B/C + 9 amps + 8 IRs** a partir do .up (os IRs de Gabriel são substituídos). Lê 0x60000-0x71000 2x, uma confirmação ("GRAVAR fabrica"), baixa uma cópia desse intervalo (`antes_0x60000-0x71000_….bin`, SHA-256 no registro) e a dos presets, grava só os setores diferentes (releitura 2x cada), para na primeira falha; repetir conserta. Testado só em pedal falso; **falta no pedal real (OK de Gabriel na hora).**
- **Prioridade na porta:** uma mensagem por vez, ajustes ao vivo na frente, passando entre os quadros de uma gravação (corrigiu o atraso de Bass/Presence). [VERIFICADO no pedal] knobs de amp, delay, reverb e volume respondem em 1-36 ms.
- **Gravação (1/12):** ajustes de amp e IR mudam só a RAM, em tempo real; **"Salvar no preset…"** grava na flash o amp e o IR que o preset usa (ajustes em outros ficam só na RAM e se perdem); **a confirmação digitada (`GRAVAR preset X`) lista o amp e o IR que também vão para a flash, e é pedida mesmo quando o preset não muda** (1/12). **Importar IR** grava no slot depois de **uma janela de confirmação sem frase** (1/12; antes gravava sem pergunta): lê 2x, baixa a cópia do IR anterior, apaga+grava, relê 2x; exige pedal conectado. Se uma gravação de amp/IR falhar, a nova tentativa parte da cópia boa guardada antes de apagar (só enquanto a página não é recarregada). **Recuperação no painel do amp e do IR (1/12):** "Voltar ao amp/IR anterior" (cópia desta sessão) e "Gravar arquivo de setor…" (ex.: `antes_….bin`), sempre com a frase `GRAVAR amp n`/`GRAVAR IR n`, cópia baixada antes e releitura 2x. Se o pedal troca de amp/IR e volta, o Studio reenvia o que não foi salvo.
- IR: importar WAV, Distance, Low/High Cut, Volume IR, cortar silêncio, normalizar, gráficos. Saíram do Studio (1/12): audição no navegador, ler slot, baixar WAV/setor e o "IR de fábrica" por slot; voltaram no mesmo dia, na faixa "Recuperação", "Voltar ao IR anterior" e "Gravar arquivo de setor…" (o editor técnico `index.html` continua com Baixar setor, Gravar arquivo e Restaurar fábrica).

**Painel do amp (por TYPE, vale para todos os presets)** — `P.ampRamWriteRequest(k, bytes)` trava k em [2, 0x62C); só o campo alterado é enviado:
| Grupo | Controle | Campo no setor |
|---|---|---|
| GAIN | Gain | knob do preset (8 posições) |
| GAIN | Range | +0x118 (±12 dB) |
| EQ | Bass | etapa 9 do filtro de entrada (prateleira grave 250 Hz, −12..+6 dB; livre nos 9 amps) |
| EQ | Tone | knob do preset |
| EQ | Presence | etapa 9 do filtro de saída (prateleira aguda 4 kHz, ±12 dB; só amps 0,1,2,5,7) |
| VOLUME | Volume | +0x5E4 (−24..+12 dB) |
| VOLUME | Mix | +0x624 (0-100%) |
| VOLUME | Comp | +0x628 invertido (±12 dB; mais Comp = limitador mais cedo) |
Filtros calculados a 96 kHz (RBJ). Range validado de ouvido no pedal.
- Painel do amp ganhou **"Curva de distorção"** (Forma: Fábrica / Atual do pedal / Suave = tanh(2x) / Média = tanh(4,5x) / Dura = tanh(12x) / Cúbica = 1,5x − (1,5x)³/3, normalizadas para 1 no fim; **Mistura** com a de fábrica; gráfico fábrica tracejada × nova). A seção "Ganho por posição do knob Gain" (+0x0C e +0x2C) saiu da tela em 1/12 (a alinhar com o projeto); o código ainda preserva os valores desses campos.
- Ao vivo agora envia **só o campo que mudou** (ex.: Bass = 20 B em k 0x104; curva = 1024 B; ganho = 32 B); troca de amp/reenvio manda tudo. Escolha de curva guardada no navegador ao salvar (como o EQ); sem ela, uma curva diferente da de fábrica aparece como "Atual do pedal".
- [VERIFICADO, pedal falso] Dura: só k 0x11C-0x51B escritos, ponto 32 = 0,906 = tanh(12·32/255)/tanh(12), ponto 0 = 0; Mistura 50% = média exata; Gain pos. 4 +6 dB → ×1,9953 só nessa posição; Bass → só k 0x104; Salvar amp → setor = RAM; sem erros. **Falta: ouvir no pedal real.** Limitação: curva simétrica (firmware espelha).

- [SUPOSIÇÃO] O significado de vários campos de mod/delay/reverb só se confirma com teste de ouvido.

**Ajuste fino (mod/delay/reverb), só RAM:** chorus Rate/Depth/Feedback/Mix; phaser Rate/Low/High/Level; delay Time (até 333 ms)/Wobble/Wobble Rate; reverb Decay/Damping/Mix/Tone. Lê só 0x63C-0x764 (`fxRamReadRequest`), escreve só a lista `P.FX` (`fxRamWriteRequest`); só no LIVE com o efeito ligado.
- **Pedido de Gabriel: "ao mexer no knob de reverb ele altera todos os parâmetros do ajuste fino".** Causa: `preset_aplicar_no_dsp` reescreve Decay+Mix (reverb), Time (delay), Rate+Depth (chorus), Rate (phaser) quando o knob muda. Mudança: esses viraram **deslocamentos** (Decay ±, Mix ±, Time ± ms, Rate ×, Depth ±) sobre a base lida logo depois do knob mudar, e o Studio os reaplica a cada mudança do knob (no Studio ou no pedal). [VERIFICADO, pedal falso que imita o firmware] reverb 5 + Decay +10% + Mix +20% → girar para 8 → RAM = linha 8 + 10% e 0,55 + 0,2. [VERIFICADO de ouvido por Gabriel, pedal real, 2026-11-28] os ajustes continuam ao girar o knob de reverb.

**Gravação de setor pelo editor** (`eraseRequest`/`writeRequest`/`quadrosSetor`):
- No editor técnico (`index.html`): Baixar setor, Gravar arquivo (4096 B; confere `01 07` do amp ou o flag do IR), Restaurar fábrica e, nos amps, Gravar nível (+0x5E4 = fábrica × 10^(dB/20), −24..+6 dB). Botões só ativos com o pedal conectado e bloqueados durante leituras/gravações.
- Lição para testes automatizados: escolher o knob pelo rótulo.
- `protocolo.js`: `eraseRequest`/`writeRequest`/`quadrosSetor` (0x21/0x22, mem 0). Travas: só setores inteiros de amp 0-8 e IR 0-7 (0x60000-0x70FFF); qualquer quadro fora disso é recusado; conferência offline (decodificar e remontar = dados) antes de enviar. ACK = tipo 0x00, conteúdo 0 (não prova a gravação: sempre relê).
- Fluxo: lê o setor 2x → se já igual, não grava → confirmação → baixa antes.bin → relê e confere que não mudou → apaga (ACK, 30 s) → 64 blocos de 64 B (ACK, 10 s) → relê 2x. Quadros idênticos aos da implementação PowerShell usada no pedal.
- [VERIFICADO 2x, pedal real, 2026-11-28 16:04-16:09, Chrome de Gabriel] (1) "Ler tudo" OK (28 s); "Restaurar fábrica" no amp 3 já igual: leu 2x e **não enviou nenhum 0x21/0x22** (contado na página). (2) **Gabriel digitou "GRAVAR amp 3"** e gravou nível -12 dB: 4 B mudaram, antes.bin baixado, 2 releituras = novo; ele ouviu a 4ª posição mais baixa. (3) Restaurar fábrica pelo editor: 2 releituras = novo; amp 3 = .up. (4) Conferência final pelo editor: 0x60000-0x71000 lido 2x, as duas leituras com SHA-256 29c1d980… = referência `flash-dump-20261128-080038` (amps + IRs de Gabriel intactos). **A gravação do editor está validada no pedal.**
- Salvar preset e ao vivo também validados no pedal (2026-11-28: Gabriel ouviu o ajuste ao vivo na hora; o registro salvo no setor 0x72000 foi conferido).

### UpTool.java (offline)
- `firmware-original\analise\UpTool.java` (rodar com o JDK: `java UpTool.java <comando>`): `info` (cabeçalho, CRC-16 do corpo), `extrair` (setor de 4 KB de amp 0-8 ou IR 0-7), `inserir` (troca o setor e recalcula o CRC em 0x14; grava em arquivo NOVO), `autoteste`.
- Travas: só setores de amp (flash 0x60000-0x68FFF) e IR (0x69000-0x70FFF); nunca altera código, cabeçalho (exceto o CRC), presets nem sistema; recusa sobrescrever arquivos; confere que nada mudou fora do setor.
- [VERIFICADO 2x] `info` no .up: CRC gravado 0xACDE = calculado. `autoteste` 2x: extrair+reinserir os 17 setores sem mudança = arquivo IDÊNTICO (SHA-256 d99a9bc4…). Teste de alteração (cópia temporária fora do projeto, apagada): 1 byte do amp 7 mudado => só esse byte + 2 do CRC diferentes; o `info` do arquivo novo confere o CRC.

### cube-write-sector.ps1 (setor de amp/IR por SysEx)
- `ferramentas\cube-write-sector.ps1 -Kind amp|ir -N <n> -File <setor_4096B.bin>`: **padrão = só mostrar** (não abre a porta MIDI). Para gravar: `-Send -Confirm "GRAVAR amp 7"` (texto exato), só com OK de Gabriel.
- Fluxo com -Send: lê o setor atual 2x (precisam ser iguais) e salva `backup\gravacoes\<data>_<tipo><n>\antes.bin`; se já for igual ao arquivo, não grava; apaga (espera até 30 s); grava em blocos de 64 B (espera ACK 0 em cada); relê 2x e só declara sucesso se as duas releituras forem iguais ao arquivo; senão mostra o comando para restaurar com `antes.bin`.
- Travas: só amp 0-8 (0x60000-0x68FFF) e IR 0-7 (0x69000-0x70FFF); recusa endereço fora de 0x60000-0x7FFFF em qualquer quadro; setor precisa ter 4096 B; confirmação exata antes de abrir a porta.
- Risco conhecido: se a gravação for interrompida entre apagar e gravar, o setor daquele amp fica vazio (o código do pedal não é tocado); recupera regravando `antes.bin`. Ainda não se sabe como o pedal se comporta com um amp vazio.
- Validado no pedal na Fase 4. No PowerShell, deslocar um `[byte]` trunca: converter para inteiro.
- `ferramentas\cube-restore-bank.ps1 -File <48 B>`: padrão só mostra; `-Send -Confirm "GRAVAR presets"`.

## Fase 4: primeiro ciclo de gravação (2026-11-28)
- [VERIFICADO] Antes: pedal respondeu à identidade (0x11). Arquivos do teste reconferidos: `amp3_original.bin` = .up = dump 080038 (0 B dif.); teste difere em 1 byte (+0x5E7 3C→3B; nível 0,01524632 → 0,003811579).
- [VERIFICADO 2x] **Gravar setor por SysEx funciona neste pedal** (0x21 apagar + 64× 0x22 gravar em mem 0, 0x63000): 15:51 gravado o teste, 2 releituras = arquivo (backup do antes em `backup\gravacoes\20261128-155125_amp3`). 15:55 repetido a pedido de Gabriel: 2 leituras = teste, nada regravado.
- [VERIFICADO, ouvido por Gabriel] Depois de trocar de amp e voltar, **a 4ª posição do seletor ficou mais baixa**: o pedal relê o amp da flash ao trocar de amp, e **4ª posição = amp 3** (reforça "posição n = amp n-1"; só a posição 4 foi provada).
- [VERIFICADO 2x] 15:56 original restaurado, 2 releituras = arquivo (`backup\gravacoes\20261128-155608_amp3`). Conferência final: 0x60000-0x71000 (9 amps + 8 IRs) lido 2x (`flash-dump-20261128-155625` e `-155659`): 0 B diferentes entre si e 0 B diferentes da referência 080038. Pedal seguiu normal.
- Consequência: o caminho de ajuste de amps/IRs por dados está provado (gravar → conferir → ouvir → restaurar → conferir). Liberado para o editor ganhar gravação de amps/IRs, sempre com as travas e OK por gravação.
