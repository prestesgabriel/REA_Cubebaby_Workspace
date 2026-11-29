import java.nio.file.*; import java.util.*;
public class Lit2 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
  TreeMap<Long,Integer> v=new TreeMap<>();
  for(int o=0x100;o+2<=0x50000;o+=2){ int x=h(d,o); if((x&0xf800)!=0x4800) continue; int la=((o+4)&~3)+(x&0xff)*4; if(la+4>n) continue; long val=w(d,la); if(val>=0x800000L&&val<0x1000000L) v.merge(val,1,Integer::sum);} 
  int[] bins=new int[0x800000/0x8000+1]; int[] odd=new int[bins.length];
  for(var e:v.entrySet()){ int b=(int)((e.getKey()-0x800000)/0x8000); bins[b]+=e.getValue(); if((e.getKey()&1)==1) odd[b]+=e.getValue(); }
  System.out.println("range      loads(odd)  [addr = 0x008xxxxx]");
  for(int b=0;b<bins.length;b++) if(bins[b]>0) System.out.printf("0x%06x  %5d (%d)%n",0x800000+b*0x8000,bins[b],odd[b]);
  System.out.println("min="+Long.toHexString(v.firstKey())+" max="+Long.toHexString(v.lastKey()));
  System.out.println("smallest odd values:"); int c=0; for(long k:v.keySet()) if((k&1)==1&&c++<12) System.out.printf("  %x%n",k);
  System.out.println("largest odd values:"); List<Long> L=new ArrayList<>(); for(long k:v.keySet()) if((k&1)==1) L.add(k); for(int i=Math.max(0,L.size()-10);i<L.size();i++) System.out.printf("  %x%n",L.get(i));
 } }
