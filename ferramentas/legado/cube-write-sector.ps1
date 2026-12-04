# Gravador de UM setor de dados (amp 0-8 ou IR 0-7) do Cube Baby por SysEx.
# PADRAO = SO MOSTRAR: monta e confere os quadros offline; NAO abre a porta MIDI e NAO envia nada.
# Para gravar de verdade e preciso -Send E -Confirm "GRAVAR amp 7" (texto exato), com OK de Gabriel.
#
# Formato (VERIFICADO nas instrucoes do tratador sysex_tratador 0xC49CB8):
#   apagar 0x21: conteudo = mem(1)=0 + endereco(4 LE); so mem 0 e endereco >= 0x60000; apaga 4 KB
#   gravar 0x22: conteudo = mem(1)=0 + endereco(4 LE) + tamanho(3 LE) + dados; so endereco >= 0x60000
#   resposta: ACK fixo 00 59 00 01 00 00 00 FF (NAO confirma a gravacao) => sempre reler 2x e comparar.
#
# Fluxo com -Send: le o setor atual 2x (iguais) e salva como backup; apaga; grava em blocos de 64 B;
# rele 2x; so da OK se as duas releituras forem iguais ao arquivo novo. Em falha, mostra como restaurar.
param(
  [ValidateSet('amp', 'ir')][string]$Kind,
  [int]$N,
  [string]$File,
  [switch]$Send,
  [string]$Confirm = '',
  [string]$Match = 'USB-Midi',
  [int]$Chunk = 64
)
$ErrorActionPreference = 'Stop'

# ---------- limites de seguranca ----------
if (-not $Kind -or -not $File) { throw "uso: -Kind amp|ir -N <n> -File <setor_4096B.bin> [-Send -Confirm 'GRAVAR amp 7']" }
if ($Kind -eq 'amp' -and ($N -lt 0 -or $N -gt 8)) { throw "amp deve ser 0-8" }
if ($Kind -eq 'ir' -and ($N -lt 0 -or $N -gt 7)) { throw "ir deve ser 0-7" }
$addr = [uint32]$(if ($Kind -eq 'amp') { 0x60000 + $N * 0x1000 } else { 0x69000 + $N * 0x1000 })
if ($addr -lt 0x60000 -or ($addr + 0x1000) -gt 0x71000) { throw "endereco fora das areas de amp/IR" }
$data = [IO.File]::ReadAllBytes((Resolve-Path $File))
if ($data.Length -ne 4096) { throw "o setor deve ter exatamente 4096 B (tem $($data.Length))" }
if ($Chunk -lt 16 -or $Chunk -gt 64 -or ($Chunk % 16) -ne 0) { throw "bloco deve ser 16, 32, 48 ou 64" }

# ---------- classe MIDI (mesma do cube-read.ps1) + metodos de apagar/gravar ----------
$src = Get-Content (Join-Path $PSScriptRoot '..\cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
$extra = @'
  public static byte[] Frame(byte type, byte[] content) { return Env(type, content); }
  // envia e espera a resposta tipo 0x00; devolve o byte de estado (0 = aceito) ou -1 sem resposta
  public int Cmd(byte type, byte[] content, int timeoutMs) { byte[] r = Xfer(Env(type, content), 0x00, timeoutMs); if (r == null || r.Length < 7) return -1; return r[6]; }
'@
$cs = $cs.Replace('  public void Dispose()', $extra + '  public void Dispose()')
Add-Type -TypeDefinition $cs

function LE32([uint32]$v) { return [byte[]](($v -band 0xFF), (($v -shr 8) -band 0xFF), (($v -shr 16) -band 0xFF), (($v -shr 24) -band 0xFF)) }
function EraseContent { return [byte[]](@(0) + (LE32 $addr)) }
function WriteContent([int]$off, [int]$len) {
  $a = [uint32]($addr + $off)
  return [byte[]](@(0) + (LE32 $a) + @(($len -band 0xFF), (($len -shr 8) -band 0xFF), 0) + $data[$off..($off + $len - 1)])
}

# ---------- 2a implementacao, independente, do envelope (para conferir os quadros) ----------
function Enc7PS([byte[]]$s) {
  $out = New-Object System.Collections.Generic.List[byte]; $acc = 0; $bits = 0
  foreach ($b in $s) { $acc = $acc -bor ([int]$b -shl $bits); $bits += 8; while ($bits -ge 7) { $out.Add([byte]($acc -band 0x7F)); $acc = $acc -shr 7; $bits -= 7 } }
  if ($bits -gt 0) { $out.Add([byte]($acc -band 0x7F)) }
  return $out.ToArray()
}
function FramePS([byte]$type, [byte[]]$c) {
  $sum = 0; foreach ($b in $c) { $sum = ($sum + $b) -band 0xFF }
  $p = [byte[]](@(0x00, 0x59, $type, ($c.Length -band 0xFF), (($c.Length -shr 8) -band 0xFF), (($c.Length -shr 16) -band 0xFF)) + $c + @((-bnot $sum) -band 0xFF))
  return [byte[]](@(0xF0) + (Enc7PS $p) + @(0xF7))
}
function Hex([byte[]]$b, [int]$max = 40) { $t = ($b | Select-Object -First $max | ForEach-Object { $_.ToString('x2') }) -join ' '; if ($b.Length -gt $max) { $t += ' ...' }; return $t }

# ---------- montagem e conferencia offline ----------
$frames = New-Object System.Collections.Generic.List[object]
$frames.Add(@{ Type = 0x21; Content = (EraseContent); Desc = ("apagar setor 0x{0:x5}" -f $addr) })
for ($o = 0; $o -lt 4096; $o += $Chunk) { $frames.Add(@{ Type = 0x22; Content = (WriteContent $o $Chunk); Desc = ("gravar 0x{0:x5} ({1} B)" -f ($addr + $o), $Chunk) }) }

$rebuilt = New-Object byte[] 4096; $mismatch = 0
foreach ($f in $frames) {
  $a = [CubeRO]::Frame([byte]$f.Type, [byte[]]$f.Content); $b = FramePS ([byte]$f.Type) ([byte[]]$f.Content)
  if ((Hex $a 9999) -ne (Hex $b 9999)) { $mismatch++ }
  $dec = [CubeRO]::Dec7($a, 1, $a.Length - 2)
  $len = [int]$dec[3] -bor ([int]$dec[4] -shl 8) -bor ([int]$dec[5] -shl 16); $sum = 0; for ($i = 6; $i -lt 6 + $len; $i++) { $sum = ($sum + $dec[$i]) -band 0xFF }
  if ($dec[0] -ne 0 -or $dec[1] -ne 0x59 -or $dec[2] -ne $f.Type -or $dec[6 + $len] -ne ((-bnot $sum) -band 0xFF) -or $dec[6] -ne 0) { throw "quadro invalido: $($f.Desc)" }
  $fa = [uint32]([int64]$dec[7] -bor ([int64]$dec[8] -shl 8) -bor ([int64]$dec[9] -shl 16) -bor ([int64]$dec[10] -shl 24))
  if ($fa -lt 0x60000 -or $fa -gt 0x7FFFF) { throw "endereco proibido no quadro: $($f.Desc)" }
  if ($f.Type -eq 0x22) { $wl = [int]$dec[11] -bor ([int]$dec[12] -shl 8); [Array]::Copy($dec, 14, $rebuilt, $fa - $addr, $wl) }
}
$same = [Linq.Enumerable]::SequenceEqual([byte[]]$rebuilt, [byte[]]$data)
"setor: {0} {1} -> flash 0x{2:x5}-0x{3:x5} | arquivo: {4}" -f $Kind, $N, $addr, ($addr + 0xFFF), (Resolve-Path $File)
"quadros: 1 apagar + {0} gravar ({1} B cada)" -f ($frames.Count - 1), $Chunk
"conferencia 1 (decodificar e remontar os dados): {0}" -f $(if ($same) { 'OK, dados remontados = arquivo' } else { 'FALHOU' })
"conferencia 2 (duas implementacoes do envelope): {0}" -f $(if ($mismatch -eq 0) { 'OK, quadros identicos' } else { "FALHOU em $mismatch quadros" })
"exemplo apagar: " + (Hex ([CubeRO]::Frame(0x21, [byte[]]$frames[0].Content)))
"exemplo gravar: " + (Hex ([CubeRO]::Frame(0x22, [byte[]]$frames[1].Content)))
if (-not $same -or $mismatch -ne 0) { throw "conferencia offline falhou; nada sera enviado" }

if (-not $Send) { "(modo so-mostrar: a porta MIDI nao foi aberta e nada foi enviado)"; return }

# ---------- envio real (so com confirmacao exata) ----------
$expected = "GRAVAR $Kind $N"
if ($Confirm -ne $expected) { throw "para enviar e preciso -Confirm '$expected' (texto exato). Nada foi enviado." }
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw "Pedal nao encontrado nas portas MIDI. Nada foi enviado." }
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss'; $dir = Join-Path $PSScriptRoot ("..\..\backup\gravacoes\{0}_{1}{2}" -f $stamp, $Kind, $N); New-Item -ItemType Directory -Force $dir | Out-Null
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function ReadSector { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt 4096; $o += 112) { $n2 = [Math]::Min(112, 4096 - $o); $d = $c.Read(0, [uint32]($addr + $o), $n2); $ms.Write($d, 0, $d.Length) }; return $ms.ToArray() }
try {
  $b1 = ReadSector; $b2 = ReadSector
  if (-not [Linq.Enumerable]::SequenceEqual([byte[]]$b1, [byte[]]$b2)) { throw "as 2 leituras do setor atual diferem; nada foi gravado" }
  [IO.File]::WriteAllBytes((Join-Path $dir 'antes.bin'), $b1); "backup do setor atual salvo (2 leituras iguais): $dir\antes.bin"
  if ([Linq.Enumerable]::SequenceEqual([byte[]]$b1, [byte[]]$data)) { "o setor ja e igual ao arquivo; nada a gravar"; return }
  $st = $c.Cmd(0x21, [byte[]]$frames[0].Content, 30000); if ($st -ne 0) { throw "apagar: resposta $st (esperado 0)" }
  for ($i = 1; $i -lt $frames.Count; $i++) { $st = $c.Cmd(0x22, [byte[]]$frames[$i].Content, 10000); if ($st -ne 0) { throw "gravar ($($frames[$i].Desc)): resposta $st (esperado 0)" } }
  $a1 = ReadSector; $a2 = ReadSector
  [IO.File]::WriteAllBytes((Join-Path $dir 'depois1.bin'), $a1); [IO.File]::WriteAllBytes((Join-Path $dir 'depois2.bin'), $a2)
  $ok = [Linq.Enumerable]::SequenceEqual([byte[]]$a1, [byte[]]$data) -and [Linq.Enumerable]::SequenceEqual([byte[]]$a2, [byte[]]$data)
  if ($ok) { "GRAVADO E CONFERIDO: as 2 releituras sao iguais ao arquivo. Pasta: $dir" }
  else { "ATENCAO: releitura diferente do arquivo. Para restaurar: -Kind $Kind -N $N -File '$dir\antes.bin' -Send -Confirm '$expected'"; exit 3 }
} catch { "ERRO: $($_.Exception.Message). Backup (se feito) em: $dir"; exit 2 } finally { $c.Dispose() }
