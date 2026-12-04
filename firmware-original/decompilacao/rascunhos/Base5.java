import java.nio.file.*;
public class Base5 { 
 static boolean fs(byte[] d,long o){ if(o<0x100||o+4>d.length||(o&1)!=0) return false; int h=(d[(int)o]&0xff)|((d[(int)o+1]&0xff)<<8); int hi=h>>8; return hi==0xb5||hi==0xb4||h==0xe92d||hi==0xb0&&false; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  long[] p={0x8333a1,0x83343d,0x833541,0x833651,0x833755};
  for(long b=0;b<0x2000000L;b+=2){ int ok=0; for(long v:p){ if(fs(d,v-1-b)) ok++; } if(ok>=4) System.out.printf("base=0x%08x ok=%d%n",b,ok); } } }
