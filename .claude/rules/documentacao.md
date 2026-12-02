---
paths:
  - "**/*.md"
---
# Documentação (.md)
- Limites de tamanho: só em `ferramentas/testes/checar-docs.js` (com a fonte de cada um). Antes de acrescentar texto, conferir se o arquivo cabe.
- Depois de editar qualquer .md (inclusive por script ou `sed`, que o hook não vê), rodar `C:\Users\prest\tools\node\node.exe ferramentas\testes\checar-docs.js` (fora do PC de Gabriel: `node ferramentas/testes/checar-docs.js`; lá o hook não roda, porque usa o caminho do PC dele).
- Passou do limite: dividir por assunto em `docs/referencia/` e deixar só o apontador. Nunca crescer o AGENTS.md (manual central) nem o CLAUDE.md com detalhes técnicos.
- Corrigir no lugar (sem seção nova que contradiga outra) e remover o que uma decisão nova tornou falso.
- `docs/historico/` e `backup/` ficam fora dos limites e nunca são editados.
