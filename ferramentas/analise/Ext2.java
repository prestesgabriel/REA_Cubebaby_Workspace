import java.nio.file.*; import java.util.*;
public class Ext2 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int lim=0x4e200;
  TreeMap<String,Integer> reg=new TreeMap<>(); Map<Long,Integer> cnt=new HashMap<>(); int total=0;
  for(int o=0x100;o+4<=lim;o+=2){ int h1=h(d,o),h2=h(d,o+2); if((h1&0xf800)!=0xf000||(h2&0xd000)!=0xd000) continue;
    int S=(h1>>10)&1,i10=h1&0x3ff,J1=(h2>>13)&1,J2=(h2>>11)&1,i11=h2&0x7ff;int I1=1^(J1^S),I2=1^(J2^S);
    int imm=(S<<24)|(I1<<23)|(I2<<22)|(i10<<12)|(i11<<1); if(S==1) imm|=0xfe000000; long t=(base+o+4+imm)&0xffffffffL; total++;
    String r; if(t>=0xc00000L&&t<0xc4e200L) r="imagem (0xC00000-0xC4E200)"; else if(t>=0xb00000L&&t<0xc00000L) r="0xB00000-0xBFFFFF (abaixo da imagem)"; else if(t<0x100000L) r="0x000000-0x0FFFFF (baixo/ROM)"; else if(t>=0x800000L&&t<0x900000L) r="0x800000-0x8FFFFF (RAM)"; else r="outro 0x"+Long.toHexString(t>>>20)+"xxxxx";
    reg.merge(r,1,Integer::sum); if(t>=0xb00000L&&t<0xc00000L) cnt.merge(t,1,Integer::sum); }
  System.out.println("BL total="+total); reg.forEach((k,v)->System.out.printf("  %-42s %d%n",k,v));
  long mn=Long.MAX_VALUE,mx=0; for(long t:cnt.keySet()){ mn=Math.min(mn,t); mx=Math.max(mx,t);} System.out.printf("destinos em 0xB..: %d distintos, min=0x%x max=0x%x%n",cnt.size(),mn,mx);
  cnt.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(12).forEach(e->System.out.printf("   0x%x : %d chamadas%n",e.getKey(),e.getValue())); } }
