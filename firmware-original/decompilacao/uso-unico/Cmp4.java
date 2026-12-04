import java.nio.file.*; import java.util.*;
public class Cmp4 { public static void main(String[] a) throws Exception { byte[] dv=Files.readAllBytes(Paths.get(a[0])), up=Files.readAllBytes(Paths.get(a[1]));
 int n=Math.min(dv.length, up.length-0x100); int diff=0; List<int[]> runs=new ArrayList<>(); int s=-1;
 for(int i=0;i<n;i++){ boolean d=dv[i]!=up[i+0x100]; if(d){diff++; if(s<0)s=i;} else if(s>=0){runs.add(new int[]{s,i}); s=-1;} } if(s>=0) runs.add(new int[]{s,n});
 System.out.printf("comparados %d bytes (pedal 0xC00000.. x .up 0x100..): diferentes=%d (%.4f%%), trechos=%d%n",n,diff,100.0*diff/n,runs.size());
 Map<String,Integer> zone=new TreeMap<>(); for(int[] r:runs){ int o=r[0]+0x100; String z=o<0x2200?"cabecalho/codigo flash 0x100-0x2200":o<0x12100?"trecho que roda na RAM 0x2200-0x12100":o<0x60100?"codigo flash 0x12100-0x60100":o<0x69100?"amps 0x60100-0x69100":o<0x72100?"IR 0x69100-0x72100":"dados 0x72100+"; zone.merge(z,r[1]-r[0],Integer::sum); }
 zone.forEach((k,v)->System.out.println("  "+k+": "+v+" bytes diferentes"));
 int c=0; for(int[] r:runs){ if(c++>=15) break; StringBuilder p=new StringBuilder(),q=new StringBuilder(); for(int i=r[0];i<Math.min(r[1],r[0]+8);i++){ p.append(String.format("%02x",dv[i])); q.append(String.format("%02x",up[i+0x100])); } System.out.printf("  end 0x%06x (desl .up 0x%05x) len %d: pedal %s | .up %s%n",0xC00000+r[0],r[0]+0x100,r[1]-r[0],p,q); } } }
