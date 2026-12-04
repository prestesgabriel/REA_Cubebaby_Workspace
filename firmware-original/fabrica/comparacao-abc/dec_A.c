
//#### 008314e0

void FUN_008314e0(uint param_1)

{
  byte bVar1;
  byte *pbVar2;
  ushort *puVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  byte *pbVar9;
  float *pfVar10;
  undefined1 *puVar11;
  char *pcVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  int iVar16;
  uint uVar17;
  char cVar18;
  bool bVar19;
  float fVar20;
  float fVar21;
  
  FUN_0083154c();
  pcVar12 = DAT_00c12478;
  iVar13 = DAT_00c1245c;
  puVar11 = DAT_00c12454;
  puVar3 = DAT_00832408;
  if (param_1 == DAT_00831500) {
    if (*DAT_00832408 < 400) {
      return;
    }
    if (*DAT_00832408 == 400) {
      FUN_00c4a0e4();
      FUN_0080bbf0(0x10,0xd);
      FUN_0080bc44(0x10,0x100);
      *puVar3 = 0x191;
      return;
    }
    cVar18 = *DAT_0083240c;
    if (*DAT_00832410 != cVar18) {
      *DAT_00832410 = cVar18;
      if (cVar18 == '\0') {
        iVar13 = FUN_00c12720();
        if (iVar13 != 0) {
          cVar18 = 'd';
          do {
            iVar13 = FUN_00c1270c();
            if (iVar13 == 0) break;
            cVar18 = cVar18 + -1;
            FUN_0000f250(10);
          } while (cVar18 != '\0');
        }
        uVar15 = 0;
        uVar14 = 0;
      }
      else {
        uVar15 = 2;
        uVar14 = 1;
      }
      FUN_00c4d6fc(uVar14,uVar15);
    }
    pbVar4 = DAT_00832414;
    FUN_00831e3c();
    pfVar10 = DAT_00832448;
    pbVar9 = DAT_00832444;
    pfVar8 = DAT_00832430;
    pbVar2 = DAT_0083242c;
    iVar6 = DAT_00832420;
    iVar5 = DAT_0083241c;
    iVar13 = DAT_00832418;
    bVar1 = *pbVar4;
    if (bVar1 == 0) {
      iVar16 = 0;
      do {
        cVar18 = *(char *)(iVar16 + iVar13);
        bVar19 = *(char *)(iVar16 + iVar5) != cVar18;
        if (bVar19) {
          *(char *)(iVar16 + iVar5) = cVar18;
        }
        if (bVar19) {
          *(char *)(iVar16 + iVar6) = cVar18;
        }
        iVar7 = DAT_00832420;
        iVar16 = iVar16 + 1;
      } while (iVar16 != 0x10);
      FUN_00831e9c(DAT_00832420);
      fVar21 = DAT_00832428;
      iVar13 = DAT_00832424;
      if (*(char *)(DAT_00832424 + 5) != *(char *)(iVar7 + 5)) {
        *(char *)(DAT_00832424 + 5) = *(char *)(iVar7 + 5);
      }
      fVar20 = (float)VectorFloatToUnsignedFixed((uint)*(byte *)(iVar13 + 5),0x20,7);
      bVar1 = *DAT_0083242c;
      *(float *)(DAT_0083242c + 0xf6c) = fVar20 * fVar21 * *DAT_00832430;
    }
    else {
      if (bVar1 != 1) {
        if ((*DAT_0083242c & 0xfd) == 0) {
          pbVar2[0xf6c] = 0;
          pbVar2[0xf6d] = 0;
          pbVar2[0xf6e] = 0;
          pbVar2[0xf6f] = 0;
          do {
            iVar13 = FUN_00c4d724();
          } while (iVar13 != 0);
          *(undefined4 *)(pbVar2 + 8) = DAT_00832440;
          pbVar2[4] = 8;
          *pbVar2 = 3;
        }
        goto LAB_00832336;
      }
      bVar1 = *DAT_00832444;
      if (*(byte *)(DAT_00832434 + 5) < 5) {
        *DAT_00832430 = 0.0;
      }
      else {
        fVar21 = (float)VectorFloatToUnsignedFixed((uint)*(byte *)(DAT_00832434 + 5),0x20,7);
        *DAT_00832430 = fVar21 * DAT_00832428;
      }
      iVar13 = DAT_00832438;
      if (bVar1 < 3) {
        FUN_00831e9c(DAT_00832438 + (uint)bVar1 * 0x10);
        fVar21 = DAT_00832428;
        iVar5 = DAT_00832424;
        cVar18 = *(char *)(iVar13 + (uint)*pbVar9 * 0x10 + 5);
        if (*(char *)(DAT_00832424 + 5) != cVar18) {
          *(char *)(DAT_00832424 + 5) = cVar18;
        }
        fVar20 = (float)VectorFloatToUnsignedFixed((uint)*(byte *)(iVar5 + 5),0x20,7);
        *pfVar10 = fVar20 * fVar21 * *pfVar8;
      }
      else {
        FUN_00831e9c(DAT_0083243c);
        *pfVar10 = *pfVar8;
      }
      bVar1 = *pbVar2;
    }
    if (1 < bVar1 - 1) {
      *DAT_0083242c = 1;
    }
LAB_00832336:
    if (*pbVar4 < 2) {
      FUN_008319cc();
    }
    FUN_008318e4();
    FUN_00831938();
    FUN_00831c9c();
    FUN_00831868();
    return;
  }
  if (param_1 == DAT_00c12450) {
LAB_00c1243a:
    if (DAT_00c12454[1] == '\x03') {
      FUN_00c26c20();
LAB_00c121fe:
      FUN_00c1b254();
      bVar1 = *(byte *)(iVar13 + 0x4d);
    }
    else {
      FUN_00c26bc0();
LAB_00c12430:
      FUN_00c175b4();
      bVar1 = *(byte *)(iVar13 + 0x4c);
    }
    uVar17 = (uint)bVar1;
    uVar14 = 6;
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
          uVar17 = DAT_00c12450 - 0x300004;
LAB_00c121d6:
          if (param_1 == uVar17) {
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
              iVar13 = FUN_00c1275c();
              if (iVar13 == 0) {
                FUN_00c12848(1);
                iVar13 = FUN_0080b0d0();
                if (iVar13 == 1) {
                  FUN_00c24004(0);
                  FUN_00c46c04(0x11,0);
                }
                uVar14 = 4;
              }
              else {
                FUN_00c12848(0);
                uVar14 = 5;
              }
              FUN_00c20978(uVar14,0xffffffff);
              iVar13 = FUN_008044be(param_1);
            } while (iVar13 << 0x1f < 0);
          }
          goto LAB_008096b0;
        }
        uVar17 = DAT_00c12458 + 1;
      }
      else {
        if (param_1 == DAT_00c12460) {
          cVar18 = DAT_00c12454[1];
          if (cVar18 == '\0') {
            if (*DAT_00c12478 == '\x01') {
              FUN_00c1b28c();
            }
          }
          else if (cVar18 == '\x01') {
            FUN_00c1b2c8();
          }
          else if (cVar18 == '\x03') {
            iVar13 = FUN_00c1b2d4();
            if (iVar13 == 2) {
              FUN_00c1b174();
            }
            else if (iVar13 == 4) {
              FUN_00c1b1cc();
            }
          }
          goto LAB_008096b0;
        }
        if (param_1 < DAT_00c12460) {
          if (param_1 == DAT_00c12460 - 0xffffa) goto LAB_008096b0;
          uVar17 = DAT_00c12460 - 0xffff9;
          goto LAB_00c121d6;
        }
        if (param_1 == DAT_00c12464) {
          iVar13 = FUN_00c1270c();
          if (iVar13 == 0) {
            FUN_00c126a4(3,1);
          }
          else {
            FUN_00c12720();
          }
          goto LAB_008096b0;
        }
        uVar17 = DAT_00c12464 + 0x100003;
      }
LAB_00c121ec:
      if (param_1 != uVar17) {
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
            uVar17 = DAT_00c1246c - 1;
            goto LAB_00c121ec;
          }
          if (param_1 == DAT_00c12470) {
            if (*DAT_00c12478 != '\0') {
              *DAT_00c12484 = 0;
              *DAT_00c12488 = 0;
              FUN_0080b214(10);
              FUN_00c120fe();
              FUN_00c4d6fc(*DAT_00c1248c != '\0');
              uVar14 = FUN_0080b9f8();
              *DAT_00c12474 = uVar14;
              FUN_00c49aa8();
              if (*pcVar12 == '\x01') {
                FUN_00c120fe();
              }
              *pcVar12 = '\0';
              puVar11[1] = 0;
            }
            goto LAB_008096b0;
          }
          if (param_1 == DAT_00c12470 + 2) {
            FUN_00c120fe();
            FUN_00c12140();
            FUN_0080b214(9);
            FUN_0080b218();
            *DAT_00c12474 = 0xffffffff;
            FUN_00c49aa8();
            *DAT_00c12478 = '\x01';
            goto LAB_008096b0;
          }
          goto LAB_00c121dc;
        }
      }
      else if (param_1 != DAT_00c1247c) {
        if (param_1 < DAT_00c1247c) {
          if (param_1 != DAT_00c1247c - 9) {
            uVar17 = DAT_00c1247c - 1;
            goto LAB_00c121ec;
          }
          iVar13 = FUN_00c20c10();
          if (iVar13 != 1) goto LAB_008096b0;
          uVar17 = 0xffffffff;
          uVar14 = 3;
        }
        else if (param_1 == DAT_00c12480) {
          if ((DAT_00c12454[1] != '\x03') || (DAT_00c12454[0x24] == '\b')) goto LAB_008096b0;
          iVar13 = FUN_0080b0d0();
          if (iVar13 == 1) {
            FUN_00c24004(0);
            FUN_00c46c04(0x11,0);
          }
          uVar17 = 0xffffffff;
          uVar14 = 4;
        }
        else {
          if (param_1 != DAT_00c12480 + 1) goto LAB_00c121dc;
          if (DAT_00c12454[1] != '\x03') goto LAB_008096b0;
          uVar17 = 0xffffffff;
          uVar14 = 5;
        }
        goto LAB_00c12308;
      }
      goto LAB_00c1243a;
    }
    iVar13 = FUN_00c20c10();
    if ((iVar13 == 2) || ((byte)puVar11[1] - 1 < 3)) goto LAB_008096b0;
    iVar13 = FUN_0080b0d0();
    if (iVar13 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    uVar17 = 0xffffffff;
    uVar14 = 1;
  }
LAB_00c12308:
  FUN_00c20978(uVar14,uVar17);
LAB_008096b0:
  *DAT_008096b8 = *puVar11;
  return;
}



//#### 008319cc

void FUN_008319cc(void)

{
  byte *pbVar1;
  ushort *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte bVar5;
  int iVar6;
  ushort uVar7;
  uint uVar8;
  
  puVar2 = DAT_00831b74;
  pbVar1 = DAT_00831b70;
  uVar7 = *DAT_00831b74;
  bVar5 = *DAT_00831b70 + 1;
  if (0xf < bVar5) {
    bVar5 = 0;
  }
  *DAT_00831b70 = bVar5;
  pbVar4 = DAT_00831b90;
  pbVar3 = DAT_00831b8c;
  uVar8 = uVar7 & 0x180;
  if ((*DAT_00831b78 == '\x01') || (*pbVar1 < 8)) {
    if (*(char *)(DAT_00831b7c + 0x10) != '\0') {
      uVar8 = uVar8 | 0xc800;
    }
    if (*(char *)(DAT_00831b7c + 0x63c) != '\0') {
      uVar8 = uVar8 | 0x1000;
    }
    if ((*(char *)(DAT_00831b7c + 0x694) != '\0') && (0.0 < *DAT_00831b80)) {
      uVar8 = uVar8 | 0x2006;
    }
    if (*(char *)(DAT_00831b7c + 0x6e0) != '\0') {
      uVar8 = uVar8 | 0x40;
    }
    if (*(char *)(DAT_00831b7c + 0x764) != '\0') {
      uVar8 = uVar8 | 0x20;
    }
  }
  else {
    if (*(char *)(DAT_00831b7c + 0x10) != '\0') {
      if (*DAT_00831b84 == *DAT_00831b88) {
        uVar8 = uVar8 | 0x800;
      }
      if (DAT_00831b84[1] == DAT_00831b88[1]) {
        uVar8 = uVar8 | 0x4000;
      }
      if (DAT_00831b84[2] == DAT_00831b88[2]) {
        uVar8 = uVar8 | 0x8000;
      }
    }
    if ((*(char *)(DAT_00831b7c + 0x63c) != '\0') && (DAT_00831b84[8] == DAT_00831b88[8])) {
      uVar8 = uVar8 | 0x1000;
    }
    if ((*(char *)(DAT_00831b7c + 0x694) != '\0') && (0.0 < *DAT_00831b80)) {
      if (DAT_00831b84[6] == DAT_00831b88[6]) {
        uVar8 = uVar8 | 0x2000;
      }
      if (DAT_00831b84[4] == DAT_00831b88[4]) {
        uVar8 = uVar8 | 2;
      }
      if (DAT_00831b84[7] == DAT_00831b88[7]) {
        uVar8 = uVar8 | 4;
      }
    }
    if ((*(char *)(DAT_00831b7c + 0x6e0) != '\0') && (DAT_00831b84[3] == DAT_00831b88[3])) {
      uVar8 = uVar8 | 0x40;
    }
    if ((*(char *)(DAT_00831b7c + 0x764) != '\0') && (DAT_00831b84[9] == DAT_00831b88[9])) {
      uVar8 = uVar8 | 0x20;
    }
    if (DAT_00831b84[5] != DAT_00831b88[5]) goto LAB_00831ae2;
  }
  uVar8 = uVar8 | 0x10;
LAB_00831ae2:
  uVar7 = (ushort)uVar8;
  if (*DAT_00831b8c == 0) {
    if (*DAT_00831b78 == '\0') {
      if ((byte)(*DAT_00831b90 + 1) < 0x10) {
        *DAT_00831b90 = *DAT_00831b90 + 1;
      }
      else {
        *DAT_00831b90 = 0;
      }
      if (*pbVar4 < 8) {
        iVar6 = 0;
        do {
          if (DAT_00831b84[iVar6 + 10] != '\0') {
            uVar8 = uVar8 | 1 << *(sbyte *)(iVar6 + DAT_00831b98) & 0xffffU;
          }
          uVar7 = (ushort)uVar8;
          iVar6 = iVar6 + 1;
        } while (iVar6 != 3);
      }
    }
    else if (*DAT_00831b9c < 3) {
      uVar7 = uVar7 | (ushort)(1 << *(sbyte *)(DAT_00831b98 + (uint)*DAT_00831b9c));
    }
  }
  else {
    if (*DAT_00831b90 == 5) {
      FUN_0083180c(DAT_00831b94);
    }
    if ((int)((uint)*pbVar4 << 0x1f) < 0) {
      uVar7 = uVar7 | (ushort)(1 << *(sbyte *)(DAT_00831b98 + (uint)*pbVar3 + -1));
    }
    uVar8 = *pbVar4 + 1;
    if ((uVar8 & 0xff) < 0x14) {
      *pbVar4 = (byte)uVar8;
    }
    else {
      *pbVar4 = 0;
      *pbVar3 = 0;
    }
  }
  *puVar2 = uVar7;
  return;
}



//#### 00831e9c

void FUN_00831e9c(char *param_1)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  undefined4 uVar7;
  char *pcVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  uint uVar11;
  undefined4 uVar12;
  undefined4 *puVar13;
  uint uVar14;
  undefined4 *puVar15;
  undefined4 *puVar16;
  int iVar17;
  
  pcVar3 = DAT_00832144;
  pcVar6 = param_1;
  if (*DAT_00832144 == '\x01') {
    *DAT_00832148 = 0;
    do {
      iVar4 = FUN_00c4d724();
      pcVar6 = DAT_0083214c;
    } while (iVar4 != 0);
    *pcVar3 = '\0';
    pcVar6[0xc] = -1;
    pcVar6[0xb] = -1;
    pcVar6[10] = -1;
    pcVar6 = (char *)0x0;
  }
  pcVar3 = DAT_0083214c;
  if (DAT_0083214c[0xc] != param_1[0xc]) {
    *DAT_00832148 = 0;
    do {
      iVar5 = FUN_00c4d724();
      iVar4 = DAT_00832150;
    } while (iVar5 != 0);
    cVar1 = param_1[0xc];
    pcVar3[0xc] = cVar1;
    *(undefined1 *)(iVar4 + 0x10) = 0;
    pcVar6 = (char *)0x0;
    if (cVar1 != '\0') {
      pcVar3[2] = -1;
      pcVar3[1] = -1;
      *pcVar3 = -1;
    }
  }
  if (pcVar3[0xb] != param_1[0xb]) {
    *DAT_00832148 = 0;
    do {
      iVar5 = FUN_00c4d724();
      iVar4 = DAT_00832150;
    } while (iVar5 != 0);
    cVar1 = param_1[0xb];
    pcVar3[0xb] = cVar1;
    *(undefined1 *)(iVar4 + 0x63c) = 0;
    *(undefined1 *)(iVar4 + 0x694) = 0;
    pcVar6 = (char *)0x0;
    if (cVar1 != '\0') {
      pcVar3[7] = -1;
      pcVar3[4] = -1;
      pcVar3[6] = -1;
      pcVar3[8] = -1;
    }
  }
  if (pcVar3[10] != param_1[10]) {
    *DAT_00832148 = 0;
    do {
      iVar5 = FUN_00c4d724();
      iVar4 = DAT_00832150;
    } while (iVar5 != 0);
    cVar1 = param_1[10];
    pcVar3[10] = cVar1;
    *(undefined1 *)(iVar4 + 0x6e0) = 0;
    *(undefined1 *)(iVar4 + 0x764) = 0;
    pcVar6 = (char *)0x0;
    if (cVar1 != '\0') {
      pcVar3[9] = -1;
      pcVar3[3] = -1;
    }
  }
  if (pcVar3[0xc] != '\0') {
    if (*pcVar3 != *param_1) {
      *DAT_00832148 = 0;
      do {
        iVar4 = FUN_00c4d724();
      } while (iVar4 != 0);
      *(undefined1 *)(DAT_00832150 + 0x10) = 0;
      *pcVar3 = *param_1;
      pcVar6 = (char *)FUN_00831504();
      pcVar3[2] = -1;
      pcVar3[1] = -1;
    }
    iVar4 = DAT_00832150;
    if (pcVar3[1] != param_1[1]) {
      pcVar3[1] = param_1[1];
      *(char *)(iVar4 + 0x11) = param_1[1];
    }
    bVar2 = param_1[2];
    if ((uint)(byte)pcVar3[2] != (uint)bVar2) {
      pcVar3[2] = bVar2;
      puVar9 = DAT_00832158;
      puVar15 = (undefined4 *)((0xf - (uint)bVar2) * 0x38 + DAT_00832154);
      uVar7 = puVar15[1];
      uVar10 = puVar15[2];
      uVar12 = puVar15[3];
      *DAT_00832158 = *puVar15;
      puVar9[1] = uVar7;
      puVar9[2] = uVar10;
      puVar9[3] = uVar12;
      uVar7 = puVar15[5];
      uVar10 = puVar15[6];
      uVar12 = puVar15[7];
      puVar9[4] = puVar15[4];
      puVar9[5] = uVar7;
      puVar9[6] = uVar10;
      puVar9[7] = uVar12;
      uVar7 = puVar15[9];
      uVar10 = puVar15[10];
      uVar12 = puVar15[0xb];
      puVar9[8] = puVar15[8];
      puVar9[9] = uVar7;
      puVar9[10] = uVar10;
      puVar9[0xb] = uVar12;
      pcVar6 = (char *)puVar15[0xc];
      uVar7 = puVar15[0xd];
      puVar9[0xc] = pcVar6;
      puVar9[0xd] = uVar7;
    }
    if (*(char *)(iVar4 + 0x10) == '\0') {
      *(undefined1 *)(iVar4 + 0x10) = 1;
    }
  }
  iVar4 = DAT_00832150;
  if (pcVar3[0xb] == '\0') goto LAB_00832070;
  bVar2 = param_1[6];
  if (pcVar3[6] == bVar2) {
    uVar11 = (uint)(byte)param_1[4];
    if ((byte)pcVar3[4] == uVar11) {
      uVar11 = (uint)(byte)param_1[7];
      if ((byte)pcVar3[7] == uVar11) goto LAB_00831fec;
      pcVar3[7] = param_1[7];
      puVar9 = (undefined4 *)(iVar4 + 0x6dc);
    }
    else {
      pcVar3[4] = param_1[4];
      puVar9 = (undefined4 *)(iVar4 + 0x698);
    }
    uVar7 = VectorFloatToUnsignedFixed(uVar11,0x20,7);
    *puVar9 = uVar7;
  }
  else {
    pcVar3[6] = bVar2;
    *(ushort *)(iVar4 + 0x696) = (ushort)bVar2 * 0x1e0 + (ushort)bVar2 * -0x1e + 0x960;
  }
LAB_00831fec:
  puVar15 = DAT_00832164;
  puVar9 = DAT_0083215c;
  if (*(char *)(iVar4 + 0x694) == '\0') {
    puVar16 = DAT_0083215c + 1;
    puVar13 = DAT_0083215c + -1;
    *DAT_0083215c = DAT_00832160;
    *puVar13 = DAT_00832168;
    uVar7 = puVar15[1];
    uVar10 = puVar15[2];
    uVar12 = puVar15[3];
    *puVar16 = *puVar15;
    puVar9[2] = uVar7;
    puVar9[3] = uVar10;
    puVar9[4] = uVar12;
    uVar7 = puVar15[5];
    uVar10 = puVar15[6];
    uVar12 = puVar15[7];
    puVar9[5] = puVar15[4];
    puVar9[6] = uVar7;
    puVar9[7] = uVar10;
    puVar9[8] = uVar12;
    uVar7 = puVar15[9];
    uVar10 = puVar15[10];
    uVar12 = puVar15[0xb];
    puVar9[9] = puVar15[8];
    puVar9[10] = uVar7;
    puVar9[0xb] = uVar10;
    puVar9[0xc] = uVar12;
    pcVar6 = (char *)puVar15[0xc];
    uVar7 = puVar15[0xd];
    puVar9[0xd] = pcVar6;
    puVar9[0xe] = uVar7;
    *(undefined1 *)(iVar4 + 0x694) = 1;
  }
  uVar11 = (uint)(byte)pcVar3[8];
  uVar14 = (uint)(byte)param_1[8];
  if (uVar11 == uVar14) goto LAB_00832070;
  if (uVar11 < 7) {
    iVar5 = 0;
  }
  else if (uVar11 - 9 < 0xb) {
    iVar5 = 1;
  }
  else {
    iVar5 = 0xff;
  }
  pcVar3[8] = param_1[8];
  if ((char *)(uVar14 - 7) < &UNK_00000002) {
    if (iVar5 == 0xff) goto LAB_00832070;
    uVar11 = 0;
    iVar5 = 0xff;
LAB_008320fa:
    *DAT_00832148 = 0;
    pcVar8 = (char *)(uVar14 - 7);
    do {
      pcVar6 = (char *)FUN_00c4d724(pcVar6,pcVar8);
      iVar17 = DAT_0083217c;
      pcVar8 = pcVar6;
    } while (pcVar6 != (char *)0x0);
    FUN_00068c24(DAT_0083217c,0,0x58);
    puVar9 = DAT_00832174;
    if (iVar5 == 0) {
      *(undefined1 *)(iVar4 + 0x63d) = 5;
      uVar7 = puVar9[1];
      uVar10 = puVar9[2];
      uVar12 = puVar9[3];
      *(undefined4 *)(iVar17 + 0x14) = *puVar9;
      *(undefined4 *)(iVar17 + 0x18) = uVar7;
      *(undefined4 *)(iVar17 + 0x1c) = uVar10;
      *(undefined4 *)(iVar17 + 0x20) = uVar12;
      uVar7 = puVar9[5];
      uVar10 = puVar9[6];
      uVar12 = puVar9[7];
      *(undefined4 *)(iVar17 + 0x24) = puVar9[4];
      *(undefined4 *)(iVar17 + 0x28) = uVar7;
      *(undefined4 *)(iVar17 + 0x2c) = uVar10;
      *(undefined4 *)(iVar17 + 0x30) = uVar12;
      uVar7 = puVar9[9];
      uVar10 = puVar9[10];
      uVar12 = puVar9[0xb];
      *(undefined4 *)(iVar17 + 0x34) = puVar9[8];
      *(undefined4 *)(iVar17 + 0x38) = uVar7;
      *(undefined4 *)(iVar17 + 0x3c) = uVar10;
      *(undefined4 *)(iVar17 + 0x40) = uVar12;
      uVar7 = DAT_00832178;
      uVar10 = puVar9[0xd];
      *(undefined4 *)(iVar17 + 0x44) = puVar9[0xc];
      *(undefined4 *)(iVar17 + 0x48) = uVar10;
      *(undefined4 *)(iVar17 + 0x4c) = uVar7;
      goto LAB_0083204e;
    }
    if (iVar5 != 1) goto LAB_00832070;
    *(undefined1 *)(iVar4 + 0x63d) = 2;
    *(undefined2 *)(iVar4 + 0x640) = 0x201;
    *(undefined4 *)(iVar17 + 0x18) = DAT_00832220;
    *(undefined4 *)(iVar17 + 0xc) = DAT_00832224;
    *(undefined4 *)(iVar17 + 0x10) = DAT_00832228;
    *(undefined4 *)(iVar17 + 0x14) = DAT_0083222c;
LAB_008321ac:
    uVar7 = *(undefined4 *)(DAT_00832230 + uVar11 * 4);
    puVar9 = DAT_00832234;
  }
  else {
    if (6 < uVar14) {
      uVar11 = uVar14 - 9 & 0xff;
      if (iVar5 != 1) {
        iVar5 = 1;
        goto LAB_008320fa;
      }
      goto LAB_008321ac;
    }
    uVar11 = 6 - uVar14 & 0xff;
    if (iVar5 != 0) {
      iVar5 = 0;
      goto LAB_008320fa;
    }
LAB_0083204e:
    puVar15 = (undefined4 *)(DAT_0083216c + uVar11 * 8);
    puVar9 = DAT_00832170 + 1;
    *DAT_00832170 = *puVar15;
    uVar7 = puVar15[1];
  }
  *puVar9 = uVar7;
  if (*(char *)(iVar4 + 0x63c) == '\0') {
    *(undefined1 *)(iVar4 + 0x63c) = 1;
  }
LAB_00832070:
  if (pcVar3[10] != '\0') {
    bVar2 = param_1[3];
    uVar11 = (uint)bVar2;
    if ((byte)pcVar3[3] != uVar11) {
      pcVar3[3] = bVar2;
      iVar4 = DAT_00832150;
      if (uVar11 == 0) {
        *(byte *)(DAT_00832150 + 0x6e0) = bVar2;
      }
      else {
        if (*(char *)(DAT_00832150 + 0x6e0) == '\0') {
          FUN_00068bc0(DAT_00832150 + 0x6e0,DAT_00832238,0x84);
        }
        iVar5 = DAT_00832240;
        iVar17 = uVar11 - 1;
        puVar9 = (undefined4 *)(iVar17 * 0xc + DAT_0083223c);
        *(undefined4 *)(iVar4 + 0x6ea) = *puVar9;
        *(undefined4 *)(iVar5 + 4) = puVar9[1];
        *(undefined4 *)(iVar5 + 8) = puVar9[2];
        puVar9 = (undefined4 *)(DAT_00832244 + iVar17 * 8);
        uVar7 = puVar9[1];
        *(undefined4 *)(iVar5 + 0x1e) = *puVar9;
        *(undefined4 *)(iVar5 + 0x22) = uVar7;
        *(undefined1 *)(iVar4 + 0x6e2) = *(undefined1 *)(DAT_00832248 + iVar17);
        if (*(char *)(iVar4 + 0x6e0) == '\0') {
          *(undefined1 *)(iVar4 + 0x6e0) = 1;
        }
      }
    }
    if (pcVar3[9] != param_1[9]) {
      *DAT_00832148 = 0;
      do {
        iVar4 = FUN_00c4d724();
      } while (iVar4 != 0);
      cVar1 = param_1[9];
      pcVar3[9] = cVar1;
      iVar4 = DAT_00832150;
      *(undefined1 *)(DAT_00832150 + 0x764) = 0;
      if (cVar1 != '\0') {
        FUN_00831528(cVar1 + -1);
        *(undefined1 *)(iVar4 + 0x764) = 1;
      }
    }
  }
  return;
}



//#### 00832484

void FUN_00832484(float *param_1,int param_2,char *param_3)

{
  bool bVar1;
  uint uVar2;
  short sVar3;
  byte bVar4;
  ushort *puVar5;
  float *pfVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  undefined2 uVar10;
  int iVar11;
  ushort uVar12;
  short extraout_r3;
  short sVar13;
  int iVar14;
  float *pfVar15;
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
  
  psVar8 = DAT_00832764;
  pfVar15 = DAT_00832748;
  pfVar6 = DAT_00832744;
  puVar5 = DAT_0083273c;
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
      *DAT_00c13bdc = 0;
      *DAT_00c13be0 = 0;
      *DAT_00c13be4 = 0;
      *DAT_00c13be8 = *(undefined2 *)(param_3 + 2);
      FUN_00068c24(DAT_00c13bec,0,0x20);
      FUN_00068c24(DAT_00c13bf0,0,0x8000);
      FUN_00068c24(DAT_00c13bf4,0,0x14);
      return;
    }
    FUN_008355d0(param_1,DAT_00832748,param_2,DAT_00832740);
    fVar19 = *(float *)(param_3 + 0xc);
    fVar26 = *(float *)(param_3 + 0x48);
    fVar20 = (float)VectorUnsignedToFloat((uint)*puVar5,(byte)(in_fpscr >> 0x16) & 3);
    iVar14 = 0;
    bVar1 = 0.5 <= fVar26;
    in_fpscr = in_fpscr & 0xfffffff;
    if (bVar1) {
      unaff_s18 = -fVar26 * 2.0 + 2.0;
    }
    else {
      fVar26 = fVar26 + fVar26;
    }
    fVar27 = 1.0;
    if (bVar1) {
      fVar26 = 1.0;
      fVar27 = unaff_s18;
    }
    for (; iVar14 < param_2 >> 1; iVar14 = iVar14 + 1) {
      uVar12 = *puVar5;
      if ((int)*(short *)(param_3 + 2) < (int)(uint)uVar12) {
        uVar12 = uVar12 - 1;
LAB_0083252e:
        *puVar5 = uVar12;
      }
      else if ((int)(uint)uVar12 < (int)*(short *)(param_3 + 2)) {
        uVar12 = uVar12 + 1;
        goto LAB_0083252e;
      }
      iVar9 = DAT_00832768;
      fVar18 = DAT_0083274c;
      fVar28 = *(float *)(param_3 + 8);
      fVar21 = fVar19 / fVar20 + *pfVar6;
      uVar2 = in_fpscr & 0xfffffff | (uint)(fVar21 < 1.0) << 0x1f | (uint)(fVar21 == 1.0) << 0x1e;
      in_fpscr = uVar2 | (uint)NAN(fVar21) << 0x1c;
      bVar4 = (byte)(uVar2 >> 0x18);
      if (!(bool)(bVar4 >> 6 & 1) && bVar4 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1)) {
        fVar21 = fVar21 - 1.0;
      }
      fVar24 = (float)VectorUnsignedToFloat((uint)*puVar5,(byte)(in_fpscr >> 0x16) & 3);
      *pfVar6 = fVar21;
      fVar16 = (float)FUN_008331f6(*pfVar6);
      fVar21 = DAT_00832750;
      fVar29 = *(float *)(param_3 + 8);
      fVar17 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar17 = fVar17 - (fVar24 * fVar16 * fVar29 + fVar24 * (1.0 - fVar28));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar17 < 0.0) {
        fVar17 = fVar17 + DAT_00832754;
      }
      iVar22 = (int)fVar17;
      iVar11 = iVar22 + 1;
      if (0x3fff < iVar11) {
        iVar11 = iVar22 + -0x3fff;
      }
      fVar24 = (float)VectorSignedToFloat(iVar22,(byte)(in_fpscr >> 0x16) & 3);
      fVar25 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar11 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar25 = fVar25 * DAT_00832750;
      fVar23 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar22 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar23 = fVar23 * DAT_00832750;
      uVar12 = *puVar5;
      fVar28 = (float)FUN_008331f6(*pfVar6);
      fVar30 = (float)VectorUnsignedToFloat((uint)uVar12,(byte)(in_fpscr >> 0x16) & 3);
      fVar16 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar16 = fVar16 - (fVar30 * fVar28 * *(float *)(param_3 + 8) + fVar30 * (1.0 - fVar29));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar16 < 0.0) {
        fVar16 = fVar16 + DAT_00832754;
      }
      iVar22 = (int)fVar16;
      iVar11 = iVar22 + 1;
      if (0x3fff < iVar11) {
        iVar11 = iVar22 + -0x3fff;
      }
      fVar28 = (float)VectorSignedToFloat(iVar22,(byte)(in_fpscr >> 0x16) & 3);
      fVar29 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar11 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar30 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar22 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar18 = (float)FUN_0080a59c((fVar25 * (fVar17 - fVar24) + (1.0 - (fVar17 - fVar24)) * fVar23)
                                   * fVar18 +
                                   (fVar29 * fVar21 * (fVar16 - fVar28) +
                                   (1.0 - (fVar16 - fVar28)) * fVar30 * fVar21) * fVar18,
                                   param_3 + 0x10,DAT_00832758,2);
      fVar21 = *pfVar15;
      pfVar15 = pfVar15 + 1;
      iVar11 = VectorFloatToSignedFixed(fVar21 + *(float *)(param_3 + 4) * fVar18,0x20,0xf);
      if (iVar11 < 0x8000) {
        if (iVar11 < DAT_0083275c) {
          iVar11 = DAT_0083275c;
        }
        uVar10 = (undefined2)iVar11;
      }
      else {
        uVar10 = 0x7fff;
      }
      sVar3 = *psVar8;
      fVar21 = *param_1;
      *(undefined2 *)(iVar9 + sVar3 * 2) = uVar10;
      sVar3 = sVar3 + 1;
      sVar13 = extraout_r3;
      if (0x3fff < sVar3) {
        sVar13 = 0;
      }
      *psVar8 = sVar3;
      if (0x3fff < sVar3) {
        *psVar8 = sVar13;
      }
      psVar7 = DAT_00832760;
      fVar28 = (float)VectorSignedToFloat((int)*DAT_00832760,(byte)(in_fpscr >> 0x16) & 3);
      *param_1 = fVar27 * fVar21 + (fVar28 + fVar18) * fVar26 * 0.5;
      param_1[1] = fVar27 * param_1[1] + fVar26 * fVar18;
      *psVar7 = (short)(int)fVar18;
      param_1 = param_1 + 2;
    }
  }
  return;
}



//#### 008328f0

void FUN_008328f0(float *param_1,int param_2,char *param_3)

{
  byte bVar1;
  float *pfVar2;
  float *pfVar3;
  byte *pbVar4;
  byte *pbVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  int iVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float local_40;
  float local_3c;
  float fStack_38;
  
  pfVar7 = DAT_00832b7c;
  pfVar6 = DAT_00832b78;
  fVar12 = DAT_00832b4c;
  pfVar3 = DAT_00832b48;
  pfVar2 = DAT_00832b44;
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
      FUN_00068c24(DAT_00c13c40,0,0xa0);
      FUN_00068c24(DAT_00c13c44,0,0xa0);
      FUN_00068c24(DAT_00c13c48,0,0x20);
      FUN_00068c24(DAT_00c13c4c,0,0x20);
      *DAT_00c13c50 = 0;
      *DAT_00c13c54 = 0;
      *DAT_00c13c58 = 0;
      *DAT_00c13c5c = 0;
      *DAT_00c13c60 = 0;
      return;
    }
    fVar11 = *DAT_00832b48;
    fVar14 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0x2c);
    fVar13 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0xc) * *(float *)(param_3 + 0x118);
    if (fVar11 < *DAT_00832b44) {
      *DAT_00832b44 = *DAT_00832b44 - DAT_00832b50;
    }
    if (*pfVar2 < fVar11) {
      *pfVar2 = fVar11;
    }
    for (iVar9 = 0; pbVar5 = DAT_00832b58, pbVar4 = DAT_00832b54, iVar9 < param_2; iVar9 = iVar9 + 1
        ) {
      local_40 = *pfVar6;
      fVar11 = *param_1;
      *pfVar6 = fVar11;
      local_3c = (local_40 + fVar11) * 0.5;
      fVar11 = *pfVar7;
      if (fVar13 <= fVar11) {
        if (fVar11 != fVar13) {
          fVar10 = fVar11 - DAT_00832b5c;
          if (fVar11 - DAT_00832b5c < fVar13) {
            fVar10 = fVar13;
          }
          goto LAB_008329fa;
        }
      }
      else {
        fVar10 = fVar11 + DAT_00832b5c;
        if (fVar13 < fVar11 + DAT_00832b5c) {
          fVar10 = fVar13;
        }
LAB_008329fa:
        *pfVar7 = fVar10;
      }
      pfVar8 = &local_40;
      do {
        FUN_0080a5ce(*pfVar8 * *pfVar7,param_3 + 0x50,DAT_00832b60,10);
        fVar11 = (float)FUN_008327c8(param_3 + 0x11c);
        fVar11 = (float)FUN_0080a5ce(fVar11 * fVar14,param_3 + 0x51c,DAT_00832b64,10);
        *pfVar8 = *(float *)(param_3 + 0x5e4) * fVar11;
        pfVar8 = pfVar8 + 1;
      } while (pfVar8 != &fStack_38);
      FUN_0080a59c((local_40 + local_3c) * 0.5,param_3 + 0x5e8,DAT_00832b68,2);
      local_40 = (float)FUN_0080a59c(DAT_00832b6c,DAT_00832b70,2);
      fVar11 = (float)FUN_00832860(local_40 * *(float *)(param_3 + 0x620) +
                                   *param_1 * *(float *)(param_3 + 0x624),
                                   *(undefined4 *)(param_3 + 0x628));
      *param_1 = fVar11;
      fVar10 = (float)FUN_0083276c();
      fVar11 = *pfVar3;
      if (fVar12 < ABS(fVar10)) {
        fVar12 = ABS(fVar10);
      }
      if (*pfVar2 < fVar11) {
        fVar10 = *pfVar2 + DAT_00832b50;
        if (fVar10 <= fVar11) {
          fVar11 = fVar10;
        }
        *pfVar2 = fVar11;
      }
      *param_1 = *param_1 * *pfVar2;
      param_1 = param_1 + 1;
    }
    fVar11 = *(float *)(param_3 + 0x4c);
    if (fVar11 <= fVar12) {
      *DAT_00832b58 = 0;
      bVar1 = *pbVar4;
      if (bVar1 < 5) {
        *pbVar4 = bVar1 + 1;
      }
      else {
        *pfVar3 = 1.0;
      }
    }
    else {
      *DAT_00832b54 = 0;
      bVar1 = *pbVar5;
      if (bVar1 < 0x14) {
        *pbVar5 = bVar1 + 1;
      }
      else {
        fVar13 = DAT_00832b74;
        if (fVar11 * DAT_00832b74 <= fVar12) {
          fVar13 = (fVar11 - fVar12) / fVar11;
        }
        *pfVar3 = fVar13;
      }
    }
  }
  return;
}



//#### 00832c10

void FUN_00832c10(undefined4 *param_1,int param_2)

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
  
  fVar3 = DAT_00832d1c;
  pcVar2 = DAT_00832d14;
  cVar1 = *DAT_00832d14;
  if (cVar1 == '\x01') {
    FUN_00832be0(7);
    *DAT_00832d18 = 0;
    if (pcVar2[0x10] == '\x02') {
      pcVar2[0x10] = '\x01';
    }
    if (pcVar2[0x63c] == '\x02') {
      pcVar2[0x63c] = '\x01';
    }
    if (pcVar2[0x694] == '\x02') {
      pcVar2[0x694] = '\x01';
    }
    if (pcVar2[0x6e0] == '\x02') {
      pcVar2[0x6e0] = '\x01';
    }
    if (pcVar2[0x764] == '\x02') {
      pcVar2[0x764] = '\x01';
    }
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
      uVar7 = FUN_00832b80(*puVar4);
      *extraout_r1 = uVar7;
      puVar4 = extraout_r1 + 1;
      iVar6 = extraout_r2 + 1;
    }
    FUN_008328f0(param_1,param_2,DAT_00832d20);
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      uVar7 = VectorFloatToSignedFixed(*param_1,0x20,0x1f);
      *param_1 = uVar7;
      param_1 = param_1 + 1;
    }
  }
  else if (cVar1 == '\x03') {
    FUN_00c13d7c(DAT_00832d14 + 4);
    FUN_00832be0(8);
    *pcVar2 = '\x04';
    for (iVar6 = 0; iVar6 < param_2; iVar6 = iVar6 + 1) {
      param_1[iVar6] = 0;
    }
  }
  return;
}



//#### 00833130

void FUN_00833130(float *param_1,int param_2,char *param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_008331cc;
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
      iVar3 = FUN_00068c24(DAT_00c13c80,0,0x1000,DAT_00c13c80,param_4);
      *DAT_00c13c84 = iVar3 + 0x800;
      return;
    }
    FUN_00068bc0(*DAT_008331cc,param_1,param_2 * 4);
    *piVar1 = *piVar1 + param_2 * 4;
    for (iVar3 = 0; iVar2 = *piVar1, iVar3 < param_2; iVar3 = iVar3 + 8) {
      FUN_0080a66a(param_1 + (param_2 - iVar3),param_3 + 8,iVar3 * -4 + iVar2,0x200);
    }
    if (iVar2 == DAT_008331d0) {
      *piVar1 = iVar2 + -0x800;
      FUN_00068bc0(iVar2 + -0x1000,iVar2 + -0x800,0x800);
    }
    for (iVar3 = 0; iVar3 < param_2; iVar3 = iVar3 + 1) {
      *param_1 = (1.0 - *(float *)(param_3 + 4)) * *param_1;
      param_1 = param_1 + 1;
    }
  }
  return;
}



//#### 00833864

void FUN_00833864(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte *pbVar1;
  undefined4 uVar2;
  
  pbVar1 = DAT_00833898;
  if (*param_3 == '\0') {
    return;
  }
  if ((*param_3 == '\x01') || ((uint)*DAT_00833898 != (uint)(byte)param_3[1])) {
    *param_3 = '\x02';
    *pbVar1 = param_3[1];
    uVar2 = DAT_00c13cb0;
    *DAT_00c13cac = 0;
    FUN_00068c24(uVar2,0,0xe10);
    FUN_00068c24(DAT_00c13cb4,0,0x30);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00833890. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(DAT_0083389c + (uint)*DAT_00833898 * 4))();
  return;
}



//#### 00833938

void FUN_00833938(int param_1,int param_2,char *param_3)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  short sVar6;
  int iVar7;
  float *pfVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  uint uVar13;
  undefined4 unaff_r7;
  short *psVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined4 unaff_lr;
  undefined4 uVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  int local_44;
  
  FUN_008355d0(param_1,DAT_00833b50,param_2,DAT_00833b4c);
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
      iVar17 = DAT_00c13d60;
      iVar2 = DAT_00c13d5c;
      uVar18 = 2;
      iVar11 = 0;
      iVar7 = 0;
      psVar14 = (short *)(param_3 + 0x16);
      do {
        *(int *)(iVar17 + iVar11 * 4) = iVar2 + iVar7 * 2;
        piVar3 = DAT_00c13d64;
        iVar15 = iVar7 + *psVar14;
        sVar6 = (short)iVar15;
        iVar7 = (int)sVar6;
        if (0x2c00 < iVar7) {
          return;
        }
        iVar11 = iVar11 + 1;
        psVar14 = psVar14 + 1;
      } while (iVar11 != 6);
      if (iVar15 * -0x80000000 < 0) {
        iVar7 = (int)(short)(sVar6 + 1);
      }
      *DAT_00c13d64 = iVar2 + iVar7 * 2;
      sVar6 = (short)iVar7 + *(short *)(param_3 + 0x22) * 2;
      piVar3[1] = iVar2 + sVar6 * 2;
      sVar6 = sVar6 + *(short *)(param_3 + 0x24) * 2;
      if (sVar6 < 0x2c01) {
        *DAT_00c13d68 = iVar2 + sVar6 * 2;
        if ((short)(sVar6 + *(short *)(param_3 + 0x26)) < 0x2c01) {
          FUN_00068c24(DAT_00c13d6c,0,0x18,(int)(short)(sVar6 + *(short *)(param_3 + 0x26)),2,
                       unaff_r4,unaff_r5,unaff_r6,unaff_r7,unaff_lr);
          FUN_00068c24(DAT_00c13d5c,0,0x5800);
          uVar5 = DAT_00c13d74;
          puVar4 = DAT_00c13d70;
          *DAT_00c13d70 = 0;
          puVar4[1] = 0;
          puVar4[2] = 0;
          *DAT_00c13d78 = 0;
          FUN_00068c24(uVar5,0,0x30,uVar18);
          return;
        }
      }
      return;
    }
    for (uVar9 = 0; psVar14 = DAT_00833b60, uVar10 = uVar9 & 0xffff, (int)uVar10 < param_2 >> 1;
        uVar9 = uVar9 + 1) {
      if (*(short *)(param_3 + 0x26) == 0) {
        local_44 = VectorFloatToSignedFixed(*(float *)(uVar10 * 4 + param_1) * 0.25,0x20,0xf);
      }
      else {
        sVar6 = *DAT_00833b60;
        local_44 = (int)*(short *)(*DAT_00833b64 + sVar6 * 2);
        uVar18 = VectorFloatToSignedFixed(*(float *)(uVar10 * 4 + DAT_00833b50) * 0.25,0x20,0xf);
        *(short *)(*DAT_00833b64 + sVar6 * 2) = (short)uVar18;
        sVar1 = *(short *)(param_3 + 0x26);
        *psVar14 = sVar6 + 1;
        if (sVar1 <= (short)(sVar6 + 1)) {
          *psVar14 = 0;
        }
      }
      iVar2 = DAT_00833b70;
      psVar14 = (short *)(param_3 + 0x16);
      uVar13 = 0;
      iVar17 = local_44;
      do {
        if (*psVar14 != 0) {
          sVar6 = psVar14[-6];
          iVar11 = *(int *)(DAT_00833b54 + uVar13 * 4);
          sVar1 = *(short *)(iVar11 + *(short *)(iVar2 + uVar13 * 2) * 2);
          iVar16 = (int)sVar1;
          iVar17 = iVar17 + ((int)(short)param_3[1] * (int)sVar1 >> 7);
          uVar12 = uVar13 & 0xff;
          iVar7 = FUN_008338a0(iVar16,(int)param_3[uVar13 + 3],uVar12);
          iVar15 = uVar13 * 2;
          if (local_44 + (sVar6 * iVar7 >> 0xe) < 0x8000) {
            sVar6 = psVar14[-6];
            iVar7 = FUN_008338a0(iVar16,(int)param_3[uVar13 + 3],uVar12);
            if (local_44 + (sVar6 * iVar7 >> 0xe) < -0x8000) {
              sVar6 = (short)DAT_00833b68;
            }
            else {
              sVar6 = psVar14[-6];
              iVar7 = FUN_008338a0(iVar16,(int)param_3[uVar13 + 3],uVar12);
              sVar6 = (short)local_44 + (short)(sVar6 * iVar7 >> 0xe);
            }
          }
          else {
            sVar6 = 0x7fff;
          }
          *(short *)(iVar11 + *(short *)(iVar15 + iVar2) * 2) = sVar6;
          sVar6 = *(short *)(iVar15 + iVar2) + 1;
          *(short *)(iVar15 + iVar2) = sVar6;
          if (*psVar14 <= sVar6) {
            *(undefined2 *)(iVar15 + iVar2) = 0;
          }
        }
        uVar13 = uVar13 + 1;
        psVar14 = psVar14 + 1;
      } while (uVar13 != 6);
      if (iVar17 < 0x8000) {
        if (iVar17 < -0x8000) {
          uVar18 = 0xbf800000;
        }
        else {
          uVar18 = VectorSignedFixedToFloat(iVar17,0x20,0xf);
        }
      }
      else {
        uVar18 = DAT_00833b6c;
      }
      FUN_008338c4(uVar18,param_3);
      fVar19 = (float)FUN_0080a59c(param_3 + 0x30,DAT_00833b58,3);
      pfVar8 = (float *)(param_1 + uVar10 * 8);
      fVar20 = *pfVar8;
      fVar21 = *DAT_00833b5c;
      *DAT_00833b5c = fVar19;
      *pfVar8 = (fVar19 + fVar21) * 0.5 * *(float *)(param_3 + 0x2c) +
                fVar20 * *(float *)(param_3 + 0x28);
      pfVar8 = (float *)(uVar10 * 8 + 4 + param_1);
      *pfVar8 = fVar19 * *(float *)(param_3 + 0x2c) + *pfVar8 * *(float *)(param_3 + 0x28);
    }
  }
  return;
}



//#### 00c49fbc

undefined4 FUN_00c49fbc(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 in_r3;
  undefined4 *puVar7;
  
  FUN_00068c24(DAT_00c4a008,0xff,0x14,in_r3,in_r3);
  FUN_00068912(DAT_00c4a00c);
  FUN_00068912(DAT_00c4a010);
  FUN_00068912(DAT_00c4a014);
  FUN_00068912(DAT_00c4a018);
  FUN_00068912(DAT_00c4a01c);
  FUN_00068912(DAT_00c4a020);
  FUN_00000e94(0x1a);
  uVar4 = FUN_00068bc0(DAT_00c4a024,DAT_00c4a028,0x48);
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



//#### 00c262da

undefined4 FUN_00c262da(undefined4 param_1,int param_2,undefined4 param_3,int *param_4)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  if (param_2 == 0) {
    switch(param_3) {
    case 0:
      uVar5 = FUN_00806138(6);
      uVar5 = uVar5 & 0xff | 1;
      break;
    case 1:
      uVar5 = FUN_00806138(6);
      uVar5 = uVar5 & 0xfe;
      break;
    case 2:
      uVar4 = 7;
      uVar5 = (*param_4 - 600U) / 0x14 & 0xff;
      goto LAB_00c2629c;
    case 3:
      sVar3 = FUN_00806138(7);
      *param_4 = sVar3 * 0x14 + 600;
      return 0;
    default:
      return 1;
    }
    uVar4 = 6;
LAB_00c2629c:
    FUN_008060bc(uVar4,uVar5);
    return 0;
  }
  if (3 < param_2 - 1U) {
    return 1;
  }
  switch(param_3) {
  case 0:
    bVar1 = FUN_00806138(0x2c);
    bVar1 = (byte)(1 << (param_2 - 1U & 0xff)) | bVar1;
    break;
  case 1:
    bVar1 = FUN_00806138(0x2c);
    bVar1 = bVar1 & ~(byte)(1 << (param_2 - 1U & 0xff));
    break;
  case 2:
    switch(param_2) {
    case 1:
      uVar5 = FUN_00806138(0xd);
      uVar5 = uVar5 & 0xe0 | (*param_4 - 0x4b0U) / 100 & 0x1f;
      uVar4 = 0xd;
      goto LAB_00c2617a;
    case 2:
      uVar5 = FUN_00806138(0xe);
      uVar5 = uVar5 & 0xf8;
      uVar7 = (*param_4 - 0xa8cU) / 100 & 7;
      break;
    case 3:
      uVar5 = FUN_00806138(0xe);
      uVar7 = ((*param_4 - 0xa8cU) / 100 & 7) << 4;
      uVar5 = uVar5 & 0x8f;
      break;
    case 4:
      uVar5 = FUN_00806138(0xf);
      uVar5 = uVar5 & 0xf8 | (*param_4 - 800U) / 100 & 7;
      uVar4 = 0xf;
      goto LAB_00c2617a;
    default:
      goto LAB_00c26180;
    }
    uVar5 = uVar5 | uVar7;
    uVar4 = 0xe;
    goto LAB_00c2617a;
  case 3:
    switch(param_2) {
    case 1:
      uVar2 = FUN_00806138(0xd);
      uVar2 = uVar2 & 0x1f;
      iVar6 = 0x4b0;
      goto LAB_00c26240;
    case 2:
      uVar2 = FUN_00806138(0xe);
      uVar2 = uVar2 & 7;
      break;
    case 3:
      uVar5 = FUN_00806138(0xe);
      uVar2 = (ushort)((uVar5 & 0x7f) >> 4);
      break;
    case 4:
      uVar2 = FUN_00806138(0xf);
      uVar2 = uVar2 & 7;
      iVar6 = 800;
      goto LAB_00c26240;
    default:
      goto LAB_00c26180;
    }
    iVar6 = 0xa8c;
LAB_00c26240:
    *param_4 = (short)uVar2 * 100 + iVar6;
    return 0;
  default:
LAB_00c26180:
    return 1;
  }
  uVar5 = (uint)bVar1;
  uVar4 = 0x2c;
LAB_00c2617a:
  FUN_008060bc(uVar4,uVar5);
  return 0;
}



//#### 00c47a16

undefined4 FUN_00c47a16(int *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  *DAT_00c47b34 = 1;
  *(uint *)(DAT_00c47b38 + 0x80) = *(uint *)(DAT_00c47b38 + 0x80) & 0x7fffffff;
  FUN_0000f22e(10);
  *(undefined4 *)(*param_1 + 0x80) = 0;
  uVar1 = FUN_00806138(0x30);
  *(undefined1 *)(param_1 + 3) = uVar1;
  uVar1 = FUN_00806138(0x31);
  *(undefined1 *)((int)param_1 + 0xd) = uVar1;
  FUN_008060bc(0x30,(char)param_1[3]);
  FUN_008060bc(0x31,*(undefined1 *)((int)param_1 + 0xd));
  iVar5 = FUN_00806138(0x27);
  if ((((int)((uint)*(byte *)(param_1 + 3) << 0x1c) < 0) || (iVar5 << 0x1f < 0)) ||
     (uVar7 = FUN_00806138(0x40), (uVar7 & 0x40) != 0)) {
    uVar6 = 1;
  }
  else {
    uVar6 = 0;
  }
  FUN_00c2691e(param_1,uVar6);
  FUN_00068912(DAT_00c47b3c);
  FUN_000689aa(0x21000,DAT_00c47b40);
  FUN_008060bc(0x2f,0);
  bVar2 = FUN_00806138(0x11);
  bVar3 = FUN_00806788();
  if ((int)((uint)bVar2 << 0x18) < 0) {
    bVar2 = bVar2 & 0x3f;
    bVar4 = bVar3 & 0xf;
    if ((bVar3 & 0x10) == 0) {
      bVar2 = bVar2 + bVar4;
      if (0x3e < bVar2) {
        bVar2 = 0x3f;
      }
    }
    else if (bVar4 <= bVar2) {
      bVar2 = bVar2 - bVar4;
    }
    FUN_008060bc(0x11,bVar2);
  }
  iVar5 = *param_1;
  *(uint *)(iVar5 + 0xac) = (uint)*(ushort *)((int)param_1 + 6);
  if ((char)param_1[1] == '\0') {
    uVar7 = *(uint *)(iVar5 + 0xa4) & 0xfffffffd;
  }
  else {
    uVar7 = *(uint *)(iVar5 + 0xa4) | 2;
  }
  *(uint *)(iVar5 + 0xa4) = uVar7;
  if (*(char *)((int)param_1 + 5) == '\0') {
    uVar7 = *(uint *)(iVar5 + 0xa4) & 0xfffffffe;
  }
  else {
    uVar7 = *(uint *)(iVar5 + 0xa4) | 1;
  }
  *(uint *)(iVar5 + 0xa4) = uVar7;
  *(undefined4 *)(iVar5 + 0xbc) = 0x8020;
  FUN_00c483a8(1,0,0x3ff,0,1);
  FUN_00c483c0();
  return 0;
}



//#### 00c47f1c

void FUN_00c47f1c(uint param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined1 local_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  uint local_1c [2];
  
  puVar1 = DAT_00c47fd0;
  local_28 = (undefined1)param_1;
  *DAT_00c47fd0 = DAT_00c47fd4;
  *(undefined2 *)((int)puVar1 + 6) = 0x30;
  *(undefined2 *)(puVar1 + 2) = 700;
  if ((param_1 & 0xff) != 0) {
    local_28 = 1;
  }
  *(undefined1 *)((int)puVar1 + 5) = local_28;
  uStack_26 = (undefined1)(param_1 >> 0x10);
  *(undefined1 *)((int)puVar1 + 0x12) = uStack_26;
  *(undefined1 *)(puVar1 + 1) = 1;
  *(undefined1 *)((int)puVar1 + 0xb) = 2;
  *(undefined1 *)((int)puVar1 + 10) = 2;
  FUN_00c47a16(puVar1);
  FUN_00c47e82(2,1);
  uStack_27 = (undefined1)(param_1 >> 8);
  FUN_00c47e64(uStack_27);
  uVar3 = FUN_00806138(0);
  *(char *)(puVar1 + 4) = (char)((uVar3 & 7) >> 2);
  uVar2 = FUN_00806138(0x27);
  *(undefined1 *)((int)puVar1 + 0x11) = uVar2;
  if ((param_1 & 0xff) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = 4;
  }
  FUN_00c262da(puVar1,uVar4,1,local_1c);
  local_1c[0] = param_2 & 0xffff;
  FUN_00c262da(DAT_00c47fd0,2,2,local_1c);
  FUN_00c262da(DAT_00c47fd0,2,0,local_1c);
  local_1c[0] = param_2 >> 0x10;
  FUN_00c262da(DAT_00c47fd0,3,2,local_1c);
  FUN_00c262da(DAT_00c47fd0,3,0,local_1c);
  return;
}



//#### 00c2a418

void FUN_00c2a418(void)

{
  int *piVar1;
  int iVar2;
  
  FUN_0080b930(0);
  iVar2 = FUN_00c263a0();
  if (iVar2 != 0) {
    FUN_00c263dc(1);
  }
  FUN_00c4d3e8();
  thunk_FUN_0080b978();
  FUN_008042b0(0x21800,0);
  FUN_008042b0(&DAT_00022000,0);
  FUN_008042ce(0x21800,0x80);
  FUN_008042ce(&DAT_00022000,0x80);
  FUN_0000a37c();
  FUN_00c2608c();
  FUN_008041dc();
  FUN_00c26380();
  FUN_0000f22e(0);
  FUN_00c483a8(60000,4,0x3ff,0,0);
  FUN_00c2a10c(1);
  *DAT_00c4a5c0 = *DAT_00c4a5c0 & 0xfffffffc;
  disableIRQinterrupts();
  iVar2 = FUN_00c4a4d4();
  if (iVar2 != 0) {
    return;
  }
  FUN_00001474(3,10);
  FUN_0000f204(5);
  FUN_008047e0(1);
  FUN_00804818(1);
  FUN_000012f4(6,1);
  FUN_0000f204(5);
  FUN_000011a0(8);
  FUN_000011a0(9);
  piVar1 = DAT_00c4a5c4;
  FUN_0000f204(5);
  FUN_000011a0(2);
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x60) = 1;
  *(uint *)(iVar2 + 0xd8) = *(uint *)(iVar2 + 0xd8) & 0xfffffff9;
  FUN_00c47e64(0);
  FUN_00c47770(piVar1,0);
  FUN_008041dc();
  FUN_008041b0();
  FUN_00c483c0();
  do {
    WaitForInterrupt();
  } while( true );
}


