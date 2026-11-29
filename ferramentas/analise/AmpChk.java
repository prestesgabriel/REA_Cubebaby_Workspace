import java.nio.file.*;
public class AmpChk {
 static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  System.out.println("amp | cab 01 07 | pre-ganho 8 valores crescentes? | 8 compens. iguais? | curva 256 pts: inicio, fim, monotona?, passos | pos 0x51C=1.0?");
  int okAll=0;
  for(int k=0;k<9;k++){ int b=0x60100+k*0x1000; boolean hdr=(d[b]==1&&d[b+1]==7);
   boolean inc=true; for(int i=1;i<8;i++) if(f(d,b+0xC+i*4)<=f(d,b+0xC+(i-1)*4)) inc=false;
   boolean same=true; for(int i=1;i<8;i++) if(f(d,b+0x2C+i*4)!=f(d,b+0x2C)) same=false;
   int start=0x120, n=256; boolean mono=true; int down=0; for(int i=1;i<n;i++){ float p=f(d,b+start+(i-1)*4), c=f(d,b+start+i*4); if(c<p) {down++;} }
   float c0=f(d,b+start), cN=f(d,b+start+(n-1)*4); boolean in01=true; for(int i=0;i<n;i++){ float v=f(d,b+start+i*4); if(!(v>=-0.05f&&v<=1.05f)) in01=false; }
   boolean ok=hdr&&inc&&in01&&down<=Math.max(30,n/8);
   if(ok) okAll++;
   System.out.printf("%d | %s | %s (%.4g..%.4g) | %s (%.4g) | %.4f, %.4f, decrescimos=%d, dentro[0,1]=%s | %.4f%n",k,hdr,inc,f(d,b+0xC),f(d,b+0xC+28),same,f(d,b+0x2C),c0,cN,down,in01,f(d,b+start+255*4)); }
  System.out.println("amps que seguem a estrutura suposta: "+okAll+"/9"); } }
