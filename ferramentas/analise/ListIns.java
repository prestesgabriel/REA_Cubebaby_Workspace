// Lista as instrucoes de maquina de uma funcao (arg0 = saida, arg1 = endereco hex), sem decompilador.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;

public class ListIns extends GhidraScript {
  @Override public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    for (int k = 1; k < a.length; k++) {
      Function f = getFunctionAt(toAddr(Long.parseLong(a[k], 16)));
      w.println("== " + a[k] + (f == null ? " sem funcao" : " " + f.getName()));
      if (f == null) continue;
      for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) w.println(i.getAddress() + "  " + i);
    }
    w.close(); println("LISTINS ok");
  }
}
