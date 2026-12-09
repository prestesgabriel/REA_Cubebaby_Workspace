# REA Cube Baby Workspace

Repositório de trabalho do projeto de engenharia reversa e firmware novo do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
Contém o projeto inteiro: backups, dumps do pedal, firmwares e programas da fabricante (a decompilação fica no repositório `REA_Cubebaby_Original`). Visibilidade: decisão de Gabriel (`AGENTS.md`, regra 7).

Documentação: [AGENTS.md](AGENTS.md) (manual central para qualquer ferramenta de IA: regras, decisões, estado atual e índice), `docs/` dentro de cada área (`referencia/docs/`, `firmware-novo/docs/`, `studio/docs/`) e o registro datado das descobertas em [docs/FINDINGS.md](docs/FINDINGS.md). Versões antigas, com conclusões depois corrigidas: [docs/historico/](docs/historico/).
Cada afirmação é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação atual

Fica só no [AGENTS.md](AGENTS.md) (tabela "PLANO ATUAL" e seção "PRÓXIMOS PASSOS"), para não existirem duas versões que divergem. Especificação técnica do firmware 2.0 (pronto offline; no pedal ainda em diagnóstico de CPU): [Cube Baby Plus 2.0](firmware-novo/docs/cubebaby-plus-200.md).

## Cube Baby Studio

Editor do pedal no navegador, feito neste projeto. Ele se comunica com o Cube Baby pelo cabo USB (Web MIDI com SysEx, no Chrome ou Edge) e permite editar a cadeia livre dos 5 blocos (**AMP**, **IR CAB**, **MOD**, **DELAY**, **REVERB** em qualquer ordem) além da audição estéreo offline em 48 kHz (`simulador-v2.js`).
O visual segue o design de Gabriel; o protocolo foi lido no firmware e conferido no pedal, sem usar código de terceiros.

![Visão geral: cadeia de efeitos e painel do amp](studio/imagens/studio-visao-geral.png)

**O que ele faz:**
- **Cube Baby Plus 2.0 (cadeia livre + estéreo/mono):** autodetectado ao conectar; reorganiza blocos (`◀`/`▶` ou arrastar) com divisão minimax entre os 2 núcleos (`N0`/`N1`) e alerta `#stereoWarn` antes de blocos mono; alterna **Estéreo / Mono** em Mod, Delay (Ping-Pong) e Reverb + chave global `Saída: Estéreo/Mono`.
- **Controles completos de timbre e efeitos:** Amp com **Gain**, **EQ 3 Bandas (±12 dB)** ou **Tone de fábrica (16 pos.)** e **Master**; 7 modulações (Flanger, Tremolo/Auto-Pan, Phaser, Auto-Wah, Filtro Varrido, Chorus, Dimension); 3 delays (Digital, Analog, Tape) em ms ou **BPM + Figura + Tap Tempo**; 5 reverbs (**Room, Hall, Plate, Spring, Cloud**) com Decay, Mix, Tone e Modulação.
- **Audição estéreo offline e banco JSON:** modal *Ouvir Estéreo…* (Web Audio 48 kHz com riff interno ou WAV) e exportar/importar banco `.json`.
- **Firmware do pedal e recuperação:** backup completo da flash (512 KB pelo modo C), gravação de patch do firmware novo e restauração de fábrica (toda gravação lê 2x antes, guarda cópia e relê 2x depois).

![Curva de distorção (tracejado = fábrica, laranja = nova)](studio/imagens/studio-amp-curva-ganho.png)

![Painel do reverb com o ajuste fino](studio/imagens/studio-reverb.png)

![Painel do IR: importar WAV, cortes, Distance, forma e resposta em frequência](studio/imagens/studio-ir.png)

**Como abrir:** com o Node.js instalado, rode `node studio/servidor.js "referencia/fabrica/10. Firmwares 7.6.22 (A, B and C)/cubebaby_A_20220706.up"` e acesse http://localhost:8765/studio.html no Chrome (o servidor só atende este computador; o `.up` é usado pelos botões "de fábrica").

## O que há aqui

Duas áreas, cada uma com um `LEIA-ME.md`, e o que elas usam em comum na raiz:

- `referencia/`: cópia mínima e só leitura do que vem do firmware original (`.up` A/B/C da fabricante, referência Java do simulador, analisador de pilha e os documentos de estado). **O estudo do firmware original (decompilação e reescrita) mora no repositório público `REA_Cubebaby_Original`**; este repositório é independente dele (como consultar: `AGENTS.md`, seção "Consultar o Original").
- `firmware-novo/`: `patch.js`, `dsp/` (1 pasta por bloco: `comum/`, `amp/`, `ir/`, `modulacao/`, `delay/`, `reverb/`, `saida/`), `sistema/` (`base/`: ganchos, saída estéreo, cadeia minimax e log flash `0x5F000`), `versoes/cubebaby_plus_200/`, `saidas/cubebaby_plus_200/` e `testes/`. Mapa em [firmware-novo/LEIA-ME.md](firmware-novo/LEIA-ME.md).
- `studio/`: Studio (`studio.html`), editor técnico (`index.html`), ponte `servidor.js`, protocolo (`protocolo.js`), simuladores (`simulador.js` e `simulador-v2.js`) e testes offline; versões antigas em `antigos/`.
- Comum: `AGENTS.md` (manual central para todas as ferramentas de IA), `CLAUDE.md` (só importa o `AGENTS.md`), um `AGENTS.md` por pasta, `.githooks/` (pre-commit com `checar-docs.js`), `.claude/`, `docs/` (`FINDINGS.md`, `docs/descobertas/`, `docs/historico/`), `ferramentas/` (`cube-*.ps1`, `caminhos.js`, `externas.js`, `testes/`) e `backup/` (**só leitura**).

## Trabalho online (Codespaces, outras ferramentas e LLMs)

- Sem o pedal ligado: só análise, código e documentação.
- Ler ou gravar no pedal só no PC de Gabriel (pessoalmente, pelo Claude Code com Remote Control ou por túnel do VS Code), pelas ferramentas com trava e com o OK dele na hora.
- Antes de continuar no PC, `git pull` para trazer o que foi feito online.

## Aviso

Ferramentas que escrevem no pedal podem inutilizá-lo. Leia as regras de segurança no AGENTS.md antes de usar.
