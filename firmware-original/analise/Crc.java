import java.nio.file.*; import java.util.*;
public class Crc {
 static int crc16(byte[] d,int s,int e,int poly,int init,boolean ri,boolean ro,int xo){ int c=init; for(int i=s;i<e;i++){ int b=d[i]&0xff; if(ri) b=Integer.reverse(b)>>>24; c^=b<<8; for(int k=0;k<8;k++) c=((c&0x8000)!=0)?((c<<1)^poly)&0xffff:(c<<1)&0xffff; } if(ro) c=Integer.reverse(c)>>>16; return (c^xo)&0xffff; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length; int target=0xacde; 
  int[] polys={0x1021,0x8005,0x3d65,0x8bb7,0xa097,0x0589,0xc867,0x755b,0x1dcf,0x080b,0x2f15,0xc86c,0x6f63,0x5935};
  int[] starts={0,0x100,0x300,0x20,0x40,0x104,0x400}; int[] ends={n,n-2,n-4,0x100+0x7b218,0xfe,0x300,0x400,n-0x100};
  int hits=0;
  for(int p:polys) for(int init: new int[]{0,0xffff,0x1d0f,0xb2aa,0x89ec}) for(int ri=0;ri<2;ri++) for(int ro=0;ro<2;ro++) for(int xo: new int[]{0,0xffff}) for(int s:starts) for(int e:ends){ if(e<=s||e>n) continue;
    // com o campo 0x14..0x15 zerado e original
    for(int mode=0;mode<2;mode++){ byte[] t=d; if(mode==1){ t=d.clone(); t[0x14]=0; t[0x15]=0; }
      int c=crc16(t,s,e,p,init,ri==1,ro==1,xo); if(c==target||((c&0xff)<<8|(c>>8))==target){ hits++; System.out.printf("ACHOU poly=0x%x init=0x%x refin=%d refout=%d xorout=0x%x range=[0x%x,0x%x) campo14zerado=%d%n",p,init,ri,ro,xo,s,e,mode); } } }
  // somas simples 16 bits em varias faixas, ambos os campos
  for(int s:starts) for(int e:ends){ if(e<=s||e>n) continue; int sum=0,x=0,sw=0; for(int i=s;i<e;i++){ sum=(sum+(d[i]&0xff))&0xffff; x^=(d[i]&0xff); } for(int i=s;i+1<e;i+=2) sw=(sw+((d[i]&0xff)|((d[i+1]&0xff)<<8)))&0xffff; 
    for(int fix=0;fix<2;fix++){ int s1=sum, s2=sw; if(fix==1){ s1=(sum-(d[0x14]&0xff)-(d[0x15]&0xff))&0xffff; s2=(sw-(0xacde))&0xffff; } if(s1==target||(-s1&0xffff)==target||((~s1)&0xffff)==target) { System.out.printf("SOMA8 [0x%x,0x%x) fix=%d%n",s,e,fix); hits++; } if(s2==target||(-s2&0xffff)==target||((~s2)&0xffff)==target){ System.out.printf("SOMA16 [0x%x,0x%x) fix=%d%n",s,e,fix); hits++; } } }
  System.out.println("total de acertos: "+hits); } }
