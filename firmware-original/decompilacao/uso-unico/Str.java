import java.nio.file.*; import java.util.*; import java.util.regex.*;
public class Str { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); Pattern p=Pattern.compile(a[1],Pattern.CASE_INSENSITIVE); TreeSet<String> out=new TreeSet<>();
  int i=0; while(i<d.length){ int j=i; while(j<d.length&&d[j]>=0x20&&d[j]<0x7f) j++; if(j-i>=5){ String s=new String(d,i,j-i); if(p.matcher(s).find()) out.add("A "+(s.length()>140?s.substring(0,140):s)); } i=Math.max(j,i+1); }
  i=0; while(i+1<d.length){ int j=i; StringBuilder sb=new StringBuilder(); while(j+1<d.length&&d[j+1]==0&&d[j]>=0x20&&d[j]<0x7f){ sb.append((char)d[j]); j+=2; } if(sb.length()>=5){ String s=sb.toString(); if(p.matcher(s).find()) out.add("W "+(s.length()>140?s.substring(0,140):s)); i=j; } else i++; }
  out.stream().limit(80).forEach(System.out::println); } }
