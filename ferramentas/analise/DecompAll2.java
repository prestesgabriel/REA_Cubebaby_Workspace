// Cria funcoes em todo ponteiro impar (palavra do arquivo) que aponte para um PUSH em 0xC00100-0xC4E000; depois decompila tudo.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DecompAll2 extends GhidraScript {
  @Override public void run() throws Exception {
    Memory mem = currentProgram.getMemory();
    TreeSet<Long> tg = new TreeSet<>();
    for (long a = 0xbfff00L; a + 4 <= 0xbfff00L + 0x7b318L; a += 4) {
      long v = mem.getInt(toAddr(a)) & 0xffffffffL;
      if ((v & 1) == 0 || v < 0xc00100L || v >= 0xc4e000L) continue;
      long t = v - 1; int h = mem.getShort(toAddr(t)) & 0xffff; int hi = h >> 8;
      if (hi == 0xb5 || hi == 0xb4 || h == 0xe92d || hi == 0xb0 && false) tg.add(t);
    }
    int created = 0, had = 0;
    for (long t : tg) { Address ta = toAddr(t); if (getFunctionAt(ta) != null) { had++; continue; }
      if (getFunctionContaining(ta) != null) { /* dentro de outra funcao: cria mesmo assim */ }
      disassemble(ta); if (createFunction(ta, null) != null) created++; }
    println("ptr-targets=" + tg.size() + " ja existiam=" + had + " criadas=" + created + " total=" + currentProgram.getFunctionManager().getFunctionCount());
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
    w.close(); println("DECOMPALL2 ok=" + ok + " fail=" + fail);
  }
}
