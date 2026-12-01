
//#### 008314e0

void FUN_008314e0(uint param_1)

{
  ushort *puVar1;
  undefined4 *puVar2;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  int iVar6;
  undefined1 *puVar7;
  char *pcVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  byte *extraout_r2;
  byte *extraout_r2_00;
  byte *extraout_r2_01;
  byte *pbVar12;
  byte bVar13;
  uint uVar14;
  uint extraout_r3;
  uint extraout_r3_00;
  uint extraout_r3_01;
  char cVar15;
  undefined4 unaff_r4;
  float *pfVar16;
  float fVar17;
  float fVar18;
  
  FUN_00833bfc();
  pcVar8 = DAT_00c12478;
  iVar9 = DAT_00c1245c;
  puVar7 = DAT_00c12454;
  pbVar12 = DAT_0083212c;
  puVar1 = DAT_0083211c;
  if (param_1 != DAT_00831500) {
    if (param_1 == DAT_00c12450) {
LAB_00c1243a:
      if (DAT_00c12454[1] == '\x03') {
        FUN_00c26c20();
LAB_00c121fe:
        FUN_00c1b254();
        bVar13 = *(byte *)(iVar9 + 0x4d);
      }
      else {
        FUN_00c26bc0();
LAB_00c12430:
        FUN_00c175b4();
        bVar13 = *(byte *)(iVar9 + 0x4c);
      }
      uVar14 = (uint)bVar13;
      uVar10 = 6;
    }
    else {
      if (param_1 < DAT_00c12450) {
        if (param_1 == DAT_00c12450 - 0x300000) goto LAB_00c1243a;
        if (param_1 < DAT_00c12450 - 0x300000) {
          if (param_1 == DAT_00c12450 - 0x300003) {
            if (DAT_00c12454[1] == '\0') {
              FUN_00c17834();
            }
            goto LAB_008096b0;
          }
          if (param_1 < DAT_00c12450 - 0x300003) {
            uVar14 = DAT_00c12450 - 0x300004;
LAB_00c121d6:
            if (param_1 == uVar14) {
              if (DAT_00c12454[1] == '\0') {
                FUN_00c1781c();
              }
              goto LAB_008096b0;
            }
            goto LAB_00c121dc;
          }
          if (param_1 == DAT_00c12458) {
            if (DAT_00c12454[1] == '\0') {
              FUN_00c17804();
            }
            else if (DAT_00c12454[1] == '\x03') {
              do {
                iVar9 = FUN_00c1275c();
                if (iVar9 == 0) {
                  FUN_00c12848(1);
                  iVar9 = FUN_0080b0d0();
                  if (iVar9 == 1) {
                    FUN_00c24004(0);
                    FUN_00c46c04(0x11,0);
                  }
                  uVar10 = 4;
                }
                else {
                  FUN_00c12848(0);
                  uVar10 = 5;
                }
                FUN_00c20978(uVar10,0xffffffff);
                iVar9 = FUN_008044be(param_1);
              } while (iVar9 << 0x1f < 0);
            }
            goto LAB_008096b0;
          }
          uVar14 = DAT_00c12458 + 1;
        }
        else {
          if (param_1 == DAT_00c12460) {
            cVar15 = DAT_00c12454[1];
            if (cVar15 == '\0') {
              if (*DAT_00c12478 == '\x01') {
                FUN_00c1b28c();
              }
            }
            else if (cVar15 == '\x01') {
              FUN_00c1b2c8();
            }
            else if (cVar15 == '\x03') {
              iVar9 = FUN_00c1b2d4();
              if (iVar9 == 2) {
                FUN_00c1b174();
              }
              else if (iVar9 == 4) {
                FUN_00c1b1cc();
              }
            }
            goto LAB_008096b0;
          }
          if (param_1 < DAT_00c12460) {
            if (param_1 == DAT_00c12460 - 0xffffa) goto LAB_008096b0;
            uVar14 = DAT_00c12460 - 0xffff9;
            goto LAB_00c121d6;
          }
          if (param_1 == DAT_00c12464) {
            iVar9 = FUN_00c1270c();
            if (iVar9 == 0) {
              FUN_00c126a4(3,1);
            }
            else {
              FUN_00c12720();
            }
            goto LAB_008096b0;
          }
          uVar14 = DAT_00c12464 + 0x100003;
        }
LAB_00c121ec:
        if (param_1 != uVar14) {
LAB_00c121dc:
          FUN_00c46f4a();
          goto LAB_008096b0;
        }
        if (DAT_00c12454[1] != '\x03') {
          FUN_00c26b8c();
          goto LAB_00c12430;
        }
        FUN_00c26bf4();
        goto LAB_00c121fe;
      }
      if (param_1 != DAT_00c12468) {
        if (param_1 < DAT_00c12468) {
          if (param_1 != DAT_00c1246c) {
            if (param_1 < DAT_00c1246c) {
              uVar14 = DAT_00c1246c - 1;
              goto LAB_00c121ec;
            }
            if (param_1 == DAT_00c12470) {
              if (*DAT_00c12478 != '\0') {
                *DAT_00c12484 = 0;
                *DAT_00c12488 = 0;
                FUN_0080b214(10);
                FUN_00c120fe();
                FUN_00c4d440(*DAT_00c1248c != '\0');
                uVar10 = FUN_0080b9f8();
                *DAT_00c12474 = uVar10;
                FUN_00c49a98();
                if (*pcVar8 == '\x01') {
                  FUN_00c120fe();
                }
                *pcVar8 = '\0';
                puVar7[1] = 0;
              }
              goto LAB_008096b0;
            }
            if (param_1 == DAT_00c12470 + 2) {
              FUN_00c120fe();
              FUN_00c12140();
              FUN_0080b214(9);
              FUN_0080b218();
              *DAT_00c12474 = 0xffffffff;
              FUN_00c49a98();
              *DAT_00c12478 = '\x01';
              goto LAB_008096b0;
            }
            goto LAB_00c121dc;
          }
        }
        else if (param_1 != DAT_00c1247c) {
          if (param_1 < DAT_00c1247c) {
            if (param_1 != DAT_00c1247c - 9) {
              uVar14 = DAT_00c1247c - 1;
              goto LAB_00c121ec;
            }
            iVar9 = FUN_00c20c10();
            if (iVar9 != 1) goto LAB_008096b0;
            uVar14 = 0xffffffff;
            uVar10 = 3;
          }
          else if (param_1 == DAT_00c12480) {
            if ((DAT_00c12454[1] != '\x03') || (DAT_00c12454[0x24] == '\b')) goto LAB_008096b0;
            iVar9 = FUN_0080b0d0();
            if (iVar9 == 1) {
              FUN_00c24004(0);
              FUN_00c46c04(0x11,0);
            }
            uVar14 = 0xffffffff;
            uVar10 = 4;
          }
          else {
            if (param_1 != DAT_00c12480 + 1) goto LAB_00c121dc;
            if (DAT_00c12454[1] != '\x03') goto LAB_008096b0;
            uVar14 = 0xffffffff;
            uVar10 = 5;
          }
          goto LAB_00c12308;
        }
        goto LAB_00c1243a;
      }
      iVar9 = FUN_00c20c10();
      if ((iVar9 == 2) || ((byte)puVar7[1] - 1 < 3)) goto LAB_008096b0;
      iVar9 = FUN_0080b0d0();
      if (iVar9 == 1) {
        FUN_00c24004(0);
        FUN_00c46c04(0x11,0);
      }
      uVar14 = 0xffffffff;
      uVar10 = 1;
    }
LAB_00c12308:
    FUN_00c20978(uVar10,uVar14);
LAB_008096b0:
    *DAT_008096b8 = *puVar7;
    return;
  }
  if (*DAT_0083211c < 400) {
    return;
  }
  if (*DAT_0083211c == 400) {
    FUN_00c49e40();
    puVar2 = DAT_00832120;
    *DAT_00832120 = 0xffffffff;
    puVar2[1] = 0xffffffff;
    *(undefined2 *)(puVar2 + 2) = 0xffff;
    *DAT_00832124 = 1;
    FUN_0080bbf0(0x10,0xd);
    FUN_0080bc44(0x10,0x100);
    *puVar1 = 0x191;
    return;
  }
  uVar14 = (uint)*DAT_00832128;
  if (*DAT_0083212c != uVar14) {
    *DAT_0083212c = *DAT_00832128;
    if (uVar14 == 0) {
      iVar9 = FUN_00c12720();
      pbVar12 = extraout_r2;
      uVar14 = extraout_r3;
      if (iVar9 != 0) {
        cVar15 = 'd';
        do {
          iVar9 = FUN_00c1270c();
          pbVar12 = extraout_r2_00;
          uVar14 = extraout_r3_00;
          if (iVar9 == 0) break;
          cVar15 = cVar15 + -1;
          FUN_0000f250(10);
          pbVar12 = extraout_r2_01;
          uVar14 = extraout_r3_01;
        } while (cVar15 != '\0');
      }
      uVar11 = 0;
      uVar10 = 0;
    }
    else {
      uVar11 = 2;
      uVar10 = 1;
    }
    FUN_00c4d440(uVar10,uVar11,pbVar12,uVar14,unaff_r4);
  }
  iVar6 = DAT_0083214c;
  pbVar5 = DAT_00832148;
  iVar4 = DAT_0083213c;
  iVar9 = DAT_00832134;
  pbVar3 = DAT_00832130;
  pbVar12 = DAT_00832124;
  puVar2 = DAT_00832120;
  if (*DAT_00832130 == 0) {
    FUN_00831aa8();
    FUN_00831b08(iVar9);
    puVar2 = DAT_00832120;
    if (*(char *)((int)DAT_00832120 + 5) != *(char *)(iVar9 + 5)) {
      *(char *)((int)DAT_00832120 + 5) = *(char *)(iVar9 + 5);
    }
    uVar10 = VectorFloatToUnsignedFixed((uint)*(byte *)((int)puVar2 + 5),0x20,7);
    *DAT_00832138 = uVar10;
LAB_0083204c:
    if (*pbVar12 - 1 < 2) goto LAB_00832058;
    bVar13 = 1;
  }
  else {
    if (*DAT_00832130 == 1) {
      pfVar16 = (float *)(DAT_00832124 + 0xf6c);
      if (*DAT_00832148 < 3) {
        FUN_00831b08(DAT_0083213c + (uint)*DAT_00832148 * 0x10);
        cVar15 = *(char *)(iVar4 + (uint)*pbVar5 * 0x10 + 5);
        bVar13 = *(byte *)(iVar6 + 5);
        if (*(char *)((int)puVar2 + 5) != cVar15) {
          *(char *)((int)puVar2 + 5) = cVar15;
        }
        if (4 < bVar13) {
          fVar18 = (float)VectorSignedFixedToFloat
                                    ((int)(short)(ushort)*(byte *)((int)puVar2 + 5) *
                                     (int)(short)(ushort)bVar13 >> 7,0x20,7);
          fVar17 = 1.5;
LAB_008320d6:
          *pfVar16 = fVar18 * fVar17;
          goto LAB_0083204c;
        }
      }
      else {
        FUN_00831b08(DAT_00832134);
        if (*(char *)((int)puVar2 + 5) != *(char *)(iVar9 + 5)) {
          *(char *)((int)puVar2 + 5) = *(char *)(iVar9 + 5);
        }
        uVar14 = (uint)*(byte *)(iVar6 + 5);
        if (4 < uVar14) {
          fVar18 = (float)VectorFloatToUnsignedFixed(uVar14,0x20,7);
          fVar17 = DAT_00832140;
          goto LAB_008320d6;
        }
      }
      *pfVar16 = 0.0;
      goto LAB_0083204c;
    }
    if ((*DAT_00832124 & 0xfd) != 0) goto LAB_00832058;
    *(undefined4 *)(DAT_00832124 + 8) = DAT_00832144;
    pbVar12[4] = 8;
    bVar13 = 3;
  }
  *pbVar12 = bVar13;
LAB_00832058:
  if (*pbVar3 < 2) {
    FUN_00831704();
  }
  FUN_00831624();
  FUN_00831678();
  FUN_00831908();
  FUN_008315a8();
  return;
}



//#### 00831698

void FUN_00831698(void)

{
  byte bVar1;
  uint uVar2;
  ushort uVar3;
  
  uVar2 = (uint)*(ushort *)(DAT_008316f0 + 0xc);
  uVar3 = *DAT_008316f4 & 0x180;
  if (uVar2 != 0xffff) {
    if (uVar2 % 0x21 < 0xf) {
      bVar1 = *DAT_008316fc;
    }
    else if (uVar2 % 0x21 < 0x12) {
      bVar1 = DAT_008316fc[1];
    }
    else {
      bVar1 = DAT_008316fc[2];
    }
    uVar3 = uVar3 | (ushort)(1 << *(sbyte *)(DAT_008316f8 + (uVar2 / 0x21 & 0xff))) |
            (ushort)(1 << (uint)bVar1);
  }
  *DAT_008316f4 = uVar3;
  *DAT_00831700 = 0;
  return;
}



//#### 00831704

void FUN_00831704(void)

{
  ushort *puVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  
  pbVar3 = DAT_00831800;
  pbVar2 = DAT_008317fc;
  puVar1 = DAT_008317f0;
  uVar6 = *DAT_008317f0 & 0x180;
  if (*(char *)(DAT_008317f4 + 0x10) != '\0') {
    uVar6 = uVar6 | 0xc800;
  }
  uVar7 = uVar6 | 0x10;
  if (*(char *)(DAT_008317f4 + 0x63c) != '\0') {
    uVar7 = uVar6 | 0x1010;
  }
  if ((*(char *)(DAT_008317f4 + 0x694) != '\0') && (0.0 < *DAT_008317f8)) {
    uVar7 = uVar7 | 0x2006;
  }
  if (*(char *)(DAT_008317f4 + 0x6e0) != '\0') {
    uVar7 = uVar7 | 0x40;
  }
  if (*(char *)(DAT_008317f4 + 0x764) != '\0') {
    uVar7 = uVar7 | 0x20;
  }
  uVar5 = (ushort)uVar7;
  if (*DAT_008317fc == 0) {
    if (*DAT_0083180c == '\0') {
      if ((byte)(*DAT_00831800 + 1) < 0xf) {
        *DAT_00831800 = *DAT_00831800 + 1;
      }
      else {
        *DAT_00831800 = 0;
      }
      if (*pbVar3 < 8) {
        iVar4 = 0;
        do {
          if (*(char *)(DAT_00831810 + iVar4 + 10) != '\0') {
            uVar7 = uVar7 | 1 << *(sbyte *)(iVar4 + DAT_00831808) & 0xffffU;
          }
          uVar5 = (ushort)uVar7;
          iVar4 = iVar4 + 1;
        } while (iVar4 != 3);
      }
    }
    else if (*DAT_00831814 < 3) {
      uVar5 = uVar5 | (ushort)(1 << *(sbyte *)(DAT_00831808 + (uint)*DAT_00831814));
    }
  }
  else {
    if (*DAT_00831800 == 5) {
      FUN_0083154c(DAT_00831804);
    }
    if ((int)((uint)*pbVar3 << 0x1f) < 0) {
      uVar5 = uVar5 | (ushort)(1 << *(sbyte *)(DAT_00831808 + (uint)*pbVar2 + -1));
    }
    uVar6 = *pbVar3 + 1;
    if ((uVar6 & 0xff) < 0x14) {
      *pbVar3 = (byte)uVar6;
    }
    else {
      *pbVar3 = 0;
      *pbVar2 = 0;
    }
  }
  *puVar1 = uVar5;
  return;
}



//#### 00831818

void FUN_00831818(void)

{
  byte *pbVar1;
  ushort *puVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  puVar2 = DAT_008318f0;
  uVar7 = (uint)*DAT_008318f0;
  if (uVar7 < 400) {
    if (uVar7 < 200) {
      bVar6 = *(byte *)((int)uVar7 / -0x14 + DAT_008318f4 + 9);
    }
    else {
      bVar6 = *(byte *)(uVar7 / 0x14 + DAT_008318f4 + -10);
    }
    *DAT_008318f8 = (short)(1 << (uint)bVar6);
    FUN_008315a8();
    *puVar2 = *puVar2 + 1;
  }
  if ((byte)(*DAT_008318fc + 1) < 5) {
    *DAT_008318fc = *DAT_008318fc + 1;
    return;
  }
  *DAT_008318fc = 0;
  uVar7 = FUN_0080b1a4(3);
  puVar3 = DAT_00831900;
  if ((uVar7 >> 4 & 0x80) == 0) {
    *DAT_00831900 = (char)(uVar7 >> 4);
  }
  else {
    *DAT_00831900 = 0x7f;
  }
  uVar7 = FUN_0080b1a4(4);
  pbVar1 = DAT_00831904;
  if ((int)((uVar7 >> 4) << 0x18) < 0) {
    puVar3[1] = 0x7f;
  }
  else {
    puVar3[1] = (char)(uVar7 >> 4);
    pbVar1 = DAT_00831904;
  }
  uVar7 = FUN_0080b1a4(2);
  iVar4 = (uVar7 >> 4) << 0x18;
  bVar9 = iVar4 < 0;
  iVar5 = *pbVar1 + 2;
  uVar8 = *pbVar1 + 1;
  bVar6 = (byte)uVar8;
  if (bVar9) {
    iVar4 = 0x7f;
  }
  if (!bVar9) {
    puVar3[iVar5] = (char)(uVar7 >> 4);
  }
  if (bVar9) {
    puVar3[iVar5] = (char)iVar4;
  }
  if (7 < (uVar8 & 0xff)) {
    bVar6 = 0;
  }
  *pbVar1 = bVar6;
  FUN_008042b0(&DAT_00013000,*pbVar1 & 1);
  FUN_008042b0(&DAT_00013800,(*pbVar1 & 3) >> 1);
  FUN_008042b0(&LAB_00015000,(*pbVar1 & 7) >> 2);
  return;
}



//#### 00831b08

void FUN_00831b08(char *param_1)

{
  byte bVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 *puVar11;
  uint uVar12;
  int iVar13;
  undefined4 *puVar14;
  
  iVar3 = DAT_00831d7c;
  pcVar2 = DAT_00831d78;
  if (DAT_00831d78[0xc] != param_1[0xc]) {
    DAT_00831d78[0xc] = param_1[0xc];
    if (*(char *)(iVar3 + 0x10) != '\0') {
      *(undefined1 *)(iVar3 + 0x10) = 4;
      while (*(char *)(iVar3 + 0x10) != '\0') {
        FUN_0000a5cc(0x1e);
      }
    }
    if (pcVar2[0xc] != '\0') {
      pcVar2[2] = -1;
      pcVar2[1] = -1;
      *pcVar2 = -1;
    }
  }
  iVar3 = DAT_00831d7c;
  if (pcVar2[0xb] != param_1[0xb]) {
    pcVar2[0xb] = param_1[0xb];
    if (*(char *)(iVar3 + 0x63c) != '\0') {
      *(undefined1 *)(iVar3 + 0x63c) = 4;
    }
    if (*(char *)(iVar3 + 0x694) != '\0') {
      *(undefined1 *)(iVar3 + 0x694) = 4;
    }
    while ((*(char *)(iVar3 + 0x63c) != '\0' || (*(char *)(iVar3 + 0x694) != '\0'))) {
      FUN_0000a5cc(0x1e);
    }
    if (pcVar2[0xb] != '\0') {
      pcVar2[7] = -1;
      pcVar2[4] = -1;
      pcVar2[6] = -1;
      pcVar2[8] = -1;
    }
  }
  iVar3 = DAT_00831d7c;
  if (pcVar2[10] != param_1[10]) {
    pcVar2[10] = param_1[10];
    if (*(char *)(iVar3 + 0x6e0) != '\0') {
      *(undefined1 *)(iVar3 + 0x6e0) = 4;
    }
    if (*(char *)(iVar3 + 0x764) != '\0') {
      *(undefined1 *)(iVar3 + 0x764) = 4;
    }
    while ((*(char *)(iVar3 + 0x6e0) != '\0' || (*(char *)(iVar3 + 0x764) != '\0'))) {
      FUN_0000a5cc(0x1e);
    }
    if (pcVar2[10] != '\0') {
      pcVar2[9] = -1;
      pcVar2[3] = -1;
    }
  }
  iVar3 = DAT_00831d7c;
  if (pcVar2[0xc] != '\0') {
    if (*pcVar2 != *param_1) {
      if (*(char *)(DAT_00831d7c + 0x10) != '\0') {
        *(undefined1 *)(DAT_00831d7c + 0x10) = 4;
        while (*(char *)(iVar3 + 0x10) != '\0') {
          FUN_0000a5cc(0x1e);
        }
      }
      *pcVar2 = *param_1;
      FUN_00831504();
      pcVar2[2] = -1;
      pcVar2[1] = -1;
    }
    if (pcVar2[1] != param_1[1]) {
      pcVar2[1] = param_1[1];
      *(char *)(iVar3 + 0x11) = param_1[1];
    }
    bVar1 = param_1[2];
    if ((uint)(byte)pcVar2[2] != (uint)bVar1) {
      pcVar2[2] = bVar1;
      puVar4 = DAT_00831d84;
      puVar14 = (undefined4 *)((0xf - (uint)bVar1) * 0x38 + DAT_00831d80);
      uVar5 = puVar14[1];
      uVar7 = puVar14[2];
      uVar10 = puVar14[3];
      *DAT_00831d84 = *puVar14;
      puVar4[1] = uVar5;
      puVar4[2] = uVar7;
      puVar4[3] = uVar10;
      uVar5 = puVar14[5];
      uVar7 = puVar14[6];
      uVar10 = puVar14[7];
      puVar4[4] = puVar14[4];
      puVar4[5] = uVar5;
      puVar4[6] = uVar7;
      puVar4[7] = uVar10;
      uVar5 = puVar14[9];
      uVar7 = puVar14[10];
      uVar10 = puVar14[0xb];
      puVar4[8] = puVar14[8];
      puVar4[9] = uVar5;
      puVar4[10] = uVar7;
      puVar4[0xb] = uVar10;
      uVar5 = puVar14[0xd];
      puVar4[0xc] = puVar14[0xc];
      puVar4[0xd] = uVar5;
    }
    if (*(char *)(iVar3 + 0x10) == '\0') {
      *(undefined1 *)(iVar3 + 0x10) = 1;
      while (*(char *)(iVar3 + 0x10) != '\x03') {
        FUN_0000a5cc(0x1e);
      }
    }
  }
  iVar3 = DAT_00831d7c;
  if (pcVar2[0xb] == '\0') goto LAB_00831bae;
  bVar1 = param_1[6];
  if (pcVar2[6] == bVar1) {
    uVar12 = (uint)(byte)param_1[4];
    if ((byte)pcVar2[4] == uVar12) {
      uVar12 = (uint)(byte)param_1[7];
      if ((byte)pcVar2[7] == uVar12) goto LAB_00831c9a;
      pcVar2[7] = param_1[7];
      puVar4 = (undefined4 *)(iVar3 + 0x6dc);
    }
    else {
      pcVar2[4] = param_1[4];
      puVar4 = (undefined4 *)(iVar3 + 0x698);
    }
    uVar5 = VectorFloatToUnsignedFixed(uVar12,0x20,7);
    *puVar4 = uVar5;
  }
  else {
    pcVar2[6] = bVar1;
    *(ushort *)(iVar3 + 0x696) = (ushort)bVar1 * 0x1e0 + (ushort)bVar1 * -0x1e + 0x960;
  }
LAB_00831c9a:
  puVar14 = DAT_00831d98;
  puVar4 = DAT_00831d90;
  if (*(char *)(iVar3 + 0x694) == '\0') {
    puVar11 = DAT_00831d90 + 1;
    puVar9 = DAT_00831d90 + -1;
    *DAT_00831d90 = DAT_00831d94;
    *puVar9 = DAT_00831d9c;
    uVar5 = puVar14[1];
    uVar7 = puVar14[2];
    uVar10 = puVar14[3];
    *puVar11 = *puVar14;
    puVar4[2] = uVar5;
    puVar4[3] = uVar7;
    puVar4[4] = uVar10;
    uVar5 = puVar14[5];
    uVar7 = puVar14[6];
    uVar10 = puVar14[7];
    puVar4[5] = puVar14[4];
    puVar4[6] = uVar5;
    puVar4[7] = uVar7;
    puVar4[8] = uVar10;
    uVar5 = puVar14[9];
    uVar7 = puVar14[10];
    uVar10 = puVar14[0xb];
    puVar4[9] = puVar14[8];
    puVar4[10] = uVar5;
    puVar4[0xb] = uVar7;
    puVar4[0xc] = uVar10;
    uVar5 = puVar14[0xd];
    puVar4[0xd] = puVar14[0xc];
    puVar4[0xe] = uVar5;
    *(undefined1 *)(iVar3 + 0x694) = 1;
    while (*(char *)(iVar3 + 0x694) != '\x03') {
      FUN_0000a5cc(0x1e);
    }
  }
  uVar12 = (uint)(byte)pcVar2[8];
  uVar8 = (uint)(byte)param_1[8];
  if (uVar12 == uVar8) goto LAB_00831bae;
  if (uVar12 < 7) {
    iVar6 = 0;
  }
  else if (uVar12 - 9 < 0xb) {
    iVar6 = 1;
  }
  else {
    iVar6 = 0xff;
  }
  pcVar2[8] = param_1[8];
  if (uVar8 - 7 < 2) {
    if (iVar6 == 0xff) goto LAB_00831bae;
    uVar12 = 0;
    iVar6 = 0xff;
LAB_00831dac:
    if (*(char *)(iVar3 + 0x63c) != '\0') {
      *(undefined1 *)(iVar3 + 0x63c) = 4;
      while (*(char *)(iVar3 + 0x63c) != '\0') {
        FUN_0000a5cc(0x1e);
      }
    }
    iVar13 = DAT_00831f88;
    FUN_00068c24(DAT_00831f88,0,0x58);
    puVar4 = DAT_00831f68;
    if (iVar6 != 0) {
      if (iVar6 != 1) goto LAB_00831bae;
      *(undefined1 *)(iVar3 + 0x63d) = 2;
      *(undefined2 *)(iVar3 + 0x640) = 0x201;
      *(undefined4 *)(iVar13 + 0x18) = DAT_00831f50;
      *(undefined4 *)(iVar13 + 0xc) = DAT_00831f54;
      *(undefined4 *)(iVar13 + 0x10) = DAT_00831f58;
      *(undefined4 *)(iVar13 + 0x14) = DAT_00831f5c;
LAB_00831df2:
      *DAT_00831f64 = *(undefined4 *)(DAT_00831f60 + uVar12 * 4);
      if (*(char *)(iVar3 + 0x63c) == '\0') {
        *(undefined1 *)(iVar3 + 0x63c) = 1;
        while (*(char *)(iVar3 + 0x63c) != '\x03') {
          FUN_0000a5cc(0x1e);
        }
      }
      goto LAB_00831bae;
    }
    *(undefined1 *)(iVar3 + 0x63d) = 5;
    uVar5 = puVar4[1];
    uVar7 = puVar4[2];
    uVar10 = puVar4[3];
    *(undefined4 *)(iVar13 + 0x14) = *puVar4;
    *(undefined4 *)(iVar13 + 0x18) = uVar5;
    *(undefined4 *)(iVar13 + 0x1c) = uVar7;
    *(undefined4 *)(iVar13 + 0x20) = uVar10;
    uVar5 = puVar4[5];
    uVar7 = puVar4[6];
    uVar10 = puVar4[7];
    *(undefined4 *)(iVar13 + 0x24) = puVar4[4];
    *(undefined4 *)(iVar13 + 0x28) = uVar5;
    *(undefined4 *)(iVar13 + 0x2c) = uVar7;
    *(undefined4 *)(iVar13 + 0x30) = uVar10;
    uVar5 = puVar4[9];
    uVar7 = puVar4[10];
    uVar10 = puVar4[0xb];
    *(undefined4 *)(iVar13 + 0x34) = puVar4[8];
    *(undefined4 *)(iVar13 + 0x38) = uVar5;
    *(undefined4 *)(iVar13 + 0x3c) = uVar7;
    *(undefined4 *)(iVar13 + 0x40) = uVar10;
    uVar5 = DAT_00831f6c;
    uVar7 = puVar4[0xd];
    *(undefined4 *)(iVar13 + 0x44) = puVar4[0xc];
    *(undefined4 *)(iVar13 + 0x48) = uVar7;
    *(undefined4 *)(iVar13 + 0x4c) = uVar5;
  }
  else {
    if (6 < uVar8) {
      uVar12 = uVar8 - 9 & 0xff;
      if (iVar6 != 1) {
        iVar6 = 1;
        goto LAB_00831dac;
      }
      goto LAB_00831df2;
    }
    uVar12 = 6 - uVar8 & 0xff;
    if (iVar6 != 0) {
      iVar6 = 0;
      goto LAB_00831dac;
    }
  }
  puVar14 = (undefined4 *)(DAT_00831d88 + uVar12 * 8);
  puVar4 = DAT_00831d8c + 1;
  *DAT_00831d8c = *puVar14;
  *puVar4 = puVar14[1];
  if (*(char *)(iVar3 + 0x63c) == '\0') {
    *(undefined1 *)(iVar3 + 0x63c) = 1;
    while (*(char *)(iVar3 + 0x63c) != '\x03') {
      FUN_0000a5cc(0x1e);
    }
  }
LAB_00831bae:
  iVar3 = DAT_00831f70;
  if (pcVar2[10] != '\0') {
    uVar12 = (uint)(byte)param_1[3];
    if ((byte)pcVar2[3] != uVar12) {
      pcVar2[3] = param_1[3];
      if (uVar12 == 0) {
        if (*(char *)(iVar3 + 0x6e0) != '\0') {
          *(undefined1 *)(iVar3 + 0x6e0) = 4;
          while (*(char *)(iVar3 + 0x6e0) != '\0') {
            FUN_0000a5cc(0x1e);
          }
        }
      }
      else {
        if (*(char *)(iVar3 + 0x6e0) == '\0') {
          FUN_00068bc0(iVar3 + 0x6e0,DAT_00831f74,0x84);
        }
        iVar6 = DAT_00831f7c;
        iVar13 = uVar12 - 1;
        puVar4 = (undefined4 *)(iVar13 * 0xc + DAT_00831f78);
        *(undefined4 *)(iVar3 + 0x6ea) = *puVar4;
        *(undefined4 *)(iVar6 + 4) = puVar4[1];
        *(undefined4 *)(iVar6 + 8) = puVar4[2];
        puVar4 = (undefined4 *)(DAT_00831f80 + iVar13 * 8);
        uVar5 = puVar4[1];
        *(undefined4 *)(iVar6 + 0x1e) = *puVar4;
        *(undefined4 *)(iVar6 + 0x22) = uVar5;
        *(undefined1 *)(iVar3 + 0x6e2) = *(undefined1 *)(DAT_00831f84 + iVar13);
        if (*(char *)(iVar3 + 0x6e0) == '\0') {
          *(undefined1 *)(iVar3 + 0x6e0) = 1;
          while (*(char *)(iVar3 + 0x6e0) != '\x03') {
            FUN_0000a5cc(0x1e);
          }
        }
      }
    }
    iVar3 = DAT_00831f70;
    if (pcVar2[9] != param_1[9]) {
      pcVar2[9] = param_1[9];
      if (*(char *)(iVar3 + 0x764) != '\0') {
        *(undefined1 *)(iVar3 + 0x764) = 4;
        while (*(char *)(iVar3 + 0x764) != '\0') {
          FUN_0000a5cc(0x1e);
        }
      }
      if (pcVar2[9] != '\0') {
        FUN_00831528(pcVar2[9] + -1);
        *(undefined1 *)(iVar3 + 0x764) = 1;
        while (*(char *)(iVar3 + 0x764) != '\x03') {
          FUN_0000a5cc(0x1e);
        }
      }
    }
  }
  return;
}



//#### 008327c4

void FUN_008327c4(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte *pbVar1;
  char cVar2;
  
  pbVar1 = DAT_00832844;
  cVar2 = *param_3;
  if (cVar2 != '\0') {
    if (cVar2 == '\x01') {
      *param_3 = '\x02';
      *DAT_00832844 = param_3[1];
LAB_008327de:
      FUN_00c13af4(param_3);
      FUN_00833874(param_1,param_2);
      return;
    }
    if (cVar2 == '\x05') {
      *param_3 = '\0';
      FUN_008338aa();
      return;
    }
    (**(code **)(DAT_00832848 + (uint)*DAT_00832844 * 4))();
    if (*param_3 == '\x02') {
      FUN_008338aa(param_1,param_2);
      cVar2 = '\x03';
    }
    else {
      if (*param_3 != '\x04') {
        if (*pbVar1 == param_3[1]) {
          return;
        }
        *param_3 = '\x02';
        *pbVar1 = param_3[1];
        goto LAB_008327de;
      }
      FUN_00833874(param_1,param_2);
      cVar2 = '\x05';
    }
    *param_3 = cVar2;
  }
  return;
}



//#### 00832da8

void FUN_00832da8(float *param_1,int param_2,char *param_3)

{
  bool bVar1;
  uint uVar2;
  short sVar3;
  byte bVar4;
  ushort *puVar5;
  short *psVar6;
  float *pfVar7;
  short *psVar8;
  undefined2 uVar9;
  int iVar10;
  char cVar11;
  ushort uVar12;
  int iVar13;
  float *pfVar14;
  int iVar15;
  uint in_fpscr;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  int iVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float unaff_s18;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float *local_5c;
  
  psVar8 = DAT_008330dc;
  pfVar7 = DAT_008330d8;
  puVar5 = DAT_008330b0;
  cVar11 = *param_3;
  if (cVar11 != '\0') {
    if (cVar11 == '\x01') {
      *param_3 = '\x02';
      FUN_00c13c2c(param_3);
      FUN_00833874(param_1,param_2);
      return;
    }
    if (cVar11 == '\x05') {
      *param_3 = '\0';
      FUN_008338aa();
      return;
    }
    FUN_008359a0(param_1,DAT_008330b8,param_2,DAT_008330b4);
    fVar19 = *(float *)(param_3 + 0xc);
    fVar26 = *(float *)(param_3 + 0x48);
    fVar20 = (float)VectorUnsignedToFloat((uint)*puVar5,(byte)(in_fpscr >> 0x16) & 3);
    local_5c = DAT_008330b8;
    iVar15 = 0;
    bVar1 = 0.5 <= fVar26;
    in_fpscr = in_fpscr & 0xfffffff;
    if (bVar1) {
      unaff_s18 = -fVar26 * 2.0 + 2.0;
    }
    else {
      fVar26 = fVar26 + fVar26;
    }
    fVar27 = 1.0;
    pfVar14 = param_1;
    if (bVar1) {
      fVar26 = 1.0;
      fVar27 = unaff_s18;
    }
    for (; iVar15 < param_2 >> 1; iVar15 = iVar15 + 1) {
      uVar12 = *puVar5;
      if ((int)*(short *)(param_3 + 2) < (int)(uint)uVar12) {
        uVar12 = uVar12 - 1;
LAB_00832e86:
        *puVar5 = uVar12;
      }
      else if ((int)(uint)uVar12 < (int)*(short *)(param_3 + 2)) {
        uVar12 = uVar12 + 1;
        goto LAB_00832e86;
      }
      fVar18 = DAT_008330bc;
      fVar28 = *(float *)(param_3 + 8);
      fVar21 = fVar19 / fVar20 + *pfVar7;
      uVar2 = in_fpscr & 0xfffffff | (uint)(fVar21 < 1.0) << 0x1f | (uint)(fVar21 == 1.0) << 0x1e;
      in_fpscr = uVar2 | (uint)NAN(fVar21) << 0x1c;
      bVar4 = (byte)(uVar2 >> 0x18);
      if (!(bool)(bVar4 >> 6 & 1) && bVar4 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
        fVar21 = fVar21 - 1.0;
      }
      fVar24 = (float)VectorUnsignedToFloat((uint)*puVar5,(byte)(in_fpscr >> 0x16) & 3);
      *pfVar7 = fVar21;
      fVar16 = (float)FUN_00833562(*pfVar7);
      fVar21 = DAT_008330c4;
      iVar13 = DAT_008330c0;
      fVar29 = *(float *)(param_3 + 8);
      fVar17 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar17 = fVar17 - (fVar24 * fVar16 * fVar29 + fVar24 * (1.0 - fVar28));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar17 < 0.0) {
        fVar17 = fVar17 + DAT_008330c8;
      }
      iVar22 = (int)fVar17;
      iVar10 = iVar22 + 1;
      if (0x3fff < iVar10) {
        iVar10 = iVar22 + -0x3fff;
      }
      fVar24 = (float)VectorSignedToFloat(iVar22,(byte)(in_fpscr >> 0x16) & 3);
      fVar25 = (float)VectorSignedToFloat((int)*(short *)(DAT_008330c0 + iVar10 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar25 = fVar25 * DAT_008330c4;
      fVar23 = (float)VectorSignedToFloat((int)*(short *)(DAT_008330c0 + iVar22 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar23 = fVar23 * DAT_008330c4;
      fVar30 = (float)VectorUnsignedToFloat((uint)*puVar5,(byte)(in_fpscr >> 0x16) & 3);
      fVar28 = (float)FUN_00833562(*pfVar7);
      fVar16 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar16 = fVar16 - (fVar30 * fVar28 * *(float *)(param_3 + 8) + fVar30 * (1.0 - fVar29));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar16 < 0.0) {
        fVar16 = fVar16 + DAT_008330c8;
      }
      iVar22 = (int)fVar16;
      iVar10 = iVar22 + 1;
      if (0x3fff < iVar10) {
        iVar10 = iVar22 + -0x3fff;
      }
      fVar28 = (float)VectorSignedToFloat(iVar22,(byte)(in_fpscr >> 0x16) & 3);
      fVar29 = (float)VectorSignedToFloat((int)*(short *)(iVar13 + iVar10 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar30 = (float)VectorSignedToFloat((int)*(short *)(iVar13 + iVar22 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar18 = (float)FUN_0080a8c8((fVar25 * (fVar17 - fVar24) + (1.0 - (fVar17 - fVar24)) * fVar23)
                                   * fVar18 +
                                   (fVar29 * fVar21 * (fVar16 - fVar28) +
                                   (1.0 - (fVar16 - fVar28)) * fVar30 * fVar21) * fVar18,
                                   param_3 + 0x10,DAT_008330cc,2);
      fVar21 = *local_5c;
      local_5c = local_5c + 1;
      iVar10 = VectorFloatToSignedFixed(fVar21 + *(float *)(param_3 + 4) * fVar18,0x20,0xf);
      if (iVar10 < 0x8000) {
        if (iVar10 < DAT_008330d0) {
          iVar10 = DAT_008330d0;
        }
        uVar9 = (undefined2)iVar10;
      }
      else {
        uVar9 = 0x7fff;
      }
      sVar3 = *psVar8;
      fVar21 = *pfVar14;
      *(undefined2 *)(iVar13 + sVar3 * 2) = uVar9;
      sVar3 = sVar3 + 1;
      if (0x3fff < sVar3) {
        iVar13 = 0;
      }
      *psVar8 = sVar3;
      if (0x3fff < sVar3) {
        *psVar8 = (short)iVar13;
      }
      psVar6 = DAT_008330d4;
      fVar28 = (float)VectorSignedToFloat((int)*DAT_008330d4,(byte)(in_fpscr >> 0x16) & 3);
      *pfVar14 = fVar27 * fVar21 + (fVar28 + fVar18) * fVar26 * 0.5;
      pfVar14[1] = fVar27 * pfVar14[1] + fVar26 * fVar18;
      *psVar6 = (short)(int)fVar18;
      pfVar14 = pfVar14 + 2;
    }
    if (*param_3 == '\x02') {
      FUN_008338aa(param_1,param_2);
      cVar11 = '\x03';
    }
    else {
      if (*param_3 != '\x04') {
        return;
      }
      FUN_00833874(param_1,param_2);
      cVar11 = '\x05';
    }
    *param_3 = cVar11;
  }
  return;
}



//#### 00833264

void FUN_00833264(float *param_1,int param_2,char *param_3)

{
  byte bVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  byte *pbVar5;
  byte *pbVar6;
  float *pfVar7;
  char cVar8;
  float *pfVar9;
  float *pfVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  int local_48;
  float local_40;
  float local_3c;
  float fStack_38;
  
  pfVar7 = DAT_0083353c;
  fVar13 = DAT_0083350c;
  pfVar3 = DAT_00833508;
  pfVar2 = DAT_00833504;
  cVar8 = *param_3;
  if (cVar8 != '\0') {
    if (cVar8 == '\x01') {
      FUN_00833874();
      *param_3 = '\x02';
      FUN_00068c24(DAT_00c13ccc,0,0xa0);
      FUN_00068c24(DAT_00c13cd0,0,0xa0);
      FUN_00068c24(DAT_00c13cd4,0,0x20);
      FUN_00068c24(DAT_00c13cd8,0,0x20);
      *DAT_00c13cdc = 0;
      *DAT_00c13ce0 = 0;
      *DAT_00c13ce4 = 0;
      *DAT_00c13ce8 = 0;
      *DAT_00c13cec = 0;
      return;
    }
    if (cVar8 == '\x05') {
      *param_3 = '\0';
      FUN_008338aa();
      return;
    }
    fVar12 = *DAT_00833508;
    fVar15 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0x2c);
    fVar14 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0xc) * *(float *)(param_3 + 0x118);
    if (fVar12 < *DAT_00833504) {
      *DAT_00833504 = *DAT_00833504 - DAT_00833510;
    }
    pfVar4 = DAT_00833514;
    local_48 = 0;
    if (*pfVar2 < fVar12) {
      *pfVar2 = fVar12;
    }
    pfVar9 = param_1;
    while (pbVar6 = DAT_0083351c, pbVar5 = DAT_00833518, local_48 < param_2) {
      local_40 = *pfVar4;
      fVar12 = *pfVar9;
      *pfVar4 = fVar12;
      local_3c = (local_40 + fVar12) * 0.5;
      fVar12 = *pfVar7;
      if (fVar14 <= fVar12) {
        if (fVar12 != fVar14) {
          fVar11 = fVar12 - DAT_00833520;
          if (fVar12 - DAT_00833520 < fVar14) {
            fVar11 = fVar14;
          }
          goto LAB_0083339e;
        }
      }
      else {
        fVar11 = fVar12 + DAT_00833520;
        if (fVar14 < fVar12 + DAT_00833520) {
          fVar11 = fVar14;
        }
LAB_0083339e:
        *pfVar7 = fVar11;
      }
      pfVar10 = &local_40;
      do {
        FUN_0080a8fa(*pfVar10 * *pfVar7,param_3 + 0x50,DAT_00833524,10);
        fVar12 = (float)FUN_0083313c(param_3 + 0x11c);
        fVar12 = (float)FUN_0080a8fa(fVar12 * fVar15,param_3 + 0x51c,DAT_00833528,10);
        *pfVar10 = *(float *)(param_3 + 0x5e4) * fVar12;
        pfVar10 = pfVar10 + 1;
      } while (pfVar10 != &fStack_38);
      FUN_0080a8c8((local_40 + local_3c) * 0.5,param_3 + 0x5e8,DAT_0083352c,2);
      local_40 = (float)FUN_0080a8c8(DAT_00833530,DAT_00833534,2);
      fVar12 = (float)FUN_008331d4(local_40 * *(float *)(param_3 + 0x620) +
                                   *pfVar9 * *(float *)(param_3 + 0x624),
                                   *(undefined4 *)(param_3 + 0x628));
      *pfVar9 = fVar12;
      fVar11 = (float)FUN_008330e0();
      fVar12 = *pfVar3;
      if (fVar13 < ABS(fVar11)) {
        fVar13 = ABS(fVar11);
      }
      if (*pfVar2 < fVar12) {
        fVar11 = *pfVar2 + DAT_00833510;
        if (fVar11 <= fVar12) {
          fVar12 = fVar11;
        }
        *pfVar2 = fVar12;
      }
      local_48 = local_48 + 1;
      *pfVar9 = *pfVar9 * *pfVar2;
      pfVar9 = pfVar9 + 1;
    }
    fVar12 = *(float *)(param_3 + 0x4c);
    if (fVar12 <= fVar13) {
      *DAT_0083351c = 0;
      bVar1 = *pbVar5;
      if (bVar1 < 5) {
        *pbVar5 = bVar1 + 1;
      }
      else {
        *pfVar3 = 1.0;
      }
    }
    else {
      *DAT_00833518 = 0;
      bVar1 = *pbVar6;
      if (bVar1 < 0x14) {
        *pbVar6 = bVar1 + 1;
      }
      else {
        fVar14 = DAT_00833538;
        if (fVar12 * DAT_00833538 <= fVar13) {
          fVar14 = (fVar12 - fVar13) / fVar12;
        }
        *pfVar3 = fVar14;
      }
    }
    if (*param_3 == '\x02') {
      FUN_008338aa(param_1,param_2);
      cVar8 = '\x03';
    }
    else {
      if (*param_3 != '\x04') {
        return;
      }
      FUN_00833874(param_1,param_2);
      cVar8 = '\x05';
    }
    *param_3 = cVar8;
  }
  return;
}



//#### 00833624

void FUN_00833624(undefined4 *param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  float fVar3;
  undefined4 *puVar4;
  undefined4 *extraout_r1;
  float *pfVar5;
  int extraout_r2;
  int iVar6;
  uint in_fpscr;
  undefined4 uVar7;
  float fVar8;
  
  fVar3 = DAT_0083371c;
  pcVar2 = DAT_00833718;
  cVar1 = *DAT_00833718;
  if (cVar1 == '\x01') {
    if (DAT_00833718[0x10] == '\x03') {
      DAT_00833718[0x10] = '\x01';
    }
    if (pcVar2[0x63c] == '\x03') {
      pcVar2[0x63c] = '\x01';
    }
    if (pcVar2[0x694] == '\x03') {
      pcVar2[0x694] = '\x01';
    }
    if (pcVar2[0x6e0] == '\x03') {
      pcVar2[0x6e0] = '\x01';
    }
    if (pcVar2[0x764] == '\x03') {
      pcVar2[0x764] = '\x01';
    }
    FUN_008335f4(7);
    *pcVar2 = '\x02';
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      param_1[iVar6] = 0;
    }
  }
  else if (cVar1 == '\x02') {
    pfVar5 = (float *)(param_1 + -1);
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      pfVar5 = pfVar5 + 1;
      fVar8 = (float)VectorSignedToFloat(*pfVar5,(byte)(in_fpscr >> 0x16) & 3);
      *pfVar5 = fVar8 * fVar3;
    }
    iVar6 = 0;
    puVar4 = param_1;
    while (iVar6 < param_2) {
      uVar7 = FUN_00833594(*puVar4);
      *extraout_r1 = uVar7;
      puVar4 = extraout_r1 + 1;
      iVar6 = extraout_r2 + 1;
    }
    FUN_00833264(param_1,param_2,DAT_00833720);
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      uVar7 = VectorFloatToSignedFixed(*param_1,0x20,0x1f);
      *param_1 = uVar7;
      param_1 = param_1 + 1;
    }
  }
  else if (cVar1 == '\x03') {
    FUN_00c13b24(DAT_00833718 + 4);
    FUN_008335f4(8);
    *pcVar2 = '\x04';
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      param_1[iVar6] = 0;
    }
  }
  return;
}



//#### 00833874

void FUN_00833874(float *param_1,int param_2)

{
  int iVar1;
  uint in_fpscr;
  float fVar2;
  float fVar3;
  
  fVar2 = (float)VectorSignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
  for (iVar1 = 0; iVar1 < param_2; iVar1 = iVar1 + 1) {
    fVar3 = (float)VectorSignedToFloat(param_2 - iVar1,(byte)(in_fpscr >> 0x16) & 3);
    *param_1 = fVar3 * *param_1 * (1.0 / fVar2);
    param_1 = param_1 + 1;
  }
  return;
}



//#### 008338aa

void FUN_008338aa(float *param_1,int param_2)

{
  int iVar1;
  uint in_fpscr;
  float fVar2;
  float fVar3;
  
  fVar3 = (float)VectorSignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
  for (iVar1 = 0; iVar1 < param_2; iVar1 = iVar1 + 1) {
    fVar2 = (float)VectorSignedToFloat(iVar1,(byte)(in_fpscr >> 0x16) & 3);
    *param_1 = *param_1 * (1.0 / fVar3) * fVar2;
    param_1 = param_1 + 1;
  }
  return;
}



//#### 00833978

void FUN_00833978(int param_1,int param_2,char *param_3)

{
  short sVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  float *pfVar5;
  char cVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  float *pfVar11;
  uint uVar12;
  short *psVar13;
  int iVar14;
  undefined4 uVar15;
  float fVar16;
  float fVar17;
  int local_44;
  int local_40;
  
  FUN_008359a0(param_1,DAT_00833bd8,param_2,DAT_00833bd4);
  cVar6 = *param_3;
  if (cVar6 != '\0') {
    if (cVar6 == '\x01') {
      *param_3 = '\x02';
      FUN_00c13cf0(param_3);
      FUN_00833874(param_1,param_2);
      return;
    }
    uVar7 = 0;
    if (cVar6 == '\x05') {
      *param_3 = '\0';
      FUN_008338aa(param_1,param_2);
      return;
    }
    for (; psVar13 = DAT_00833be8, uVar8 = uVar7 & 0xffff, (int)uVar8 < param_2 >> 1;
        uVar7 = uVar7 + 1) {
      if (*(short *)(param_3 + 0x26) == 0) {
        local_44 = VectorFloatToSignedFixed(*(float *)(uVar8 * 4 + param_1) * 0.25,0x20,0xf);
      }
      else {
        sVar3 = *DAT_00833be8;
        local_44 = (int)*(short *)(*DAT_00833bec + sVar3 * 2);
        uVar15 = VectorFloatToSignedFixed(*(float *)(uVar8 * 4 + DAT_00833bd8) * 0.25,0x20,0xf);
        *(short *)(*DAT_00833bec + sVar3 * 2) = (short)uVar15;
        sVar1 = *(short *)(param_3 + 0x26);
        *psVar13 = sVar3 + 1;
        if (sVar1 <= (short)(sVar3 + 1)) {
          *psVar13 = 0;
        }
      }
      iVar2 = DAT_00833bf8;
      local_40 = local_44;
      psVar13 = (short *)(param_3 + 0x16);
      uVar12 = 0;
      do {
        if (*psVar13 != 0) {
          sVar3 = psVar13[-6];
          iVar9 = *(int *)(DAT_00833bdc + uVar12 * 4);
          sVar1 = *(short *)(iVar9 + *(short *)(iVar2 + uVar12 * 2) * 2);
          iVar14 = (int)sVar1;
          local_40 = local_40 + ((int)(short)param_3[1] * (int)sVar1 >> 7);
          uVar10 = uVar12 & 0xff;
          iVar4 = FUN_008338e0(iVar14,(int)param_3[uVar12 + 3],uVar10);
          if (local_44 + (sVar3 * iVar4 >> 0xe) < 0x8000) {
            sVar3 = psVar13[-6];
            iVar4 = FUN_008338e0(iVar14,(int)param_3[uVar12 + 3],uVar10);
            if (local_44 + (sVar3 * iVar4 >> 0xe) < -0x8000) {
              sVar3 = (short)DAT_00833bf0;
            }
            else {
              sVar3 = psVar13[-6];
              iVar4 = FUN_008338e0(iVar14,(int)param_3[uVar12 + 3],uVar10);
              sVar3 = (short)local_44 + (short)(sVar3 * iVar4 >> 0xe);
            }
          }
          else {
            sVar3 = 0x7fff;
          }
          *(short *)(iVar9 + *(short *)(uVar12 * 2 + iVar2) * 2) = sVar3;
          sVar3 = *(short *)(uVar12 * 2 + iVar2) + 1;
          *(short *)(uVar12 * 2 + iVar2) = sVar3;
          if (*psVar13 <= sVar3) {
            *(undefined2 *)(uVar12 * 2 + iVar2) = 0;
          }
        }
        uVar12 = uVar12 + 1;
        psVar13 = psVar13 + 1;
      } while (uVar12 != 6);
      if (local_40 < 0x8000) {
        if (local_40 < -0x8000) {
          uVar15 = 0xbf800000;
        }
        else {
          uVar15 = VectorSignedFixedToFloat(local_40,0x20,0xf);
        }
      }
      else {
        uVar15 = DAT_00833bf4;
      }
      FUN_00833904(uVar15,param_3);
      fVar16 = (float)FUN_0080a8c8(param_3 + 0x30,DAT_00833be0,3);
      fVar17 = *DAT_00833be4;
      *DAT_00833be4 = fVar16;
      pfVar5 = (float *)(param_1 + uVar8 * 8);
      pfVar11 = (float *)(uVar8 * 8 + 4 + param_1);
      *pfVar5 = (fVar16 + fVar17) * 0.5 * *(float *)(param_3 + 0x2c) +
                *pfVar5 * *(float *)(param_3 + 0x28);
      *pfVar11 = fVar16 * *(float *)(param_3 + 0x2c) + *pfVar11 * *(float *)(param_3 + 0x28);
    }
    if (*param_3 == '\x02') {
      FUN_008338aa(param_1,param_2);
      cVar6 = '\x03';
    }
    else {
      if (*param_3 != '\x04') {
        return;
      }
      FUN_00833874(param_1,param_2);
      cVar6 = '\x05';
    }
    *param_3 = cVar6;
  }
  return;
}



//#### 00833ebc

void FUN_00833ebc(float *param_1,int param_2,char *param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  float *pfVar5;
  undefined4 unaff_lr;
  
  piVar1 = DAT_00833fa4;
  cVar4 = *param_3;
  if (cVar4 != '\0') {
    if (cVar4 == '\x01') {
      FUN_00833874();
      *param_3 = '\x02';
      iVar3 = FUN_00068c24(DAT_00c13dd0,0,0x1000,DAT_00c13dd0,2,unaff_lr);
      *DAT_00c13dd4 = iVar3 + 0x800;
      return;
    }
    if (cVar4 == '\x05') {
      *param_3 = '\0';
      FUN_008338aa();
      return;
    }
    FUN_00068bc0(*DAT_00833fa4,param_1,param_2 * 4,cVar4,param_1,param_2,param_3);
    *piVar1 = *piVar1 + param_2 * 4;
    pfVar5 = param_1 + param_2;
    for (iVar3 = 0; iVar2 = *piVar1, iVar3 < param_2; iVar3 = iVar3 + 8) {
      FUN_0080a59c(pfVar5 + -iVar3,param_3 + 8,iVar3 * -4 + iVar2,0x200);
    }
    if (iVar2 == DAT_00833fa8) {
      *piVar1 = iVar2 + -0x800;
      FUN_00068bc0(iVar2 + -0x1000,iVar2 + -0x800,0x800);
    }
    pfVar5 = param_1;
    for (iVar3 = 0; iVar3 < param_2; iVar3 = iVar3 + 1) {
      *pfVar5 = (1.0 - *(float *)(param_3 + 4)) * *pfVar5;
      pfVar5 = pfVar5 + 1;
    }
    if (*param_3 == '\x02') {
      FUN_008338aa(param_1,param_2);
      cVar4 = '\x03';
    }
    else {
      if (*param_3 != '\x04') {
        return;
      }
      FUN_00833874(param_1,param_2);
      cVar4 = '\x05';
    }
    *param_3 = cVar4;
  }
  return;
}



//#### 00c49d28

undefined4 FUN_00c49d28(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 *puVar7;
  
  FUN_00068912(DAT_00c49d68);
  FUN_00068912(DAT_00c49d6c);
  FUN_00068912(DAT_00c49d70);
  FUN_00068912(DAT_00c49d74);
  FUN_00068912(DAT_00c49d78);
  FUN_00068912(DAT_00c49d7c);
  FUN_00000e94(0x1a);
  uVar4 = FUN_00068bc0(DAT_00c49d80,DAT_00c49d84,0x48);
  uVar3 = DAT_00c3c0d4;
  puVar2 = DAT_00c3c0d0;
  *DAT_00c3c0d0 = DAT_00c3c0cc;
  puVar2[1] = uVar3;
  puVar2[3] = 0;
  FUN_00068bc0(puVar2 + 4,uVar4,0x48);
  if (puVar2 == (undefined4 *)0x0) {
    uVar3 = 1;
  }
  else {
    puVar6 = (uint *)*puVar2;
    *puVar6 = puVar2[1];
    puVar6[1] = puVar2[2];
    puVar6[3] = puVar2[3];
    uVar5 = 0;
    puVar6[4] = 0;
    puVar7 = puVar2;
    do {
      puVar6[4] = puVar7[5] << ((uVar5 & 0x3f) << 2) | puVar6[4];
      uVar1 = uVar5 & 0xff;
      uVar5 = uVar5 + 1;
      *puVar6 = puVar7[4] << uVar1 | *puVar6;
      puVar7 = puVar7 + 3;
    } while (uVar5 != 6);
    puVar6[8] = puVar2[6];
    puVar6[0xc] = puVar2[9];
    puVar6[0x10] = puVar2[0xc];
    puVar6[0x14] = puVar2[0xf];
    puVar6[0x18] = puVar2[0x12];
    puVar6[0x1c] = puVar2[0x15];
    uVar3 = 0;
  }
  return uVar3;
}



//#### 00c1391c

void FUN_00c1391c(int param_1)

{
  byte bVar1;
  int iVar2;
  char *pcVar3;
  undefined2 *puVar4;
  undefined4 *puVar5;
  undefined1 uVar6;
  undefined4 *puVar7;
  undefined1 *puVar8;
  undefined4 *puVar10;
  undefined4 *puVar9;
  
  pcVar3 = DAT_00c139a0;
  iVar2 = DAT_00c1399c;
  if (param_1 == 0) {
    bVar1 = *DAT_00c13998;
    if (bVar1 == 0) {
      *(bool *)(DAT_00c1399c + 10) = *(char *)(DAT_00c1399c + 10) == '\0';
      return;
    }
    if (bVar1 != 1) {
      *DAT_00c13998 = bVar1 & 0x7f;
      return;
    }
    if (*DAT_00c139a0 == '\0') {
      *(undefined2 *)(DAT_00c1399c + 10) = 0;
      *pcVar3 = -1;
      *(undefined1 *)(iVar2 + 0xc) = 0;
    }
    else {
      *DAT_00c139a0 = '\0';
      puVar4 = DAT_00c139a8;
      *(undefined2 *)(iVar2 + 10) = *DAT_00c139a8;
      *(undefined1 *)(iVar2 + 0xc) = *(undefined1 *)(puVar4 + 1);
    }
    uVar6 = 0;
    puVar8 = DAT_00c139a4;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    if (*DAT_00c13998 != 0) {
      return;
    }
    puVar5 = DAT_00c139ac + 4;
    puVar7 = DAT_00c139b0;
    puVar9 = DAT_00c139ac;
    do {
      puVar10 = puVar9 + 1;
      *puVar7 = *puVar9;
      puVar7 = puVar7 + 1;
      puVar9 = puVar10;
    } while (puVar10 != puVar5);
    *DAT_00c139a4 = 0;
    uVar6 = 1;
    puVar8 = DAT_00c139b4;
  }
  *puVar8 = uVar6;
  return;
}



//#### 00c139b8

void FUN_00c139b8(int param_1)

{
  byte bVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  undefined1 uVar5;
  undefined4 *puVar6;
  undefined1 *puVar7;
  undefined4 *puVar9;
  undefined4 *puVar8;
  
  pcVar3 = DAT_00c13a3c;
  iVar2 = DAT_00c13a38;
  if (param_1 == 0) {
    bVar1 = *DAT_00c13a34;
    if (bVar1 == 0) {
      *(bool *)(DAT_00c13a38 + 0xb) = *(char *)(DAT_00c13a38 + 0xb) == '\0';
      return;
    }
    if (bVar1 != 1) {
      *DAT_00c13a34 = bVar1 & 0x7f;
      return;
    }
    if (*DAT_00c13a3c == '\x01') {
      *(undefined2 *)(DAT_00c13a38 + 10) = 0;
      *pcVar3 = -1;
      *(undefined1 *)(iVar2 + 0xc) = 0;
    }
    else {
      *DAT_00c13a3c = '\x01';
      uVar5 = *(undefined1 *)(DAT_00c13a44 + 1);
      *(undefined2 *)(iVar2 + 10) = *DAT_00c13a44;
      *(undefined1 *)(iVar2 + 0xc) = uVar5;
    }
    uVar5 = 0;
    puVar7 = DAT_00c13a40;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    if (*DAT_00c13a34 != 0) {
      return;
    }
    puVar4 = DAT_00c13a48 + 4;
    puVar6 = DAT_00c13a4c;
    puVar8 = DAT_00c13a48;
    do {
      puVar9 = puVar8 + 1;
      *puVar6 = *puVar8;
      puVar6 = puVar6 + 1;
      puVar8 = puVar9;
    } while (puVar9 != puVar4);
    *DAT_00c13a40 = 0;
    uVar5 = 2;
    puVar7 = DAT_00c13a50;
  }
  *puVar7 = uVar5;
  return;
}



//#### 00c13a54

void FUN_00c13a54(int param_1)

{
  byte bVar1;
  int iVar2;
  char *pcVar3;
  undefined2 *puVar4;
  undefined4 *puVar5;
  undefined1 uVar6;
  undefined4 *puVar7;
  undefined1 *puVar8;
  undefined4 *puVar10;
  undefined4 *puVar9;
  
  pcVar3 = DAT_00c13adc;
  iVar2 = DAT_00c13ad8;
  if (param_1 == 0) {
    bVar1 = *DAT_00c13ad4;
    if (bVar1 == 0) {
      *(bool *)(DAT_00c13ad8 + 0xc) = *(char *)(DAT_00c13ad8 + 0xc) == '\0';
      return;
    }
    if (bVar1 != 1) {
      *DAT_00c13ad4 = bVar1 & 0x7f;
      return;
    }
    if (*DAT_00c13adc == '\x02') {
      *(undefined2 *)(DAT_00c13ad8 + 10) = 0;
      *pcVar3 = -1;
      *(undefined1 *)(iVar2 + 0xc) = 0;
    }
    else {
      *DAT_00c13adc = '\x02';
      puVar4 = DAT_00c13ae4;
      *(undefined2 *)(iVar2 + 10) = *DAT_00c13ae4;
      *(undefined1 *)(iVar2 + 0xc) = *(undefined1 *)(puVar4 + 1);
    }
    uVar6 = 0;
    puVar8 = DAT_00c13ae0;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    if (*DAT_00c13ad4 != 0) {
      return;
    }
    puVar5 = DAT_00c13ae8 + 4;
    puVar7 = DAT_00c13aec;
    puVar9 = DAT_00c13ae8;
    do {
      puVar10 = puVar9 + 1;
      *puVar7 = *puVar9;
      puVar7 = puVar7 + 1;
      puVar9 = puVar10;
    } while (puVar10 != puVar5);
    *DAT_00c13ae0 = 0;
    uVar6 = 3;
    puVar8 = DAT_00c13af0;
  }
  *puVar8 = uVar6;
  return;
}



//#### 00c13cf0

void FUN_00c13cf0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  
  iVar3 = DAT_00c13d98;
  iVar2 = DAT_00c13d94;
  iVar9 = 0;
  iVar7 = 0;
  psVar10 = (short *)(param_1 + 0x16);
  do {
    *(int *)(iVar3 + iVar9 * 4) = iVar2 + iVar7 * 2;
    piVar4 = DAT_00c13d9c;
    iVar8 = iVar7 + *psVar10;
    sVar1 = (short)iVar8;
    iVar7 = (int)sVar1;
    if (0x2c00 < iVar7) {
      return;
    }
    iVar9 = iVar9 + 1;
    psVar10 = psVar10 + 1;
  } while (iVar9 != 6);
  if (iVar8 * -0x80000000 < 0) {
    iVar7 = (int)(short)(sVar1 + 1);
  }
  *DAT_00c13d9c = iVar2 + iVar7 * 2;
  sVar1 = (short)iVar7 + *(short *)(param_1 + 0x22) * 2;
  piVar4[1] = iVar2 + sVar1 * 2;
  sVar1 = sVar1 + *(short *)(param_1 + 0x24) * 2;
  if ((sVar1 < 0x2c01) &&
     (*DAT_00c13da0 = iVar2 + sVar1 * 2, (short)(sVar1 + *(short *)(param_1 + 0x26)) < 0x2c01)) {
    FUN_00068c24(DAT_00c13da4,0,0x18);
    FUN_00068c24(DAT_00c13d94,0,0x5800);
    uVar6 = DAT_00c13dac;
    puVar5 = DAT_00c13da8;
    *DAT_00c13da8 = 0;
    puVar5[1] = 0;
    puVar5[2] = 0;
    *DAT_00c13db0 = 0;
    FUN_00068c24(uVar6,0,0x30,param_4);
    return;
  }
  return;
}


