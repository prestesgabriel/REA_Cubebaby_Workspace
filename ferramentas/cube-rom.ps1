# Ferramenta do MODO DE GRAVAÇÃO DA ROM (pedal ligado segurando o footswitch C → disco "SMTLINK DEVICE").
# Leitura + gravação de UM setor de 4 KB (fase de teste: só setores de amps/IRs, 0x60000-0x70FFF).
# Comandos SCSI do fabricante 0xC0 decodificados da ROM (ver AGENTS.md, "Protocolo do modo C"):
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
#   cube-rom.ps1 -Acao gravar-patch -Pasta <saida do patch.js> [-Confirmar "GRAVAR PATCH <8 hex do SHA256 do firmware.up>"]
#     (firmware MODIFICADO: confere de novo o firmware.up contra o .up A, grava so os setores mudados, gancho por ultimo)
#   cube-rom.ps1 -Acao restaurar-fabrica -Parte codigo|setor0 [-Forcar] [-Confirmar "RESTAURAR CODIGO DE FABRICA" | "GRAVAR SETOR 0 DE FABRICA"]
#     (recuperação: regrava com o conteúdo do .up A a área de código 0x1000-0x5FFFF, ou SÓ o setor 0; -Forcar regrava também os setores já iguais = ensaio)
param([ValidateSet('info', 'config', 'id', 'crc', 'ler', 'gravar-setor', 'gravar-patch', 'restaurar-fabrica')][string]$Acao = 'info', [string]$Drive = '', [string]$Inicio = '0', [string]$Tamanho = '0', [string]$Saida = '', [int]$Bloco = 0x8000,
  [string]$Setor = '', [string]$Arquivo = '', [string]$Confirmar = '', [switch]$MesmoConteudo, [switch]$Codigo, [string]$Up = '', [string]$Pasta = '',
  [ValidateSet('', 'codigo', 'setor0')][string]$Parte = '', [switch]$Forcar, [string]$Simulador = '')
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
  // ---- PEDAL SIMULADO (só testes automatizados): ativo SÓ quando o PowerShell recebe -Simulador <imagem de 512 KB>.
  // Imita o modo C: ler antes do 0x81 devolve lixo; apagar (0x03) enche o setor de FF; gravar (0x01) faz E lógico (flash NOR: só 1 -> 0);
  // 0x82 devolve o CRC-16; cada operação vai para <imagem>.log. Falhas injetáveis pela variável CUBE_SIM_FALHA (separadas por vírgula):
  //   apagar:0xS (o apagar deixa um byte 00), gravar:0xS (a gravação corrompe um byte), instavel:0xS (leituras alternadas diferem),
  //   cortar:N (energia cortada logo depois da N-ésima operação de escrita, contando apagar e gravar).
  public static string Sim = null; static bool simConfig = false; static int simEscritas = 0, simLeituras = 0;
  static bool SimFalha(string tipo, uint end) { string f = Environment.GetEnvironmentVariable("CUBE_SIM_FALHA") ?? ""; foreach (string p in f.Split(',')) { string[] kv = p.Trim().Split(':'); if (kv.Length == 2 && kv[0] == tipo && Convert.ToUInt32(kv[1], 16) == end) return true; } return false; }
  static int SimCortar() { string f = Environment.GetEnvironmentVariable("CUBE_SIM_FALHA") ?? ""; foreach (string p in f.Split(',')) { string[] kv = p.Trim().Split(':'); if (kv.Length == 2 && kv[0] == "cortar") return int.Parse(kv[1]); } return -1; }
  static void SimLog(string s) { System.IO.File.AppendAllText(Sim + ".log", s + "\n"); }
  static byte[] SimEnviar(byte sub, uint tam, uint end, int n, byte[] saida) {
    byte[] img = System.IO.File.ReadAllBytes(Sim); if (img.Length != 0x80000) throw new Exception("simulador: a imagem precisa ter 512 KB");
    if (System.IO.File.Exists(Sim + ".cfg")) simConfig = true;   // a configuração vale até o pedal desligar (o .cfg imita isso entre processos)
    if (sub == 0x81) { simConfig = true; System.IO.File.WriteAllText(Sim + ".cfg", "1"); SimLog("config"); return new byte[0]; }
    if (sub == 0x07 || sub == 0x00) { byte[] d = new byte[n]; if (!simConfig) { for (int i = 0; i < n; i++) d[i] = 0x70; return d; }
      if (end + n > img.Length) throw new Exception("simulador: leitura fora da flash");
      Array.Copy(img, end, d, 0, n); if (SimFalha("instavel", end) && (simLeituras++ % 2) == 1) d[7] ^= 0x01; return d; }
    if (sub == 0x82) { int c = Crc16(simConfig ? img : new byte[img.Length], (int)end, (int)tam); return BitConverter.GetBytes((ushort)c); }
    if (sub == 0x03) { for (int i = 0; i < 0x1000; i++) img[end + i] = 0xFF; if (SimFalha("apagar", end)) img[end + 100] = 0x00;
      System.IO.File.WriteAllBytes(Sim, img); SimLog("apagar 0x" + end.ToString("x5")); if (++simEscritas == SimCortar()) throw new Exception("simulador: energia cortada depois de apagar 0x" + end.ToString("x5")); return new byte[0]; }
    if (sub == 0x01) { for (int i = 0; i < n; i++) img[end + i] &= saida[i]; if (SimFalha("gravar", end)) img[end + 200] ^= 0x10;
      System.IO.File.WriteAllBytes(Sim, img); SimLog("gravar 0x" + end.ToString("x5")); if (++simEscritas == SimCortar()) throw new Exception("simulador: energia cortada depois de gravar 0x" + end.ToString("x5")); return new byte[0]; }
    throw new Exception("simulador: subcomando não suportado 0x" + sub.ToString("x2")); }
  // IOCTL_STORAGE_QUERY_PROPERTY (StorageDeviceProperty): devolve "fabricante|produto"
  public static string Identidade(string drive) {
    if (Sim != null) return "SMTLINK|DEVICE";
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
    if (Sim != null) return SimEnviar(sub, tam, end, n, saida);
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
  // Setor 0 (cabeçalho HLKJ + início do boot): entrada SEPARADA, usada só pela ação restaurar-fabrica -Parte setor0,
  // que antes confere no PowerShell que o conteúdo é o do .up A de fábrica. Nenhuma outra ação chega aqui.
  public static void EscreverSetor0(string drive, byte sub, byte[] dados) {
    if (!(sub == 0x03 || sub == 0x01)) throw new Exception("subcomando de escrita proibido: 0x" + sub.ToString("x2"));
    if (sub == 0x01 && (dados == null || dados.Length != 4096)) throw new Exception("gravar exige exatamente 4096 B");
    if (sub == 0x03 && dados != null) throw new Exception("apagar não leva dados");
    Enviar(drive, sub, 0x1000, 0, sub == 0x01 ? 4096 : 0, dados); }
  // Auxiliares rápidos para o gravar-patch (CRC-16/CCITT-FALSE e lista de bytes diferentes)
  public static int Crc16(byte[] b, int ini, int n) { int c = 0xFFFF; for (int k = ini; k < ini + n; k++) { c ^= b[k] << 8; for (int i = 0; i < 8; i++) c = (c & 0x8000) != 0 ? ((c << 1) ^ 0x1021) & 0xFFFF : (c << 1) & 0xFFFF; } return c; }
  public static int[] Diferencas(byte[] a, byte[] b) { var l = new System.Collections.Generic.List<int>(); for (int i = 0; i < a.Length; i++) if (a[i] != b[i]) l.Add(i); return l.ToArray(); }
  public static string Versao() { return "v4-fabrica"; }
}
"@
function Num([string]$x) { if ($x -match '^0x') { return [Convert]::ToUInt32($x.Substring(2), 16) } return [uint32]$x }
function Crc16([byte[]]$b) { $c = 0xFFFF; foreach ($x in $b) { $c = $c -bxor ([int]$x -shl 8); for ($i = 0; $i -lt 8; $i++) { if ($c -band 0x8000) { $c = (($c -shl 1) -bxor 0x1021) -band 0xFFFF } else { $c = ($c -shl 1) -band 0xFFFF } } }; return $c }
function Igual($x, $y) { return [Linq.Enumerable]::SequenceEqual([byte[]]$x, [byte[]]$y) }
# cópias "antes" das gravações: backup\gravacoes no uso real; no simulador, ao lado da imagem (nunca na pasta de backups reais)
function PastaGravacoes { if ($Simulador) { return (Join-Path (Split-Path (Resolve-Path $Simulador).Path) 'gravacoes-sim') } return (Join-Path $PSScriptRoot '..\backup\gravacoes') }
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
    if (-not $Up) { $Up = (Get-ChildItem -Recurse -Filter 'cubebaby_A_20220706.up' (Join-Path $PSScriptRoot '..\referencia\fabrica') | Select-Object -First 1).FullName }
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
# 0b) gravar-patch: firmware modificado gerado pelo firmware-novo\patch.js. Tudo e conferido de novo aqui,
#     sem confiar no relatorio: so o .up A como base; so mudancas no campo CRC (0x14), nos 3 literais dos ganchos
#     (arquivo 0x46480, 0x49A5C, 0x49A60, apontando para o codigo novo) e na area livre (arquivo 0x50100-0x600FF = flash 0x50000-0x5FFFF).
#     RAM2 (13/12): so arquivo 0xC284-0xC56B (CPU 0x832484-0x83276B) e 0xCFD4-0xD973 (CPU 0x8331D4-0x833B73).
#     Ficam de fora 0x832BE0-0x832E47 (nos 0x17/0x13 de fabrica; o F10 98E0F0C4 travou no boot) e 0x833B74-0x833BF3
#     (FIR que o afinador de fabrica 0x833DC4 chama).
if ($Acao -eq 'gravar-patch') {
  if (-not $Pasta) { throw "informe -Pasta <saida do patch.js>. Nada foi enviado." }
  $fw = Join-Path $Pasta 'firmware.up'; if (-not (Test-Path $fw)) { throw "nao achei $fw. Nada foi enviado." }
  if (-not $Up) { $Up = (Get-ChildItem -Recurse -Filter 'cubebaby_A_20220706.up' (Join-Path $PSScriptRoot '..\referencia\fabrica') | Select-Object -First 1).FullName }
  $sha = (Get-FileHash $Up -Algorithm SHA256).Hash; if (-not $sha.StartsWith('D99A9BC4BA063611')) { throw "o .up base nao e o cubebaby_A_20220706 (SHA256 $sha). Nada foi enviado." }
  $upB = [IO.File]::ReadAllBytes($Up); $nv = [IO.File]::ReadAllBytes($fw); $shaFw = (Get-FileHash $fw -Algorithm SHA256).Hash
  if ($nv.Length -ne $upB.Length) { throw "firmware.up com tamanho diferente do .up A. Nada foi enviado." }
  if ([RomMode]::Crc16($nv, 0x100, $nv.Length - 0x100) -ne [BitConverter]::ToUInt16($nv, 0x14)) { throw "CRC do cabecalho CONFIG do firmware.up nao confere. Nada foi enviado." }
  $LIVRE_INI = 0x50100; $LIVRE_FIM = 0x60100; $GANCHOS = @{ 0x46480 = 0x00809CE1; 0x49A5C = 0x00809E71; 0x49A60 = 0x00809E81 }
  $dif = [RomMode]::Diferencas($upB, $nv); if ($dif.Count -eq 0) { throw "firmware.up igual ao .up A: nada a gravar. Nada foi enviado." }
  foreach ($i in $dif) {
    $okI = ($i -ge 0x14 -and $i -lt 0x18) -or ($i -ge $LIVRE_INI -and $i -lt $LIVRE_FIM) -or ($i -ge 0x46480 -and $i -lt 0x46484) -or ($i -ge 0x49A5C -and $i -lt 0x49A64) -or ($i -ge 0xC284 -and $i -lt 0xC56C) -or ($i -ge 0xCFD4 -and $i -lt 0xD974)
    if (-not $okI) { throw ("byte mudado fora do permitido: arquivo 0x{0:x}. Nada foi enviado." -f $i) } }
  foreach ($g in ($GANCHOS.Keys | Sort-Object)) { $v = [BitConverter]::ToUInt32($nv, $g)
    if ($v -ne $GANCHOS[$g]) { $alvo = $v - 1; if (($v -band 1) -ne 1 -or $alvo -lt 0xC50000 -or $alvo -ge 0xC60000) { throw ("gancho em 0x{0:x} aponta para 0x{1:x8}, fora do codigo novo (0xC50000-0xC5FFFF, Thumb). Nada foi enviado." -f $g, $v) }
      $ga = $alvo - 0xBFFF00; if ([BitConverter]::ToUInt32($nv, $ga) -eq 0) { throw ("gancho em 0x{0:x} aponta para area vazia (0x{1:x8}). Nada foi enviado." -f $g, $v) }
      "Gancho arquivo 0x{0:x}: 0x{1:x8} -> 0x{2:x8}" -f $g, $GANCHOS[$g], $v } }
  $setores = @($dif | Where-Object { $_ -ge 0x100 } | ForEach-Object { ($_ - 0x100) -band 0xFFFFF000 } | Sort-Object -Unique)
  foreach ($s in $setores) { if (-not ($s -eq 0x46000 -or $s -eq 0x49000 -or $s -eq 0xC000 -or $s -eq 0xD000 -or ($s -ge 0x50000 -and $s -lt 0x60000))) { throw ("setor 0x{0:x} fora do permitido para patch. Nada foi enviado." -f $s) } }
  # ordem: codigo novo primeiro (ainda nao e chamado), setores dos ganchos por ultimo
  $ordem = @($setores | Where-Object { $_ -ne 0x46000 -and $_ -ne 0x49000 }) + @($setores | Where-Object { $_ -eq 0x46000 -or $_ -eq 0x49000 })
  $gdir = Join-Path $Pasta 'gravacao'; New-Item -ItemType Directory -Force $gdir | Out-Null
  $sha8 = $shaFw.Substring(0, 8)
  "Patch: $fw (SHA256 $shaFw); base .up A conferido; {0} bytes mudados, todos permitidos." -f $dif.Count
  "Setores a gravar, nesta ordem:"
  foreach ($s in $ordem) { $n = New-Object byte[] 4096; [Array]::Copy($nv, $s + 0x100, $n, 0, 4096); $f = New-Object byte[] 4096; [Array]::Copy($upB, $s + 0x100, $f, 0, 4096)
    [IO.File]::WriteAllBytes((Join-Path $gdir ('novo_0x{0:x5}.bin' -f $s)), $n); [IO.File]::WriteAllBytes((Join-Path $gdir ('fabrica_0x{0:x5}.bin' -f $s)), $f)
    "  flash 0x{0:x5}: CRC novo 0x{1:x4}, CRC fabrica 0x{2:x4}" -f $s, [RomMode]::Crc16($n, 0, 4096), [RomMode]::Crc16($f, 0, 4096) }
  "Cada setor: ler 2x (iguais) -> salvar antes.bin -> apagar (C0 03) e conferir FF -> gravar (C0 01) -> CRC (C0 82) e ler 2x. No fim: ler a area de codigo 0x0-0x60000 2x e comparar com o firmware.up."
  "Para voltar ao de fabrica (em ordem inversa, setores de gancho primeiro):"
  foreach ($s in ($ordem[($ordem.Count - 1)..0])) { "  cube-rom.ps1 -Acao gravar-setor -Codigo -Setor 0x{0:x} -Arquivo '{1}' -Confirmar 'GRAVAR CODIGO 0x{0:x}'" -f $s, (Join-Path $gdir ('fabrica_0x{0:x5}.bin' -f $s)) }
  $frasePatch = "GRAVAR PATCH $sha8"
  if ($Confirmar -ne $frasePatch) { "Modo so mostrar: nada foi enviado. Para gravar: -Confirmar '$frasePatch'"; return }
}
# 0c) restaurar-fabrica: conteúdo SEMPRE tirado do .up A de fábrica (SHA256 conferido); nada vem de arquivo externo.
if ($Acao -eq 'restaurar-fabrica') {
  if (-not $Parte) { throw "informe -Parte codigo ou -Parte setor0. Nada foi enviado." }
  if (-not $Up) { $Up = (Get-ChildItem -Recurse -Filter 'cubebaby_A_20220706.up' (Join-Path $PSScriptRoot '..\referencia\fabrica') | Select-Object -First 1).FullName }
  $sha = (Get-FileHash $Up -Algorithm SHA256).Hash; if (-not $sha.StartsWith('D99A9BC4BA063611')) { throw "o .up não é o cubebaby_A_20220706 (SHA256 $sha). Nada foi enviado." }
  $upB = [IO.File]::ReadAllBytes($Up)
  if ([RomMode]::Crc16($upB, 0x100, $upB.Length - 0x100) -ne [BitConverter]::ToUInt16($upB, 0x14)) { throw "CRC do .up A não confere. Nada foi enviado." }
  $fab0 = New-Object byte[] 0x60000; [Array]::Copy($upB, 0x100, $fab0, 0, 0x60000)   # imagem de fábrica da flash 0x0-0x5FFFF
  if ($Parte -eq 'codigo') { $secs = @(for ($s = 0x1000; $s -lt 0x60000; $s += 0x1000) { $s }); $fraseF = 'RESTAURAR CODIGO DE FABRICA' }
  else { $secs = @(0); $fraseF = 'GRAVAR SETOR 0 DE FABRICA'
    if ([RomMode]::Crc16($fab0, 0, 0x5C) -ne [BitConverter]::ToUInt16($fab0, 0x5C)) { throw "CRC do cabeçalho HLKJ do .up A não confere. Nada foi enviado." } }
  "Restaurar de fabrica ({0}): {1} setor(es), flash 0x{2:x5}-0x{3:x5}, conteudo do .up A (SHA256 {4}...)." -f $Parte, $secs.Count, $secs[0], ($secs[-1] + 0xFFF), $sha.Substring(0, 16)
  if ($Forcar) { "Modo ENSAIO (-Forcar): regrava tambem os setores ja iguais." } else { "So regrava os setores diferentes da fabrica (os iguais sao apenas lidos 2x)." }
  "Cada setor: ler 2x (iguais) -> salvar antes -> apagar e conferir FF -> gravar -> CRC e ler 2x. No fim: ler 0x0-0x60000 2x e comparar com o .up A."
  if ($Parte -eq 'setor0') { "ATENCAO: o setor 0 tem o cabecalho e o inicio do boot. Se a gravacao for interrompida, o pedal nao liga normal ate regravar pelo modo C (ligar segurando C)." }
  if ($Confirmar -ne $fraseF) { "Modo so mostrar: nada foi enviado. Para gravar: -Confirmar '$fraseF'"; return }
}
# 0d) pedal simulado (só testes): nada fala com o hardware
if ($Simulador) {
  $simFull = (Resolve-Path $Simulador).Path
  if ((Get-Item $simFull).Length -ne 0x80000) { throw "simulador: a imagem precisa ter 512 KB. Nada foi enviado." }
  [RomMode]::Sim = $simFull; $Drive = 'SIM'; "SIMULADOR: usando a imagem $simFull (nenhum hardware e acessado)."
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
  $dir = Join-Path (PastaGravacoes) ( (Get-Date -Format 'yyyyMMdd-HHmmss') + ('_rom_0x{0:x}' -f $sec)); New-Item -ItemType Directory -Force $dir | Out-Null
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
if ($Acao -eq 'gravar-patch') {
  [void][RomMode]::Ler($Drive, 0x81, 5, 0, 0)
  $dir = Join-Path (PastaGravacoes) ( (Get-Date -Format 'yyyyMMdd-HHmmss') + '_patch_' + $sha8); New-Item -ItemType Directory -Force $dir | Out-Null
  foreach ($s in $ordem) {
    $n = New-Object byte[] 4096; [Array]::Copy($nv, $s + 0x100, $n, 0, 4096)
    $a1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000); $a2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000)
    if (-not (Igual $a1 $a2)) { throw ("as 2 leituras do setor 0x{0:x} diferem. Parei antes de gravar este setor." -f $s) }
    [IO.File]::WriteAllBytes((Join-Path $dir ('antes_0x{0:x5}.bin' -f $s)), $a1)
    if (Igual $a1 $n) { "Setor 0x{0:x5}: ja igual, nao regravado." -f $s; continue }
    [RomMode]::Escrever($Drive, 0x03, $s, $null, $true); $ap = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000)
    $ff = ($ap | Where-Object { $_ -ne 0xFF }).Count; if ($ff -ne 0) { "ATENCAO: setor 0x{0:x5} apagado com {1} bytes diferentes de FF; seguindo para gravar." -f $s, $ff }
    [RomMode]::Escrever($Drive, 0x01, $s, $n, $true)
    $crc = [BitConverter]::ToUInt16([RomMode]::Ler($Drive, 0x82, 0x1000, $s, 2), 0); $r1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000); $r2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000)
    if (-not ($crc -eq [RomMode]::Crc16($n, 0, 4096) -and (Igual $r1 $n) -and (Igual $r2 $n))) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Copia anterior em {2}. Restaure com os comandos mostrados no plano (gravar-setor -Codigo com fabrica_*.bin)." -f $s, $crc, $dir) }
    "Setor 0x{0:x5} GRAVADO E CONFERIDO (CRC 0x{1:x4}, 2 releituras = arquivo)." -f $s, $crc
  }
  $esp = New-Object byte[] 0x60000; [Array]::Copy($nv, 0x100, $esp, 0, 0x60000)
  foreach ($k in 1, 2) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt 0x60000; $o += 0x8000) { $d = [RomMode]::Ler($Drive, 0x07, 0x8000, [uint32]$o, 0x8000); $ms.Write($d, 0, $d.Length) }
    if (-not (Igual $ms.ToArray() $esp)) { throw "leitura $k da area de codigo 0x0-0x60000 NAO bate com o firmware.up. Copias anteriores em $dir." } }
  "PATCH GRAVADO: area de codigo 0x0-0x60000 lida 2x = firmware.up (SHA256 $shaFw). Copias anteriores em $dir."
  return
}
if ($Acao -eq 'restaurar-fabrica') {
  [void][RomMode]::Ler($Drive, 0x81, 5, 0, 0)
  $dir = Join-Path (PastaGravacoes) ( (Get-Date -Format 'yyyyMMdd-HHmmss') + '_fabrica_' + $Parte); New-Item -ItemType Directory -Force $dir | Out-Null
  $gravados = 0; $iguais = 0
  foreach ($s in $secs) {
    $n = New-Object byte[] 4096; [Array]::Copy($fab0, $s, $n, 0, 4096)
    $a1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000); $a2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000)
    if (-not (Igual $a1 $a2)) { throw ("as 2 leituras do setor 0x{0:x5} diferem. Parei antes de gravar este setor." -f $s) }
    if ((Igual $a1 $n) -and -not $Forcar) { $iguais++; continue }
    [IO.File]::WriteAllBytes((Join-Path $dir ('antes_0x{0:x5}.bin' -f $s)), $a1)
    if ($s -eq 0) { [RomMode]::EscreverSetor0($Drive, 0x03, $null) } else { [RomMode]::Escrever($Drive, 0x03, $s, $null, $true) }
    $ap = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000); $ff = ($ap | Where-Object { $_ -ne 0xFF }).Count
    if ($ff -ne 0) { "ATENCAO: setor 0x{0:x5} apagado com {1} bytes diferentes de FF; seguindo para gravar." -f $s, $ff }
    if ($s -eq 0) { [RomMode]::EscreverSetor0($Drive, 0x01, $n) } else { [RomMode]::Escrever($Drive, 0x01, $s, $n, $true) }
    $crc = [BitConverter]::ToUInt16([RomMode]::Ler($Drive, 0x82, 0x1000, $s, 2), 0); $r1 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000); $r2 = [RomMode]::Ler($Drive, 0x07, 0x1000, $s, 0x1000)
    if (-not ($crc -eq [RomMode]::Crc16($n, 0, 4096) -and (Igual $r1 $n) -and (Igual $r2 $n))) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Rode de novo a restauracao (o modo C continua disponivel). Copias em {2}." -f $s, $crc, $dir) }
    $gravados++; if (($gravados % 8) -eq 0) { "  ... {0} setores gravados (ultimo 0x{1:x5})" -f $gravados, $s }
  }
  "Setores gravados e conferidos: $gravados; ja iguais (so lidos 2x): $iguais."
  foreach ($k in 1, 2) { $ms = New-Object IO.MemoryStream; for ($o = 0; $o -lt 0x60000; $o += 0x8000) { $d = [RomMode]::Ler($Drive, 0x07, 0x8000, [uint32]$o, 0x8000); $ms.Write($d, 0, $d.Length) }
    if (-not (Igual $ms.ToArray() $fab0)) { throw "leitura $k da area 0x0-0x60000 NAO bate com o .up A. Copias em $dir." } }
  "RESTAURACAO DE FABRICA ($Parte) CONCLUIDA: area 0x0-0x60000 lida 2x = .up A. Copias anteriores em $dir."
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
