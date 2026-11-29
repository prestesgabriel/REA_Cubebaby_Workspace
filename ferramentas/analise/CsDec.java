// Decompila funcoes do CubeSuite por endereco (args: arquivo_saida addr1 addr2 ...). Tambem lista chamadores diretos de cada uma.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class CsDec extends GhidraScript {
  @Override public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter w = new PrintWriter(new BufferedWriter(new FileWriter(a[0])));
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    for (int i = 1; i < a.length; i++) {
      Address ad = toAddr(Long.parseLong(a[i], 16)); Function f = getFunctionAt(ad); if (f == null) f = getFunctionContaining(ad);
      w.println("\n//#### FUNC " + a[i] + (f == null ? " (nenhuma)" : " " + f.getName() + " size=" + f.getBody().getNumAddresses()));
      if (f == null) continue;
      StringBuilder cs = new StringBuilder(); int n = 0;
      for (Reference r : currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint())) { Function c = getFunctionContaining(r.getFromAddress()); cs.append(c == null ? r.getFromAddress().toString() : c.getName()).append(' '); if (++n > 12) break; }
      w.println("// chamadores: " + cs);
      DecompileResults dr = di.decompileFunction(f, 90, monitor);
      w.println(dr.decompileCompleted() ? dr.getDecompiledFunction().getC() : "// falhou");
    }
    w.close(); println("CSDEC ok");
  }
}
