import java.nio.file.*; import java.util.*;
public class Tab {
  static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
  public static void main(String[] a) throws Exception {
    byte[] d = Files.readAllBytes(Paths.get(a[0])); int n=d.length;
    // AT+ and path string starts (preceded by 0)
    List<Integer> st=new ArrayList<>();
    for(int i=1;i+3<n;i++){ if(d[i-1]==0 && ((d[i]=='A'&&d[i+1]=='T'&&d[i+2]=='+')||(d[i]=='0'&&d[i+1]==':'&&d[i+2]==92)||(d[i]=='S'&&d[i+1]=='I'&&d[i+2]=='N'))) st.add(i);}
    System.out.println("target strings="+st.size());
    Map<Long,Integer> h=new HashMap<>();
    for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if(v<0x10000) continue; for(int s:st){ long b=v-s; h.merge(b,1,Integer::sum);} }
    h.entrySet().stream().sorted((x,y)->y.getValue()-x.getValue()).limit(8).forEach(e->System.out.printf("delta=0x%x hits=%d%n",e.getKey(),e.getValue()));
    // ascending word runs
    System.out.println("ascending pointer runs (>=6 words, step 1..64):");
    int o=0; while(o+4<=n){ int k=o; while(k+8<=n){ long x=w(d,k), y=w(d,k+4); if(y>x&&y-x<=64&&x>0x10000) k+=4; else break;} if((k-o)/4>=6){ System.out.printf("off=%06x len=%d first=0x%x last=0x%x%n",o,(k-o)/4+1,w(d,o),w(d,k)); o=k+4;} else o+=4; }
  }
}
