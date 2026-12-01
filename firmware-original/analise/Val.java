import java.nio.file.*; import java.util.*;
public class Val {
 static long w(byte[] d,int o){return (d[o]&0xffL)|((d[o+1]&0xffL)<<8)|((d[o+2]&0xffL)<<16)|((d[o+3]&0xffL)<<24);}
 static boolean push(byte[] d,long o){ if(o<0||o+4>d.length||(o&1)!=0) return false; int hi=d[(int)o+1]&0xff; int h=(d[(int)o]&0xff)|(hi<<8); return hi==0xb5||hi==0xb4||h==0xe92d; }
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); long base=Long.decode(a[1]); int n=d.length;
  int odd=0,oddPush=0, even=0, evenStr=0; Set<Integer> st=new HashSet<>();
  for(int i=1;i+3<n;i++) if(d[i-1]==0&&d[i]>=0x20&&d[i]<0x7f){int j=i;while(j<n&&d[j]>=0x20&&d[j]<0x7f)j++; if(j-i>=4&&j<n&&d[j]==0) st.add(i);}
  for(int o=0;o+4<=n;o+=4){ long v=w(d,o); if(v<base||v>=base+n) continue; long off=v-base;
    if((v&1)==1){odd++; if(push(d,off-1)) oddPush++;} else { even++; if(st.contains((int)off)) evenStr++; } }
  System.out.printf("base=0x%x: words in file range: odd=%d (->push %d) even=%d (->string start %d); strings=%d%n",base,odd,oddPush,even,evenStr,st.size());
 } }
