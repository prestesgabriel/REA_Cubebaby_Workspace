import java.nio.file.*; import java.util.*;
public class Lit3 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length; int lim=0x50000;
  Set<Integer> bl=new HashSet<>(); Map<Integer,Integer> cnt=new HashMap<>();
  for(int o=0x100;o+4<=lim;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; int t=o+4+imm; if(t>=0x100&&t<lim){bl.add(t);}}
  Set<Long> odd=new TreeSet<>();
  for(int o=0x100;o+2<=lim;o+=2){ int x=h(d,o); if((x&0xf800)!=0x4800) continue; int la=((o+4)&~3)+(x&0xff)*4; if(la+4>n) continue; long v=w(d,la); if((v&1)==1&&v>=0xc00000L&&v<0xc60000L) odd.add(v);} 
  System.out.println("BL targets="+bl.size()+"  odd 0xC0xxxx literal values="+odd.size());
  Map<Long,Integer> hist=new HashMap<>();
  for(long v:odd) for(int t:bl) hist.merge(v-1-t,1,Integer::sum);
  hist.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(6).forEach(e->System.out.printf("  base=0x%08x hits=%d / %d%n",e.getKey(),e.getValue(),odd.size()));
  // also: fraction landing on push for best bases
  for(long base: new long[]{0xbfff00L,0xc00000L}){ int ok=0,pu=0; for(long v:odd){ long off=v-1-base; if(off<0x100||off+2>n) continue; ok++; int hi=d[(int)off+1]&0xff; int hw=h(d,(int)off); if(hi==0xb5||hi==0xb4||hw==0xe92d||bl.contains((int)off)) pu++; } System.out.printf("base=0x%x: in-range=%d landing on push/BL-target=%d%n",base,ok,pu);} 
 } }
