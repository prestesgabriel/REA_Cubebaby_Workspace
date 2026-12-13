# Recuperação pelo modo C da ROM

Este manual explica como entrar no modo de recuperação, ler a flash e restaurar o firmware de fábrica pelo modo C.

Leia também `AGENTS.md` antes de usar o pedal. Nenhuma gravação é feita por este manual sozinho.

## Quando usar

Use o modo C quando o pedal não iniciar normalmente ou quando o firmware da flash estiver danificado.

O modo C vem da ROM do chip. Ele é acessado antes de a flash ser carregada e continua disponível mesmo quando o firmware da flash está quebrado.

Não use o modo C para atualizar o pedal com firmware experimental. Use a ação apropriada apenas depois de revisar o arquivo e receber confirmação explícita nesta sessão.

## Riscos

- Um setor é apagado inteiro antes de ser regravado.
- Uma interrupção durante uma gravação pode deixar o pedal sem iniciar.
- A restauração do setor 0 pode deixar o pedal morto até a gravação ser concluída pelo modo C.
- Nunca apague ou grave a flash inteira.
- Não execute a ação que não seja necessária.

A única recuperação que funciona se a flash estiver sempre com defeito ao ligar é entrar novamente segurando o footswitch C.

## 1. Entrar no modo C

1. Desligue o pedal.
2. Solte todos os footswitches.
3. Ligue o pedal enquanto mantém pressionado o footswitch C.
4. Conecte o cabo micro-USB ao PC.

No Windows, deve aparecer um dispositivo removível chamado `SMTLINK DEVICE`.

Não confunda esta unidade com uma memória ou cartão removível comum. Ela é controlada por comandos SCSI especiais.

Se o Windows não mostrar `SMTLINK DEVICE`:

1. Solte o footswitch C.
2. Desligue o pedal.
3. Ligue-o novamente segurando C.
4. Confirme o cabo e execute `info` antes de continuar.

## 2. Abrir o terminal correto

No PC de Gabriel, abra o PowerShell e vá para a raiz do repositório:

```powershell
cd "C:\Users\prest\OneDrive\Área de Trabalho\.projetos\cube baby"
```

Os comandos seguintes executam `ferramentas\cube-rom.ps1`.

## 3. Identificar o dispositivo

Mostra a unidade detectada sem enviar operação de gravação:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao info
```

A saída esperada termina com:

```text
Unidade D: = SMTLINK DEVICE (modo de gravação da ROM)
```

Se outra unidade aparecer, pare. Não informe manualmente uma unidade até confirmar que ela é `SMTLINK DEVICE`.

## 4. Configurar o controlador da flash

Execute a configuração antes da primeira leitura após entrar no modo C:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao config
```

Esta ação não grava bytes na flash. Ela só prepara o controlador SPI usado pelo modo C.

A configuração precisa ser repetida após desligar o pedal e entrar novamente no modo C.

## 5. Ler e fazer o backup

Antes de qualquer gravação, faça o backup da área afetada duas vezes.

Para ler a flash inteira:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao ler -Inicio 0x0 -Tamanho 0x80000 -Saida backup.bin
```

Cada leitura do script deve ser feita separadamente e salva em uma pasta nova dentro de `backup\gravacoes\`.

As duas cópias precisam ter o mesmo SHA256 antes da gravação.

Para ler uma faixa menor, use `-Inicio` e `-Tamanho` em bytes:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao ler -Inicio 0x60000 -Tamanho 0x1000 -Saida setor.bin
```

Não use faixa nova sem antes conferir que ela está coberta pelas travas e receber autorização explícita.

## 6. Verificar uma faixa pelo CRC

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao crc -Inicio 0x60000 -Tamanho 0x1000
```

O CRC só confirma a faixa calculada pelo fabricante. Depois da escrita, compare o CRC e faça duas leituras iguais ao arquivo esperado.

## Operação disponível: gravar um setor

Use somente para um setor alinhado de 4096 bytes.

### Setor de dados

Faixa permitida:

```text
0x60000 até 0x70FFF
```

Primeiro, peça ao script o plano sem gravar:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao gravar-setor -Setor 0x61000 -Arquivo <arquivo4096.bin>
```

Se o arquivo tiver exatamente 4096 bytes e o setor estiver permitido, o script mostrará o plano e exigirá a confirmação:

```text
GRAVAR 0x61000
```

A gravação só começa quando a confirmação for passada exatamente:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao gravar-setor -Setor 0x61000 -Arquivo <arquivo4096.bin> -Confirmar "GRAVAR 0x61000"
```

O script realiza na ordem:

1. configura o controlador;
2. lê o setor duas vezes;
3. salva o conteúdo atual em `backup\gravacoes\`;
4. apaga o setor;
5. confirma se os bytes ficaram em FF;
6. grava os 4096 bytes;
7. compara CRC;
8. lê o setor duas vezes.

A operação só é considerada concluída quando as duas releituras forem iguais ao arquivo e o CRC coincidir.

Se o setor já estiver igual ao arquivo, o script para sem gravar. A opção `-MesmoConteudo` só deve ser usada quando regravar bytes iguais foi autorizado.

### Setor de código

Faixa permitida:

```text
0x1000 até 0x5FFFF
```

A ferramenta só aceita setor de código com o conteúdo do `.up A` de fábrica. É necessário informar `-Codigo`:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao gravar-setor -Codigo -Setor 0x50000 -Arquivo <arquivo4096.bin> -Confirmar "GRAVAR CODIGO 0x50000"
```

Não use `gravar-setor` no setor 0.

## Operação disponível: gravar um patch

Use quando um `firmware.up` modificado já tiver sido gerado e revisado offline.

Primeiro, só mostre o plano:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao gravar-patch -Pasta <pasta-da-saida>
```

O script confere o `.up A`, o CRC, os setores alterados e os ganchos antes de abrir a unidade.

A gravação exige exatamente:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao gravar-patch -Pasta <pasta-da-saida> -Confirmar "GRAVAR PATCH <8 primeiros hex do SHA256>"
```

Os setores são gravados na ordem segura definida pelo script. Ganchos são gravados por último.

Ao final, a área `0x0-0x5FFFF` deve ser lida duas vezes e coincidir com o `firmware.up` gerado.

Para desfazer o patch, use os setores de fábrica mostrados no plano e grave-os em ordem inversa.

## Operação disponível: restaurar o firmware de fábrica

A restauração toma o conteúdo diretamente do `.up A` de fábrica encontrado no repositório. Ela não aceita um arquivo externo no lugar dele.

### Restaurar toda a área de código

Primeiro, mostre o plano:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao restaurar-fabrica -Parte codigo
```

Só execute após um backup duplo da área atual:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao restaurar-fabrica -Parte codigo -Confirmar "RESTAURAR CODIGO DE FABRICA"
```

Por padrão, setores que já estão iguais ao `.up A` não são regravados.

Ao terminar, a área `0x0-0x5FFFF` deve ser lida duas vezes e coincidir com o `.up A`.

### Restaurar somente o setor 0

Esta operação não é usada para recuperação normal. O setor 0 contém o cabeçalho HLKJ e o início do boot.

Antes de usá-la, o arquivo de fábrica precisa ser confirmado e o risco precisa ter sido autorizado explicitamente.

Plano:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao restaurar-fabrica -Parte setor0
```

Gravação:

```powershell
powershell -File ferramentas\cube-rom.ps1 -Acao restaurar-fabrica -Parte setor0 -Confirmar "GRAVAR SETOR 0 DE FABRICA"
```

Se a gravação for interrompida, o pedal pode não iniciar normalmente. A recuperação será feita ligando-o novamente segurando C.

## Como confirmar uma gravação

Depois da ferramenta terminar:

1. confira a mensagem de gravação e conferência;
2. faça uma leitura da área afetada;
3. repita a leitura;
4. compare os dois SHA256;
5. confirme que o resultado é igual ao arquivo esperado.

Não considere uma gravação concluída só pelo desaparecimento da unidade ou pelo retorno do pedal ao modo normal.

## Se houver diferença

Pare imediatamente.

Não continue gravando outros setores.

1. mantenha o pedal no modo C;
2. confira a unidade;
3. execute `config`;
4. faça uma leitura completa da área afetada;
5. repita a leitura;
6. use os arquivos `antes.bin` ou os setores de fábrica do plano para decidir a restauração.

Se o pedal não iniciar normalmente, continue em modo C e execute a restauração adequada pelo mesmo terminal.

## Sair do modo C

1. Desligue o pedal.
2. Solte o footswitch C.
3. Desconecte o cabo, se necessário.
4. Ligue o pedal sem manter nenhum footswitch pressionado.

O modo normal deve voltar sem a unidade `SMTLINK DEVICE`.
