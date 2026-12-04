import java.nio.file.*;
public class Eq2 { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
 for(int shift: new int[]{0,0x100}){ int fr=0x6731c+shift, tb=0x67330+shift; System.out.printf("== arquivo desl = literal + 0x%x%n",shift);
  StringBuilder sb=new StringBuilder(); for(int i=0;i<12;i++) sb.append((short)((d[fr+i*2]&0xff)|(d[fr+i*2+1]<<8))).append(' '); System.out.println("freq int16: "+sb);
  for(int r=0;r<14;r++){ StringBuilder s=new StringBuilder(); for(int b=0;b<10;b++) s.append(String.format("%4d",(int)d[tb+r*10+b])); System.out.println("  linha "+r+":"+s);} } } }
