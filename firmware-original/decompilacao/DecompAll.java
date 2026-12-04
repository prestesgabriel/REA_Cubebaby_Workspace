// Decompila TODAS as funcoes para um arquivo de texto (cabecalho por funcao com tamanho, vfp, chamadores).
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class DecompAll extends GhidraScript {
  @Override public void run() throws Exception {
    PrintWriter w = new PrintWriter(new BufferedWriter(new FileWriter(getScriptArgs()[0])));
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    Listing l = currentProgram.getListing(); int ok = 0, fail = 0;
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      if (monitor.isCancelled()) break;
      int vfp = 0, n = 0; for (Instruction i : l.getInstructions(f.getBody(), true)) { n++; if (i.getMnemonicString().toLowerCase().startsWith("v")) vfp++; }
      int callers = 0; for (var r : currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint())) callers++;
      w.println("\n//#### FUNC " + f.getEntryPoint() + " size=" + f.getBody().getNumAddresses() + " instr=" + n + " vfp=" + vfp + " callers=" + callers);
      DecompileResults dr = di.decompileFunction(f, 20, monitor);
      if (dr.decompileCompleted()) { w.println(dr.getDecompiledFunction().getC()); ok++; } else { w.println("// falhou"); fail++; }
    }
    w.close(); println("DECOMPALL ok=" + ok + " fail=" + fail);
  }
}
