# Firmware original (de fábrica)

Estudo do firmware `cubebaby_A_20220706.up` que veio no pedal: decompilação, dados e descobertas. Regras e estado atual: `AGENTS.md` na raiz. Nada daqui vai ao pedal.

## Organização por setor do pedal (04/12/2026, igual ao `firmware-novo/`)

```
firmware-original/
  dsp/amp/              amps: AmpChk, AmpRun, AmpSim, AmpRender (referência Java do simulador do Studio)
    relatorios/         amps-cube-baby.html e amps-dados.json (usados pelos testes do Studio)
  sistema/base/         mapa de memória e boot: BuildMap3, AddRom, AddRomFuncs, ApplyNames, BootChk, Crc, Crc2,
                        Cifra, MkRam1; RAM e CPU: RamCmp, CycleCount, ram-sobras.js, pilha-estatica.js + pilha/, perifericos.py
  sistema/presets/      Dec.java (banco de presets), Log.java (log do setor 0x72000)
  sistema/comunicacao/  UpTool.java (setores de amp/IR no .up), usb-descritores.js
  decompilacao/         decompilado-v6-nomeado-20261128.c (único válido; buscar com Grep), scripts gerais do Ghidra
                        (DecompAll, DspReport2, ListIns2, FuncSig, SigCmp), saidas-texto/, uso-unico/, rascunhos/, obsoletos/
  fabrica/              firmwares A, B e C da fabricante, PDF e comparacao-abc/
  gravacao-teste/       roteiro e arquivos da fase 4 (concluída em 28/11)
  docs/                 estado atual da engenharia reversa, por assunto
```

- **O que cada script faz:** índice em `decompilacao/LEIA-ME.md`.
- **Próximos setores, criados quando o primeiro script chegar** (mesmos nomes do `firmware-novo/`):
  - `dsp/modulacao/`, `dsp/delay/`, `dsp/reverb/`, `dsp/ir/`;
  - `sistema/controles/`.
- **Ghidra:** os scripts ficam em várias pastas. Passar todas no `-scriptPath`, separadas por `;`. Exemplo:

  ```
  -scriptPath "firmware-original\sistema\base;firmware-original\decompilacao"
  ```

  Os caminhos de Ghidra, JDK e `.up` dentro dos scripts são os do PC de Gabriel.
- **`docs/`:**
  - `memoria-up-boot-e-variantes.md`
  - `decompilacao-e-funcoes.md`
  - `dsp-amps-ir-efeitos.md`
  - `cpu-e-ram.md`
  - `pedal-usb-sysex-presets.md`
  - `software-da-fabricante.md`
  - `bluetooth.md`
  - `precedentes-e-fatos-menores.md`

Fica fora desta pasta, porque as três áreas usam:
- `backup/`: dumps do pedal, só leitura.
- `ferramentas/`: scripts que falam com o pedal. As pastas daqui estão em `ferramentas/caminhos.js`: `ORIGINAL_DSP_AMP`, `ORIGINAL_BASE`, `ORIGINAL_PRESETS`, `ORIGINAL_COMUNICACAO`, `DECOMPILACAO`, `RELATORIOS`.
