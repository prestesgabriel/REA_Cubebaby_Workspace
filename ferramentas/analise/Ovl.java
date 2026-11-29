import java.nio.file.*; import java.util.*;
public class Ovl {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static boolean push(byte[] d,int o){ if(o<0x100||o+4>d.length) return false; int x=h(d,o); int hi=x>>8; if(hi==0xb5&&(x&0xff)!=0) return true; if(x==0xe92d){ int y=h(d,o+2); return (y&0x4000)!=0; } return false; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  Map<Long,Integer> t=new TreeMap<>();
  for(int o=0x100;o+4<=0x4f100;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long tg=(base+o+4+imm)&0xffffffffL; t.merge(tg,1,Integer::sum); }
  long[][] groups={{0x800000L,0x840000L},{0x0L,0x80000L}}; String[] nm={"RAM 0x800000-0x840000","baixo 0x0-0x80000"};
  for(int g=0;g<2;g++){ List<Long> L=new ArrayList<>(); for(var e:t.entrySet()) if(e.getKey()>=groups[g][0]&&e.getKey()<groups[g][1]&&e.getValue()>=2) L.add(e.getKey());
    System.out.println("== "+nm[g]+": destinos distintos chamados >=2 vezes: "+L.size());
    if(L.isEmpty()) continue; System.out.println("   min=0x"+Long.toHexString(L.get(0))+" max=0x"+Long.toHexString(L.get(L.size()-1)));
    List<long[]> res=new ArrayList<>();
    for(long delta=groups[g][0]-n; delta<=groups[g][1]; delta+=2){ int ok=0,in=0; for(long v:L){ long off=v-delta; if(off>=0x100&&off+4<=n){in++; if(push(d,(int)off)) ok++;} } if(ok>=8) res.add(new long[]{delta,ok,in}); }
    res.sort((x,y)->Long.compare(y[1],x[1])); for(int i=0;i<Math.min(6,res.size());i++){ long[] r=res.get(i); System.out.printf("   delta=%s0x%x (desl = endereco - delta): %d em PUSH de %d dentro do arquivo; ex.: desl do 1o alvo 0x%x%n",r[0]<0?"-":"",Math.abs(r[0]),r[1],r[2],L.get(0)-r[0]); } } } }
