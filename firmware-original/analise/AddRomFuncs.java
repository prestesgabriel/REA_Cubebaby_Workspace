// Organiza o projeto v5: (1) cria funcoes nos destinos de chamada que existem na memoria mas ainda
// nao sao funcoes; (2) da nomes as funcoes JA VALIDADAS (ver AGENTS.md). Suposicoes NAO recebem nome.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class AddRomFuncs extends GhidraScript {
  static final long[] EXTRA = {0xad18L,0xadb4L,0xbd7eL,0x1f784L,0x22180L,0x2558cL,0x25674L,0x28fa8L,0x2a000L,0x2a4e4L,0x2b8d0L,0x2c5d8L,0x2c93cL,0x2d834L,0x490bcL,0x6372cL,0x63a50L,0x63f90L,0x643d8L,0x644faL};
  static final Object[][] NAMES = {
    {0x00000040L, "rom_reset"},                       // tabela de vetores da ROM: Reset = 0x41
    {0x00810100L, "boot_entrada_HLKJ"},               // cabecalho HLKJ: entrada 0x810101
    {0x00068c24L, "rom_memset"},
    {0x00804030L, "flash_ler"}, {0x00804092L, "flash_gravar"}, {0x008040daL, "flash_apagar_setor"},
    {0x00c49cb8L, "sysex_tratador"}, {0x00c49f1cL, "preset_salvar_log"},
    {0x008314e0L, "controle_laco_live_preset"}, {0x00831e9cL, "preset_aplicar_no_dsp"}, {0x008319ccL, "leds_atualizar"},
    {0x00831504L, "amp_carregar_bloco_flash"}, {0x00831528L, "ir_carregar_slot_flash"},
    {0x008328f0L, "amp_processar"}, {0x008327c8L, "amp_curva_buscar"}, {0x00832860L, "amp_clipper_suave"}, {0x0083276cL, "amp_biquad_final"},
    {0x0080a5ceL, "biquad_cascata_5coef"}, {0x0080a59cL, "biquad_cascata_7floats"},
    {0x00832484L, "delay_mod_processar"},
    {0x0083568eL, "tarefa_afinador"}, {0x00833bf4L, "afinador_achar_nota"}, {0x00c4d748L, "criar_tarefa_afinador"},
    {0x00c47670L, "modulo_dinamica_comando"}, {0x00c3c4fcL, "eq10_calcular_biquads"},
    {0x00c4bb30L, "modulo_enviar_param_a"}, {0x00c4bcc8L, "modulo_enviar_param_b"}, {0x00c4bda4L, "modulo_enviar_param_c"},
    {0x00c4be2cL, "modulo_enviar_param_d"}, {0x00c4bea8L, "modulo_enviar_param_e"}, {0x00c4bf44L, "modulo_enviar_param_f"},
    {0x00c4bfa6L, "modulo_enviar_param_g"}, {0x00c4bffcL, "modulo_enviar_param_h"}, {0x00c4c0acL, "modulo_enviar_param_i"},
  };

  @Override public void run() throws Exception {
    Listing l = currentProgram.getListing(); var mem = currentProgram.getMemory(); int made = 0;
    // (1) destinos de chamada sem funcao
    Set<Address> targets = new TreeSet<>();
    for (Instruction i : l.getInstructions(true)) {
      if (!i.getFlowType().isCall()) continue;
      for (Address t : i.getFlows()) if (mem.contains(t) && getFunctionAt(t) == null && getFunctionContaining(t) == null) targets.add(t);
    }
    for (Address t : targets) { disassemble(t); if (createFunction(t, null) != null) made++; }
    for (long x : EXTRA) { Address t = toAddr(x); if (getFunctionContaining(t) == null) { disassemble(t); if (createFunction(t, null) != null) made++; } }
    // (2) nomes
    int named = 0; List<String> miss = new ArrayList<>();
    for (Object[] n : NAMES) {
      Function f = getFunctionAt(toAddr((Long) n[0]));
      if (f == null) { miss.add(Long.toHexString((Long) n[0])); continue; }
      f.setName((String) n[1], SourceType.USER_DEFINED); named++;
    }
    println("ADDROMFUNCS destinos sem funcao=" + targets.size() + " criadas=" + made + " nomeadas=" + named + "/" + NAMES.length + " faltando=" + miss);
  }
}
