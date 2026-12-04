// preScript: mapa de memoria completo do cubebaby_A (importado como binario em 0xBFFF00).
//   RAM3: arquivo 0x0410..0x2100 -> 0x00810000 (descrito no cabecalho HLKJ: carga 0x810000, entrada 0x810101, origem 0x310(+0x100), tam 0x1CF0)
//   RAM1: arquivo 0x2230..0xA200 -> 0x00804030 (cabecalho TB20 de 0x30 B em 0x2200 nao e carregado)
//         0x807000..0x80B000 vem CIFRADO no arquivo: substituido pelos bytes lidos da RAM do pedal (env RAM1_DUMP)
//   RAM2: arquivo 0xA200..0x12100 -> 0x00830400
//   resto: flash, endereco = deslocamento + 0xBFFF00
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.util.*;

public class BuildMap3 extends GhidraScript {
  static final long FB = 0xbfff00L;
  static final long[][] RAM = { {0x0410, 0x2100, 0x810000L}, {0x2230, 0xa200, 0x804030L}, {0xa200, 0x12100, 0x830400L} };
  long toRun(long off) { for (long[] r : RAM) if (off >= r[0] && off < r[1]) return r[2] + (off - r[0]); return FB + off; }

  @Override public void run() throws Exception {
    Memory mem = currentProgram.getMemory();
    MemoryBlock whole = mem.getBlocks()[0];
    int len = (int) whole.getSize();
    byte[] file = new byte[len];
    mem.getBytes(whole.getStart(), file);
    // aplica a secao decifrada (arquivo 0x5200..0x9200 = RAM 0x807000..0x80B000)
    byte[] r = java.nio.file.Files.readAllBytes(java.nio.file.Paths.get(System.getenv("RAM1_DUMP")));
    System.arraycopy(r, 0x3000, file, 0x5200, 0x4000);
    // remove da flash os trechos que rodam na RAM: [0x410,0x2100) e [0x2200,0x12100)
    long[] cuts = { 0x410, 0x2100, 0x2200, 0x12100 };
    for (long c : cuts) { MemoryBlock b = mem.getBlock(toAddr(FB + c)); if (b != null && !b.getStart().equals(toAddr(FB + c))) mem.split(b, toAddr(FB + c)); }
    mem.removeBlock(mem.getBlock(toAddr(FB + 0x410)), monitor);
    mem.removeBlock(mem.getBlock(toAddr(FB + 0x2200)), monitor);
    int i = 1;
    for (long[] rr : RAM) {
      byte[] part = Arrays.copyOfRange(file, (int) rr[0], (int) rr[1]);
      MemoryBlock b = mem.createInitializedBlock("RAMCODE" + (i++), toAddr(rr[2]), new java.io.ByteArrayInputStream(part), part.length, monitor, false);
      b.setExecute(true); b.setWrite(false);
    }
    for (MemoryBlock b : mem.getBlocks()) b.setExecute(true);
    TreeSet<Long> seeds = new TreeSet<>();
    seeds.add(0x810100L); // entrada declarada no cabecalho HLKJ (0x810101)
    for (int o = 0x410; o + 4 <= 0x4f100; o += 2) {
      if (o >= 0x2100 && o < 0x2230) continue;
      int h1 = (file[o] & 0xff) | ((file[o + 1] & 0xff) << 8), h2 = (file[o + 2] & 0xff) | ((file[o + 3] & 0xff) << 8);
      if ((h1 & 0xf800) != 0xf000 || (h2 & 0xd000) != 0xd000) continue;
      int S = (h1 >> 10) & 1, i10 = h1 & 0x3ff, J1 = (h2 >> 13) & 1, J2 = (h2 >> 11) & 1, i11 = h2 & 0x7ff;
      int imm = (S << 24) | ((1 ^ (J1 ^ S)) << 23) | ((1 ^ (J2 ^ S)) << 22) | (i10 << 12) | (i11 << 1);
      if (S == 1) imm |= 0xfe000000;
      seeds.add(toRun(o) + 4 + imm);
    }
    for (int o = 0; o + 4 <= len; o += 4) {
      long v = (file[o] & 0xffL) | ((file[o + 1] & 0xffL) << 8) | ((file[o + 2] & 0xffL) << 16) | ((file[o + 3] & 0xffL) << 24);
      if ((v & 1) == 1) seeds.add(v - 1);
    }
    int made = 0;
    for (long t : seeds) {
      Address a = toAddr(t);
      if ((t & 1) != 0 || !mem.contains(a) || !mem.contains(a.add(3))) continue;
      int x = mem.getShort(a) & 0xffff;
      boolean push = ((x >> 8) == 0xb5 && (x & 0xff) != 0) || (x == 0xe92d && (mem.getShort(a.add(2)) & 0x4000) != 0) || t == 0x810100L;
      if (!push || getFunctionContaining(a) != null) continue;
      disassemble(a);
      if (createFunction(a, t == 0x810100L ? "entrada_HLKJ" : null) != null) made++;
    }
    println("BUILDMAP3 blocos RAM3/RAM1/RAM2 criados; funcoes semeadas=" + made);
  }
}
