import java.nio.file.*; import java.util.*;
public class Ovl4 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static boolean push(byte[] d,long o){ if(o<0x100||o+4>d.length) return false; int x=h(d,(int)o); return ((x>>8)==0xb5&&(x&0xff)!=0)||(x==0xe92d&&(h(d,(int)o+2)&0x4000)!=0); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L, rb=0x801e00L;
  System.out.println("fatia(arquivo) | BLs | MODELO RAM: flash(push) bloco(push) ROM outro | MODELO ANTIGO: flash(push) baixo/ROM outro");
  for(int s=0x2000;s<0x12000;s+=0x1000){ int tot=0,rf=0,rfp=0,ri=0,rip=0,rr=0,ro=0,of=0,ofp=0,or=0,oo=0;
    for(int o=s;o+4<=s+0x1000;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
      int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
      int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; tot++;
      long tr=rb+o+4+imm; if(tr>=0xc00000L&&tr<0xc4e200L){rf++; if(push(d,tr-base)) rfp++;} else if(tr>=0x804000L&&tr<0x810f44L){ri++; if(push(d,tr-rb)) rip++;} else if(tr>=0&&tr<0x100000L) rr++; else ro++;
      long tw=base+o+4+imm; if(tw>=0xc00000L&&tw<0xc4e200L){of++; if(push(d,tw-base)) ofp++;} else if(tw>=0&&tw<0x100000L) or++; else oo++; }
    System.out.printf("0x%05x | %4d | %4d(%4d) %4d(%4d) %4d %4d | %4d(%4d) %4d %4d%n",s,tot,rf,rfp,ri,rip,rr,ro,of,ofp,or,oo); } } }
