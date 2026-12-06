# Perfis de amp e motor v2 (Cube Baby Plus 1.0.6, em desenvolvimento offline)

> Estado atual do trabalho de 06/12 para melhorar os timbres: **menos fizz/aspereza e menos som "encaixotado"**, com perfis novos (Bassman, AC30 Top Boost, JCM800) num motor comum. Plano aprovado por Gabriel em 06/12: `/root/.claude/plans/fiz-um-estudo-de-zippy-wren.md` (sessão na nuvem). Registro datado: `docs/descobertas/07-audio-dsp-ir-e-efeitos.md`. Motor de produção atual (Twin "leve" da 1.0.1–1.0.5): `motor-amp.md`.

## Decisões de Gabriel (06/12)
1. O que incomoda: **fizz/aspereza** e **som encaixotado**.
2. Começar por **perfis novos** no motor do Twin: **Marshall, Fender e Vox AC30 Top Boost**, cada um num **slot fixo no firmware**.
3. Anti-aliasing e carga de falante no **motor comum, inclusive no Twin**. A 1.0.5 continua existindo para A/B.
4. Firmware novo vai ao pedal **só depois de Gabriel gravar e ouvir a 1.0.5**; até lá o trabalho de firmware é só offline.
5. Compensação pelo IR com capturas DI (Amalgam/TONEX): **depois**.
6. Gabriel mandou um áudio DI para os testes (ver "Áudio DI").

**Escolhas do agente (Gabriel pode corrigir):** Marshall = **JCM800 2203** (o Plexi fica para depois); Fender = **Bassman 5F6-A** (um Deluxe sairia quase igual ao Twin, também AB763); slots **2 = Bassman, 3 = AC30, 4 = JCM800** (no lugar de UK Gold Clean, Cali-MK3 Clean e Power-Zone Dist; 5–9 seguem de fábrica + EQ/Polish); knobs do AC30: Gain = Volume do Top Boost, Presence = Cut invertido, Mid = contorno de médios (plano em 5); anti-aliasing = **ADAA de 1ª ordem**; falante **dentro do laço de realimentação**; fusível automático que volta ao amp de fábrica se o tempo por bloco passar do limite N vezes.

## O estudo de Gabriel x o que o repositório já sabe
Estudo: Google Doc "Arquitetura do CubeBaby Studio: Pipeline Offline 'IR Bakery' e Controle USB-MIDI" [RELATO]. Ele supõe firmware fechado; aqui já há firmware próprio.
| O estudo diz | O repositório sabe | Decisão |
|---|---|---|
| Formato do IR desconhecido; 1024 amostras | [VERIFICADO] bloco de 2056 B = flag + Distance + **512 float32** a 48 kHz; 1024 não cabe no núcleo 1 | IR de 512, sem "auto-probe" |
| Ouvir o IR na RAM com o "CMD 0x24" | **0x24 é proibido**; a RAM do IR se escreve por 0x22 em [0x768, 0xF6C) (não testado no pedal) | Descartado |
| A distorção é fechada; só sobra ganho baixo | O firmware próprio troca o amp inteiro | Melhorar a distorção no motor |
| Lista dos 9 amps e ganhos sugeridos | O pedal de Gabriel tem outra lista | Descartada |
| Bytes 13–15 reservados; RAM 0x80000000+; modo EDIT | Bytes 13–15 já usados; LIVE em 0x80CB74; o pedal não tem EDIT | Descartado |
| Medir os amps por varredura USB | O áudio do PC entra depois do amp; o `simulador.js` já roda os amps offline | Medir offline |
| Aliasing sem sobreamostragem; impedância do falante | O Twin leve roda a 48 kHz sem sobreamostragem; o motor não tinha falante | ADAA e falante no motor v2 |
| "IR Bakery" (fase mínima, janela, nível por RMS) | `processIr` do Studio corta em 512 antes dos filtros | Fica para depois (Studio) |

## Laboratório offline (`firmware-novo/dsp/amp/pc/lab.c` + `laboratorio.js`)
Roda **o mesmo C que vai ao pedal** (gcc do host; a RAM do pedal 0x800000–0x80FFFF é simulada no mesmo endereço porque `leve_frio.c` lê os knobs por endereço fixo). Motores: `leve` (Twin 1.0.1–1.0.5), `ref2x` (`motor.c`, 2x, referência) e `v2:<perfil>[,campo=valor...]` (troca campos do perfil pela linha de comando, para experimentar). Comandos: `alias` (fizz: rebatido / harmônicos, ponderado A, seno 0,3 em 1–10 kHz, Gain 5/8/10), `sat` (THD × nível), `eq` (−60 dBFS, cada knob em 0/5/10), `estab` (729 combinações de knobs 0/5/10 × seno de 0 dBFS e ruído; falha = não finito, >1 ou cauda > −80 dB), `laco` (laço do power linearizado), `precisao` (ADAA × long double), `regressao` (v2 com o perfil da 1.0.5 × leve), `tempo`, `render`, `espectro`. `node laboratorio.js [--audio]` grava `demos-audio/laboratorio/medicoes.json` (com os 9 amps de fábrica pelo `simulador.js`) e, com `--audio`, WAVs com a DI e o IR do slot 1 lido do backup de referência.

### Medições de partida (06/12) [VERIFICADO offline]
Fizz = rebatido/harmônicos (dB, ponderado A; mais negativo = melhor), seno 0,3, f0 = 1 / 2 / 3,5 / 5 / 7 / 10 kHz:
| Motor | Gain 5 | Gain 10 |
|---|---|---|
| leve (1.0.5) | −76 −77 −64 −54 −45 −32 | −63 −51 −35 −27 −22 −13 |
| ref2x | −76 −81 −81 −77 −74 −59 | −64 −68 −56 −48 −41 −32 |
| **Twin v2** | −76 −81 −79 −74 −68 −60 | −63 −67 −55 −48 −50 −35 |

Amps de fábrica (ganho 7; 1 / 3,5 / 7 kHz): amp0 −60/−33/−24, amp1 −57/−47/−30, amp2 −40/−24/−17, amp3 −37/−25/−17, amp4 −33/−24/−18, amp5 −28/−18/−17, amp6 −29/−23/−17, amp7 −32/−23/−16, amp8 −30/−23/−15: **os de fábrica são os mais ásperos** (trocar os slots 2–4 por perfis é ganho grande).

**Defeito achado na 1.0.1–1.0.5:** com **Bass 0 + Mid 10** o tone stack do leve oscila perto de 24 kHz (32 de 1.458 casos do `estab`, cauda até −38 dB). Causa: o polinômio de Yeh & Smith perde a 3ª ordem (a3 = 0 exatamente em l = 0, m = 1) e o polo rápido vai para z ≈ −1. Efeito audível pequeno (apito agudo só nessa combinação). **A 1.0.5 fica intacta**; o v2 corrige com piso do Bass dentro da conta (`ts_lmin = 0,005` ≈ knob 0,85 no taper log).

## Motor v2 (`dsp/amp/motor2.h`, `motor2_frio.c`, `perfis2.c`; cópia `motor2.js`)
Mesma divisão do leve: parte fria (iniciar + controle a cada 16 amostras) e parte quente (`m2_amostra`). Sem libm, sem alocação, **sem leitura de hardware** (quem chama põe os knobs). Cadeia: até **4 estágios de triodo** (o tone stack entra antes do estágio `ts_pos`; o Gain multiplica a entrada do estágio `gain_pos`) → EQ extra opcional no knob Mid → inversor de fase → Master → Cut opcional → power com realimentação, sag e Presence → **falante dentro do laço** → filtro de saída, nível e limite suave.
- **ADAA de 1ª ordem** (bits por estágio, inversor e power): a saída é a média exata da curva entre a entrada anterior e a atual. Triodo s(u) = u/(1+au) | u/(1−bu), antiderivada S(u) = (au − ln(1+au))/a². Mesmo sinal: com m = (u0+u1)/2, d = (u1−u0)/2, q = 1/(1+am), z = adq, w = z²: **média = q(m − z·d·q·φ(w))**, φ = (atanh z / z − 1)/w (polinômio de grau 3, erro 1,4e-5 só no termo corrigido); sem divisão por (u1−u0). Salto grande (w ≥ 1/4): diferença das antiderivadas. Sinais opostos: uma divisão só (inverso comum). Power v/√(1+v²): média exata = (x1+x0)/(r1+r0), r = √(1+x²) (mesmo custo do leve). Efeito colateral: meio sample de atraso e queda de agudos cos(πf/fs) por estágio; no Twin v2 os passa-baixas dos estágios saíram e a resposta fica a **0,12 dB do leve até 6,4 kHz** (−0,5 dB em 8 kHz).
- **Falante:** Z = Re + sLe + R_es/(1+Qms(s/ω+ω/s)) contra Zout do power, normalizado a 1 nos médios. Ressonância = pico exato 1 + K·bp(Q'), Q' = Qms/(1+κ), κ = R_es/(Re+Zout), K = Zout·R_es/(Re(Re+Zout+R_es)); indutância = prateleira 1 + (Zout/Re)·HP(f_le·(1+Zout/Re)). Parâmetros do perfil: `spk_fres`, `spk_qms`, `spk_res_re`, `spk_fle`, `spk_zout_re`.
- **Estabilidade do laço:** sem ADAA no power, o laço com o falante **oscila em 24 kHz já com Zout/Re = 2**; com ADAA (ganho zero em 24 kHz) fica estável até Zout/Re = 8. O leve da 1.0.5 tem pico de +13,5 dB em 24 kHz no laço (Presence 0); o ADAA o baixa para +3,2 dB em 13 kHz (sem falante). Com Zout alto e realimentação, `fb_lp` (passa-baixa na realimentação) segura o pico.
- **Outros:** `pres_tipo = M2_PRES_CUT` (Cut do AC30: passa-baixa antes do power, `cut_fc0`/`cut_fc10`), `eq_*` (pico RBJ no knob Mid), `fb_lp`.
- **Perfis:** `PERFIL2_TWIN_105` (= leve, só para a regressão) e `PERFIL2_TWIN` (Twin v2: ADAA em tudo, piso do Bass, sem LP nos estágios, falante [SUPOSIÇÃO até a Fase 3] 90 Hz, Qms 4, R_es/Re 6, f_le 1,5 kHz, Zout/Re 0,5 → +1,6 a +1,8 dB em 60–130 Hz).

### Resultados do Twin v2 (06/12) [VERIFICADO offline, `testes/teste-motor2.js`, 25 verificações OK]
- Regressão: v2 com o perfil da 1.0.5 = leve **bit a bit** (1.008.000 amostras com rampas de knob).
- Fizz em Gain 10, 2–10 kHz: **16 a 28 dB menor** que o leve; igual ao motor 2x (onde passa de −60 dB, não pior que 2x + 3 dB).
- Estável nos 1.458 casos (cauda −135 dB); laço estável com Presence 0/5/10.
- ADAA em float: erro ≤ 1,2e-6 da escala do sinal em 4 milhões de pares; `motor2.js` = C bit a bit (8 casos, inclusive Cut/EQ/`fb_lp`).
- **CPU [SUPOSIÇÃO]:** pelo `llvm-mca` (modelo Cortex-M4, clang 18 deste ambiente), o laço quente custa ~267 ciclos/amostra no leve e ~360 no Twin v2 (1,35×, mais ~10–15% de desvios do laço genérico); como a parte de controle é igual, estimativa de **~50% de CPU** no pedal (leve medido: 35%; meta ≤ 55%). Perfis com 3–4 estágios custam ~+60 ciclos por estágio com ADAA. Só o pedal dá o número real.
- **Código quente ~2,8 KB** (leve: 0,75 KB; sobram 448 B em 0x8359C0–0x836000): a Fase 4 precisa achar RAM executável ou encolher o código.

## Áudio DI (06/12)
`firmware-novo/dsp/amp/di/riff-limpo-take1.wav` e `riff-limpo-take2.wav` (48 kHz, 24 bits, mono, 13,08 s). Origem: `Clean_Guitar_Riff_320kbps.mp3` enviado por Gabriel (SHA256 `804385b7…`; na verdade **MP3 128 kbps, 44,1 kHz, estéreo**). Os dois canais são **duas gravações diferentes** (correlação −0,10; máx. 0,13 em qualquer atraso), por isso cada lado virou uma DI mono (take1 = L, take2 = R), e não a média. Seco (silêncios a −82 dB, sem reverb). Conversão por ffmpeg/soxr conferida por um 2º caminho (resampler swr): correlação 1,000000 e RMS igual ao original (−22,55 / −24,54 dB). Limite: MP3 corta agudos e mexe na fase; para medição fina, um WAV original seria melhor. Nível no laboratório: pico normalizado a 0,3 [SUPOSIÇÃO: o nível do conversor do pedal é desconhecido].

## Próximos passos (plano de 06/12)
1. **Fase 3:** valores de componentes de Bassman 5F6-A, AC30 Top Boost e JCM800 2203 de **duas fontes** (baixar esquema só com OK de Gabriel); tone stack Top Boost (`ts_topboost`, análise nodal); calibração de nível (Gain 5 = referência; RMS igual ao do Twin); **página A/B privada** (Twin 1.0.5 × Twin v2 × perfis, com a DI e o IR) para Gabriel aprovar de ouvido.
2. **Fase 4:** RAM/pilha/código: provar no decompilado quem lê/escreve o bloco do amp de fábrica (estado+0x10..0x62C, ~1,5 KB em 0x834670) para usá-lo como estado quando o slot tem perfil; pilha ≤ 256 B; reduzir o código quente.
3. **Fase 5:** `cubebaby_plus_106` (gancho com `perfil_por_amp[9]`, fusível, contadores), Studio (nomes, "Cut"), testes. Build ARM, pilha e `-Simulador` rodam no PC de Gabriel.
4. **Fase 6 (pedal, com OK):** depois da 1.0.5 gravada e ouvida: backup 2x → gravar 1.0.6 → ouvir slots 1–4 → contadores de CPU 2x.
5. **Depois:** "IR Bakery" no Studio (filtros antes do corte em 512, fase mínima, janela Tukey, nível por RMS, aviso de dupla contagem com IR capturado de amp valvulado), compensação com DI, perfil de alto ganho, Plexi.
