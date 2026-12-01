import java.nio.file.*; import java.util.*;
public class Early {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  Set<Long> fn=new HashSet<>(); for(String l:Files.readAllLines(Paths.get(a[1]))){ long e=Long.parseLong(l.split(" ")[2],16); long v=e; if(!(v>=0xbfff00L+0x100&&v<0xbfff00L+0x2200)) fn.add(e); } // so entradas FORA da regiao testada
  int lo=Integer.decode(a[2]), hi=Integer.decode(a[3]); List<Long> rel=new ArrayList<>();
  for(int o=lo;o+4<=hi;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue; int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long x=o+4+imm; if(x<lo||x>=hi) rel.add(x); }
  long[] best=new long[4]; int[] bs=new int[4]; Set<Long> seen=new HashSet<>();
  for(long D=-0x100000L;D<=0x1000000L;D+=2){ int c=0; seen.clear(); for(long x:rel){ long t=D+x; if(fn.contains(t)&&seen.add(t)) c++; } for(int i=0;i<4;i++) if(c>bs[i]){ for(int j=3;j>i;j--){bs[j]=bs[j-1];best[j]=best[j-1];} bs[i]=c; best[i]=D; break; } }
  System.out.printf("regiao arquivo 0x%x-0x%x: %d chamadas externas | melhores: ",lo,hi,rel.size()); for(int i=0;i<4;i++) System.out.printf(" D=%s0x%x (desl 0x%x -> end 0x%x): %d;",best[i]<0?"-":"",Math.abs(best[i]),lo,best[i]+lo,bs[i]); System.out.println(); } }
