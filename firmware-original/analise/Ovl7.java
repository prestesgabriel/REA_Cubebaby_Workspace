import java.nio.file.*; import java.util.*;
public class Ovl7 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 static boolean push(byte[] d,long o){ if(o<0x100||o+4>d.length) return false; int x=h(d,(int)o); return ((x>>8)==0xb5&&(x&0xff)!=0)||(x==0xe92d&&(h(d,(int)o+2)&0x4000)!=0); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L, r1=0x801e00L, r2=0x826200L;
  System.out.println("fatia    | chamadas | modelo bloco2: p/ flash(push) p/ bloco1(push) p/ bloco2(push) ROM outro");
  for(int s=0x9a00;s<0x12200;s+=0x800){ int tot=0,f=0,fp=0,b1=0,b1p=0,b2=0,b2p=0,rom=0,oth=0;
   for(int o=s;o+4<=s+0x800;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; tot++;
    long t=r2+o+4+imm; if(t>=0xc00000L&&t<0xc4e200L){f++; if(push(d,t-base))fp++;} else if(t>=0x804000L&&t<0x80c000L){b1++; if(push(d,t-r1))b1p++;} else if(t>=0x830400L&&t<0x838000L){b2++; if(push(d,t-r2))b2p++;} else if(t>=0&&t<0x100000L) rom++; else oth++; }
   System.out.printf("0x%05x  | %4d     | %4d(%3d) %4d(%3d) %4d(%3d) %4d %4d%n",s,tot,f,fp,b1,b1p,b2,b2p,rom,oth); }
  // ponteiros impares para 0x830400..0x83c000
  for(long D:new long[]{r2,r2+0x100,r2-0x100}){ Set<Long> seen=new HashSet<>(); int tot=0,ok=0,max=0,min=1<<30; for(int o=0;o+4<=d.length;o+=4){ long v=w(d,o); if((v&1)==0||v<0x830400L||v>=0x83c000L||!seen.add(v)) continue; tot++; if(push(d,v-1-D)){ok++; max=(int)Math.max(max,v-1-D); min=(int)Math.min(min,v-1-D);} } System.out.printf("ponteiros impares 0x830400-0x83c000 com D=0x%x: %d unicos, %d em PUSH (arquivo 0x%x..0x%x)%n",D,tot,ok,ok>0?min:0,max); } } }
