import java.nio.file.*; import java.util.*;
public class BlBase {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
  Map<Integer,Integer> tgt=new HashMap<>();
  for(int o=0x100;o+4<=n&&o<0x50000;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1, i10=h1&0x3ff, J1=(h2>>13)&1, J2=(h2>>11)&1, i11=h2&0x7ff; int I1=1^(J1^S), I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; int t=o+4+imm; if(t>=0x100&&t<0x50000&&(t&1)==0) tgt.merge(t,1,Integer::sum); }
  List<Integer> T=new ArrayList<>(); for(var e:tgt.entrySet()) if(e.getValue()>=2) T.add(e.getKey());
  System.out.println("BL targets (>=2 callers)="+T.size()+" total unique="+tgt.size());
  Map<Long,Integer> hist=new HashMap<>(); int odd=0;
  for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if((v&1)==0||v<0x10000) continue; odd++; for(int t:T){ hist.merge(v-1-t,1,Integer::sum);} }
  System.out.println("odd words="+odd);
  hist.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(10).forEach(e->System.out.printf("base=0x%08x hits=%d%n",e.getKey(),e.getValue()));
 } }
