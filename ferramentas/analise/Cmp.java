import java.nio.file.*; import java.util.*;
public class Cmp { public static void main(String[] a) throws Exception { byte[] f=Files.readAllBytes(Paths.get(a[0])); byte[] u=Files.readAllBytes(Paths.get(a[1])); int sh=0x100;
 System.out.println("dump="+f.length+" B, up="+u.length+" B; comparando dump[X] com up[X+0x100]");
 int tot=0, eq=0; StringBuilder sb=new StringBuilder();
 System.out.println("bloco(SysEx)  iguais%  dump_zero%  up_zero%  obs");
 for(int b=0;b<f.length;b+=0x1000){ int same=0,n=0,fz=0,uz=0,ffd=0; for(int i=b;i<b+0x1000&&i<f.length;i++){ int j=i+sh; if(j>=u.length) break; n++; if(f[i]==u[j]) same++; if(f[i]==0) fz++; if(u[j]==0) uz++; if((f[i]&0xff)==0xff) ffd++; }
  if(n==0){ int z=0,ff=0; for(int i=b;i<b+0x1000&&i<f.length;i++){ if(f[i]==0)z++; if((f[i]&0xff)==0xff)ff++; } System.out.printf("%05x   (alem do .up) zero=%d%% ff=%d%%%n",b,z*100/0x1000,ff*100/0x1000); continue; }
  tot+=n; eq+=same; System.out.printf("%05x  %6d%%  %6d%%  %6d%%  %s%n",b,same*100/n,fz*100/n,uz*100/n, ffd>n/2?"dump=FF":""); }
 System.out.printf("TOTAL iguais: %d / %d (%.1f%%)%n",eq,tot,100.0*eq/tot); } }
