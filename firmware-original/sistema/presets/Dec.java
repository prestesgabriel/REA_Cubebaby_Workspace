public class Dec { public static void main(String[] a){
 String[] rows={"01 03 0f 00 01 3b 00 00 08 01 01 00 01 00 00 00","05 03 09 00 28 2d 10 24 06 02 01 01 01 00 00 00","06 07 09 00 11 1a 10 00 06 02 01 00 01 00 00 00","07 07 09 05 34 41 14 1e 07 04 01 01 01 00 00 00","04 02 05 05 2c 46 17 1e 07 05 01 01 01 00 00 00","01 07 07 05 34 6f 14 0c 05 02 01 01 01 00 00 00","09 04 32 50 07 64 04 0d 00 01 01 01 01 00 00 00"};
 String[] names={"1a(A,18:57)","1a(B)","1a(C)","2a(A,20:29)","2a(B)","2a(C)","padrao AC (editor)"};
 // limites mapa cubecontrol: type8 gain7 tone15 reverb15 feedback127 volume127 time31 mix118 mod15 cab8 ir1 delay1 tone1
 int[] mx={8,7,15,15,127,127,31,118,15,8,1,1,1};
 // limites mapa editor AC: TREB127 MID127 BASS127 TIME127 MOD15 VOL127 ANTIFB8 SPACE31 COMP8 IRCAB8 sw1 sw1 sw1
 int[] me={127,127,127,127,15,127,8,31,8,8,1,1,1};
 for(int r=0;r<rows.length;r++){ String[] t=rows[r].split(" "); int[] v=new int[16]; for(int i=0;i<16;i++) v[i]=Integer.parseInt(t[i],16);
  int bc=0,be=0; StringBuilder sc=new StringBuilder(), se=new StringBuilder();
  for(int i=0;i<13;i++){ if(v[i]>mx[i]){bc++;sc.append(" b"+i+"="+v[i]+">"+mx[i]);} if(v[i]>me[i]){be++;se.append(" b"+i+"="+v[i]+">"+me[i]);} }
  System.out.printf("%-20s violacoes cubecontrol=%d%s | editor-AC=%d%s%n",names[r],bc,sc,be,se); } } }
