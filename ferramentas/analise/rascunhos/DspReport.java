// Lista funcoes por contagem de instrucoes VFP e decompila as maiores na faixa do DSP.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DspReport extends GhidraScript {
  static class Row { Function f; int n, vfp, mac; long size; }
  @Override public void run() throws Exception {
    String outPath = getScriptArgs().length > 0 ? getScriptArgs()[0] : "C:\\Windows\\Temp\\dsp.txt";
    PrintWriter w = new PrintWriter(new FileWriter(outPath));
    Listing l = currentProgram.getListing();
    List<Row> rows = new ArrayList<>();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      Row r = new Row(); r.f = f; r.size = f.getBody().getNumAddresses();
      for (Instruction i : l.getInstructions(f.getBody(), true)) {
        r.n++; String m = i.getMnemonicString().toLowerCase();
        if (m.startsWith("v") && !m.startsWith("vpush") && !m.startsWith("vpop")) r.vfp++;
        if (m.startsWith("vmla") || m.startsWith("vfma") || m.startsWith("vmls") || m.startsWith("smla") || m.startsWith("smmla")) r.mac++;
      }
      rows.add(r);
    }
    w.println("funcs=" + rows.size());
    rows.sort((a, b) -> b.vfp - a.vfp);
    w.println("== top 40 por instrucoes VFP: entrada tamanho instr vfp mac chamadores");
    for (int k = 0; k < Math.min(40, rows.size()); k++) {
      Row r = rows.get(k); if (r.vfp == 0) break;
      int callers = 0; for (Reference ref : currentProgram.getReferenceManager().getReferencesTo(r.f.getEntryPoint())) callers++;
      w.printf("%s %5d %5d %4d %3d callers=%d%n", r.f.getEntryPoint(), r.size, r.n, r.vfp, r.mac, callers);
    }
    // funcoes dentro das faixas do DSP
    long[][] ranges = { {0xc0c000L, 0xc0e000L}, {0xc42f00L, 0xc43800L}, {0xc47000L, 0xc47a00L} };
    for (long[] rg : ranges) {
      w.printf("== funcoes em 0x%x-0x%x%n", rg[0], rg[1]);
      for (Row r : rows) { long a = r.f.getEntryPoint().getOffset(); if (a >= rg[0] && a < rg[1]) w.printf("%s size=%d instr=%d vfp=%d mac=%d%n", r.f.getEntryPoint(), r.size, r.n, r.vfp, r.mac); }
      // quantas instrucoes VFP ficaram fora de qualquer funcao?
      int orphan = 0; Address s = toAddr(rg[0]), e = toAddr(rg[1]);
      for (Instruction i : l.getInstructions(new AddressSet(s, e), true)) { if (i.getMnemonicString().toLowerCase().startsWith("v") && getFunctionContaining(i.getAddress()) == null) orphan++; }
      w.println("  instrucoes VFP sem funcao: " + orphan);
    }
    // decompilar as 6 maiores (por vfp) que estejam na faixa 0xc0c000-0xc0e000, senao as maiores no geral
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    int done = 0;
    for (Row r : rows) {
      long a = r.f.getEntryPoint().getOffset(); if (a < 0xc0c000L || a >= 0xc0e000L) continue; if (r.vfp < 10) continue;
      DecompileResults dr = di.decompileFunction(r.f, 60, monitor);
      w.println("\n==================== DECOMPILADO " + r.f.getEntryPoint() + " (vfp=" + r.vfp + ")");
      w.println(dr.decompileCompleted() ? dr.getDecompiledFunction().getC() : "falhou: " + dr.getErrorMessage());
      if (++done >= 6) break;
    }
    w.close(); println("DSPREPORT escrito em " + outPath);
  }
}
