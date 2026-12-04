import java.nio.file.*; import java.util.*;
public class Low { public static void main(String[] a) throws Exception { byte[] f=Files.readAllBytes(Paths.get(a[0]));
 int nonff=0; for(int i=0;i<0x60000;i++) if((f[i]&0xff)!=0xff) nonff++;
 System.out.printf("0x0-0x5FFFF: bytes nao-FF = %d de %d (%.2f%%)%n",nonff,0x60000,100.0*nonff/0x60000);
 System.out.println("segmentos nao-FF (inicio, tamanho, primeiros 16 bytes):"); int i=0,c=0; while(i<0x60000&&c<40){ if((f[i]&0xff)!=0xff){ int j=i; int gap=0; while(j<0x60000&&gap<16){ if((f[j]&0xff)!=0xff) gap=0; else gap++; j++; } j-=gap; StringBuilder sb=new StringBuilder(); for(int q=i;q<Math.min(j,i+16);q++) sb.append(String.format("%02x ",f[q]&0xff)); System.out.printf("  0x%05x len=%d : %s%n",i,j-i,sb); c++; i=j; } else i++; }
 // distribuicao de valores nao-FF
 int[] h=new int[256]; for(int q=0;q<0x60000;q++) h[f[q]&0xff]++; StringBuilder sb=new StringBuilder(); for(int v=0;v<255;v++) if(h[v]>0) sb.append(String.format("%02x:%d ",v,h[v])); System.out.println("valores nao-FF: "+sb);
 // 0x72000 e vizinhos
 System.out.println("0x72000 blocos:"); for(int b=0x72000;b<0x74000;b+=0x200){ StringBuilder s=new StringBuilder(); int nz=0; for(int q=b;q<b+0x200;q++) if((f[q]&0xff)!=0xff) nz++; System.out.printf("  0x%x nao-FF=%d%n",b,nz); }
 } }
