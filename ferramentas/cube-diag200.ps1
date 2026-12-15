# Diagnóstico de CPU do Plus 2.0 (08/12): SO LEITURA. Envia apenas 0x11 (identidade) e 0x23 (ler memória),
# pela classe CubeRO do cube-read.ps1 (nunca 0x21/0x22/0x24). Lê 2x, com o pedal ligado NORMAL (não no modo C):
#   0x835F50 (176 B; 172 B até 09/12, 152 B até 08/12) bloco cb2_diag_t (firmware-novo/sistema/base/diag_200.h): fusível, chamadas, tempos em us;
#   +0x98..0xAB (09/12, diag200_espera): modo de espera do N0 (laço/WFE) e relógio exato do N1
#   +0xAC (09/12, variações do Teste B): variante (--ativos/--mono/--trechos); bit 31 = marca de que o campo existe (10/12;
#   firmware de diagnóstico anterior não tem: o leitor avisa e não decodifica);
#   com --trechos os campos "por bloco" (+0x40..+0x67) viram 10 slots de MICROSSEGUNDOS por trecho de DLY/REV (10/12: este chip
#   não tem contador de ciclos DWT; ver diag_200.h)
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
    # 13/12: bit 20 de +0xAC = diagnóstico com fusível só do N0 e tempos do Amp em pares de 16 bits (último | maior << 16)
    $n0 = ((U32 $d 0xAC) -band [uint32]2148532224) -eq [uint32]2148532224
    # 13/12: bit 21 = N0FAB (o N0 roda o nó 17 de fábrica inteiro, sem fusível; máximos zeram a cada ~2 s)
    $n0fab = ((U32 $d 0xAC) -band [uint32]2149580800) -eq [uint32]2149580800
    function P16($v) { '{0}/{1}' -f ($v -band 0xFFFF), ($v -shr 16) }
    $ampModo = if ($n0fab) { 'nó 17 de FÁBRICA inteiro no N0 (sem nosso Amp, sem fusível)' } elseif ($n0) { 'nosso (flash) + Amp de fábrica 0x8328F0' } elseif ((U32 $d 0x94) -eq 1) { 'RAM (0x8328F0)' } else { 'Flash (0xC50000)' }
    $fus = if ($n0fab) { 'sem fusível nesta versão' } elseif ($n0) { if ((U32 $d 4) -eq 0x31535546) { "DO N0 DISPAROU (4 blocos seguidos acima de 2.600 us; último $(U32 $d 12) us): o N0 voltou ao nó 17 de fábrica até religar" } else { "do N0 não disparou (estouros seguidos agora: $(U32 $d 8))" } } elseif ((U32 $d 4) -eq 0x31535546) { "DISPAROU (motivo $(U32 $d 8): $(@{1='no17';2='no13'}[[int](U32 $d 8)]), $(U32 $d 12) us): som voltou ao de fábrica" } else { 'não disparou' }
    "Amp: $ampModo | Estouros (>2.600 us): {0} | FUSÍVEL: $fus" -f (U32 $d 0x68)
    "Chamadas: no17 {0}, no13 {1}, saída {2} | 1ª chamada: no17 {3} us, no13 {4} us" -f (U32 $d 0x10), (U32 $d 0x14), (U32 $d 0x18), (U32 $d 0x6C), (U32 $d 0x70)
    "no17 último {0} us, maior {1} us | no13 último {2} us, maior {3} us | saída último {4} us, maior {5} us (bloco = 2.667 us)" -f (U32 $d 0x1C), (U32 $d 0x20), (U32 $d 0x24), (U32 $d 0x28), (U32 $d 0x2C), (U32 $d 0x30)
    "Sub-tempos (último/maior, us): sync17 {0}/{1} | conv17 {2}/{3} | conv13 {4}/{5} | fatia13 {6}/{7}" -f (U32 $d 0x74), (U32 $d 0x78), (U32 $d 0x7C), (U32 $d 0x80), (U32 $d 0x84), (U32 $d 0x88), (U32 $d 0x8C), (U32 $d 0x90)
    if ($n0fab) { 'N0 (último/maior nos últimos ~2 s, us): nó 17 de fábrica {0} | cb2_sync_controls {1}/{2} | espera do mutex no início {3}' -f (P16 (U32 $d 0x84)), (U32 $d 0x74), (U32 $d 0x78), (P16 (U32 $d 0x6C))
      # 14/12: bit 22 = controles rodando na saída (F13) e saída medida em partes; os "conv17" acima viram estes pares
      if (((U32 $d 0xAC) -band [uint32]2151677952) -eq [uint32]2151677952) {
        'Saída em partes (último/maior, us): espera do mutex {0} | intercalar + USB/PC {1} | dac_write (espera do DMA) {2} | controles rodando na saída: {3}' -f (P16 (U32 $d 0x7C)), (P16 (U32 $d 0x94)), (P16 (U32 $d 0x80)), $(if ((U32 $d 8) -eq 0x434E5953) { 'sim' } else { 'não (no17 os roda)' })
      } }
    elseif ($n0) { 'Amp no N0 (último/maior, us): Amp de fábrica + volta do mutex {0} | laço do HPF {1} | EQ3/Master/clipper {2} | espera do mutex no início do no17 {3} (o "1ª chamada: no17" acima é este campo)' -f (P16 (U32 $d 0x84)), (P16 (U32 $d 0x88)), (P16 (U32 $d 0x94)), (P16 (U32 $d 0x6C)) }
    "Intervalo entre chamadas do no17: último {0} us, maior {1} us" -f (U32 $d 0x34), (U32 $d 0x38)
    $modo = U32 $d 0xAC
    $novo = (($modo -band [uint32]2147483648) -ne 0)
    if (-not $novo) {
      'Variante do Teste B: (firmware de diagnóstico anterior a 10/12: sem o campo de variante; não decodifico +0xAC nem os trechos)'
      $trechos = $false
    } else {
    $atv = ($modo -shr 16) -band 3; $mono = (($modo -shr 18) -band 1) -eq 1; $trechos = (($modo -shr 19) -band 1) -eq 1
    $varTxt = (@{0='blocos do preset';1='só DLY';2='só REV';3='só DLY + REV'}[[int]$atv]) + $(if ($mono) { ', DLY/REV em MONO' } else { '' }) + $(if ($trechos) { ', com TRECHOS em us' } else { '' })
    "Variante do Teste B: $varTxt"
    }
    if ($trechos) {
      $sl = 0..9 | ForEach-Object { U32 $d (0x40 + 4 * $_) }
      'Trechos (MICROSSEGUNDOS da última chamada; um bloco de áudio tem 2.667 us). No N1 só valem em us se "relógio do N1" = CONTANDO (abaixo); senão têm resolução de 1 ms:'
      '  DLY: antes do laço {0} | decimar+atraso+LFO {1} | leitura+filtros+saturação {2} | escrita+mistura {3} | soma {4}' -f $sl[0], $sl[1], $sl[2], $sl[3], ($sl[0] + $sl[1] + $sl[2] + $sl[3])
      '  REV: antes do laço {0} | decimar+LFO+pré-atraso {1} | 6 ecos (combs) {2} | all-pass+tom {3} | mistura {4} | soma {5}' -f $sl[4], $sl[5], $sl[6], $sl[7], $sl[8], ($sl[4] + $sl[5] + $sl[6] + $sl[7] + $sl[8])
      '  (a medição em si soma alguns us por marca: use para comparar trechos entre si; a soma é maior que a fatia13 real)'
    } else {
      "Por bloco (último / maior, us): " + ((0..4 | ForEach-Object { '{0} {1}/{2}' -f $nomes[$_], (U32 $d (0x40 + 4 * $_)), (U32 $d (0x54 + 4 * $_)) }) -join ' | ')
    }
    $esp = @{0='laço (gira)';1='WFE (dorme, acorda pelo SEV)';2='WFE não seguro agora (interrupções mascaradas ou SLEEPDEEP): laço';3='WFE (dorme, acorda pela próxima interrupção)'}[[int](U32 $d 0x98)]
    $rel = @{0='não tentou (versão antiga?)';1='ligado, aguardando conferência';2='CONTANDO: tempos do N1 exatos (us)';3='ligado mas PARADO: tempos do N1 com resolução de 1 ms';4='já estava ligado: não mexi'}[[int](U32 $d 0x9C)]
    "Teste B: espera do N0 = $esp | relógio do N1 = $rel | no13 pelo relógio do N1: último {0} us, maior {1} us" -f (U32 $d 0xA4), (U32 $d 0xA8)
    "CB2: magic 0x{0:X8} seq {1} cpuN0 {2} us cpuN1 {3} us (16 bits)" -f (U32 $h 0), (U32 $h 0x10), [BitConverter]::ToUInt16($h, 0x14), [BitConverter]::ToUInt16($h, 0x16)
  }
} finally { $c.Dispose() }
