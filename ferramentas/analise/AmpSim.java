// Simulador offline do amp do Cube Baby (reproduz FUN_008328f0 com os dados de um bloco de amp).
// Uso: java AmpSim.java <arquivo> <base_do_setor_do_amp0 em hex> <saida.json>
//   .up: base 0x60100 ; dump mem4 (0xC00000..): base 0x60000
// Calcula, para os 9 amps: resposta dos filtros de entrada (+0x50) e saida (+0x51C) por DOIS metodos
// (formula analitica e impulso + DFT) e a curva de transferencia; grava JSON para o relatorio.
import java.nio.file.*; import java.util.*;

public class AmpSim {
  static byte[] d;
  static float f(int o) { return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
  static final double FS = 96000.0; // 48 kHz x sobreamostragem 2x (SUPOSICAO: taxa base 48 kHz)

  // cascata de biquads: y = b0 x + b1 x1 + b2 x2 - a1 y1 - a2 y2 ; passo em bytes entre etapas
  static double[][] sections(int off, int n, int stride) { double[][] s = new double[n][5]; for (int i = 0; i < n; i++) for (int j = 0; j < 5; j++) s[i][j] = f(off + i * stride + j * 4); return s; }
  static double magAnalytic(double[][] s, double fr) { double w = 2 * Math.PI * fr / FS; double re = 1, im = 0;
    for (double[] c : s) { if (c[0]==0&&c[1]==0&&c[2]==0&&c[3]==0&&c[4]==0) continue;
      double nr = c[0] + c[1]*Math.cos(w) + c[2]*Math.cos(2*w), ni = -c[1]*Math.sin(w) - c[2]*Math.sin(2*w);
      double dr = 1 + c[3]*Math.cos(w) + c[4]*Math.cos(2*w), di = -c[3]*Math.sin(w) - c[4]*Math.sin(2*w);
      double hr = (nr*dr + ni*di)/(dr*dr+di*di), hi = (ni*dr - nr*di)/(dr*dr+di*di);
      double tr = re*hr - im*hi; im = re*hi + im*hr; re = tr; }
    return Math.hypot(re, im); }
  static double[] impulse(double[][] s, int n) { double[] x = new double[n]; x[0] = 1;
    for (double[] c : s) { if (c[0]==0&&c[1]==0&&c[2]==0&&c[3]==0&&c[4]==0) continue; double x1=0,x2=0,y1=0,y2=0; double[] y = new double[n];
      for (int i = 0; i < n; i++) { double v = c[0]*x[i] + c[1]*x1 + c[2]*x2 - c[3]*y1 - c[4]*y2; x2=x1; x1=x[i]; y2=y1; y1=v; y[i]=v; } x = y; }
    return x; }
  static double magDFT(double[] h, double fr) { double w = 2*Math.PI*fr/FS, re=0, im=0; for (int i=0;i<h.length;i++){ re+=h[i]*Math.cos(w*i); im-=h[i]*Math.sin(w*i);} return Math.hypot(re,im); }
  static double curve(int b, double x) { // FUN_008327c8: indice = |x|*256, interpolacao linear, impar (espelhada)
    double ax = Math.abs(x); int i = (int)(ax*256); double v; if (i < 255) { double fr = ax*256 - i; v = fr*f(b+0x11C+(i+1)*4) + (1-fr)*f(b+0x11C+i*4); } else v = f(b+0x11C+0x3FC); return x < 0 ? -v : v; }

  public static void main(String[] a) throws Exception {
    d = Files.readAllBytes(Paths.get(a[0])); int base = Integer.decode(a[1]);
    double[] freqs = new double[60]; for (int i = 0; i < 60; i++) freqs[i] = 20 * Math.pow(20000.0/20, i/59.0);
    StringBuilder js = new StringBuilder("{\"freqs\":" + Arrays.toString(freqs) + ",\"amps\":[");
    double worst = 0;
    for (int k = 0; k < 9; k++) {
      int b = base + k * 0x1000;
      double[][] pre = sections(b + 0x50, 10, 20), post = sections(b + 0x51C, 10, 20);
      double[] hp = impulse(pre, 16384), hq = impulse(post, 16384);
      StringBuilder p1 = new StringBuilder(), p2 = new StringBuilder(); double maxd = 0;
      for (double fr : freqs) { double A = 20*Math.log10(magAnalytic(pre, fr)+1e-12), B = 20*Math.log10(magDFT(hp, fr)+1e-12), C = 20*Math.log10(magAnalytic(post, fr)+1e-12), D = 20*Math.log10(magDFT(hq, fr)+1e-12);
        maxd = Math.max(maxd, Math.max(Math.abs(A-B), Math.abs(C-D))); p1.append(String.format(Locale.ROOT, "%.2f,", A)); p2.append(String.format(Locale.ROOT, "%.2f,", C)); }
      worst = Math.max(worst, maxd);
      StringBuilder cv = new StringBuilder(); for (int i = 0; i < 256; i++) cv.append(String.format(Locale.ROOT, "%.5f,", f(b+0x11C+i*4)));
      StringBuilder g1 = new StringBuilder(), g2 = new StringBuilder(); for (int i = 0; i < 8; i++) { g1.append(String.format(Locale.ROOT, "%.5g,", f(b+0xC+i*4)*f(b+0x118))); g2.append(String.format(Locale.ROOT, "%.5g,", f(b+0x2C+i*4))); }
      js.append(String.format(Locale.ROOT, "{\"amp\":%d,\"pre\":[%s],\"post\":[%s],\"curva\":[%s],\"preganho\":[%s],\"posganho\":[%s],\"saida\":%.5g,\"mixProc\":%.5g,\"mixOrig\":%.5g,\"clip\":%.5g,\"difMetodos_dB\":%.4f}%s",
        k, trim(p1), trim(p2), trim(cv), trim(g1), trim(g2), f(b+0x5E4), f(b+0x620), f(b+0x624), f(b+0x628), maxd, k < 8 ? "," : ""));
      System.out.printf(Locale.ROOT, "amp %d: diferenca maxima formula x impulso = %.4f dB | ganho pre (1o/ult) %.4g/%.4g%n", k, maxd, f(b+0xC)*f(b+0x118), f(b+0xC+28)*f(b+0x118));
    }
    js.append("]}");
    Files.writeString(Paths.get(a[2]), js.toString());
    System.out.printf(Locale.ROOT, "PIOR diferenca entre os 2 metodos (todos os amps): %.4f dB%n", worst);
  }
  static String trim(StringBuilder s) { return s.length() > 0 ? s.substring(0, s.length()-1) : ""; }
}
