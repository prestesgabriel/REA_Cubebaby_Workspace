
//#### 00c26396

undefined1 FUN_00c26396(undefined4 param_1,int param_2,undefined4 param_3,uint *param_4)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  
  if (param_2 == 0) {
    switch(param_3) {
    case 0:
      uVar6 = FUN_00806144(6);
      uVar6 = uVar6 & 0xff | 1;
      break;
    case 1:
      uVar6 = FUN_00806144(6);
      uVar6 = uVar6 & 0xfe;
      break;
    case 2:
      uVar4 = 7;
      uVar6 = (*param_4 - 600) / 0x14 & 0xff;
      goto LAB_00c26358;
    case 3:
      sVar3 = FUN_00806144(7);
      *param_4 = sVar3 * 0x14 + 600;
      return 0;
    default:
      return 1;
    }
    uVar4 = 6;
LAB_00c26358:
    FUN_008060c8(uVar4,uVar6);
    return 0;
  }
  if (3 < param_2 - 1U) {
    return 1;
  }
  switch(param_3) {
  case 0:
    bVar1 = FUN_00806144(0x2c);
    bVar1 = (byte)(1 << (param_2 - 1U & 0xff)) | bVar1;
    break;
  case 1:
    bVar1 = FUN_00806144(0x2c);
    bVar1 = bVar1 & ~(byte)(1 << (param_2 - 1U & 0xff));
    break;
  case 2:
    switch(param_2) {
    case 1:
      uVar6 = FUN_00806144(0xd);
      uVar6 = uVar6 & 0xe0 | (*param_4 - 0x4b0) / 100 & 0x1f;
      uVar4 = 0xd;
      goto LAB_00c26186;
    case 2:
      uVar6 = FUN_00806144(0xe);
      uVar6 = uVar6 & 0xf8;
      uVar5 = (*param_4 - 0xa8c) / 100 & 7;
      break;
    case 3:
      if (*DAT_00c26330 != '\0') {
        *DAT_00c26334 = (ushort)*param_4;
        uVar6 = FUN_00806144(3);
        uVar5 = *param_4;
        uVar6 = uVar6 & 0x5d;
        if (uVar5 == 0xb54) {
          uVar6 = uVar6 | 0x22;
        }
        else if (uVar5 < 0xb55) {
          if (uVar5 == 0xa8c) {
            uVar6 = uVar6 | 2;
          }
          else if (uVar5 == 0xaf0) {
            uVar6 = uVar6 | 0x20;
          }
        }
        else if (uVar5 == 0xc80) {
          uVar6 = uVar6 | 0x82;
        }
        else if (uVar5 == 0xce4) {
          uVar6 = uVar6 | 0xa0;
        }
        else if (uVar5 == 3000) {
          uVar6 = uVar6 | 0x80;
        }
        uVar4 = 3;
        goto LAB_00c26186;
      }
      uVar6 = FUN_00806144(0xe);
      uVar5 = ((*param_4 - 0xa8c) / 100 & 7) << 4;
      uVar6 = uVar6 & 0x8f;
      break;
    case 4:
      uVar6 = FUN_00806144(0xf);
      if (*DAT_00c26330 == '\0') {
        uVar5 = *param_4 - 800;
        uVar8 = 100;
      }
      else {
        uVar5 = *param_4 - 0x3b6;
        uVar8 = 0x32;
      }
      uVar6 = uVar5 / uVar8 & 7 | uVar6 & 0xf8;
      uVar4 = 0xf;
      goto LAB_00c26186;
    default:
      goto LAB_00c2618c;
    }
    uVar6 = uVar6 | uVar5;
    uVar4 = 0xe;
    goto LAB_00c26186;
  case 3:
    switch(param_2) {
    case 1:
      uVar2 = FUN_00806144(0xd);
      uVar2 = uVar2 & 0x1f;
      iVar7 = 0x4b0;
      goto LAB_00c262cc;
    case 2:
      uVar2 = FUN_00806144(0xe);
      uVar2 = uVar2 & 7;
      break;
    case 3:
      if (*DAT_00c26330 != '\0') {
        *param_4 = (uint)*DAT_00c26334;
        return 0;
      }
      uVar6 = FUN_00806144(0xe);
      uVar2 = (ushort)((uVar6 & 0x7f) >> 4);
      break;
    case 4:
      uVar2 = FUN_00806144(0xf);
      if (*DAT_00c26330 == '\0') {
        *param_4 = (short)(uVar2 & 7) * 100 + 800;
        return 0;
      }
      uVar6 = (short)(uVar2 & 7) * 0x32 + 0x3b6;
      goto LAB_00c262d0;
    default:
      goto LAB_00c2618c;
    }
    iVar7 = 0xa8c;
LAB_00c262cc:
    uVar6 = (short)uVar2 * 100 + iVar7;
LAB_00c262d0:
    *param_4 = uVar6;
    return 0;
  default:
LAB_00c2618c:
    return 1;
  }
  uVar6 = (uint)bVar1;
  uVar4 = 0x2c;
LAB_00c26186:
  FUN_008060c8(uVar4,uVar6);
  return 0;
}



//#### 00c26560

void FUN_00c26560(byte param_1,uint param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = FUN_00806080();
  if (iVar1 == 0) {
    if ((param_1 & 4) != 0) {
      FUN_00804444(DAT_00c266b8);
    }
    if ((param_1 & 1) != 0) {
      FUN_00804444(DAT_00c266bc);
    }
    if ((param_1 & 2) != 0) {
      FUN_00804444(DAT_00c266c0);
    }
    if ((param_1 & 8) != 0) {
      FUN_00804444(DAT_00c266c4);
    }
    if ((param_1 & 0x10) != 0) {
      FUN_00804444(DAT_00c266c8);
    }
    if ((int)(param_2 << 0x1f) < 0) {
      FUN_00804444(DAT_00c266cc);
    }
    if ((param_1 & 0x40) != 0) {
      FUN_00804444(DAT_00c266d0);
    }
    if ((char)param_1 < '\0') {
      FUN_00804444(DAT_00c266d4);
    }
    if ((param_1 & 0x20) != 0) {
      FUN_00c2649c(0x20,0);
      FUN_00804444(DAT_00c266d8);
    }
    if ((int)(param_2 << 0x1e) < 0) {
      FUN_00804444(DAT_00c266dc);
    }
    param_2 = param_2 & 4;
  }
  else {
    if ((int)(param_2 << 0x19) < 0) {
      FUN_00804444(DAT_00c266b8);
    }
    if ((int)(param_2 << 0x1b) < 0) {
      FUN_00804444(DAT_00c266bc);
    }
    if ((int)(param_2 << 0x1a) < 0) {
      FUN_00804444(DAT_00c266c0);
    }
    if ((char)param_1 < '\0') {
      FUN_008044be(DAT_00c266e4);
      FUN_00804444(DAT_00c266e4);
    }
    if ((param_1 & 0x40) != 0) {
      FUN_008044be(DAT_00c266e8);
      FUN_00804444(DAT_00c266e8);
    }
    if ((param_1 & 8) != 0) {
      FUN_008044be(DAT_00c266c4);
      FUN_00804444(DAT_00c266c4);
    }
    if ((param_1 & 0x10) != 0) {
      FUN_008044be(DAT_00c266c8);
      FUN_00804444(DAT_00c266c8);
    }
    if ((int)(param_3 << 0x1f) < 0) {
      FUN_00804444(DAT_00c266cc);
    }
    if ((int)(param_3 << 0x1d) < 0) {
      FUN_00804444(DAT_00c266d0);
    }
    if ((int)(param_3 << 0x1c) < 0) {
      FUN_00804444(DAT_00c266d4);
    }
    if ((param_1 & 0x20) != 0) {
      FUN_00c2649c(0x20,0);
      FUN_00804444(DAT_00c266d8);
    }
    if ((param_1 & 2) != 0) {
      FUN_00804444(DAT_00c266dc);
    }
    param_2 = param_3 & 2;
  }
  if (param_2 == 0) {
    return;
  }
  FUN_00804444(DAT_00c266e0);
  return;
}



//#### 00c26d24

undefined4 FUN_00c26d24(char *param_1)

{
  char *pcVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  
  pcVar1 = DAT_00c26cc0;
  if (*DAT_00c26cc0 == '\x01') {
    bVar2 = thunk_FUN_00806144(0x16);
    if ((bVar2 & 0x80) == 0) {
      uVar8 = *(int *)(param_1 + 0x10) - 0x9c4;
      uVar7 = 5000;
    }
    else {
      uVar8 = *(int *)(param_1 + 0x10) - 4000;
      uVar7 = 8000;
    }
    bVar2 = bVar2 & 0xc0 | 0x40 | (byte)(uVar8 / uVar7);
  }
  else {
    bVar2 = (byte)((*(int *)(param_1 + 0x10) - 25000U) / 25000);
  }
  FUN_008060c8(0x16,bVar2);
  uVar8 = *(uint *)(param_1 + 0x18);
  if (uVar8 == 0x109a) {
    uVar8 = 0x20;
  }
  else if (uVar8 < 0x109b) {
    if (uVar8 != 4000) {
      return 1;
    }
    uVar8 = 0;
  }
  else if (uVar8 == 0x11f8) {
    uVar8 = 0x40;
  }
  else {
    if (uVar8 != 0x12c0) {
      return 1;
    }
    uVar8 = 0x60;
  }
  uVar7 = ((*(int *)(param_1 + 8) - 0xc1cU) / 100 & 0x1f) << 3;
  if (*pcVar1 == '\0') {
    uVar8 = uVar8 | uVar7 | ((*(int *)(param_1 + 0xc) - 0xfU) / 0xf & 0x7f) << 1;
  }
  else {
    uVar8 = ((byte)param_1[7] & 3) << 1 | uVar7 | uVar8;
  }
  FUN_008060c8(0x14,uVar8);
  if (*pcVar1 == '\x01') {
    thunk_FUN_008060c8(0x15,(*(int *)(param_1 + 0xc) - 2U & 0xff) >> 1 | 0x80);
  }
  bVar2 = FUN_00806144(0x13);
  if (param_1[4] == '\x01') {
    bVar2 = bVar2 | 8;
  }
  else if (param_1[4] == '\0') {
    bVar2 = bVar2 & 0xf7;
  }
  FUN_008060c8(0x13,(param_1[6] & 3U) << 4 | bVar2 & 0xf | param_1[5] << 6);
  if (*pcVar1 == '\0') {
    bVar2 = thunk_FUN_00806144(0x15);
    thunk_FUN_008060c8(0x15,bVar2 & 0xfc | param_1[7] & 3U);
  }
  bVar2 = FUN_00806144(0x17);
  cVar4 = *param_1;
  if (*pcVar1 == '\0') {
    if (cVar4 == '\x01') {
      bVar2 = bVar2 | 2;
    }
    else if (cVar4 == '\0') {
      bVar2 = bVar2 & 0xfd;
    }
    cVar3 = FUN_00000e64(*(uint *)(param_1 + 0x14) >> 4);
    cVar4 = param_1[1];
    bVar2 = cVar3 << 6 | bVar2 & 0x3f;
    if (cVar4 == '\x01') {
      bVar2 = bVar2 | 4;
      goto LAB_00c26bee;
    }
  }
  else if (cVar4 == '\x01') {
    bVar2 = bVar2 | 4;
    goto LAB_00c26bee;
  }
  if (cVar4 == '\0') {
    bVar2 = bVar2 & 0xfb;
  }
LAB_00c26bee:
  if (param_1[2] == '\x01') {
    bVar2 = bVar2 | 0x10;
  }
  else if (param_1[2] == '\0') {
    bVar2 = bVar2 & 0xef;
  }
  if (param_1[3] == '\x01') {
    bVar2 = bVar2 | 1;
  }
  else if (param_1[3] == '\0') {
    bVar2 = bVar2 & 0xfe;
  }
  FUN_008060c8(0x17,bVar2);
  if (*pcVar1 == '\x01') {
    bVar2 = thunk_FUN_00806144(0x1c);
    cVar4 = FUN_00000e64(*(undefined4 *)(param_1 + 0x14));
    thunk_FUN_008060c8(0x1c,bVar2 & 0x1f | cVar4 << 5);
    bVar2 = thunk_FUN_00806144(0x47);
    if (param_1[1] == '\x01') {
      bVar2 = bVar2 | 1;
    }
    else if (param_1[1] == '\0') {
      bVar2 = bVar2 & 0xfe;
    }
    uVar8 = (uint)bVar2;
    uVar5 = 0x47;
  }
  else {
    if (*(int *)(param_1 + 0x1c) == 0) {
      return 0;
    }
    iVar6 = thunk_FUN_00806144(0x12);
    uVar8 = *(int *)(param_1 + 0x1c) + iVar6 & 0x3f;
    uVar5 = 0x12;
  }
  thunk_FUN_008060c8(uVar5,uVar8);
  return 0;
}



//#### 00c47ee2

undefined4 FUN_00c47ee2(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = DAT_00c48018;
  *DAT_00c48014 = 1;
  *(uint *)(iVar5 + 0x80) = *(uint *)(iVar5 + 0x80) & 0x7fffffff;
  FUN_0000f22e(10);
  *(undefined4 *)(*param_1 + 0x80) = 0;
  FUN_00c485f4(1,0,0x3ff,0,1,param_2,param_3);
  FUN_00c4860c();
  uVar2 = FUN_00806144(0x30);
  *(undefined1 *)(param_1 + 3) = uVar2;
  uVar2 = FUN_00806144(0x31);
  *(undefined1 *)((int)param_1 + 0xd) = uVar2;
  FUN_008060c8(0x30,(char)param_1[3]);
  FUN_008060c8(0x31,*(undefined1 *)((int)param_1 + 0xd));
  uVar2 = thunk_FUN_00806144(0x27);
  *(undefined1 *)((int)param_1 + 0x15) = uVar2;
  uVar3 = thunk_FUN_00806144(0x29);
  *(char *)((int)param_1 + 0x17) = (char)uVar3;
  thunk_FUN_008060c8(0x29,uVar3);
  if (*DAT_00c4801c == '\x01') {
    uVar3 = thunk_FUN_00806144(0x4a);
    *(char *)((int)param_1 + 0xe) = (char)uVar3;
    thunk_FUN_008060c8(0x4a,uVar3);
    uVar2 = thunk_FUN_00806144(0x28);
    *(undefined1 *)((int)param_1 + 0x16) = uVar2;
    thunk_FUN_008060c8(4,0xb1);
    FUN_00c264c4(*(undefined1 *)((int)param_1 + 0x13));
  }
  if ((-1 < (int)((uint)*(byte *)(param_1 + 3) << 0x1c)) &&
     (-1 < (int)((uint)*(byte *)((int)param_1 + 0x15) << 0x1f))) {
    uVar4 = FUN_00806144(0x40);
    if ((uVar4 & 0x40) == 0) {
      uVar3 = 0;
      goto LAB_00c47f88;
    }
  }
  uVar3 = 1;
LAB_00c47f88:
  puVar1 = DAT_00c48020;
  FUN_00c26cc4(param_1,uVar3);
  *puVar1 = DAT_00c48024;
  uVar3 = DAT_00c4802c;
  *DAT_00c48028 = 3;
  FUN_00068912(uVar3);
  FUN_000689aa(0x21000,*puVar1);
  FUN_008060c8(0x2f,0);
  FUN_00c4a47c();
  iVar5 = *param_1;
  *(uint *)(iVar5 + 0xac) = (uint)*(ushort *)((int)param_1 + 6);
  if ((char)param_1[1] == '\0') {
    uVar4 = *(uint *)(iVar5 + 0xa4) & 0xfffffffd;
  }
  else {
    uVar4 = *(uint *)(iVar5 + 0xa4) | 2;
  }
  *(uint *)(iVar5 + 0xa4) = uVar4;
  if (*(char *)((int)param_1 + 5) == '\0') {
    uVar4 = *(uint *)(iVar5 + 0xa4) & 0xfffffffe;
  }
  else {
    uVar4 = *(uint *)(iVar5 + 0xa4) | 1;
  }
  *(uint *)(iVar5 + 0xa4) = uVar4;
  *(undefined4 *)(iVar5 + 0xbc) = 0x8020;
  return 0;
}



//#### 00c48124

void FUN_00c48124(uint param_1,uint param_2,uint param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined1 local_24;
  undefined1 uStack_23;
  undefined1 uStack_22;
  undefined1 local_1a;
  undefined1 local_19;
  uint local_14;
  
  puVar1 = DAT_00c481f0;
  local_24 = (undefined1)param_1;
  *DAT_00c481f0 = DAT_00c481f4;
  local_1a = (undefined1)(param_3 >> 0x10);
  *(undefined2 *)((int)puVar1 + 6) = 0x30;
  if ((param_1 & 0xff) == 0) {
    *(undefined2 *)(puVar1 + 2) = 0x3b6;
    *(undefined1 *)((int)puVar1 + 5) = local_24;
  }
  else {
    *(undefined2 *)(puVar1 + 2) = 700;
    *(undefined1 *)((int)puVar1 + 5) = 1;
  }
  *(undefined1 *)(puVar1 + 1) = 1;
  *(undefined1 *)((int)puVar1 + 0xb) = 2;
  *(undefined1 *)((int)puVar1 + 10) = 2;
  uStack_22 = (undefined1)(param_1 >> 0x10);
  *(undefined1 *)(puVar1 + 6) = uStack_22;
  iVar3 = FUN_00806080();
  if (iVar3 == 0) {
    uVar4 = FUN_00806144();
    *(char *)((int)puVar1 + 0x12) = (char)((uVar4 & 7) >> 2);
    FUN_00c264c4(local_1a);
  }
  else {
    *(undefined1 *)((int)puVar1 + 0x13) = local_1a;
    *(undefined1 *)((int)puVar1 + 0x12) = local_1a;
  }
  puVar2 = DAT_00c481f0;
  local_19 = (undefined1)(param_3 >> 0x18);
  *(undefined1 *)(puVar1 + 5) = local_19;
  *(undefined1 *)((int)puVar1 + 0x1a) = local_24;
  FUN_00c47ee2(puVar2);
  uStack_23 = (undefined1)(param_1 >> 8);
  FUN_00c48030(uStack_23);
  if ((param_1 & 0xff) == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = 4;
  }
  FUN_00c26396(DAT_00c481f0,uVar5,1,&local_14);
  local_14 = param_2 >> 0x10;
  FUN_00c26396(DAT_00c481f0,2,2,&local_14);
  FUN_00c26396(DAT_00c481f0,2,0,&local_14);
  local_14 = param_3 & 0xffff;
  FUN_00c26396(DAT_00c481f0,3,2,&local_14);
  FUN_00c26396(DAT_00c481f0,3,0,&local_14);
  return;
}



//#### 00c2a418

void FUN_00c2a418(void)

{
  int *piVar1;
  int iVar2;
  
  FUN_0080b97c(0);
  iVar2 = FUN_00c264b8();
  if (iVar2 != 0) {
    FUN_00c26508(1);
  }
  FUN_00c4d67c();
  thunk_FUN_0080b9c4();
  FUN_008042b0(0x21800,0);
  FUN_008042b0(&DAT_00022000,0);
  FUN_008042ce(0x21800,0x80);
  FUN_008042ce(&DAT_00022000,0x80);
  FUN_0000a37c();
  FUN_00c2608c();
  FUN_008041dc();
  FUN_00c26464();
  FUN_0000f22e(0);
  iVar2 = FUN_00c264b8();
  if (iVar2 == 0) {
    FUN_00c481f8(4,1000);
  }
  FUN_00c485f4(60000,4,0x3ff,0,0);
  FUN_00c2a10c(1);
  *DAT_00c4a840 = *DAT_00c4a840 & 0xfffffffc;
  disableIRQinterrupts();
  iVar2 = FUN_00c4a754();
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
  piVar1 = DAT_00c4a844;
  FUN_0000f204(5);
  FUN_000011a0(2);
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x60) = 1;
  *(uint *)(iVar2 + 0xd8) = *(uint *)(iVar2 + 0xd8) & 0xfffffff9;
  FUN_00c48030(0);
  FUN_00c47770(piVar1,0);
  FUN_008041dc();
  FUN_008041b0();
  FUN_00c4860c();
  do {
    WaitForInterrupt();
  } while( true );
}



//#### 00c47770

undefined4 FUN_00c47770(int *param_1,undefined4 param_2)

{
  char cVar1;
  char *pcVar2;
  byte bVar3;
  uint uVar4;
  byte bVar5;
  int iVar6;
  
  switch(param_2) {
  case 0:
    uVar4 = FUN_00806144(0x21);
    iVar6 = *param_1;
    *(uint *)(iVar6 + 0xb0) = (uVar4 & 0xfc) << 8 | 0x221;
    *(uint *)(iVar6 + 0xd0) = *(uint *)(iVar6 + 0xd0) | 1;
    pcVar2 = DAT_00c47944;
    cVar1 = *(char *)((int)param_1 + 0xb);
    uVar4 = uVar4 & 0xe7;
    if (cVar1 == '\x02') {
      uVar4 = uVar4 | 0xc;
    }
    else if (cVar1 == '\x04') {
      uVar4 = uVar4 | 0x14;
    }
    else {
      if (cVar1 != '\0') {
        return 1;
      }
      uVar4 = uVar4 | 4;
    }
    cVar1 = *DAT_00c47944;
    *(uint *)(iVar6 + 0xb8) = uVar4 << 0x10 | 0x21 | (uVar4 & 0xfb) << 0x18;
    if ((cVar1 == '\0') && (iVar6 = FUN_00c260f0(), iVar6 != 0)) {
      FUN_00c264c4(0);
      FUN_0000f22e(0x40);
    }
    if ((char)param_1[6] == '\0') {
      if (*pcVar2 == '\x01') {
        bVar3 = FUN_00806144(0xd);
        FUN_008060c8(0xd,bVar3 | 0x20);
        bVar3 = FUN_00806144(0);
        bVar3 = bVar3 & 0xf7;
        goto LAB_00c47806;
      }
    }
    else {
      FUN_008060c8(1,0);
      bVar3 = FUN_00806144(0);
      bVar3 = bVar3 | 8;
LAB_00c47806:
      FUN_008060c8(0,bVar3);
    }
    *(uint *)(*param_1 + 0xd0) = *(uint *)(*param_1 + 0xd0) | 8;
    break;
  case 1:
    uVar4 = FUN_00806144(1);
    iVar6 = *param_1;
    *(uint *)(iVar6 + 0xb4) = uVar4 << 0x18 | 1 | (uVar4 & 0xff | 0x40) << 0x10;
    *(uint *)(iVar6 + 0xd0) = *(uint *)(iVar6 + 0xd0) & 0xfffffffe;
    if (*(char *)((int)param_1 + 0x1a) == '\0') {
      bVar3 = FUN_00806144(0xf);
      bVar5 = (byte)((int)(*(ushort *)(param_1 + 2) - 0x3b6) / 0x32) | bVar3 & 0xf8;
      uVar4 = (uint)bVar3 << 0x18 | 0xf;
    }
    else {
      bVar3 = FUN_00806144(7);
      bVar5 = (byte)((int)(*(ushort *)(param_1 + 2) - 600) / 0x14) | bVar3 & 0xc0;
      uVar4 = (uint)bVar3 << 0x18 | 7;
    }
    *(uint *)(*param_1 + 0xc0) = uVar4 | (uint)bVar5 << 0x10;
    iVar6 = *param_1;
    *(uint *)(iVar6 + 0xd0) = *(uint *)(iVar6 + 0xd0) | 8;
    do {
    } while (-1 < *(int *)(iVar6 + 0xd0) << 0x1e);
    WaitForInterrupt();
    iVar6 = *param_1;
    *(uint *)(iVar6 + 0xd0) = *(uint *)(iVar6 + 0xd0) | 4;
    do {
    } while ((*(uint *)(iVar6 + 0xd0) & 2) != 0);
    return 0;
  case 2:
    break;
  case 3:
    if ((char)param_1[6] != '\0') {
      FUN_008060c8(1,0);
      bVar3 = FUN_00806144(0);
      FUN_008060c8(0,bVar3 | 8);
    }
    uVar4 = FUN_00806144(0x20);
    *(uint *)(*param_1 + 0xbc) = ((uVar4 | 0xffffff80) & 0xff) << 8 | 0x20;
    break;
  case 4:
    bVar3 = FUN_00806144(0x20);
    FUN_008060c8(0x20,bVar3 | 0x80);
    break;
  default:
    return 1;
  }
  return 0;
}


