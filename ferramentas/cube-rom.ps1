# Ferramenta do MODO DE GRAVAÇÃO DA ROM (pedal ligado segurando o footswitch C → disco "SMTLINK DEVICE").
# Leitura + gravação de UM setor de 4 KB (fase de teste: só setores de amps/IRs, 0x60000-0x70FFF).
# Comandos SCSI do fabricante 0xC0 decodificados da ROM (ver CLAUDE.md, "Protocolo do modo C"):
#   CDB = C0, sub, tamanho (u32 LE), endereço (u32 LE).
#   Leitura: 0x81 (configurar o controlador SPI com os valores da ROM: clock 5, modo 0, tipo 0; não grava nada),
#            0x00 (ID 0x90), 0x07 (ler 0x03), 0x82 (CRC-16 da faixa).
#   Escrita: 0x03 (apagar setor 4 KB, SPI 0x20) e 0x01 (gravar, SPI 0x02) SÓ pela ação gravar-setor, com as travas.
#   Apagar bloco/flash inteira (4, 5, 6, 20), RAM (9) e executar (10) NÃO existem nesta ferramenta.
# Antes de qualquer comando confere que a unidade é mesmo "SMTLINK DEVICE" (consulta de propriedades do disco).
# Uso:
#   cube-rom.ps1 -Acao info  [-Drive D]
#   cube-rom.ps1 -Acao config            (obrigatório antes de ler, em cada entrada no modo C)
#   cube-rom.ps1 -Acao crc  -Inicio 0x60000 -Tamanho 0x1000
#   cube-rom.ps1 -Acao ler  -Inicio 0x0 -Tamanho 0x80000 -Saida <arquivo.bin>
#   cube-rom.ps1 -Acao gravar-setor -Setor 0x61000 -Arquivo <4096 B> [-Confirmar "GRAVAR 0x61000"] [-MesmoConteudo]
#     (sem -Confirmar: só mostra o plano e os comandos; nada é enviado)
param([ValidateSet('info', 'config', 'id', 'crc', 'ler', 'gravar-setor')][string]$Acao = 'info', [string]$Drive = '', [string]$Inicio = '0', [string]$Tamanho = '0', [string]$Saida = '', [int]$Bloco = 0x8000,
  [string]$Setor = '', [string]$Arquivo = '', [string]$Confirmar = '', [switch]$MesmoConteudo, [switch]$Codigo, [string]$Up = '')
$ErrorActionPreference = 'Stop'
Add-Type -TypeDefinition @"
using System; using System.Runtime.InteropServices; using System.Text;
public static class RomMode {
  [DllImport("kernel32.dll", SetLastError=true, CharSet=CharSet.Unicode)] static extern IntPtr CreateFileW(string n, uint acc, uint share, IntPtr sa, uint disp, uint flags, IntPtr tpl);
  [DllImport("kernel32.dll", SetLastError=true)] static extern bool DeviceIoControl(IntPtr h, uint code, IntPtr inb, int insz, IntPtr outb, int outsz, out int ret, IntPtr ov);
  [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
  // Trava da fase de teste: só setores inteiros de amps/IRs
  public const uint MIN_SETOR = 0x60000, MAX_SETOR = 0x71000;
  static IntPtr Abrir(string drive) {
    IntPtr h = CreateFileW(@"\\.\" + drive + ":", 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);
    if (h == new IntPtr(-1)) throw new Exception("não consegui abrir a unidade " + drive + ": (erro " + Marshal.GetLastWin32Error() + "; pode precisar do PowerShell como administrador)");
    return h; }
  // IOCTL_STORAGE_QUERY_PROPERTY (StorageDeviceProperty): devolve "fabricante|produto"
  public static string Identidade(string drive) {
    IntPtr h = CreateFileW(@"\\.\" + drive + ":", 0, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);
    if (h == new IntPtr(-1)) throw new Exception("não consegui abrir a unidade " + drive + ": (erro " + Marshal.GetLastWin32Error() + ")");
    IntPtr q = Marshal.AllocHGlobal(12), o = Marshal.AllocHGlobal(1024);
    try { for (int i = 0; i < 12; i++) Marshal.WriteByte(q, i, 0); int r;
      if (!DeviceIoControl(h, 0x2D1400, q, 12, o, 1024, out r, IntPtr.Zero)) throw new Exception("consulta de propriedades falhou (erro " + Marshal.GetLastWin32Error() + ")");
      int ven = Marshal.ReadInt32(o, 12), prod = Marshal.ReadInt32(o, 16);
      return (ven > 0 ? Marshal.PtrToStringAnsi(IntPtr.Add(o, ven)) : "").Trim() + "|" + (prod > 0 ? Marshal.PtrToStringAnsi(IntPtr.Add(o, prod)) : "").Trim();
    } finally { Marshal.FreeHGlobal(q); Marshal.FreeHGlobal(o); CloseHandle(h); } }
  public static string Cdb(byte sub, uint tam, uint end) { byte[] c = new byte[10]; c[0] = 0xC0; c[1] = sub; BitConverter.GetBytes(tam).CopyTo(c, 2); BitConverter.GetBytes(end).CopyTo(c, 6); return BitConverter.ToString(c).Replace("-", " "); }
  // SCSI_PASS_THROUGH_DIRECT (x64): 56 B + 32 B de sense. dir: 1 = do pedal para o PC, 0 = do PC para o pedal, 2 = sem dados.
  static byte[] Enviar(string drive, byte sub, uint tam, uint end, int n, byte[] saida) {
    IntPtr h = Abrir(drive); int sz = 56 + 32; IntPtr s = Marshal.AllocHGlobal(sz), buf = Marshal.AllocHGlobal(n + 64);
    try { for (int i = 0; i < sz; i++) Marshal.WriteByte(s, i, 0);
      IntPtr al = new IntPtr((buf.ToInt64() + 63) & ~63L); if (saida != null) Marshal.Copy(saida, 0, al, n);
      byte dir = (byte)(n == 0 ? 2 : (saida != null ? 0 : 1));
      Marshal.WriteInt16(s, 0, 56); Marshal.WriteByte(s, 6, 10); Marshal.WriteByte(s, 7, 32); Marshal.WriteByte(s, 8, dir);
      Marshal.WriteInt32(s, 12, n); Marshal.WriteInt32(s, 16, 30); Marshal.WriteIntPtr(s, 24, al); Marshal.WriteInt32(s, 32, 56);
      byte[] cdb = new byte[10]; cdb[0] = 0xC0; cdb[1] = sub; BitConverter.GetBytes(tam).CopyTo(cdb, 2); BitConverter.GetBytes(end).CopyTo(cdb, 6);
      for (int i = 0; i < 10; i++) Marshal.WriteByte(s, 36 + i, cdb[i]);
      int r; if (!DeviceIoControl(h, 0x4D014, s, sz, s, sz, out r, IntPtr.Zero)) throw new Exception("comando falhou (erro " + Marshal.GetLastWin32Error() + ")");
      byte st = Marshal.ReadByte(s, 2); if (st != 0) { var sb = new StringBuilder(); for (int i = 0; i < 18; i++) sb.Append(Marshal.ReadByte(s, 56 + i).ToString("x2") + " "); throw new Exception("o pedal respondeu status SCSI " + st + " (sense: " + sb + ")"); }
      if (saida != null || n == 0) return new byte[0];
      int got = Marshal.ReadInt32(s, 12); byte[] d = new byte[got]; if (got > 0) Marshal.Copy(al, d, 0, got); return d;
    } finally { Marshal.FreeHGlobal(s); Marshal.FreeHGlobal(buf); CloseHandle(h); } }
  // Leitura: só 0x00, 0x07, 0x82 e 0x81 (este só com os valores da ROM)
  public static byte[] Ler(string drive, byte sub, uint tam, uint end, int n) {
    if (!(sub == 0x00 || sub == 0x07 || sub == 0x82 || sub == 0x81)) throw new Exception("subcomando proibido na leitura: 0x" + sub.ToString("x2"));
    if (sub == 0x81 && !(tam == 5 && end == 0 && n == 0)) throw new Exception("0x81 só com os valores da ROM (clock 5, modo 0, tipo 0)");
    return Enviar(drive, sub, tam, end, n, null); }
  // Escrita: apagar (0x03, sem dados) ou gravar (0x01, 4096 B) UM setor alinhado em 4 KB dentro da trava
  // Trava da área de código (fase 2): setores 0x01000-0x5FFFF; o setor 0 (cabeçalho HLKJ + boot) continua proibido
  public const uint COD_MIN = 0x1000, COD_MAX = 0x60000;
  public static bool NoCodigo(uint end) { return end >= COD_MIN && end < COD_MAX; }
  public static void Escrever(string drive, byte sub, uint end, byte[] dados) { Escrever(drive, sub, end, dados, false); }
  public static void Escrever(string drive, byte sub, uint end, byte[] dados, bool codigo) {
    if (!(sub == 0x03 || sub == 0x01)) throw new Exception("subcomando de escrita proibido: 0x" + sub.ToString("x2"));
    bool ok = (end & 0xFFF) == 0 && ((end >= MIN_SETOR && end < MAX_SETOR) || (codigo && NoCodigo(end)));
    if (!ok) throw new Exception("setor fora da trava (dados 0x60000-0x70FFF; código 0x1000-0x5FFFF só com -Codigo; alinhado em 4 KB): 0x" + end.ToString("x"));
    if (sub == 0x01 && (dados == null || dados.Length != 4096)) throw new Exception("gravar exige exatamente 4096 B");
    if (sub == 0x03 && dados != null) throw new Exception("apagar não leva dados");
    Enviar(drive, sub, 0x1000, end, sub == 0x01 ? 4096 : 0, dados); }
  public static string Versao() { return "v2-codigo"; }
}
"@
function Num([string]$x) { if ($x -match '^0x') { return [Convert]::ToUInt32($x.Substring(2), 16) } return [uint32]$x }
function Crc16([byte[]]$b) { $c = 0xFFFF; foreach ($x in $b) { $c = $c -bxor ([int]$x -shl 8); for ($i = 0; $i -lt 8; $i++) { if ($c -band 0x8000) { $c = (($c -shl 1) -bxor 0x1021) -band 0xFFFF } else { $c = ($c -shl 1) -band 0xFFFF } } }; return $c }
function Igual($x, $y) { return [Linq.Enumerable]::SequenceEqual([byte[]]$x, [byte[]]$y) }
# 0) gravar-setor: conferências e plano ANTES de abrir a unidade (sem -Confirmar certo, nada é enviado)
if ($Acao -eq 'gravar-setor') {
  $sec = Num $Setor; $novo = [IO.File]::ReadAllBytes($Arquivo)
  if ($novo.Length -ne 4096) { throw "o arquivo precisa ter 4096 B. Nada foi enviado." }
  $ehDados = ($sec -band 0xFFF) -eq 0 -and $sec -ge [RomMode]::MIN_SETOR -and $sec -lt [RomMode]::MAX_SETOR
  $ehCod = ($sec -band 0xFFF) -eq 0 -and [RomMode]::NoCodigo($sec)
  if ($ehCod -and -not $Codigo) { throw ("setor 0x{0:x} é da área de CODIGO: exige -Codigo. Nada foi enviado." -f $sec) }
  if (-not ($ehDados -or $ehCod)) { throw ("setor 0x{0:x} fora da trava (dados 0x60000-0x70FFF; código 0x1000-0x5FFFF). Nada foi enviado." -f $sec) }
  if ($ehCod) {
    # Área de código: só aceita conteúdo IDÊNTICO ao do firmware de fábrica (.up A, flash = deslocamento - 0x100)
    if (-not $Up) { $Up = (Get-ChildItem -Recurse -Filter 'cubebaby_A_20220706.up' (Join-Path $PSScriptRoot '..\firmwares-zip-20261128') | Select-Object -First 1).FullName }
    $upB = [IO.File]::ReadAllBytes($Up); $sha = (Get-FileHash $Up -Algorithm SHA256).Hash
    if (-not $sha.StartsWith('D99A9BC4BA063611')) { throw "o .up não é o cubebaby_A_20220706 (SHA256 $sha). Nada foi enviado." }
    $fab = New-Object byte[] 4096; [Array]::Copy($upB, $sec + 0x100, $fab, 0, 4096)
    if (-not (Igual $fab $novo)) { throw "na área de código só é permitido gravar o conteúdo de fábrica do .up A. O arquivo difere. Nada foi enviado." }
    "Área de CODIGO: arquivo = .up A de fábrica no setor (conferido)."
  }
  "Plano para o setor 0x{0:x5} (CRC do arquivo 0x{1:x4}):" -f $sec, (Crc16 $novo)
  "  1) configurar  : " + [RomMode]::Cdb(0x81, 5, 0)
  "  2) ler 2x      : " + [RomMode]::Cdb(0x07, 0x1000, $sec)
  "  3) apagar      : " + [RomMode]::Cdb(0x03, 0x1000, $sec) + "   (depois relê: precisa dar tudo FF)"
  "  4) gravar      : " + [RomMode]::Cdb(0x01, 0x1000, $sec) + " + 4096 B"
  "  5) conferir    : " + [RomMode]::Cdb(0x82, 0x1000, $sec) + " (CRC) e ler 2x"
  $frase = if ($ehCod) { "GRAVAR CODIGO 0x{0:x}" -f $sec } else { "GRAVAR 0x{0:x}" -f $sec }
  if ($Confirmar -ne $frase) { "Modo só mostrar: nada foi enviado. Para gravar: -Confirmar '$frase'"; return }
}
# 1) achar e conferir a unidade
if (-not $Drive) {
  $cand = Get-CimInstance Win32_LogicalDisk | Where-Object { $_.DriveType -eq 2 } | ForEach-Object { $_.DeviceID.TrimEnd(':') }
  foreach ($d in $cand) { try { if ([RomMode]::Identidade($d) -eq 'SMTLINK|DEVICE') { $Drive = $d; break } } catch {} }
  if (-not $Drive) { throw "Não achei a unidade 'SMTLINK DEVICE'. O pedal está ligado segurando o C? Nada foi enviado." }
}
$idt = [RomMode]::Identidade($Drive)
if ($idt -ne 'SMTLINK|DEVICE') { throw "A unidade ${Drive}: é '$idt', não 'SMTLINK DEVICE'. Nada foi enviado." }
"Unidade ${Drive}: = SMTLINK DEVICE (modo de gravação da ROM)"
if ($Acao -eq 'info') { return }
# 0x81 = configurar o controlador da flash (não grava nada): mesmos valores do boot normal da ROM, FUN_0000873c(5, 0, 0, 0, …)
if ($Acao -eq 'config') { [void][RomMode]::Ler($Drive, 0x81, 5, 0, 0); "Controlador da flash configurado (C0 81 05 00 00 00 00 00 00 00)."; return }
if ($Acao -eq 'gravar-setor') {
  [void][RomMode]::Ler($Drive, 0x81, 5, 0, 0)
  $a1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $sec, 0x1000); $a2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $sec, 0x1000)
  if (-not (Igual $a1 $a2)) { throw "as 2 leituras do setor diferem. Nada foi gravado." }
  $dir = Join-Path $PSScriptRoot ('..\backup\gravacoes\' + (Get-Date -Format 'yyyyMMdd-HHmmss') + ('_rom_0x{0:x}' -f $sec)); New-Item -ItemType Directory -Force $dir | Out-Null
  [IO.File]::WriteAllBytes((Join-Path $dir 'antes.bin'), $a1); "Setor atual salvo em $dir\antes.bin (CRC 0x{0:x4})" -f (Crc16 $a1)
  if ((Igual $a1 $novo) -and -not $MesmoConteudo) { "O setor já é igual ao arquivo. Nada foi gravado (use -MesmoConteudo para regravar igual)."; return }
  [RomMode]::Escrever($Drive, 0x03, $sec, $null, $ehCod); $ap = [RomMode]::Ler($Drive, 0x07, 0x1000, $sec, 0x1000)
  $ff = ($ap | Where-Object { $_ -ne 0xFF }).Count; "Apagado: {0} bytes diferentes de FF" -f $ff
  if ($ff -ne 0) { "ATENÇÃO: o apagar não deixou o setor todo FF; seguindo para regravar o conteúdo." }
  [RomMode]::Escrever($Drive, 0x01, $sec, $novo, $ehCod)
  $crc = [BitConverter]::ToUInt16([RomMode]::Ler($Drive, 0x82, 0x1000, $sec, 2), 0); $r1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $sec, 0x1000); $r2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $sec, 0x1000)
  if ($crc -eq (Crc16 $novo) -and (Igual $r1 $novo) -and (Igual $r2 $novo)) { "SETOR 0x{0:x5} GRAVADO E CONFERIDO: CRC 0x{1:x4} = arquivo; 2 releituras = arquivo." -f $sec, $crc }
  else { throw ("a conferência NÃO bateu (CRC 0x{0:x4}; releituras {1}/{2}). Regrave com: -Acao gravar-setor -Setor 0x{3:x} -Arquivo '{4}\antes.bin' -Confirmar '{5}' -MesmoConteudo$(if ($ehCod) { ' -Codigo' })" -f $crc, (Igual $r1 $novo), (Igual $r2 $novo), $sec, $dir, $frase) }
  return
}
$ini = Num $Inicio; $tam = Num $Tamanho
if ($Acao -eq 'id') { $d = [RomMode]::Ler($Drive, 0x00, 2, 0, 2); "ID da flash (0x90): " + (($d | ForEach-Object { $_.ToString('x2') }) -join ' '); return }
if ($tam -lt 1 -or $ini + $tam -gt 0x80000) { throw "faixa fora de 0x0-0x80000. Nada foi enviado." }
if ($Acao -eq 'crc') { $d = [RomMode]::Ler($Drive, 0x82, $tam, $ini, 2); "CRC-16 de 0x{0:x5}..0x{1:x5} = 0x{2:x4}" -f $ini, ($ini + $tam), [BitConverter]::ToUInt16($d, 0); return }
if ($Acao -eq 'ler') {
  if (-not $Saida) { throw "informe -Saida <arquivo.bin>" }
  $ms = New-Object IO.MemoryStream; $t0 = Get-Date
  for ($o = 0; $o -lt $tam; $o += $Bloco) { $n = [Math]::Min($Bloco, $tam - $o); $d = [RomMode]::Ler($Drive, 0x07, [uint32]$n, [uint32]($ini + $o), $n)
    if ($d.Length -ne $n) { throw ("leitura curta em 0x{0:x}: {1} de {2} B" -f ($ini + $o), $d.Length, $n) }; $ms.Write($d, 0, $n)
    if ((($o / $Bloco) % 4) -eq 0) { "  0x{0:x5} ({1:N0}%)" -f ($ini + $o), (100 * ($o + $n) / $tam) } }
  [IO.File]::WriteAllBytes($Saida, $ms.ToArray())
  $sha = (Get-FileHash $Saida -Algorithm SHA256).Hash; "Lido: {0:N0} B em {1:N0} s -> {2}  SHA256 {3}" -f $ms.Length, ((Get-Date) - $t0).TotalSeconds, $Saida, $sha
}
