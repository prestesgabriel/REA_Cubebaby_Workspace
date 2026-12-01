import java.nio.file.*;
public class Fq { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
 System.out.println("== sequencias de int16 crescentes (razao 1.3-2.6 entre vizinhos), len>=8, 20..20000");
 for(int o=0;o+2*8<=n;o+=2){ int len=0; int prev=-1; int k=o; while(k+2<=n){ int v=(d[k]&0xff)|((d[k+1]&0xff)<<8); if(v<20||v>20000){break;} if(prev>0){ double r=(double)v/prev; if(r<1.2||r>2.7) break; } prev=v; len++; k+=2; }
  if(len>=8){ StringBuilder sb=new StringBuilder(); for(int q=o;q<k&&q<o+40;q+=2) sb.append((d[q]&0xff)|((d[q+1]&0xff)<<8)).append(' '); System.out.printf("desl 0x%x (addr 0x%x) len=%d: %s%n",o,0xbfff00L+o,len,sb); o=k; } } 
 System.out.println("== listas de int16 crescentes em passos de terco de oitava (31.5/40/50/63/80/100..)");
 } }
