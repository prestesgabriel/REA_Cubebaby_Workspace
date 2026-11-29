import java.nio.file.*; import java.util.*;
// Compara as assinaturas (FuncSig) de duas variantes: funcoes cujo hash de mnemonicos existe so numa delas.
// Uso: java SigCmp.java sig_X.tsv sig_Y.tsv NomeX NomeY
public class SigCmp {
  record F(String ent, String blk, int n, String h, String per, String txt) {}
  static List<F> load(String p) throws Exception { List<F> L = new ArrayList<>(); for (String s : Files.readAllLines(Paths.get(p))) { String[] c = s.split("\t", -1); L.add(new F(c[0], c[1], Integer.parseInt(c[2]), c[3], c[4], c[5])); } return L; }
  public static void main(String[] a) throws Exception {
    List<F> X = load(a[0]), Y = load(a[1]);
    Map<String, Integer> cy = new HashMap<>(), cx = new HashMap<>();
    for (F f : Y) cy.merge(f.h, 1, Integer::sum); for (F f : X) cx.merge(f.h, 1, Integer::sum);
    TreeSet<String> px = new TreeSet<>(), py = new TreeSet<>();
    for (F f : X) if (!f.per.isEmpty()) px.addAll(Arrays.asList(f.per.split(","))); for (F f : Y) if (!f.per.isEmpty()) py.addAll(Arrays.asList(f.per.split(",")));
    int sx = 0, sy = 0; for (F f : X) if (!cy.containsKey(f.h)) sx++; for (F f : Y) if (!cx.containsKey(f.h)) sy++;
    System.out.printf("%s: %d funcoes, %d sem par em %s | %s: %d funcoes, %d sem par em %s%n", a[2], X.size(), sx, a[3], a[3], Y.size(), sy, a[2]);
    TreeSet<String> ox = new TreeSet<>(px); ox.removeAll(py); TreeSet<String> oy = new TreeSet<>(py); oy.removeAll(px);
    System.out.println("perifericos so em " + a[2] + ": " + ox); System.out.println("perifericos so em " + a[3] + ": " + oy);
    for (int k = 0; k < 2; k++) { List<F> L = k == 0 ? X : Y; Map<String, Integer> other = k == 0 ? cy : cx; String nm = a[2 + k];
      System.out.println("== funcoes so em " + nm + " (entrada bloco ninstr periféricos textos)");
      for (F f : L) if (!other.containsKey(f.h) && f.n >= 4) System.out.println("  " + f.ent + " " + f.blk + " " + f.n + " [" + f.per + "] " + (f.txt.length() > 120 ? f.txt.substring(0, 120) : f.txt)); }
  }
}
