# Twin LEVE (amp 0) pela RAM (30/11). Parte fria (iniciar, knobs, tone stack e ganhos a cada 16 amostras) na flash 0x50000-0x51FFF
# (patch saidas\motor-leve, sem gancho); parte quente (laço por amostra a 48 kHz, sem sobreamostragem) em motor\leve\twin_leve.bin
# em 0x8359C0; estado em 0x8358A8 (sobra testada no pedal; NUNCA 0x805DA8, que reseta o pedal); contadores em 0x80BF00; entrada
# pelo trampolim motor\leve\trampolim.bin (8 B) em 0x80BC80. Tudo montado por motor\leve\construir.js.
# Liga trocando 1 byte do ponteiro do nó do amp (0x825ED9: 0x9E -> 0xBC; 0x00809E81 -> 0x0080BC81): a cópia da ROM grava byte a
# byte, então trocar 1 byte só não deixa ponteiro inválido no meio. Desligar o pedal volta tudo ao de fábrica.
# Passos (4 B em 0x80BF00): 0 = som de fábrica | 6 = TWIN NO ÁUDIO: o 1º bloco só inicia (silêncio, tempo à parte); fusível:
#   bloco acima de 2.600 µs ou 16 seguidos acima de 2.000 -> volta ao 0 sozinho.
# Ações: mostrar (padrão; nada é enviado) | conferir | ler (só leitura) | ligar -Confirmar "LIGAR TWIN" | passo -Passo N | desligar | testar-travas
param([ValidateSet('mostrar', 'conferir', 'ler', 'ligar', 'passo', 'desligar', 'testar-travas')][string]$Acao = 'mostrar', [ValidateSet(0, 6)][int]$Passo = 6, [string]$Confirmar = '', [string]$Match = 'USB-Midi')
$ErrorActionPreference = 'Stop'
# 09/12/2026: INUTILIZAVEL. O patch firmware-novo\prototipos\saidas\motor-leve e a pasta prototipos\leve foram removidos em 07/12; fica so como registro.
throw 'LEGADO: cube-twin-ram.ps1 nao funciona mais (prototipos\motor-leve removido em 07/12/2026). Nada foi enviado.'
$PONT = [uint32]0x825ED8; $ORIG = [uint32]0x00809E81; $EMB_PONT = [uint32]0x0080BC81
$BYTE = [uint32]0x825ED9; $B_ORIG = [byte]0x9E; $B_EMB = [byte]0xBC
$TRAMP = [uint32]0x80BC80; $COD = [uint32]0x8359C0; $AREA = [uint32]0x8358A4; $AREA_FIM = [uint32]0x836000
$CONT = [uint32]0x80BF00; $CONT_TAM = 44
$COD_INI = [uint32]0xC50000; $COD_TAM = 4236; $SHA_PATCH = '4993086C2B49008C'
$SHA_TRAMP = '5469CE4977470FD1'; $SHA_COD = 'BB0D54134DFE72FE'
$BASE = [uint32]0x834660
$FW = Join-Path $PSScriptRoot '..\..\firmware-novo\prototipos\saidas\motor-leve\firmware.up'
$DIR = Join-Path $PSScriptRoot '..\..\firmware-novo\prototipos\leve'
function Off([uint32]$a) { return [uint32](([int64]$a - [int64]$BASE + 4294967296) % 4294967296) }
function LE32([uint32]$v) { return [byte[]](($v -band 0xFF), (($v -shr 8) -band 0xFF), (($v -shr 16) -band 0xFF), (($v -shr 24) -band 0xFF)) }
function Hex($d) { return (($d | ForEach-Object { ([byte]$_).ToString('X2') }) -join ' ') }
function Igual($x, $y) { return [Linq.Enumerable]::SequenceEqual([byte[]]$x, [byte[]]$y) }
function Zerado($d) { return (($d | Where-Object { $_ -ne 0 }).Count -eq 0) }
function Carregar($nome, $pref) { $f = Join-Path $DIR $nome; if (-not (Test-Path $f)) { throw "não achei $f. Nada foi enviado." }
  $s = (Get-FileHash $f -Algorithm SHA256).Hash; if (-not $s.StartsWith($pref)) { throw "$nome não é o esperado (SHA256 $s). Nada foi enviado." }; return , [IO.File]::ReadAllBytes($f) }
$imgT = Carregar 'trampolim.bin' $SHA_TRAMP; $imgC = Carregar 'twin_leve.bin' $SHA_COD
if ($imgT.Length -ne 8 -or [BitConverter]::ToUInt32($imgT, 4) -ne ($COD + 1)) { throw 'trampolim não aponta para o código. Nada foi enviado.' }
if ($COD + $imgC.Length -gt $AREA_FIM) { throw 'código grande demais para a sobra. Nada foi enviado.' }

function Permitido([uint32]$a, [byte[]]$d) {
  if ($d.Length -lt 1) { return $false }
  if ($a -eq $BYTE) { return ($d.Length -eq 1 -and ($d[0] -eq $B_ORIG -or $d[0] -eq $B_EMB)) }
  if ($a -ge $TRAMP -and ($a + $d.Length) -le ($TRAMP + $imgT.Length)) { $o = [int]($a - $TRAMP); return (Igual $d ([byte[]]$imgT[$o..($o + $d.Length - 1)])) }
  if ($a -ge $COD -and ($a + $d.Length) -le ($COD + $imgC.Length)) { $o = [int]($a - $COD); return (Igual $d ([byte[]]$imgC[$o..($o + $d.Length - 1)])) }
  if ($a -eq $CONT -and $d.Length -eq 4 -and @(0, 6) -contains $d[0] -and $d[1] -eq 0 -and $d[2] -eq 0 -and $d[3] -eq 0) { return $true }
  if ($a -ge $CONT -and ($a + $d.Length) -le ($CONT + $CONT_TAM)) { return (Zerado $d) }
  return $false
}
function Conteudo([uint32]$a, [byte[]]$d) { return [byte[]](@(4) + (LE32 (Off $a)) + @($d.Length, 0, 0) + $d) }
function Quadro([uint32]$a, [byte[]]$d) { $c = Conteudo $a $d; $s = 0; foreach ($b in $c) { $s = ($s + $b) -band 0xFF }; return [byte[]](@(0x00, 0x59, 0x22, ($c.Length -band 0xFF), ($c.Length -shr 8), 0) + $c + @((-bnot $s) -band 0xFF)) }
function Pedacos([uint32]$a, [byte[]]$d) { $r = @(); for ($o = 0; $o -lt $d.Length; $o += 64) { $k = [Math]::Min(64, $d.Length - $o); $r += , @([uint32]($a + $o), [byte[]]$d[$o..($o + $k - 1)]) }; return , $r }

if ($Acao -eq 'testar-travas') {
  $f = 0
  $casos = @(@($BYTE, [byte[]]@($B_ORIG), $true), @($BYTE, [byte[]]@($B_EMB), $true), @($BYTE, [byte[]]@(0xC5), $false), @($BYTE, [byte[]]@(0xBC, 0x80), $false),
    @($PONT, [byte[]](LE32 0x00C50001), $false), @($PONT, [byte[]]@(0x81), $false), @($TRAMP, [byte[]]$imgT, $true), @($TRAMP, [byte[]]@(0, 0, 0, 0), $false),
    @($COD, [byte[]]$imgC[0..63], $true), @([uint32]($COD + 64), [byte[]]$imgC[64..127], $true), @($COD, [byte[]]$imgC[1..64], $false), @([uint32]0x8358A8, (New-Object byte[] 4), $false),
    @([uint32]0x805DA8, (New-Object byte[] 4), $false), @($CONT, (New-Object byte[] 44), $true), @($CONT, [byte[]]@(1, 0, 0, 0), $false), @($CONT, [byte[]]@(6, 0, 0, 0), $true), @($CONT, [byte[]]@(3, 0, 0, 0), $false),
    @($CONT, [byte[]]@(0, 0, 0, 0), $true), @([uint32]($CONT + 4), [byte[]]@(6, 0, 0, 0), $false), @([uint32]($CONT + 42), (New-Object byte[] 4), $false), @([uint32]0x825F19, [byte[]]@($B_EMB), $false))
  foreach ($k in $casos) { $r = Permitido $k[0] $k[1]; if ($r -ne $k[2]) { $f++ }; "trava 0x{0:X} ({1} B): {2} (esperado {3})" -f $k[0], $k[1].Length, $r, $k[2] }
  if ($f) { throw "$f trava(s) erradas" }; 'TRAVAS OK'; return
}

if (-not (Test-Path $FW)) { throw "não achei $FW. Nada foi enviado." }
$shaFw = (Get-FileHash $FW -Algorithm SHA256).Hash; if (-not $shaFw.StartsWith($SHA_PATCH)) { throw "firmware.up do patch não é o esperado (SHA256 $shaFw). Nada foi enviado." }
$up = [IO.File]::ReadAllBytes($FW); if ([BitConverter]::ToUInt32($up, 0x49A60) -ne $ORIG) { throw 'o patch tem gancho na flash: não é o de RAM. Nada foi enviado.' }
$codEsp = New-Object byte[] $COD_TAM; [Array]::Copy($up, $COD_INI - 0xBFFF00, $codEsp, 0, $COD_TAM)

"Twin leve. Parte fria na flash: patch SHA256 $shaFw. Na RAM: trampolim 0x{0:X} (8 B), código 0x{1:X} ({2} B, SHA256 {3}...), estado 0x8358A8, contadores 0x{4:X}" -f $TRAMP, $COD, $imgC.Length, $SHA_COD, $CONT
"Quadros SysEx para LIGAR (0x22, mem 4), nesta ordem:"
foreach ($p in (Pedacos $COD $imgC)) { "  código 0x{0:X}: {1}" -f $p[0], (Hex (Quadro $p[0] $p[1])) }
"  trampolim 0x{0:X}: {1}" -f $TRAMP, (Hex (Quadro $TRAMP $imgT))
"  contadores = 0 (só se não estiverem zerados): " + (Hex (Quadro $CONT (New-Object byte[] $CONT_TAM)))
"  ponteiro (1 byte, 0x9E -> 0xBC): " + (Hex (Quadro $BYTE ([byte[]]@($B_EMB))))
"Quadros dos passos (4 B em 0x80BF00): " + ((0, 6 | ForEach-Object { "$_ = " + (Hex (Quadro $CONT ([byte[]]@($_, 0, 0, 0)))) }) -join ' | ')
"Quadro para DESLIGAR (1 byte, 0xBC -> 0x9E): " + (Hex (Quadro $BYTE ([byte[]]@($B_ORIG))))
if ($Acao -eq 'mostrar') { 'Nada foi enviado (ações: conferir | ler | ligar -Confirmar "LIGAR TWIN" | passo -Passo N | desligar).'; return }
if ($Acao -eq 'ligar' -and $Confirmar -ne 'LIGAR TWIN') { 'Nada foi enviado (falta -Confirmar "LIGAR TWIN").'; return }

$src = Get-Content (Join-Path $PSScriptRoot '..\cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
$extra = @'
  public int Cmd(byte type, byte[] content, int timeoutMs) { byte[] r = Xfer(Env(type, content), 0x00, timeoutMs); if (r == null || r.Length < 7) return -1; return r[6]; }
'@
$cs = $cs.Replace('  public void Dispose()', $extra + '  public void Dispose()'); Add-Type -TypeDefinition $cs
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw 'Pedal não encontrado. Nada foi enviado.' }
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function Ler([uint32]$a, [int]$n) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt $n; $o += 112) { $k = [Math]::Min(112, $n - $o); $d = $c.Read(4, (Off ([uint32]($a + $o))), $k); $ms.Write($d, 0, $d.Length) }; return $ms.ToArray() }
function Gravar([uint32]$a, [byte[]]$d) {
  if (-not (Permitido $a $d)) { throw ('escrita proibida em 0x{0:X} ({1} B)' -f $a, $d.Length) }
  $st = $c.Cmd(0x22, (Conteudo $a $d), 3000); if ($st -ne 0) { throw ('gravar 0x{0:X}: resposta {1} (sem resposta = pedal travou ou resetou)' -f $a, $st) }
}
function Ponteiro { return [BitConverter]::ToUInt32((Ler $PONT 4), 0) }
function Carregado { return ((Igual (Ler $TRAMP 8) $imgT) -and (Igual (Ler $COD $imgC.Length) $imgC)) }
function Contadores {
  $d = Ler $CONT $CONT_TAM; $v = 0..10 | ForEach-Object { [BitConverter]::ToUInt32($d, 4 * $_) }
  $media = if ($v[2]) { [Math]::Round($v[4] / $v[2]) } else { 0 }
  "Passo atual {0}; chamadas do nó {1}" -f $v[0], $v[1]
  "Motor no áudio: início {5} µs (bloco à parte, em silêncio); {0} blocos; µs por bloco: último {1}, média {2}, menor {6}, maior {3}; acima de 2.000: {7} (bloco = 2.667 µs){4}" -f $v[2], $v[6], $media, $v[3], $(if ($v[5]) { "; FUSÍVEL DISPAROU com $($v[5]) µs (voltou ao som de fábrica)" } else { '' }), $v[7], $v[8], $v[9]
}
try {
  switch ($Acao) {
    'conferir' {
      $p1 = Ponteiro; $p2 = Ponteiro
      "Ponteiro: 0x{0:X8} / 0x{1:X8} ({2})" -f $p1, $p2, $(if ($p1 -eq $ORIG) { 'amp de fábrica' } elseif ($p1 -eq $EMB_PONT) { 'TWIN NA RAM LIGADO' } else { 'outro valor' })
      $a = Ler $COD_INI $COD_TAM; $b = Ler $COD_INI $COD_TAM; "Motor na flash (2 leituras) = patch: {0}" -f ((Igual $a $codEsp) -and (Igual $b $codEsp))
      "Trampolim + código na RAM: {0}" -f $(if (Carregado) { 'carregados' } else { 'não carregados' })
      Contadores
    }
    'ler' { Contadores }
    'ligar' {
      $p1 = Ponteiro; $p2 = Ponteiro; if ($p1 -ne $ORIG -or $p2 -ne $ORIG) { throw ('ponteiro = 0x{0:X8} / 0x{1:X8}, esperado 0x{2:X8} (medidor ligado?). Nada foi enviado.' -f $p1, $p2, $ORIG) }
      $a = Ler $COD_INI $COD_TAM; $b = Ler $COD_INI $COD_TAM; if (-not ((Igual $a $codEsp) -and (Igual $b $codEsp))) { throw 'o motor na flash não é o do patch. Nada foi enviado.' }
      $t1 = Ler $TRAMP 8; $t2 = Ler $TRAMP 8; if (-not (Igual $t1 $t2) -or (-not (Zerado $t1) -and -not (Igual $t1 $imgT))) { throw 'área do trampolim não está livre. Nada foi enviado.' }
      $r1 = Ler $AREA ($AREA_FIM - $AREA); $r2 = Ler $AREA ($AREA_FIM - $AREA)
      if (-not (Igual $r1 $r2)) { throw 'a sobra 0x8358A4-0x835FFF mudou entre 2 leituras: não está livre. Nada foi enviado.' }
      $codNa = [byte[]]$r1[($COD - $AREA)..($COD - $AREA + $imgC.Length - 1)]; $resto = [byte[]]$r1[($COD - $AREA + $imgC.Length)..($r1.Length - 1)]
      if (-not (Zerado $resto) -or (-not (Zerado $codNa) -and -not (Igual $codNa $imgC))) { throw 'a sobra 0x8358A4-0x835FFF não está zerada. Nada foi enviado.' }
      'Conferido 2x: ponteiro original, motor na flash, áreas do trampolim e da sobra livres.'
      if (-not (Igual $codNa $imgC)) { foreach ($p in (Pedacos $COD $imgC)) { Gravar $p[0] $p[1] } }
      if (-not (Igual $t1 $imgT)) { Gravar $TRAMP $imgT }
      if (-not ((Carregado) -and (Carregado))) { throw 'releitura do código/trampolim diferente. Ponteiro NÃO foi trocado.' }
      'Código e trampolim na RAM conferidos (2 releituras = arquivos).'
      $k1 = Ler $CONT $CONT_TAM; if (-not (Zerado $k1)) { Gravar $CONT (New-Object byte[] $CONT_TAM) }
      $k1 = Ler $CONT $CONT_TAM; $k2 = Ler $CONT $CONT_TAM; if (-not ((Zerado $k1) -and (Zerado $k2))) { throw 'contadores não zeraram. Ponteiro NÃO foi trocado.' }
      'Contadores zerados (2 leituras). Trocando 1 byte do ponteiro: ' + (Hex (Quadro $BYTE ([byte[]]@($B_EMB))))
      Gravar $BYTE ([byte[]]@($B_EMB)); $v1 = Ponteiro; $v2 = Ponteiro
      "Ponteiro agora: 0x{0:X8} / 0x{1:X8}" -f $v1, $v2
      if ($v1 -ne $EMB_PONT -or $v2 -ne $EMB_PONT) { throw 'o ponteiro não ficou no trampolim: rode "desligar" ou desligue o pedal.' }
      Start-Sleep -Milliseconds 1000; Contadores
      'LIGADO NO PASSO 0 (som de fábrica; chamadas ~375/s). Twin no áudio: -Acao passo -Passo 6; voltar ao som de fábrica: -Passo 0.'
    }
    'passo' {
      $p1 = Ponteiro; $p2 = Ponteiro; if ($p1 -ne $EMB_PONT -or $p2 -ne $EMB_PONT) { throw ('ponteiro = 0x{0:X8}: não está ligado (o pedal reiniciou?). Nada foi enviado.' -f $p1) }
      if (-not (Carregado)) { throw 'código na RAM não confere. Nada foi enviado.' }
      $q = [byte[]]@($Passo, 0, 0, 0); 'Enviando passo {0}: {1}' -f $Passo, (Hex (Quadro $CONT $q)); Gravar $CONT $q
      Start-Sleep -Milliseconds 500; Contadores; Start-Sleep -Milliseconds 1000; Contadores
    }
    'desligar' {
      $p1 = Ponteiro; if ($p1 -eq $ORIG) { 'Ponteiro já está no original (amp de fábrica). Nada foi enviado.'; Contadores; return }
      if ($p1 -ne $EMB_PONT) { throw ('ponteiro = 0x{0:X8}, não é o do trampolim. Nada foi enviado; desligue o pedal para voltar.' -f $p1) }
      'Enviando: ' + (Hex (Quadro $BYTE ([byte[]]@($B_ORIG)))); Gravar $BYTE ([byte[]]@($B_ORIG)); $v1 = Ponteiro; $v2 = Ponteiro
      "Ponteiro agora: 0x{0:X8} / 0x{1:X8}: {2}" -f $v1, $v2, $(if ($v1 -eq $ORIG -and $v2 -eq $ORIG) { 'AMP DE FÁBRICA' } else { 'NÃO VOLTOU: desligue o pedal' })
      Contadores
    }
  }
} finally { $c.Dispose() }
