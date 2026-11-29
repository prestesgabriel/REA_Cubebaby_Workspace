# Medidor de CPU na RAM do Cube Baby (só RAM; desligar o pedal desfaz). Usar só com OK de Gabriel e ele perto do pedal.
# Ações: gravar | ligar amp|efeitos | desligar amp|efeitos | ler
# Travas: escreve SÓ em 0x83A000-0x83A11F (código + dados do medidor) e nos ponteiros 0x825ED8 (amp) / 0x825F18 (efeitos),
# e os ponteiros só podem receber o valor original (0x00809E81 / 0x00809E71) ou o do medidor (0x0083A001 / 0x0083A041).
param([ValidateSet('sondar', 'gravar', 'ligar', 'desligar', 'ler', 'tudo-on', 'tudo-volta')][string]$Acao, [ValidateSet('amp', 'efeitos', '')][string]$No = '', [string]$Match = 'USB-Midi')
# 2026-11-28: 0x818500 é usada pelos buffers dos efeitos quando ligados (sobrescreveu o medidor). Área final: 0x80BD00 (sobra zerada do fim do código RAM1, 0 referências no .up/ROM/RAM). Antes: 0x83A000 não é RAM (lê zero, ignora escrita). Área nova: 0x818500-0x81861F (dentro de 0x8184C4-0x819308, zerada e parada nas 2 leituras).
$MB = [uint32]0x80BD00; $ARQ = 'C:\Users\prest\tools\rea_work\var\medidor4_0x80BD00.bin'
$ErrorActionPreference = 'Stop'
$src = Get-Content (Join-Path $PSScriptRoot 'cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
$extra = @'
  public int Cmd(byte type, byte[] content, int timeoutMs) { byte[] r = Xfer(Env(type, content), 0x00, timeoutMs); if (r == null || r.Length < 7) return -1; return r[6]; }
'@
$cs = $cs.Replace('  public void Dispose()', $extra + '  public void Dispose()'); Add-Type -TypeDefinition $cs
$BASE = [uint32]0x834660
function Off([uint32]$a) { return [uint32](([int64]$a - [int64]$BASE + 4294967296) % 4294967296) }
function LE32([uint32]$v) { return [byte[]](($v -band 0xFF), (($v -shr 8) -band 0xFF), (($v -shr 16) -band 0xFF), (($v -shr 24) -band 0xFF)) }
$PONT = @{ amp = @{ end = [uint32]0x825ED8; orig = [uint32]0x00809E81; med = [uint32]0x0080BD01 }; efeitos = @{ end = [uint32]0x825F18; orig = [uint32]0x00809E71; med = [uint32]0x0080BD41 } }
function Permitido([uint32]$a, [byte[]]$d) {
  if ($a -ge $MB -and ($a + $d.Length) -le ($MB + 0x120)) { return $true }
  # campos do LIVE (0x80CB74 + 0..12), 1 byte, dentro do limite (mesma trava do protocolo.js, já validada no pedal)
  $LIM = @(8, 7, 15, 15, 127, 127, 31, 118, 15, 8, 1, 1, 1)
  if ($a -ge 0x80CB74 -and $a -le 0x80CB80 -and $d.Length -eq 1 -and $d[0] -le $LIM[$a - 0x80CB74]) { return $true }
  foreach ($p in $PONT.Values) { if ($a -eq $p.end -and $d.Length -eq 4) { $v = [BitConverter]::ToUInt32($d, 0); if ($v -eq $p.orig -or $v -eq $p.med) { return $true } } }
  return $false
}
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw "Pedal não encontrado. Nada foi enviado." }
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function Ler([uint32]$a, [int]$n) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt $n; $o += 112) { $k = [Math]::Min(112, $n - $o); $d = $c.Read(4, (Off ([uint32]($a + $o))), $k); $ms.Write($d, 0, $d.Length) }; return $ms.ToArray() }
function Gravar([uint32]$a, [byte[]]$d) {
  if (-not (Permitido $a $d)) { throw ("escrita proibida em 0x{0:X} ({1} B)" -f $a, $d.Length) }
  for ($o = 0; $o -lt $d.Length; $o += 64) { $k = [Math]::Min(64, $d.Length - $o); $cont = [byte[]](@(4) + (LE32 (Off ([uint32]($a + $o)))) + @($k, 0, 0) + $d[$o..($o + $k - 1)]); $st = $c.Cmd(0x22, $cont, 3000); if ($st -ne 0) { throw ("gravar 0x{0:X}: resposta {1}" -f ($a + $o), $st) } }
}
function Igual($x, $y) { return [Linq.Enumerable]::SequenceEqual([byte[]]$x, [byte[]]$y) }
try {
  switch ($Acao) {
    'sondar' { $a = [uint32]($MB + 0x110); $z = Ler $a 4; if (($z | ? { $_ -ne 0 }).Count) { throw 'área não está zerada' }; Gravar $a ([byte[]](0x55,0xAA,0x5A,0xA5)); $r1 = Ler $a 4; $r2 = Ler $a 4; Gravar $a ([byte[]](0,0,0,0)); $r3 = Ler $a 4; 'teste em 0x{0:X}: gravado 55 AA 5A A5 -> lido {1} / {2}; devolvido 00 -> lido {3}' -f $a, (($r1|%{$_.ToString('x2')}) -join ' '), (($r2|%{$_.ToString('x2')}) -join ' '), (($r3|%{$_.ToString('x2')}) -join ' ') }
    'tudo-on' { $ant = Ler 0x80CB74 13; [IO.File]::WriteAllBytes('C:\Users\prest\tools\rea_work\var\live_antes.bin', $ant); 'LIVE antes: ' + (($ant | % { $_ }) -join ',')
      foreach ($kv in @(@(12, 1), @(11, 1), @(10, 1), @(9, 1), @(3, 8), @(7, 40), @(8, 3))) { Gravar ([uint32](0x80CB74 + $kv[0])) ([byte[]]@($kv[1])) }
      Start-Sleep -Milliseconds 300; 'LIVE agora: ' + ((Ler 0x80CB74 13) -join ',') }
    'tudo-volta' { $ant = [IO.File]::ReadAllBytes('C:\Users\prest\tools\rea_work\var\live_antes.bin'); foreach ($k in 3, 7, 8, 9, 10, 11, 12) { Gravar ([uint32](0x80CB74 + $k)) ([byte[]]@($ant[$k])) }
      Start-Sleep -Milliseconds 300; 'LIVE de volta: ' + ((Ler 0x80CB74 13) -join ',') + '  (esperado ' + ($ant -join ',') + ')' }
    'gravar' {
      $img = [IO.File]::ReadAllBytes($ARQ); $novo = New-Object byte[] 0x120; [Array]::Copy($img, $novo, $img.Length)
      $antes1 = Ler $MB 0x120; $antes2 = Ler $MB 0x120
      if (-not (Igual $antes1 $antes2)) { throw "a área do medidor mudou entre 2 leituras: não está livre. Nada gravado." }
      if (($antes1 | Where-Object { $_ -ne 0 }).Count -gt 0 -and -not (Igual $antes1 $novo)) { throw "a área do medidor não está zerada. Nada gravado." }
      Gravar $MB $novo; $d1 = Ler $MB 0x120; $d2 = Ler $MB 0x120
      if ((Igual $d1 $novo) -and (Igual $d2 $novo)) { "MEDIDOR GRAVADO E CONFERIDO (2 releituras = arquivo, 0x120 B)" } else { throw "releitura diferente" }
    }
    'ligar' { $p = $PONT[$No]; $v = [BitConverter]::ToUInt32((Ler $p.end 4), 0); if ($v -ne $p.orig) { throw ("ponteiro {0} = 0x{1:X8}, esperado 0x{2:X8}. Nada feito." -f $No, $v, $p.orig) }
      $cod = Ler $MB 0xA8; $img = [IO.File]::ReadAllBytes($ARQ); if (-not (Igual $cod $img[0..0xA7])) { throw "código do medidor não confere na RAM. Nada feito." }
      Gravar $p.end (LE32 $p.med); $v2 = [BitConverter]::ToUInt32((Ler $p.end 4), 0); "ponteiro {0}: 0x{1:X8} (medidor ligado)" -f $No, $v2 }
    'desligar' { $p = $PONT[$No]; Gravar $p.end (LE32 $p.orig); $v1 = [BitConverter]::ToUInt32((Ler $p.end 4), 0); $v2 = [BitConverter]::ToUInt32((Ler $p.end 4), 0); "ponteiro {0}: 0x{1:X8} / 0x{2:X8} (original = 0x{3:X8})" -f $No, $v1, $v2, $p.orig }
    'ler' { $d = Ler ([uint32]($MB + 0x100)) 0x20; foreach ($k in 0, 1) { $b = $k * 16; "{0}: soma {1} µs, chamadas {2}, maior {3} µs, último t {4}" -f @('amp', 'efeitos')[$k], [BitConverter]::ToUInt32($d, $b), [BitConverter]::ToUInt32($d, $b + 4), [BitConverter]::ToUInt32($d, $b + 8), [BitConverter]::ToUInt32($d, $b + 12) } }
  }
} finally { $c.Dispose() }
