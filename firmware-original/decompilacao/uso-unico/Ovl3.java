import java.nio.file.*; import java.util.*;
// Busca iterativa de blocos copiados para a RAM: alvos = ponteiros impares e destinos de BL (vindos da flash) em 0x800000-0x840000.
public class Ovl3 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 static boolean push(byte[] d,int o){ if(o<0x100||o+4>d.length) return false; int x=h(d,o); return ((x>>8)==0xb5&&(x&0xff)!=0)||(x==0xe92d&&(h(d,o+2)&0x4000)!=0); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  TreeSet<Long> T=new TreeSet<>();
  for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if((v&1)==1&&v>=0x800000L&&v<0x840000L) T.add(v-1); }
  for(int o=0x100;o+4<=0x4f100;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long tg=base+o+4+imm; if(tg>=0x800000L&&tg<0x840000L) T.add(tg); }
  System.out.println("alvos RAM distintos: "+T.size());
  for(int round=1;round<=5;round++){ long best=0; int bs=0;
    for(long delta=0x800000L-n;delta<=0x840000L;delta+=4){ int ok=0; for(long v:T){ long off=v-delta; if(off>=0x100&&off+4<=n&&push(d,(int)off)) ok++; } if(ok>bs){bs=ok;best=delta;} }
    if(bs<6) break; List<Long> hit=new ArrayList<>(); for(long v:T){ long off=v-best; if(off>=0x100&&off+4<=n&&push(d,(int)off)) hit.add(v); }
    System.out.printf("bloco %d: delta=0x%x acertos=%d | RAM 0x%x..0x%x | arquivo 0x%x..0x%x%n",round,best,bs,hit.get(0),hit.get(hit.size()-1),hit.get(0)-best,hit.get(hit.size()-1)-best);
    StringBuilder s=new StringBuilder("   arquivo: "); for(long v:hit) s.append(Long.toHexString(v-best)).append(' '); System.out.println(s);
    T.removeAll(hit); }
  System.out.println("alvos RAM ainda sem explicacao: "+T.size()); } }
