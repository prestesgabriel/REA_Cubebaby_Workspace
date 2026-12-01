import java.nio.file.*; import java.util.*;
public class Sx {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  String[] keys={"SINCO-CubeBaby","SINCO","USB-Midi","sl_update","CardReader","SL-BLE","USB-Audio"};
  for(String k:keys){ byte[] p=k.getBytes(); for(int i=0;i+p.length<=n;i++){ int j=0; while(j<p.length&&d[i+j]==p[j]) j++; if(j==p.length){ long addr=base+i; List<String> refs=new ArrayList<>();
     for(int o=0x100;o+2<=0x4e200;o+=2){ int x=h(d,o); long v=-1; if((x&0xf800)==0x4800){ int la=((o+4)&~3)+(x&0xff)*4; if(la+4<=n) v=w(d,la);} else if(x==0xf8df){ int la=((o+4)&~3)+(h(d,o+2)&0xfff); if(la+4<=n) v=w(d,la);} if(v==addr) refs.add(Long.toHexString(base+o)); }
     for(int o=0;o+4<=n;o+=4) if(w(d,o)==addr) refs.add("ptr@"+Long.toHexString(base+o));
     System.out.printf("%-16s @0x%x refs=%s%n",k,addr,refs); } } } } }
