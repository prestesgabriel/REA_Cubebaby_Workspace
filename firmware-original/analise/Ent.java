import java.nio.file.*;
public class Ent { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int lo=Integer.decode(a[1]),hi=Integer.decode(a[2]),st=Integer.decode(a[3]);
  for(int s=lo;s<hi;s+=st){ int[] c=new int[256]; for(int i=s;i<s+st;i++) c[d[i]&0xff]++; double e=0; for(int v:c) if(v>0){ double p=(double)v/st; e-=p*Math.log(p)/Math.log(2);} System.out.printf("0x%05x: %.2f bits/byte%n",s,e); } } }
