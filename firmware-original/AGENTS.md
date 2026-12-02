# Regras da pasta firmware-original (análise estática)

Valem para `analise\`, `fabrica\` e o resto desta pasta, junto com o `AGENTS.md` da raiz.
- Contexto: `docs/referencia/estado-atual/decompilacao-e-funcoes.md` e `docs/referencia/estado-atual/memoria-up-boot-e-variantes.md`.
- Único decompilado válido: `analise/decompilado-v6-nomeado-20261128.c` (~3 MB): buscar com Grep, não ler inteiro. Os de `analise/obsoletos/` têm endereços errados.
- Não redistribuir binários da Cuvave nem saídas de decompilação fora do repositório privado de trabalho (regra 7 do `AGENTS.md` da raiz).
- `analise/UpTool.java` também segue a regra de `studio/AGENTS.md` (ler `studio-e-ferramentas.md` e `pedal-usb-sysex-presets.md` antes de mudar).
