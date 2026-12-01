# REA Cube Baby Workspace (privado)

Repositório de trabalho do projeto de engenharia reversa e firmware novo do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
**Repositório privado, com o projeto inteiro:** backups, dumps do pedal, firmwares e programas da fabricante e decompilados. **Nunca torná-lo público.** O firmware novo, quando for publicado, irá num repositório separado e limpo.

Documentação: [CLAUDE.md](CLAUDE.md) (regras, decisões, estado atual e índice) e [docs/referencia/](docs/referencia/) (detalhes técnicos por assunto); registro datado das descobertas em [docs/FINDINGS.md](docs/FINDINGS.md). Versões antigas, com conclusões depois corrigidas: [docs/historico/](docs/historico/).
Cada afirmação é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação em 2026-12-01

| Frente | Situação |
|---|---|
| Mapa de memória, dumps e decompilação | Feitos (2819 funções, 34 nomeadas) |
| Cadeia de áudio, 9 amps, CPU e RAM | Feitos. Áudio a 48 kHz (amp de fábrica a 96 kHz interno), blocos de 128 amostras; amp no núcleo 0 e efeitos no 2º núcleo, nessa ordem; RAM livre comprovada ~2,8 KB |
| Cube Baby Studio (editor web) | Presets e edição no LIVE validados no pedal. Painel "Firmware do pedal": backup e gravação de patch validados no pedal |
| Recuperação pelo modo C (ROM) | Flash inteira lida 2x; área de código (0x50000) gravada e desfeita no pedal real. Prova do setor 0 e do cabeçalho quebrado dispensada por Gabriel (01/12) |
| Firmware novo | Patch de teste gravado, rodando e desfeito no pedal (Etapa 4). Motor de amp novo (Twin Reverb na posição 1): versão 2x pesada demais no pedal; **versão leve pronta offline** (~0,4-0,7 ms por bloco de 2,67 ms, estimado), teste no pedal pelo [roteiro](docs/referencia/estado-atual/roteiro-twin-leve.md) |
| Testes automatizados | `node ferramentas/testes/rodar-todos.js` (`--rapido` pula a mutação; nenhum hardware é acessado) |

Decisão de 2026-11-29: foco 100% no firmware novo; não se mexe mais no firmware original.

## Cube Baby Studio

Editor do pedal no navegador, feito neste projeto. Ele se comunica com o Cube Baby pelo cabo USB (Web MIDI com SysEx, no Chrome ou Edge) e mostra a cadeia completa: **amp → modulação → delay → reverb → IR**.
O visual segue o design de Gabriel; o protocolo foi lido no firmware e conferido no pedal, sem usar código de terceiros.

![Visão geral: cadeia de efeitos e painel do amp](docs/imagens/studio-visao-geral.png)

**O que ele faz:**
- **PRESET e LIVE:** no modo PRESET o Studio só mostra o preset tocando no pedal (A, B ou C) e acompanha os footswitches. No LIVE, cada knob muda o som na hora, só na memória (RAM). Nada vai para a flash sem clicar em salvar.
- **Salvar no preset:** grava o som atual em A, B ou C, com uma frase de confirmação digitada; depois relê o pedal duas vezes e confere.
- **Amp, curva e ganho, ajuste fino de efeitos, IR:** painéis feitos para o firmware original. Os testes deles no firmware original foram cancelados pela decisão de 29/11; serão revistos no firmware novo.
- **Firmware do pedal:** backup da flash inteira pelo modo C, gravação de patch do firmware novo e volta ao de fábrica.
- **Segurança:** toda gravação lê antes duas vezes, guarda uma cópia, grava e relê duas vezes; há botão para voltar ao de fábrica.

![Curva de distorção (tracejado = fábrica, laranja = nova) e ganho por posição do knob Gain](docs/imagens/studio-amp-curva-ganho.png)

![Painel do reverb com o ajuste fino](docs/imagens/studio-reverb.png)

![Painel do IR: importar WAV, cortes, Distance, forma e resposta em frequência](docs/imagens/studio-ir.png)

As fotos foram tiradas **sem o pedal conectado** (o Studio mostra os presets de fábrica; por isso o ajuste fino aparece como "Conecte o pedal").

**Como abrir:** com o Node.js instalado, rode `node ferramentas/editor/servidor.js "firmwares-zip-20261128/10. Firmwares 7.6.22 (A, B and C)/cubebaby_A_20220706.up"` e acesse http://localhost:8765/studio.html no Chrome (o servidor só atende este computador; o `.up` é usado pelos botões "de fábrica").

## O que há aqui

- `CLAUDE.md`, `AGENTS.md` e `.claude/`: regras e instruções para o Claude e outras ferramentas de IA (o hook roda o checador da documentação a cada edição).
- `docs/`: estado atual por assunto, registro das descobertas, roteiros e histórico.
- `ferramentas/editor/`: Studio (`studio.html`), editor técnico (`index.html`), ponte `servidor.js`, protocolo e testes offline.
- `ferramentas/cube-*.ps1`: leitura, backup e gravação por SysEx; `cube-rom.ps1` fala com o modo de gravação da ROM; `cube-twin-ram.ps1` liga o Twin leve pela RAM.
- `ferramentas/firmware-novo/`: `patch.js` (monta o firmware modificado a partir do `.up` A) e o motor de amp novo (`motor/`, `motor/leve/`).
- `ferramentas/testes/`: testes automatizados e o checador da documentação.
- `ferramentas/analise/`: scripts de análise (Java/Ghidra/Node) e o decompilado válido (`decompilado-v6-nomeado-20261128.c`).
- `backup/`: dumps e backups lidos do pedal (**só leitura**: nunca alterar, mover nem apagar).
- `firmwares-zip-20261128/`: firmwares A, B e C da fabricante e o PDF de atualização.
- `relatorios/`: relatórios visuais dos amps.

## Trabalho online (Codespaces, outras ferramentas e LLMs)

- Sem o pedal ligado: só análise, código e documentação.
- Ler ou gravar no pedal só no PC de Gabriel (pessoalmente, pelo Claude Code com Remote Control ou por túnel do VS Code), pelas ferramentas com trava e com o OK dele na hora.
- Antes de continuar no PC, `git pull` para trazer o que foi feito online.

## Aviso

Ferramentas que escrevem no pedal podem inutilizá-lo. Leia as regras de segurança no CLAUDE.md antes de usar.
