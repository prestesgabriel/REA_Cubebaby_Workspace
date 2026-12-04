# Sonda de escrita na RAM candidata 0x8358A4-0x835FFF (L9). Só RAM (desligar o pedal desfaz). Usar só com OK de Gabriel na hora.
# Travas: escreve SÓ 4 bytes em 0x8358A4, 0x835C50 e 0x835FFC, e SÓ o padrão 55 AA 5A A5 ou zeros; antes confere (2 leituras)
# que a faixa inteira está zerada; depois de cada escrita lê 2x; no fim devolve os zeros e confere (2 leituras) a faixa inteira.
# Sem -Confirmar "SONDAR RAM" só mostra o plano e os quadros SysEx (nada é enviado). Opcode 0x22 mem 4 = o das escritas já validadas.
param([string]$Confirmar = '', [string]$Match = 'USB-Midi')
$ErrorActionPreference = 'Stop'
$src = Get-Content (Join-Path $PSScriptRoot '..\cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
$extra = @'
  public int Cmd(byte type, byte[] content, int timeoutMs) { byte[] r = Xfer(Env(type, content), 0x00, timeoutMs); if (r == null || r.Length < 7) return -1; return r[6]; }
'@
$cs = $cs.Replace('  public void Dispose()', $extra + '  public void Dispose()'); Add-Type -TypeDefinition $cs
$BASE = [uint32]0x834660; $INI = [uint32]0x8358A4; $FIM = [uint32]0x836000
$PONTOS = @([uint32]0x8358A4, [uint32]0x835C50, [uint32]0x835FFC)
$PADRAO = [byte[]](0x55, 0xAA, 0x5A, 0xA5); $ZERO = [byte[]](0, 0, 0, 0)
function Off([uint32]$a) { return [uint32](([int64]$a - [int64]$BASE + 4294967296) % 4294967296) }
function LE32([uint32]$v) { return [byte[]](($v -band 0xFF), (($v -shr 8) -band 0xFF), (($v -shr 16) -band 0xFF), (($v -shr 24) -band 0xFF)) }
function Hex($d) { return (($d | ForEach-Object { $_.ToString('X2') }) -join ' ') }
function Permitido([uint32]$a, [byte[]]$d) {
  if ($PONTOS -notcontains $a -or $d.Length -ne 4) { return $false }
  return ([Linq.Enumerable]::SequenceEqual($d, $PADRAO) -or [Linq.Enumerable]::SequenceEqual($d, $ZERO))
}
"Plano: conferir 0x{0:X}-0x{1:X} zerada (2 leituras); em cada ponto: escrever {2}, ler 2x, escrever zeros, ler 2x; no fim conferir a faixa zerada (2 leituras)." -f $INI, ($FIM - 1), (Hex $PADRAO)
foreach ($a in $PONTOS) { "  ponto 0x{0:X} = mem 4 desl. 0x{1:X}" -f $a, (Off $a) }
if ($Confirmar -ne 'SONDAR RAM') { 'Nada foi enviado (falta -Confirmar "SONDAR RAM").'; return }
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw 'Pedal não encontrado. Nada foi enviado.' }
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function Ler([uint32]$a, [int]$n) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt $n; $o += 112) { $k = [Math]::Min(112, $n - $o); $d = $c.Read(4, (Off ([uint32]($a + $o))), $k); $ms.Write($d, 0, $d.Length) }; return $ms.ToArray() }
function Gravar([uint32]$a, [byte[]]$d) {
  if (-not (Permitido $a $d)) { throw ('escrita proibida em 0x{0:X}' -f $a) }
  $st = $c.Cmd(0x22, [byte[]](@(4) + (LE32 (Off $a)) + @(4, 0, 0) + $d), 3000); if ($st -ne 0) { throw ('gravar 0x{0:X}: resposta {1}' -f $a, $st) }
}
function Zerada([byte[]]$d) { return (($d | Where-Object { $_ -ne 0 }).Count -eq 0) }
try {
  $f1 = Ler $INI ($FIM - $INI); $f2 = Ler $INI ($FIM - $INI)
  if (-not (Zerada $f1) -or -not (Zerada $f2)) { throw 'a faixa não está zerada: nada foi escrito' }
  'Antes: faixa zerada nas 2 leituras ({0} B).' -f $f1.Length
  foreach ($a in $PONTOS) {
    Gravar $a $PADRAO; $r1 = Ler $a 4; $r2 = Ler $a 4
    Gravar $a $ZERO; $z1 = Ler $a 4; $z2 = Ler $a 4
    'Ponto 0x{0:X}: escrito {1} -> lido {2} / {3}; zeros -> lido {4} / {5}' -f $a, (Hex $PADRAO), (Hex $r1), (Hex $r2), (Hex $z1), (Hex $z2)
  }
  $g1 = Ler $INI ($FIM - $INI); $g2 = Ler $INI ($FIM - $INI)
  'Depois: faixa zerada nas 2 leituras = {0}' -f ((Zerada $g1) -and (Zerada $g2))
} finally { $c.Dispose() }
