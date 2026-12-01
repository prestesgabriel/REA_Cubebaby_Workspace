import java.nio.file.*; import java.util.*;
public class Ref3 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  TreeMap<Long,List<Long>> refs=new TreeMap<>();
  for(int o=0x100;o+4<=0x4e200;o+=2){ int x=h(d,o); long v=-1;
    if((x&0xf800)==0x4800){ int la=((o+4)&~3)+(x&0xff)*4; if(la+4<=n) v=w(d,la); }
    else if(x==0xf8df){ int la=((o+4)&~3)+(h(d,o+2)&0xfff); if(la+4<=n) v=w(d,la); }
    if(v>=0x1000&&v<0x7b400L) refs.computeIfAbsent(v,k->new ArrayList<>()).add(base+o); }
  System.out.println("literais de 0x1000..0x7B400 (deslocamento de flash?): "+refs.size()+" distintos");
  for(var e:refs.entrySet()){ if(e.getKey()<0x40000L) continue; StringBuilder sb=new StringBuilder(); for(long r:e.getValue()) sb.append(Long.toHexString(r)).append(' '); System.out.printf("0x%x <- %s%n",e.getKey(),sb); }
 } }
