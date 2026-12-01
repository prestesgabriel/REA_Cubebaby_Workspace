import java.nio.file.*; import java.nio.*;
// Confere as verificacoes que a ROM faz ao ligar (FUN_000679b4 / FUN_00067a84 / FUN_00067ab8, decompilado v6):
//  - cabecalho HLKJ (0x5C B) com CRC-16 (init 0xFFFF) guardado em +0x5C; tenta base 0 e depois base 0x1000 (copia reserva)
//  - marca 13 14 em base+0x7FE
//  - secao de boot: CRC-16 dos bytes [base+hdr[0xC], +hdr[0x10]) comparado com hdr[0x14]
// Flash = arquivo .up - 0x100.
public class BootChk {
  static int crc(byte[] b,int s,int n){int c=0xFFFF;for(int i=s;i<s+n;i++){c^=(b[i]&0xff)<<8;for(int k=0;k<8;k++)c=(c&0x8000)!=0?((c<<1)^0x1021)&0xFFFF:(c<<1)&0xFFFF;}return c;}
  public static void main(String[] a) throws Exception {
    for (String f : a) {
      byte[] u = Files.readAllBytes(Paths.get(f)); byte[] fl = java.util.Arrays.copyOfRange(u, 0x100, u.length);
      ByteBuffer bb = ByteBuffer.wrap(fl).order(ByteOrder.LITTLE_ENDIAN);
      System.out.println("== " + Paths.get(f).getFileName());
      for (int base : new int[]{0, 0x1000}) {
        if (base + 0x800 > fl.length) continue;
        String magic = new String(fl, base, 4, "ISO-8859-1");
        int c = crc(fl, base, 0x5c), gravado = bb.getInt(base + 0x5c) & 0xffff;
        System.out.printf("  base 0x%X: magic '%s' | CRC cabecalho calc 0x%04X gravado 0x%04X %s | marca 7FE: %02X %02X%n", base, magic.replaceAll("[^ -~]", "."), c, gravado, c == gravado ? "OK" : "DIFERENTE", fl[base + 0x7fe], fl[base + 0x7ff]);
        int dst = bb.getInt(base + 4), ent = bb.getInt(base + 8), src = bb.getInt(base + 0xc), len = bb.getInt(base + 0x10), crcBoot = bb.getInt(base + 0x14) & 0xffff;
        System.out.printf("    carga 0x%X entrada 0x%X origem 0x%X tam 0x%X | +0x18 0x%X +0x1C 0x%X | +0x2C flags 0x%X (bit0 = cifrado)%n", dst, ent, src, len, bb.getInt(base + 0x18), bb.getInt(base + 0x1c), bb.getInt(base + 0x2c));
        if (src + base + len <= fl.length && len > 0 && len < 0x100000) { int cb = crc(fl, base + src, len); System.out.printf("    CRC secao de boot calc 0x%04X gravado 0x%04X %s%n", cb, crcBoot, cb == crcBoot ? "OK" : "DIFERENTE"); }
        StringBuilder s = new StringBuilder(); for (int i = 0; i < 0x60; i += 4) s.append(String.format("%08X ", bb.getInt(base + i))); System.out.println("    cabecalho: " + s);
      }
    }
  }
}
