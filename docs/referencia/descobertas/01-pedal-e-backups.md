# 1. Pedal de Gabriel, identidade e backups

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [pedal-usb-sysex-presets.md](../estado-atual/pedal-usb-sysex-presets.md).

- **27/11** · `VERIFICADO` · Pedal enumera como VID 0x301A PID 0x5555, USB-Audio + USB-Midi, sem disco
  - *Fonte:* Windows (Gerenciador de dispositivos), pedal de Gabriel
  - *Estado / como validar:* repetido em 29/11 depois do modo C (igual)
- **27/11** · `VERIFICADO` · Identidade 0x11 = `SINCO-CubeBaby` + `01 13 14 15 16 17 18 19`, igual à da comunidade
  - *Fonte:* `cube-identify.ps1 -Send`
  - *Estado / como validar:* comparar com fixture 003 do cubecontrol; repetida em 29/11 (igual)
- **27/11** · `VERIFICADO` · Backup de banco A+B+C, config @0x2100, loopback, 9 setores de IR. **Correção:** slots 0-7 têm dados, só o slot 8 (@0x71000) é zero (a nota anterior "todos zero" estava errada)
  - *Fonte:* `ferramentas\cube-backup.ps1`, `backup\20261127-185728\MANIFEST.txt`; contagem de bytes não zero
  - *Estado / como validar:* SHA256 no MANIFEST
- **27/11** · `VERIFICADO` · 2ª (20:29) e 3ª (20:30) leituras idênticas entre si nos 14 arquivos. Em relação à 1ª (18:57) só o banco A+B+C mudou; config, identidade, live, loopback e 9 IR iguais
  - *Fonte:* `backup\20261127-202940`, `backup\20261127-203009`, comparação de SHA256
  - *Estado / como validar:* causa da mudança do banco: reset de fábrica no CubeSuite (seção 5)
- **27/11** · `VERIFICADO` · Config @0x2100 difere em 2 bytes (0x4e3e aqui, 0x4f06 na comunidade)
  - *Fonte:* backup versus fixture
  - *Estado / como validar:* comparar com outros pedais (S14); provável identificador de compilação (SUPOSIÇÃO)
- **28/11** · `VERIFICADO` · Pedal roda este .up (config 0x2100 e identidade = constantes do .up)
  - *Fonte:* backup vs .up 0x48808/0x48824
  - *Estado / como validar:* comparação do código por leitura mem 4 feita (abaixo). Config e identidade são iguais em A, B e C: não distinguem a variante (seção 2)
- **28/11** · `VERIFICADO` · Pedal = .up em todo o código e amps (0 bytes diferentes em 0x100-0x69100); diferenças só em IR e dados
  - *Fonte:* `Cmp4.java`
  - *Estado / como validar:* 3 dumps idênticos (seção 12)
