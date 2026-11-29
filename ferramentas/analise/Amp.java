import java.nio.file.*; import java.util.*;
public class Amp {
 public static void main(String[] a) throws Exception { byte[] up=Files.readAllBytes(Paths.get(a[0])); byte[] dev=Files.readAllBytes(Paths.get(a[1]));
  System.out.println("amp | pedal==.up (bytes diferentes em 0x62C) | ultimo byte nao-zero | primeiros 64 bytes do pedal");
  for(int k=0;k<9;k++){ int f=0x60000+k*0x1000; int dif=0,last=0; for(int i=0;i<0x1000;i++){ if(i<0x62c && dev[f+i]!=up[f+0x100+i]) dif++; if(dev[f+i]!=0) last=i; }
    StringBuilder s=new StringBuilder(); for(int i=0;i<24;i++) s.append(String.format("%02x ",dev[f+i]&0xff)); System.out.printf("%d | %d | 0x%x | %s%n",k,dif,last,s); }
  // perfil do bloco 0: quais trechos parecem float alinhado, em cada um dos 4 alinhamentos
  int f=0x60000; System.out.println("-- amp 0: contagem de floats plausiveis por alinhamento em fatias de 0x80 bytes");
  for(int s=0;s<0x62c;s+=0x80){ StringBuilder sb=new StringBuilder(String.format("  +0x%03x:",s)); for(int al=0;al<4;al++){ int ok=0,tot=0; for(int o=s+al;o+4<=Math.min(s+0x80,0x62c);o+=4){ int b=(dev[f+o]&0xff)|((dev[f+o+1]&0xff)<<8)|((dev[f+o+2]&0xff)<<16)|((dev[f+o+3]&0xff)<<24); float v=Math.abs(Float.intBitsToFloat(b)); tot++; if(b==0||(v>1e-5f&&v<2e4f)) ok++; } sb.append(String.format(" al%d=%2d/%2d",al,ok,tot)); } System.out.println(sb); } } }
