# REA Cube Baby Firmware (privado)

Engenharia reversa do pedal Cuvave/M-VAVE Cube Baby (versão normal, firmware `cubebaby_A_20220706.up`).
Documentação completa em [CLAUDE.md](CLAUDE.md); registro datado das descobertas em [FINDINGS.md](FINDINGS.md). A versão anterior do CLAUDE.md, com conclusões antigas, está em [HISTORICO.md](HISTORICO.md). A versão cronológica anterior do FINDINGS.md está em [HISTORICO-FINDINGS.md](HISTORICO-FINDINGS.md).
Cada afirmação lá é marcada como VERIFICADO, RELATO ou SUPOSIÇÃO.

## Situação em 2026-11-29

| Frente | Situação |
|---|---|
| Mapa de memória, dumps e decompilação | Feitos (2819 funções, 34 nomeadas) |
| Cadeia de áudio, formato dos 9 amps e carga de CPU | Feitos |
| Cube Baby Studio (editor web) | Presets e edição no LIVE validados no pedal; editor de curva/ganho e botões Salvar amp/IR só testados com pedal falso |
| Recuperação pelo modo C (ROM) | Leitura da flash inteira, 1 setor de dados e 1 setor de código (0x50000) regravados com o mesmo conteúdo e conferidos. Falta confirmar o boot normal após o setor de código |
| Regravação completa do firmware de fábrica | Não testada |
| Firmware novo | Não iniciado |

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
