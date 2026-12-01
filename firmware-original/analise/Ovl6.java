import java.nio.file.*; import java.util.*;
public class Ovl6 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long[] bls(byte[] d,int lo,int hi){ ArrayList<Long> L=new ArrayList<>(); for(int o=lo;o+4<=hi;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; L.add((long)(o+4+imm)); } return L.stream().mapToLong(x->x).toArray(); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L, rb=0x801e00L;
  // entradas conhecidas: destinos (>=2 vezes) chamados por codigo de endereco comprovado (flash XIP e bloco RAM 1), fora das proprias regioes
  Map<Long,Integer> k=new HashMap<>();
  for(int[] r:new int[][]{{0x12100,0x4f000}}) for(long x:bls(d,r[0],r[1])){ long t=base+x; if(t<0xb00000L||(t>=0x800000L&&t<0x900000L)) k.merge(t,1,Integer::sum); }
  for(long x:bls(d,0x2200,0xa200)){ long t=rb+x; if(t<0x100000L) k.merge(t,1,Integer::sum); }
  Set<Long> known=new HashSet<>(); for(var e:k.entrySet()) if(e.getValue()>=2&&e.getKey()>=0x100&&e.getKey()<0x900000L) known.add(e.getKey());
  System.out.println("entradas externas conhecidas (>=2 chamadas): "+known.size());
  for(String reg:new String[]{"0xa200:0xc000","0xc000:0xe600","0xf400:0x11000","0xa200:0x12100"}){ int lo=Integer.decode(reg.split(":")[0]), hi=Integer.decode(reg.split(":")[1]);
    List<Long> rel=new ArrayList<>(); for(long x:bls(d,lo,hi)) if(x<lo||x>=hi) rel.add(x);
    long[] best=new long[3]; int[] bs=new int[3]; Set<Long> seen=new HashSet<>();
    for(long D=0;D<=0x1000000L;D+=4){ int c=0; seen.clear(); for(long x:rel){ long t=D+x; if(known.contains(t)&&seen.add(t)) c++; }
      for(int i=0;i<3;i++) if(c>bs[i]){ for(int j=2;j>i;j--){bs[j]=bs[j-1];best[j]=best[j-1];} bs[i]=c; best[i]=D; break; } }
    System.out.printf("regiao %s (chamadas externas %d): D=0x%x:%d  D=0x%x:%d  D=0x%x:%d%n",reg,rel.size(),best[0],bs[0],best[1],bs[1],best[2],bs[2]); } } }
