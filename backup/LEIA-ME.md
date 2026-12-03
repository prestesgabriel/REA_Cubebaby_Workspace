# Backups do pedal (`backup/`)

> Reorganizada em 2026-12-02 a pedido de Gabriel: removidas duplicatas exatas (2ª passadas, cópias repetidas), drafts antigos (`docs/`, já arquivados em `docs/historico/`) e 153 arquivos soltos mesclados em índice único. Caminhos usados por scripts/testes permanecem na raiz.

## Referências ativas (mantidas na raiz para scripts e testes)
- `rom-modo-c-studio-20261129-183939/` — **firmware-original ("estado ouro")**: flash inteira 512 KB (`leitura1.bin`, SHA256 `12C08C5B…`), usada por `rodar-todos.js` e restauração.
- `rom-modo-c-studio-20261201-212114/` — estado mais recente do pedal com `motor-leve` inerte em `0x50000-0x51000` (`BBBD06C5…`).
- `rom/` — Boot ROM completa 448 KB (`rom_0x00000-0x70000_passada1.bin`, `AddRom.java` / Ghidra).
- `flash-dump-20261128-082838/` — RAM1 para decompilação v6 (`BuildMap3.java`).
- `ram-medicao-20261128/` — snapshots de RAM (`ram1`, `ram2` e `comparacao.txt`, usados em `pilha-estatica.js`).
- `gravacoes/` — cópias `antes*.bin` geradas pelas ferramentas de escrita real no pedal.
- `pre-atualizacao-20261129/` — recorte completo da área de dados (`0x60000-0x80000`) antes do teste do CubeSuite.
- `fotos/` — registro fotográfico do pedal/placa.

## Histórico consolidado e mesclado
- `leituras/indice-leituras-20261128.json` — merge das 153 sondas de RAM/ROM de 28/11 agrupadas em 113 endereços correlatos.
- `sysex-snapshots/` — recortes SysEx distintos (`20261127-185720`, `185728`, `204236`, `20261128-080134`, `20261129-080816`).
- `flash-dumps-historicos/` — dumps parciais distintos de 27–29/11 sem cópias duplicadas.
