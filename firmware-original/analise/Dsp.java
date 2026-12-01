import java.nio.file.*; import java.util.*;
public class Dsp {
 static int h(byte[] d,int o){return (d[o]&0xff)|((d[o+1]&0xff)<<8);}
 public static void main(String[] a) throws Exception { byte[] d=Files.readAllBytes(Paths.get(a[0])); int n=d.length;
  int B=0x4000; int nb=(n+B-1)/B; int[] vfp=new int[nb], mac=new int[nb], mul=new int[nb], ldrS=new int[nb], vldr=new int[nb], flt=new int[nb];
  for(int o=0x100;o+4<=n;o+=2){ int h1=h(d,o),h2=h(d,o+2); int b=o/B;
    // VFP data-processing / transfer: hw1 = 1110 1110 xxxx xxxx (EExx) or 1110 110x (EC/ED), hw2 coproc=0xA (bits11:8 = 1010)
    if(((h1&0xff00)==0xee00||(h1&0xfe00)==0xec00) && ((h2>>8)&0xf)==0xa){ vfp[b]++; if((h1&0xff00)==0xed00||(h1&0xff00)==0xec00) vldr[b]++; }
    // SMLAD/SMLAL/SMMLA etc: FB2x/FB3x/FBCx/FB5x with hw2 Rd...
    if((h1&0xfff0)==0xfb20||(h1&0xfff0)==0xfb50||(h1&0xfff0)==0xfbc0||(h1&0xfff0)==0xfb10) mac[b]++;
    if((h1&0xfff0)==0xfb00) mul[b]++;
  }
  // float constants: aligned words that are plausible floats, in (1e-4..1e4) incl. negatives, with mantissa "not round" — count dense clusters
  for(int o=0;o+4<=n;o+=4){ int bits=(d[o]&0xff)|((d[o+1]&0xff)<<8)|((d[o+2]&0xff)<<16)|((d[o+3]&0xff)<<24); float f=Float.intBitsToFloat(bits); float af=Math.abs(f); if(af>1e-3f&&af<1e4f&&((bits>>>23)&0xff)>=0x73&&((bits>>>23)&0xff)<=0x8c&&(bits&0xff)!=0) flt[o/B]++; }
  System.out.println("blk     VFP  VFPmem  MAC  MUL32  floatLike");
  for(int b=0;b<nb;b++) System.out.printf("%06x %5d %5d %5d %5d %6d%n",b*B,vfp[b],vldr[b],mac[b],mul[b],flt[b]);
 } }
