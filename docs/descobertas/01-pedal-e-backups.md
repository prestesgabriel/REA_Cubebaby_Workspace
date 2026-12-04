# 1. Pedal de Gabriel, identidade e backups

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: [pedal-usb-sysex-presets.md](../../../firmware-original/docs/pedal-usb-sysex-presets.md).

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
- **30/11** · `VERIFICADO (.up + código + 2 leituras de RAM) / SUPOSIÇÃO (2ª porta, LEDs de energia)` · Conexões: o app tem uma única configuração USB (áudio PC → pedal estéreo 16 bits 48 kHz para "Speaker"; pedal → PC mono 16 bits 48 kHz; USB-MIDI); o áudio do PC é misturado com a guitarra processada na saída (`FUN_00809bfc`); o que vai para o PC tem modos (4 processado, padrão; 3 processado; 5 mistura com o PC), escolhidos por SysEx de escrita na memória 0 @0x3000 (1 byte: 0 → 3, outro → 5); guitarra limpa (modo 2) existe no código mas nada a pede. Detalhes em `firmware-original/docs/pedal-usb-sysex-presets.md`, "Conexões e interface de áudio"
  - *Fonte:* `usb-descritores.js` no .up e na ROM; `FUN_00809ac8`, `FUN_00809ce0`, `FUN_0080bb00`, `FUN_0080bb58`, `FUN_00c46a78`, `FUN_00c46b00`, `sysex_tratador`
  - *Estado / como validar:* Gabriel liga o PC em cada micro-USB e diz o que aparece; gravar no PC com o pedal e ouvir se vem processado; tocar áudio do PC e ouvir no fone
- **30/11** · `RELATO (guia em português) + VERIFICADO (código)` · Guia https://www.cuvave.com.br/blog/m-vave-cube-baby-manual-portugues (não oficial; manual oficial em m-vave.com/download) confirma o que o código mostra: 1 porta USB (carga, interface de áudio, CubeSuite, IRs) + saída analógica "Phone recording" (= a 2ª micro-USB de Gabriel); B+C toque = PRESET/LIVE; **A+B toque = PRESET/EDIT** (no firmware: B+A leva o preset para o modo 0 e pisca o LED do knob diferente do salvo); segurar A/B/C ~2 s salva o preset (código: ~1,3 s); segurar B+C = afinador; segurar A+B = Bluetooth; LED azul pisca esperando conexão e fica aceso conectado (bit 0x80 dos LEDs; antes chutado como bateria fraca); cadeia afinador → pré → mod → delay → reverb → IR. O guia diz 48 kHz/24 bits; os descritores USB dizem 16 bits
  - *Fonte:* guia acima; código como na seção 05 e em `firmware-original/docs/pedal-usb-sysex-presets.md`
  - *Estado / como validar:* Gabriel (30/11) descreve 2 modos: PRESET (A/B/C fixos, knobs sem efeito) e "modo de edição" (= modo 0 do firmware: A/B/C ligam as seções e segurar salva). LIVE e EDIT do manual são o mesmo modo 0 no firmware; a diferença é só o ponto de partida (B+C: som dos knobs; B+A: som do preset). Não conferido no pedal qual das duas entradas ele usa
