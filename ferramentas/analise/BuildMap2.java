// preScript: monta o mapa de memoria correto do cubebaby_A (importado como binario em 0xBFFF00) e semeia funcoes.
//   RAM1: arquivo 0x2200..0xA200  -> 0x00804000 (32 KB)
//   RAM2: arquivo 0xA200..0x12100 -> 0x00830400
//   o resto continua em flash (endereco = deslocamento + 0xBFFF00)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.util.*;

public class BuildMap2 extends GhidraScript {
  static final long FB = 0xbfff00L;
  static final long[][] RAM = { {0x2200, 0xa200, 0x804000L}, {0xa200, 0x12100, 0x830400L} };

  long toRun(long off) { for (long[] r : RAM) if (off >= r[0] && off < r[1]) return r[2] + (off - r[0]); return FB + off; }

  @Override public void run() throws Exception {
    Memory mem = currentProgram.getMemory();
    MemoryBlock whole = mem.getBlocks()[0];
    int len = (int) whole.getSize();
    byte[] file = new byte[len];
    mem.getBytes(whole.getStart(), file);
    // separa e remove da flash o trecho que roda na RAM
    mem.split(whole, toAddr(FB + RAM[0][0]));
    MemoryBlock mid = mem.getBlock(toAddr(FB + RAM[0][0]));
    mem.split(mid, toAddr(FB + RAM[1][1]));
    mem.removeBlock(mem.getBlock(toAddr(FB + RAM[0][0])), monitor);
    int i = 1;
    for (long[] r : RAM) {
      byte[] part = Arrays.copyOfRange(file, (int) r[0], (int) r[1]);
      MemoryBlock b = mem.createInitializedBlock("RAMCODE" + (i++), toAddr(r[2]), new java.io.ByteArrayInputStream(part), part.length, monitor, false);
      b.setExecute(true); b.setWrite(false);
    }
    for (MemoryBlock b : mem.getBlocks()) { b.setExecute(true); }
    // substitui a secao cifrada (RAM 0x807000-0x80B000) pelos bytes lidos da RAM do pedal
    { byte[] r = java.nio.file.Files.readAllBytes(java.nio.file.Paths.get(System.getenv("RAM1_DUMP"))); byte[] sec = java.util.Arrays.copyOfRange(r, 0x3000, 0x7000); mem.setBytes(toAddr(0x807000L), sec); for (int q = 0; q < 0x4000; q++) file[0x5200 + q] = sec[q]; println("BUILDMAP2 secao decifrada aplicada"); }
    // sementes: destinos de BL calculados no endereco de execucao + ponteiros impares para PUSH
    TreeSet<Long> seeds = new TreeSet<>();
    for (int o = 0x800; o + 4 <= 0x4f100; o += 2) {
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
      boolean push = ((x >> 8) == 0xb5 && (x & 0xff) != 0) || (x == 0xe92d && (mem.getShort(a.add(2)) & 0x4000) != 0);
      if (!push) continue;
      if (getFunctionContaining(a) != null) continue;
      disassemble(a);
      if (createFunction(a, null) != null) made++;
    }
    println("BUILDMAP funcoes semeadas=" + made);
  }
}
