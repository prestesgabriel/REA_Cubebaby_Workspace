import java.nio.file.*;
public class Eq {
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L;
  for(long lit: new long[]{0xc3c6ecL,0xc3c6f0L,0xc3c6f4L,0xc3c6f8L}){ int o=(int)(lit-base); long v=w(d,o); System.out.printf("literal @0x%x = 0x%x  (float=%s)%n",lit,v,Float.intBitsToFloat((int)v)); }
  long tbl=w(d,(int)(0xc3c6ecL-base)), fr=w(d,(int)(0xc3c6f8L-base));
  System.out.printf("tabela de ganhos em 0x%x, tabela de frequencias em 0x%x%n",tbl,fr);
  if(tbl>=base&&tbl<base+d.length){ int o=(int)(tbl-base); System.out.println("linhas de 10 bytes (ganho por banda, int8; valor/ unidade a confirmar):"); for(int r=0;r<24;r++){ StringBuilder sb=new StringBuilder(); for(int b=0;b<10;b++) sb.append(String.format("%4d",(int)d[o+r*10+b])); System.out.printf("  linha %2d @0x%x:%s%n",r,tbl+r*10,sb);} }
  if(fr>=base&&fr<base+d.length){ int o=(int)(fr-base); StringBuilder sb=new StringBuilder(); for(int i=0;i<12;i++) sb.append((short)((d[o+i*2]&0xff)|(d[o+i*2+1]<<8))).append(' '); System.out.println("frequencias (int16): "+sb); }
 } }
