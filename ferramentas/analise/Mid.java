import java.nio.file.*; import java.util.*;
public class Mid { public static void main(String[] a) throws Exception { String src=Files.readString(Paths.get(a[0]));
  TreeMap<Long,long[]> fn=new TreeMap<>(); for(String l:src.split("\n")) if(l.startsWith("//#### FUNC ")){ String[] t=l.split(" "); fn.put(Long.parseLong(t[2],16), new long[]{Long.parseLong(l.split("size=")[1].split(" ")[0])}); }
  java.util.regex.Matcher m=java.util.regex.Pattern.compile("func_0x([0-9a-f]{8})").matcher(src); TreeSet<Long> s=new TreeSet<>(); while(m.find()) s.add(Long.parseLong(m.group(1),16));
  int mid=0,none=0; for(long t:s){ var e=fn.floorEntry(t); if(e!=null&&t<e.getKey()+e.getValue()[0]){ mid++; if(mid<=6) System.out.printf("  0x%x esta DENTRO de FUN_%x (meio de funcao)%n",t,e.getKey()); } else { none++; System.out.printf("  0x%x fora de qualquer funcao%n",t); } }
  System.out.println("total distintos="+s.size()+" meio-de-funcao="+mid+" fora="+none); } }
