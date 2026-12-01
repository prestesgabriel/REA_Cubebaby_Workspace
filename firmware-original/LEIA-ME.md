# Firmware original (de fábrica)

Estudo do firmware `cubebaby_A_20220706.up` que veio no pedal: decompilação, dados e descobertas. Regras e estado atual: `CLAUDE.md` na raiz.

- `analise/`: scripts Java/Ghidra/Node, `UpTool.java`, `rea-env.ps1` e o único decompilado válido (`decompilado-v6-nomeado-20261128.c`, buscar com Grep). Índice em `analise/LEIA-ME.md`.
- `fabrica/`: firmwares A, B e C da fabricante, o PDF de atualização e a comparação das três versões (`fabrica/analise/`). Antes se chamava `firmwares-zip-20261128/`.
- `relatorios/`: relatório visual dos amps (`amps-cube-baby.html`, dados em `amps-dados.json`, usados pelos testes do Studio).
- `gravacao-teste/`: roteiro e arquivos da fase 4 (primeiro ciclo de gravação, concluído em 28/11).

Fica fora desta pasta, porque as três áreas usam: `backup/` (dumps do pedal, só leitura) e `ferramentas/` (scripts que falam com o pedal).

Documentos do assunto em `docs/referencia/estado-atual/`: `memoria-up-boot-e-variantes.md`, `decompilacao-e-funcoes.md`, `dsp-amps-ir-efeitos.md`, `cpu-e-ram.md`, `pedal-usb-sysex-presets.md`, `software-da-fabricante.md`, `bluetooth.md`, `precedentes-e-fatos-menores.md`.
