# Backup SOMENTE LEITURA do Cube Baby via USB-MIDI (winmm, nada a instalar).
# Envia apenas: 0x11 (identidade) e 0x23 (ler memória). Nunca envia 0x21/0x22/0x24.
# Protocolo conforme MrGariZack/cubecontrol (MIT): F0 + 7bit(00 59 tipo lenLE24 conteudo ~soma8) + F7.
param([string[]]$Ranges, [switch]$Send, [string]$Match = 'USB-Midi')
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
  // Pedido 0x24 = SOMA DE 16 BITS de uma regiao (conforme CubeSuite FUN_00503550/FUN_00503810). Carga: mem(1)+end(4 LE)+tam(4 LE). Resposta: mem(1)+end(4)+tam(3)+soma(2).
  public static byte[] Frame24(byte mem, uint addr, uint len) { byte[] c = { mem, (byte)addr, (byte)(addr >> 8), (byte)(addr >> 16), (byte)(addr >> 24), (byte)len, (byte)(len >> 8), (byte)(len >> 16), (byte)(len >> 24) }; return Env(0x24, c); }
  public int Sum(byte mem, uint addr, uint len) { byte[] r = Xfer(Frame24(mem, addr, len), 0x24, 30000); if (r == null) throw new Exception("sem resposta ao 0x24"); int clen = r[3] | (r[4] << 8) | (r[5] << 16); if (clen < 11) throw new Exception("resposta curta " + clen); return r[6 + 8] | (r[6 + 9] << 8); }  // Diagnostico: envia o mesmo quadro 0x24 e devolve TODAS as respostas recebidas (qualquer tipo), decodificadas, em hexadecimal.
  public List<string> SumRaw(byte mem, uint addr, uint len, int ms) { lock(q) q.Clear(); byte[] msg = Frame24(mem, addr, len); IntPtr ob = MkHdr(msg, msg.Length); midiOutPrepareHeader(ho, ob, SZ); midiOutLongMsg(ho, ob, SZ);
    var res = new List<string>(); DateTime end = DateTime.Now.AddMilliseconds(ms);
    while (DateTime.Now < end) { ev.WaitOne(100); lock(q) while (q.Count > 0) { byte[] r = q.Dequeue(); string raw = BitConverter.ToString(r).Replace("-", " "); string dec = ""; if (r.Length > 2 && r[0] == 0xF0) { byte[] p = Dec7(r, 1, r.Length - 2); dec = " | decodificado: " + BitConverter.ToString(p).Replace("-", " "); } res.Add("RECEBIDO: " + raw + dec); } }
    for (int i = 0; i < 20 && midiOutUnprepareHeader(ho, ob, SZ) == 65; i++) Thread.Sleep(10); return res; }  public void Dispose() { closing = true; midiOutClose(ho); midiInReset(hi); foreach (var b in inBufs) midiInUnprepareHeader(hi, b, SZ); midiInClose(hi); }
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
# Soma de 16 bits (0x24) de regioes. SEM -Send: so mostra os bytes do quadro (nao abre a porta MIDI, nao envia nada). -Send: DESATIVADO (09/12/2026).
foreach ($r in ($Ranges -join ',' -split ',' | Where-Object { $_ })) {
  $addr = [Convert]::ToUInt32(($r -split ':')[0], 16); $len = [uint32](($r -split ':')[1])
  $fr = [CubeRO]::Frame24(0, $addr, $len)
  "pedido 0x24 mem 00 @0x{0:x8} tam {1}: {2}" -f $addr, $len, (($fr | % { $_.ToString('x2') }) -join ' ')
}
# 09/12/2026: envio desativado de vez (0x24 e PROIBIDO pelo AGENTS.md). O script so mostra os quadros.
if ($Send) { throw '0x24 e PROIBIDO (AGENTS.md): -Send foi desativado neste script legado. Nada foi enviado.' }
if ($false) {
  $ins = [MidiList]::Ins(); $outs = [MidiList]::Outs()
  $in = [Array]::FindIndex($ins, [Predicate[string]]{ param($n) $n -match $Match }); $po = [Array]::FindIndex($outs, [Predicate[string]]{ param($n) $n -match $Match })
  if ($in -lt 0 -or $po -lt 0) { throw "Pedal nao encontrado. Nada enviado." }
  $c = New-Object CubeRO ([uint32]$in), ([uint32]$po)
  try { foreach ($r in ($Ranges -join ',' -split ',' | Where-Object { $_ })) { $addr = [Convert]::ToUInt32(($r -split ':')[0], 16); $len = [uint32](($r -split ':')[1]); $lst = $c.SumRaw(0, $addr, $len, 8000); if ($lst.Count -eq 0) { "sem NENHUM byte de resposta em 8 s" } else { $lst } } } finally { $c.Dispose() }
} else { "(modo so-mostrar: nada foi enviado; use -Send com OK explicito)" }

