import java.nio.file.*; import java.util.*;
public class BaseFind {
  public static void main(String[] a) throws Exception {
    byte[] d = Files.readAllBytes(Paths.get(a[0]));
    int n = d.length;
    // string starts: printable run >=5 preceded by 0 byte
    TreeSet<Integer> st = new TreeSet<>();
    int i = 0;
    while (i < n) {
      if (d[i] >= 0x20 && d[i] < 0x7f && (i == 0 || d[i-1] == 0)) {
        int j = i; while (j < n && d[j] >= 0x20 && d[j] < 0x7f) j++;
        if (j - i >= 5 && j < n && d[j] == 0) st.add(i);
        i = j;
      } else i++;
    }
    System.out.println("strings=" + st.size());
    // words in plausible range
    Map<Long,Integer> hist = new HashMap<>();
    int cnt = 0;
    for (int o = 0; o + 4 <= n; o += 4) {
      long w = (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);
      if (w < 0x400000L || w > 0x1000000L) continue;
      cnt++;
      for (int s : st) { long b = w - s; if (b >= 0) hist.merge(b, 1, Integer::sum); }
    }
    System.out.println("words in range=" + cnt);
    hist.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(12)
      .forEach(e -> System.out.printf("base=0x%08x hits=%d%n", e.getKey(), e.getValue()));
  }
}
