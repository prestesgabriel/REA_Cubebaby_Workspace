// 1) cria funcoes em todos os destinos de BL (Thumb-2) da imagem; 2) lista por VFP; 3) decompila enderecos dados.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DspReport2 extends GhidraScript {
  @Override public void run() throws Exception {
    String[] args = getScriptArgs();
    PrintWriter w = new PrintWriter(new FileWriter(args[0]));
    Memory mem = currentProgram.getMemory();
    long base = 0xc00000L, end = 0xc4e000L;
    int created = 0, targets = 0;
    TreeSet<Long> tg = new TreeSet<>();
    for (long a = base; a + 4 <= end; a += 2) {
      Address ad = toAddr(a);
      int h1 = mem.getShort(ad) & 0xffff, h2 = mem.getShort(ad.add(2)) & 0xffff;
      if ((h1 & 0xf800) != 0xf000 || (h2 & 0xd000) != 0xd000) continue;
      int S = (h1 >> 10) & 1, i10 = h1 & 0x3ff, J1 = (h2 >> 13) & 1, J2 = (h2 >> 11) & 1, i11 = h2 & 0x7ff;
      int I1 = 1 ^ (J1 ^ S), I2 = 1 ^ (J2 ^ S);
      int imm = (S << 24) | (I1 << 23) | (I2 << 22) | (i10 << 12) | (i11 << 1); if (S == 1) imm |= 0xfe000000;
      long t = a + 4 + imm; if (t >= base && t < end && (t & 1) == 0) tg.add(t);
    }
    targets = tg.size();
    for (long t : tg) {
      Address ta = toAddr(t);
      if (getFunctionAt(ta) != null) continue;
      if (getFunctionContaining(ta) != null) continue;
      disassemble(ta);
      if (createFunction(ta, null) != null) created++;
    }
    w.println("destinos BL=" + targets + " funcoes criadas=" + created + " total=" + currentProgram.getFunctionManager().getFunctionCount());
    Listing l = currentProgram.getListing();
    class Row { Function f; int n, vfp, mac; long size; }
    List<Row> rows = new ArrayList<>();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      Row r = new Row(); r.f = f; r.size = f.getBody().getNumAddresses();
      for (Instruction i : l.getInstructions(f.getBody(), true)) { r.n++; String m = i.getMnemonicString().toLowerCase();
        if (m.startsWith("v") && !m.startsWith("vpush") && !m.startsWith("vpop")) r.vfp++;
        if (m.startsWith("vmla") || m.startsWith("vfma") || m.startsWith("vmls") || m.startsWith("smla") || m.startsWith("smmla") || m.startsWith("smlal")) r.mac++; }
      rows.add(r);
    }
    rows.sort((a, b) -> b.vfp - a.vfp);
    w.println("== top 30 por VFP (entrada tamanho instr vfp mac chamadores)");
    for (int k = 0; k < Math.min(30, rows.size()); k++) { Row r = rows.get(k); if (r.vfp == 0) break; int c = 0; for (var ref : currentProgram.getReferenceManager().getReferencesTo(r.f.getEntryPoint())) c++;
      w.printf("%s %5d %5d %4d %3d callers=%d%n", r.f.getEntryPoint(), r.size, r.n, r.vfp, r.mac, c); }
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    for (int k = 1; k < args.length; k++) {
      Function f = getFunctionAt(toAddr(Long.parseLong(args[k], 16)));
      w.println("\n==================== " + args[k]);
      if (f == null) { w.println("sem funcao"); continue; }
      DecompileResults dr = di.decompileFunction(f, 90, monitor);
      w.println(dr.decompileCompleted() ? dr.getDecompiledFunction().getC() : "falhou: " + dr.getErrorMessage());
    }
    w.close(); println("DSPREPORT2 ok");
  }
}
