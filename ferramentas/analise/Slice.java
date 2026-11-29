import java.nio.file.*;
public class Slice { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  for(int s=0x2200;s<0xa200;s+=0x400){ int z=0,pu=0,po=0,bl=0,bx=0; for(int o=s;o+4<=s+0x400;o+=2){ int x=(d[o]&0xff)|((d[o+1]&0xff)<<8), y=(d[o+2]&0xff)|((d[o+3]&0xff)<<8); if(x==0)z++; if((x>>8)==0xb5)pu++; if((x>>8)==0xbd)po++; if(x==0x4770)bx++; if((x&0xf800)==0xf000&&(y&0xd000)==0xd000)bl++; }
   System.out.printf("arq 0x%05x (RAM 0x%x): zeros %3d%% push %2d pop %2d bx-lr %2d bl %2d%n",s,0x804000+(s-0x2200),z*100/512,pu,po,bx,bl); } } }
