import java.nio.file.*; import java.util.*;
public class Ref {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  TreeMap<Long,List<Long>> refs=new TreeMap<>();
  for(int o=0x100;o+2<=0x4e200;o+=2){ int x=h(d,o); if((x&0xf800)!=0x4800) continue; int la=((o+4)&~3)+(x&0xff)*4; if(la+4>n) continue; long v=w(d,la); if(v>=0xc4e000L&&v<0xc7c000L) refs.computeIfAbsent(v,k->new ArrayList<>()).add(base+o); }
  // tambem ldr.w literal (F8DF) e movw/movt nao tratados
  System.out.println("valores distintos apontando para 0xC4E000-0xC7C000: "+refs.size());
  for(var e:refs.entrySet()){ StringBuilder sb=new StringBuilder(); for(long r:e.getValue()) sb.append(Long.toHexString(r)).append(' '); System.out.printf("0x%x (desl 0x%x) <- %s%n",e.getKey(),e.getKey()-base,sb); }
 } }
