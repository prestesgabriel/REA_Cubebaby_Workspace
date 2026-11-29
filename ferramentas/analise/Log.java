import java.nio.file.*; import java.util.*;
public class Log { public static void main(String[] a) throws Exception { byte[] f=Files.readAllBytes(Paths.get(a[0])); int base=0x72000;
 Map<String,Integer> ids=new LinkedHashMap<>(); StringBuilder tl=new StringBuilder(); int n=0, last=-1;
 for(int r=0;r<0x800/0x40;r++){ int o=base+r*0x40; boolean ff=true; for(int i=0;i<0x40;i++) if((f[o+i]&0xff)!=0xff){ff=false;break;} if(ff){ continue; }
   String key=""; for(int i=0;i<48;i++) key+=String.format("%02x",f[o+i]&0xff); boolean magic=(f[o+60]==0x78&&f[o+61]==0x56&&f[o+62]==0x34&&f[o+63]==0x12);
   if(!ids.containsKey(key)) ids.put(key,ids.size()+1); int id=ids.get(key); n++; last=r;
   tl.append(String.format("  0x%05x reg %2d: banco #%d%s%n",o,r,id,magic?"":"  (SEM marca 0x12345678)")); }
 System.out.print(tl); System.out.println("registros="+n+" bancos distintos="+ids.size()+" ultimo registro na posicao "+last);
 for(var e:ids.entrySet()){ String k=e.getKey(); StringBuilder s=new StringBuilder(); for(int p=0;p<3;p++){ s.append("  P"+"ABC".charAt(p)+": "); for(int b=0;b<13;b++) s.append(Integer.parseInt(k.substring(p*32+b*2,p*32+b*2+2),16)).append(b<12?",":""); } System.out.println("banco #"+e.getValue()+s); }
 } }
