import java.nio.file.*;
public class AmpVal {
 static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int base=Integer.decode(a[1]);
  System.out.println("amp | +0x118 multiplic. | +0x4C limite | curva[0] +0x11C | curva[255] +0x518 | +0x5E4 saida | +0x620 proc | +0x624 orig | +0x628 clip | filtro +0x50 (5 1os)");
  for(int k=0;k<9;k++){ int b=base+k*0x1000; StringBuilder fl=new StringBuilder(); for(int i=0;i<5;i++) fl.append(String.format("%.3f ",f(d,b+0x50+i*4)));
   System.out.printf("%d | %.4g | %.4g | %.4g | %.4g | %.4g | %.4g | %.4g | %.4g | %s%n",k,f(d,b+0x118),f(d,b+0x4c),f(d,b+0x11c),f(d,b+0x518),f(d,b+0x5e4),f(d,b+0x620),f(d,b+0x624),f(d,b+0x628),fl); } } }
