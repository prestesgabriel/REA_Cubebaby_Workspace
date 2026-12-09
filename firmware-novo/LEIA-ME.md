# Firmware novo

Onde se constrói o **Cube Baby Plus 2.0** (`cubebaby_plus_200`, fase 7). Regras de gravação e estado atual: `AGENTS.md` na raiz. Nada vai ao pedal sem OK explícito de Gabriel na hora.

## Arquitetura atual (07/12/2026 — base 100% DSP original)

O código fica separado por setor de áudio (`dsp/`) e controle (`sistema/`). A geração **2.0** (`versoes/cubebaby_plus_200/`) substituiu a linhagem experimental `101..105` e `prototipos/`.

```
firmware-novo/
  patch.js       monta o .up a partir do .up A (ARM GCC + linker base 0xC50000)
  dsp/           blocos de áudio baseados 100% nos algoritmos originais
    comum/       math_cb2.{h,c} e filtros RBJ em float32 (sem libm/double)
    amp/         amp_orig.{h,c}: 9 amps originais, Gain, EQ3 / Tone fábrica, Master
    ir/          ir_orig.{h,c}: convolução 512 taps mono
    modulacao/   mod_orig.{h,c}: 7 tipos (Flanger, Tremolo/Pan, Phaser, Auto-Wah, Sweep, Chorus, Dimension)
    delay/       delay_orig.{h,c}: Digital, Analog, Tape (Mono / Ping-Pong, ms ou BPM)
    reverb/      reverb_orig.{h,c}: Room, Hall, Plate, Spring, Cloud + modulação na cauda
    saida/       saida_cb2.{h,c}: volume do preset e ganho MV01 sem clique
  sistema/base/  cb2_proto.h, cadeia.{h,c} (minimax N0/N1), presets_ext.{h,c} (0x5F000),
                 ram_trampoline.c (0x80BC80), saida_estereo.{h,c} (DAC 0x46480), ganchos_200.c,
                 ram_xip_lock.c (mutex XIP 0x80BF50) e diag_200.h (diagnóstico de CPU, desligado na produção)
  versoes/       cubebaby_plus_200/ (projeto.json, construir.js, ram_trampoline_bin.h gerado)
                 e diag200-construir.js (diag200_fusivel / --espera = diag200_espera)
  saidas/        cubebaby_plus_200/ e diag200_fusivel/ (firmware.up, 7 setores .bin, gravacao/ e relatorio.txt)
  legado/        linhagem 101..105 encerrada em 07/12 (só registro; ver legado/LEIA-ME.md)
  testes/        teste-arquitetura.js, teste-patch.js, teste-gravar-patch.js,
                 teste-restaurar.js e teste-cubebaby_plus_200.js
  docs/          cubebaby-plus-200.md, plano-firmware-novo.md, recuperacao-modo-c.md
```

### Regras de dependência (`testes/teste-arquitetura.js`)
- `versoes/<v>/` não contém arquivos `.c`; aponta apenas para fontes em `dsp/` e `sistema/` via `projeto.json`.
- O único cabeçalho gerado permitido em `versoes/<v>/` é `ram_trampoline_bin.h`.
- Nenhum arquivo de `dsp/` ou `sistema/` inclui algo de `versoes/` por caminho direto (apenas `-I versoes/<v>`).
- Sentido único de dependência: `versoes → sistema → dsp`.

## Compilação e gravação

- **Gerar pacote:** `node firmware-novo/versoes/cubebaby_plus_200/construir.js`
- **Validar offline:** `node firmware-novo/testes/teste-cubebaby_plus_200.js`
- **Gravar no pedal:** via `ferramentas/cube-rom.ps1` (modo C), acionado pelo painel "Firmware do pedal" do Cube Baby Studio (`studio/servidor.js`).
