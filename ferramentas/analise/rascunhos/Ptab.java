import java.nio.file.*; import java.util.*;
public class Ptab {
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=0xbfff00L; int n=d.length;
  System.out.println("== tabelas de ponteiros de funcao (palavras consecutivas, impares, em 0xC00100-0xC4E000), len>=5");
  int o=0x100; while(o+4<=n){ int k=o; while(k+4<=n){ long v=w(d,k); if((v&1)==1&&v>=0xc00100L&&v<0xc4e000L) k+=4; else break; }
    int len=(k-o)/4; if(len>=5){ StringBuilder sb=new StringBuilder(); for(int q=o;q<k&&q<o+4*12;q+=4) sb.append(String.format("%x ",w(d,q)-1)); System.out.printf("desl 0x%06x addr 0x%x len=%d : %s%n",o,base+o,len,sb); o=k; } else o+=4; }
  System.out.println("== tabelas de ponteiros (pares ou impares) para dados em flash 0xC50000-0xC80000 len>=6");
  o=0x100; while(o+4<=n){ int k=o; while(k+4<=n){ long v=w(d,k); if(v>=0xc4e000L&&v<0xc7c000L) k+=4; else break; } int len=(k-o)/4; if(len>=6){ StringBuilder sb=new StringBuilder(); for(int q=o;q<k&&q<o+4*10;q+=4) sb.append(String.format("%x ",w(d,q))); System.out.printf("desl 0x%06x len=%d : %s%n",o,len,sb); o=k; } else o+=4; }
 } }
