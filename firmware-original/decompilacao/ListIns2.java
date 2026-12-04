// Lista as instrucoes de maquina da funcao que CONTEM cada endereco (arg0 = saida, demais = enderecos hex).
// Tambem mostra o valor de cada literal carregado por ldr [pc] (para ler constantes float/ponteiros).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;

public class ListIns2 extends GhidraScript {
  @Override public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    for (int k = 1; k < a.length; k++) {
      Address ad = toAddr(Long.parseLong(a[k], 16));
      Function f = getFunctionContaining(ad);
      w.println("== " + a[k] + (f == null ? " sem funcao" : " " + f.getName() + " @" + f.getEntryPoint()));
      if (f == null) continue;
      for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
        String extra = "";
        for (int op = 0; op < i.getNumOperands(); op++) for (Object o : i.getOpObjects(op)) {
          if (o instanceof Address && i.getMnemonicString().startsWith("ldr") || (o instanceof Address && i.getMnemonicString().startsWith("vldr"))) {
            Address la = (Address) o;
            try { int v = getInt(la); extra = String.format("   ; [%s] = 0x%08X = %g", la, v, Float.intBitsToFloat(v)); } catch (Exception e) {}
          }
        }
        w.println(i.getAddress() + "  " + i + extra);
      }
    }
    w.close(); println("LISTINS2 ok");
  }
}
