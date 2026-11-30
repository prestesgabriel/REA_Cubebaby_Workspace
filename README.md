# REA Cube Baby Firmware (privado)

Engenharia reversa do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
Documentação: [CLAUDE.md](CLAUDE.md) (índice, regras e estado atual) e [docs/referencia/](docs/referencia/) (detalhes técnicos por assunto); registro datado das descobertas em [docs/FINDINGS.md](docs/FINDINGS.md). Versões antigas, com conclusões depois corrigidas: [docs/historico/](docs/historico/).
Cada afirmação lá é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação em 2026-11-29

| Frente | Situação |
|---|---|
| Mapa de memória, dumps e decompilação | Feitos (2819 funções, 34 nomeadas) |
| Cadeia de áudio, formato dos 9 amps e carga de CPU | Feitos |
| Cube Baby Studio (editor web) | Presets e edição no LIVE validados no pedal. Painel "Firmware do pedal": backup completo validado no pedal; gravar patch, voltar e restaurar de fábrica testados no pedal simulado |
| Recuperação pelo modo C (ROM) | Leitura da flash inteira, 1 setor de dados e 1 setor de código (0x50000) regravados e conferidos; o pedal liga normal depois |
| Regravação completa do firmware de fábrica | Ferramenta pronta e testada no pedal simulado (inclusive corte de energia); não feita no pedal real (decisão: sem ensaio) |
| Firmware novo | Infraestrutura pronta: compilador ARM, `patch.js`, gravação pelo Studio, 12 suítes de testes automatizados (`node ferramentas/testes/rodar-todos.js`). Primeiro patch ainda não gravado |

## Cube Baby Studio

Editor do pedal no navegador, feito neste projeto. Ele se comunica com o Cube Baby pelo cabo USB (Web MIDI com SysEx, no Chrome ou Edge) e mostra a cadeia completa: **amp → modulação → delay → reverb → IR**.
O visual segue o design de Gabriel; o protocolo foi lido no firmware e conferido no pedal, sem usar código de terceiros.

![Visão geral: cadeia de efeitos e painel do amp](docs/imagens/studio-visao-geral.png)

**O que ele faz:**
- **PRESET e LIVE:** no modo PRESET o Studio só mostra o preset tocando no pedal (A, B ou C) e acompanha os footswitches. No LIVE, cada knob muda o som na hora, só na memória (RAM). Nada vai para a flash sem clicar em salvar.
- **Salvar no preset:** grava o som atual em A, B ou C, com uma frase de confirmação digitada; depois relê o pedal duas vezes e confere.
- **Amp (por TYPE):** grupos GAIN (Gain e Range), EQ (Bass, Tone e Presence) e VOLUME (Volume, Mix e Comp). Botão "Salvar amp" para gravar o modelo na flash.
- **Curva de distorção e ganho por posição do knob:** troca a curva do amp (Suave, Média, Dura, Cúbica ou mistura com a de fábrica) e ajusta, posição por posição, quanto o knob Gain empurra a distorção.
- **Ajuste fino de modulação, delay e reverb:** controles internos que o pedal não mostra (ex.: Decay, Damping e Tone do reverb). São temporários, só na RAM.
- **IR:** importa WAV, corta graves e agudos (Low Cut, High Cut), ajusta Distance e volume, mostra a forma e a resposta em frequência, e grava o slot com "Salvar IR".
- **Segurança:** toda gravação lê o setor duas vezes antes, baixa uma cópia, grava e relê duas vezes; há botão para voltar ao de fábrica.

![Curva de distorção (tracejado = fábrica, laranja = nova) e ganho por posição do knob Gain](docs/imagens/studio-amp-curva-ganho.png)

![Painel do reverb com o ajuste fino](docs/imagens/studio-reverb.png)

![Painel do IR: importar WAV, cortes, Distance, forma e resposta em frequência](docs/imagens/studio-ir.png)

As fotos foram tiradas **sem o pedal conectado** (o Studio mostra os presets de fábrica; por isso o ajuste fino aparece como "Conecte o pedal").

**Testado no pedal real:** leitura de tudo, ajuste ao vivo, edição no LIVE, salvar presets, gravação de setor de amp (ciclo −12 dB e volta), knobs do amp ao vivo e ajuste fino do reverb (ouvido por Gabriel).
**Ainda não testado no pedal real:** botões "Salvar amp" e "Salvar IR", curva e ganho por posição, painel do IR e ajuste fino de modulação e delay.

**Como abrir:** com o Node.js instalado, rode `node ferramentas/editor/servidor.js` e acesse http://localhost:8765/studio.html no Chrome (o servidor só atende este computador). Para os botões "de fábrica", passe o caminho do `.up` original como primeiro argumento (`node ferramentas/editor/servidor.js <caminho do .up>`); o `.up` não está neste repositório.

## O que há aqui

- `ferramentas/editor/`: Studio (`studio.html`), editor técnico (`index.html`), protocolo e testes offline.
- `ferramentas/cube-*.ps1`: leitura, backup e gravação por SysEx; `cube-rom.ps1` fala com o modo de gravação da ROM.
- `ferramentas/UpTool.java`: extrai e insere setores de amp/IR no `.up`.
- `ferramentas/analise/`: scripts de análise (Java/Ghidra).

## O que NÃO está aqui

Firmware `.up`, dumps da flash, ROM e RAM, backups, binários da fabricante e saídas de decompilação ou desmontagem.
Eles ficam só no PC. Scripts e testes que dependem deles não rodam apenas com este repositório.

## Aviso

Ferramentas que escrevem no pedal podem inutilizá-lo. Leia as regras de segurança no CLAUDE.md antes de usar.
