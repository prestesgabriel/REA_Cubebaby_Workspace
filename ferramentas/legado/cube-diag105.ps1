# Diagnóstico das versões de teste da 1.0.5 (06/12): SÓ LEITURA. Envia apenas 0x11 (identidade) e 0x23 (ler memória),
# pela classe CubeRO do cube-read.ps1 (nunca 0x21/0x22/0x24). Lê 2x, com o pedal ligado NORMAL (não no modo C):
#   0x80BE80 (64 B)  bloco diag_105.h: marcas DG17/DG13, fusível FUS1, motivo, tempos, chamadas dos nós 0x17 e 0x13
#   0x80BF00 (96 B)  D_CONT do Twin (quente_101.c) + Master (MV01)
#   0x8358A8 (12 B)  estado E105; 0x8359C0 1ª/última palavra do código quente; 0x834660 modo do nó;
#   0x80CB12 (2 B)   preset/modo do pedal; 0x80CB14 (16 B) som aplicado; 0x801528 xTickCount (antes e depois)
# Todas essas faixas já foram lidas no pedal (RAM1 inteira em 28/11; 0x80BF00 em 01/12). Uso: cube-diag105.ps1 [-Match USB-Midi]
param([string]$Match = 'USB-Midi')
$ErrorActionPreference = 'Stop'
$BASE = [uint32]0x834660
function Off([uint32]$a) { return [uint32](([int64]$a - [int64]$BASE + 4294967296) % 4294967296) }
function Hex($d) { return (($d | ForEach-Object { ([byte]$_).ToString('X2') }) -join ' ') }
function Txt([uint32]$v) { if ($v -eq 0) { return '0' }; $b = [BitConverter]::GetBytes($v); if (($b | Where-Object { $_ -lt 32 -or $_ -gt 126 }).Count) { return ('0x{0:X8}' -f $v) }; return ([Text.Encoding]::ASCII.GetString($b)) }
$src = Get-Content (Join-Path $PSScriptRoot '..\cube-read.ps1') -Raw -Encoding UTF8
$cs = [regex]::Match($src, '(?s)Add-Type -TypeDefinition @"\r?\n(.*?)\r?\n"@').Groups[1].Value
Add-Type -TypeDefinition $cs
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$pi = [Array]::FindIndex($ins, [Predicate[string]]{ param($x) $x -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($x) $x -match $Match })
if ($pi -lt 0 -or $po -lt 0) { throw 'Pedal não encontrado (ligado normal, porta USB-Midi). Nada foi enviado.' }
$c = New-Object CubeRO ([uint32]$pi), ([uint32]$po)
function Ler([uint32]$a, [int]$n) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt $n; $o += 112) { $k = [Math]::Min(112, $n - $o); $d = $c.Read(4, (Off ([uint32]($a + $o))), $k); $ms.Write($d, 0, $d.Length) }; return $ms.ToArray() }
function U32($d, $i) { return [BitConverter]::ToUInt32($d, $i) }
try {
  $id = $c.Identity()
  if (-not $id) { 'O pedal NÃO respondeu à identidade (0x11): a parte que fala com o PC está parada (sobrecarga ou trava).'; return }
  'Identidade: ' + (Hex $id)
  foreach ($rodada in 1, 2) {
    "== Leitura $rodada ($(Get-Date -Format HH:mm:ss.fff))"
    $t1 = U32 (Ler 0x801528 4) 0
    $g = Ler 0x80BE80 64; $k = Ler 0x80BF00 96; $e = Ler 0x8358A8 12
    $w0 = U32 (Ler 0x8359C0 4) 0; $wl = U32 (Ler (0x8359C0 + 1148) 4) 0
    $mn = Ler 0x834660 1; $mp = Ler 0x80CB12 2; $ap = Ler 0x80CB14 16
    $t2 = U32 (Ler 0x801528 4) 0
    "xTickCount: $t1 -> $t2 (avançou $($t2 - $t1) ms durante a leitura)"
    $mot = @{ 0 = '-'; 1 = 'bloco > 2.600 us'; 2 = '16 blocos seguidos > 2.000 us'; 3 = '8 intervalos seguidos > 3.200 us' }
    "Nó 0x17: marca {0}, chamadas {1}, blocos no caminho novo {2}; tempo último {3} us, maior {4} us; intervalo último {5} us, maior {6} us (normal ~2.667)" -f (Txt (U32 $g 0)), (U32 $g 0x14), (U32 $g 0x3C), (U32 $g 0x20), (U32 $g 0x1C), (U32 $g 0x28), (U32 $g 0x24)
    "Nó 0x13 (núcleo 1): marca {0}, chamadas {1}" -f (Txt (U32 $g 0x38)), (U32 $g 0x18)
    "FUSÍVEL: {0}; motivo {1} ({2}); valor {3} us; na chamada {4}" -f $(if ((U32 $g 4) -eq 0x31535546) { 'DISPAROU (FUS1): o som voltou ao de fábrica' } else { 'não disparou' }), (U32 $g 8), $mot[[int](U32 $g 8)], (U32 $g 0xC), (U32 $g 0x10)
    "Twin D_CONT: passo {0}, chamadas {1}, blocos {2}, maior {3} us, último {4} us, início {5} us, menor {6} us, acima de 2.000 {7}" -f (U32 $k 0), (U32 $k 4), (U32 $k 8), (U32 $k 12), (U32 $k 24), (U32 $k 28), (U32 $k 32), (U32 $k 36)
    "Master: {0}, valor {1}, atual_q16 {2}" -f (Txt (U32 $k 0x40)), $k[0x44], (U32 $k 0x4C)
    "E105: marca {0}, ativo {1}, carregado 0x{2:X8}; código quente 0x{3:X8} / 0x{4:X8} (esperado 0x4FF7E92D / 0x3F7FFFFF)" -f (Txt (U32 $e 0)), (U32 $e 4), (U32 $e 8), $w0, $wl
    "Modo do nó {0}; pedal {1} (0 LIVE, 1 PRESET), preset {2}; aplicado: {3}" -f $mn[0], $mp[1], $mp[0], (Hex $ap)
    'Bruto 0x80BE80: ' + (Hex $g)
  }
} finally { $c.Dispose() }
