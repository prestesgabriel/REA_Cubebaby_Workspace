import java.nio.file.*;
public class Dec3 { static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int ok=0,tiny=0,okS=0;
  for(int k=0;k<9;k++){ int b=0x60100+k*0x1000; StringBuilder s=new StringBuilder("amp "+k+":");
   for(int sec=0;sec<2;sec++){ int o=b+0x5E8+sec*28; float a1=f(d,o+12),a2=f(d,o+16); boolean st=Math.abs(a2)<1.0001f&&Math.abs(a1)<1.0001f+a2; if(st) ok++; boolean t=Math.abs(f(d,o+20))<1e-9&&Math.abs(f(d,o+24))<1e-9; if(t) tiny++; s.append(String.format(" etapa%d estavel=%s extras_minusculos=%s;",sec,st,t)); }
   int o2=b+0x5E8+20; float a1=f(d,o2+12),a2=f(d,o2+16); if(Math.abs(a2)<1.0001f&&Math.abs(a1)<1.0001f+a2) okS++;
   System.out.println(s); }
  System.out.printf("passo 28 B: %d/18 etapas estaveis, %d/18 com os 2 extras minusculos | passo 20 B (errado) 2a etapa: %d/9%n",ok,tiny,okS); } }
