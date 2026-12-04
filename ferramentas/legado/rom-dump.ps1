# Dump SOMENTE LEITURA da ROM do chip via SysEx 0x23 memoria 4 (deslocamento = endereco - 0x834660).
# Le cada bloco de 64 KB DUAS vezes e compara (SHA256). Para no primeiro problema (erros, travamento, leituras diferentes).
param([int]$FirstBlock = 0, [int]$LastBlock = 3)
$ErrorActionPreference = 'Stop'
$ferramentas = Split-Path $PSScriptRoot -Parent
$root = Split-Path $ferramentas -Parent
$out = Join-Path $root 'backup\rom'; New-Item -ItemType Directory -Force $out | Out-Null
$log = Join-Path $out 'rom-dump-log.txt'
for ($b = $FirstBlock; $b -le $LastBlock; $b++) {
  $addr = [int64]$b * 0x10000
  $off = [uint32](($addr - 0x834660 + 0x100000000) % 0x100000000)
  $hashes = @()
  foreach ($pass in 1, 2) {
    $res = & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $ferramentas 'cube-dump.ps1') -Mem 4 -Start $off -End ($off + 0x10000) -OutDir $out 2>&1 | ForEach-Object { "$_" }
    $done = $res | Where-Object { $_ -match 'Concluido' } | Select-Object -Last 1
    if (-not $done -or ($res -match 'PAROU') -or ($done -notmatch 'erros: 0 ')) { $msg = "PAROU no bloco 0x{0:x6} passada {1}: {2}" -f $addr, $pass, (($res | Select-Object -Last 3) -join ' | '); Add-Content $log $msg; $msg; exit 1 }
    $file = ($done -replace '.*arquivo: (.*\.bin).*', '$1').Trim()
    $final = Join-Path $out ("rom_0x{0:x6}_passada{1}.bin" -f $addr, $pass)
    Move-Item $file $final -Force; Remove-Item (Split-Path $file -Parent) -Recurse -Force
    $hashes += (Get-FileHash $final).Hash
  }
  $ok = $hashes[0] -eq $hashes[1]
  $msg = "bloco 0x{0:x6}-0x{1:x6}: passada1 {2} passada2 {3} => {4}" -f $addr, ($addr + 0x10000), $hashes[0].Substring(0, 12), $hashes[1].Substring(0, 12), $(if ($ok) { 'IGUAIS' } else { 'DIFERENTES' })
  Add-Content $log $msg; $msg
  if (-not $ok) { "PAROU: leituras diferentes no bloco 0x{0:x6}" -f $addr; exit 2 }
}
"grupo concluido (blocos $FirstBlock a $LastBlock)"
