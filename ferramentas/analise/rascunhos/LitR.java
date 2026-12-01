import java.nio.file.*; import java.util.*;
public class LitR {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  int lo=Integer.decode(a[1]), hi=Integer.decode(a[2]); TreeMap<Long,List<String>> m=new TreeMap<>();
  for(int o=lo;o+4<=hi;o+=2){ int x=h(d,o); int la=-1; if((x&0xf800)==0x4800) la=((o+4)&~3)+(x&0xff)*4; else if(x==0xf8df) la=((o+4)&~3)+(h(d,o+2)&0xfff); else if((x&0xff7f)==0xed1f||(x&0xff3f)==0xed1f) { int y=h(d,o+2); if((y&0x0e00)==0x0a00){ la=((o+4)&~3)+(((x&0x80)!=0)?1:-1)*(y&0xff)*4; } }
    if(la>=0&&la+4<=d.length) m.computeIfAbsent(w(d,la),k->new ArrayList<>()).add(Integer.toHexString(o)); }
  System.out.println("constantes em faixas de endereco (valor <- instrucoes que carregam):"); int c=0;
  for(var e:m.entrySet()){ long v=e.getKey(); if(v<0x1000||v>0x2000000L) continue; System.out.printf("  0x%07x%s <- %s%n",v,(v&1)==1?" (impar)":"",e.getValue().subList(0,Math.min(3,e.getValue().size()))); if(++c>=70) break; } } }
