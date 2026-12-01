# Backup SOMENTE LEITURA do Cube Baby via USB-MIDI (winmm, nada a instalar).
# Envia apenas: 0x11 (identidade) e 0x23 (ler memória). Nunca envia 0x21/0x22/0x24.
# Protocolo conforme MrGariZack/cubecontrol (MIT): F0 + 7bit(00 59 tipo lenLE24 conteudo ~soma8) + F7.
param([uint32]$Start = 0, [uint32]$End = 0x80000, [string]$OutDir = (Join-Path $PSScriptRoot '..\backup'), [string]$Match = 'USB-Midi', [byte]$Mem = 0)
$ErrorActionPreference = 'Stop'
Add-Type -TypeDefinition @"
using System; using System.Runtime.InteropServices; using System.Collections.Generic; using System.Threading;
public class CubeRO : IDisposable {
  [StructLayout(LayoutKind.Sequential)] struct HDR { public IntPtr data; public uint len, rec; public IntPtr user; public uint flags; public IntPtr next, res; public uint off; [MarshalAs(UnmanagedType.ByValArray, SizeConst=4)] public IntPtr[] r2; }
  public delegate void CB(IntPtr h, uint msg, IntPtr inst, IntPtr p1, IntPtr p2);
  [DllImport("winmm.dll")] static extern uint midiInOpen(out IntPtr h, uint id, CB cb, IntPtr inst, uint flags);
  [DllImport("winmm.dll")] static extern uint midiInPrepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInUnprepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInAddBuffer(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInStart(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiInReset(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiInClose(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiOutOpen(out IntPtr h, uint id, IntPtr cb, IntPtr inst, uint flags);
  [DllImport("winmm.dll")] static extern uint midiOutPrepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutUnprepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutLongMsg(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutClose(IntPtr h);
  IntPtr hi, ho; CB keep; List<IntPtr> inBufs = new List<IntPtr>(); Queue<byte[]> q = new Queue<byte[]>(); AutoResetEvent ev = new AutoResetEvent(false); bool closing;
  static uint SZ = (uint)Marshal.SizeOf(typeof(HDR));
  static IntPtr MkHdr(byte[] data, int cap) { HDR hd = new HDR(); hd.data = Marshal.AllocHGlobal(cap); if (data != null) Marshal.Copy(data, 0, hd.data, data.Length); hd.len = (uint)(data != null ? data.Length : cap); hd.r2 = new IntPtr[4]; IntPtr p = Marshal.AllocHGlobal((int)SZ); Marshal.StructureToPtr(hd, p, false); return p; }
  void OnIn(IntPtr h, uint msg, IntPtr inst, IntPtr p1, IntPtr p2) {
    if (msg != 0x3C4) return; HDR hd = (HDR)Marshal.PtrToStructure(p1, typeof(HDR));
    if (hd.rec > 0) { byte[] b = new byte[hd.rec]; Marshal.Copy(hd.data, b, 0, (int)hd.rec); lock(q) q.Enqueue(b); ev.Set(); }
    if (!closing) ThreadPool.QueueUserWorkItem(delegate { if (!closing) { hd.rec = 0; hd.flags = 0; Marshal.StructureToPtr(hd, p1, false); midiInPrepareHeader(hi, p1, SZ); midiInAddBuffer(hi, p1, SZ); } });
  }
  public CubeRO(uint inId, uint outId) {
    keep = OnIn; uint r = midiInOpen(out hi, inId, keep, IntPtr.Zero, 0x30000); if (r != 0) throw new Exception("midiInOpen " + r);
    for (int i = 0; i < 4; i++) { IntPtr b = MkHdr(null, 8192); midiInPrepareHeader(hi, b, SZ); midiInAddBuffer(hi, b, SZ); inBufs.Add(b); }
    midiInStart(hi); r = midiOutOpen(out ho, outId, IntPtr.Zero, IntPtr.Zero, 0); if (r != 0) throw new Exception("midiOutOpen " + r);
  }
  public static byte[] Enc7(byte[] s) { var d = new List<byte>(); int bc = 0; uint acc = 0;
    foreach (byte b in s) { acc |= ((uint)b << (bc & 31)); bc++; while (true) { d.Add((byte)(acc & 0x7f)); acc >>= 7; if (bc < 7) break; bc -= 7; } }
    if (acc > 0) d.Add((byte)(acc & 0x7f)); int pad = (s.Length * 8 + 6) / 7; while (d.Count < pad) d.Add(0); return d.ToArray(); }
  public static byte[] Dec7(byte[] s, int off, int n) { var d = new List<byte>(); int bc = 0; int last = 0;
    for (int i = off; i < off + n; i++) { int b = s[i]; int acc = b & ((1 << bc) - 1); if (bc > 0) d.Add((byte)(((last & 0x7f) | (acc << (8 - bc))) & 0xff)); last = b >> bc; bc = (bc + 1) % 8; }
    if (last > 0) d.Add((byte)last); return d.ToArray(); }
  static byte[] Env(byte type, byte[] content) { var p = new List<byte> { 0x00, 0x59, type, (byte)content.Length, (byte)(content.Length >> 8), (byte)(content.Length >> 16) }; p.AddRange(content); int s = 0; foreach (byte b in content) s = (s + b) & 0xff; p.Add((byte)(~s & 0xff));
    var o = new List<byte> { 0xF0 }; o.AddRange(Enc7(p.ToArray())); o.Add(0xF7); return o.ToArray(); }
  // Returns decoded clear payload of the first reply of the wanted type.
  byte[] Xfer(byte[] msg, byte wantType, int timeoutMs) {
    lock(q) q.Clear(); IntPtr ob = MkHdr(msg, msg.Length); midiOutPrepareHeader(ho, ob, SZ); midiOutLongMsg(ho, ob, SZ);
    DateTime end = DateTime.Now.AddMilliseconds(timeoutMs); byte[] found = null;
    while (found == null && DateTime.Now < end) { ev.WaitOne(50); lock(q) while (q.Count > 0) { byte[] r = q.Dequeue(); if (r.Length > 2 && r[0] == 0xF0) { byte[] p = Dec7(r, 1, r.Length - 2); if (p.Length >= 7 && p[0] == 0 && p[1] == 0x59 && p[2] == wantType) { found = p; break; } } } }
    for (int i = 0; i < 20 && midiOutUnprepareHeader(ho, ob, SZ) == 65; i++) Thread.Sleep(10);
    return found; }
  public byte[] Identity() { return Xfer(Env(0x11, new byte[0]), 0x11, 1500); }
  // 0x12 vazio: mesma consulta que o CubeSuite faz ao abrir (captura 003). Sem conteúdo, não escreve nada.
  public byte[] Query12() { return Xfer(Env(0x12, new byte[0]), 0x12, 1500); }
  public byte[] Read(byte mem, uint addr, int len) {
    byte[] c = { mem, (byte)addr, (byte)(addr >> 8), (byte)(addr >> 16), (byte)(addr >> 24), (byte)len, (byte)(len >> 8), (byte)(len >> 16) };
    for (int attempt = 0; attempt < 3; attempt++) { byte[] p = Xfer(Env(0x23, c), 0x23, 1500);
      if (p == null) continue; int clen = p[3] | (p[4] << 8) | (p[5] << 16); if (p.Length != 7 + clen || clen < 8) continue;
      int s = 0; for (int i = 6; i < 6 + clen; i++) s = (s + p[i]) & 0xff; if (p[6 + clen] != (byte)(~s & 0xff)) continue;
      uint ra = (uint)(p[7] | (p[8] << 8) | (p[9] << 16) | (p[10] << 24)); if (p[6] != mem || ra != addr) continue;
      byte[] d = new byte[clen - 8]; Array.Copy(p, 14, d, 0, d.Length); return d; }
    throw new Exception(String.Format("sem resposta valida para leitura mem {0:x2} @0x{1:x8} len {2}", mem, addr, len)); }
  public void Dispose() { closing = true; midiOutClose(ho); midiInReset(hi); foreach (var b in inBufs) midiInUnprepareHeader(hi, b, SZ); midiInClose(hi); }
}
public static class MidiList {
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Auto)] public struct INCAPS { public ushort wMid, wPid; public uint ver; [MarshalAs(UnmanagedType.ByValTStr, SizeConst=32)] public string name; public uint sup; }
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Auto)] public struct OUTCAPS { public ushort wMid, wPid; public uint ver; [MarshalAs(UnmanagedType.ByValTStr, SizeConst=32)] public string name; public ushort tech, voices, notes, chmask; public uint sup; }
  [DllImport("winmm.dll")] static extern uint midiInGetNumDevs(); [DllImport("winmm.dll")] static extern uint midiOutGetNumDevs();
  [DllImport("winmm.dll", CharSet=CharSet.Auto)] static extern uint midiInGetDevCaps(UIntPtr id, out INCAPS c, uint sz);
  [DllImport("winmm.dll", CharSet=CharSet.Auto)] static extern uint midiOutGetDevCaps(UIntPtr id, out OUTCAPS c, uint sz);
  public static string[] Ins() { var l = new List<string>(); for (uint i = 0; i < midiInGetNumDevs(); i++) { INCAPS c; midiInGetDevCaps((UIntPtr)i, out c, (uint)Marshal.SizeOf(typeof(INCAPS))); l.Add(c.name); } return l.ToArray(); }
  public static string[] Outs() { var l = new List<string>(); for (uint i = 0; i < midiOutGetNumDevs(); i++) { OUTCAPS c; midiOutGetDevCaps((UIntPtr)i, out c, (uint)Marshal.SizeOf(typeof(OUTCAPS))); l.Add(c.name); } return l.ToArray(); }
}
"@
$ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
$in = [Array]::FindIndex($ins, [Predicate[string]]{ param($n) $n -match $Match })
$out = [Array]::FindIndex($outs, [Predicate[string]]{ param($n) $n -match $Match })
if ($in -lt 0 -or $out -lt 0) { throw "Pedal não encontrado nas portas MIDI. Nada foi enviado." }
# Dump SOMENTE LEITURA de mem0 (opcode 0x23). Tolerante a falhas: registra erros e continua; para apos 25 erros seguidos.
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss'; $dir = Join-Path $OutDir ("flash-dump-" + $stamp); New-Item -ItemType Directory -Force $dir | Out-Null
$bin = Join-Path $dir ("mem{2:x2}_0x{0:x8}-0x{1:x8}.bin" -f $Start, $End, $Mem); $errLog = Join-Path $dir 'erros.txt'
$c = New-Object CubeRO ([uint32]$in), ([uint32]$out)
$fs = [IO.File]::Open($bin, 'Create'); $consec = 0; $nerr = 0; $t0 = Get-Date
try {
  for ($a = $Start; $a -lt $End; $a += 112) {
    $n = [int][Math]::Min(112, $End - $a)
    try { $d = $c.Read($Mem, [uint32]$a, $n); $consec = 0 }
    catch { $nerr++; $consec++; $d = New-Object byte[] $n; for ($i = 0; $i -lt $n; $i++) { $d[$i] = 0xEE }; Add-Content $errLog ("0x{0:x8} len {1}: {2}" -f $a, $n, $_.Exception.Message) }
    $fs.Write($d, 0, $d.Length)
    if ((($a - $Start) % 0x4000) -lt 112) { "{0:x8} ({1}%) erros={2} t={3}s" -f $a, [int](100 * ($a - $Start) / ($End - $Start)), $nerr, [int]((Get-Date) - $t0).TotalSeconds }
    if ($consec -ge 25) { "PAROU: 25 erros seguidos em 0x{0:x8}" -f $a; break }
  }
} finally { $fs.Close(); $c.Dispose() }
"Concluido. arquivo: $bin  tamanho: " + (Get-Item $bin).Length + " B  erros: $nerr  tempo: " + [int]((Get-Date) - $t0).TotalSeconds + " s"
(Get-FileHash $bin).Hash | Set-Content (Join-Path $dir 'SHA256.txt'); "SHA256 gravado em $dir"


