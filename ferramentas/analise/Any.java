import java.nio.file.*;
public class Any { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0]));
  for(int i=1;i<a.length;i++){ long t=Long.parseLong(a[i],16); StringBuilder s=new StringBuilder(); for(int o=0;o+4<=d.length;o+=2){ long v=(d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24); if(v==t||v==t+1) s.append(String.format(" 0x%x(%s)",o,v==t?"par":"impar")); } System.out.println(a[i]+":"+(s.length()==0?" nenhuma":s)); } } }
