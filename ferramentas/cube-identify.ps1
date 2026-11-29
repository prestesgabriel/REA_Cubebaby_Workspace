# Somente leitura: lista portas MIDI e, com -Send, envia APENAS a consulta NameVersion (0x11)
# F0 00 32 45 00 00 00 40 7F F7 (igual ao que o CubeSuite envia ao abrir) e mostra a resposta.
param([switch]$Send, [string]$Match = 'cube|sinco|baby|usb')
Add-Type -TypeDefinition @"
using System; using System.Runtime.InteropServices; using System.Collections.Generic; using System.Threading;
public static class WM {
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Auto)] public struct INCAPS { public ushort wMid, wPid; public uint ver; [MarshalAs(UnmanagedType.ByValTStr, SizeConst=32)] public string name; public uint sup; }
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Auto)] public struct OUTCAPS { public ushort wMid, wPid; public uint ver; [MarshalAs(UnmanagedType.ByValTStr, SizeConst=32)] public string name; public ushort tech, voices, notes, chmask; public uint sup; }
  [StructLayout(LayoutKind.Sequential)] public struct HDR { public IntPtr data; public uint len, rec; public IntPtr user; public uint flags; public IntPtr next, res; public uint off; [MarshalAs(UnmanagedType.ByValArray, SizeConst=4)] public IntPtr[] r2; }
  public delegate void CB(IntPtr h, uint msg, IntPtr inst, IntPtr p1, IntPtr p2);
  [DllImport("winmm.dll")] public static extern uint midiInGetNumDevs();
  [DllImport("winmm.dll")] public static extern uint midiOutGetNumDevs();
  [DllImport("winmm.dll", CharSet=CharSet.Auto)] public static extern uint midiInGetDevCaps(UIntPtr id, out INCAPS c, uint sz);
  [DllImport("winmm.dll", CharSet=CharSet.Auto)] public static extern uint midiOutGetDevCaps(UIntPtr id, out OUTCAPS c, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInOpen(out IntPtr h, uint id, CB cb, IntPtr inst, uint flags);
  [DllImport("winmm.dll")] static extern uint midiInPrepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInAddBuffer(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiInStart(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiInReset(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiInClose(IntPtr h);
  [DllImport("winmm.dll")] static extern uint midiOutOpen(out IntPtr h, uint id, IntPtr cb, IntPtr inst, uint flags);
  [DllImport("winmm.dll")] static extern uint midiOutPrepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutUnprepareHeader(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutLongMsg(IntPtr h, IntPtr hdr, uint sz);
  [DllImport("winmm.dll")] static extern uint midiOutClose(IntPtr h);
  static List<string> got = new List<string>(); static CB keep;
  static void OnIn(IntPtr h, uint msg, IntPtr inst, IntPtr p1, IntPtr p2) {
    if (msg == 0x3C4) { HDR hd = (HDR)Marshal.PtrToStructure(p1, typeof(HDR)); if (hd.rec > 0) { byte[] b = new byte[hd.rec]; Marshal.Copy(hd.data, b, 0, (int)hd.rec); lock(got) got.Add(BitConverter.ToString(b)); } }
  }
  static IntPtr MkHdr(byte[] data, int cap) {
    HDR hd = new HDR(); hd.data = Marshal.AllocHGlobal(cap); if (data != null) Marshal.Copy(data, 0, hd.data, data.Length);
    hd.len = (uint)(data != null ? data.Length : cap); hd.r2 = new IntPtr[4];
    IntPtr p = Marshal.AllocHGlobal(Marshal.SizeOf(typeof(HDR))); Marshal.StructureToPtr(hd, p, false); return p;
  }
  public static string[] Query(uint inId, uint outId, byte[] req, int waitMs) {
    uint sz = (uint)Marshal.SizeOf(typeof(HDR)); IntPtr hi, ho; keep = OnIn;
    uint r = midiInOpen(out hi, inId, keep, IntPtr.Zero, 0x30000); if (r != 0) throw new Exception("midiInOpen " + r);
    IntPtr ib = MkHdr(null, 4096); midiInPrepareHeader(hi, ib, sz); midiInAddBuffer(hi, ib, sz); midiInStart(hi);
    r = midiOutOpen(out ho, outId, IntPtr.Zero, IntPtr.Zero, 0); if (r != 0) { midiInClose(hi); throw new Exception("midiOutOpen " + r); }
    IntPtr ob = MkHdr(req, req.Length); midiOutPrepareHeader(ho, ob, sz); midiOutLongMsg(ho, ob, sz);
    Thread.Sleep(waitMs); midiOutUnprepareHeader(ho, ob, sz); midiOutClose(ho); midiInReset(hi); midiInClose(hi);
    lock(got) return got.ToArray();
  }
}
"@
$ins=@{}; $outs=@{}
for($i=0;$i -lt [WM]::midiInGetNumDevs();$i++){ $c=New-Object WM+INCAPS; [void][WM]::midiInGetDevCaps(([UIntPtr][uint32]$i),[ref]$c,[Runtime.InteropServices.Marshal]::SizeOf($c)); $ins[$i]=$c.name; "MIDI IN  $i : $($c.name)  (MID $($c.wMid) PID $($c.wPid))" }
for($i=0;$i -lt [WM]::midiOutGetNumDevs();$i++){ $c=New-Object WM+OUTCAPS; [void][WM]::midiOutGetDevCaps(([UIntPtr][uint32]$i),[ref]$c,[Runtime.InteropServices.Marshal]::SizeOf($c)); $outs[$i]=$c.name; "MIDI OUT $i : $($c.name)" }
if(-not $Send){ return }
$in=($ins.GetEnumerator()|?{$_.Value -match $Match}|select -first 1).Key
$out=($outs.GetEnumerator()|?{$_.Value -match $Match}|select -first 1).Key
if($in -eq $null -or $out -eq $null){ "Nenhuma porta MIDI do pedal encontrada; nada foi enviado."; return }
$req=[byte[]](0xF0,0x00,0x32,0x45,0x00,0x00,0x00,0x40,0x7F,0xF7)
"Enviando somente NameVersion para OUT $out ($($outs[$out])), ouvindo IN $in ($($ins[$in]))"
[WM]::Query([uint32]$in,[uint32]$out,$req,1500)
