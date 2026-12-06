# Implementação offline: EQ de 4 bandas nos slots 2–9 (`cubebaby_plus_102`, Etapa 5.1)

> Análise, implementação e testes offline concluídos em 2026-12-02 (receita `firmware-novo/versoes/cubebaby_plus_102/`, código em `dsp/amp/eq4_102.c` e `sistema/base/gancho_102.c` → `saidas/cubebaby_plus_102/firmware.up`, SHA256 `B9068429…`; `saidas/cubebaby_plus_101/` intacto). Nada enviado ao pedal. Complementa `plano-firmware-novo.md` e `motor-amp.md`.

## 1. Como o Tone de fábrica funciona nos amps 2–9 [VERIFICADO]
- `amp_processar` (`0x8328F0`, decompilado v6 linhas 81132–81133) aplica 2 biquads de decimação (`+0x5E8`) na taxa base de 48 kHz e logo depois chama `biquad_cascata_7floats(0x8173C8, DAT_00832b70, 2)`.
- `preset_aplicar_no_dsp` (`0x831E9C`, linhas 80504–80534) só sobrescreve `0x8173C8` (56 B = 14 floats: `[b0, b1, b2, a1, a2, 0, 0] × 2`, copiados de `0xC488C0 + (15 − tone) × 0x38`) quando `preset[2]` (`tone`) muda.

## 2. Estratégia de gancho (sem tocar em RAM2)
Reaproveita o gancho `motor_no_17` em `0x49A60` (`patch.js` já permite `0x49000` + `0x50000–0x5FFFF`):
- **`APLICADO[0] == 0` (slot 1):** segue para o motor **Twin Reverb** (`cubebaby_plus_101`).
- **`APLICADO[0]` em `1..8` (slots 2–9) com `MODO_NO == 2` e `APLICADO[12] != 0`:**
  - **`bit 23 == 0` nos bytes `13..15`:** chama direto `NO_ORIGINAL(a, buf, c, n)` (0 sobrecarga, 100% Tone de fábrica).
  - **`bit 23 == 1`:**
    1. Se `*(u32 *)0x8173C8 != 0x3F800000` ou `*(u32 *)0x8173E4 != 0x3F800000` (`1,0f`), grava identidade `[1, 0, 0, 0, 0, 0, 0] × 2` em `0x8173C8` (anula o Tone de fábrica mesmo se o knob físico `Tone` tiver disparado `preset_aplicar_no_dsp`).
    2. Chama `NO_ORIGINAL(a, buf, c, n)` (mantém pré-ganho, filtros, curva, clipper, mix e volume do amp original).
    3. Aplica a cascata de **4 biquads RBJ a 48 kHz** no buffer `buf` (`Q31 → float → 4 biquads → clamp [-1, 0,99999994] → Q31`).

## 3. Codificação compartilhada (`bytes 13–15` + `byte 2`)
- **Bytes `13–15` (24 bits LE, igual ao Twin):**
  - bits `0..3`: **Bass** (`0..14`, `7 = 0,0 dB`, passo `12/7 ≈ 1,71 dB`, faixa `−12..+12 dB`; valor `15` clampado em `14`).
  - bits `4..7`: **Middle** (`0..14`, `7 = 0,0 dB`).
  - bits `8..11`: **Treble** (`0..14`, `7 = 0,0 dB`).
  - bits `12..15`: **Presence** (`0..14`, `7 = 0,0 dB`).
  - bits `16..19`: `0` (reservado no `1.0.2`; no `1.0.4` guardam o Master por preset, ver §6).
  - bits `20..22`: banda controlada pelo knob físico `Tone` (`0 = Bass`, `1 = Middle`, `2 = Treble`, `3 = Presence`; `> 3` cai em `2`).
  - bit `23`: `1` = EQ de 4 bandas ativo.
- **Gain e Tone nos slots 2–9:** diferente do slot 1, o Gain nos amps de fábrica usa apenas `byte 1` (`0..7`), então **`byte 2` (`0..15`) permanece exclusivo para o knob `Tone`**, sem colisão ao salvar via footswitch ou Studio. No `LIVE`, vale a mesma regra do `cubebaby_plus_101`: `KNOB_CRU[2] >> 3 == LIVE[2]` usa o knob físico em 7 bits (`(cru/127 − 0,5) × 24 dB`), senão obedece aos nibbles configurados pelo Studio.

## 4. Filtro RBJ (48 kHz, sem `libm`) e métricas offline
| Banda | Tipo RBJ | Frequência | Parâmetro | Faixa |
|---|---|---|---|---|
| Bass | Low Shelf | `120 Hz` | `S = 1,0` (`Q = 0,7071`) | `±12 dB` |
| Middle | Peaking | `750 Hz` | `Q = 0,9` | `±12 dB` |
| Treble | Peaking | `2200 Hz` | `Q = 0,8` | `±12 dB` |
| Presence | High Shelf | `4500 Hz` | `S = 1,0` (`Q = 0,7071`) | `±12 dB` |

- Como `fc`, `fs` e `Q` são constantes, `cos(w0)`, `sin(w0)` e `alpha` são calculados em **tempo de compilação**; em execução, só `A = mt_db(dB * 0.5f)` e `sqrt(A) = mt_db(dB * 0.25f)` variam quando o ganho suavizado muda (`suav = 0,875` por bloco de `2,67 ms`, recomputando apenas se `|ΔdB| > 1e-4`).
- **Implementado e validado offline (`02/12`, `testes/teste-cubebaby_plus_102.js`, `todos OK`):**
  - Estabilidade: **0 polos instáveis** nos 60 ajustes `float32` (`0..14 × 4` bandas); monotonia estrita `0..14`; erro em neutro (`7`) = `0,00e+0 dB`.
  - Patch `cubebaby_plus_102`: **`7.124 B`** na flash `0xC50000` (`.data = 0`, `.bss = 0`; cabe nos 3 setores `0x49000, 0x50000, 0x51000`); parte quente em RAM `1.152 B` (`0x8359C0`, idêntica ao `1.0.1` com marca `T102`).
  - Pilha estática (`-fstack-usage`): pior caso Twin = **`256 B`**; caminho EQ4 (`motor_no_17 → eq4_no_17 → eq4_executar → rbj_coef → mt_exp2`) = **`184 B`** (ambos `<= 256 B`).
  - RAM: **`196 B`** (`eq4_t` + `amp_ant`), compartilhando a união com `leve_t` (`260 B`) em `0x8358A8` (`0 B` extras). Simulador `gravar-patch` + restauração nos 3 setores: OK.

## 5. Studio (implementado offline em `02/12`)
- `protocolo.js` (`EQ4_BANDAS`, `encodeEq4Bytes`, `decodeEq4Bytes`, `eq4NibbleToDb`) + `studio.html` (`controlesEq4` compartilhando `editarExtraAmp` com `painelTwin`): em `TYPE 2..9`, troca `Tone` por **Bass, Middle, Treble, Presence** (`−12..+12 dB`) + seletor `Knob Tone no pedal` (`0..3`), mantendo `Range/Mix/Comp/Curva`; grava `bytes 13..15` via `liveExtraWriteRequest` e nos `16 B` do preset. Próximo: medir CPU e ouvir no pedal com OK de Gabriel.

## 6. Controles de amp comuns a todos os slots (`cubebaby_plus_104`, 05/12) [VERIFICADO offline]
- **Decisão de Gabriel (05/12):** Gain, Bass, Mid, Treble, Presence e Master são controles da categoria "amplificadores" e valem para todos os slots, Twin incluído; o que é só do Twin é o algoritmo de timbre (motor). Rota leve nos amps de fábrica: mantêm o som original e ganham os controles pelo EQ de 4 bandas e pelo Master; perfis próprios por amp ficam para depois. Código em `dsp/amp/eq4_104.c`, `cubebaby_plus_104.h` e `sistema/base/gancho_104.c` (receita `versoes/cubebaby_plus_104/`); `cubebaby_plus_102` e `cubebaby_plus_103` não mudaram.
- **Formato único dos bytes 13–15 (igual ao do Twin):** bits `0..19` = Bass, Mid, Treble, Presence, Master (5 nibbles `0..15`, escala `0..10` = nibble × 10/15, `5` = centro), bits `20..22` = banda do knob Tone (`0..4` = Bass, Mid, Treble, Presence, Master), bit `23` = ativo. O Twin lê no motor; os slots 2–9 leem em `ctl_eq_db()` (EQ `±12 dB`) e `ctl_master_db()` (Master `±16 dB`, como no Twin). Trocar de amp (pelo Studio ou pelo botão do pedal) mantém o ajuste. **O formato antigo do EQ4 do `1.0.2/1.0.3` (`0..14`, `7 = 0 dB`, §3) deixou de valer no Studio:** usar o `1.0.4` (os dois antigos nunca foram gravados no pedal).
- **DSP:** Master depois do EQ, com rampa linear por bloco e suavização `0,875`; joelho suave acima de `0,9` no lugar do corte seco. Estado `eq4m_t` (`204 B`) na mesma união de `0x8358A8` (cabe antes do código quente).
- **Limites:** Presence segue shelf de 4,5 kHz (a realimentação do power amp exige perfil completo). O Gain dos amps de fábrica segue de `0..7` (`byte 1`). O Volume Master global (`cubebaby_plus_103`, `0x80BF40`) continua separado e multiplica depois de tudo.
- **Build ARM e `-Simulador` verificados (05/12, `27 OK`):** `7.844 B <= 8.192 B` (`SHA256 5F186955B53DC113…`), pilha estática `Twin = 256 B` e `EQ4 + Master = 200 B <= 256 B`, ciclo completo no `-Simulador` OK (`teste-cubebaby_plus_104.js` + `teste-eq4-master.js`). **Pendente:** gravar e ouvir no pedal real com OK de Gabriel.

## 7. Polish dos slots 2–9 (`cubebaby_plus_105`, 06/12) [VERIFICADO offline]
- **Objetivo:** manter `cubebaby_plus_104` intacto para comparação A/B e adicionar nos slots 2–9 (`dsp/amp/eq4_105.c`, `cubebaby_plus_105.h`, `sistema/base/gancho_105.c`, receita `versoes/cubebaby_plus_105/`): (1) **HPF pré-amp** 1ª ordem a 48 kHz antes de `NO_ORIGINAL` (`50 Hz` nos Clean `1,2,4,5,8`; `85 Hz` nos Crunch/Dist `3,6,7`); (2) **LPF anti-fizz** Butterworth 2ª ordem pós-EQ4 (`9,0 kHz` Clean / `6,8 kHz` Crunch/Dist); (3) **joelho de saída assimétrico** (`±0,65` linear, teto `+0,95 / -0,92`); (4) **nivelamento RMS** (`NIVEL_SLOT[8]` alinhado ao slot 1 via `simulador.js`).
- **Build ARM e `-Simulador` verificados (06/12, `29 OK`):** `8.296 B <= 12.288 B` (`0x49000, 0x50000–0x52000`, `SHA256 C347C38CE3BA9280…`), pilha estática `Twin = 256 B`, `EQ5 + Polish = 208 B <= 256 B`, `master_no_13 = 24 B <= 64 B`, ciclo completo `gravar-patch` + volta nos 4 setores no `-Simulador` (`teste-cubebaby_plus_105.js`). **Pendente:** gravar e ouvir no pedal real com OK de Gabriel.
