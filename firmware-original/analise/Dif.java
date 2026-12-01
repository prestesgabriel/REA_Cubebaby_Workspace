import java.nio.file.*; import java.util.*;
public class Dif { public static void main(String[] a) throws Exception { byte[] o=Files.readAllBytes(Paths.get(a[0])), n=Files.readAllBytes(Paths.get(a[1])); byte[] up=Files.readAllBytes(Paths.get(a[2]));
 System.out.println("bloco   dif   novo_zero%  novo_FF%  novo==.up(+0x100)%  antigo==.up%");
 int totalDif=0; for(int b=0;b<o.length;b+=0x1000){ int d=0,nz=0,nf=0,nu=0,ou=0,m=0; for(int i=b;i<b+0x1000;i++){ if(o[i]!=n[i]) d++; if(n[i]==0) nz++; if((n[i]&0xff)==0xff) nf++; if(i+0x100<up.length){ m++; if(n[i]==up[i+0x100]) nu++; if(o[i]==up[i+0x100]) ou++; } } totalDif+=d;
  if(d>0||b<0x8000) System.out.printf("%05x %5d %8d%% %8d%% %12d%% %12d%%%n",b,d,nz*100/4096,nf*100/4096,m==0?-1:nu*100/m,m==0?-1:ou*100/m); }
 System.out.println("total dif="+totalDif);
 System.out.println("primeiros 64 bytes novos 0x0: "); StringBuilder s=new StringBuilder(); for(int i=0;i<64;i++) s.append(String.format("%02x ",n[i]&0xff)); System.out.println(s);
 System.out.println("primeiros 64 bytes antigos 0x0: "); s=new StringBuilder(); for(int i=0;i<64;i++) s.append(String.format("%02x ",o[i]&0xff)); System.out.println(s);
 // regioes de dados que NAO deveriam mudar: 0x60000-0x68fff, 0x69000-0x71fff, 0x72000-0x72fff
 int[][] rg={{0x60000,0x69000},{0x69000,0x72000},{0x72000,0x73000},{0x73000,0x7b000},{0x7b000,0x80000}}; for(int[] r:rg){ int d=0; for(int i=r[0];i<r[1];i++) if(o[i]!=n[i]) d++; System.out.printf("regiao 0x%05x-0x%05x: %d bytes diferentes%n",r[0],r[1],d); } } }
