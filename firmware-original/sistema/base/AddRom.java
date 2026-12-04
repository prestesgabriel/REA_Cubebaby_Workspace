// preScript (rodar DEPOIS do BuildMap2): adiciona a ROM do chip lida do pedal (env ROM_DUMP) em 0x0
// e semeia funcoes pela tabela de vetores do Cortex-M. As chamadas do firmware para a ROM passam a
// ser seguidas pela analise automatica do Ghidra.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.nio.file.*;

public class AddRom extends GhidraScript {
  @Override public void run() throws Exception {
    byte[] rom = Files.readAllBytes(Paths.get(System.getenv("ROM_DUMP")));
    Memory mem = currentProgram.getMemory();
    MemoryBlock b = mem.createInitializedBlock("ROM", toAddr(0), new java.io.ByteArrayInputStream(rom), rom.length, monitor, false);
    b.setExecute(true); b.setWrite(false);
    int made = 0;
    // tabela de vetores: [0] = pilha inicial, [1..] = enderecos impares de tratadores (Thumb)
    for (int i = 1; i < 64; i++) {
      long v = (rom[i*4] & 0xffL) | ((rom[i*4+1] & 0xffL) << 8) | ((rom[i*4+2] & 0xffL) << 16) | ((rom[i*4+3] & 0xffL) << 24);
      if ((v & 1) == 0 || v >= rom.length) continue;
      Address a = toAddr(v - 1);
      if (getFunctionAt(a) != null) continue;
      disassemble(a); if (createFunction(a, i == 1 ? "Reset_Handler" : ("vetor_" + i)) != null) made++;
    }
    println("ADDROM ROM de " + rom.length + " B em 0x0; funcoes pela tabela de vetores=" + made);
  }
}
