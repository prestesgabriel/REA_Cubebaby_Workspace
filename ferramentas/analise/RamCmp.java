import java.nio.file.*; import java.nio.*; import java.util.*;
// Compara 2 leituras da RAM do pedal (0x800000..) para estimar memória livre e achar contadores.
// Uso: java RamCmp.java <leitura1.bin> <leitura2.bin> <segundos entre as leituras>
public class RamCmp {
  static final long BASE = 0x800000L;
  public static void main(String[] a) throws Exception {
    byte[] x = Files.readAllBytes(Paths.get(a[0])), y = Files.readAllBytes(Paths.get(a[1])); double dt = Double.parseDouble(a[2]);
    int n = Math.min(x.length, y.length);
    System.out.printf("tamanho %d B (0x%X..0x%X), intervalo %.0f s%n", n, BASE, BASE + n, dt);
    // 1) páginas de 4 KB: bytes que mudaram, bytes zero, bytes A5/CC/FF
    System.out.println("== por página de 4 KB: mudaram / zero (nas 2) / padrão de pilha A5 / FF");
    long zTot = 0, mudTot = 0;
    for (int p = 0; p < n; p += 4096) {
      int e = Math.min(n, p + 4096), mud = 0, z = 0, a5 = 0, ff = 0;
      for (int i = p; i < e; i++) { if (x[i] != y[i]) mud++; if (x[i] == 0 && y[i] == 0) z++; if ((x[i] & 0xff) == 0xa5 && (y[i] & 0xff) == 0xa5) a5++; if ((x[i] & 0xff) == 0xff && (y[i] & 0xff) == 0xff) ff++; }
      zTot += z; mudTot += mud;
      System.out.printf("  0x%06X  mud %5d  zero %5d  A5 %5d  FF %5d%n", BASE + p, mud, z, a5, ff);
    }
    System.out.printf("total: mudaram %d B; zero nas 2 leituras %d B (%.1f%%)%n", mudTot, zTot, 100.0 * zTot / n);
    // 2) trechos contínuos >= 1 KB que ficam iguais e com um único valor (0x00, 0xA5, 0xCC, 0xFF) nas 2 leituras
    System.out.println("== trechos constantes >= 1 KB (candidatos a livre) [início, tamanho, valor]");
    long livre = 0;
    for (int i = 0; i < n; ) {
      int v = x[i] & 0xff, j = i;
      while (j < n && (x[j] & 0xff) == v && (y[j] & 0xff) == v) j++;
      if (j - i >= 1024 && (v == 0 || v == 0xa5 || v == 0xcc || v == 0xff)) { System.out.printf("  0x%06X  %6d B  0x%02X%n", BASE + i, j - i, v); livre += j - i; }
      i = Math.max(j, i + 1);
    }
    System.out.printf("soma dos trechos constantes: %d B (%.1f KB)%n", livre, livre / 1024.0);
    // 3) contadores: palavras de 32 bits que cresceram de forma plausível
    ByteBuffer bx = ByteBuffer.wrap(x).order(ByteOrder.LITTLE_ENDIAN), by = ByteBuffer.wrap(y).order(ByteOrder.LITTLE_ENDIAN);
    List<long[]> cont = new ArrayList<>();
    for (int i = 0; i + 4 <= n; i += 4) { long u = bx.getInt(i) & 0xffffffffL, v = by.getInt(i) & 0xffffffffL; long d = v - u; if (d > 0 && d < 2_000_000_000L && u > 0) cont.add(new long[]{i, u, v, d}); }
    cont.sort((p, q) -> Long.compare(q[3], p[3]));
    System.out.println("== palavras que cresceram (maiores incrementos) [endereço, antes, depois, por segundo]");
    for (int k = 0; k < Math.min(40, cont.size()); k++) { long[] c = cont.get(k); System.out.printf("  0x%06X  %10d -> %10d   %.1f/s%n", BASE + c[0], c[1], c[2], c[3] / dt); }
  }
}
