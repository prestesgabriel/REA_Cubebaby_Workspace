import java.nio.file.*; import java.util.*;
public class St {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static long off(long a){ for(long[] r:RAM) if(a>=r[2]&&a<r[2]+(r[1]-r[0])) return r[0]+(a-r[2]); if(a>=0xbfff00L&&a<0xbfff00L+0x7b318) return a-0xbfff00L; return -1; }
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] x) throws Exception { byte[] d=Files.readAllBytes(Paths.get(x[0]));
  TreeMap<Long,Long> fn=new TreeMap<>(); for(String l:Files.readAllLines(Paths.get(x[1]))){ long e=Long.parseLong(l.split(" ")[2],16); fn.put(e,Long.parseLong(l.split("size=")[1].split(" ")[0])); }
  Map<Long,TreeSet<Long>> use=new TreeMap<>();
  for(var f:fn.entrySet()){ long o=off(f.getKey()); if(o<0) continue; for(long p=o;p<o+f.getValue();p+=2){ int v=h(d,(int)p); long ia=run(p); long la=-1; if((v&0xf800)==0x4800) la=((ia+4)&~3L)+(v&0xff)*4; else if(v==0xf8df) la=((ia+4)&~3L)+(h(d,(int)p+2)&0xfff);
      if(la<0) continue; long lo=off(la); if(lo<0||lo+4>d.length) continue; long val=(d[(int)lo]&0xffL)|((d[(int)lo+1]&0xffL)<<8)|((d[(int)lo+2]&0xffL)<<16)|((d[(int)lo+3]&0xffL)<<24); if(val>=0x834660L&&val<0x8355ccL) use.computeIfAbsent(f.getKey(),k->new TreeSet<>()).add(val-0x834660L); } }
  for(var e:use.entrySet()){ StringBuilder s=new StringBuilder(); for(long v:e.getValue()) s.append("+0x"+Long.toHexString(v)+" "); System.out.println("FUN_"+Long.toHexString(e.getKey())+" : "+s); } } }
