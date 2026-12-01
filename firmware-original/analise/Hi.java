import java.nio.file.*; import java.util.*;
public class Hi {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  TreeMap<Long,Long> fsz=new TreeMap<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fsz.put(Long.parseLong(l.split(" ")[2],16),Long.parseLong(l.split("size=")[1].split(" ")[0]));
  int lo=0,hi=0; TreeMap<Long,Integer> hiT=new TreeMap<>();
  for(int o=0x800;o+4<=0x4f100;o+=2){ if(o>=0x5200&&o<0x9200) continue; long pc=run(o); var e=fsz.floorEntry(pc); if(e==null||pc>=e.getKey()+e.getValue()) continue;
   int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
   int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000;
   long t=(pc+4+imm)&0xffffffffL; if(t<0x70000L) lo++; else if(t<0x100000L){ hi++; hiT.merge(t,1,Integer::sum);} }
  System.out.println("chamadas para a ROM < 0x70000: "+lo+" | para 0x70000-0xFFFFF: "+hi+" (destinos distintos: "+hiT.size()+")");
  hiT.entrySet().stream().limit(8).forEach(e->System.out.printf("  0x%x x%d%n",e.getKey(),e.getValue())); } }
