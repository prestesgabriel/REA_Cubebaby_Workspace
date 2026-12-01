import java.nio.file.*;
public class X { public static void main(String[] a) throws Exception { byte[] m4=Files.readAllBytes(Paths.get(a[0])), m0=Files.readAllBytes(Paths.get(a[1])); int d=0,n=0;
 for(int f=0x60000; f<0x7b218 && f<m4.length; f++){ n++; if(m4[f]!=m0[f]) d++; } System.out.printf("flash 0x60000-0x7B218: mem4 (0xC00000+) x mem0 (dump 27/11): %d de %d bytes diferentes%n",d,n);
 int a0=0; for(int i=0;i<0x1000;i++) if(m4[0x60000+i]!=m0[0x60000+i]) a0++; System.out.println("setor do amp 0 (0x60000): diferencas mem4 x mem0 = "+a0); } }
