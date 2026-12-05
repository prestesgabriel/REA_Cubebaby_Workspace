# REA Cube Baby Workspace (privado)

Repositório de trabalho do projeto de engenharia reversa e firmware novo do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
**Repositório privado, com o projeto inteiro:** backups, dumps do pedal, firmwares e programas da fabricante e decompilados. **Nunca torná-lo público.** O firmware novo, quando for publicado, irá num repositório separado e limpo.

Documentação: [AGENTS.md](AGENTS.md) (manual central para qualquer ferramenta de IA: regras, decisões, estado atual e índice), `docs/` dentro de cada área (`firmware-original/docs/`, `firmware-novo/docs/`, `studio/docs/`) e o registro datado das descobertas em [docs/FINDINGS.md](docs/FINDINGS.md). Versões antigas, com conclusões depois corrigidas: [docs/historico/](docs/historico/).
Cada afirmação é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação atual

Fica só no [AGENTS.md](AGENTS.md) (tabela "PLANO ATUAL" e seção "PRÓXIMOS PASSOS"), para não existirem duas versões que divergem. Teste do Twin leve (concluído em 01/12): [roteiro do Twin leve](firmware-novo/docs/roteiro-twin-leve.md).

## Cube Baby Studio

Editor do pedal no navegador, feito neste projeto. Ele se comunica com o Cube Baby pelo cabo USB (Web MIDI com SysEx, no Chrome ou Edge) e mostra a cadeia completa: **amp → modulação → delay → reverb → IR**.
O visual segue o design de Gabriel; o protocolo foi lido no firmware e conferido no pedal, sem usar código de terceiros.

![Visão geral: cadeia de efeitos e painel do amp](studio/imagens/studio-visao-geral.png)

**O que ele faz:**
- **PRESET e LIVE:** no modo PRESET o Studio só mostra o preset tocando no pedal (A, B ou C) e acompanha os footswitches. No LIVE, cada knob muda o som na hora, só na memória (RAM). Nada vai para a flash sem clicar em salvar.
- **Salvar no preset:** grava o som atual em A, B ou C, com uma frase de confirmação digitada; depois relê o pedal duas vezes e confere.
- **Amp, curva e ganho, ajuste fino de efeitos, IR:** painéis feitos para o firmware original. Os testes deles no firmware original foram cancelados pela decisão de 29/11; serão revistos no firmware novo.
- **Firmware do pedal:** backup da flash inteira pelo modo C, gravação de patch do firmware novo e volta ao de fábrica.
- **Segurança:** toda gravação lê antes duas vezes, guarda uma cópia, grava e relê duas vezes; há botão para voltar ao de fábrica.

![Curva de distorção (tracejado = fábrica, laranja = nova) e ganho por posição do knob Gain](studio/imagens/studio-amp-curva-ganho.png)

![Painel do reverb com o ajuste fino](studio/imagens/studio-reverb.png)

![Painel do IR: importar WAV, cortes, Distance, forma e resposta em frequência](studio/imagens/studio-ir.png)

As fotos foram tiradas **sem o pedal conectado** (o Studio mostra os presets de fábrica; por isso o ajuste fino aparece como "Conecte o pedal").

**Como abrir:** com o Node.js instalado, rode `node studio/servidor.js "firmware-original/fabrica/10. Firmwares 7.6.22 (A, B and C)/cubebaby_A_20220706.up"` e acesse http://localhost:8765/studio.html no Chrome (o servidor só atende este computador; o `.up` é usado pelos botões "de fábrica").

## O que há aqui

Três áreas, cada uma com um `LEIA-ME.md`, e o que elas usam em comum na raiz:

- `firmware-original/`: estudo do firmware de fábrica. organizado por setor do pedal como o `firmware-novo/`: `dsp/amp/` (scripts dos amps e `relatorios/`), `sistema/base/` (mapa de memória, boot, CRC, cifra, RAM, pilha), `sistema/presets/`, `sistema/comunicacao/` (`UpTool.java`, USB), `decompilacao/` (decompilado válido `decompilado-v6-nomeado-20261128.c`, scripts gerais do Ghidra, `saidas-texto/`, `uso-unico/`, `rascunhos/`, `obsoletos/`; índice em `firmware-original/decompilacao/LEIA-ME.md`), `fabrica/` (firmwares A, B e C da fabricante, PDF e `comparacao-abc/`) e `gravacao-teste/` (fase 4, concluída).
- `firmware-novo/`: `patch.js`, `dsp/` (áudio por bloco: `amp/` com o motor, o núcleo leve, o EQ4 e `demos-audio/`; `saida/` com o volume master), `sistema/` (`base/`: ganchos nos nós do original), `versoes/` (só receitas: `cubebaby_plus_101`, `cubebaby_plus_102`, `cubebaby_plus_103`), `prototipos/` (histórico e regressão), `saidas/` (firmwares prontos para o Studio) e `testes/`. Mapa em `firmware-novo/LEIA-ME.md`.
- `studio/`: Studio (`studio.html`), editor técnico (`index.html`), ponte `servidor.js`, protocolo, simulador e testes offline; versões antigas do Studio em `antigos/` (só registro, não abrem funcionando de lá).
- Comum: `AGENTS.md` (manual central para todas as ferramentas de IA), `CLAUDE.md` (só importa o `AGENTS.md` para o Claude Code), um `AGENTS.md` com as regras de cada pasta (e um `CLAUDE.md` ao lado que só o importa), `.githooks/` (pre-commit que roda o checador da documentação; ativar uma vez com `git config core.hooksPath .githooks`) e `.claude/` (hook do Claude Code; o hook roda o checador da documentação a cada edição); `docs/` (`FINDINGS.md`, registro das descobertas em `docs/descobertas/`, histórico congelado em `docs/historico/` e `LEIA-ME.md`); `ferramentas/` (scripts atuais `cube-*.ps1`, `caminhos.js`, `externas.js`, `testes/`, sondas/antigos em `legado/` e `LEIA-ME.md`); `backup/` (dumps e backups lidos do pedal, **só leitura**: nunca alterar, mover nem apagar).

## Trabalho online (Codespaces, outras ferramentas e LLMs)

- Sem o pedal ligado: só análise, código e documentação.
- Ler ou gravar no pedal só no PC de Gabriel (pessoalmente, pelo Claude Code com Remote Control ou por túnel do VS Code), pelas ferramentas com trava e com o OK dele na hora.
- Antes de continuar no PC, `git pull` para trazer o que foi feito online.

## Aviso

Ferramentas que escrevem no pedal podem inutilizá-lo. Leia as regras de segurança no AGENTS.md antes de usar.
