// UpTool: ferramenta OFFLINE para o firmware cubebaby_A (.up). Nao fala com o pedal.
// Uso (java UpTool.java <comando> ...):
//   info    <arquivo.up>                         mostra cabecalho, tamanho e confere o CRC-16 do corpo
//   extrair <arquivo.up> amp|ir <n> <saida.bin>   copia o setor de 4 KB do amp n (0-8) ou IR n (0-7)
//   inserir <arquivo.up> amp|ir <n> <entrada.bin> <saida.up>
//                                                 troca o setor (4096 B) e recalcula o CRC; NUNCA sobrescreve a entrada
//   autoteste <arquivo.up>                        extrai e reinsere todos os setores sem mudar nada: o resultado
//                                                 precisa ser identico ao original (byte a byte e SHA-256)
// Regras de seguranca embutidas: so aceita setores de amp (flash 0x60000-0x68FFF) e de IR (0x69000-0x70FFF);
// nunca altera codigo, cabecalho (exceto o campo de CRC em 0x14), presets ou setores de sistema.
import java.nio.file.*; import java.security.MessageDigest; import java.util.*;

public class UpTool {
  static final int HDR = 0x100;                 // deslocamento do arquivo = endereco de flash + 0x100
  static final int AMP0 = 0x60000, IR0 = 0x69000, SECT = 0x1000;

  static int crc16(byte[] d, int s, int e) { int c = 0xffff; for (int i = s; i < e; i++) { c ^= (d[i] & 0xff) << 8; for (int k = 0; k < 8; k++) c = ((c & 0x8000) != 0) ? ((c << 1) ^ 0x1021) & 0xffff : (c << 1) & 0xffff; } return c; }
  static int u32(byte[] d, int o) { return (d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24); }
  static String sha(byte[] d) throws Exception { StringBuilder s = new StringBuilder(); for (byte b : MessageDigest.getInstance("SHA-256").digest(d)) s.append(String.format("%02x", b)); return s.toString(); }

  static void check(byte[] up) {
    if (!(up[0]=='C'&&up[1]=='O'&&up[2]=='N'&&up[3]=='F'&&up[4]=='I'&&up[5]=='G')) throw new RuntimeException("nao e um .up (falta 'CONFIG')");
    if (u32(up, 0x48) != up.length) throw new RuntimeException("tamanho no cabecalho (0x48) diferente do arquivo");
    if (u32(up, 0x10) != up.length - HDR) throw new RuntimeException("tamanho do corpo (0x10) inconsistente");
  }
  static int sectorOffset(String kind, int n) {
    if (kind.equals("amp")) { if (n < 0 || n > 8) throw new RuntimeException("amp deve ser 0-8"); return HDR + AMP0 + n * SECT; }
    if (kind.equals("ir"))  { if (n < 0 || n > 7) throw new RuntimeException("ir deve ser 0-7");  return HDR + IR0 + n * SECT; }
    throw new RuntimeException("tipo deve ser amp ou ir");
  }
  static void setCrc(byte[] up) { int c = crc16(up, HDR, up.length); up[0x14] = (byte) c; up[0x15] = (byte) (c >> 8); }

  public static void main(String[] a) throws Exception {
    if (a.length < 2) { System.out.println("uso: info | extrair | inserir | autoteste (ver cabecalho do arquivo)"); return; }
    byte[] up = Files.readAllBytes(Paths.get(a[1])); check(up);
    switch (a[0]) {
      case "info": {
        int stored = (up[0x14]&0xff)|((up[0x15]&0xff)<<8), calc = crc16(up, HDR, up.length);
        System.out.printf("arquivo %d B | corpo %d B | CRC gravado 0x%04x | CRC calculado 0x%04x => %s%n", up.length, up.length-HDR, stored, calc, stored==calc?"OK":"DIFERENTE");
        System.out.printf("SHA-256 %s%n", sha(up));
        for (int n = 0; n < 9; n++) { int o = sectorOffset("amp", n); System.out.printf("amp %d: arquivo 0x%05x (flash 0x%05x) cab %02x %02x%n", n, o, o-HDR, up[o]&0xff, up[o+1]&0xff); }
        break; }
      case "extrair": {
        int o = sectorOffset(a[2], Integer.parseInt(a[3])); Path out = Paths.get(a[4]);
        if (Files.exists(out)) throw new RuntimeException("saida ja existe, nao sobrescrevo: " + out);
        Files.write(out, Arrays.copyOfRange(up, o, o + SECT)); System.out.printf("extraido %s %s (4096 B) de 0x%05x -> %s%n", a[2], a[3], o, out); break; }
      case "inserir": {
        int o = sectorOffset(a[2], Integer.parseInt(a[3])); byte[] in = Files.readAllBytes(Paths.get(a[4])); Path out = Paths.get(a[5]);
        if (in.length != SECT) throw new RuntimeException("o setor deve ter exatamente 4096 B (tem " + in.length + ")");
        if (Files.exists(out) || out.toAbsolutePath().equals(Paths.get(a[1]).toAbsolutePath())) throw new RuntimeException("saida ja existe ou e a entrada; nao sobrescrevo");
        byte[] mod = up.clone(); System.arraycopy(in, 0, mod, o, SECT); setCrc(mod);
        int dif = 0; for (int i = 0; i < up.length; i++) if (mod[i] != up[i] && !(i == 0x14 || i == 0x15) && (i < o || i >= o + SECT)) dif++;
        if (dif != 0) throw new RuntimeException("ERRO interno: mudou fora do setor (" + dif + " B)");
        Files.write(out, mod); System.out.printf("gravado %s com %s %s trocado; CRC novo 0x%04x%n", out, a[2], a[3], crc16(mod, HDR, mod.length)); break; }
      case "autoteste": {
        byte[] mod = up.clone(); Path tmp = Files.createTempDirectory("uptool");
        for (String k : new String[]{"amp", "ir"}) for (int n = 0; n < (k.equals("amp") ? 9 : 8); n++) { int o = sectorOffset(k, n); byte[] s = Arrays.copyOfRange(mod, o, o + SECT); Path p = tmp.resolve(k + n + ".bin"); Files.write(p, s); byte[] r = Files.readAllBytes(p); System.arraycopy(r, 0, mod, o, SECT); }
        setCrc(mod);
        boolean same = Arrays.equals(mod, up);
        System.out.printf("autoteste: 17 setores extraidos e reinseridos, CRC recalculado => %s (SHA original %s / resultado %s)%n", same ? "IDENTICO" : "DIFERENTE", sha(up).substring(0, 16), sha(mod).substring(0, 16));
        if (!same) System.exit(1); break; }
      default: System.out.println("comando desconhecido");
    }
  }
}
