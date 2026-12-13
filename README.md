# REA Cube Baby Workspace

Repositório de trabalho do projeto de engenharia reversa e firmware novo do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
Contém o projeto inteiro: backups, dumps do pedal, firmwares e programas da fabricante (a decompilação fica no repositório `REA_Cubebaby_Original`). Visibilidade: decisão de Gabriel (`AGENTS.md`, regra 7).

Documentação: [AGENTS.md](AGENTS.md) (manual central para qualquer ferramenta de IA: regras, decisões, estado atual e índice), `docs/` dentro de cada área (`referencia/docs/`, `firmware-novo/docs/`, `studio/docs/`) e o registro datado das descobertas em [docs/FINDINGS.md](docs/FINDINGS.md). Versões antigas, com conclusões depois corrigidas: [docs/historico/](docs/historico/).
Cada afirmação é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação atual

Fica só no [AGENTS.md](AGENTS.md) (seções "Estado atual" e "Próximos passos"), para não existirem duas versões que divergem. O trabalho pendente organizado por dependência fica em [tarefas.md](tarefas.md). Especificação técnica do firmware 2.0 (pronto offline; no pedal ainda em diagnóstico de CPU): [Cube Baby Plus 2.0](firmware-novo/docs/cubebaby-plus-200.md).

## Cube Baby Studio

Editor do pedal no navegador, feito neste projeto. Ele se comunica com o Cube Baby pelo cabo USB (Web MIDI com SysEx, no Chrome ou Edge) e permite editar a cadeia livre dos 5 blocos (**AMP**, **IR CAB**, **MOD**, **DELAY**, **REVERB** em qualquer ordem) além da audição estéreo offline em 48 kHz (`simulador-v2.js`).
O visual segue o design de Gabriel; o protocolo foi lido no firmware e conferido no pedal, sem usar código de terceiros.

![Visão geral: cadeia livre de 5 blocos e painel do Amp (Gain, EQ 3 bandas, Master)](studio/imagens/studio-visao-geral.png)

**O que ele faz:**
- **Cube Baby Plus 2.0 (cadeia livre + estéreo/mono):** autodetectado ao conectar; reorganiza blocos (`◀`/`▶` ou arrastar) com divisão minimax entre os 2 núcleos (`N0`/`N1`) e alerta `#stereoWarn` antes de blocos mono; alterna **Estéreo / Mono** em Mod, Delay (Ping-Pong) e Reverb + chave global `Saída: Estéreo/Mono`.
- **Controles completos de timbre e efeitos:** Amp com **Gain**, **EQ 3 Bandas (±12 dB)** ou **Tone de fábrica (16 pos.)** e **Master**; 7 modulações (Flanger, Tremolo/Auto-Pan, Phaser, Auto-Wah, Filtro Varrido, Chorus, Dimension); 3 delays (Digital, Analog, Tape) em ms ou **BPM + Figura + Tap Tempo**; 5 reverbs (**Room, Hall, Plate, Spring, Cloud**) com Decay, Mix, Tone e Modulação.
- **Audição estéreo offline e banco JSON:** modal *Ouvir Estéreo…* (Web Audio 48 kHz com riff interno ou WAV) e exportar/importar banco `.json`.
- **Firmware do pedal e recuperação:** backup completo da flash (512 KB pelo modo C), gravação de patch do firmware novo e restauração de fábrica (toda gravação lê 2x antes, guarda cópia e relê 2x depois).

| Modulação | Delay |
|---|---|
| ![Painel de modulação: 7 tipos, Mono/Estéreo e forma do LFO](studio/imagens/studio-mod.png) | ![Painel do delay: Digital/Analog/Tape, Normal/Ping-Pong e Tap Tempo](studio/imagens/studio-delay.png) |
| **Reverb** | **IR Cab** |
| ![Painel do reverb: Room/Hall/Plate/Spring/Cloud, Decay, Mix, Tone e Modulação](studio/imagens/studio-reverb.png) | ![Painel do IR: importar WAV, Distance, cortes e volume](studio/imagens/studio-ir.png) |

Capturas do Studio 2.0 aberto sem pedal (10/12/2026); com o Plus 2.0 conectado, os medidores mostram o uso real dos 2 núcleos.

**Como abrir:** com o Node.js instalado, rode `node studio/servidor.js "referencia/fabrica/10. Firmwares 7.6.22 (A, B and C)/cubebaby_A_20220706.up"` e acesse http://localhost:8765/studio.html no Chrome (o servidor só atende este computador; o `.up` é usado pelos botões "de fábrica").

## Organização das pastas

Duas áreas (firmware novo e Studio), cada uma com `LEIA-ME.md` e `AGENTS.md` (regras da pasta), mais o que elas usam em comum:

```text
REA_Cubebaby_Workspace/
├── AGENTS.md                  manual central para qualquer IA (regras, decisões, plano, estado)
├── CLAUDE.md                  só importa o AGENTS.md (Claude Code)
├── README.md                  esta página
│
├── firmware-novo/             firmware Cube Baby Plus 2.0 (LEIA-ME.md tem o mapa)
│   ├── dsp/                   áudio, 1 pasta por bloco da cadeia
│   │   ├── comum/             matemática (biquad, seno, conversões)
│   │   ├── amp/  ir/          os 9 amps e o IR de fábrica, chamados na RAM
│   │   ├── modulacao/         7 modulações
│   │   ├── delay/  reverb/    3 delays e 5 reverbs (rodam da RAM desde 10/12)
│   │   └── saida/             volume, Master e Saída Mono
│   ├── sistema/base/          ganchos dos 2 núcleos, cadeia livre, presets 0x5F000, DAC estéreo, blobs da RAM
│   ├── versoes/               receitas de build (cubebaby_plus_200/, diag200-construir.js)
│   ├── saidas/                firmwares gerados (.up e setores)
│   ├── testes/                testes offline do firmware
│   ├── docs/                  especificação, plano e recuperação pelo modo C
│   └── patch.js               junta o código novo ao .up de fábrica, com travas
│
├── studio/                    Cube Baby Studio (editor no navegador)
│   ├── studio.html            Studio 2.0
│   ├── index.html             editor técnico (antigo)
│   ├── protocolo.js           SysEx do pedal, com travas de escrita
│   ├── servidor.js            ponte local para ler/gravar firmware
│   ├── simulador-v2.js        audição estéreo offline 48 kHz
│   ├── imagens/               capturas usadas neste README
│   └── testes/  docs/  antigos/
│
├── referencia/                cópia mínima, só leitura, do firmware original
│   ├── fabrica/               .up A/B/C da fabricante
│   ├── docs/                  8 documentos de estado (memória, USB/SysEx, DSP, CPU, Bluetooth...)
│   ├── dsp/  sistema/         referência dos amps e lista de funções
│   └── gravacao-teste/        binários usados pelos testes
│
├── docs/                      FINDINGS.md, descobertas/ (registro datado) e historico/
├── ferramentas/               scripts do pedal (cube-*.ps1), caminhos.js e testes/
├── backup/                    dumps e leituras do pedal: SÓ LEITURA
└── .githooks/  .claude/       checagem dos .md no commit e configuração do Claude Code
```

A decompilação e a reescrita do firmware de fábrica moram no repositório público `REA_Cubebaby_Original`; este não depende dele (como consultar: `AGENTS.md`, seção "Consultar o Original").

## Trabalho online (Codespaces, outras ferramentas e LLMs)

- Sem o pedal ligado: só análise, código e documentação.
- Ler ou gravar no pedal só no PC de Gabriel (pessoalmente, pelo Claude Code com Remote Control ou por túnel do VS Code), pelas ferramentas com trava e com o OK dele na hora.
- Antes de continuar no PC, `git pull` para trazer o que foi feito online.

## Aviso

Ferramentas que escrevem no pedal podem inutilizá-lo. Leia as regras de segurança no AGENTS.md antes de usar.
