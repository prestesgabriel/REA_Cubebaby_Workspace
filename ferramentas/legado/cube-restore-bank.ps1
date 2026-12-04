# Restaura o banco de presets A/B/C (48 B) a partir de um arquivo, pelo mesmo caminho do Studio validado no pedal
# (SysEx 0x22, mem 5, endereço 0 = grava na RAM e salva um registro novo no setor 0x72000).
# Padrão: SÓ MOSTRA (não abre a porta). Para gravar: -Send -Confirm "GRAVAR presets" (só com OK de Gabriel).
# Depois: relê o banco 2x (mem 5) e confere o último registro do setor 0x72000 (mem 0), 2x.
param([Parameter(Mandatory = $true)][string]$File, [switch]$Send, [string]$Confirm = '', [string]$Match = 'USB-Midi')
$ErrorActionPreference = 'Stop'
$bank = [IO.File]::ReadAllBytes($File)
if ($bank.Length -ne 48) { throw "o arquivo precisa ter 48 B (tem $($bank.Length)). Nada foi enviado." }
$LIM = @(8, 7, 15, 15, 127, 127, 31, 118, 15, 8, 1, 1, 1)
for ($p = 0; $p -lt 3; $p++) { for ($k = 0; $k -lt 13; $k++) { if ($bank[$p * 16 + $k] -gt $LIM[$k]) { throw ("preset {0} campo {1} = {2} fora do limite {3}. Nada foi enviado." -f 'ABC'[$p], $k, $bank[$p * 16 + $k], $LIM[$k]) } } }
"Banco a gravar:"; for ($p = 0; $p -lt 3; $p++) { "  {0}: {1}" -f 'ABC'[$p], (($bank[($p * 16)..($p * 16 + 12)]) -join ',') }
if (-not $Send) { "Modo só mostrar: nada foi enviado. Para gravar: -Send -Confirm 'GRAVAR presets'"; return }
if ($Confirm -ne 'GRAVAR presets') { throw "confirmação ausente ou errada (precisa ser exatamente 'GRAVAR presets'). Nada foi enviado." }
$src = Get-Content (Join-Path $PSScriptRoot '..\cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
$extra = @'
  public int Cmd(byte type, byte[] content, int timeoutMs) { byte[] r = Xfer(Env(type, content), 0x00, timeoutMs); if (r == null || r.Length < 7) return -1; return r[6]; }
'@
$cs = $cs.Replace('  public void Dispose()', $extra + '  public void Dispose()'); Add-Type -TypeDefinition $cs
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw "Pedal não encontrado. Nada foi enviado." }
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function Igual($x, $y) { return [Linq.Enumerable]::SequenceEqual([byte[]]$x, [byte[]]$y) }
try {
  $antes = $c.Read(5, 0, 48); $dir = Join-Path $PSScriptRoot ('..\..\backup\gravacoes\' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '_presets'); New-Item -ItemType Directory -Force $dir | Out-Null
  [IO.File]::WriteAllBytes((Join-Path $dir 'antes.bin'), $antes); "Banco atual salvo em $dir\antes.bin"
  if (Igual $antes $bank) { "O banco já está igual ao arquivo. Nada foi gravado."; return }
  $st = $c.Cmd(0x22, [byte[]](@(5, 0, 0, 0, 0, 48, 0, 0) + $bank), 5000); if ($st -ne 0) { throw "o pedal respondeu $st ao gravar" }
  Start-Sleep -Milliseconds 500
  $r1 = $c.Read(5, 0, 48); $r2 = $c.Read(5, 0, 48)
  $log1 = New-Object IO.MemoryStream; for ($o = 0; $o -lt 4096; $o += 112) { $d = $c.Read(0, [uint32](0x72000 + $o), [Math]::Min(112, 4096 - $o)); $log1.Write($d, 0, $d.Length) }; $log = $log1.ToArray()
  $ult = -1; for ($i = 63; $i -ge 0; $i--) { if ([BitConverter]::ToUInt32($log, $i * 64 + 0x3C) -eq 0x12345678) { $ult = $i; break } }
  $reg = if ($ult -ge 0) { $log[($ult * 64)..($ult * 64 + 47)] } else { @() }
  if ((Igual $r1 $bank) -and (Igual $r2 $bank) -and $ult -ge 0 -and (Igual $reg $bank)) { "PRESETS GRAVADOS E CONFERIDOS: RAM 2x = arquivo; registro $ult do setor 0x72000 = arquivo." }
  else { throw "a conferência NÃO bateu (RAM: $(Igual $r1 $bank)/$(Igual $r2 $bank); registro $ult). Restaure com $dir\antes.bin" }
} finally { $c.Dispose() }
