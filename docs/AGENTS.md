# Regras da documentação (.md)

Valem para todo `.md` do projeto (não só desta pasta), junto com o `AGENTS.md` da raiz.
- Limites de tamanho: só em `ferramentas/testes/checar-docs.js` (com a fonte de cada um). Antes de acrescentar texto, conferir se o arquivo cabe.
- Depois de editar qualquer .md (inclusive por script ou `sed`), rodar `C:\Users\prest\tools\node\node.exe ferramentas\testes\checar-docs.js` (fora do PC de Gabriel: `node ferramentas/testes/checar-docs.js`; o hook do Claude Code usa o `node` do PATH ou, se não houver, o caminho do PC dele).
- O mesmo checador roda antes de cada commit (`.githooks/pre-commit`, para qualquer pessoa ou IA). Ativar uma vez em cada cópia do repositório: `git config core.hooksPath .githooks`.
- Passou do limite: dividir por assunto em `docs/` da área correspondente (ou em subarquivos de `docs/descobertas/`) e deixar só o apontador. Nunca crescer o `AGENTS.md` da raiz (manual central) nem os `CLAUDE.md` com detalhes técnicos.
- Corrigir no lugar (sem seção nova que contradiga outra) e remover o que uma decisão nova tornou falso.
- `docs/historico/` e `backup/` ficam fora dos limites e nunca são editados.
