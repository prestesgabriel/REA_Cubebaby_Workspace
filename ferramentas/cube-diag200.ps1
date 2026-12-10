# Diagnóstico de CPU do Plus 2.0 (08/12): SO LEITURA. Envia apenas 0x11 (identidade) e 0x23 (ler memória),
# pela classe CubeRO do cube-read.ps1 (nunca 0x21/0x22/0x24). Lê 2x, com o pedal ligado NORMAL (não no modo C):
#   0x835F50 (176 B; 172 B até 09/12, 152 B até 08/12) bloco cb2_diag_t (firmware-novo/sistema/base/diag_200.h): fusível, chamadas, tempos em us;
#   +0x98..0xAB (09/12, diag200_espera): modo de espera do N0 (laço/WFE) e relógio exato do N1
#   +0xAC (09/12, variações do Teste B): variante (--ativos/--mono/--trechos) e estado do contador de ciclos de cada núcleo;
#   com --trechos os campos "por bloco" (+0x40..+0x67) viram 10 slots por trecho de DLY/REV: em us se o bit 20 estiver ligado
#   (desde 09/12, o chip não tem CYCCNT); em CICLOS na versão 56D81013 (bit 20 desligado; vieram 0)
#   0x80BE00 (32 B)  cabeçalho CB2 (magic, seq, cpuN0/N1 em 16 bits); 0x801528 xTickCount (antes e depois)
# Faixas já lidas no pedal: 0x80BE00 (08/12), RAM 0x835xxx (06/12, 0x8358A8/0x8359C0). Uso: cube-diag200.ps1 [-Match USB-Midi]
param([string]$Match = 'USB-Midi')
$ErrorActionPreference = 'Stop'
$BASE = [uint32]0x834660
function Off([uint32]$a) { return [uint32](([int64]$a - [int64]$BASE + 4294967296) % 4294967296) }
function Hex($d) { return (($d | ForEach-Object { ([byte]$_).ToString('X2') }) -join ' ') }
$src = Get-Content (Join-Path $PSScriptRoot 'cube-read.ps1') -Raw -Encoding UTF8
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
  if (-not $id) { 'O pedal NÃO respondeu à identidade (0x11): a parte que fala com o PC está parada.'; return }
  'Identidade: ' + (Hex $id)
  $nomes = 'AMP', 'IR', 'MOD', 'DLY', 'REV'
  foreach ($rodada in 1, 2) {
    "== Leitura $rodada ($(Get-Date -Format HH:mm:ss.fff))"
    $t1 = U32 (Ler 0x801528 4) 0; $d = Ler 0x835F50 176; $h = Ler 0x80BE00 32; $t2 = U32 (Ler 0x801528 4) 0
    "xTickCount: $t1 -> $t2"
    if ((U32 $d 0) -ne 0x30324744) { 'Bloco de diagnóstico SEM a marca DG20 (versão de diagnóstico não está rodando): ' + (Hex $d[0..15]); continue }
    $ampModo = if ((U32 $d 0x94) -eq 1) { 'RAM (0x8328F0)' } else { 'Flash (0xC50000)' }
    $fus = if ((U32 $d 4) -eq 0x31535546) { "DISPAROU (motivo $(U32 $d 8): $(@{1='no17';2='no13'}[[int](U32 $d 8)]), $(U32 $d 12) us): som voltou ao de fábrica" } else { 'não disparou' }
    "Amp: $ampModo | Estouros (>2.600 us): {0} | FUSÍVEL: $fus" -f (U32 $d 0x68)
    "Chamadas: no17 {0}, no13 {1}, saída {2} | 1ª chamada: no17 {3} us, no13 {4} us" -f (U32 $d 0x10), (U32 $d 0x14), (U32 $d 0x18), (U32 $d 0x6C), (U32 $d 0x70)
    "no17 último {0} us, maior {1} us | no13 último {2} us, maior {3} us | saída último {4} us, maior {5} us (bloco = 2.667 us)" -f (U32 $d 0x1C), (U32 $d 0x20), (U32 $d 0x24), (U32 $d 0x28), (U32 $d 0x2C), (U32 $d 0x30)
    "Sub-tempos (último/maior, us): sync17 {0}/{1} | conv17 {2}/{3} | conv13 {4}/{5} | fatia13 {6}/{7}" -f (U32 $d 0x74), (U32 $d 0x78), (U32 $d 0x7C), (U32 $d 0x80), (U32 $d 0x84), (U32 $d 0x88), (U32 $d 0x8C), (U32 $d 0x90)
    "Intervalo entre chamadas do no17: último {0} us, maior {1} us" -f (U32 $d 0x34), (U32 $d 0x38)
    $modo = U32 $d 0xAC
    $atv = ($modo -shr 16) -band 3; $mono = (($modo -shr 18) -band 1) -eq 1; $trechos = (($modo -shr 19) -band 1) -eq 1; $us = (($modo -shr 20) -band 1) -eq 1
    $cic = @{0='não tentou';1='ligado, aguardando conferência';2='CONTANDO';3='ligado mas PARADO';4='o chip NÃO tem contador de ciclos (CYCCNT)'}
    $varTxt = (@{0='blocos do preset';1='só DLY';2='só REV';3='só DLY + REV'}[[int]$atv]) + $(if ($mono) { ', DLY/REV em MONO' } else { '' })
    if ($trechos -and -not $us) { "Variante do Teste B: $varTxt | contador de ciclos: N0 = $($cic[[int]($modo -band 0xFF)]); N1 = $($cic[[int](($modo -shr 8) -band 0xFF)])" }
    else { "Variante do Teste B: $varTxt" + $(if ($trechos) { ' | trechos em us' } else { '' }) }
    if ($trechos -and $us) {
      $sl = 0..9 | ForEach-Object { U32 $d (0x40 + 4 * $_) }
      $sDly = $sl[0] + $sl[1] + $sl[2] + $sl[3]; $sRev = $sl[4] + $sl[5] + $sl[6] + $sl[7] + $sl[8]
      $exato = (U32 $d 0x9C) -eq 2
      'Trechos (us da última chamada; um bloco de áudio tem 2.667 us):' + $(if (-not $exato) { ' ATENCAO: relógio do N1 NAO exato (+0x9C <> 2): trechos do N1 em passos de 1.000 us ou 0' } else { '' })
      '  DLY: antes do laço {0} | decimar+atraso+LFO {1} | leitura+filtros+saturação {2} | escrita+mistura {3} | soma {4}' -f $sl[0], $sl[1], $sl[2], $sl[3], $sDly
      '  REV: antes do laço {0} | decimar+LFO+pré-atraso {1} | 6 ecos (combs) {2} | all-pass+tom {3} | mistura {4} | soma {5}' -f $sl[4], $sl[5], $sl[6], $sl[7], $sl[8], $sRev
      '  DLY + REV = {0} us; no13 inteiro pelo relógio do N1 = {1} us (diferença = o resto do N1; fatia13 = {2} us, resolução 1 ms)' -f ($sDly + $sRev), (U32 $d 0xA4), (U32 $d 0x8C)
    } elseif ($trechos) {
      $sl = 0..9 | ForEach-Object { U32 $d (0x40 + 4 * $_) }
      'Trechos (CICLOS de CPU da última chamada; um bloco de áudio tem 2.667 us):'
      '  DLY: antes do laço {0} | decimar+atraso+LFO {1} | leitura+filtros+saturação {2} | escrita+mistura {3} | soma {4}' -f $sl[0], $sl[1], $sl[2], $sl[3], ($sl[0] + $sl[1] + $sl[2] + $sl[3])
      '  REV: antes do laço {0} | decimar+LFO+pré-atraso {1} | 6 ecos (combs) {2} | all-pass+tom {3} | mistura {4} | soma {5}' -f $sl[4], $sl[5], $sl[6], $sl[7], $sl[8], ($sl[4] + $sl[5] + $sl[6] + $sl[7] + $sl[8])
      '  (divida pelos MHz do núcleo para ter us; leia junto com no13 e fatia13 em us logo acima)'
    } else {
      "Por bloco (último / maior, us): " + ((0..4 | ForEach-Object { '{0} {1}/{2}' -f $nomes[$_], (U32 $d (0x40 + 4 * $_)), (U32 $d (0x54 + 4 * $_)) }) -join ' | ')
    }
    $esp = @{0='laço (gira)';1='WFE (dorme, acorda pelo SEV)';2='WFE não seguro agora (interrupções mascaradas ou SLEEPDEEP): laço';3='WFE (dorme, acorda pela próxima interrupção)'}[[int](U32 $d 0x98)]
    $rel = @{0='não tentou (versão antiga?)';1='ligado, aguardando conferência';2='CONTANDO: tempos do N1 exatos (us)';3='ligado mas PARADO: tempos do N1 com resolução de 1 ms';4='já estava ligado: não mexi'}[[int](U32 $d 0x9C)]
    "Teste B: espera do N0 = $esp | relógio do N1 = $rel | no13 pelo relógio do N1: último {0} us, maior {1} us" -f (U32 $d 0xA4), (U32 $d 0xA8)
    "CB2: magic 0x{0:X8} seq {1} cpuN0 {2} us cpuN1 {3} us (16 bits)" -f (U32 $h 0), (U32 $h 0x10), [BitConverter]::ToUInt16($h, 0x14), [BitConverter]::ToUInt16($h, 0x16)
  }
} finally { $c.Dispose() }
