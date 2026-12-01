---
name: validacao-dupla-antes-de-seguir
description: "No Cube Baby, só avançar quando cada dado/conclusão tiver pelo menos duas validações com resultados idênticos"
metadata:
  node_type: memory
  type: feedback
  originSessionId: f79f6792-dbb8-41dd-bee5-8b306384cf11
  modified: 2026-11-28T11:04:11.354Z
---

Gabriel exigiu (2026-11-28): revalidar todos os dados duas vezes e **só seguir depois que cada validação for igual à outra**. Ele insistiu duas vezes quando achou que a revalidação estava incompleta.

**Why:** ele quer mitigar o risco de brick e de decisões baseadas em leitura ou suposição errada (houve erros reais: amps "na ROM", 0x24 "escrita", amp 0 "diferente", formato dos amps).
**How to apply:** antes de usar um dado ou conclusão para o próximo passo (sobretudo antes de qualquer escrita), ter 2+ validações independentes com resultado idêntico (mesmo SHA256 / 0 bytes diferentes / mesma conclusão por dois métodos). Se discordarem, parar, investigar a causa e revalidar até concordarem; não seguir com dado divergente. Manter a tabela "Validação dupla" no topo do CLAUDE.md atualizada. Relacionado: [[cube-baby-master]], [[claude-md-como-registro]].
