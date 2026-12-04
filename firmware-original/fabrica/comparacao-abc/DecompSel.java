// postScript: decompila as funcoes nos enderecos dados. Args: saida end1 end2 ...
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class DecompSel extends GhidraScript {
  @Override public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    for (int i = 1; i < a.length; i++) { Function f = getFunctionAt(toAddr(Long.parseLong(a[i], 16)));
      w.println("\n//#### " + a[i]); if (f == null) { w.println("// sem funcao"); continue; }
      DecompileResults r = di.decompileFunction(f, 60, monitor); w.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// falhou"); }
    w.close(); println("DECOMPSEL ok");
  }
}
