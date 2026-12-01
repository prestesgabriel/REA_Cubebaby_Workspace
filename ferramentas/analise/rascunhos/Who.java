import java.nio.file.*; import java.util.*;
// Para cada alvo: palavras no arquivo iguais a alvo|1 (ou alvo), qual ldr carrega essa palavra e em que funcao esta.
public class Who {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  TreeMap<Long,Long> fn=new TreeMap<>(); for(String l:Files.readAllLines(Paths.get(a[1]))){ String[] t=l.split(" "); long e=Long.parseLong(t[2],16); long sz=Long.parseLong(l.split("size=")[1].split(" ")[0]); fn.put(e,sz); }
  for(int k=2;k<a.length;k++){ long tg=Long.parseLong(a[k],16); StringBuilder sb=new StringBuilder("alvo "+a[k]+":");
   for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if(v!=tg+1&&v!=tg) continue; List<String> users=new ArrayList<>();
     for(int p=Math.max(0x100,o-4100);p+2<=o;p+=2){ int x=h(d,p); int la=-1; if((x&0xf800)==0x4800) la=((p+4)&~3)+(x&0xff)*4; else if(x==0xf8df) la=((p+4)&~3)+(h(d,p+2)&0xfff); if(la==o){ long ia=base+p; var e=fn.floorEntry(ia); users.add((e!=null&&ia<e.getKey()+e.getValue()+64)?("FUN_"+Long.toHexString(e.getKey())):("?@"+Long.toHexString(ia))); } }
     sb.append(String.format("  palavra@0x%x usada por %s;",base+o,users.isEmpty()?"(ninguem: tabela/dado)":new LinkedHashSet<>(users))); }
   System.out.println(sb); } } }
