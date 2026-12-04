import java.nio.file.*; import java.util.*;
public class MovW {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int nmw=0;
  Set<Long> fn=new HashSet<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fn.add(Long.parseLong(l.split(" ")[2],16));
  for(int o=0x800;o+8<=0x4f100;o+=2){ int x=h(d,o), y=h(d,o+2); if((x&0xfbf0)!=0xf240||(y&0x8000)!=0) continue; nmw++; int lo=((x&0xf)<<12)|(((x>>10)&1)<<11)|(((y>>12)&7)<<8)|(y&0xff); int rd=(y>>8)&0xf;
   for(int p=o+4;p<=o+24&&p+4<=d.length;p+=2){ int x2=h(d,p), y2=h(d,p+2); if((x2&0xfbf0)==0xf2c0&&((y2>>8)&0xf)==rd){ int hi=((x2&0xf)<<12)|(((x2>>10)&1)<<11)|(((y2>>12)&7)<<8)|(y2&0xff); long v=((long)hi<<16)|lo; if(v>=0x800000L&&v<0x840000L) System.out.printf("movw/movt em 0x%x -> 0x%x%s%n",run(o),v,fn.contains(v&~1L)?" [funcao]":""); break; } } }
  System.out.println("movw encontrados: "+nmw); } }
