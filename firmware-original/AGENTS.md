# Regras da pasta firmware-original (análise estática)

Valem para `dsp\`, `sistema\`, `decompilacao\`, `fabrica\` e o resto desta pasta, junto com o `AGENTS.md` da raiz.
- Contexto: `firmware-original/docs/decompilacao-e-funcoes.md` e `firmware-original/docs/memoria-up-boot-e-variantes.md`.
- Único decompilado válido: `decompilacao/decompilado-v6-nomeado-20261128.c` (~3 MB): buscar com Grep, não ler inteiro. Os de `decompilacao/obsoletos/` têm endereços errados.
- Organização por setor do pedal (igual ao `firmware-novo/`); script novo vai para a pasta do setor que ele estuda (mapa em `LEIA-ME.md`). Scripts Ghidra de várias pastas: passar todas em `-scriptPath`.
- Não redistribuir binários da Cuvave nem saídas de decompilação fora do repositório privado de trabalho (regra 7 do `AGENTS.md` da raiz).
- `sistema/comunicacao/UpTool.java` também segue a regra de `studio/AGENTS.md` (ler `studio-e-ferramentas.md` e `pedal-usb-sysex-presets.md` antes de mudar).
