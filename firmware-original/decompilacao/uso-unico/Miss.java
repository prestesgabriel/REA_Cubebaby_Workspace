import java.nio.file.*; import java.util.*;
// Inventario: destinos de BL (com o mapa correto) que caem FORA do conteudo do arquivo.
public class Miss {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long run(long o){ for(long[] r:RAM) if(o>=r[0]&&o<r[1]) return r[2]+(o-r[0]); return 0xbfff00L+o; }
 static boolean inFile(long a){ for(long[] r:RAM) if(a>=r[2]&&a<r[2]+(r[1]-r[0])) return true; long o=a-0xbfff00L; return o>=0x100&&o<0x7b318&&!(o>=0x2200&&o<0x12100); }
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  TreeSet<Long> fn=new TreeSet<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fn.add(Long.parseLong(l.split(" ")[2],16));
  // so considera BLs que estao dentro de funcoes conhecidas (reduz falsos positivos)
  TreeMap<Long,Long> fsz=new TreeMap<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fsz.put(Long.parseLong(l.split(" ")[2],16),Long.parseLong(l.split("size=")[1].split(" ")[0]));
  Map<Long,Integer> cnt=new TreeMap<>(); int tot=0;
  for(int o=0x800;o+4<=0x4f100;o+=2){ long pc=run(o); var e=fsz.floorEntry(pc); if(e==null||pc>=e.getKey()+e.getValue()) continue;
   int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
   int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S); int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000;
   long t=(pc+4+imm)&0xffffffffL; tot++; if(!inFile(t)) cnt.merge(t,1,Integer::sum); }
  TreeMap<String,int[]> reg=new TreeMap<>();
  for(var e:cnt.entrySet()){ long t=e.getKey(); String r= t<0x100000L?"A ROM baixa 0x000000-0x0FFFFF": (t>=0x800000L&&t<0x840000L)?"B RAM sem conteudo no arquivo": (t>=0xb00000L&&t<0xbfff00L)?"C biblioteca 0xB00000-0xBFFEFF":"D outro (provavel falso BL)"; int[] v=reg.computeIfAbsent(r,k->new int[3]); v[0]++; v[1]+=e.getValue(); }
  System.out.println("BL dentro de funcoes conhecidas: "+tot);
  for(var e:reg.entrySet()) System.out.printf("%s: %d funcoes distintas, %d chamadas%n",e.getKey(),e.getValue()[0],e.getValue()[1]);
  for(String r:new String[]{"A","B","C"}){ long mn=Long.MAX_VALUE,mx=0; for(var e:cnt.entrySet()){ long t=e.getKey(); boolean m= r.equals("A")?t<0x100000L: r.equals("B")?(t>=0x800000L&&t<0x840000L):(t>=0xb00000L&&t<0xbfff00L); if(m){mn=Math.min(mn,t);mx=Math.max(mx,t);} } System.out.printf("  faixa %s: 0x%x .. 0x%x%n",r,mn,mx); }
  System.out.println("as 12 mais chamadas:"); cnt.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(12).forEach(e->System.out.printf("  0x%07x x%d%n",e.getKey(),e.getValue())); } }
