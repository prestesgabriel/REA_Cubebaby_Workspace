import java.nio.file.*;
public class Dump { public static void main(String[] a) throws Exception {
 byte[] d=Files.readAllBytes(Paths.get(a[0])); int s=Integer.decode(a[1]), e=Integer.decode(a[2]);
 System.out.println("--- strings 0x"+Integer.toHexString(s)+".."+Integer.toHexString(e));
 int i=s; while(i<e){ if(d[i]>=0x20&&d[i]<0x7f){int j=i; while(j<e&&d[j]>=0x20&&d[j]<0x7f)j++; System.out.printf("%06x %s%n",i,new String(d,i,j-i)); i=j;} else i++; }
 System.out.println("--- words from a5a0");
 for(int o=0xa5a0;o<0xa5f8;o+=4){ long v=(d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24); System.out.printf("%06x %08x%n",o,v);} } }
