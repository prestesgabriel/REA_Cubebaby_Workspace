import java.nio.file.*; import java.util.*;
public class Blocks {
  public static void main(String[] a) throws Exception {
    byte[] d = Files.readAllBytes(Paths.get(a[0])); int n=d.length;
    // all printable runs >=6 (any preceding)
    int i=0; int c=0;
    while(i<n){ if(d[i]>=0x20&&d[i]<0x7f){int j=i; while(j<n&&d[j]>=0x20&&d[j]<0x7f)j++; if(j-i>=6&&c<80){System.out.printf("%06x %s%n",i,new String(d,i,Math.min(j-i,60)));c++;} i=j;} else i++; }
    // per-16KB: entropy-ish (distinct bytes), zero fraction, thumb-ish counts
    System.out.println("blk  zero% push(B5xx) bl-hi(F0-F7 xx) 4-byte-aligned-ptr-like");
    for(int b=0;b<n;b+=0x4000){int e=Math.min(n,b+0x4000);int z=0,push=0,bl=0;
      for(int o=b;o+1<e;o+=2){ if(d[o]==0)z++; int hi=d[o+1]&0xff; if(hi==0xb5)push++; if((hi&0xf8)==0xf0 && o+3<n && ((d[o+3]&0xf8)==0xf8||(d[o+3]&0xf8)==0xf0||(d[o+3]&0xd0)==0xd0)) bl++; }
      System.out.printf("%06x %3d%% %4d %4d%n",b,z*100/((e-b)/2),push,bl);}
  }
}
