import java.nio.file.*;
public class Dat {
 static final long[][] RAM={{0x2200,0xa200,0x804000L},{0xa200,0x12100,0x830400L}};
 static long toOff(long a){ for(long[] r:RAM) if(a>=r[2]&&a<r[2]+(r[1]-r[0])) return r[0]+(a-r[2]); if(a>=0xbfff00L&&a<0xbfff00L+0x7b318) return a-0xbfff00L; return -1; }
 public static void main(String[] x) throws Exception { byte[] d=Files.readAllBytes(Paths.get(x[0]));
  for(int i=1;i<x.length;i++){ long a=Long.parseLong(x[i],16); long o=toOff(a); if(o<0){System.out.println(x[i]+": fora do arquivo");continue;}
   long v=(d[(int)o]&0xffL)|((d[(int)o+1]&0xffL)<<8)|((d[(int)o+2]&0xffL)<<16)|((d[(int)o+3]&0xffL)<<24); long to=toOff(v);
   System.out.printf("DAT_%s = 0x%08x  float=%s%s%n",x[i],v,Float.intBitsToFloat((int)v), to>=0?String.format("  (aponta p/ arquivo 0x%x)",to):(v>=0x800000&&v<0x840000?"  (RAM, sem conteudo no arquivo)":"")); } } }
