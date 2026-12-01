# So para teste offline: gera, com a implementacao PowerShell do envelope (a mesma do cube-write-sector.ps1,
# usada no pedal na fase 4), os quadros apagar+gravar de um setor e grava um quadro por linha em hexadecimal.
# NAO abre porta MIDI.
param([ValidateSet('amp', 'ir')][string]$Kind, [int]$N, [string]$File, [string]$Out)
$addr = [uint32]$(if ($Kind -eq 'amp') { 0x60000 + $N * 0x1000 } else { 0x69000 + $N * 0x1000 })
$data = [IO.File]::ReadAllBytes($File)
function LE32([uint32]$v) { return [byte[]](($v -band 0xFF), (($v -shr 8) -band 0xFF), (($v -shr 16) -band 0xFF), (($v -shr 24) -band 0xFF)) }
function Enc7PS([byte[]]$s) {
  $o = New-Object System.Collections.Generic.List[byte]; $acc = 0; $bits = 0
  foreach ($b in $s) { $acc = $acc -bor ([int]$b -shl $bits); $bits += 8; while ($bits -ge 7) { $o.Add([byte]($acc -band 0x7F)); $acc = $acc -shr 7; $bits -= 7 } }
  if ($bits -gt 0) { $o.Add([byte]($acc -band 0x7F)) }
  return $o.ToArray()
}
function FramePS([byte]$type, [byte[]]$c) {
  $sum = 0; foreach ($b in $c) { $sum = ($sum + $b) -band 0xFF }
  $p = [byte[]](@(0x00, 0x59, $type, ($c.Length -band 0xFF), (($c.Length -shr 8) -band 0xFF), (($c.Length -shr 16) -band 0xFF)) + $c + @((-bnot $sum) -band 0xFF))
  return [byte[]](@(0xF0) + (Enc7PS $p) + @(0xF7))
}
$lines = New-Object System.Collections.Generic.List[string]
$lines.Add((FramePS 0x21 ([byte[]](@(0) + (LE32 $addr))) | ForEach-Object { $_.ToString('x2') }) -join ' ')
for ($o = 0; $o -lt 4096; $o += 64) {
  $a = [uint32]($addr + $o)
  $c = [byte[]](@(0) + (LE32 $a) + @(64, 0, 0) + $data[$o..($o + 63)])
  $lines.Add((FramePS 0x22 $c | ForEach-Object { $_.ToString('x2') }) -join ' ')
}
[IO.File]::WriteAllLines($Out, $lines)
