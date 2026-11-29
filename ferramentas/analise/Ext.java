import java.nio.file.*; import java.util.*;
public class Ext {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length; int lim=0x4e200;
  Map<Long,Integer> ext=new HashMap<>(); Map<Long,List<Long>> callers=new HashMap<>(); int total=0,out=0;
  for(int o=0x100;o+4<=lim;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long t=base+o+4+imm; total++;
    if(t<0xc00000L||t>=0xc4e000L){ out++; ext.merge(t,1,Integer::sum); callers.computeIfAbsent(t,k->new ArrayList<>()).add(base+o);} }
  System.out.println("BL total="+total+" para fora da imagem="+out+" destinos distintos="+ext.size());
  ext.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(25).forEach(e->{ List<Long> c=callers.get(e.getKey()); System.out.printf("  0x%08x  %3d chamadas  ex.: %s%n",e.getKey(),e.getValue(),c.subList(0,Math.min(3,c.size())).stream().map(Long::toHexString).toList()); });
  TreeMap<Long,Integer> reg=new TreeMap<>(); for(var e:ext.entrySet()) reg.merge(e.getKey()>>>12,e.getValue(),Integer::sum);
  System.out.println("por pagina de 4 KB (endereco>>12 : chamadas):"); reg.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(10).forEach(e->System.out.printf("  0x%08x : %d%n",e.getKey()<<12,e.getValue()));
 } }
