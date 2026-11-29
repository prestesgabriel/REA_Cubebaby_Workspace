import java.nio.file.*; import java.util.*;
public class Adr {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  TreeMap<Long,String> fn=new TreeMap<>(); for(String l:Files.readAllLines(Paths.get(a[1]))){ String[] t=l.split(" "); fn.put(Long.parseLong(t[2],16), l.contains("vfp=")?l.split("vfp=")[1].split(" ")[0]:"?"); }
  for(int o=0x800;o+4<=0x4f100;o+=2){ int x=h(d,o); long pc=run(o); long tgt=-1;
   if((x&0xf800)==0xa000){ tgt=((pc+4)&~3L)+(x&0xff)*4; }
   else if((x&0xfbff)==0xf20f||(x&0xfbff)==0xf2af){ int y=h(d,o+2); int imm=((x>>10)&1)<<11|((y>>12)&7)<<8|(y&0xff); tgt=((pc+4)&~3L)+((x&0xfbff)==0xf2af?-imm:imm); }
   if(tgt<0) continue; for(long t:new long[]{tgt,tgt-1}) if(fn.containsKey(t)) { var e=fn.floorEntry(pc); System.out.printf("ADR em 0x%x (dentro de FUN_%x) -> FUN_%x vfp=%s%n",pc,e==null?0:e.getKey(),t,fn.get(t)); } } } }
