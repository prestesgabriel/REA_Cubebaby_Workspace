import java.nio.file.*;
public class Fl { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int s=Integer.decode(a[1]), c=Integer.parseInt(a[2]);
 for(int i=0;i<c;i++){ int o=s+i*4; int b=(d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24); System.out.printf("%06x %08x %s%n",o,b,Float.intBitsToFloat(b)); } } }
