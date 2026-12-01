// Implementacao de REFERENCIA (independente do simulador JS) do caminho amp -> tone -> cab do Cube Baby,
// escrita a partir das instrucoes de maquina (ins-cadeia-audio-20261128.txt, ins-cab-ir-20261128.txt).
// Uso: java AmpRender.java <.up> <amp 0-8> <ganho 0-7> <tone 0-15 ou -1> <cab 1-8 ou 0> <entrada.f32> <saida.f32>
// entrada/saida: float32 little-endian, uma amostra por valor (taxa base).
import java.nio.*; import java.nio.file.*;

public class AmpRender {
  static ByteBuffer up;
  static double fl(int fileOff) { return up.getFloat(fileOff); }
  // estado de cada etapa: x[n-1], x[n-2], y[n-1], y[n-2]
  static double biq(double[] coef, int ci, double[] st, int si, double in) {
    double out = coef[ci]*in + coef[ci+1]*st[si] + coef[ci+2]*st[si+1] - coef[ci+3]*st[si+2] - coef[ci+4]*st[si+3];
    st[si+1] = st[si]; st[si] = in; st[si+3] = st[si+2]; st[si+2] = out; return out;
  }
  static double run(double[] coef, double[] st, int stages, double in) { for (int s = 0; s < stages; s++) in = biq(coef, s*5, st, s*4, in); return in; }
  static double[] load(int fileOff, int stages, int stride) { double[] c = new double[stages*5]; for (int s = 0; s < stages; s++) for (int j = 0; j < 5; j++) c[s*5+j] = fl(fileOff + s*stride + j*4); return c; }

  public static void main(String[] a) throws Exception {
    up = ByteBuffer.wrap(Files.readAllBytes(Paths.get(a[0]))).order(ByteOrder.LITTLE_ENDIAN);
    int amp = Integer.parseInt(a[1]), knob = Integer.parseInt(a[2]), tone = Integer.parseInt(a[3]), cab = Integer.parseInt(a[4]);
    int B = 0x100 + 0x60000 + amp * 0x1000; // setor do amp no arquivo
    double[] fin = load(B + 0x50, 10, 20), fout = load(B + 0x51C, 10, 20), fdec = load(B + 0x5E8, 2, 28);
    double[] ftone = tone >= 0 ? load(0x489C0 + (15 - tone) * 0x38, 2, 28) : null;
    double[] hpf = {0.9980581, -1.996116, 0.9980581, -1.996112, 0.9961202};
    double target = fl(B + 0x0C + knob*4) * fl(B + 0x118), post = fl(B + 0x2C + knob*4);
    double lvl = fl(B + 0x5E4), mixP = fl(B + 0x620), mixO = fl(B + 0x624), thr = fl(B + 0x628);
    double[] ir = null; double irGain = 0;
    // o 1o campo do bloco (flag) não é lido pelo firmware: cab > 0 = gabinete ligado (ir_carregar_slot_flash, VERIFICADO 30/11)
    if (cab > 0) { int I = 0x100 + 0x69000 + (cab - 1) * 0x1000; irGain = fl(I + 4); ir = new double[512]; for (int k = 0; k < 512; k++) ir[k] = fl(I + 8 + 4*k); }
    ByteBuffer inb = ByteBuffer.wrap(Files.readAllBytes(Paths.get(a[5]))).order(ByteOrder.LITTLE_ENDIAN);
    int n = inb.capacity() / 4; ByteBuffer outb = ByteBuffer.allocate(n * 4).order(ByteOrder.LITTLE_ENDIAN);
    double[] sh = new double[4], si = new double[40], so = new double[40], sd = new double[8], st = new double[8];
    double[] past = new double[n]; double last = 0, gain = target;
    for (int i = 0; i < n; i++) {
      double x = run(hpf, sh, 1, inb.getFloat(i*4));
      double[] two = {last, 0.5 * (last + x)}; last = x;
      if (gain < target) gain = Math.min(target, gain + 0.002); else if (gain > target) gain = Math.max(target, gain - 0.002);
      for (int k = 0; k < 2; k++) {
        double v = run(fin, si, 10, two[k] * gain);
        // curva: tabela de 256 pontos em +0x11C
        boolean neg = v <= 0; double t = neg ? -256.0 * v : 256.0 * v; int idx = (int) t;
        double c = idx > 254 ? fl(B + 0x11C + 255*4) : (t - idx) * fl(B + 0x11C + (idx+1)*4) + (1 - (t - idx)) * fl(B + 0x11C + idx*4);
        v = run(fout, so, 10, (neg ? -c : c) * post);
        two[k] = lvl * v;
      }
      double d = run(fdec, sd, 2, 0.5 * (two[0] + two[1]));
      if (ftone != null) d = run(ftone, st, 2, d);
      double m = d * mixP + x * mixO, y;
      if (m > thr + 1) y = 0.9999; else if (m > thr) y = thr + (0.9999 - thr) * Math.sqrt(m - thr);
      else if (m < -(thr + 1)) y = -0.9999; else if (m < -thr) y = -thr - (0.9999 - thr) * Math.sqrt(-m - thr); else y = m;
      y *= 0.6; y = Math.max(-1, Math.min(1, y));
      if (ir != null) { past[i] = y; double acc = 0; for (int k = 0; k < 512 && k <= i; k++) acc += ir[k] * past[i - k]; y = (1 - irGain) * acc; }
      y = Math.max(-0.9999, Math.min(0.9999, y));
      outb.putFloat(i*4, (float) y);
    }
    Files.write(Paths.get(a[6]), outb.array());
    System.out.println("ok " + n + " amostras");
  }
}
