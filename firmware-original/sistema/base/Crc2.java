import java.nio.file.*; import java.util.*;
public class Crc2 {
 static int ccitt(byte[] d,int s,int e){ int c=0xffff; for(int i=s;i<e;i++){ c^=(d[i]&0xff)<<8; for(int k=0;k<8;k++) c=((c&0x8000)!=0)?((c<<1)^0x1021)&0xffff:(c<<1)&0xffff; } return c; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
  System.out.printf("CRC16-CCITT-FALSE [0x100,0x%x) = 0x%04x (cabecalho 0x14 = 0xacde)%n",n,ccitt(d,0x100,n));
  // outros campos candidatos do cabecalho HLKJ: 0xcf44 (0x114/0x124), 0x4839 (0x15c), 0x81e6 (0x17c)
  int[] tg={0xcf44,0x4839,0x81e6};
  int found=0; for(int t:tg) for(int s=0;s<0x80000;s+=0x100) { /* so inicios alinhados a 0x100 */ for(int len: new int[]{0x1cf0,0x310,0xcf44,0x4839,0x5100,0x4000,0x7d000,0x1000,0x2000,0x400,0x800,0x200,0x300,0x7b218-0x100}){ int e=s+len; if(e>n) continue; int c=ccitt(d,s,e); if(c==t){ System.out.printf("campo 0x%04x = CRC [0x%x,0x%x)%n",t,s,e); found++; } } }
  // CRC do arquivo inteiro com 0x14..0x15 zerados e tambem so [0x0,0x100)
  byte[] z=d.clone(); z[0x14]=0; z[0x15]=0; System.out.printf("CRC [0,n) com campo zerado = 0x%04x ; CRC [0,0x100) = 0x%04x%n",ccitt(z,0,n),ccitt(d,0,0x100));
  System.out.println("outros acertos de campos HLKJ: "+found); } }
