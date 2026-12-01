import java.nio.file.*; import java.util.*;
public class Ptr2 {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  Set<Long> fn=new HashSet<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fn.add(Long.parseLong(l.split(" ")[2],16));
  System.out.println("palavras impares que apontam para funcoes em RAM2 (0x830400-0x838300):");
  for(int o=0;o+4<=d.length;o+=4){ long v=w(d,o); if((v&1)==1&&v>0x830400L&&v<0x838300L) System.out.printf("  arquivo 0x%05x (roda em 0x%x) -> 0x%x %s%n",o,run(o),v-1,fn.contains(v-1)?"[funcao]":""); } } }
