# Precedentes, pontos descartados e fatos menores

> Cópia de referência de 07/12/2026 do `REA_Cubebaby_Original` (commit `38ace78`), só leitura aqui: atualizar lá, não aqui. Caminhos `dsp/`, `sistema/`, `decompilacao/` citados abaixo são do repositório Original.

> Parte do `CLAUDE.md` movida em 2026-11-29 (na época sem alteração de texto; atualizada desde então) (reorganização do projeto; original em `backup\docs\pre-reorganizacao-20261129\CLAUDE.md`). Regras de segurança, decisões e estado atual: `CLAUDE.md` na raiz. "Ver \"X\"" no texto = seção X, achável pelo índice do `CLAUDE.md` ou por busca nos `docs/` das áreas e em `docs/descobertas/`.

## Precedentes e pontos descartados
- UltraRig (Tank-G/Tank-B, chip Jieli): https://github.com/manuaguirre9/ultrarig . Método a copiar: verificação só de leitura, dump duas vezes com comparação, backup completo, troca só da área de aplicação, volta ao firmware de fábrica.
- https://github.com/aroum/fm1-custom-fw (FM-1, Jieli AC791N). Outra plataforma.
- Nas buscas feitas até 2026-11-26 não apareceu firmware alternativo nem dump público do Cube Baby. Pedido na issue #243 do UltraRig.
- Documentos do Gemini: a identificação do HCF4051, do 74HC595D e da serigrafia confere. As conclusões sobre núcleo RISC, SDK, FCC e SmartLink "confirmada" não são prova.
- "Mountain View DSP", flasher por UART/CH340/XMODEM a 115200 e exigência de CRC32: sem base no que foi analisado.
- "Sem RAM para captura neural (NAM)": hipótese não verificada. NAM fica fora do escopo por ora.
- Recursos de fábrica [RELATO]: 9 amps, 8 slots de IR (+ posição de caixa fechada), 2 modulações, delay, reverb, afinador, 3 presets.

### Evidências e fatos menores
- Limite do SysEx (só apaga/grava >= 0x60000): confirmado no decompilador e nas instruções de máquina (`cmp.w r0,#0x60000` + `bcc` antes de 0x8040DA, 0x804092 e 0x804030).
- As tabelas do EQ de 10 bandas (0x6731C frequências, 0x67330 ganhos, endereços de CPU) não estão no .up: ficam na ROM.
- Zeros no .up em blocos >= 2 KB somam ~257 KB.
- Medidor de CPU: ler registros do núcleo e trocar ponteiro com o áudio rodando pode travar o pedal até desligar (a flash não é tocada).
- Hash da releitura de referência da área de dados (`flash-dump-20261128-080038`): SHA256 d822dd66… (= 1ª releitura, 0 B diferentes).
- CubeSuite, mais funções do envio por SysEx: 00503b20, 00503b70, 005036a0.
