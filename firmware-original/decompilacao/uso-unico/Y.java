import java.nio.file.*;
public class Y { public static void main(String[] a) throws Exception { byte[] m0n=Files.readAllBytes(Paths.get(a[0])), m4=Files.readAllBytes(Paths.get(a[1])), o1=Files.readAllBytes(Paths.get(a[2])), o2=Files.readAllBytes(Paths.get(a[3])), up=Files.readAllBytes(Paths.get(a[4]));
 String[] nm={"tabelas+amps 0x60000-0x69000","IR 0x69000-0x72000","presets 0x72000-0x73000","dados 0x73000-0x7B218","fim 0x7B218-0x80000"}; int[][] r={{0x60000,0x69000},{0x69000,0x72000},{0x72000,0x73000},{0x73000,0x7b218},{0x7b218,0x80000}};
 System.out.println("regiao | mem0 nova x mem4 | mem0 nova x mem0 27/11(a) | x mem0 27/11(b) | x .up");
 for(int k=0;k<5;k++){ int d4=0,d1=0,d2=0,du=0,n4=0,nu=0; for(int f=r[k][0];f<r[k][1];f++){ int i=f-0x60000; if(f<m4.length){n4++; if(m0n[i]!=m4[f]) d4++;} if(m0n[i]!=o1[f]) d1++; if(m0n[i]!=o2[f]) d2++; if(f+0x100<up.length){nu++; if(m0n[i]!=up[f+0x100]) du++;} }
  System.out.printf("%-28s | %s | %d | %d | %s%n",nm[k], n4>0?d4+"/"+n4:"-", d1, d2, nu>0?du+"/"+nu:"-"); } } }
