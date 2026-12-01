// Acha funcoes do CubeSuite que usam textos de atualizacao e as decompila.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class CsReport extends GhidraScript {
  @Override public void run() throws Exception {
    PrintWriter w = new PrintWriter(new BufferedWriter(new FileWriter(getScriptArgs()[0])));
    String[] keys = { "Erase sector failed", "header crc mismatch", "Get checksum failed", "enter update mode", "File header checksum", "address not follow", "Checksum error,calc", "FLASH start address", "Erase 0x", "Failed to erase", "NAND Checksum", "Recovery failure", "factory", "write_song_file" };
    Listing l = currentProgram.getListing(); ReferenceManager rm = currentProgram.getReferenceManager();
    Set<Function> funcs = new LinkedHashSet<>();
    for (Data d : l.getDefinedData(true)) {
      if (!d.hasStringValue()) continue; String s; try { s = String.valueOf(d.getValue()); } catch (Exception e) { continue; }
      for (String k : keys) {
        if (s.contains(k)) {
          w.println("STRING @" + d.getAddress() + " \"" + (s.length() > 90 ? s.substring(0, 90) : s) + "\"");
          for (Reference r : rm.getReferencesTo(d.getAddress())) { Function f = getFunctionContaining(r.getFromAddress()); w.println("   <- " + r.getFromAddress() + (f == null ? "" : "  in " + f.getName() + " size=" + f.getBody().getNumAddresses())); if (f != null) funcs.add(f); }
          break;
        }
      }
    }
    w.println("\nfuncoes distintas: " + funcs.size());
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram); int n = 0;
    for (Function f : funcs) {
      if (n++ >= 16) break;
      w.println("\n//#### FUNC " + f.getName() + " @" + f.getEntryPoint() + " size=" + f.getBody().getNumAddresses());
      DecompileResults dr = di.decompileFunction(f, 60, monitor);
      w.println(dr.decompileCompleted() ? dr.getDecompiledFunction().getC() : "// falhou");
    }
    w.close(); println("CSREPORT ok funcs=" + funcs.size());
  }
}
