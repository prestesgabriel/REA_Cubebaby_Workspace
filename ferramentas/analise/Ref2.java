import java.nio.file.*; import java.util.*;
public class Ref2 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  // 1) qualquer palavra do arquivo (alinhada a 4) com valor em 0xC4E000-0xC7C000
  TreeMap<Long,List<Integer>> anyw=new TreeMap<>(); for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if(v>=0xc4e000L&&v<0xc7c000L) anyw.computeIfAbsent(v,k->new ArrayList<>()).add(o);} 
  System.out.println("palavras no arquivo apontando para 0xC4E000-0xC7C000: "+anyw.size()+" valores distintos");
  anyw.entrySet().stream().limit(40).forEach(e->System.out.printf("  0x%x <- desl %s%n",e.getKey(),e.getValue().subList(0,Math.min(4,e.getValue().size())).stream().map(Integer::toHexString).toList()));
  // 2) ldr.w literal e movw/movt
  int ldrw=0, hit=0; for(int o=0x100;o+4<=0x4e200;o+=2){ int x=h(d,o), y=h(d,o+2);
    if(x==0xf8df||x==0xf85f){ int imm=y&0xfff; int la=((o+4)&~3)+(x==0xf8df?imm:-imm); if(la>=0&&la+4<=n){ long v=w(d,la); ldrw++; if(v>=0xc4e000L&&v<0xc7c000L){hit++; System.out.printf("ldr.w @0x%x -> 0x%x%n",base+o,v);} } } }
  System.out.println("ldr.w literais="+ldrw+" apontando p/ tabelas="+hit);
  Map<Long,Integer> mt=new TreeMap<>(); for(int o=0x100;o+8<=0x4e200;o+=2){ int x=h(d,o), y=h(d,o+2); if((x&0xfbf0)==0xf240 && (y&0x8000)==0){ int imm=((x&0xf)<<12)|(((x>>10)&1)<<11)|(((y>>12)&7)<<8)|(y&0xff); int rd=(y>>8)&0xf; for(int p=o+4;p<=o+16&&p+4<=n;p+=2){ int x2=h(d,p), y2=h(d,p+2); if((x2&0xfbf0)==0xf2c0 && ((y2>>8)&0xf)==rd){ int hi=((x2&0xf)<<12)|(((x2>>10)&1)<<11)|(((y2>>12)&7)<<8)|(y2&0xff); long v=((long)hi<<16)|imm; if(v>=0xc4e000L&&v<0xc7c000L){ System.out.printf("movw/movt @0x%x -> 0x%x%n",base+o,v);} break; } } } }
 } }
