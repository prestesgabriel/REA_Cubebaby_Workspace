# Cube Baby: instruções para o Claude Code

O manual central deste projeto (regras de segurança, decisões, plano, estado atual e índice da documentação) é o `AGENTS.md`, usado por todas as ferramentas de IA. Ele é importado abaixo e vale inteiro.

@AGENTS.md

Só do Claude Code: as regras de cada pasta entram pelo `CLAUDE.md` da pasta (que só importa o `AGENTS.md` ao lado) e o hook em `.claude/settings.json` roda o `checar-docs.js` a cada Write/Edit. Não acrescentar regra, decisão nem estado aqui: tudo vai para o `AGENTS.md`.
