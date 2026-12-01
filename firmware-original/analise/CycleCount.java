// postScript: estimativa de ciclos (Cortex-M4F, memória sem espera) por bloco básico das funções dadas e das que elas chamam (até 2 níveis).
// Args: <saida.txt> <end1> <end2> ...   Modelo: ALU 1; LDR 2 (LDRD 3); LDM/POP 1+N (+2 se carrega pc); STR 1; STM/PUSH 1+N;
// desvio tomado / BL / BX 3; MUL 1; MLA/MLS 2; SDIV/UDIV 7; VADD/VSUB/VMUL/VABS/VNEG/VMOV/VCMP/VCVT/VMRS 1; VMLA/VMLS/VFMA/VNMLA 3;
// VDIV/VSQRT 14; VLDR/VSTR 2; VLDM/VSTM/VPUSH/VPOP 1+N. Desvio condicional contado como tomado (pior caso de 3) só no fim do bloco.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.block.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*; import java.util.*;

public class CycleCount extends GhidraScript {
  int regs(String op) { int a = op.indexOf('{'), b = op.indexOf('}'); if (a < 0 || b < a) return 1; String s = op.substring(a + 1, b); int n = 0;
    for (String p : s.split(",")) { p = p.trim(); if (p.contains("-")) { String[] r = p.split("-"); try { int x = Integer.parseInt(r[0].replaceAll("\\D", "")), y = Integer.parseInt(r[1].replaceAll("\\D", "")); n += y - x + 1; } catch (Exception e) { n += 1; } } else if (!p.isEmpty()) n++; } return Math.max(n, 1); }
  int ciclos(Instruction i) {
    String m = i.getMnemonicString().toLowerCase().replaceAll("\\.w$", ""), op = i.toString().toLowerCase();
    String base = m.replaceAll("\\.(f32|f64|s32|u32|32|64|w|n)$", "").replaceAll("\\.(f32|f64|s32|u32)$", "");
    if (base.startsWith("vmla") || base.startsWith("vmls") || base.startsWith("vfma") || base.startsWith("vfms") || base.startsWith("vnmla") || base.startsWith("vnmls")) return 3;
    if (base.startsWith("vdiv") || base.startsWith("vsqrt")) return 14;
    if (base.startsWith("vldm") || base.startsWith("vstm") || base.startsWith("vpush") || base.startsWith("vpop")) return 1 + regs(op);
    if (base.startsWith("vldr") || base.startsWith("vstr")) return 2;
    if (base.startsWith("v")) return 1;
    if (base.equals("pop") || base.startsWith("ldm")) return 1 + regs(op) + (op.contains("pc") ? 2 : 0);
    if (base.equals("push") || base.startsWith("stm")) return 1 + regs(op);
    if (base.startsWith("ldrd")) return 3;
    if (base.startsWith("ldr")) return 2;
    if (base.startsWith("str")) return 1;
    if (base.startsWith("sdiv") || base.startsWith("udiv")) return 7;
    if (base.startsWith("mla") || base.startsWith("mls")) return 2;
    if (base.equals("bl") || base.equals("blx") || base.equals("bx") || base.startsWith("b.") || base.equals("b") || base.startsWith("cb")) return 3;
    if (base.startsWith("b") && base.length() <= 4 && !base.startsWith("bic") && !base.startsWith("bfi") && !base.startsWith("bfc")) return 3; // beq, bne...
    return 1;
  }
  @Override public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    BasicBlockModel bm = new BasicBlockModel(currentProgram); Listing l = currentProgram.getListing();
    Deque<Object[]> fila = new ArrayDeque<>(); Set<Address> vistos = new HashSet<>();
    for (int i = 1; i < a.length; i++) fila.add(new Object[]{ toAddr(Long.parseLong(a[i], 16)), 0 });
    while (!fila.isEmpty()) {
      Object[] it = fila.poll(); Address ad = (Address) it[0]; int nivel = (Integer) it[1];
      Function f = getFunctionContaining(ad); if (f == null || !vistos.add(f.getEntryPoint())) continue;
      w.println("\n== " + f.getEntryPoint() + " " + f.getName() + " (nível " + nivel + ")");
      CodeBlockIterator bi = bm.getCodeBlocksContaining(f.getBody(), monitor); int total = 0;
      while (bi.hasNext()) { CodeBlock b = bi.next(); int c = 0, n = 0; List<String> chamadas = new ArrayList<>();
        for (Instruction ins : l.getInstructions(b, true)) { n++; c += ciclos(ins);
          if (ins.getFlowType().isCall()) for (Address t : ins.getFlows()) { Function g = getFunctionAt(t); chamadas.add(t + (g != null ? "(" + g.getName() + ")" : "")); if (nivel < 2) fila.add(new Object[]{ t, nivel + 1 }); } }
        List<String> suc = new ArrayList<>(); CodeBlockReferenceIterator ri = b.getDestinations(monitor);
        while (ri.hasNext()) { CodeBlockReference r = ri.next(); if (!r.getFlowType().isCall()) { Address d = r.getDestinationAddress(); suc.add(d.toString() + (d.compareTo(b.getMinAddress()) <= 0 ? "(VOLTA)" : "")); } }
        total += c;
        w.printf("  bloco %s..%s  instr %3d  ciclos %4d  -> %s%s%n", b.getMinAddress(), b.getMaxAddress(), n, c, String.join(",", suc), chamadas.isEmpty() ? "" : "  chama " + String.join(",", chamadas));
      }
      w.println("  soma dos blocos (sem repetições): " + total);
    }
    w.close(); println("CYCLECOUNT ok");
  }
}
