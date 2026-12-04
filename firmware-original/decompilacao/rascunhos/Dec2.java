import java.nio.file.*;
public class Dec2 { static float f(byte[] d,int o){ return Float.intBitsToFloat((d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24)); }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  for(int k=0;k<9;k++){ int b=0x60100+k*0x1000; StringBuilder s=new StringBuilder(); for(int o=0x5e4;o<0x62c;o+=4) s.append(String.format("%.4g ",f(d,b+o))); System.out.printf("amp %d +0x5E4..0x628: %s%n",k,s); } } }
