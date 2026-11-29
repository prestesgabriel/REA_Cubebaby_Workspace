import java.nio.file.*; import java.util.*;
public class Lit {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length; int lim=0x50000;
  // BL targets (file offsets) from all BLs, any caller count
  Set<Integer> bl=new HashSet<>();
  for(int o=0x100;o+4<=lim;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; int t=o+4+imm; if(t>=0x100&&t<lim) bl.add(t);}
  // 16-bit LDR literal: 01001 Rt imm8
  Map<Long,Integer> vals=new HashMap<>(); int nl=0;
  for(int o=0x100;o+2<=lim;o+=2){ int x=h(d,o); if((x&0xf800)!=0x4800) continue; int imm=(x&0xff)*4; int la=((o+4)&~3)+imm; if(la+4>n) continue; vals.merge(w(d,la),1,Integer::sum); nl++; }
  System.out.println("LDR literal loads="+nl+" distinct values="+vals.size());
  Map<Long,Integer> hi=new TreeMap<>(); for(var e:vals.entrySet()) hi.merge(e.getKey()>>>20,e.getValue(),Integer::sum);
  System.out.println("top-12-bit address spaces of loaded literals (value>>20 : loads):"); hi.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(10).forEach(e->System.out.printf("  0x%03x00000 : %d%n",e.getKey(),e.getValue()));
  // odd literal values -> function pointers; histogram of implied base against BL targets
  Map<Long,Integer> hist=new HashMap<>(); int odd=0;
  for(long v:vals.keySet()){ if((v&1)==0||v<0x10000||v>0x10000000L) continue; odd++; for(int t:bl) hist.merge(v-1-t,1,Integer::sum);} 
  System.out.println("odd literal values (code ptr candidates)="+odd);
  hist.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(8).forEach(e->System.out.printf("  base=0x%08x hits=%d%n",e.getKey(),e.getValue()));
 } }
