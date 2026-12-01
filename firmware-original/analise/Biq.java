import java.nio.file.*;
public class Biq {
 static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 static int[] test(byte[] d,int b,int start,int n,int shift){ int ok=0,tot=0; for(int s=0;s<n;s++){ int o=b+start+shift+s*20; float a1=f(d,o+12), a2=f(d,o+16); boolean zero=f(d,o)==0&&f(d,o+4)==0&&f(d,o+8)==0&&a1==0&&a2==0; tot++; if(zero||(Math.abs(a2)<1.0001f&&Math.abs(a1)<1.0001f+a2)) ok++; } return new int[]{ok,tot}; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  System.out.println("amp | filtro +0x50 (10x5): estaveis | deslocado +4 B | filtro +0x51C (10x5): estaveis | deslocado +4 B | decimacao +0x5E8 (2x5)");
  int[] tot=new int[5];
  for(int k=0;k<9;k++){ int b=0x60100+k*0x1000; int[] r1=test(d,b,0x50,10,0), r1s=test(d,b,0x50,9,4), r2=test(d,b,0x51C,10,0), r2s=test(d,b,0x51C,9,4), r3=test(d,b,0x5E8,2,0);
   tot[0]+=r1[0]; tot[1]+=r1s[0]; tot[2]+=r2[0]; tot[3]+=r2s[0]; tot[4]+=r3[0];
   System.out.printf("%d | %d/%d | %d/%d | %d/%d | %d/%d | %d/%d%n",k,r1[0],r1[1],r1s[0],r1s[1],r2[0],r2[1],r2s[0],r2s[1],r3[0],r3[1]); }
  System.out.printf("TOTAL | %d/90 | %d/81 | %d/90 | %d/81 | %d/18%n",tot[0],tot[1],tot[2],tot[3],tot[4]); } }
