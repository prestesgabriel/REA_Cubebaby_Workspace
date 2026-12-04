import java.nio.file.*; import java.util.*;
// keystream = Acifrado XOR Adecifrado (RAM do pedal); aplica em B e C e mede "cara de codigo Thumb"
public class Cifra {
  static int score(byte[] b,int s,int e){int push=0,bx=0;for(int i=s;i+1<e;i+=2){int h=(b[i]&0xff)|((b[i+1]&0xff)<<8);if((h&0xFF00)==0xB500||h==0xE92D)push++;if(h==0x4770)bx++;}return push*1000+bx;}
  public static void main(String[] a) throws Exception {
    byte[] A=Files.readAllBytes(Paths.get(a[0])), R=Files.readAllBytes(Paths.get(a[1]));
    int F=0x5200, N=0x4000, RO=0x3000;
    byte[] ks=new byte[N]; for(int i=0;i<N;i++) ks[i]=(byte)(A[F+i]^R[RO+i]);
    // periodicidade
    for(int p:new int[]{1,2,4,8,16,32,64,128,256,512,1024,2048,4096}){int ok=0;for(int i=p;i<N;i++)if(ks[i]==ks[i-p])ok++;System.out.printf("periodo %d: %.1f%% iguais%n",p,100.0*ok/(N-p));}
    StringBuilder s=new StringBuilder();for(int i=0;i<48;i++)s.append(String.format("%02x ",ks[i]));System.out.println("keystream inicio: "+s);
    System.out.println("score A cifrado: "+score(A,F,F+N)+"  A decifrado(RAM): "+score(R,RO,RO+N));
    for(int k=2;k<a.length;k++){ byte[] X=Files.readAllBytes(Paths.get(a[k])); byte[] d=new byte[N]; for(int i=0;i<N;i++) d[i]=(byte)(X[F+i]^ks[i]);
      System.out.println(Paths.get(a[k]).getFileName()+": score cifrado "+score(X,F,F+N)+" | com keystream de A: "+score(d,0,N));
      s.setLength(0);for(int i=0;i<32;i++)s.append(String.format("%02x ",d[i]));System.out.println("   inicio: "+s);
      Files.write(Paths.get(a[k]+".decif-tentativa.bin"),d); }
  }
}
