import java.nio.file.*;
public class AmpRun {
 static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  System.out.println("amp | maior sequencia crescente de floats em [0, 1.1] (passo 4 B): inicio (rel. ao setor), quantos, primeiro..ultimo | 2a maior");
  for(int k=0;k<9;k++){ int b=0x60100+k*0x1000; int[] best={0,0},sec={0,0};
   for(int al=0;al<4;al++){ int s=-1,len=0; for(int o=0xC+al;o+4<=0x62C;o+=4){ float v=f(d,b+o); boolean in=v>=0&&v<=1.1f; boolean up= s>=0 && v>=f(d,b+o-4)-1e-6; if(in&&(s<0||up)){ if(s<0){s=o;len=1;} else len++; } else { if(len>best[1]){sec=best.clone();best=new int[]{s,len};} else if(len>sec[1]) sec=new int[]{s,len}; s=in?o:-1; len=in?1:0; } } if(len>best[1]){sec=best.clone();best=new int[]{s,len};} else if(len>sec[1]) sec=new int[]{s,len}; }
   System.out.printf("%d | +0x%03x, %d pontos, %.4f..%.4f | +0x%03x, %d%n",k,best[0],best[1],f(d,b+best[0]),f(d,b+best[0]+(best[1]-1)*4),sec[0],sec[1]); } } }
