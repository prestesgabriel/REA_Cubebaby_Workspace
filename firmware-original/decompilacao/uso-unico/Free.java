import java.nio.file.*; import java.util.*;
public class Free { public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
 System.out.println("== blocos contiguos de zeros >= 2 KB (deslocamento no arquivo -> endereco CPU 0xBFFF00+, flash SysEx = desl-0x100)");
 int total=0; int i=0; while(i<n){ if(d[i]==0){ int j=i; while(j<n&&d[j]==0) j++; if(j-i>=0x800){ System.out.printf("  desl 0x%05x-0x%05x  %6d B  (CPU 0x%x, SysEx 0x%x)%n",i,j,j-i,0xbfff00L+i,i-0x100); total+=j-i; } i=j; } else i++; }
 System.out.printf("total de zeros em blocos >=2KB: %d B (%.0f KB) de %d B%n",total,total/1024.0,n);
 int ff=0; for(byte b:d) if((b&0xff)==0xff) ff++; System.out.println("bytes 0xFF no arquivo: "+ff);
 // ultima palavra nao zero antes de cada grande bloco para estimar fim dos dados
 int last=n-1; while(last>0&&d[last]==0) last--; System.out.printf("ultimo byte nao zero: desl 0x%x%n",last);
 // maior endereco de RAM referenciado por ldr literal (0x800000-0x900000)
 long maxr=0, minr=Long.MAX_VALUE; for(int o=0x100;o+2<=0x4e200;o+=2){ int x=(d[o]&0xff)|((d[o+1]&0xff)<<8); if((x&0xf800)!=0x4800) continue; int la=((o+4)&~3)+(x&0xff)*4; if(la+4>n) continue; long v=(d[la]&0xffL)|((d[la+1]&0xffL)<<8)|((d[la+2]&0xffL)<<16)|((d[la+3]&0xffL)<<24); if(v>=0x800000L&&v<0x900000L){ maxr=Math.max(maxr,v); minr=Math.min(minr,v);} }
 System.out.printf("RAM referenciada por literais: 0x%x .. 0x%x (>= %d KB usados)%n",minr,maxr,(maxr-0x800000L)/1024); } }
