import java.nio.file.*; import java.util.*;
public class Dsp2 {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
  // 1) VFP density at 0x400 granularity, 0xc000..0x10000 and mnemonic mix across whole code
  Map<String,Integer> mix=new TreeMap<>();
  int[] fine=new int[0x50000/0x400+1];
  for(int o=0x100;o+4<=0x50000;o+=2){ int h1=h(d,o),h2=h(d,o+2); if(!(((h1&0xff00)==0xee00||(h1&0xfe00)==0xec00)&&((h2>>8)&0xf)==0xa)) continue; fine[o/0x400]++;
    String m;
    if((h1&0xff00)==0xee00){ int op=(h1>>4)&0xf; boolean dp=(h2&0x10)==0; // bit4 of hw2=0 => data-processing
      if(!dp) m="vmov/vmrs(core<->vfp)"; else { int p=((h1>>7)&1)<<3|((h1>>4)&3)<<1|((h2>>6)&1); // approx opc
        m=switch(h1&0xff){ case 0xe0->"vmla/vmls"; case 0xe1->"vnmla/vnmls/vnmul"; case 0xe2->"vmul/vnmul"; case 0xe3->"vadd/vsub"; case 0xe8->"vdiv"; case 0xe4->"vmla/vmls(?)"; case 0xe6->"vfma?"; case 0xeb->"vmov.imm/vcvt/vabs/vneg/vsqrt/vcmp"; case 0xea->"vfma/vfms"; case 0xee->"vfnma/vfnms?"; default->"vdp-"+Integer.toHexString(h1&0xff);}; } }
    else m = (h1&0xff00)==0xed00?"vldr/vstr":(h1&0xfe00)==0xec00?"vldm/vstm/vpush/vpop":"other";
    mix.merge(m,1,Integer::sum); }
  System.out.println("VFP mnemonic classes (code 0x100-0x50000):"); mix.forEach((k,v)->System.out.println("  "+k+" = "+v));
  System.out.println("VFP per 0x400 (nonzero):"); for(int i=0;i<fine.length;i++) if(fine[i]>=20) System.out.printf("  %05x: %d%n",i*0x400,fine[i]);
  // 2) float tables: print a few runs where 8 consecutive words are 'sane' floats
  System.out.println("float-table runs (>=16 consecutive sane floats, 0x50000+):");
  int o=0x50000; while(o+4<=n){ int k=o; while(k+4<=n){ int bits=(d[k]&0xff)|((d[k+1]&0xff)<<8)|((d[k+2]&0xff)<<16)|((d[k+3]&0xff)<<24); float f=Float.intBitsToFloat(bits); float af=Math.abs(f); boolean ok= bits==0 || (af>1e-6f&&af<1e6f); if(!ok||bits==0&&false) break; k+=4;} 
    int cntNonZero=0; for(int q=o;q<k;q+=4) if(((d[q]|d[q+1]|d[q+2]|d[q+3])&0xff)!=0) cntNonZero++;
    if((k-o)/4>=64 && cntNonZero>=32){ System.out.printf("  %06x..%06x (%d words, %d nonzero) first: ",o,k,(k-o)/4,cntNonZero); int c=0; for(int q=o;q<k&&c<6;q+=4){int bits=(d[q]&0xff)|((d[q+1]&0xff)<<8)|((d[q+2]&0xff)<<16)|((d[q+3]&0xff)<<24); if(bits!=0){System.out.printf("%.5g ",Float.intBitsToFloat(bits));c++;}} System.out.println(); o=k; } else o=k+4; }
 } }
