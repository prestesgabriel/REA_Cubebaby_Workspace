# Firmware novo

Onde se cria o firmware modificado (fase 7). Regras de gravação e estado atual: `AGENTS.md` na raiz. Nada daqui vai ao pedal sem o OK de Gabriel na hora.

## Arquitetura (por setor do pedal, 04/12/2026)

O código de produção fica separado por **setor do pedal**. As **versões** só montam peças de `dsp/` e `sistema/`.

```
firmware-novo/
  patch.js       monta o .up a partir do .up A (compilador ARM 15.3.rel2, ver ferramentas/externas.js)
  dsp/           tudo que processa áudio, 1 pasta por bloco da cadeia
    amp/         amp (nó 0x17, núcleo 0)
    saida/       estágio final (nó 0x13, núcleo 1): volume master
  sistema/       o que controla o pedal fora do DSP
    base/        ganchos nos nós do firmware original
  versoes/       receitas: cubebaby_plus_101/ a cubebaby_plus_105/ + quente-bin.js (auxiliar comum)
  prototipos/    histórico e regressão (nada de produção usa)
  saidas/        versões prontas lidas pelo Studio (cubebaby_plus_101, cubebaby_plus_102, ...)
  testes/        testes automatizados (patch.js, restauração, motor, versões, arquitetura)
  docs/          estado atual e planos
```

### `dsp/amp/`
- **Motor de referência:** `motor.c/.h` e a cópia em JS `motor.js`, mais o perfil `perfil_twin.c`. O filtro `meiabanda.h` é gerado por `gerar-meiabanda.js`.
- **Medição em PC:** `pc/` (`teste_motor.c`, `medir.c`). Para gerar as amostras e a página de áudio de `demos-audio/`: `gerar-medicoes.js` e `gerar-pagina.js`.
- **Núcleo leve, usado em produção:**
  - `leve.h` e `leve_frio.c`: parte fria, roda na flash.
  - `frio_101.c`: `leve_frio.c` com `TWIN_101`.
  - `quente_101.c`: parte quente, copiada para a RAM `0x8359C0`.
  - `cubebaby_plus_101.h`: contrato de RAM entre o gancho e a parte quente (estado `0x8358A8`, marca, `D_CONT`).
- **EQ de 4 bandas (slots 2–9):** `eq4_102.c` e `cubebaby_plus_102.h`, que é o estado em união com o Twin; `eq4_104.c` (+ Master) e `eq4_105.c` (+ Polish), com os `cubebaby_plus_10N.h` correspondentes.
- **Motor v2 (06/12, ainda fora das versões):** `motor2.h` (parte quente), `motor2_frio.c`, `perfis2.c` e a cópia em JS `motor2.js`: ADAA e falante; perfis novos (`docs/perfis-de-amp.md`).
- **Laboratório de timbre:** `pc/lab.c` (compila o C do pedal no host) e `laboratorio.js` → `demos-audio/laboratorio/`; DIs de guitarra em `di/`.

### `dsp/saida/`
- `master_103.c/.h`: Volume Master (`MV01` em `0x80BF40`). Fica aqui porque o nó `0x13` roda a cadeia inteira de efeitos (mod → delay → reverb → IR → volume) e o master multiplica a saída depois dela.

### `sistema/base/`
- `gancho_101.c`, `gancho_102.c`, `gancho_104.c` e `gancho_105.c`: `motor_no_17` no nó `0x17`. Copiam a parte quente para a RAM e escolhem entre Twin, EQ4 e o nó original.

### `versoes/<v>/`: só a receita
- Cada versão tem:
  - `projeto.json`, com fontes de `dsp/` e `sistema/` e `"incluir": ["."]`;
  - `construir.js`;
  - os artefatos de build: `quente_bin.h`, gerado por `quente-bin.js` a partir de `dsp/amp/quente_101.c`, e `obj/`.
- **Regras** (conferidas por `testes/teste-arquitetura.js`):
  - nenhuma versão tem `.c`;
  - nenhuma versão puxa arquivo de outra versão ou de `prototipos/`;
  - nada de `dsp/` ou `sistema/` inclui `prototipos/` ou `versoes/`.
- **Dependências**, só neste sentido: `versoes → sistema → dsp`.

### Próximos blocos (pastas criadas quando o primeiro arquivo chegar)
- **`dsp/`:**
  - `modulacao/`: chorus, phaser, tremolo, vibrato e Dimension;
  - `delay/`;
  - `reverb/`: plate;
  - `ir/`: gabinete e IR.
- **`sistema/`:**
  - `controles/`: knobs, footswitches, tap tempo e LEDs;
  - `presets/`: bytes 13–15, persistência;
  - `comunicacao/`: SysEx extra, Bluetooth/SPP.
- **Para cada pasta nova:**
  - acrescentar a constante em `ferramentas/caminhos.js` e a pasta na lista de `teste-arquitetura.js`;
  - citar os `.c` só pelo `projeto.json` da versão.

## Gravação

A gravação no pedal é feita por `ferramentas/cube-rom.ps1` (modo C), chamado pelo Studio (`studio/servidor.js`).
