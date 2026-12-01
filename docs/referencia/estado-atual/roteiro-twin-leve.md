# Roteiro: testar o Twin leve no pedal (próxima sessão)

Escrito em 30/11 à noite. Antes de começar, ler `motor-amp.md` (motor e resultados) e a regra de travas do `CLAUDE.md`.

## Onde paramos (30/11)
- **Flash do pedal:** setores 0x50000 = código do motor Twin 2x antigo (patch `saidas/motor-twin-ram`, AFE539C6, **sem gancho**, inerte: nada o chama); o resto = `.up` A. Backup antes da gravação: `backup\rom-modo-c-studio-20261130-210729` (2 leituras iguais; código = .up A, **sem o Twin**, conferido 2x em 01/12). Não existe backup lido depois da gravação do Twin 2x. Para limpar 0x50000: "Restaurar área de código" no Studio (modo C).
- **O que se aprendeu no pedal:** (1) escrever em 0x805DA8-0x806000 **reseta o pedal** (retirado do `patch.js`); (2) o Twin 2x rodou pela RAM sem travar, mas pesado demais (2.083 a >2.600 µs por bloco de 2.667 µs; o fusível sempre devolveu o som de fábrica); (3) trocar o ponteiro do nó do amp em 1 byte (0x825ED9) é seguro; os 4 bytes não (a cópia do SysEx grava byte a byte).
- **Pronto offline, NÃO gravado:** Twin leve (`ferramentas/firmware-novo/motor/leve/`): 48 kHz sem sobreamostragem; parte fria na flash 0x50000-0x51FFF (patch `saidas/motor-leve`, 4.236 B, SHA256 4993086C…); laço por amostra na RAM 0x8359C0 (1.324 B); estado em 0x8358A8. Ferramenta: `ferramentas/cube-twin-ram.ps1` (já aponta para o leve). Teste: `motor/teste-twin-leve.js`.
- **Repositório:** o trabalho de 30/11 (Twin leve, roteiro) está no commit `3cfc0db` (01/12). Commit e push só quando Gabriel pedir.

## Passo a passo
1. **Conferência offline (Claude):** `C:\Users\prest\tools\node\node.exe ferramentas\testes\rodar-todos.js --rapido` → todas as suítes OK (a do Twin leve recompila tudo e compara byte a byte).
2. **Studio no ar (Claude):** servidor `ferramentas\editor\servidor.js` e `http://localhost:8765/studio.html` no Chrome de Gabriel.
3. **Modo C + backup (Gabriel):** pedal no modo C → no painel "Firmware do pedal", **"Ler a flash inteira 2x"**. Claude confere: 2 leituras iguais; código = `.up` A, exceto 0x50000 (motor antigo); 0x7D000 pode mudar (o firmware grava sozinho).
4. **Gravar a parte fria (Gabriel, com OK na hora):** escolher o patch **motor-leve**; o plano tem de listar só `flash 0x50000` e `flash 0x51000` (nada em 0x49000); digitar `GRAVAR PATCH 4993086C`. Esperado: "PATCH GRAVADO: area de codigo 0x0-0x60000 lida 2x = firmware.up".
5. **Ligar normal (Gabriel):** som tem de ser o de fábrica (a parte fria fica inerte sem a parte quente). Claude roda `cube-twin-ram.ps1 -Acao conferir` (só leitura): ponteiro original, parte fria na flash = patch.
6. **Preparar o som:** LIVE, seletor na posição 1, seção amp ligada, **volume baixo**.
7. **Carregar e ligar (Gabriel digita a frase):** `powershell -ExecutionPolicy Bypass -File ferramentas\cube-twin-ram.ps1 -Acao ligar -Confirmar "LIGAR TWIN"` → ponteiro `0x0080BC81` nas 2 leituras; chamadas ~375/s; som ainda de fábrica.
8. **Twin no áudio:** `-Acao passo -Passo 6`; tocar uns segundos; `-Acao ler`.
   - **Sem "FUSÍVEL DISPAROU"** e maior bloco < 2.000 µs: o Twin está tocando. Anotar média, menor e maior e o início (µs).
   - **Previsão estática (01/12, `descobertas/08`):** ~0,4-0,7 ms por bloco (laço na RAM ~0,32 ms); pilha no pior caso 208 B. Média muito acima de ~1 ms = algo diferente do previsto: parar e analisar antes de seguir.
   - **Fusível disparou:** anotar os números e parar (volta ao offline: trocar divisões por aproximações, tone stack a cada 32 amostras, etc.).
9. **Ouvir (Gabriel):** alternar `-Passo 0` (fábrica) e `-Passo 6` (Twin); girar Gain e Tone (no LIVE o Tone controla o Treble; Bass, Mid, Presence e Master ficam em 5); conferir nível, estalos e chiado.
10. **Voltar ao de fábrica:** `-Acao desligar` ou desligar o pedal (a RAM é limpa; a parte fria na flash continua inerte).
11. **Registrar (Claude):** números e impressões em `motor-amp.md` e `descobertas/07`; atualizar este roteiro e o `CLAUDE.md`.

## Depois do teste (decidir com Gabriel)
- **Versão 1.0.1:** quando o Twin leve estiver tocando estável, backup novo pelo modo C (flash inteira lida 2x) = **firmware-novo 1.0.1** (decisão de Gabriel, 01/12); registrar a pasta na L3 de `plano-firmware-novo.md`.
- **Se o Twin leve couber no tempo e soar bem:** projetar a versão permanente: um gancho na flash (setor 0x49000) que copia o laço quente para a RAM na primeira chamada e usa o estado em 0x8358A8. (A prova restante da Etapa 2, setor 0 e cabeçalho quebrado, foi dispensada por Gabriel em 01/12.)
- **Studio:** painel do slot 1 (Bass, Mid, Treble, Presence, Master e banda do knob Tone nos bytes 13-15 do preset).
- **Pendentes da lista:** tap tempo (plano, item 9); conferir o esquema do Twin (C3 e ligação do pot de médios); 2ª porta micro-USB e mistura do áudio do PC.
