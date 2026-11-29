import java.nio.file.*;
public class UpDiff {
  static String reg(int o){
    if(o<0x100)return "cabecalho"; if(o<0x410)return "HLKJ"; if(o<0x2100)return "RAM3 boot"; if(o<0x2200)return "config 0x2100";
    if(o<0x5200)return "RAM1 direto"; if(o<0x9200)return "RAM1 CIFRADO"; if(o<0xA200)return "RAM1 direto2"; if(o<0x12100)return "RAM2";
    if(o<0x60100)return "codigo flash"; if(o<0x69100)return "amps"; if(o<0x71100)return "IRs"; return "dados/sistema";
  }
  public static void main(String[] a) throws Exception {
    byte[] x=Files.readAllBytes(Paths.get(a[0])), y=Files.readAllBytes(Paths.get(a[1]));
    int n=Math.min(x.length,y.length), tot=0, runs=0; int i=0;
    java.util.TreeMap<String,Integer> por=new java.util.TreeMap<>();
    StringBuilder sb=new StringBuilder();
    while(i<n){ if(x[i]==y[i]){i++;continue;} int s=i; int last=i; while(i<n && (x[i]!=y[i] || i-last<8)){ if(x[i]!=y[i]){last=i;tot++; por.merge(reg(i),1,Integer::sum);} i++; }
      runs++; if(runs<=60){ sb.append(String.format("  0x%06X-0x%06X (%d B) %s  A:",s,last,last-s+1,reg(s))); for(int k=s;k<=Math.min(last,s+15);k++)sb.append(String.format(" %02x",x[k])); sb.append("  X:"); for(int k=s;k<=Math.min(last,s+15);k++)sb.append(String.format(" %02x",y[k])); sb.append("\n"); } }
    System.out.println("bytes diferentes: "+tot+" em "+runs+" trechos; por regiao: "+por);
    System.out.print(sb);
  }
}
