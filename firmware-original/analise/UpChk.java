import java.nio.file.*; import java.nio.*;
public class UpChk {
  static int crc(byte[] b,int s,int e){int c=0xFFFF;for(int i=s;i<e;i++){c^=(b[i]&0xff)<<8;for(int k=0;k<8;k++)c=(c&0x8000)!=0?((c<<1)^0x1021)&0xFFFF:(c<<1)&0xFFFF;}return c;}
  static int find(byte[] h,byte[] n){outer:for(int i=0;i+n.length<=h.length;i++){for(int j=0;j<n.length;j++)if(h[i+j]!=n[j])continue outer;return i;}return -1;}
  public static void main(String[] a) throws Exception {
    byte[] A=Files.readAllBytes(Paths.get(a[0]));
    byte[] tone=java.util.Arrays.copyOfRange(A,0x489C0,0x489C0+0x380);
    byte[] cfg=java.util.Arrays.copyOfRange(A,0x48808,0x48808+20);
    byte[] idn=java.util.Arrays.copyOfRange(A,0x48824,0x48824+24);
    for(String f:a){ byte[] b=Files.readAllBytes(Paths.get(f)); ByteBuffer bb=ByteBuffer.wrap(b).order(ByteOrder.LITTLE_ENDIAN);
      System.out.printf("%s: CRC gravado 0x%04X calculado 0x%04X | tabela tone em 0x%X | const config(0x2100) em 0x%X | identidade em 0x%X%n", Paths.get(f).getFileName(), bb.getInt(0x14)&0xFFFF, crc(b,0x100,b.length), find(b,tone), find(b,cfg), find(b,idn));
      int o=find(b,cfg); if(o>=0){StringBuilder s=new StringBuilder();for(int k=0;k<20;k++)s.append(String.format("%02x ",b[o+k]));System.out.println("   config: "+s);} else { // print bytes near A offset pattern start
        StringBuilder s=new StringBuilder(); for(int k=0;k<4;k++)s.append(String.format("%02x ",cfg[k])); int p=find(b,java.util.Arrays.copyOfRange(cfg,0,4)); System.out.println("   prefixo "+s+" em 0x"+Integer.toHexString(p)); if(p>=0){s.setLength(0);for(int k=0;k<20;k++)s.append(String.format("%02x ",b[p+k]));System.out.println("   config: "+s);} }
    }
  }
}
