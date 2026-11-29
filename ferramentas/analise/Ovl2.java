import java.nio.file.*; import java.util.*;
public class Ovl2 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 static boolean push(byte[] d,int o){ int x=h(d,o); return ((x>>8)==0xb5&&(x&0xff)!=0)||(x==0xe92d&&(h(d,o+2)&0x4000)!=0); }
 static boolean afterRet(byte[] d,int o){ for(int back=2;back<=6;back+=2){ int p=h(d,o-back); if(p==0x4770||(p>>8)==0xbd) return true; if(back>=4&&h(d,o-back)==0xe8bd) return true; if(p!=0&&p!=0xbf00) break; } return false; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L, rb=0x801e00L; int n=d.length;
  Set<Long> fn=new HashSet<>(); for(String l:Files.readAllLines(Paths.get(a[1]))) fn.add(Long.parseLong(l.split(" ")[2],16)-base);
  // 1) ponteiros impares no arquivo para enderecos de RAM 0x804000..0x812000: quantos caem em inicio de funcao no arquivo?
  for(long delta: new long[]{rb, rb+0x100, rb-0x100, rb+0x1000, rb-0x40}){ int tot=0,ok=0; Set<Long> seen=new HashSet<>();
    for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if((v&1)==0||v<0x804000L||v>=0x812000L) continue; if(!seen.add(v)) continue; long off=v-1-delta; if(off<0x200||off+4>n) continue; tot++; if(push(d,(int)off)||fn.contains(off)&&afterRet(d,(int)off)) ok++; }
    System.out.printf("delta 0x%x: ponteiros impares unicos de RAM->arquivo: %d, em inicio de funcao: %d%n",delta,tot,ok); }
  // 2) ponteiros para as funcoes de DSP usando o endereco de RAM
  long[] wrong={0xc0c184L,0xc0c5f0L,0xc0cff4L,0xc0cf28L,0xc0d638L,0xc0d8f4L,0xc0aafcL,0xc0f38eL,0xc0c880L,0xc0c46cL,0xc0c4c8L,0xc0c560L,0xc0cfccL,0xc0cfa0L,0xc0f2d0L,0xc0af48L};
  for(long f:wrong){ long ram=f-base+rb; StringBuilder s=new StringBuilder(); for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if(v==ram+1||v==ram) s.append(String.format(" desl 0x%x",o)); } System.out.printf("  %x -> RAM 0x%x : ponteiros em%s%n",f,ram,s.length()==0?" (nenhum)":s.toString()); } } }
