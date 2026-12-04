// postScript: assinatura de cada funcao para comparar variantes (A/B/C) sem depender de enderecos.
// Saida TSV: entrada, bloco, n.instrucoes, hash dos mnemonicos, constantes de periferico (0x40000000-0x5FFFFFFF), textos referenciados.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*; import java.util.*; import java.security.MessageDigest;

public class FuncSig extends GhidraScript {
  @Override public void run() throws Exception {
    PrintWriter w = new PrintWriter(new BufferedWriter(new FileWriter(getScriptArgs()[0])));
    Listing l = currentProgram.getListing();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      StringBuilder m = new StringBuilder(); int n = 0; TreeSet<String> per = new TreeSet<>(), txt = new TreeSet<>();
      for (Instruction i : l.getInstructions(f.getBody(), true)) {
        n++; m.append(i.getMnemonicString()).append(';');
        for (Reference r : i.getReferencesFrom()) {
          Address t = r.getToAddress();
          Data d = l.getDataAt(t);
          if (r.getReferenceType().isData()) {
            try { int v = currentProgram.getMemory().getInt(t); long u = v & 0xffffffffL; if (u >= 0x40000000L && u < 0x60000000L) per.add(String.format("%08X", u)); } catch (Exception e) {}
            if (d != null && d.hasStringValue()) txt.add(String.valueOf(d.getValue()).replace('\t',' '));
          }
        }
        for (int k = 0; k < i.getNumOperands(); k++) for (Object o : i.getOpObjects(k)) if (o instanceof Scalar) { long u = ((Scalar) o).getUnsignedValue(); if (u >= 0x40000000L && u < 0x60000000L) per.add(String.format("%08X", u)); }
      }
      MessageDigest md = MessageDigest.getInstance("SHA-1"); byte[] h = md.digest(m.toString().getBytes());
      StringBuilder hs = new StringBuilder(); for (int k = 0; k < 8; k++) hs.append(String.format("%02x", h[k]));
      var blk = currentProgram.getMemory().getBlock(f.getEntryPoint());
      w.println(f.getEntryPoint() + "\t" + (blk == null ? "?" : blk.getName()) + "\t" + n + "\t" + hs + "\t" + String.join(",", per) + "\t" + String.join(" | ", txt));
    }
    w.close(); println("FUNCSIG ok");
  }
}
