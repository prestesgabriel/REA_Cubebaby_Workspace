# Estado do DSP, os 9 amps, IR, cadeia de áudio e parâmetros de efeitos

> Cópia de referência de 07/12/2026 do `REA_Cubebaby_Original` (commit `38ace78`), só leitura aqui: atualizar lá, não aqui. Caminhos `dsp/`, `sistema/`, `decompilacao/` citados abaixo são do repositório Original.

> Parte do `CLAUDE.md` movida em 2026-11-29 (na época sem alteração de texto; atualizada desde então) (reorganização do projeto; original em `backup\docs\pre-reorganizacao-20261129\CLAUDE.md`). Regras de segurança, decisões e estado atual: `CLAUDE.md` na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `CLAUDE.md` ou por busca nos `docs/` das áreas e em `docs/descobertas/`.

## Estado do DSP (RAM 0x834660 = base da "memória 4"; 0xF6C bytes)
0x10..0x63B = bloco do amp (0x10 liga amp; 0x11 ganho 0-7) | 0x63C modulação | 0x694 delay (0x696 u16 tamanho; 0x698 feedback; 0x6DC mix) | 0x6E0 reverb | 0x764 cab/IR (flag; 0x768 distance + 512 amostras = 2052 B, até 0xF6B) | 0xF6C volume.

## Os 9 amps [VERIFICADO]
Cada amp é um bloco de **dados** na flash (um setor de 4 KB em 0x60000 + n*0x1000), igual ao .up e gravável pelo SysEx normal.
- `FUN_00831504(n)`: lê 0x62B bytes de **flash 0x60001 + n*0x1000** para estado+0x11 (n = 0..8 = byte 0 do preset). Um amp por setor de 4 KB.
- `FUN_00831528(n)`: IR/cab lê 0x807 bytes de flash 0x69001 + n*0x1000 (n = cab-1, 0..7).
- Formato do bloco (offsets relativos ao início do setor; revisado 2x em 2026-11-28 nos 9 amps do .up e da cópia lida do pedal, `AmpChk.java`/`AmpRun.java`):
  - [VERIFICADO 2x] +0x000 = `01 07` nos 9 amps.
  - **Processador do amp = `FUN_008328f0`** (RAM 0x8328F0; recebe o bloco do amp em estado+0x10, onde byte 1 = ganho). Auxiliares: `FUN_008327c8` (busca na curva), `FUN_00832860` (clipper suave), `FUN_0083276c` (biquad final).
  - Campos [VERIFICADO 2x = código de FUN_008328f0 + dados dos 9 amps, idênticos no .up e na cópia do pedal]:
    | Offset | Uso no código | Dados |
    |---|---|---|
    | +0x01 | índice do ganho (0-7) | 07 de fábrica, sobrescrito pelo knob |
    | +0x0C + ganho*4 | pré-ganho por posição do knob (8 floats) | ex.: amp1 0,007..0,06; amp6 30..100 (não precisa ser crescente: amp 3 não é) |
    | +0x2C + ganho*4 | ganho depois da curva, por posição do knob (8 floats) | |
    | +0x4C | limite do controle automático de nível | 0 nos 9 amps (desligado de fábrica) |
    | +0x50..+0x117 | filtro de entrada: 10 biquads x 5 floats | 90/90 etapas estáveis (deslocado 4 B: 25/81) |
    | +0x118 | multiplica o pré-ganho | -0,0145..11,9 |
    | +0x11C..+0x518 | **curva de 256 pontos**, índice = x*256 com interpolação; negativos usam a curva espelhada; acima do índice 255 usa +0x518 | ponto 0 = 0 e ponto 255 ~ 1,0 nos 9 amps |
    | +0x51C..+0x5E3 | filtro depois da curva: 10 biquads x 5 floats | 90/90 estáveis (deslocado: 9/81) |
    | +0x5E4 | nível de saída do estágio | -31,2..17 |
    | +0x5E8..+0x61F | filtro de decimação: 2 etapas de 7 floats (5 coeficientes + 2 extras) | 18/18 estáveis com passo de 28 B (.up e pedal); o "amp 1 fora" era leitura com passo errado de 20 B |
    | +0x620 / +0x624 | mistura: sinal processado / sinal original | ex.: 6,1 / 0,3 |
    | +0x628 | limiar do clipper suave (saída x 0,6, teto 0,9999) | 0,5..12 |
  - Sobreamostragem 2x: o laço processa 2 subamostras por amostra (média da anterior com a atual).
  - Constantes do código: escala da curva 256,0 / -256,0; clipper 0,9999 e 0,6; passos de nível 0,002 e 0,005; 0,2.
- O que NÃO está neste processador: tone (16 conjuntos de 56 B em 0xC488C0, aplicados depois do amp; ver "Cadeia de áudio") e cabinet.
  - A "dobra" de alguns amps (curva atinge 1,0 antes do ponto 255 e cai) é real nos dados; efeito sonoro não verificado.
- [VERIFICADO] Amp tocando na RAM: **byte k do setor = estado + 0x10 + k** (exceto k = 1 = índice do ganho). A 4ª posição do seletor = amp 3; o pedal relê o amp da flash ao trocar de amp.

### Pré-ganho, simulador e valores de fábrica
- Ferramenta: `referencia\dsp\amp\AmpSim.java` (reproduz FUN_008328f0: pré-ganho, filtros, curva espelhada com interpolação). Relatório visual: `referencia\dsp\amp\relatorios\amps-cube-baby.html` (dados em `referencia\dsp\amp\relatorios\amps-dados.json`).
- [VERIFICADO 2x] Resposta dos filtros calculada por dois métodos (fórmula e impulso + DFT): diferença máxima 0,0000 dB nos 9 amps; resultados idênticos com o .up e com o dump do pedal (JSON byte a byte igual). Obs.: os dois métodos testam a minha implementação; a convenção do biquad (y = b0x+b1x1+b2x2 - a1y1 - a2y2) é sustentada pelo teste de estabilidade 90/90 e pela recusa da convenção oposta (polos instáveis).
- [VERIFICADO] Pré-ganho efetivo (+0x0C x +0x118), knob mínimo..máximo: amp0 0,0003..0,0027; amp1 0,008..0,069; amp2 2,5..75; amp3 9..34; amp4 6..179; amp5 0,25..30; amp6 e amp8 -0,44..-1,45 (fase invertida); amp7 10..500.
- [VERIFICADO 2x, 01/12] Taxa interna de 96 kHz: base de 48 kHz (medida + código) e `amp_processar` processa 2 subamostras por amostra (interpolação linear, depois média); ver `descobertas/08`. Limitação estrutural [VERIFICADO no código]: a curva é espelhada (simétrica), então o estágio não gera harmônicos pares por si.
- Valores de fábrica [VERIFICADO no .up]: pré-ganho efetivo (×+0x118) cresce em todas as posições nos 9 amps (amp 3: posições 1 e 2 iguais); nível pós-curva é constante por amp, exceto amps 3 e 4 (cai 4 dB).

### Nomes dos amps
[RELATO] Ordem no seletor (manual Sinco CUBE-BABY em manuals.plus e anúncios LEKATO/Mercado Livre/Reverb): 1 US GOLD 50 B, 2 UK Gold Clean, 3 Cali-MK 3 Clean, 4 Power-Zone Dist, 5 Power-Zone Clean, 6 US Gold 100 Clean, 7 Cali JP A, 8 Cali JP B, 9 Gas Station Clean. O manual agrupa 1-2, 3-5 e 6-9 em três categorias de timbre (tradução ruim: "surd", "overload", "distortion").
[RELATO] Os nomes seguem a convenção da Mooer (mesmo ecossistema chinês). Pela linha Micro Preamp da Mooer: Gas Station = Diezel Hagen; Power-Zone = Koch Powertone; Cali-MK 3 = Mesa/Boogie Mark III; US Gold 100 = Friedman Brown Eye 100 (BE-100); UK Gold 900 = Marshall JCM900.
[SUPOSIÇÃO] US Gold 50 = Friedman de 50 W; UK Gold = alguma Marshall (qual, não dito); Cali JP = Mesa/Boogie JP-2C (John Petrucci). [VERIFICADO 2x, 01/12] Posição 1 do seletor = amp 0 do firmware (código sem tabela de troca + prova da 4ª posição; `descobertas/06`).
[VERIFICADO no firmware, comparação parcial] Pré-ganho efetivo: amp 7 vai até 500x (o mais alto, coerente com "Cali JP B"); amp 8 só -0,44..-1,45x (coerente com "Gas Station Clean"). Os nomes "Clean" não batem todos com os ganhos medidos (ex.: amp 4 "Power-Zone Clean" chega a 179x): falta confirmar a ordem ouvindo.

## Bloco de IR
- **Numeração:** `protocolo.js`, `cube-write-sector.ps1` e `UpTool.java` usam IR **0-7** (0x69000-0x70000); o Studio e o seletor falam em IR/cab **1-8** (cab n = IR n−1). Há um 9º setor em 0x71000 (aparece como "ir8" nos backups), fora das travas de gravação.
- **CORREÇÃO [VERIFICADO no .up, 8 slots]: o bloco de IR na flash tem 2056 B** (flag u32 + ganho float + 512 amostras float; último valor não zero no byte 2052-2055, zeros depois). Isto bate com o código (`ir_carregar_slot_flash` lê 0x807 B a partir de +1). O "2052" citado antes é ganho + amostras (o trecho 0x768.. do estado do DSP), sem o flag.
- RAM do IR que toca: estado+0x764 flag, +0x768 distance, +0x76C 512 amostras float (= slot da flash do cab ativo, 0 B de diferença). Saída × (1 − distance). Escrita travada em [0x768, 0xF6C) (`irRamWriteRequest`/`irRamReadRequest`).
- [VERIFICADO] Slots de IR do pedal têm o mesmo formato do .up (u32 flag + float ganho + amostras float): slots 3-5 com flag 1 e ganho 0,66-0,70; slots 0-2, 6 e 7 com flag 0 e ganho 0,5 / 0,49. Mas os bytes **não são iguais** aos blocos do .up (3700-4040 bytes diferentes por slot): o pedal tem IR diferentes dos de fábrica do .up, ou o .up não é o conteúdo atual.

## Cadeia de áudio
Fonte: decompilado v6 + instruções de máquina (`REA_Cubebaby_Original\decompilacao\saidas-texto\ins-cadeia-audio-20261128.txt`, `ins-cab-ir-20261128.txt`, script `ListIns2.java`). Os dois métodos concordam.
- [VERIFICADO] `FUN_00c49934` registra 2 funções de processamento num nó de áudio (campo +0x28) conforme o tipo do nó (byte alto de +8): **0x17 → 0x809E81 → `FUN_00832c10` (amp)**; **0x13 → 0x809E71 → `FUN_00832d24` (efeitos)**. Ambos recebem blocos int32 (Q31), convertem ×2^-31 para float e devolvem Q31 saturado. [VERIFICADO 2x, 01/12] o nó 0x17 (amp, núcleo 0) roda antes do 0x13 (efeitos, núcleo 1), no mesmo buffer (código + lista na RAM; `descobertas/07`).
- [VERIFICADO] Nó 0x17 (`FUN_00832c10`, estado 0x834660): modo 1 = reinicia flags dos blocos (0x10, 0x63C, 0x694, 0x6E0, 0x764) e cala; **modo 2 = normal**: passa-alta fixo `FUN_00832b80` (b0=b2=0,9980581, b1=-1,996116, a1=-1,996112, a2=0,9961202; ~20 Hz a 48 kHz) → `amp_processar`; modo 3/4 = afinador (cala a saída).
- [VERIFICADO] `amp_processar` por amostra: subamostras {anterior, média(anterior, atual)}; pré-ganho com rampa de 0,002/amostra até +0x0C[ganho]×+0x118; para cada subamostra: 10 biquads (+0x50) → curva (+0x11C; x≤0 usa o espelho; índice trunc(|x|·256), >254 = ponto 255) → ×(+0x2C[ganho]) → 10 biquads (+0x51C) → ×(+0x5E4); depois **média das 2 subamostras → 2 biquads (+0x5E8) → 2 biquads do TONE** (RAM 0x8173C8, copiados por `preset_aplicar_no_dsp` da tabela 0xC488C0+(15-tone)×0x38) → saída×(+0x620) + entrada×(+0x624) → clipper (limiar +0x628; K=0,9999; ×0,6) → nível automático (=1,0 com +0x4C=0). Ou seja: **o tone é um par de biquads depois do amp, na taxa base**; os filtros +0x5E8 rodam na taxa base (não 2x).
- [VERIFICADO] Nó 0x13 (`FUN_00832d24`): volume com rampa de 0,025 por bloco (0x8174B8 → alvo 0x8355CC); **ordem: `FUN_00833864` (modulação, estado+0x63C) → `delay_mod_processar` (+0x694) → `FUN_00833938` (reverb, +0x6E0) → `FUN_00833130` (cab/IR, +0x764) → ×volume → limite ±0,9999 (`FUN_0083563c`)**. O cab fica DEPOIS do reverb.
- [VERIFICADO] Cab/IR (`FUN_00833130`): convolução direta de 512 pontos (`FUN_0080a66a`, y[n]=Σh[k]x[n-k], 8 saídas por vez) com as amostras em estado+0x76C; saída × **(1 − ganho)** (ganho = float +4 do bloco de IR, 0,69-0,78 nos de fábrica; o CubeSuite chama de "Distance"). Flag 0 = desligado (passa direto).
- Simulador no editor (aba **Ouvir**): `studio\simulador.js` (amp → tone → cab → volume; sem mod/delay/reverb). [VERIFICADO 2x] igual, amostra por amostra (diferença 0), à referência independente `referencia\dsp\amp\AmpRender.java` em 9 casos (todos os amps, vários ganhos/tones/cabs/níveis), em 2 rodadas (`teste-simulador.js`); nenhuma etapa de filtro zerada nos 9 amps. Limite: as duas implementações vêm da mesma leitura das instruções; a fidelidade ao som real só se confirma ouvindo o pedal. Nível de entrada do conversor (quanto vale 1,0 em volts) desconhecido.

## Parâmetros internos de mod/delay/reverb (RAM; temporários)
- [VERIFICADO no código] `preset_aplicar_no_dsp` só reescreve um parâmetro do DSP quando o campo do preset/LIVE MUDA (compara com o cache em 0x80CB14). Logo, um valor interno escrito na RAM fica até: mexer no knob daquele efeito, trocar de preset, ligar/desligar a seção, ou desligar o pedal. **Não há onde salvar** (as tabelas ficam na área de código; o SysEx não grava lá): seria só temporário.
- **Modulação** (estado+0x63C): +1 tipo (5 = chorus, 2 = phaser); +8 = 0x834CA4. Chorus: tabela 0xC4878C, 7 × (0,4; 8e-6..45e-6) → o knob de intensidade **só muda a velocidade do LFO** (incremento por amostra: ~0,4..2,2 Hz a 48 kHz; a unidade do incremento é SUPOSIÇÃO); 0,4 fixo (provável profundidade); +0x4C = 0,85 fixo (provável mistura/realimentação). Phaser: tabela 0xC48CC4, 7 × 1e-5..5e-5 (velocidade); fixos +0xC = 5000, +0x10 = 300, +0x14 = 3000 (provável faixa de frequência em Hz), +0x18 = 0,64 (provável realimentação).
- **Delay** (estado+0x694): +2 tamanho (u16, amostras, máx. 16383 = 341 ms; o preset só dá 32 passos); +4 feedback (float, byte/128); **+8 = 0,1 e +0xC = 0,01: modulação embutida da linha (profundidade e velocidade do "wobble")** [VERIFICADO no processador]; +0x10..+0x47 = 2 biquads de 7 floats (filtro do eco: tom) iniciados de 0xC48888; +0x48 mix (<0,5: seco 1 e molhado 2x; ≥0,5: seco cai).
- **Reverb** (estado+0x6E0, 6 filtros "comb" + 2 all-pass, int16): +1 = 0x50 ganho do molhado; +3..+8 abafamento de cada comb (de 512); **+0xA..+0x15 = ganho de cada comb (Q14) = tempo de decaimento** — o knob (1-15) escolhe uma linha de 0xC487C4 (2943..14612, ~0,18..0,89); +0x16..+0x21 tamanhos dos combs (1193..1511 amostras), +0x22/+0x24 all-pass (449, 653), +0x26 pré-atraso (238); +0x28 = seco (1,0) e +0x2C = molhado (0,2..0,9, tabela 0xC48CE0); +0x30 = 3 biquads de 7 floats (tom do reverb); +2 = byte 8..120 da tabela 0xC48878 (uso não identificado). Mudar tamanhos/pré-atraso exige reiniciar os buffers: não mexer.
- [VERIFICADO no código, tabela de saltos lida nas 2 leituras de RAM (0x80C39C)] processadores de modulação: tipo 5 = chorus `FUN_00833754` (+4 forma do LFO, +8 profundidade, +0xC velocidade, +0x10 realimentação, +0x4C mistura); tipo 2 = phaser `FUN_0083343c` (+5 nº de etapas−1, +8 velocidade, +0xC 5000 = largura, +0x10/+0x14 = frequência mín./máx. do sweep, +0x18 = nível de saída).
- Não há onde salvar esses parâmetros no firmware atual (tabelas na área de código).
- [VERIFICADO, pedal real, 2026-11-28, com OK de Gabriel] 1º envio: valores lidos = análise (reverb 5: Decay 75%, Damping 40, Mix 0,4); Decay 95% e Mix 80% escritos e relidos 2x iguais; **Gabriel ouviu o reverb mais longo e mais alto**. Ele acha a cauda "digitalizada" (causa provável, lida no código: reverb em ponto fixo de 16 bits, Schroeder simples; correção real só no firmware novo).
- **[VERIFICADO na desmontagem] o abafamento é lido com SINAL (`ldrsb` em 0x8339EC/0x833A10/0x833A34); o ganho +1 também (0x8339D6).** O limite antigo (200) deixou o pedal com 150-160 = −106..−96 (filtro clareando; Gabriel "não sentiu diferença"); corrigido no pedal para 40-50 (relido 2x) e o limite passou a 127. Damping máx. = 127/512: efeito leve.
- **Tone do reverb** (novo): troca a 3ª etapa do filtro de saída (estado+0x748, 5 coef.; fábrica = [0,8417 −0,2217 0,1548 −0,4296 0,2044], igual na RAM do pedal) por passa-baixa RBJ 1-16 kHz (calculado para 48 kHz, taxa verificada em 01/12; knob em %); trava de estabilidade no protocolo. Esse filtro só é reiniciado ao ligar o reverb, então NÃO volta ao girar o knob de reverb. [VERIFICADO, pedal real] Tone 30% e Damping 100% (117-127) escritos e relidos 2x.
