import java.nio.file.*; import java.util.*;
// Para as chamadas de uma regiao do arquivo, qual endereco de execucao (addr = desl + delta) faz mais destinos DISTINTOS cairem em PUSH na flash?
public class Ovl5 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  boolean[] push=new boolean[n]; for(int o=0x4000;o+4<0x4f000;o+=2){ int x=h(d,o); push[o]=((x>>8)==0xb5&&(x&0xff)!=0)||(x==0xe92d&&(h(d,o+2)&0x4000)!=0); }
  for(int r=1;r<a.length;r++){ int lo=Integer.decode(a[r].split(":")[0]), hi=Integer.decode(a[r].split(":")[1]);
   List<Long> rel=new ArrayList<>(); for(int o=lo;o+4<=hi;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long x=o+4+imm; if(x<lo||x>=hi) rel.add(x); }
   long[] best=new long[4]; int[] bs=new int[4]; Set<Long> seen=new HashSet<>();
   for(long delta=0;delta<=0xd00000L;delta+=4){ seen.clear(); int c=0; for(long x:rel){ long off=delta+x-base; if(off>=0x4000&&off<0x4f000&&push[(int)off]&&seen.add(off)) c++; }
     for(int k=0;k<4;k++) if(c>bs[k]){ for(int j=3;j>k;j--){bs[j]=bs[j-1];best[j]=best[j-1];} bs[k]=c; best[k]=delta; break; } }
   System.out.print("regiao "+a[r]+" chamadas externas="+rel.size()+" | melhores:"); for(int k=0;k<4;k++) System.out.printf("  delta=0x%x:%d",best[k],bs[k]); System.out.println(); } } }
