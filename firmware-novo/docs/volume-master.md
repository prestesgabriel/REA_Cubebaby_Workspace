# Volume Master global (`cubebaby_plus_103`, Etapa 5.2)

> Implementação offline concluída em 2026-12-04 (receita `firmware-novo/versoes/cubebaby_plus_103/`; código em `dsp/saida/master_103.c/.h`, desde a reorganização modular de 04/12). Soma o controle global de Volume Master (`0..127`) ao pacote `cubebaby_plus_102` (Twin Reverb no slot 1 + EQ de 4 bandas nos slots 2–9). **Build ARM 15.3.rel2, pilha (`24 B`) e `-Simulador` verificados em 05/12 (`30 OK`); pendente:** gravação/teste no pedal real com OK de Gabriel (via `cubebaby_plus_104`). Complementa `plano-firmware-novo.md`, `motor-amp.md` e `eq-4-bandas.md`.

## 1. Layout de RAM e invariantes (`master_103.h`) [VERIFICADO no código]
- Ambos os blocos residem na sobra de RAM comprovada `[0x80BC7C, 0x80C000)` (`900 B`), após o trampolim (`0x80BC80`), `cube-medidor` (`0x80BD00–0x80BE1F`) e `D_CONT` (`0x80BF00–0x80BF2F`), validados em compilação por `_Static_assert`:
  - **`M_CTRL` (`0x80BF40`, `16 B`, `master_ctrl_t`):** interface lida/escrita pelo Studio via SysEx mem 4 (endereços relativos a `ESTADO.base = 0x834660`).
    - `+0x00 u32 magic`: `0x4D563031` (`"MV01"`).
    - `+0x04 u8 valor`: ganho alvo `0..127` (padrão `127 = 1.0f`; escrita atômica de `1 B` em `0x80BF44`, deslocamento `0xFFFD78E4`).
    - `+0x05 u8 flags`, `+0x06 u8 pad[2]`: reservados (`0`).
    - `+0x08 u32 versao`: `0x00010003` (`1.0.3`, somente leitura pelo Studio).
    - `+0x0C u32 atual_q16`: ganho suavizado corrente em Q16 (`0..65536`).
  - **`M_DSP` (`0x80BF50`, `8 B`, `master_dsp_t`):** estado interno do núcleo 1 (`+0x00 u32 magic_dsp`, `+0x04 float g_cur`).
- O valor de `M_CTRL->valor` é mantido apenas na RAM (volta a `127` a cada boot) e multiplica o áudio depois dos efeitos; o knob físico de volume (`0x80CB04+5`) e o volume por preset seguem operando normalmente no firmware.

## 2. Gancho no nó `0x13` e boot seguro (`master_103.c`) [VERIFICADO no código]
- `projeto.json` mantém `"no17": "motor_no_17"` (`0x49A60`) com os mesmos fontes do `cubebaby_plus_102` (`sistema/base/gancho_102.c`, `dsp/amp/`; RAM `0x8358A8`, `1.880 B`, `"fpu": true`) e acrescenta **`"no13": "master_no_13"`**, trocando o literal `0x49A5C` (`CPU 0xC4995C`, original `0x00809E71`) por `master_no_13 | 1`.
- `master_no_13` executa no **núcleo 1** (laço dos efeitos, sem FreeRTOS, pilha total de `1 KB` com `312 B` base):
  1. Se `M_CTRL->magic != 0x4D563031`, inicializa `valor = 127`, `flags = 0`, `pad = {0, 0}`, `versao = 0x00010003` e `atual_q16 = 65536`, executa **`__asm volatile("dmb" ::: "memory")`** (`MASTER_DMB()`) e só depois grava `magic = 0x4D563031` (evita leitura parcial pelo Studio no boot).
  2. Faz leitura única de `M_CTRL->valor`, limita `raw > 127` em `127` (nunca amplifica) e calcula `alvo = (raw >= 127) ? 1.0f : ((float)raw * (1.0f / 127.0f))`.
  3. Inicializa `M_DSP` com `g_cur = alvo` na primeira passada e chama `NO13_ORIGINAL(a, buf, c, n)` (`0x00809E71`).

## 3. Processamento e rampa anti-clique [VERIFICADO no código]
- **Fora do modo normal (`MODO_NO != 2` em `0x834660`, afinador/bypass) ou `buf == 0` / `n == 0`:** não toca no buffer e sincroniza `g_cur = alvo` e `atual_q16`.
- **Bypass bit-exato (`g0 == 1.0f && alvo == 1.0f`):** apenas atualiza `atual_q16 = 65536` e retorna sem conversões Q31↔float.
- **Silêncio direto (`g0 == 0.0f && alvo == 0.0f`):** zera `v[0..n-1]` e grava `atual_q16 = 0`.
- **Rampa anti-clique (~20 ms a 48 kHz):** aproxima `g1 = g0 + 0.125f * (alvo - g0)` por bloco (snap para `alvo` se `|alvo - g1| < 1e-4f`) e interpola linearmente `dg = (g1 - g0) / n` amostra a amostra, escalando `(float)v[j] * 4.65661287e-10f * g`, saturando em `[-1.0f, 0.99999994f]` e convertendo para Q31 (`(s32)(y * 2147483648.0f)`).

## 4. Build e verificação offline (`construir.js` e `teste-cubebaby_plus_103.js`)
- **Gerar pacote:** `node firmware-novo/versoes/cubebaby_plus_103/construir.js [pasta_saida]` (padrão `firmware-novo/saidas/cubebaby_plus_103`), chamando `patch.js` sobre os setores `0x49000`, `0x50000` e `0x51000`.
- **Testes offline:**
  - `node firmware-novo/testes/teste-cubebaby_plus_103.js --so-dsp` — **[VERIFICADO em 04/12, 8 OK]:** escala float32 em Node puro, compilação host `gcc -DHOST_TEST -Wall -Wextra -Werror -Wdouble-promotion`, 12 checks unitários C (`boot RAM zerada`, degraus `127↔0` sem clique, clamp `250 → 1.0f`, `raw=64`, `MODO_NO != 2`, `buf=NULL`) e invariante da barreira `MASTER_DMB()`.
  - `node firmware-novo/testes/teste-cubebaby_plus_103.js` — **[VERIFICADO em 05/12, 30 OK]:** confere `.data/.bss/.rodata = 0`, `objdump` dos endereços, `-fstack-usage` (`master_no_13 = 24 B <= 64 B`; Twin e EQ4 `<= 256 B`) e ciclo completo `gravar-patch` + volta ao original no `-Simulador`.
