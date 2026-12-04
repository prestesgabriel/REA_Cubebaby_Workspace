import java.nio.file.*;
// Monta a imagem de RAM1 (0x804000-0x80C000) de uma variante: arquivo 0x2230..0xA200 em +0x30,
// secao 0x5200..0x9200 decifrada com o keystream de A (A cifrado XOR RAM do pedal), ou copiada se --claro.
public class MkRam1 {
  public static void main(String[] a) throws Exception {
    byte[] A=Files.readAllBytes(Paths.get(a[0])), R=Files.readAllBytes(Paths.get(a[1])), X=Files.readAllBytes(Paths.get(a[2]));
    boolean claro=a.length>4 && a[4].equals("--claro");
    byte[] img=new byte[0x8000];
    System.arraycopy(X,0x2230,img,0x30,0xA200-0x2230);
    for(int i=0;i<0x4000;i++){ byte ks=(byte)(A[0x5200+i]^R[0x3000+i]); img[0x3000+i]= claro? X[0x5200+i] : (byte)(X[0x5200+i]^ks); }
    Files.write(Paths.get(a[3]),img);
    int d=0; for(int i=0;i<0x8000;i++) if(img[i]!=R[i]) d++;
    System.out.println(a[3]+" gravado; bytes diferentes da RAM1 real do pedal (A): "+d);
  }
}
