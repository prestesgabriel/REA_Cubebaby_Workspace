
//#### FUNC 00c004f4 size=56 instr=19 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c004f4(void)

{
  func_0x003ff488();
  FUN_00c00710();
  FUN_00c01374();
  func_0x003fa1cc(_DAT_00c0052c,0x4000);
  func_0x003f91e0(_DAT_00c00538,_DAT_00c00534,0x200,0,1,_DAT_00c00530,0,0);
  func_0x003f9440();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//#### FUNC 00c0053c size=120 instr=39 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0053c(void)

{
  uint *puVar1;
  int iVar2;
  undefined4 extraout_r1;
  undefined4 in_r3;
  undefined4 auStack_14 [2];
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  func_0x003f1c38();
  FUN_00c00660();
  enableIRQinterrupts();
  func_0x003fa0a0();
  FUN_00c0135c();
  FUN_00c006f0();
  FUN_00c012fc();
  func_0x003f8b54(0x800000,0x310,0x100);
  FUN_00c004f4();
  uStack_c = 0xc0056d;
  auStack_14[0] = extraout_r1;
  func_0x003f11a4(1);
  func_0x003f11a4(5);
  func_0x003f11a4(2);
  func_0x003f135c(0x13);
  iVar2 = func_0x00c02fa8();
  puVar1 = _DAT_00c005b8;
  if (iVar2 == _DAT_00c005b4) {
    *_DAT_00c005b8 = *_DAT_00c005b8 | 0x100;
    puVar1[0x10] = puVar1[0x10] | 5;
  }
  auStack_14[0] = 1;
  FUN_00c049a0(auStack_14);
  return;
}



//#### FUNC 00c005f0 size=24 instr=8 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c005f0(void)

{
  func_0x003f11a4(3);
  func_0x003f135c(0x12);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c00660 size=84 instr=30 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c0066c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c00670) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00660(void)

{
  *(undefined4 *)(_DAT_00c006b4 + 0x60) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c006f0 size=18 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c006f0(void)

{
  *_DAT_00c00704 = 0;
  *_DAT_00c00708 = 0;
  *_DAT_00c0070c = 1;
  return;
}



//#### FUNC 00c00710 size=174 instr=65 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00710(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  int iVar4;
  
  func_0x00458c22(_DAT_00c00738);
  func_0x00458c22(_DAT_00c0073c);
  uVar3 = _DAT_00c00744;
  puVar1 = _DAT_00c00740;
  *_DAT_00c00740 = _DAT_00c00748;
  puVar1[1] = uVar3;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar2 = _DAT_00c01a5c;
  puVar1 = _DAT_00c01a58;
  func_0x003f11a4(0x13);
  if (puVar1[1] == _DAT_00c01a60) {
    uVar3 = 10;
  }
  else {
    uVar3 = 9;
  }
  func_0x003f1784(0x15,uVar3,puVar1[1],_DAT_00c01a60,in_r3);
  func_0x003f135c(0x15);
  *puVar2 = _DAT_00c01a64;
  puVar2[2] = *puVar1;
  puVar2[1] = puVar1[1];
  iVar4 = puVar1[2];
  puVar2[6] = iVar4;
  puVar2[7] = (uint)(iVar4 != 0);
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[3] = 0;
  *(undefined1 *)(puVar2 + 0xb) = 7;
  func_0x004585ec(puVar2);
  puVar2[10] = _DAT_00c01a68;
  func_0x004586c0(puVar2,0x100);
  func_0x003f1094((int)*(char *)(puVar2 + 0xb),_DAT_00c01a6c);
  *(int *)(_DAT_00c006d0 + ((uint)(int)*(char *)(puVar2 + 0xb) >> 5) * 4) =
       1 << ((int)*(char *)(puVar2 + 0xb) & 0x1fU);
  return;
}



//#### FUNC 00c00800 size=24 instr=8 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c00804: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c00808) */

void FUN_00c00800(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c00824 size=26 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c00824(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  func_0x003f1784(0x11,10,param_3,param_4,param_4);
  func_0x003f11a4(4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c0083e size=68 instr=23 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0083e(void)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c00884;
  FUN_00c00824();
  FUN_00c00800();
  *puVar1 = 1;
  func_0x00c01974(0x10800,0);
  *puVar1 = 0xff;
  func_0x00458ca4(0x10800,0xff10);
  func_0x003f1094(0xe,_DAT_00c00888);
  FUN_00c012d4(0xe,8);
  *_DAT_00c006d0 = 0x4000;
  return;
}



//#### FUNC 00c0089e size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c0089e(void)

{
  return 4;
}



//#### FUNC 00c008a2 size=56 instr=21 vfp=0 callers=3

void FUN_00c008a2(int param_1)

{
  uint uVar1;
  undefined4 local_10;
  uint uStack_c;
  
  *DAT_00c008c0 = (char)param_1;
  if (param_1 == 0) {
    uVar1 = 0x100;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    uVar1 = 0;
  }
  local_10 = 0x10800;
  uStack_c = uVar1;
  func_0x004589b0(0x10800,&local_10,&uStack_c);
  func_0x00458a12(local_10,uStack_c,uVar1 >> 7);
  return;
}



//#### FUNC 00c008c4 size=12 instr=6 vfp=0 callers=1

bool FUN_00c008c4(void)

{
  return *(char *)(DAT_00c008d0 + 3) != '\x03';
}



//#### FUNC 00c008d4 size=16 instr=8 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c008d4(void)

{
  if (*(char *)(_DAT_00c008e4 + 3) == '\x03') {
    *(undefined1 *)(_DAT_00c008e4 + 3) = 2;
  }
  return 0;
}



//#### FUNC 00c008f8 size=16 instr=7 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c008f8(void)

{
  return (*(byte *)(_DAT_00c00908 + 4) & 0xfd) == 0;
}



//#### FUNC 00c0090c size=104 instr=36 vfp=0 callers=1

/* WARNING: Removing unreachable block (ram,0x00c00636) */
/* WARNING: Removing unreachable block (ram,0x00c019d6) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0090c(uint param_1)

{
  byte *pbVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  pbVar1 = _DAT_00c0092c;
  if (*_DAT_00c0092c != param_1) {
    *_DAT_00c0092c = (byte)param_1;
    if (param_1 == 1) {
      func_0x00c01974(0x12000,0);
      uStack_c = 5;
      uStack_10 = 0x12000;
      func_0x004589b0(0x12000,&uStack_10,&uStack_c,pbVar1);
      func_0x00458a56(uStack_10,uStack_c,0x80000000);
      return;
    }
    if (param_1 == 2) {
      func_0x00c01974(0x12000,0x780);
      FUN_00c019ac(0x12000,0);
      uStack_c = 0x10;
      uStack_10 = 0x12000;
      func_0x004589b0(0x12000,&uStack_10,&uStack_c);
      func_0x00458a8a(uStack_10,uStack_c,1);
      return;
    }
  }
  return;
}



//#### FUNC 00c00930 size=52 instr=20 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00930(void)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c0094c;
  *_DAT_00c0094c = 3;
  puVar1[3] = 0;
  FUN_00c0083e();
  puVar1[4] = 0;
  FUN_00c005f0();
  func_0x00458c22(_DAT_00c00624);
  func_0x00458c22(_DAT_00c00628);
  *_DAT_00c0062c = 0;
  return;
}



//#### FUNC 00c00950 size=92 instr=36 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c00950(int param_1)

{
  int iVar1;
  char cVar2;
  
  if (param_1 == 0) {
    FUN_00c008a2();
    cVar2 = '\n';
    do {
      iVar1 = FUN_00c01448();
      if (iVar1 == 0) {
        *(undefined1 *)(_DAT_00c009ac + 3) = 3;
        return 0;
      }
      cVar2 = cVar2 + -1;
      func_0x003ff53e(0x1e);
    } while (cVar2 != '\0');
    *(undefined1 *)(_DAT_00c009ac + 3) = 2;
  }
  else if (param_1 == 1) {
    FUN_00c0090c(2);
    FUN_00c005f0();
    FUN_00c01824();
    FUN_00c0179c();
    iVar1 = FUN_00c01858();
    if (iVar1 == 0) {
      *(undefined1 *)(_DAT_00c009ac + 4) = 3;
      return 0;
    }
    *(undefined1 *)(_DAT_00c009ac + 4) = 2;
  }
  return 0xffffffff;
}



//#### FUNC 00c009b0 size=20 instr=10 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c009b0(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    return *(undefined1 *)(_DAT_00c009c4 + 3);
  }
  if (param_1 == 1) {
    uVar1 = *(undefined1 *)(_DAT_00c009c4 + 4);
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}



//#### FUNC 00c009da size=18 instr=9 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c009da(int param_1,undefined1 param_2,undefined4 param_3,int param_4)

{
  if (param_1 == 0) {
    *(undefined1 *)(_DAT_00c009ec + 3) = param_2;
    return;
  }
  if (param_1 == 1) {
    param_4 = _DAT_00c009ec;
  }
  if (param_1 == 1) {
    *(undefined1 *)(param_4 + 4) = param_2;
  }
  return;
}



//#### FUNC 00c00a50 size=12 instr=6 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c00a50(void)

{
  return *_DAT_00c00a5c != '\0';
}



//#### FUNC 00c00b02 size=34 instr=12 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00b02(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = _DAT_00c00b24;
  if (*_DAT_00c00b24 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  iVar2 = func_0x00458fde(0xa24);
  *piVar1 = iVar2;
  return;
}



//#### FUNC 00c00b28 size=18 instr=8 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00b28(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c00b3c;
  if (*_DAT_00c00b3c != 0) {
    func_0x00458fda();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c00b42 size=12 instr=5 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00b42(undefined4 param_1)

{
  if (*_DAT_00c00b50 != 0) {
    *(undefined4 *)(*_DAT_00c00b50 + 0xa20) = param_1;
  }
  return;
}



//#### FUNC 00c00b78 size=48 instr=19 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00b78(void)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(_DAT_00c0196c + 0x274) + 0x1c);
  *(undefined1 *)(iVar1 + 0xc) = 6;
  *(undefined1 *)(iVar1 + 0x94) = 6;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c00bb4 size=28 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00bb4(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c00bd0;
  *_DAT_00c00bd0 = _DAT_00c00bd4;
  puVar1[1] = _DAT_00c00bd8;
  puVar1[3] = _DAT_00c00bdc;
  puVar1[4] = _DAT_00c00be0;
  puVar1[6] = _DAT_00c00be4;
  puVar1[7] = _DAT_00c00be8;
  return;
}



//#### FUNC 00c00bec size=32 instr=16 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00bec(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c00c0c;
  *_DAT_00c00c0c = _DAT_00c00c10;
  puVar1[1] = _DAT_00c00c14;
  puVar1[3] = _DAT_00c00c18;
  puVar1[4] = _DAT_00c00c1c;
  puVar1[6] = _DAT_00c00c20;
  puVar1[7] = 0;
  *_DAT_00c00c24 = 0;
  return;
}



//#### FUNC 00c00c28 size=52 instr=22 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c00c28(void)

{
  func_0x003fb86c(_DAT_00c00c5c,_DAT_00c00c60,_DAT_00c00c64,_DAT_00c00c68,_DAT_00c00c6c,
                  _DAT_00c00c70);
  return;
}



//#### FUNC 00c00c74 size=108 instr=40 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c00c74(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 uVar4;
  undefined1 auStack_274 [4];
  undefined1 auStack_270 [16];
  uint uStack_260;
  
  uVar4 = FUN_00c00de2(auStack_270,_DAT_00c00ce0,1);
  iVar1 = _DAT_00c00ce4;
  if ((int)uVar4 == 0) {
    func_0x003fc214(auStack_270,(int)((ulonglong)uVar4 >> 0x20),0,0);
    for (iVar3 = 0; iVar3 < (int)uStack_260 / 0x200; iVar3 = iVar3 + 1) {
      func_0x003fbce4(auStack_270,iVar1 + iVar3 * 0x200,0x200,auStack_274);
    }
    if ((uStack_260 & 0x1ff) != 0) {
      func_0x003fbce4(auStack_270,_DAT_00c00ce4 + ((int)uStack_260 / 0x200) * 0x200,0x200,
                      auStack_274);
    }
    func_0x003fc1e2(auStack_270);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c00ce8 size=128 instr=47 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c00ce8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  thunk_FUN_00c00c28();
  func_0x003fbc5c(0,_DAT_00c00d68);
  thunk_FUN_00c0125c(2,1);
  if (param_1 == 0) {
    FUN_00c008a2(0);
    thunk_FUN_00c0125c(1,0);
    uVar2 = 500;
  }
  else {
    if (param_1 != 1) goto LAB_00c00d1c;
    thunk_FUN_00c0125c(1,1);
    uVar2 = 10000;
  }
  thunk_FUN_00c0125c(7,uVar2);
LAB_00c00d1c:
  func_0x00458f34(_DAT_00c00d6c,0,0x240);
  iVar1 = func_0x003fbc5c(_DAT_00c00d6c,_DAT_00c00d68,1);
  if (iVar1 == 0) {
    FUN_00c00c74();
    uVar2 = func_0x00c020ec();
    func_0x00c024dc(_DAT_00c00d68);
    thunk_FUN_00c0125c(2,1);
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}



//#### FUNC 00c00d70 size=16 instr=6 vfp=0 callers=3

undefined4 FUN_00c00d70(undefined4 *param_1)

{
  return *param_1;
}



//#### FUNC 00c00d80 size=98 instr=30 vfp=0 callers=2

undefined8 FUN_00c00d80(undefined4 *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[1];
  return CONCAT44((((uVar1 >> 0x18) << 8 | (uVar1 & 0xffffff) >> 0x10) << 8 |
                  (uVar1 << 8 & 0xffffff) >> 0x10) << 8 | (uVar1 << 8 & 0xffff) >> 8,*param_1);
}



//#### FUNC 00c00de2 size=826 instr=327 vfp=0 callers=1

uint FUN_00c00de2(undefined4 *param_1,undefined4 param_2,uint param_3)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar7;
  undefined4 *puVar6;
  uint uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  int iVar11;
  uint uVar12;
  bool bVar13;
  undefined8 uVar14;
  undefined4 local_7c [2];
  char *local_74;
  char *local_70;
  byte local_6a;
  byte local_69;
  undefined4 local_68;
  uint local_60;
  undefined4 uStack_5c;
  int local_34;
  char local_25;
  undefined4 local_24;
  
  if (param_1 == (undefined4 *)0x0) {
    return 9;
  }
  uVar12 = param_3 & 0x3f;
  local_60 = 0x7fffffff;
  uStack_5c = 0;
  local_7c[0] = param_2;
  uVar3 = func_0x003fb890(local_7c,&local_74,uVar12);
  pcVar1 = local_74;
  if (uVar3 == 0) {
    local_70 = local_74;
    uVar4 = func_0x00458fde(0x100);
    pcVar2 = local_74;
    *(undefined4 *)(pcVar1 + 0x10) = uVar4;
    uVar4 = func_0x00458fde(0x260);
    *(undefined4 *)(pcVar2 + 0x14) = uVar4;
    uVar3 = func_0x003ff28c(&local_70,local_7c[0]);
    if (uVar3 == 0) {
      if (local_25 < '\0') {
        uVar3 = 6;
      }
      else {
        uVar3 = func_0x003fd956(&local_70,(param_3 & 0x3e) != 0);
      }
    }
    if ((param_3 & 0x1c) == 0) {
      if (uVar3 == 0) {
        if (-1 < (int)((uint)local_6a << 0x1b)) {
          if ((-1 < (int)(param_3 << 0x1e)) || (-1 < (int)((uint)local_6a << 0x1f)))
          goto LAB_00c00f14;
          goto LAB_00c00fea;
        }
        uVar3 = 4;
      }
    }
    else if (uVar3 == 0) {
      if ((local_6a & 0x11) == 0) {
        if ((int)(param_3 << 0x1d) < 0) {
          uVar3 = 8;
        }
        else {
LAB_00c00e80:
          if ((int)(uVar12 << 0x1c) < 0) {
            if (*local_74 == '\x04') {
              iVar11 = *(int *)(local_74 + 0x14);
              *param_1 = local_74;
              iVar5 = FUN_00c00d70(iVar11 + 0x34);
              param_1[2] = iVar5;
              uVar14 = FUN_00c00d80(iVar11 + 0x38);
              *(undefined8 *)(param_1 + 4) = uVar14;
              *(byte *)((int)param_1 + 7) = *(byte *)(iVar11 + 0x21) & 2;
              param_1[7] = 0;
              puVar10 = (undefined1 *)(iVar11 + 2);
              do {
                puVar9 = puVar10 + 1;
                *puVar10 = 0;
                puVar10 = puVar9;
              } while ((undefined1 *)(iVar11 + 0x20) != puVar9);
              iVar11 = *(int *)(local_74 + 0x14);
              puVar10 = (undefined1 *)(iVar11 + 0x26);
              do {
                puVar9 = puVar10 + 1;
                *puVar10 = 0;
                puVar10 = puVar9;
              } while ((undefined1 *)(iVar11 + 0x40) != puVar9);
              *(undefined1 *)(*(int *)(local_74 + 0x14) + 4) = 0x20;
              iVar11 = *(int *)(local_74 + 0x14);
              *(undefined1 *)(iVar11 + 8) = 0;
              *(undefined1 *)(iVar11 + 9) = 0;
              *(undefined1 *)(iVar11 + 10) = 0xa1;
              *(undefined1 *)(iVar11 + 0xb) = 0x4a;
              *(undefined1 *)(*(int *)(local_74 + 0x14) + 0x21) = 1;
              uVar3 = func_0x003fe724(&local_70);
              if (uVar3 != 0) goto LAB_00c00f3e;
              if (iVar5 != 0) {
                uVar3 = func_0x003fdf88(param_1,iVar5,0);
                goto LAB_00c00f0a;
              }
            }
            else {
              iVar5 = func_0x003fe41c(local_74,local_34);
              *(undefined1 *)(local_34 + 0x10) = 0xa1;
              *(undefined1 *)(local_34 + 0x11) = 0x4a;
              *(undefined1 *)(local_34 + 0xe) = 0;
              *(undefined1 *)(local_34 + 0xf) = 0;
              *(undefined1 *)(local_34 + 0xb) = 0x20;
              func_0x003fe43a(local_74,local_34,0);
              *(undefined1 *)(local_34 + 0x1c) = 0;
              *(undefined1 *)(local_34 + 0x1d) = 0;
              *(undefined1 *)(local_34 + 0x1e) = 0;
              *(undefined1 *)(local_34 + 0x1f) = 0;
              local_74[3] = '\x01';
              if (iVar5 != 0) {
                uVar4 = *(undefined4 *)(local_74 + 0x3c);
                uVar3 = func_0x003fdf88(&local_70,iVar5,0);
                if (uVar3 == 0) {
                  uVar3 = func_0x003fdb08(local_74,uVar4);
LAB_00c00f0a:
                  *(int *)(local_74 + 0x1c) = iVar5 + -1;
                  if (uVar3 == 0) goto LAB_00c00f14;
                }
                goto LAB_00c00f3e;
              }
            }
          }
LAB_00c00f14:
          param_1[0x12] = *(undefined4 *)(local_74 + 0x3c);
          if ((int)(uVar12 << 0x1c) < 0) {
            uVar12 = uVar12 | 0x40;
          }
          param_1[0x13] = local_34;
          iVar5 = func_0x003fd9d8(&local_70,(uVar12 & 0xfe) != 0);
          param_1[0xb] = iVar5;
          if (iVar5 == 0) {
LAB_00c00f3c:
            uVar3 = 2;
          }
          else {
            if (*local_74 == '\x04') {
              param_1[8] = local_68;
              iVar5 = *(int *)(local_74 + 0x14);
              param_1[9] = local_60 & 0xffffff00 | (uint)local_69;
              param_1[10] = local_24;
              uVar4 = FUN_00c00d70(iVar5 + 0x34);
              param_1[2] = uVar4;
              uVar14 = FUN_00c00d80(iVar5 + 0x38);
              *(undefined8 *)(param_1 + 4) = uVar14;
              *(byte *)((int)param_1 + 7) = *(byte *)(iVar5 + 0x21) & 2;
              param_1[7] = 0;
            }
            else {
              uVar4 = func_0x003fe41c(local_74,local_34);
              param_1[2] = uVar4;
              uVar4 = FUN_00c00d70(local_34 + 0x1c);
              param_1[4] = uVar4;
              param_1[5] = 0;
            }
            *param_1 = local_74;
            *(undefined2 *)(param_1 + 1) = *(undefined2 *)(local_74 + 6);
            param_1[0xe] = 0;
            param_1[0xf] = 0;
            param_1[0x14] = 0;
            *(char *)(param_1 + 0xc) = (char)uVar12;
            *(undefined1 *)((int)param_1 + 0x31) = 0;
            param_1[0x11] = 0;
            puVar7 = param_1 + 0x15;
            do {
              puVar6 = (undefined4 *)((int)puVar7 + 1);
              *(undefined1 *)puVar7 = 0;
              puVar7 = puVar6;
            } while (param_1 + 0x95 != puVar6);
            if ((int)(uVar12 << 0x1a) < 0) {
              uVar12 = param_1[4];
              iVar5 = param_1[5];
              if (uVar12 != 0 || iVar5 != 0) {
                iVar11 = *(int *)(local_74 + 0xc);
                uVar8 = param_1[2];
                param_1[0xe] = uVar12;
                param_1[0xf] = iVar5;
                uVar3 = iVar11 * 0x200;
                do {
                  bVar13 = iVar5 == 0;
                  if (iVar5 == 0) {
                    bVar13 = uVar12 <= uVar3;
                  }
                  if (bVar13) {
                    uVar3 = 0;
                    goto LAB_00c010a6;
                  }
                  uVar8 = func_0x003fdbea(param_1);
                  bVar13 = uVar12 < uVar3;
                  uVar12 = uVar12 + iVar11 * -0x200;
                  iVar5 = iVar5 - (uint)bVar13;
                  if (uVar8 < 2) {
                    uVar3 = 2;
                    goto LAB_00c010a6;
                  }
                } while (uVar8 != 0xffffffff);
                uVar3 = 1;
LAB_00c010a6:
                param_1[0x10] = uVar8;
                if (uVar3 == 0) {
                  if ((uVar12 & 0x1ff) == 0) goto LAB_00c01066;
                  iVar11 = func_0x003fdbd4(local_74);
                  if (iVar11 == 0) goto LAB_00c00f3c;
                  iVar11 = (uVar12 >> 9 | iVar5 << 0x17) + iVar11;
                  param_1[0x11] = iVar11;
                  iVar5 = func_0x003fd7e4(local_74[1],param_1 + 0x15,iVar11,1);
                  uVar3 = (uint)(iVar5 != 0);
                }
                goto LAB_00c00f3e;
              }
            }
LAB_00c01066:
            uVar3 = 0;
          }
        }
      }
      else {
LAB_00c00fea:
        uVar3 = 7;
      }
    }
    else if (uVar3 == 4) {
      iVar5 = func_0x003fd9bc();
      if (iVar5 == 0) {
        uVar3 = 0x12;
      }
      else {
        uVar3 = func_0x003fee1e(&local_70);
        if (uVar3 == 0) {
          uVar12 = uVar12 | 8;
          goto LAB_00c00e80;
        }
      }
    }
LAB_00c00f3e:
    func_0x00458fda(*(undefined4 *)(local_74 + 0x10));
    func_0x00458fda(*(undefined4 *)(local_74 + 0x14));
    if (uVar3 == 0) goto LAB_00c00f54;
  }
  *param_1 = 0;
LAB_00c00f54:
  func_0x003fd940(local_74,uVar3);
  return uVar3;
}



//#### FUNC 00c0111c size=218 instr=81 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c0111c(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int aiStack_38 [8];
  
  piVar4 = _DAT_00c011f8;
  piVar6 = (int *)*_DAT_00c011f8;
  if (piVar6 == (int *)0x0) {
    puVar3 = (undefined4 *)func_0x00458fde(0x418);
    *piVar4 = (int)puVar3;
    if (puVar3 != (undefined4 *)0x0) {
      uVar2 = func_0x00458fde(400);
      *puVar3 = uVar2;
      piVar6 = (int *)*piVar4;
      if (*piVar6 != 0) {
        iVar8 = func_0x00458fde(400);
        puVar3 = (undefined4 *)*piVar4;
        piVar6[0x1a] = iVar8;
        if (puVar3[0x1a] != 0) {
          puVar3[0x105] = 10;
          goto LAB_00c0119e;
        }
        func_0x00458fda(*puVar3);
        *(undefined4 *)*piVar4 = 0;
      }
      func_0x00458fda(*piVar4);
      *piVar4 = 0;
    }
    uVar2 = 0xffffffff;
  }
  else {
    iVar9 = *piVar6;
    iVar8 = piVar6[0x1a];
    if (iVar9 != 0) {
      func_0x00458f34(iVar9,0,400);
    }
    if (iVar8 != 0) {
      func_0x00458f34(iVar8,0,400);
    }
    iVar7 = 0;
    do {
      iVar5 = *piVar4;
      iVar1 = *(int *)(iVar7 * 0x68 + iVar5 + 0xd0);
      aiStack_38[iVar7] = iVar1;
      if (iVar1 != 0) {
        func_0x00458f34(iVar1,0,*(undefined4 *)(iVar5 + 0x414));
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 != 8);
    func_0x00458f34(*piVar4,0,0x418);
    piVar4 = (int *)*piVar4;
    iVar7 = 0;
    *piVar4 = iVar9;
    piVar4[0x1a] = iVar8;
    do {
      piVar4[iVar7 * 0x1a + 0x34] = aiStack_38[iVar7];
      iVar7 = iVar7 + 1;
    } while (iVar7 != 8);
    piVar4[0x105] = 10;
LAB_00c0119e:
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c011fc size=92 instr=37 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c011fc(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = _DAT_00c01258;
  if ((int *)*_DAT_00c01258 != (int *)0x0) {
    if (*(int *)*_DAT_00c01258 != 0) {
      func_0x00458fda();
      *(undefined4 *)*piVar1 = 0;
    }
    if (*(int *)(*piVar1 + 0x68) != 0) {
      func_0x00458fda();
      *(undefined4 *)(*piVar1 + 0x68) = 0;
    }
    iVar2 = 0;
    do {
      if (*(int *)(*piVar1 + iVar2 * 0x68 + 0xd0) != 0) {
        func_0x0042568c();
        *(undefined4 *)(*piVar1 + iVar2 * 0x68 + 0xd0) = 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 8);
    func_0x00458fda(*piVar1);
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c0125c size=16 instr=7 vfp=0 callers=1

undefined4 FUN_00c0125c(undefined4 param_1,undefined4 *param_2)

{
  int *piVar1;
  
  switch(param_1) {
  case 1:
    if (param_2 == (undefined4 *)0x0) {
      FUN_00c00bb4();
    }
    else {
      if (param_2 != (undefined4 *)0x1) {
        return 1;
      }
      FUN_00c00bec();
    }
    FUN_00c00b02();
    FUN_00c0111c();
    break;
  case 2:
    FUN_00c011fc();
    FUN_00c00b28();
    break;
  case 4:
    if (*piRam00c012c0 == 0) {
      return 2;
    }
    *param_2 = *(undefined4 *)(*piRam00c012c0 + 0x410);
    break;
  case 5:
    piVar1 = piRam00c012c4;
    goto code_r0x00c012a6;
  case 6:
    piVar1 = piRam00c012c8;
code_r0x00c012a6:
    *piVar1 = (int)param_2;
    break;
  case 7:
    FUN_00c00b42(param_2);
  }
  return 0;
}



//#### FUNC 00c012cc size=4 instr=1 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00c00c28(void)

{
  func_0x003fb86c(_DAT_00c00c5c,_DAT_00c00c60,_DAT_00c00c64,_DAT_00c00c68,_DAT_00c00c6c,
                  _DAT_00c00c70);
  return;
}



//#### FUNC 00c012d0 size=4 instr=1 vfp=0 callers=5

undefined4 thunk_FUN_00c0125c(undefined4 param_1,undefined4 *param_2)

{
  int *piVar1;
  
  switch(param_1) {
  case 1:
    if (param_2 == (undefined4 *)0x0) {
      FUN_00c00bb4();
    }
    else {
      if (param_2 != (undefined4 *)0x1) {
        return 1;
      }
      FUN_00c00bec();
    }
    FUN_00c00b02();
    FUN_00c0111c();
    break;
  case 2:
    FUN_00c011fc();
    FUN_00c00b28();
    break;
  case 4:
    if (*piRam00c012c0 == 0) {
      return 2;
    }
    *param_2 = *(undefined4 *)(*piRam00c012c0 + 0x410);
    break;
  case 5:
    piVar1 = piRam00c012c4;
    goto code_r0x00c012a6;
  case 6:
    piVar1 = piRam00c012c8;
code_r0x00c012a6:
    *piVar1 = (int)param_2;
    break;
  case 7:
    FUN_00c00b42(param_2);
  }
  return 0;
}



//#### FUNC 00c012d4 size=36 instr=13 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c012d4(uint param_1,char param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  
  bVar1 = -1 < (int)param_1;
  if (bVar1) {
    param_1 = param_1 + 0xe0000000;
  }
  if (bVar1) {
    param_1 = param_1 + 0xe100;
  }
  else {
    param_1 = param_1 & 0xf;
    param_4 = _DAT_00c012f8;
  }
  if (bVar1) {
    *(char *)(param_1 + 0x300) = param_2 << 4;
  }
  else {
    *(char *)(param_4 + param_1) = param_2 << 4;
  }
  return;
}



//#### FUNC 00c012fc size=82 instr=26 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c012fc(void)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  
  uVar2 = func_0x003f1a30(4);
  piVar1 = _DAT_00c01350;
  piVar3 = _DAT_00c01350 + 4;
  *_DAT_00c01350 = uVar2 / _DAT_00c01354 - 1;
  func_0x003f8a4c(*piVar1,piVar1[1],piVar1[2],piVar1[3],*piVar3,piVar1[5],piVar1[6],piVar1[7]);
  _DAT_30000000 = _DAT_30000000 & 0xfffdffff;
  *(undefined4 *)(_DAT_00c01358 + 0x80) = 0x2000000;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c0135c size=20 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0135c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = _DAT_00c01370;
  iVar3 = 0;
  do {
    iVar2 = iVar1 + iVar3;
    iVar3 = iVar3 + 1;
    *(undefined1 *)(iVar2 + 0x300) = 0xf0;
  } while (iVar3 != 0xf0);
  return;
}



//#### FUNC 00c01374 size=74 instr=27 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c01374(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  short sVar2;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  iVar1 = _DAT_00c013c0;
  uStack_14 = param_2;
  uStack_10 = param_3;
  func_0x003f8b54(&uStack_14,0xa0,4,param_4,param_1);
  func_0x003f8b54(iVar1,uStack_14,0x20);
  func_0x003f8cb4(0xffff);
  func_0x003f8b54(*(undefined4 *)(iVar1 + 4),*(undefined4 *)(iVar1 + 0xc),
                  *(undefined4 *)(iVar1 + 0x10));
  sVar2 = func_0x003f8ca4();
  func_0x003f8ccc();
  if (*(short *)(iVar1 + 0x14) == sVar2) {
    (**(code **)(iVar1 + 8))();
  }
  return;
}



//#### FUNC 00c013d0 size=34 instr=12 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c013d0(undefined4 param_1)

{
  func_0x003f14b0(0x11);
  func_0x003f1604(0x11,param_1);
  func_0x003ff514(100);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c013f2 size=18 instr=7 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c013f2(void)

{
  if (*_DAT_00c01404 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c01448 size=146 instr=55 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c01448(void)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 auStack_68 [72];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  uint uStack_18;
  
  puVar1 = _DAT_00c014dc;
  func_0x00458f34(_DAT_00c014dc + 1,0,0x98);
  func_0x00458f34(auStack_68,0,0x58);
  *puVar1 = _DAT_00c014e0;
  puVar1[3] = 0x10000000;
  puVar1[4] = 0xc;
  puVar1[5] = 3;
  puVar1[6] = 0xffffff;
  puVar1[7] = 8;
  puVar1[8] = 8;
  uVar3 = FUN_00c0089e();
  puVar1[0xb] = uVar3;
  puVar1[0xd] = 0x3ffffff;
  puVar1[0x23] = _DAT_00c014e4;
  puVar1[0xc] = 1;
  puVar1[0xe] = 1;
  puVar1[0xf] = 1;
  cVar2 = FUN_00c01dd8(puVar1,auStack_68);
  if (cVar2 == '\0') {
    iVar4 = func_0x003f0ce0(uStack_20,uStack_1c,uStack_18,0);
    *_DAT_00c014e8 = iVar4 * (uStack_18 >> 9);
    *_DAT_00c014ec = 0;
  }
  return cVar2 != '\0';
}



//#### FUNC 00c01510 size=60 instr=22 vfp=0 callers=0

int FUN_00c01510(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = FUN_00c008c4();
  if (iVar4 == 0) {
    FUN_00c008a2();
    uVar3 = DAT_00c01554;
    puVar2 = DAT_00c01550;
    puVar1 = DAT_00c0154c;
    iVar5 = 3;
    do {
      *puVar1 = param_1;
      *puVar2 = param_2;
      iVar4 = func_0x003f285e(uVar3,param_1,param_2);
      if (iVar4 == 0) {
        return 0;
      }
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  else {
    iVar4 = 1;
  }
  return iVar4;
}



//#### FUNC 00c0179c size=74 instr=31 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0179c(void)

{
  char *pcVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  pcVar1 = _DAT_00c017e8;
  if (*_DAT_00c017e8 == '\0') {
    func_0x003f4894(_DAT_00c017f0,_DAT_00c017ec,0,1);
    uVar2 = _DAT_00c017f0;
    *(undefined4 *)(_DAT_00c017f4 + 0x14) = _DAT_00c017f8;
    func_0x003f48f0(uVar2);
    func_0x003f5b34(_DAT_00c017f0);
    puVar3 = _DAT_00c017fc;
    *_DAT_00c017fc = _DAT_00c01800;
    puVar3[2] = _DAT_00c01804;
    func_0x003f525c();
    puVar3 = _DAT_00c01808;
    *_DAT_00c01808 = _DAT_00c0180c;
    puVar3[1] = _DAT_00c01810;
    func_0x003f5250();
    func_0x003f499c();
    *pcVar1 = '\x01';
  }
  return;
}



//#### FUNC 00c01824 size=36 instr=14 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c01824(void)

{
  if (*_DAT_00c0183c != '\0') {
    *_DAT_00c0183c = '\0';
    func_0x003f49a0();
  }
  *(uint *)(_DAT_00c01820 + 0xc) = *(uint *)(_DAT_00c01820 + 0xc) & 0xdfffffff;
  return;
}



//#### FUNC 00c01840 size=20 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c01840(void)

{
  func_0x003f4af0();
  if (*_DAT_00c01854 == '\x01') {
    *_DAT_00c01854 = '\x02';
  }
  return;
}



//#### FUNC 00c01858 size=206 instr=78 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c01858(void)

{
  bool bVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  piVar6 = _DAT_00c01944;
  uVar5 = _DAT_00c01940;
  iVar11 = _DAT_00c01934;
  puVar4 = _DAT_00c01930;
  puVar3 = _DAT_00c0192c;
  pcVar2 = _DAT_00c01928;
  *_DAT_00c01928 = '\0';
  pcVar2[0x21e] = '\x01';
  *puVar3 = _DAT_00c01938;
  puVar3[1] = _DAT_00c0193c;
  func_0x003f3854();
  func_0x003ff4c6();
  iVar7 = func_0x003ff4b8();
  *puVar4 = 0;
  bVar1 = false;
  iVar10 = 2;
  iVar9 = 2;
  while ((iVar11 = iVar11 + -1, iVar11 != 0 && (iVar10 != 0))) {
    if (bVar1) {
      func_0x003f49a0();
      *pcVar2 = '\0';
      func_0x003ff53e(500);
      func_0x003f4894(pcVar2,uVar5,0,1);
      func_0x003f499c(pcVar2);
      func_0x003ff4c6();
      iVar7 = func_0x003ff4b8();
      iVar10 = iVar10 + -1;
    }
    iVar9 = FUN_00c01840();
    if (iVar9 == 0) goto LAB_00c018dc;
    if (iVar9 == 2) {
      return 2;
    }
    if (*piVar6 == 0) {
      bVar1 = false;
      if (*pcVar2 != '\0') {
        func_0x003ff4c6();
        iVar8 = func_0x003ff4b8();
        bVar1 = 3000 < (uint)(iVar8 - iVar7);
      }
    }
    else {
      *piVar6 = 0;
      bVar1 = true;
    }
  }
  if (iVar9 == 0) {
LAB_00c018dc:
    *puVar4 = 1;
    iVar9 = 0;
  }
  return iVar9;
}



//#### FUNC 00c01990 size=28 instr=10 vfp=0 callers=1

void FUN_00c01990(undefined4 param_1,uint param_2)

{
  undefined4 local_10;
  uint uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  func_0x004589b0(param_1,&local_10,&uStack_c);
  func_0x00458a8a(local_10,uStack_c,(param_2 & 0x3f) >> 4);
  return;
}



//#### FUNC 00c019ac size=46 instr=18 vfp=0 callers=2

void FUN_00c019ac(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  uint uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  func_0x004589b0(param_1,&local_10,&uStack_c);
  if ((param_2 & 0xf) == 8) {
    uVar1 = DAT_00c019e0;
  }
  else {
    uVar1 = DAT_00c019dc;
    if ((param_2 & 0xf) != 0xb) {
      uVar1 = 0x80000000;
    }
  }
  func_0x00458a56(local_10,uStack_c,uVar1);
  return;
}



//#### FUNC 00c01aa8 size=110 instr=48 vfp=0 callers=1

undefined4 FUN_00c01aa8(int *param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *param_1;
  do {
  } while (-1 < *(int *)(iVar3 + 0x34) << 0x1d);
  if ((*(uint *)(iVar3 + 0x34) & 0x300) == 0) {
    if (*(int *)(iVar3 + 0x34) << 0x17 < 0) {
      *(undefined4 *)(iVar3 + 0x34) = 0x100;
      uVar1 = 3;
    }
    else if ((*(uint *)(iVar3 + 0x34) & 0x40) == 0) {
      iVar3 = func_0x003f2146(param_1);
      if (iVar3 == param_2) {
        *(undefined4 *)(*param_1 + 0x34) = 0x304;
        uVar2 = func_0x003f213c(param_1,0);
        if ((int)uVar2 < 0) {
          uVar1 = 0;
          if ((uVar2 & 0x40000000) != 0) {
            param_1[0x10] = 2;
            uVar1 = 0;
          }
        }
        else {
          uVar1 = 0x29;
        }
      }
      else {
        uVar1 = 0x10;
      }
    }
    else {
      *(undefined4 *)(iVar3 + 0x34) = 0x40;
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 0x20;
  }
  return uVar1;
}



//#### FUNC 00c01b16 size=40 instr=18 vfp=0 callers=1

undefined4 FUN_00c01b16(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = *param_1;
  do {
  } while (-1 < *(int *)(iVar2 + 0x34) << 0x1d);
  if (*(int *)(iVar2 + 0x34) << 0x17 < 0) {
    uVar1 = 3;
  }
  else if ((*(uint *)(iVar2 + 0x34) & 0xbfc2) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x20;
  }
  *(undefined4 *)(iVar2 + 0x34) = 0xbfc6;
  return uVar1;
}



//#### FUNC 00c01b3e size=32 instr=12 vfp=0 callers=1

void FUN_00c01b3e(undefined4 *param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  if (param_2 == 1) {
    param_4 = 0x2441;
  }
  local_c = param_2;
  if (param_2 == 1) {
    local_c = param_4;
  }
  local_10 = param_3;
  uStack_8 = param_3;
  func_0x003f206c(*param_1,&local_10);
  return;
}



//#### FUNC 00c01b5e size=68 instr=27 vfp=0 callers=1

int FUN_00c01b5e(int *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  
  uVar2 = DAT_00c01ba8;
  puVar1 = DAT_00c01ba4;
  cVar4 = '\x1e';
  do {
    *(undefined4 *)(*param_1 + 0x34) = *puVar1;
    FUN_00c01b3e(param_1,1,uVar2);
    iVar3 = FUN_00c01aa8(param_1,0x3f);
    *(undefined4 *)(*param_1 + 0x34) = *puVar1;
    if (iVar3 == 0) {
      return 0;
    }
    cVar4 = cVar4 + -1;
    func_0x003ff53e(1);
  } while (cVar4 != '\0');
  return iVar3;
}



//#### FUNC 00c01bac size=282 instr=99 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char FUN_00c01bac(int *param_1,uint3 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  
  puVar1 = _DAT_00c01cc8;
  uVar6 = 0;
  *_DAT_00c01cc8 = 0;
  iVar5 = *param_1;
  param_1[0x10] = 0;
  uVar8 = (uint)param_2;
  *(undefined4 *)(iVar5 + 0x34) = 0xbfc6;
  piVar7 = param_1;
  func_0x003f208e(param_1,0,0,iVar5,param_1,uVar8,param_3);
  cVar2 = func_0x003f2150(param_1);
  if (cVar2 == '\0') {
    func_0x003f208e(param_1,8,0x1aa,0,piVar7,CONCAT13(cVar2,(int3)uVar8),param_3);
    cVar2 = FUN_00c01b16(param_1);
    if (cVar2 == '\0') {
      param_1[0x10] = 1;
      uVar6 = 0x40000000;
    }
    else {
      uVar6 = 0;
    }
  }
  func_0x003ff4c6();
  iVar5 = func_0x003ff4b8();
  while( true ) {
    func_0x003f208e(param_1,0x37,0);
    cVar2 = func_0x003f2ac4(param_1,0x37);
    if (cVar2 != '\0') {
      if (*(int *)(*param_1 + 0x34) << 0x17 < 0) {
        *(undefined4 *)(*param_1 + 0x34) = 0xbfc6;
        cVar2 = FUN_00c01b5e(param_1);
        if (cVar2 == '\0') {
          *puVar1 = 1;
          return '\0';
        }
        return cVar2;
      }
      if (cVar2 != '\x10') {
        return cVar2;
      }
    }
    func_0x003f208e(param_1,0x29,uVar6 | 0x80100000);
    cVar2 = func_0x003f21de(param_1);
    if (cVar2 != '\0') {
      return cVar2;
    }
    iVar3 = func_0x003f213c(param_1,0);
    func_0x003ff4c6();
    iVar4 = func_0x003ff4b8();
    if (100 < (uint)(iVar4 - iVar5)) break;
    if (iVar3 < 0) {
LAB_00c01cb4:
      if (iVar3 << 1 < 0) {
        param_1[0x10] = 2;
      }
      return cVar2;
    }
  }
  cVar2 = '\x1b';
  goto LAB_00c01cb4;
}



//#### FUNC 00c01ccc size=60 instr=26 vfp=0 callers=1

undefined4 FUN_00c01ccc(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = *param_1;
  do {
  } while (-1 < *(int *)(iVar2 + 0x34) << 0x1d);
  if ((*(uint *)(iVar2 + 0x34) & 0xbfc2) == 0) {
    if (*(int *)(iVar2 + 0x34) << 0x17 < 0) {
      *(undefined4 *)(iVar2 + 0x34) = 0x100;
      return 3;
    }
    uVar1 = 0;
    if ((*(uint *)(iVar2 + 0x34) & 0x40) != 0) {
      *(undefined4 *)(iVar2 + 0x34) = 0x40;
      return 1;
    }
  }
  else {
    uVar1 = 0x20;
  }
  *(undefined4 *)(iVar2 + 0x34) = 0xbfc6;
  return uVar1;
}



//#### FUNC 00c01d08 size=204 instr=85 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c01d08(int param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  iVar3 = param_1;
  uStack_14 = param_2;
  uStack_10 = param_3;
  if (*(int *)(param_1 + 0x40) != 4) {
    func_0x003f208e(param_1,2,0,*(int *)(param_1 + 0x40),param_1);
    iVar1 = func_0x003f22e4(param_1);
    if (iVar1 != 0) {
      return iVar1;
    }
    uVar2 = func_0x003f213c(param_1,3);
    *(undefined4 *)(param_1 + 0x58) = uVar2;
    uVar2 = func_0x003f213c(param_1,2);
    *(undefined4 *)(param_1 + 0x5c) = uVar2;
    uVar2 = func_0x003f213c(param_1,1);
    *(undefined4 *)(param_1 + 0x60) = uVar2;
    uVar2 = func_0x003f213c(param_1,0);
    *(undefined4 *)(param_1 + 100) = uVar2;
  }
  uVar4 = *(uint *)(param_1 + 0x40);
  if ((uVar4 < 3) || (uVar4 == 6)) {
    func_0x003f208e(param_1,3,0x10000,uVar4,iVar3);
    iVar1 = func_0x003f2320(param_1,3,(int)&uStack_14 + 2);
    if (*_DAT_00c01dd4 == '\0') {
      uVar4 = uStack_14 >> 0x10;
    }
    else {
      uVar4 = 1;
    }
    if (iVar1 != 0) {
      return iVar1;
    }
  }
  else {
    uVar4 = 1;
  }
  if (*(int *)(param_1 + 0x40) == 4) {
    iVar3 = 0;
  }
  else {
    *(uint *)(param_1 + 0x44) = uVar4;
    func_0x003f208e(param_1,9,uVar4 << 0x10,*(int *)(param_1 + 0x40),iVar3);
    iVar3 = FUN_00c01ccc(param_1);
    if (iVar3 == 0) {
      uVar2 = func_0x003f213c(param_1,3);
      *(undefined4 *)(param_1 + 0x48) = uVar2;
      uVar2 = func_0x003f213c(param_1,2);
      *(undefined4 *)(param_1 + 0x4c) = uVar2;
      uVar2 = func_0x003f213c(param_1,1);
      *(undefined4 *)(param_1 + 0x50) = uVar2;
      uVar2 = func_0x003f213c(param_1,0);
      *(undefined4 *)(param_1 + 0x54) = uVar2;
    }
  }
  return iVar3;
}



//#### FUNC 00c01dd8 size=278 instr=100 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char FUN_00c01dd8(int param_1,int param_2)

{
  undefined4 *puVar1;
  char cStack_55;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  func_0x003f1dd0();
  if (*(code **)(param_1 + 0x8c) != (code *)0x0) {
    (**(code **)(param_1 + 0x8c))(param_1,3,0x40);
  }
  func_0x003f1d24(param_1);
  func_0x003f1d36(param_1,0,0,0x20000000,8,7,0xfff,8,8,0,0,0x40,0,uStack_24,uStack_20,uStack_1c);
  puVar1 = _DAT_00c01ef0;
  *_DAT_00c01ef0 = 0xffffff40;
  puVar1[-5] = 0x40000000;
  cStack_55 = FUN_00c01bac(param_1);
  if (cStack_55 == '\0') {
    func_0x003ff53e(0x1e);
    cStack_55 = FUN_00c01d08(param_1);
    if (cStack_55 == '\0') {
      cStack_55 = func_0x003f1dfa(param_1,param_2);
      if ((*_DAT_00c01ef4 != '\0') && (*(int *)(param_1 + 0x40) == 2)) {
        *(undefined4 *)(param_2 + 0x48) = 0x80000000;
        *(undefined4 *)(param_2 + 0x4c) = 3;
      }
      if (cStack_55 == '\0') {
        cStack_55 = func_0x003f21c6(param_1,(uint)*(ushort *)(param_2 + 0x54) << 0x10);
      }
      if (*(code **)(param_1 + 0x8c) != (code *)0x0) {
        (**(code **)(param_1 + 0x8c))(param_1,4,*(undefined4 *)(param_1 + 0x2c));
      }
      func_0x003f1d36(param_1,*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                      *(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                      *(undefined4 *)(param_1 + 0x14),*(undefined4 *)(param_1 + 0x18),
                      *(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(param_1 + 0x20),
                      *(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x28),
                      *(undefined4 *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x30),
                      *(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x38),
                      *(undefined4 *)(param_1 + 0x3c));
    }
  }
  return cStack_55;
}



//#### FUNC 00c01f34 size=32 instr=11 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c01f34(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  char *pcVar2;
  undefined4 *puVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  int iStack_8;
  
  puVar3 = _DAT_00c03854;
  pcVar2 = _DAT_00c03850;
  uVar1 = _DAT_00c01f54;
  iStack_8 = CONCAT13(iStack_8._3_1_,0x10200);
  uVar6 = 1;
  do {
    uVar5 = FUN_00c03acc();
    if (uVar6 <= uVar5) {
      bVar4 = FUN_00c03a74(uVar1,param_3);
      if (*pcVar2 == '\0') {
        return 0xfffffffe;
      }
      return (uint)bVar4;
    }
    func_0x010221e4(*(undefined4 *)(iStack_8 + 0x68),3,1);
    uVar6 = FUN_00c03b10();
    func_0x00409392(*puVar3,0,0xffffffff);
  } while (*pcVar2 != '\0');
  return 0xfffffffe;
}



//#### FUNC 00c01f58 size=20 instr=7 vfp=0 callers=0

void FUN_00c01f58(void)

{
  FUN_00c01f34();
  disableIRQinterrupts();
  FUN_00c03024();
  FUN_00c02480(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//#### FUNC 00c02130 size=14 instr=5 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c02130(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c02192 size=72 instr=26 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c02192(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,
                 undefined4 param_5)

{
  int iVar1;
  
  func_0x0040950c();
  FUN_00c045ec(0);
  if ((param_4 != 0) && (iVar1 = FUN_00c0282c(), iVar1 != 0)) {
    func_0x00406a70(3,param_2,1);
  }
  func_0x00406a3c(param_1,param_2,param_3,param_5);
  FUN_00c045ec(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c02284 size=2 instr=1 vfp=0 callers=0

void FUN_00c02284(void)

{
  return;
}



//#### FUNC 00c02286 size=2 instr=1 vfp=0 callers=0

void FUN_00c02286(void)

{
  return;
}



//#### FUNC 00c022ac size=4 instr=2 vfp=0 callers=0

void FUN_00c022ac(void)

{
  disableIRQinterrupts();
  return;
}



//#### FUNC 00c02334 size=36 instr=12 vfp=0 callers=0

void FUN_00c02334(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 + param_2 * 4 & 0xffU);
  uRam3000011c = uRam3000011c | uVar1;
  do {
  } while ((uVar1 & uRam3000011c) != 0);
  return;
}



//#### FUNC 00c023b0 size=36 instr=13 vfp=0 callers=0

uint FUN_00c023b0(undefined4 param_1,undefined4 param_2)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = FUN_00c04540();
  func_0x00466a76(param_1,param_2);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar2 & 1) == 1);
  }
  return uVar2;
}



//#### FUNC 00c023ce size=28 instr=10 vfp=0 callers=1

void FUN_00c023ce(undefined4 param_1,uint param_2)

{
  undefined4 local_10;
  uint uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  func_0x004667a0(param_1,&local_10,&uStack_c);
  func_0x00466802(local_10,uStack_c,(param_2 & 0x7ff) >> 7);
  return;
}



//#### FUNC 00c023ea size=28 instr=10 vfp=0 callers=0

void FUN_00c023ea(undefined4 param_1,uint param_2)

{
  undefined4 local_10;
  uint uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  func_0x004667a0(param_1,&local_10,&uStack_c);
  func_0x0046687a(local_10,uStack_c,(param_2 & 0x3f) >> 4);
  return;
}



//#### FUNC 00c02406 size=44 instr=16 vfp=0 callers=1

void FUN_00c02406(undefined4 param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_10;
  uint uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  func_0x004667a0(param_1,&local_10,&uStack_c);
  uVar1 = (param_2 & 0xf) - 4;
  if (uVar1 < 0xc) {
    uVar2 = *(undefined4 *)(DAT_00c02434 + uVar1 * 4);
  }
  else {
    uVar2 = 0x80000000;
  }
  func_0x00466846(local_10,uStack_c,uVar2);
  return;
}



//#### FUNC 00c02480 size=42 instr=18 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c02480(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c024b4;
  if ((param_4 != 9) &&
     (*_DAT_00c024b4 = param_1 + *_DAT_00c024b4, 8 < *(uint *)(_DAT_00c024b8 + (*puVar1 % 5) * 8)))
  {
    *puVar1 = 0;
  }
  return;
}



//#### FUNC 00c024bc size=36 instr=16 vfp=0 callers=1

short FUN_00c024bc(void)

{
  short sVar1;
  
  sVar1 = *(short *)(DAT_00c024e0 + 0x94) - *(short *)(DAT_00c024e0 + 0x96);
  if (sVar1 < 0) {
    sVar1 = sVar1 + 0x48;
  }
  else {
    if (sVar1 < 0x48) {
      return sVar1;
    }
    sVar1 = sVar1 + -0x48;
  }
  return sVar1;
}



//#### FUNC 00c02544 size=98 instr=33 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c02528: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c0252c) */
/* WARNING: Removing unreachable block (ram,0x00407b54) */

void FUN_00c02544(int param_1)

{
  int *piVar1;
  short sVar2;
  uint uVar3;
  
  piVar1 = DAT_00c02540;
  if (*DAT_00c02540 == 0) {
    return;
  }
  func_0x0040950c();
  sVar2 = FUN_00c024bc();
  if (10 < (ushort)(0x24U - sVar2)) {
    uVar3 = *(ushort *)(piVar1 + 0x25) + 1;
    piVar1[(uint)*(ushort *)(piVar1 + 0x25) % 0x24 + 1] = param_1;
    *(short *)(piVar1 + 0x25) = (short)uVar3 + (short)(uVar3 / 0x48) * -0x48;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c025be size=112 instr=40 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short FUN_00c025be(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  
  func_0x0040950c();
  iVar2 = _DAT_00c02630;
  uVar4 = (uint)*(ushort *)(_DAT_00c02630 + 0x96);
  uVar1 = *(ushort *)(_DAT_00c02630 + 0x94);
  sVar6 = 0;
  uVar5 = uVar4;
  while (uVar1 != uVar5) {
    iVar3 = *(int *)(iVar2 + (uVar5 % 0x24) * 4 + 4);
    uVar5 = (uVar5 + 1) % 0x48;
    if (iVar3 == param_1) {
      sVar6 = sVar6 + 1;
    }
    else {
      *(int *)(iVar2 + (uVar4 % 0x24) * 4 + 4) = iVar3;
      uVar4 = (uVar4 + 1) % 0x48;
    }
  }
  *(short *)(iVar2 + 0x94) = (short)uVar4;
  func_0x0040952c();
  return sVar6;
}



//#### FUNC 00c027b0 size=20 instr=10 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c027b0(void)

{
  while (*(char *)(_DAT_00c027c4 + 4) == '\0') {
    WaitForInterrupt();
  }
  *(undefined1 *)(_DAT_00c027c4 + 4) = 0;
  return *_DAT_00c027c8;
}



//#### FUNC 00c027e0 size=34 instr=13 vfp=0 callers=3

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c027e0(void)

{
  int iVar1;
  
  if ((*DAT_00c02804 != 0) && (iVar1 = func_0x00407990(), iVar1 == 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c02808 size=32 instr=13 vfp=0 callers=5

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c02808(void)

{
  int iVar1;
  
  if ((*DAT_00c02828 != 0) && (iVar1 = func_0x00407990(), iVar1 == 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c0282c size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c0282c(void)

{
  return 1;
}



//#### FUNC 00c02830 size=20 instr=7 vfp=0 callers=0

void FUN_00c02830(undefined1 param_1)

{
  FUN_00c027e0();
  *DAT_00c02844 = param_1;
  FUN_00c02808();
  return;
}



//#### FUNC 00c028d4 size=40 instr=17 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c028d4(uint param_1)

{
  uint *puVar1;
  
  if (param_1 < 2) {
    param_1 = 2;
  }
  *_DAT_00c02244 = param_1 - 1;
  puVar1 = (uint *)*_DAT_00c02248;
  *puVar1 = *puVar1 & 0xffff00ff | (param_1 - 1) * 0x100;
  do {
  } while (-1 < (int)(puVar1[3] << 0x17));
  return;
}



//#### FUNC 00c02904 size=52 instr=19 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c02904(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = func_0x003ff074();
  iVar1 = _DAT_00c02900;
  *(uint *)(_DAT_00c02900 + 0x20) =
       *(uint *)(_DAT_00c02900 + 0x20) & 0xffffff0f | (uVar2 / param_1 - 1) * 0x10;
  func_0x0040d304(0xf);
  do {
  } while (*(int *)(iVar1 + 0x20) < 0);
  return;
}



//#### FUNC 00c02918 size=32 instr=13 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c02918(int param_1)

{
  int iVar1;
  
  iVar1 = _DAT_00c02938;
  *(uint *)(_DAT_00c02938 + 0x20) =
       *(uint *)(_DAT_00c02938 + 0x20) & 0xfffffcff | (param_1 + -1) * 0x100;
  func_0x0040d304(0xf);
  do {
  } while (*(int *)(iVar1 + 0x20) < 0);
  return;
}



//#### FUNC 00c029a8 size=4 instr=2 vfp=0 callers=4

undefined1 FUN_00c029a8(int param_1)

{
  return *(undefined1 *)(param_1 + 0xf);
}



//#### FUNC 00c029ac size=74 instr=25 vfp=11 callers=4

void FUN_00c029ac(float *param_1)

{
  undefined1 uVar1;
  float fVar2;
  
  if (*(char *)((int)param_1 + 0xe) == '\0') {
    fVar2 = param_1[1] + *param_1;
    if (DAT_00c029f8 < fVar2) {
      *param_1 = 1.0;
      uVar1 = 1;
LAB_00c029d8:
      *(undefined1 *)((int)param_1 + 0xf) = uVar1;
      return;
    }
  }
  else {
    fVar2 = *param_1 - param_1[1];
    if (fVar2 < DAT_00c029fc) {
      *param_1 = 0.0;
      uVar1 = 3;
      goto LAB_00c029d8;
    }
  }
  *param_1 = fVar2;
  return;
}



//#### FUNC 00c02a00 size=128 instr=46 vfp=12 callers=2

void FUN_00c02a00(float *param_1,int *param_2,int param_3)

{
  int *extraout_r1;
  int *extraout_r1_00;
  int extraout_r2;
  int extraout_r2_00;
  int iVar1;
  int *piVar2;
  int iVar3;
  uint in_fpscr;
  float fVar4;
  float fVar5;
  
  if (1 < *(byte *)((int)param_1 + 0xf)) {
    iVar3 = 0;
    if (*(char *)(param_1 + 3) == '\x02') {
      for (; iVar3 != param_3; iVar3 = iVar3 + 1) {
        fVar4 = *param_1;
        piVar2 = (int *)((int)param_2 + (uint)*(byte *)((int)param_1 + 0xd) * 2);
        for (; param_2 != piVar2; param_2 = (int *)((int)param_2 + 2)) {
          fVar5 = (float)VectorSignedToFloat((int)(short)*param_2,(byte)(in_fpscr >> 0x16) & 3);
          *(short *)param_2 = (short)(int)(fVar5 * fVar4);
        }
        FUN_00c029ac(param_1);
        param_2 = extraout_r1_00;
        param_3 = extraout_r2_00;
      }
    }
    else {
      for (; iVar3 != param_3; iVar3 = iVar3 + 1) {
        fVar4 = *param_1;
        for (iVar1 = 0; iVar1 < (int)(uint)*(byte *)((int)param_1 + 0xd); iVar1 = iVar1 + 1) {
          fVar5 = (float)VectorSignedToFloat(*param_2,(byte)(in_fpscr >> 0x16) & 3);
          *param_2 = (int)(fVar5 * fVar4);
          param_2 = param_2 + 1;
        }
        FUN_00c029ac(param_1);
        param_2 = extraout_r1;
        param_3 = extraout_r2;
      }
    }
  }
  return;
}



//#### FUNC 00c02a80 size=142 instr=55 vfp=12 callers=1

void FUN_00c02a80(float *param_1,int param_2,int param_3)

{
  byte bVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r2;
  int extraout_r2_00;
  int iVar2;
  int iVar3;
  int iVar4;
  uint in_fpscr;
  float fVar5;
  float fVar6;
  
  if (1 < *(byte *)((int)param_1 + 0xf)) {
    if (*(char *)(param_1 + 3) == '\x02') {
      param_3 = param_3 << 1;
      for (iVar3 = 0; iVar3 != param_3; iVar3 = iVar3 + 2) {
        fVar5 = *param_1;
        bVar1 = *(byte *)((int)param_1 + 0xd);
        for (iVar2 = 0; iVar2 < (int)(uint)bVar1; iVar2 = iVar2 + 1) {
          iVar4 = *(int *)(param_2 + iVar2 * 4);
          fVar6 = (float)VectorSignedToFloat((int)*(short *)(iVar4 + iVar3),
                                             (byte)(in_fpscr >> 0x16) & 3);
          *(short *)(iVar4 + iVar3) = (short)(int)(fVar6 * fVar5);
        }
        FUN_00c029ac(param_1);
        param_2 = extraout_r1_00;
        param_3 = extraout_r2_00;
      }
    }
    else {
      for (iVar3 = 0; iVar3 != param_3; iVar3 = iVar3 + 1) {
        fVar5 = *param_1;
        for (iVar2 = 0; iVar2 < (int)(uint)*(byte *)((int)param_1 + 0xd); iVar2 = iVar2 + 1) {
          iVar4 = *(int *)(param_2 + iVar2 * 4);
          fVar6 = (float)VectorSignedToFloat(*(undefined4 *)(iVar4 + iVar3 * 4),
                                             (byte)(in_fpscr >> 0x16) & 3);
          *(int *)(iVar4 + iVar3 * 4) = (int)(fVar6 * fVar5);
        }
        FUN_00c029ac(param_1);
        param_2 = extraout_r1;
        param_3 = extraout_r2;
      }
    }
  }
  return;
}



//#### FUNC 00c02b10 size=128 instr=46 vfp=0 callers=2

void FUN_00c02b10(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  if (param_2 == 2) {
    uVar2 = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(param_1 + 4) = *(undefined4 *)(param_1 + 8);
    *(undefined4 *)(param_1 + 8) = uVar2;
  }
  else {
    uVar5 = param_2 / 2;
    iVar4 = uVar5 * 4;
    iVar1 = param_1 + iVar4;
    iVar6 = iVar1 + iVar4;
    if (param_3 != 0) {
      for (iVar3 = 0; iVar3 < (int)uVar5; iVar3 = iVar3 + 1) {
        uVar2 = *(undefined4 *)(iVar1 + iVar3 * 4);
        *(undefined4 *)(iVar1 + iVar3 * 4) = *(undefined4 *)(iVar6 + iVar3 * 4);
        *(undefined4 *)(iVar6 + iVar3 * 4) = uVar2;
      }
      iVar1 = iVar1 + (uVar5 & ~((int)uVar5 >> 0x1f)) * 4;
    }
    FUN_00c02b10(param_1,uVar5,param_3);
    FUN_00c02b10(iVar6,uVar5,param_3);
    if (param_3 == 0) {
      for (iVar6 = 0; iVar6 < (int)uVar5; iVar6 = iVar6 + 1) {
        uVar2 = *(undefined4 *)(iVar1 + iVar6 * 4);
        *(undefined4 *)(iVar1 + iVar6 * 4) = *(undefined4 *)(iVar4 + iVar1 + iVar6 * 4);
        *(undefined4 *)(iVar4 + iVar1 + iVar6 * 4) = uVar2;
      }
    }
  }
  return;
}



//#### FUNC 00c02cf0 size=118 instr=40 vfp=6 callers=1

void FUN_00c02cf0(int param_1,int *param_2,int *param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  float fVar7;
  float fVar8;
  undefined8 uVar9;
  
  do {
    do {
      iVar3 = *(int *)(param_1 + 0x50);
      iVar5 = *(int *)(iVar3 + 0x50);
      iVar6 = *(int *)(iVar3 + 0x54);
      iVar4 = *(int *)(iVar3 + 0x48);
      func_0x0040d2b6();
      iVar3 = func_0x0040d2a6();
      iVar2 = *(int *)(param_1 + 0x50);
    } while (iVar6 != *(int *)(iVar2 + 0x54) || iVar5 != *(int *)(iVar2 + 0x50));
  } while (iVar4 != *(int *)(iVar2 + 0x48));
  iVar3 = iVar3 - iVar4;
  fVar8 = (float)VectorUnsignedToFloat(*(undefined4 *)(param_1 + 0x10),(byte)(in_fpscr >> 0x16) & 3)
  ;
  fVar7 = (float)VectorUnsignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
  uVar9 = func_0x003fe51c(fVar8 * fVar7);
  uVar9 = func_0x003fe820((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),DAT_00c02d6c,DAT_00c02d70,
                          param_4);
  func_0x003fe260((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,DAT_00c02d68);
  uVar1 = func_0x003fe9f0();
  if (*(uint *)(param_1 + 0x14) < uVar1) {
    iVar3 = 0;
  }
  *param_2 = iVar5;
  param_2[1] = iVar6;
  *param_3 = iVar3;
  return;
}



//#### FUNC 00c02d74 size=146 instr=66 vfp=0 callers=2

undefined4 FUN_00c02d74(uint param_1)

{
  if (param_1 == DAT_00c02e08) {
    return DAT_00c02e30;
  }
  if (param_1 < DAT_00c02e08) {
    if (param_1 == DAT_00c02e08 - 0x10000) {
      return DAT_00c02e40;
    }
    if (param_1 < DAT_00c02e08 - 0x10000) {
      if (param_1 == DAT_00c02e08 - 0x10200) {
        return DAT_00c02e3c;
      }
      if (param_1 == DAT_00c02e08 - 0x10001) {
        return DAT_00c02e2c;
      }
    }
    else {
      if (param_1 == DAT_00c02e0c) {
        return DAT_00c02e34;
      }
      if (param_1 == DAT_00c02e0c + 0x200) {
        return DAT_00c02e10;
      }
    }
  }
  else {
    if (param_1 == DAT_00c02e14) {
      return DAT_00c02e44;
    }
    if (param_1 < DAT_00c02e14) {
      if (param_1 == DAT_00c02e14 - 0x201) {
        return DAT_00c02e24;
      }
      if (param_1 == DAT_00c02e14 - 0x200) {
        return DAT_00c02e18;
      }
    }
    else {
      if (param_1 == DAT_00c02e1c) {
        return DAT_00c02e28;
      }
      if (param_1 == DAT_00c02e1c + 0x1ff) {
        return DAT_00c02e38;
      }
      if (param_1 == DAT_00c02e1c - 1) {
        return DAT_00c02e20;
      }
    }
  }
  return 0;
}



//#### FUNC 00c02e56 size=162 instr=61 vfp=0 callers=1

int FUN_00c02e56(int param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int unaff_r8;
  int local_28;
  undefined4 auStack_24 [2];
  
  iVar4 = 0;
  local_28 = param_3;
  auStack_24[0] = param_2;
  if (param_1 != 0) {
    while (local_28 != 0) {
      if (*(char *)(param_1 + 0x30) != '\x03') {
        func_0x0103c26e(param_1);
      }
      bVar1 = true;
      iVar4 = param_1 + 0x34;
      while (iVar2 = FUN_00c0355c(iVar4), iVar2 == 0) {
        if (bVar1) {
          func_0x0040d2b6();
          unaff_r8 = func_0x0040d2a8();
        }
        if (-1 < (int)((uint)*(byte *)(param_1 + 4) << 0x1d)) {
          func_0x004086cc(1);
        }
        func_0x0040d2b6();
        iVar2 = func_0x0040d2a8();
        bVar1 = false;
        if (300 < (uint)(iVar2 - unaff_r8)) goto LAB_00c02eb8;
      }
      FUN_00c03624(iVar4,auStack_24,&local_28,*(undefined1 *)(param_1 + 8),
                   *(undefined1 *)(param_1 + 0xc),1);
      if ((*(char *)(*(int *)(param_1 + 0x50) + 0x3d) != '\x02') &&
         (uVar3 = FUN_00c0345e(iVar4), *(uint *)(param_1 + 0x1c) <= uVar3)) {
        (**(code **)(*(int *)(param_1 + 0x50) + 0x10))(*(int *)(param_1 + 0x50),0);
      }
    }
LAB_00c02eb8:
    iVar4 = param_3 - local_28;
  }
  return iVar4;
}



//#### FUNC 00c02ef8 size=138 instr=52 vfp=0 callers=1

int FUN_00c02ef8(uint param_1,undefined4 param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int unaff_r8;
  int local_20;
  undefined4 uStack_1c;
  
  iVar2 = 0;
  uVar3 = param_1;
  local_20 = param_3;
  uStack_1c = param_2;
  if (param_1 != 0) {
    while (local_20 != 0) {
      if (*(char *)(param_1 + 0x30) != '\x03') {
        func_0x0103c26e(param_1);
      }
      iVar2 = *(int *)(param_1 + 0x50);
      if (*(char *)(iVar2 + 0x3e) != '\x02') {
        (**(code **)(iVar2 + 0x10))(iVar2,1,0,*(code **)(iVar2 + 0x10),uVar3,param_2);
      }
      bVar1 = true;
      while (iVar2 = FUN_00c0345e(param_1 + 0x34), iVar2 == 0) {
        if (bVar1) {
          func_0x0040d2b6();
          unaff_r8 = func_0x0040d2a8();
        }
        if (-1 < (int)((uint)*(byte *)(param_1 + 4) << 0x1d)) {
          func_0x004086cc(1);
        }
        func_0x0040d2b6();
        iVar2 = func_0x0040d2a8();
        bVar1 = false;
        if (300 < (uint)(iVar2 - unaff_r8)) goto LAB_00c02f66;
      }
      uVar3 = (uint)*(byte *)(param_1 + 0xc);
      FUN_00c03474(param_1 + 0x34,&uStack_1c,&local_20,*(undefined1 *)(param_1 + 8));
    }
LAB_00c02f66:
    iVar2 = param_3 - local_20;
  }
  return iVar2;
}



//#### FUNC 00c02f9c size=90 instr=28 vfp=13 callers=0

undefined4 FUN_00c02f9c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint in_fpscr;
  float fVar2;
  float fVar3;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  if (param_1 == 0) {
    uVar1 = 0;
  }
  else {
    local_14 = param_2;
    uStack_10 = param_3;
    uStack_c = param_4;
    FUN_00c02cf0(param_1,&uStack_10,&local_14,param_4,param_1);
    uVar1 = FUN_00c0345e(param_1 + 0x34);
    fVar2 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
    fVar3 = (float)VectorUnsignedToFloat
                             (*(undefined4 *)(param_1 + 0x10),(byte)(in_fpscr >> 0x16) & 3);
    fVar3 = (fVar2 * DAT_00c02ff8) / fVar3;
    if (*(char *)(*(int *)(param_1 + 0x50) + 0x3d) == '\x02') {
      fVar2 = (float)VectorUnsignedToFloat(local_14,(byte)(in_fpscr >> 0x16) & 3);
      fVar3 = fVar3 - fVar2;
    }
    uVar1 = VectorFloatToUnsigned(fVar3,3);
  }
  return uVar1;
}



//#### FUNC 00c03024 size=48 instr=18 vfp=0 callers=1

longlong FUN_00c03024(undefined4 param_1,uint param_2)

{
  int unaff_r4;
  longlong lVar1;
  uint in_stack_00000004;
  uint in_stack_00000008;
  int in_stack_0000000c;
  
  lVar1 = ((ulonglong)in_stack_00000008 * (ulonglong)param_2 & 0xffffffff) *
          (ulonglong)*(uint *)(unaff_r4 + 0x14);
  lVar1 = func_0x003fead0((int)lVar1,
                          *(uint *)(unaff_r4 + 0x14) *
                          (param_2 * in_stack_0000000c +
                          (int)((ulonglong)in_stack_00000008 * (ulonglong)param_2 >> 0x20)) +
                          (int)((ulonglong)lVar1 >> 0x20),*(undefined4 *)(unaff_r4 + 0x10),0);
  return lVar1 + (ulonglong)in_stack_00000004;
}



//#### FUNC 00c03080 size=20 instr=8 vfp=0 callers=1

void FUN_00c03080(int param_1)

{
  uint uVar1;
  
  uVar1 = *(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0x4c);
  *(uint *)(param_1 + 0x3c) =
       uVar1 - *(uint *)(param_1 + 0x44) * (uVar1 / *(uint *)(param_1 + 0x44));
  return;
}



//#### FUNC 00c030ac size=20 instr=8 vfp=0 callers=0

void FUN_00c030ac(int param_1)

{
  uint uVar1;
  
  uVar1 = *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x4c);
  *(uint *)(param_1 + 0x40) =
       uVar1 - *(uint *)(param_1 + 0x44) * (uVar1 / *(uint *)(param_1 + 0x44));
  return;
}



//#### FUNC 00c030d8 size=82 instr=34 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c030d8(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  uVar1 = _DAT_00c030ec;
  iVar2 = *(int *)(param_1 + 0x2c);
  if (iVar2 == 0) {
    return 0;
  }
  uVar3 = *(uint *)(param_1 + 0x34);
  *(undefined1 *)(iVar2 + 0x21) = 2;
  puVar5 = *(uint **)(iVar2 + 4);
  *puVar5 = *puVar5 & 0xbfffffff;
  uVar4 = *(uint *)(iVar2 + 0x18);
  puVar5[3] = puVar5[3] & 0xfffc0000 | 0x10;
  puVar5[1] = uVar1;
  puVar5[2] = uVar3;
  *puVar5 = uVar4 | 0x40000000;
  return 0;
}



//#### FUNC 00c030f0 size=206 instr=71 vfp=0 callers=0

undefined4 FUN_00c030f0(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  if (*(char *)(param_1 + 0x5c) != '\0') {
    *(undefined1 *)(param_1 + 0x5c) = 0;
    *(undefined1 *)(param_1 + 0x3d) = 0;
    return 0xfffffffe;
  }
  cVar1 = *(char *)(param_1 + 0x3d);
  if (cVar1 == '\x02') {
    if (*(char *)(param_1 + 0x3c) == '\x02') {
      FUN_00c03080(*(undefined4 *)(param_1 + 0x1c));
    }
LAB_00c0315c:
    uVar4 = FUN_00c03358(*(int *)(param_1 + 0x1c) + 0x34);
    iVar3 = *(int *)(param_1 + 0x1c);
    uVar5 = *(uint *)(iVar3 + 0x3c);
    if (uVar4 < *(ushort *)(param_1 + 0x58)) {
      *(undefined1 *)(param_1 + 0x3d) = 4;
LAB_00c031b8:
      uVar2 = 0xfffffffd;
      goto LAB_00c03126;
    }
    uVar7 = *(uint *)(param_1 + 0x50);
    iVar6 = *(int *)(iVar3 + 0x34);
    uVar4 = *(uint *)(iVar3 + 0x38);
    *(uint *)(param_1 + 0x50) = uVar7 + 1;
    *(uint *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + (uint)(0xfffffffe < uVar7);
    func_0x00c03bac(*(undefined4 *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x34),
                    (uVar5 - uVar4 * (uVar5 / uVar4)) + iVar6);
    func_0x0040d2b6();
    uVar2 = func_0x0040d2a6();
    *(undefined4 *)(param_1 + 0x48) = uVar2;
  }
  else {
    if (cVar1 == '\x04') goto LAB_00c031b8;
    if (cVar1 == '\x01') {
      if (*(char *)(param_1 + 0x5e) != '\0') {
        func_0x0040d2b6();
        iVar3 = func_0x0040d2a6();
        if (-1 < iVar3 - *(int *)(param_1 + 0x44)) {
          *(undefined1 *)(param_1 + 0x5e) = 0;
          *(undefined4 *)(param_1 + 0x44) = 0;
          *(undefined1 *)(param_1 + 0x3d) = 2;
          goto LAB_00c0315c;
        }
      }
      FUN_00c030d8(param_1);
    }
  }
  uVar2 = 0;
LAB_00c03126:
  *(undefined1 *)(param_1 + 0x3c) = *(undefined1 *)(param_1 + 0x3d);
  return uVar2;
}



//#### FUNC 00c03358 size=22 instr=11 vfp=0 callers=6

uint FUN_00c03358(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 0x10);
  uVar1 = *(int *)(param_1 + 0xc) - *(int *)(param_1 + 8);
  if ((int)uVar1 < 0) {
    return uVar1 + uVar2;
  }
  if (uVar2 <= uVar1) {
    uVar1 = uVar1 - uVar2;
  }
  return uVar1;
}



//#### FUNC 00c0336e size=12 instr=5 vfp=0 callers=4

int FUN_00c0336e(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar1 = FUN_00c03358();
  return iVar2 - iVar1;
}



//#### FUNC 00c0337a size=50 instr=19 vfp=0 callers=2

void FUN_00c0337a(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = FUN_00c03358();
  uVar3 = param_1[1];
  iVar2 = param_1[2] - uVar3 * ((uint)param_1[2] / uVar3);
  iVar4 = *param_1 + iVar2;
  if (*param_1 + uVar3 < (uint)(iVar4 + iVar1)) {
    iVar1 = uVar3 - iVar2;
  }
  *param_2 = iVar1;
  *param_3 = iVar4;
  return;
}



//#### FUNC 00c033ac size=50 instr=19 vfp=0 callers=2

void FUN_00c033ac(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = FUN_00c0336e();
  uVar3 = param_1[1];
  iVar2 = param_1[3] - uVar3 * ((uint)param_1[3] / uVar3);
  iVar4 = *param_1 + iVar2;
  if (*param_1 + uVar3 < (uint)(iVar4 + iVar1)) {
    iVar1 = uVar3 - iVar2;
  }
  *param_2 = iVar1;
  *param_3 = iVar4;
  return;
}



//#### FUNC 00c033de size=64 instr=28 vfp=0 callers=2

void FUN_00c033de(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint local_20;
  int local_1c;
  uint uStack_18;
  
  local_20 = param_1;
  local_1c = param_2;
  uStack_18 = param_3;
  for (; param_3 != 0; param_3 = param_3 - uVar1) {
    FUN_00c033ac(param_1,&local_20,&local_1c);
    uVar1 = local_20;
    if (param_3 <= local_20) {
      uVar1 = param_3;
    }
    func_0x00466cc0(local_1c,param_2,uVar1);
    param_2 = param_2 + uVar1;
    uVar2 = uVar1 + *(int *)(param_1 + 0xc);
    *(uint *)(param_1 + 0xc) =
         uVar2 - *(uint *)(param_1 + 0x10) * (uVar2 / *(uint *)(param_1 + 0x10));
  }
  return;
}



//#### FUNC 00c0341e size=64 instr=28 vfp=0 callers=2

void FUN_00c0341e(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uStack_20;
  int iStack_1c;
  uint uStack_18;
  
  uStack_20 = param_1;
  iStack_1c = param_2;
  uStack_18 = param_3;
  for (; param_3 != 0; param_3 = param_3 - uVar1) {
    FUN_00c0337a(param_1,&uStack_20,&iStack_1c);
    uVar1 = uStack_20;
    if (param_3 <= uStack_20) {
      uVar1 = param_3;
    }
    func_0x00466cc0(param_2,iStack_1c,uVar1);
    param_2 = param_2 + uVar1;
    uVar2 = uVar1 + *(int *)(param_1 + 8);
    *(uint *)(param_1 + 8) = uVar2 - *(uint *)(param_1 + 0x10) * (uVar2 / *(uint *)(param_1 + 0x10))
    ;
  }
  return;
}



//#### FUNC 00c0345e size=22 instr=8 vfp=0 callers=3

uint FUN_00c0345e(int param_1)

{
  uint uVar1;
  
  uVar1 = FUN_00c03358();
  return uVar1 / (uint)((int)(short)(ushort)*(byte *)(param_1 + 0x16) *
                       (int)(short)(ushort)*(byte *)(param_1 + 0x17));
}



//#### FUNC 00c03474 size=186 instr=72 vfp=0 callers=1

void FUN_00c03474(int param_1,int *param_2,uint *param_3,uint param_4,byte param_5)

{
  uint uVar1;
  code *pcVar2;
  uint uVar3;
  int *piVar4;
  int local_28;
  int *local_24;
  uint *puStack_20;
  
  if ((*(byte *)(param_1 + 0x16) < 3) && (param_4 < 3)) {
    uVar1 = (uint)param_5 << 0x18 | param_4 << 0x10 | (uint)*(byte *)(param_1 + 0x16) |
            (uint)*(byte *)(param_1 + 0x17) << 8;
  }
  else {
    uVar1 = 0;
  }
  local_28 = param_1;
  local_24 = param_2;
  puStack_20 = param_3;
  pcVar2 = (code *)FUN_00c02d74(uVar1);
  while( true ) {
    if (*param_3 == 0) {
      return;
    }
    FUN_00c0337a(param_1,&local_24,&local_28);
    if (local_24 == (int *)0x0) break;
    piVar4 = (int *)((uint)*(byte *)(param_1 + 0x17) *
                    (uint)*(byte *)(param_1 + 0x16) * (uint)*(ushort *)(param_1 + 0x14));
    if (local_24 <= piVar4) {
      piVar4 = local_24;
    }
    uVar3 = (int)(short)(ushort)*(byte *)(param_1 + 0x16) *
            (int)(short)(ushort)*(byte *)(param_1 + 0x17);
    uVar1 = (uint)piVar4 / uVar3;
    if (*param_3 <= uVar1) {
      uVar1 = *param_3;
    }
    local_24 = piVar4;
    if (pcVar2 == (code *)0x0) {
      func_0x00466cc0(*param_2,local_28,uVar1 * uVar3);
    }
    else {
      (*pcVar2)(*param_2,local_28,uVar1);
    }
    *param_2 = (int)(short)param_4 * (int)(short)(ushort)param_5 * uVar1 + *param_2;
    *param_3 = *param_3 - uVar1;
    uVar1 = uVar1 * (int)(short)(ushort)*(byte *)(param_1 + 0x16) *
                    (int)(short)(ushort)*(byte *)(param_1 + 0x17) + *(int *)(param_1 + 8);
    *(uint *)(param_1 + 8) = uVar1 - *(uint *)(param_1 + 0x10) * (uVar1 / *(uint *)(param_1 + 0x10))
    ;
  }
  return;
}



//#### FUNC 00c0355c size=22 instr=8 vfp=0 callers=1

uint FUN_00c0355c(int param_1)

{
  uint uVar1;
  
  uVar1 = FUN_00c0336e();
  return uVar1 / (uint)((int)(short)(ushort)*(byte *)(param_1 + 0x16) *
                       (int)(short)(ushort)*(byte *)(param_1 + 0x17));
}



//#### FUNC 00c03572 size=122 instr=58 vfp=0 callers=1

undefined4 FUN_00c03572(uint param_1)

{
  if (DAT_00c035ec < param_1) {
    if (DAT_00c035f8 < param_1) {
      if (DAT_00c03604 <= param_1) {
        if (param_1 <= DAT_00c03604 + 1) {
          return DAT_00c03610;
        }
        if (DAT_00c03608 + param_1 < 2) {
          return DAT_00c0360c;
        }
      }
    }
    else {
      if (DAT_00c035f8 - 1 <= param_1) {
        return DAT_00c03620;
      }
      if (DAT_00c035fc + param_1 < 2) {
        return DAT_00c03600;
      }
    }
  }
  else {
    if (DAT_00c035ec - 1 <= param_1) {
      return DAT_00c03618;
    }
    if (DAT_00c035f0 < param_1) {
      if (param_1 + 0xfdfdfdff < 2) {
        return DAT_00c035f4;
      }
    }
    else {
      if (DAT_00c035f0 - 1 <= param_1) {
        return DAT_00c03614;
      }
      if (param_1 + 0xfdfefdff < 2) {
        return DAT_00c0361c;
      }
    }
  }
  return 0;
}



//#### FUNC 00c03624 size=274 instr=109 vfp=0 callers=1

void FUN_00c03624(int param_1,int *param_2,uint *param_3,uint param_4,byte param_5,char param_6)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  code *unaff_r10;
  code *unaff_r11;
  undefined4 local_30;
  uint local_2c [2];
  
  uVar4 = (uint)param_5;
  if (param_6 == '\0') {
    if ((param_4 < 3) && (*(byte *)(param_1 + 0x16) < 3)) {
      uVar1 = param_4 | (uint)*(byte *)(param_1 + 0x16) << 0x10 | uVar4 << 8 |
              (uint)*(byte *)(param_1 + 0x17) << 0x18;
    }
    else {
      uVar1 = 0;
    }
    unaff_r11 = (code *)FUN_00c03572(uVar1);
  }
  else {
    if ((param_4 < 3) && (*(byte *)(param_1 + 0x16) < 3)) {
      uVar1 = param_4 | (uint)*(byte *)(param_1 + 0x16) << 0x10 | uVar4 << 8 |
              (uint)*(byte *)(param_1 + 0x17) << 0x18;
    }
    else {
      uVar1 = 0;
    }
    unaff_r10 = (code *)FUN_00c02d74(uVar1);
  }
  while( true ) {
    if (*param_3 == 0) {
      return;
    }
    FUN_00c033ac(param_1,local_2c,&local_30);
    if (local_2c[0] == 0) break;
    uVar1 = (uint)*(byte *)(param_1 + 0x17) *
            (uint)*(byte *)(param_1 + 0x16) * (uint)*(ushort *)(param_1 + 0x14);
    if (local_2c[0] <= uVar1) {
      uVar1 = local_2c[0];
    }
    uVar2 = (int)(short)(ushort)*(byte *)(param_1 + 0x16) *
            (int)(short)(ushort)*(byte *)(param_1 + 0x17);
    uVar3 = uVar1 / uVar2;
    if (*param_3 <= uVar3) {
      uVar3 = *param_3;
    }
    local_2c[0] = uVar1;
    if (param_6 == '\0') {
      if (unaff_r11 != (code *)0x0) {
        (*unaff_r11)(local_30,param_2,uVar3);
      }
      *param_2 = *param_2 + uVar3 * uVar4;
      param_2[1] = uVar3 * uVar4 + param_2[1];
    }
    else {
      if (unaff_r10 == (code *)0x0) {
        func_0x00466cc0(local_30,*param_2,uVar3 * uVar2);
      }
      else {
        (*unaff_r10)(local_30,*param_2,uVar3);
      }
      *param_2 = (int)(short)param_4 * (int)(short)(ushort)param_5 * uVar3 + *param_2;
    }
    *param_3 = *param_3 - uVar3;
    uVar1 = uVar3 * (int)(short)(ushort)*(byte *)(param_1 + 0x16) *
                    (int)(short)(ushort)*(byte *)(param_1 + 0x17) + *(int *)(param_1 + 0xc);
    *(uint *)(param_1 + 0xc) =
         uVar1 - *(uint *)(param_1 + 0x10) * (uVar1 / *(uint *)(param_1 + 0x10));
  }
  return;
}



//#### FUNC 00c03738 size=184 instr=76 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c03738(int param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined8 uVar8;
  
  *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 1;
  iVar3 = FUN_00c03acc();
  uVar4 = iVar3 + *(int *)(param_1 + 0x4c);
  *(uint *)(param_1 + 0x4c) = uVar4;
  if (*(uint *)(param_1 + 0x60) == 0) {
    uVar7 = 1000;
  }
  else {
    uVar7 = (uint)(*(int *)(param_1 + 0x14) * 3) / *(uint *)(param_1 + 0x60);
  }
  if (*(uint *)(param_1 + 0x50) == uVar7) {
    uVar4 = uVar4 / uVar7;
    uVar7 = FUN_00c03b22();
    uVar5 = FUN_00c03ae4();
    if (uVar7 + uVar5 / 0x14 < uVar4) {
      uVar6 = 0xffffffff;
LAB_00c0377e:
      *(undefined4 *)(param_1 + 0x54) = uVar6;
    }
    else {
      if (uVar4 < uVar7 - uVar5 / 0x14) {
        uVar6 = 1;
        goto LAB_00c0377e;
      }
      if (*(int *)(param_1 + 0x54) < 0) {
        if (uVar4 <= uVar7) {
LAB_00c037b8:
          uVar6 = 0;
          goto LAB_00c0377e;
        }
      }
      else if ((*(int *)(param_1 + 0x54) != 0) && (uVar7 <= uVar4)) goto LAB_00c037b8;
    }
    *(undefined4 *)(param_1 + 0x4c) = 0;
    *(undefined4 *)(param_1 + 0x50) = 0;
  }
  pcVar2 = _DAT_00c037f8;
  cVar1 = *_DAT_00c037f8;
  if (*(int *)(param_1 + 0x54) < 1) {
    if (*(int *)(param_1 + 0x54) != 0) {
      if (cVar1 != '\x01') {
        uVar8 = func_0x003fe4d8(*(undefined4 *)(param_1 + 0x48));
        func_0x003fe5cc((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),uRam00c037f0,uRam00c037f4);
        func_0x003fe9f0();
        func_0x010463b0();
        *pcVar2 = '\x01';
      }
      goto LAB_00c037e6;
    }
    if (cVar1 == '\0') goto LAB_00c037e6;
    uVar6 = 0;
  }
  else {
    if (cVar1 == '\x02') goto LAB_00c037e6;
    uVar6 = 2;
  }
  func_0x0101ed34(param_1,uVar6);
LAB_00c037e6:
  return *(undefined4 *)(param_1 + 0x54);
}



//#### FUNC 00c037fc size=84 instr=33 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c037fc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 *puVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  
  puVar2 = _DAT_00c03854;
  pcVar1 = _DAT_00c03850;
  uVar5 = 1;
  do {
    uVar4 = FUN_00c03acc();
    if (uVar5 <= uVar4) {
      bVar3 = FUN_00c03a74(param_2,param_3);
      if (*pcVar1 == '\0') {
        return 0xfffffffe;
      }
      return (uint)bVar3;
    }
    func_0x010221e4(*(undefined4 *)(param_1 + 0x68),3,1);
    uVar5 = FUN_00c03b10();
    func_0x00409392(*puVar2,0,0xffffffff,0,param_4);
  } while (*pcVar1 != '\0');
  return 0xfffffffe;
}



//#### FUNC 00c03858 size=20 instr=8 vfp=0 callers=1

undefined4 FUN_00c03858(int param_1)

{
  if ((int)((uint)*(byte *)(param_1 + 0x72) << 0x1f) < 0) {
    func_0x00461786(*(undefined4 *)(param_1 + 0x58));
  }
  return 0;
}



//#### FUNC 00c0386c size=126 instr=52 vfp=0 callers=2

undefined4 FUN_00c0386c(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  
  iVar2 = param_1 + 0x38;
  iVar1 = FUN_00c029a8(iVar2);
  FUN_00c02a80(iVar2,param_2,*(undefined4 *)(param_1 + 0x60));
  iVar2 = FUN_00c029a8(iVar2);
  if (iVar1 == 2) {
    bVar3 = iVar2 == 1;
  }
  else {
    if (iVar1 != 4) goto LAB_00c038a4;
    bVar3 = iVar2 == 3;
  }
  if (bVar3) {
    func_0x0104b104(0x100);
    func_0x01047ba8();
  }
LAB_00c038a4:
  iVar1 = (**(code **)(*(int *)(param_1 + 0x6c) + 0x10))();
  if (iVar1 == 2) {
    FUN_00c03738();
  }
  else {
    func_0x0101ed8c(param_1);
  }
  iStack_28 = *(int *)(param_1 + 0x18);
  uStack_30 = *param_2;
  uStack_2c = uStack_30;
  if (iStack_28 == 2) {
    uStack_2c = param_2[1];
  }
  uStack_24 = *(undefined4 *)(param_1 + 0x60);
  uStack_20 = 0x10;
  FUN_00c08b76(*(undefined4 *)(param_1 + 0x68),&uStack_30,0);
  return 0;
}



//#### FUNC 00c038ea size=126 instr=51 vfp=0 callers=1

int FUN_00c038ea(undefined4 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uStack_1c;
  undefined1 auStack_18 [4];
  undefined1 auStack_14 [4];
  
  iVar2 = 0;
  param_1[10] = 0;
  if (param_2 != 0) {
    iVar1 = FUN_00c037fc(param_1,*param_1,param_1 + 10);
    if (iVar1 < 0) {
      return iVar1;
    }
    if (iVar1 != 0) {
      do {
        func_0x0101f098(param_1,auStack_18);
        iVar2 = iVar2 + 1;
        FUN_00c0386c(param_1,auStack_18);
      } while (iVar2 < iVar1);
    }
  }
  param_1[7] = (uint)*(ushort *)(param_1 + 0xc);
  if (*(char *)((int)param_1 + 0x73) == '\x05') {
    iVar2 = func_0x010496e4();
  }
  else {
    iVar2 = func_0x0043e474(param_1[1],*param_1,(uint)*(ushort *)(param_1 + 0xc),auStack_18,
                            auStack_14,&uStack_1c);
  }
  if (iVar2 == 0) {
    param_1[0x18] = uStack_1c;
    FUN_00c03858(param_1,auStack_18);
  }
  else {
    func_0x0101f098(param_1,auStack_18);
  }
  FUN_00c0386c(param_1,auStack_18);
  return 0;
}



//#### FUNC 00c03968 size=120 instr=44 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

int FUN_00c03968(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uStack_1c;
  undefined1 auStack_18 [4];
  undefined1 auStack_14 [8];
  
  if (*(char *)(param_1 + 0x1c) != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (*(char *)(param_1 + 0x1d) != '\x02') {
    return 0;
  }
  uVar1 = FUN_00c03af8();
  if (*(char *)((int)param_1 + 0x73) == '\b') {
    uVar3 = 8;
  }
  else {
    uVar3 = 1;
  }
  if (uVar1 == 0) {
    func_0x0101ed8c(param_1);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (uVar3 < uVar1) {
    iVar2 = FUN_00c029a8(param_1 + 0xe);
    if (iVar2 - 3U < 2) {
      func_0x0101f1b8(param_1);
    }
  }
  else {
    iVar2 = FUN_00c029a8(param_1 + 0xe);
    if (iVar2 - 1U < 2) {
      func_0x0101f1a0(param_1);
    }
  }
  iVar4 = 0;
  param_1[10] = 0;
  iVar2 = FUN_00c037fc(param_1,*param_1,param_1 + 10);
  if (-1 < iVar2) {
    if (iVar2 != 0) {
      do {
        func_0x0101f098(param_1,auStack_18);
        iVar4 = iVar4 + 1;
        FUN_00c0386c(param_1,auStack_18);
      } while (iVar4 < iVar2);
    }
    param_1[7] = (uint)*(ushort *)(param_1 + 0xc);
    if (*(char *)((int)param_1 + 0x73) == '\x05') {
      iVar2 = func_0x010496e4();
    }
    else {
      iVar2 = func_0x0043e474(param_1[1],*param_1,(uint)*(ushort *)(param_1 + 0xc),auStack_18,
                              auStack_14,&uStack_1c);
    }
    if (iVar2 == 0) {
      param_1[0x18] = uStack_1c;
      FUN_00c03858(param_1,auStack_18);
    }
    else {
      func_0x0101f098(param_1,auStack_18);
    }
    FUN_00c0386c(param_1,auStack_18);
    iVar2 = 0;
  }
  return iVar2;
}



//#### FUNC 00c03a24 size=6 instr=3 vfp=0 callers=1

undefined1 FUN_00c03a24(void)

{
  return *(undefined1 *)(DAT_00c03a2c + 0x1c);
}



//#### FUNC 00c03a30 size=64 instr=29 vfp=0 callers=2

undefined4 FUN_00c03a30(undefined4 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_00c03a70;
  if (*(char *)(DAT_00c03a70 + 0x1c) != '\0') {
    *(undefined1 *)(DAT_00c03a70 + 0x1f) = 1;
    uVar2 = FUN_00c0336e(iVar1);
    if (*(ushort *)(param_2 + 8) + 0xc <= uVar2) {
      FUN_00c033de(iVar1,param_2,0xc);
      FUN_00c033de(iVar1,param_1,*(undefined2 *)(param_2 + 8));
      *(int *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 1;
    }
    *(undefined1 *)(iVar1 + 0x1f) = 0;
  }
  return 0;
}



//#### FUNC 00c03a74 size=58 instr=26 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c03a74(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_00c03ab0;
  if (*(char *)(_DAT_00c03ab0 + 0x1c) != '\0') {
    *(undefined1 *)(_DAT_00c03ab0 + 0x1e) = 1;
    iVar2 = FUN_00c03358(iVar1);
    if (iVar2 != 0) {
      FUN_00c0341e(iVar1,param_2,0xc);
      FUN_00c0341e(iVar1,param_1,*(undefined2 *)(param_2 + 8));
      *(int *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + 1;
    }
    *(undefined1 *)(iVar1 + 0x1e) = 0;
  }
  return 0;
}



//#### FUNC 00c03ab4 size=18 instr=7 vfp=0 callers=2

undefined4 FUN_00c03ab4(void)

{
  undefined4 uVar1;
  
  if (*(char *)(DAT_00c03ac8 + 0x1c) == '\0') {
    return 0;
  }
  uVar1 = FUN_00c0336e(DAT_00c03ac8);
  return uVar1;
}



//#### FUNC 00c03acc size=18 instr=7 vfp=0 callers=4

undefined4 FUN_00c03acc(void)

{
  undefined4 uVar1;
  
  if (*(char *)(DAT_00c03ae0 + 0x1c) == '\0') {
    return 0;
  }
  uVar1 = FUN_00c03358(DAT_00c03ae0);
  return uVar1;
}



//#### FUNC 00c03ae4 size=14 instr=6 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c03ae4(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*(char *)(_DAT_00c03af4 + 0x1c) != '\0') {
    uVar1 = *(undefined4 *)(_DAT_00c03af4 + 4);
  }
  return uVar1;
}



//#### FUNC 00c03af8 size=18 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c03af8(void)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(char *)(_DAT_00c03b0c + 0x1c) != '\0') {
    iVar1 = *(int *)(_DAT_00c03b0c + 0x18) - *(int *)(_DAT_00c03b0c + 0x14);
  }
  return iVar1;
}



//#### FUNC 00c03b10 size=18 instr=7 vfp=0 callers=1

uint FUN_00c03b10(void)

{
  int iVar1;
  
  iVar1 = FUN_00c03ae4();
  return (uint)(iVar1 * 6) / 10;
}



//#### FUNC 00c03b22 size=18 instr=6 vfp=0 callers=1

uint FUN_00c03b22(void)

{
  int iVar1;
  
  iVar1 = FUN_00c03ae4();
  return (uint)(iVar1 * 7) / 10;
}



//#### FUNC 00c03bc0 size=2 instr=1 vfp=0 callers=1

void FUN_00c03bc0(void)

{
  return;
}



//#### FUNC 00c03bc2 size=2 instr=1 vfp=0 callers=1

void FUN_00c03bc2(void)

{
  return;
}



//#### FUNC 00c03be6 size=2 instr=1 vfp=0 callers=1

void FUN_00c03be6(void)

{
  return;
}



//#### FUNC 00c03be8 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c03be8(void)

{
  return 0;
}



//#### FUNC 00c03bee size=128 instr=50 vfp=0 callers=0

undefined4 FUN_00c03bee(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar1 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  local_14 = param_4;
  FUN_00c03d6a();
  if (*DAT_00c03c70 != 0) {
    (**(code **)(*DAT_00c03c70 + 4))(param_2,param_3);
  }
  if (*(char *)(param_1 + 0x66) == '\x01') {
    FUN_00c03be8(param_1,param_2,param_3,1,iVar1);
  }
  local_18 = *(undefined4 *)(param_1 + 0x44);
  local_14 = CONCAT22(*(undefined2 *)(param_1 + 0x50),(short)param_3);
  if (*(char *)(param_1 + 0x66) == '\x01') {
    local_1c = param_2;
    FUN_00c03bc0(&local_1c);
  }
  else {
    local_1c = param_2;
    if (*(char *)(param_1 + 0x66) == '\0') {
      FUN_00c03bc2(&local_1c);
    }
  }
  FUN_00c03be6(param_2,param_3);
  FUN_00c02e56(*(undefined4 *)(param_1 + 0x58),param_2,param_3);
  return 0;
}



//#### FUNC 00c03c74 size=2 instr=1 vfp=0 callers=1

void FUN_00c03c74(void)

{
  return;
}



//#### FUNC 00c03c76 size=2 instr=1 vfp=0 callers=1

void FUN_00c03c76(void)

{
  return;
}



//#### FUNC 00c03c78 size=50 instr=18 vfp=0 callers=0

undefined4 FUN_00c03c78(int param_1)

{
  func_0x0102104e();
  if (*(int *)(param_1 + 0x44) != 0) {
    func_0x0103c242();
    *(undefined4 *)(param_1 + 0x44) = 0;
    if (*(char *)(param_1 + 0x48) == '\x01') {
      func_0x01020e54(*(undefined1 *)(param_1 + 0x3f));
    }
  }
  func_0x01046494();
  func_0x010464a0(2);
  return 0;
}



//#### FUNC 00c03cae size=82 instr=31 vfp=0 callers=0

undefined4 FUN_00c03cae(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_1c = param_2;
  local_18 = param_3;
  local_14 = param_4;
  FUN_00c02ef8(*(undefined4 *)(param_1 + 0x44));
  FUN_00c03d00(param_1,param_2,param_3);
  local_18 = *(undefined4 *)(param_1 + 0x30);
  local_14 = CONCAT22(*(undefined2 *)(param_1 + 0x3c),(short)param_3);
  if (*(char *)(param_1 + 0x48) == '\x01') {
    local_1c = param_2;
    FUN_00c03c74(&local_1c);
  }
  else if (*(char *)(param_1 + 0x48) == '\0') {
    local_1c = param_2;
    FUN_00c03c76(&local_1c);
  }
  return 0;
}



//#### FUNC 00c03d00 size=84 instr=34 vfp=0 callers=1

undefined4 FUN_00c03d00(int param_1,undefined4 param_2,uint param_3)

{
  if ((*(byte *)(param_1 + 0x3c) < 3) && (*(char *)(param_1 + 0x40) != '\0')) {
    FUN_00c03dc0(param_1 + 0x10);
  }
  if (*(int *)(param_1 + 0x34) == 0) {
    FUN_00c02a00(param_1 + 0x20,param_2,param_3);
  }
  else {
    func_0x00466d24(param_2,0,param_3 * *(byte *)(param_1 + 0x3c) * (uint)*(byte *)(param_1 + 0x3d))
    ;
    if (*(uint *)(param_1 + 0x34) < param_3) {
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
    else {
      *(uint *)(param_1 + 0x34) = *(uint *)(param_1 + 0x34) - param_3;
    }
  }
  return 0;
}



//#### FUNC 00c03d6a size=84 instr=34 vfp=0 callers=1

undefined4 FUN_00c03d6a(int param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x55) = 1;
  if (*(int *)(param_1 + 0x48) == 0) {
    FUN_00c02a00(param_1 + 0x30);
  }
  else {
    func_0x00466d24(param_2,0,param_3 * *(byte *)(param_1 + 0x50) * (uint)*(byte *)(param_1 + 0x51))
    ;
    if (*(uint *)(param_1 + 0x48) < param_3) {
      iVar1 = 0;
    }
    else {
      iVar1 = *(uint *)(param_1 + 0x48) - param_3;
    }
    *(int *)(param_1 + 0x48) = iVar1;
  }
  if ((*(char *)(param_1 + 0x56) != '\0') && (*(int *)(param_1 + 0x40) == 0)) {
    FUN_00c03dc0(param_1 + 0x20,param_2,param_3);
  }
  return 0;
}



//#### FUNC 00c03dc0 size=222 instr=72 vfp=35 callers=2

void FUN_00c03dc0(float *param_1,int *param_2,int param_3)

{
  uint uVar1;
  byte bVar2;
  bool bVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  uint uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  fVar11 = *param_1;
  fVar8 = param_1[2];
  fVar10 = fVar11 - fVar8;
  uVar1 = in_fpscr & 0xfffffff;
  uVar7 = uVar1 | (uint)(fVar10 < DAT_00c03ea0) << 0x1f | (uint)(fVar10 == DAT_00c03ea0) << 0x1e;
  bVar2 = (byte)(uVar7 >> 0x18);
  fVar9 = 1.0 - 3.0 / param_1[1];
  if ((!(bool)(bVar2 >> 6 & 1) && (bool)(bVar2 >> 7) == (NAN(fVar10) || NAN(DAT_00c03ea0))) ||
     (uVar7 = uVar1, fVar10 < DAT_00c03ea4)) {
    bVar3 = true;
  }
  else {
    *param_1 = fVar8;
    bVar3 = false;
    fVar11 = fVar8;
  }
  if (*(char *)((int)param_1 + 0xd) == '\x04') {
    for (iVar6 = 0; iVar6 < param_3; iVar6 = iVar6 + 1) {
      bVar2 = *(byte *)(param_1 + 3);
      piVar4 = param_2;
      for (iVar5 = 0; iVar5 < (int)(uint)bVar2; iVar5 = iVar5 + 1) {
        fVar10 = (float)VectorSignedToFloat(*piVar4,(byte)(uVar7 >> 0x16) & 3);
        *piVar4 = (int)(fVar10 * fVar11);
        piVar4 = piVar4 + 1;
      }
      param_2 = param_2 + bVar2;
      if (bVar3) {
        fVar11 = (1.0 - fVar9) * fVar8 + fVar11 * fVar9;
      }
    }
  }
  else {
    for (iVar6 = 0; iVar6 < param_3; iVar6 = iVar6 + 1) {
      piVar4 = (int *)((int)param_2 + (uint)*(byte *)(param_1 + 3) * 2);
      for (; param_2 != piVar4; param_2 = (int *)((int)param_2 + 2)) {
        fVar10 = (float)VectorSignedToFloat((int)(short)*param_2,(byte)(uVar7 >> 0x16) & 3);
        *(short *)param_2 = (short)(int)(fVar10 * fVar11);
      }
      if (bVar3) {
        fVar11 = (1.0 - fVar9) * fVar8 + fVar11 * fVar9;
      }
    }
  }
  *param_1 = fVar11;
  return;
}



//#### FUNC 00c0416e size=18 instr=6 vfp=0 callers=0

void FUN_00c0416e(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  FUN_00c046de(0x10001,0,param_3,param_4,param_4);
  func_0x0104786c();
  func_0x00466a12(DAT_00c041ac);
  func_0x00466a12(DAT_00c041b0);
  iVar1 = DAT_00c041b4;
  *(uint *)(DAT_00c041b4 + 0x100) = *(uint *)(DAT_00c041b4 + 0x100) | 0x80000000;
  do {
  } while (*(int *)(iVar1 + 0x100) < 0);
  *(undefined4 *)(iVar1 + 0x100) = DAT_00c041b8;
  return;
}



//#### FUNC 00c04180 size=44 instr=15 vfp=0 callers=1

void FUN_00c04180(void)

{
  int iVar1;
  
  func_0x00466a12(DAT_00c041ac);
  func_0x00466a12(DAT_00c041b0);
  iVar1 = DAT_00c041b4;
  *(uint *)(DAT_00c041b4 + 0x100) = *(uint *)(DAT_00c041b4 + 0x100) | 0x80000000;
  do {
  } while (*(int *)(iVar1 + 0x100) < 0);
  *(undefined4 *)(iVar1 + 0x100) = DAT_00c041b8;
  return;
}



//#### FUNC 00c041bc size=106 instr=41 vfp=0 callers=3

undefined4 FUN_00c041bc(int param_1,undefined4 param_2)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  pcVar1 = DAT_00c04228;
  if ((*DAT_00c04228 == '\x01') && (FUN_00c027e0(), *DAT_00c0422c != '\0')) {
    FUN_00c02808();
    uVar4 = 2;
  }
  else {
    iVar2 = DAT_00c04234;
    uVar3 = DAT_00c04230 | param_1 << 8;
    *(undefined4 *)(DAT_00c04234 + 0x108) = param_2;
    *(uint *)(iVar2 + 0x104) = uVar3;
    *(uint *)(iVar2 + 0x104) = *(uint *)(iVar2 + 0x104) | 0x80000000;
    do {
    } while (*(int *)(iVar2 + 0x104) < 0);
    if ((*(uint *)(iVar2 + 0x110) & 0xf000) == 0) {
      uVar4 = 0;
      if (*pcVar1 != '\x01') {
        return 0;
      }
    }
    else {
      uVar4 = 1;
      if (*pcVar1 != '\x01') {
        return 1;
      }
    }
    FUN_00c02808();
  }
  return uVar4;
}



//#### FUNC 00c04238 size=80 instr=30 vfp=0 callers=2

uint FUN_00c04238(int param_1)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  
  pcVar1 = DAT_00c04288;
  if ((*DAT_00c04288 == '\x01') && (FUN_00c027e0(), *DAT_00c0428c != '\0')) {
    FUN_00c02808();
    return 0;
  }
  iVar2 = DAT_00c04294;
  *(uint *)(DAT_00c04294 + 0x104) = DAT_00c04290 | param_1 << 8;
  *(uint *)(iVar2 + 0x104) = *(uint *)(iVar2 + 0x104) | 0x80000000;
  do {
  } while (*(int *)(iVar2 + 0x104) < 0);
  uVar3 = *(uint *)(iVar2 + 0x10c);
  if (*pcVar1 == '\x01') {
    FUN_00c02808();
  }
  return uVar3 & 0xff;
}



//#### FUNC 00c04298 size=52 instr=17 vfp=0 callers=1

void FUN_00c04298(void)

{
  byte bVar1;
  uint uVar2;
  undefined4 extraout_r2;
  undefined4 in_r3;
  
  FUN_00c04180();
  uVar2 = FUN_00c04238(0);
  FUN_00c041bc(0,uVar2 & 0xf7);
  bVar1 = FUN_00c04238(0xd);
  FUN_00c041bc(0xd,bVar1 | 0x20);
  FUN_00c041bc(1,0xb0,extraout_r2,in_r3);
  return;
}



//#### FUNC 00c042cc size=84 instr=30 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c042d8: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c042dc) */

void FUN_00c042cc(void)

{
  *(undefined4 *)(DAT_00c04320 + 0x60) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c04394 size=22 instr=8 vfp=0 callers=2

void FUN_00c04394(uint param_1)

{
  *(int *)(DAT_00c043ac + ((param_1 >> 5) + 0x20) * 4) = 1 << (param_1 & 0x1f);
  return;
}



//#### FUNC 00c04420 size=20 instr=9 vfp=0 callers=1

void FUN_00c04420(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_00c04434;
  iVar3 = 0;
  do {
    iVar2 = iVar1 + iVar3;
    iVar3 = iVar3 + 1;
    *(undefined1 *)(iVar2 + 0x300) = 0xf0;
  } while (iVar3 != 0xf0);
  return;
}



//#### FUNC 00c04540 size=8 instr=3 vfp=0 callers=1

undefined4 FUN_00c04540(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  return uVar2;
}



//#### FUNC 00c04550 size=20 instr=10 vfp=0 callers=1

void FUN_00c04550(void)

{
  *DAT_00c04564 = 0;
  *DAT_00c04568 = DAT_00c0456c;
  *DAT_00c04570 = 1;
  return;
}



//#### FUNC 00c0457e size=138 instr=49 vfp=0 callers=1

/* WARNING: Removing unreachable block (ram,0x00c04446) */
/* WARNING: Removing unreachable block (ram,0x00c0444a) */
/* WARNING: Removing unreachable block (ram,0x00c04454) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0457e(int param_1)

{
  int *piVar1;
  uint uVar2;
  
  uVar2 = func_0x003ff820(4);
  piVar1 = DAT_00c045e4;
  uVar2 = uVar2 / DAT_00c045e8;
  DAT_00c045e4[3] = 0;
  piVar1[4] = 0;
  piVar1[1] = 0;
  piVar1[2] = 0;
  piVar1[5] = 0;
  piVar1[6] = 0x23;
  piVar1[7] = param_1;
  *piVar1 = uVar2 - 1;
  func_0x0040683c(*piVar1,piVar1[1],piVar1[2],piVar1[3],piVar1[4],piVar1[5],piVar1[6],piVar1[7]);
  if (piVar1[5] == 0) {
    _DAT_30000000 = _DAT_30000000 & 0xfffdffff;
    FUN_00c04394(0x19);
    return;
  }
  DAT_e000e419 = 0x90;
  return;
}



//#### FUNC 00c045ec size=8 instr=3 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c045ec(undefined4 param_1)

{
  *(undefined4 *)(DAT_00c045f4 + 0x10) = param_1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c045f8 size=208 instr=68 vfp=0 callers=1

void FUN_00c045f8(uint param_1,uint param_2,uint param_3,undefined4 param_4)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint local_28;
  uint local_24;
  uint local_20;
  undefined4 uStack_1c;
  
  local_28 = param_1;
  local_24 = param_2;
  local_20 = param_3;
  uStack_1c = param_4;
  FUN_00c045ec(0);
  func_0x00406944(&local_28,0x2120,0x10);
  iVar6 = (local_28 >> 0x10 & 0xff) * 0x10000 + (local_28 & 0xff000000) +
          (local_28 >> 8 & 0xff) * 0x100 + (local_28 & 0xff);
  iVar4 = (local_24 >> 0x10 & 0xff) * 0x10000 + (local_24 & 0xff000000) +
          (local_24 >> 8 & 0xff) * 0x100 + (local_24 & 0xff);
  iVar5 = (local_20 >> 0x10 & 0xff) * 0x10000 + (local_20 & 0xff000000) +
          (local_20 >> 8 & 0xff) * 0x100 + (local_20 & 0xff);
  uVar2 = FUN_00c0484c();
  piVar1 = DAT_00c046d8;
  if (uVar2 == 0) {
    func_0x00406944(iVar5,iVar6,iVar4);
  }
  else {
    func_0x00406aa4(0xffff);
    iVar3 = *piVar1;
    *(uint *)(iVar3 + 0x70) = *(uint *)(iVar3 + 0x70) | 2;
    *(uint *)(iVar3 + 0x74) = (uint)uVar2;
    func_0x00406944(iVar5,iVar6,iVar4);
    func_0x00406abc();
    iVar3 = *piVar1;
    *(uint *)(iVar3 + 0x70) = *(uint *)(iVar3 + 0x70) & 0xfffffffd;
  }
  func_0x00406944(iVar4 + iVar5,iVar6 + iVar4,DAT_00c046c8);
  func_0x00406944(DAT_00c046d4,DAT_00c046d0,DAT_00c046cc);
  return;
}



//#### FUNC 00c046dc size=2 instr=1 vfp=0 callers=0

void FUN_00c046dc(void)

{
  return;
}



//#### FUNC 00c046de size=204 instr=66 vfp=0 callers=1

void FUN_00c046de(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  
  disableIRQinterrupts();
  FUN_00c04394(7);
  func_0x003ffa28();
  func_0x0040d278();
  FUN_00c04298();
  FUN_00c042cc();
  func_0x00407e90();
  FUN_00c04420();
  FUN_00c04550();
  puVar1 = DAT_00c047ac;
  *DAT_00c047ac = param_1;
  puVar1[1] = param_2;
  FUN_00c0457e(param_2);
  FUN_00c045f8();
  iVar2 = DAT_00c047b0;
  FUN_00c023ce(0x14800,0x780);
  FUN_00c02406(0x14800,0);
  func_0x00406944(0x800000,0x2000,0x100);
  func_0x00406944(iVar2,0x80,4);
  func_0x00406944(iVar2 + 4,0x88);
  func_0x00406944(iVar2 + 8,0x8c,4);
  func_0x00406944(iVar2 + 0x10,0x90,4);
  func_0x00406944(iVar2 + 0xc,0x94,4);
  func_0x00406944(iVar2 + 0x14,*(undefined4 *)(iVar2 + 8),0x20);
  func_0x00406944(iVar2 + 0x34,*(int *)(iVar2 + 8) + 0x20,6);
  func_0x00406944(iVar2 + 0x3a,*(int *)(iVar2 + 8) + 0x26,4);
  FUN_00c045ec(1);
  return;
}



//#### FUNC 00c04814 size=24 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c04814(void)

{
  *DAT_00c0482c = DAT_00c04830;
  func_0x003fef94(0x1d);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c04834 size=48 instr=23 vfp=0 callers=3

undefined4 FUN_00c04834(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    return *(undefined4 *)(*DAT_00c0483c + 0x20);
  }
  if (param_1 == 1) {
    return *(undefined4 *)(*DAT_00c0483c + 0x24);
  }
  if (param_1 == 2) {
    return *(undefined4 *)(*DAT_00c0483c + 0x28);
  }
  if (param_1 == 3) {
    uVar1 = *(undefined4 *)(*DAT_00c0483c + 0x2c);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//#### FUNC 00c04840 size=64 instr=27 vfp=0 callers=1

void FUN_00c04840(int param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 == 0) {
    iVar1 = *DAT_00c04848;
    uVar2 = *(uint *)(iVar1 + 0x10) | 0x10;
  }
  else if (param_1 == 1) {
    iVar1 = *DAT_00c04848;
    uVar2 = *(uint *)(iVar1 + 0x10) | 0x20;
  }
  else if (param_1 == 2) {
    iVar1 = *DAT_00c04848;
    uVar2 = *(uint *)(iVar1 + 0x10) | 0x40;
  }
  else {
    if (param_1 != 3) {
      return;
    }
    iVar1 = *DAT_00c04848;
    uVar2 = *(uint *)(iVar1 + 0x10) | 0x80;
  }
  *(uint *)(iVar1 + 0x10) = uVar2;
  return;
}



//#### FUNC 00c0484c size=54 instr=19 vfp=0 callers=1

int FUN_00c0484c(void)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  FUN_00c04814();
  uVar2 = FUN_00c04834(0);
  uVar3 = FUN_00c04834(1);
  uVar1 = FUN_00c04834(0);
  *DAT_00c04884 = uVar1;
  FUN_00c04840(0);
  return ((uVar3 & 0xf) << 8 | (uVar2 & 0xffff) >> 8) + (uVar2 >> 0x10);
}



//#### FUNC 00c0489c size=158 instr=69 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c0489c(void)

{
  uint uVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  uint *puVar5;
  byte bVar6;
  undefined4 uVar7;
  int *unaff_r4;
  int unaff_r6;
  int unaff_r7;
  bool bVar8;
  undefined8 uVar9;
  
  bVar6 = thunk_FUN_00c050a0();
  pbVar3 = DAT_00c04928;
  *DAT_00c04928 = bVar6;
  puVar5 = DAT_00c04938;
  if (*pbVar3 < 5) goto LAB_00c048c6;
  bVar6 = pbVar3[1];
  if (bVar6 == 1) {
    if ((*pbVar3 == 7) || (*pbVar3 == 9)) goto LAB_00c048c6;
    uVar7 = DAT_00c0492c;
  }
  else if (bVar6 == 2) {
    if (*pbVar3 == 7) goto LAB_00c048c6;
    uVar7 = DAT_00c04934;
  }
  else {
    if ((((bVar6 != 3) || (*pbVar3 == 8)) || (*pbVar3 == 9)) || (*pbVar3 == 7)) goto LAB_00c048c6;
    uVar9 = func_0x0040d2b6();
    uVar1 = (int)((ulonglong)uVar9 >> 0x20) - puVar5[1];
    uVar2 = (uint)((uint)uVar9 < *puVar5);
    bVar8 = uVar1 == uVar2;
    if (uVar1 == uVar2) {
      bVar8 = (uint)uVar9 - *puVar5 <= DAT_00c0493c;
    }
    if (bVar8) goto LAB_00c048c6;
    uVar9 = func_0x0040d2b6();
    *(undefined8 *)puVar5 = uVar9;
    uVar7 = DAT_00c04940;
  }
  FUN_00c02544(uVar7);
LAB_00c048c6:
  pbVar4 = DAT_00c04930;
  bVar6 = *pbVar3;
  *DAT_00c04930 = bVar6;
  *unaff_r4 = *pbVar3 - 3;
  unaff_r4[1] = (int)pbVar4;
  unaff_r4[2] = (uint)bVar6;
  unaff_r4[3] = unaff_r6;
  unaff_r4[4] = unaff_r7;
  *(char *)(unaff_r7 + 0x1b) = (char)unaff_r7;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c049a0 size=50 instr=20 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c049a0(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  uint unaff_r4;
  int unaff_r5;
  
  uVar1 = param_1 << 0x15;
  while( true ) {
    *(char *)(unaff_r5 + 1) = (char)(unaff_r4 >> 8);
    uVar1 = uVar1 + 1;
    if (param_1 <= (uVar1 & 0xff)) break;
    *(char *)(param_2 + uVar1 * 2) = (char)*(undefined2 *)(param_3 + uVar1 * 2);
    unaff_r4 = (uint)*(ushort *)(param_3 + uVar1 * 2);
    unaff_r5 = param_2 + uVar1 * 2;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c049b0 size=154 instr=66 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c049b0(undefined4 param_1,uint param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 < 0x1b) {
    if ((int)((_DAT_00c04a4c >> (param_2 & 0xff)) << 0x1f) < 0) {
      return true;
    }
    if (param_2 == 0x11) {
      iVar2 = func_0x01012f64();
      if (iVar2 == 0) {
        return false;
      }
      if ((((int)((uint)*(byte *)(iVar2 + 9) << 0x19) < 0) &&
          ((*(byte *)(iVar2 + 9) & 0xc0) != 0xc0)) &&
         (iVar3 = func_0x0040848c(), (uint)(iVar3 - *(int *)(iVar2 + 0x18)) < 0x1400)) {
        return true;
      }
      bVar1 = *(byte *)(iVar2 + 9) & 0x20;
      if ((*(byte *)(iVar2 + 9) & 0x20) != 0) {
        iVar3 = func_0x0040848c();
        bVar1 = (uint)(iVar3 - *(int *)(iVar2 + 0x14)) < 0x1194;
      }
      return (bool)bVar1;
    }
  }
  if ((param_2 == 0x14) && (iVar2 = func_0x01012f64(param_1), iVar2 != 0)) {
    if (*(char *)(_DAT_00c04a50 + 3) == '\0') {
      return false;
    }
    if ((*(ushort *)(iVar2 + 8) & 0x1c80) == 0x80) {
      iVar3 = func_0x0040848c();
      return (uint)(iVar3 - *(int *)(iVar2 + 0x18)) < 0x1400;
    }
  }
  return false;
}



//#### FUNC 00c04a54 size=136 instr=54 vfp=0 callers=0

void FUN_00c04a54(undefined2 *param_1)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  byte *pbVar4;
  
  cVar1 = *(char *)(param_1 + 0xe);
  if (cVar1 == '\x19') {
    if (*(char *)((int)param_1 + 0x25) != '\0') {
      return;
    }
    if (*(short *)((int)param_1 + 0x1f) != 0) {
      iVar3 = func_0x0101b714();
      if (iVar3 == 0) {
        return;
      }
      *(undefined1 *)(param_1 + 0xe) = 0x1a;
      return;
    }
  }
  else {
    if (cVar1 != '\x1b') {
      if (cVar1 != '\x15') {
        return;
      }
      iVar3 = func_0x01014290(param_1 + 1,*param_1,0);
      if (iVar3 == 0) {
        return;
      }
      *(undefined1 *)(param_1 + 0xe) = 0x16;
      uVar2 = func_0x0040848c();
      *(undefined1 *)((int)param_1 + 0x1d) = uVar2;
      return;
    }
    iVar3 = FUN_00c05ac0(param_1 + 1,1);
    if (iVar3 != 0) {
      if (-1 < (int)((uint)*(byte *)(iVar3 + 9) << 0x19)) {
        return;
      }
      pbVar4 = (byte *)FUN_00c052a4(param_1 + 1);
      if (pbVar4 != (byte *)0x0) {
        *pbVar4 = *pbVar4 | 8;
      }
      func_0x01013904(iVar3);
      func_0x01012f9a();
    }
  }
  *(undefined1 *)(param_1 + 0xe) = 0;
  *(undefined1 *)((int)param_1 + 0xf) = 0;
  return;
}



//#### FUNC 00c04c48 size=80 instr=28 vfp=0 callers=0

void FUN_00c04c48(undefined2 *param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x17) == '\x15') {
    iVar2 = func_0x01015144(param_1 + 1,*param_1);
    if (iVar2 != 0) {
      *(undefined1 *)(param_1 + 0x17) = 0x16;
      uVar1 = func_0x0040848c();
      *(undefined1 *)((int)param_1 + 0x2f) = uVar1;
    }
  }
  else {
    if (*(char *)(param_1 + 0x17) != '\x19') {
      return;
    }
    if (param_1[0x1a] == 0) {
      *(undefined1 *)(param_1 + 0x17) = 0;
    }
    else {
      iVar2 = func_0x0101b714();
      if (iVar2 != 0) {
        *(undefined1 *)(param_1 + 0x17) = 0x1a;
      }
    }
  }
  return;
}



//#### FUNC 00c04c98 size=94 instr=34 vfp=0 callers=0

void FUN_00c04c98(undefined2 *param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  if (*(char *)((int)param_1 + 0x25) == '\x15') {
    iVar2 = func_0x01014290(param_1 + 1,*param_1,1);
    if (iVar2 != 0) {
      *(undefined1 *)((int)param_1 + 0x25) = 0x16;
      uVar1 = func_0x0040848c();
      *(undefined1 *)(param_1 + 0x13) = uVar1;
    }
  }
  else {
    if (*(char *)((int)param_1 + 0x25) != '\x19') {
      return;
    }
    if (*(char *)(param_1 + 0x17) == '\0') {
      if (param_1[0x14] == 0) {
        *(undefined1 *)((int)param_1 + 0x25) = 0;
      }
      else {
        iVar2 = func_0x0101b714();
        if (iVar2 != 0) {
          *(undefined1 *)((int)param_1 + 0x25) = 0x1a;
        }
      }
    }
  }
  return;
}



//#### FUNC 00c04d7c size=40 instr=19 vfp=0 callers=1

int FUN_00c04d7c(uint param_1)

{
  int iVar1;
  
  if (*(char *)(DAT_00c04da4 + 0xf) == '\0') {
    return 0;
  }
  if (*(ushort *)(DAT_00c04da4 + 0x1f) == param_1) {
    iVar1 = 0;
  }
  else {
    if (*(ushort *)(DAT_00c04da4 + 0x28) != param_1) {
      return 0;
    }
    iVar1 = 1;
  }
  return iVar1 * 9 + 0x1c + DAT_00c04da4;
}



//#### FUNC 00c04da8 size=2 instr=1 vfp=0 callers=1

void FUN_00c04da8(void)

{
  return;
}



//#### FUNC 00c04daa size=440 instr=183 vfp=0 callers=0

int FUN_00c04daa(void)

{
  byte bVar1;
  ushort uVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  ushort uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint local_34;
  uint local_30;
  undefined2 local_2c;
  
  iVar5 = DAT_00c04f64;
  iVar4 = FUN_00c04d7c(*(undefined2 *)(DAT_00c04f64 + 4));
  if (iVar4 == 0) {
    return 2;
  }
  if (*(char *)(iVar4 + 2) == '\0') {
    iVar5 = func_0x01014a18();
    if (iVar5 == 0) {
      return 2;
    }
    return iVar5;
  }
  if (*(char *)(iVar4 + 2) != '\x01') {
    return 2;
  }
  if (*(char *)(*(int *)(iVar4 + 5) + 0x4d) == '\0') {
    if (*(char *)(*(int *)(iVar5 + 8) + 0xe) == -100) {
      iVar4 = 0xd;
    }
    else {
      iVar4 = 0xc;
    }
  }
  else {
    iVar4 = 0xd;
  }
  FUN_00c04da8(DAT_00c04f64,iVar4);
  if (*DAT_00c04f68 == '\0') {
    return 2;
  }
  iVar6 = FUN_00c03a24();
  puVar3 = DAT_00c04f6c;
  if (iVar6 == 0) {
    *(undefined1 *)(DAT_00c04f70 + 0x1d) = 1;
    iVar5 = *(int *)(iVar5 + 8);
    puVar3[4] = 0;
    puVar3[3] = CONCAT11(*(undefined1 *)(iVar5 + 2),*(undefined1 *)(iVar5 + 3));
  }
  else {
    *(undefined1 *)(DAT_00c04f70 + 0x1d) = 0;
    iVar10 = iVar4 + 1;
    iVar6 = *(int *)(iVar5 + 8);
    uVar9 = puVar3[3];
    if (*(char *)(iVar6 + iVar10) == -100) {
      uVar12 = (uint)*(byte *)(iVar6 + iVar4);
      uVar8 = (int)(*(byte *)((int)puVar3 + 5) + uVar12 + 1) >> 1;
      uVar2 = CONCAT11(*(undefined1 *)(iVar6 + 2),*(undefined1 *)(iVar6 + 3));
      if (7 < uVar8) {
        uVar8 = 7;
      }
      *(char *)((int)puVar3 + 5) = (char)uVar8;
      if (uVar9 == uVar2) {
        return 2;
      }
      if (100 < *puVar3) {
        *(undefined1 *)(puVar3 + 5) = 1;
      }
      if ((char)puVar3[5] == '\x01') {
        uVar8 = (uint)(ushort)(~uVar9 + uVar2);
        if (999 < uVar8 - 1) {
          uVar8 = 0;
        }
        *puVar3 = *puVar3 + (ushort)*(byte *)((int)puVar3 + 5) * (short)uVar8;
      }
      else {
        uVar8 = 0;
      }
      uVar9 = *(ushort *)(iVar5 + 6);
      puVar3[3] = uVar2;
      uVar11 = (int)((uint)uVar9 - iVar10) / (int)uVar12;
      if (0x76 < uVar11) {
        uVar11 = 0x77;
      }
      bVar1 = *(byte *)((int)puVar3 + 5);
      FUN_00c03acc();
      uVar7 = FUN_00c03ab4();
      if (uVar7 < uVar11 * uVar12) {
        puVar3[4] = 10;
      }
      uVar9 = puVar3[4];
      if (uVar9 != 0) {
LAB_00c04f3e:
        puVar3[4] = uVar9 - 1;
        return 2;
      }
      uVar8 = uVar8 * bVar1;
      uVar12 = 0;
      while( true ) {
        if ((uint)*(byte *)(*(int *)(iVar5 + 8) + iVar4) <= (uVar12 & 0xff)) break;
        local_2c = (undefined2)uVar11;
        local_34 = (uint)uVar9;
        local_30 = uVar8;
        FUN_00c03a30(*(int *)(iVar5 + 8) + uVar11 * (uVar12 & 0xff) + iVar10,&local_34);
        *puVar3 = *puVar3 + 1;
        uVar8 = 0;
        uVar12 = uVar12 + 1;
      }
    }
    else {
      uVar2 = CONCAT11(*(undefined1 *)(iVar6 + 2),*(undefined1 *)(iVar6 + 3));
      *(undefined1 *)((int)puVar3 + 5) = 1;
      if (uVar9 == uVar2) {
        return 2;
      }
      if (100 < *puVar3) {
        *(undefined1 *)(puVar3 + 5) = 1;
      }
      if ((char)puVar3[5] == '\x01') {
        uVar8 = (uint)(ushort)(~uVar9 + uVar2);
        if (999 < uVar8 - 1) {
          uVar8 = 0;
        }
        *puVar3 = *puVar3 + (short)uVar8;
      }
      else {
        uVar8 = 0;
      }
      puVar3[3] = uVar2;
      FUN_00c03acc();
      uVar12 = FUN_00c03ab4();
      uVar11 = *(ushort *)(iVar5 + 6) - 0xc;
      if (uVar12 < uVar11) {
        puVar3[4] = 10;
      }
      uVar9 = puVar3[4];
      local_34 = (uint)uVar9;
      if (local_34 != 0) goto LAB_00c04f3e;
      local_2c = (undefined2)uVar11;
      local_30 = uVar8;
      FUN_00c03a30(*(int *)(iVar5 + 8) + 0xc,&local_34);
      *puVar3 = *puVar3 + 1;
    }
  }
  func_0x00407b54(*DAT_00c04f74);
  return 2;
}



//#### FUNC 00c04f88 size=10 instr=4 vfp=0 callers=1

uint FUN_00c04f88(void)

{
  return (*(byte *)(DAT_00c04f94 + 8) & 0x1f) >> 4;
}



//#### FUNC 00c04f98 size=14 instr=6 vfp=0 callers=1

bool FUN_00c04f98(void)

{
  return *(char *)(DAT_00c04fa8 + 0x24) != '\0';
}



//#### FUNC 00c04fac size=194 instr=82 vfp=0 callers=1

undefined4 FUN_00c04fac(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  bool bVar9;
  
  iVar4 = DAT_00c05074;
  uVar3 = *DAT_00c05070 & 0x3f;
  uVar7 = uVar3;
  uVar8 = uVar3;
  uVar2 = uVar3;
  if ((*DAT_00c05070 & 0x3f) != 0) {
    uVar2 = FUN_00c0521a(DAT_00c05074);
    uVar6 = (ushort)*(byte *)(iVar4 + 0x53);
    bVar1 = *(byte *)(iVar4 + 0x56);
    if (uVar6 == 4) {
      uVar6 = 0;
    }
    if (*(byte *)(iVar4 + 0x55) - 2 < 2) {
      uVar8 = 1;
LAB_00c04fe8:
      uVar7 = 0;
      if (*(char *)(iVar4 + 0x52) != '\0') {
        uVar7 = 1;
      }
    }
    else {
      uVar8 = 0;
      uVar7 = 1;
      if (*(byte *)(iVar4 + 0x55) != 1) goto LAB_00c04fe8;
    }
    uVar3 = FUN_00c05ba0(DAT_00c05078);
    uVar3 = (uVar2 | uVar3) & 0xff;
    uVar2 = uVar6 | bVar1;
  }
  iVar4 = DAT_00c0507c;
  bVar9 = uVar3 != 0;
  bVar1 = *(byte *)(DAT_00c0507c + 3);
  if (bVar9 <= bVar1 && (bool)bVar1 != bVar9) {
    uVar5 = DAT_00c05080;
  }
  else {
    if (bVar9 <= bVar1) goto LAB_00c05016;
    uVar5 = DAT_00c05084;
  }
  FUN_00c02544(uVar5);
LAB_00c05016:
  *(bool *)(iVar4 + 3) = bVar9;
  if (uVar3 == 0) {
    iVar4 = FUN_00c04f88();
    if (iVar4 == 0) {
      uVar5 = 1;
    }
    else {
      uVar5 = 4;
    }
  }
  else if (uVar8 == 0) {
    if (uVar7 == 0) {
      if (uVar2 == 0) {
        if ((*DAT_00c05088 == '\0') && (*DAT_00c0508c == '\0')) {
          if (*DAT_00c05090 == -1) {
            uVar5 = 6;
          }
          else {
            uVar5 = 5;
          }
        }
        else {
          uVar5 = 6;
        }
      }
      else {
        uVar5 = 9;
      }
    }
    else {
      uVar5 = 7;
    }
  }
  else {
    uVar5 = 8;
  }
  return uVar5;
}



//#### FUNC 00c050a0 size=42 instr=19 vfp=0 callers=1

undefined1 FUN_00c050a0(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  
  if (*DAT_00c050cc == '\0') {
    DAT_00c050d0[3] = 0;
    uVar2 = 0;
  }
  else {
    iVar3 = FUN_00c04f98();
    puVar1 = DAT_00c050d0;
    if (iVar3 == 0) {
      if (DAT_00c050d0[1] != '\0') {
        DAT_00c050d0[1] = 0;
        uVar2 = FUN_00c04fac();
        *puVar1 = uVar2;
      }
      uVar2 = *puVar1;
    }
    else {
      uVar2 = 3;
    }
  }
  return uVar2;
}



//#### FUNC 00c050d4 size=4 instr=1 vfp=0 callers=1

undefined1 thunk_FUN_00c050a0(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  
  if (*DAT_00c050cc == '\0') {
    DAT_00c050d0[3] = 0;
    uVar2 = 0;
  }
  else {
    iVar3 = FUN_00c04f98();
    puVar1 = DAT_00c050d0;
    if (iVar3 == 0) {
      if (DAT_00c050d0[1] != '\0') {
        DAT_00c050d0[1] = 0;
        uVar2 = FUN_00c04fac();
        *puVar1 = uVar2;
      }
      uVar2 = *puVar1;
    }
    else {
      uVar2 = 3;
    }
  }
  return uVar2;
}



//#### FUNC 00c0521a size=2 instr=1 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c0521a(void)

{
  int unaff_r6;
  
  *(int *)(unaff_r6 * 2) = unaff_r6;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c052a4 size=268 instr=127 vfp=2 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c0538c) */
/* WARNING: Removing unreachable block (ram,0x00c053c0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c052a4(uint param_1,undefined4 param_2,undefined4 param_3,uint *param_4)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int extraout_r1;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  uint extraout_r2;
  uint extraout_r2_00;
  uint *puVar7;
  int extraout_r3;
  uint *extraout_r3_00;
  int unaff_r4;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  int *piVar11;
  uint uVar12;
  uint uVar13;
  int unaff_r9;
  int unaff_r10;
  bool bVar14;
  bool bVar15;
  undefined4 in_cr5;
  undefined8 unaff_d12;
  undefined8 unaff_d15;
  undefined8 uVar16;
  uint in_stack_0000000c;
  undefined1 uStack00000149;
  undefined4 in_stack_0000016c;
  undefined4 *in_stack_00000170;
  uint in_stack_00000178;
  undefined4 uStack0000017c;
  undefined1 uStack000001c8;
  undefined4 *in_stack_000003e0;
  undefined1 auStack_7ffffffe [2];
  uint auStack_7ffffffc [536870911];
  
  *(short *)(unaff_r4 + 0x3a) = (short)param_4;
  puVar4 = (uint *)((int)register0x00000054 + 0x228);
  VectorMax(unaff_d15,unaff_d12,2,1);
  puVar10 = (undefined4 *)*param_4;
  uVar13 = param_4[2];
  puVar7 = param_4 + 3;
  iVar5 = param_1 + param_4[1];
  bVar15 = SBORROW4((int)puVar4,0xdf);
  puVar2 = &uStack00000149;
  iVar9 = (int)register0x00000054 + 0x390;
  if (iVar5 != 0) {
    software_bkpt(0x4e);
    *(int *)(*(byte *)(iVar5 + (int)puVar10) + 0x5c) = iVar5;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar12 = uVar13 & 0xff;
  uVar6 = 0;
LAB_00c052dc:
  bVar14 = (int)puVar2 < 0;
  software_interrupt(0xd3);
  *puVar4 = param_1;
  puVar4[1] = uVar6;
  puVar4[2] = (uint)puVar7;
  puVar4[3] = (uint)puVar4;
  puVar4[4] = (uint)puVar10;
  puVar4[5] = uVar12;
  iVar5 = (int)register0x00000054 + 0x324;
  puVar8 = (undefined4 *)((unaff_r9 << 4) >> 0x10);
  uVar6 = (int)register0x00000054 + 0x348;
  do {
    if (bVar14 == bVar15) {
      *(undefined4 **)(iVar5 + 0x6c) = puVar8;
      param_1 = param_1 >> 1;
    }
    else {
      puVar8 = (undefined4 *)(uint)*(ushort *)(iVar9 + 0x28);
    }
    *(short *)(iVar9 + 0x20) = (short)iVar5;
    do {
      bVar15 = SCARRY4((uint)*(ushort *)(uVar13 + 0x1a),0x4f);
      puVar3 = (undefined4 *)(*(ushort *)(uVar13 + 0x1a) + 0x4f);
      uVar12 = 0xc05444;
      puVar10 = (undefined4 *)(uint)*(ushort *)(uVar6 + param_1);
      puVar1 = puVar3;
      if (param_1 == 0) goto LAB_00c05348;
      iVar9 = puVar10[2];
      uVar16 = func_0x00aad40a(param_1,puVar3,*puVar10,puVar10[1]);
      *(char *)(extraout_r2 + 0x1d) = (char)iVar9;
      *(char *)(iVar9 + 8) = (char)&uStack000001c8;
      *(char *)(iVar9 + -0x60) = (char)&uStack000001c8;
      uVar12 = (uint)*(ushort *)((int)uVar16 + 0x22);
      uVar13 = (uint)*(byte *)((int)((ulonglong)uVar16 >> 0x20) + 0x17);
      unaff_r9 = extraout_r3 + 0x43f;
      bVar15 = SCARRY4(uVar12,uVar13);
      if (uVar12 + uVar13 != 0) {
        halt_baddata();
      }
      puVar8 = &uStack0000017c;
      uVar12 = (int)register0x00000054 + 0x2f8;
      param_1 = _DAT_00c053e0;
      uVar6 = extraout_r2;
      uVar13 = in_stack_00000178;
    } while (extraout_r3 + 0xdaU >> 0x1c == 0);
    puVar8 = (undefined4 *)(extraout_r3 + 0xdaU >> 0x19);
    puVar3 = in_stack_00000170;
    puVar10 = in_stack_000003e0;
    puVar1 = puVar8;
LAB_00c05348:
    uVar13 = puVar8[1];
    software_bkpt(0x23);
    if (puVar1 != (undefined4 *)0x0 && !bVar15) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    func_0x00ad2502(*puVar8,puVar3);
    *(int *)extraout_r1 = extraout_r1;
    *(uint *)(extraout_r1 + 4) = extraout_r2_00;
    *(uint **)(extraout_r1 + 8) = extraout_r3_00;
    *(undefined4 **)(extraout_r1 + 0xc) = puVar10;
    *(uint *)(extraout_r1 + 0x10) = uVar12;
    software_interrupt(0x6d);
    bVar15 = false;
    iVar9 = extraout_r2_00 << 5;
    param_1 = (int)puVar10 >> 0x12;
    coprocessor_loadlong(0,in_cr5,unaff_r10 + -0x240);
    puVar4 = (uint *)((int)register0x00000054 + 0x200);
    puVar2 = (undefined1 *)0x0;
    uVar6 = extraout_r2_00;
    puVar7 = extraout_r3_00;
    if (param_1 == 0) goto LAB_00c052dc;
    piVar11 = (int *)((uint)puVar10 | (uint)extraout_r3_00);
    if ((int)piVar11 < 1) {
      uVar13 = *(uint *)(param_1 + 0x74);
      puVar4 = *(uint **)((int)extraout_r3_00 + (0x14 - in_stack_0000000c));
      *puVar4 = param_1;
      puVar4[1] = (uint)puVar4;
      puVar4[2] = param_1 << 0x10;
      puVar4[3] = (uint)extraout_r3_00;
      puVar4[4] = uVar13;
      puVar4[5] = in_stack_0000000c;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    iVar9 = *piVar11;
    puVar8 = (undefined4 *)piVar11[1];
    iVar5 = piVar11[2];
    *(undefined4 **)(uVar13 + 0x78) = puVar8;
    bVar14 = false;
    if ((int)piVar11 < 0) {
      uRam00000092 = 0x92;
      uRam00c0576c = 0x92;
      uRam00c05774 = 0xc0576c;
      uRam00000096 = extraout_r2_00;
      puRam0000009a = puVar8;
      iRam0000009e = iVar5;
      uRam000000a2 = uVar13;
      iRam00c05770 = iVar5;
      *(int *)(((int)register0x00000054 + 0x278) * 0x200 + iVar9) = (int)register0x00000054 + 0x278;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}



//#### FUNC 00c055f0 size=60 instr=29 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c05612) */

void FUN_00c055f0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int unaff_r4;
  undefined4 unaff_r5;
  int unaff_r6;
  int iVar1;
  undefined4 uVar2;
  undefined1 *in_stack_00000150;
  undefined4 in_stack_00000154;
  undefined4 in_stack_00000158;
  undefined4 in_stack_00000160;
  undefined4 *in_stack_00000164;
  
  uVar2 = *(undefined4 *)(unaff_r6 + 0x68);
  *(short *)(param_4 + 2) = (short)(unaff_r4 + -0x8f);
  *(int *)param_1 = param_1;
  *(undefined4 *)(param_1 + 4) = 0xf7;
  *(undefined4 *)(param_1 + 8) = param_3;
  *(int *)(param_1 + 0xc) = unaff_r4 + -0x8f;
  *(undefined4 *)(param_1 + 0x10) = unaff_r5;
  *(int *)(param_1 + 0x14) = unaff_r6;
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  *(undefined4 *)(param_1 + 0x40) = uVar2;
  *(char *)(param_1 + 0xf3) = (char)unaff_r6;
  in_stack_00000164[5] = in_stack_00000154;
  uRam0000003a = (undefined2)in_stack_00000160;
  *in_stack_00000150 = 3;
  iVar1 = (int)cRam00000d6f;
  *in_stack_00000164 = 0x18;
  in_stack_00000164[1] = in_stack_00000158;
  in_stack_00000164[2] = in_stack_00000160;
  in_stack_00000164[3] = iVar1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c05ac0 size=34 instr=17 vfp=0 callers=1

undefined8
FUN_00c05ac0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined8 param_5
            )

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int unaff_r4;
  undefined4 uVar4;
  int unaff_r6;
  int *unaff_r7;
  int in_stack_00000210;
  
  bVar1 = *(byte *)(unaff_r6 + 0x12);
  *(uint *)(unaff_r4 + 0x78) = (uint)bVar1;
  *(ushort *)(param_4 + 0x1c) = (ushort)bVar1;
  *unaff_r7 = unaff_r4;
  unaff_r7[1] = unaff_r6;
  unaff_r7[2] = (int)unaff_r7;
  iVar2 = *(int *)(in_stack_00000210 + 4);
  uVar4 = *(undefined4 *)(in_stack_00000210 + 8);
  uVar3 = (uint)(in_stack_00000210 + 0xc) >> 0x1b;
  *(int *)(in_stack_00000210 + 0xc) = unaff_r7[4];
  *(undefined4 *)(in_stack_00000210 + 0x10) = param_3;
  *(uint *)(in_stack_00000210 + 0x14) = uVar3;
  *(undefined4 *)(in_stack_00000210 + 0x18) = uVar4;
  *(int **)(in_stack_00000210 + 0x1c) = unaff_r7;
  *(int *)iVar2 = iVar2;
  *(uint *)(iVar2 + 4) = uVar3;
  *(undefined4 *)(iVar2 + 8) = uVar4;
  *(int *)(iVar2 + 0xc) = (int)unaff_r7 << 0x16;
  *(int **)(iVar2 + 0x10) = unaff_r7;
  return param_5;
}



//#### FUNC 00c05ba0 size=78 instr=38 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c05ba0(int param_1)

{
  char cVar1;
  int extraout_r3;
  int unaff_r4;
  int iVar2;
  int unaff_r5;
  int iVar3;
  int unaff_r7;
  undefined1 in_stack_0000006c;
  
  cVar1 = *(char *)((int)*(short *)(param_1 + unaff_r4) + param_1 + unaff_r7);
  *(short *)((unaff_r5 >> 0x1f) + 0x2c) = (short)(param_1 + unaff_r7);
  iVar3 = unaff_r7 + unaff_r5;
  *(short *)(*(ushort *)(cVar1 + 0x1c) + 6) = (short)cVar1;
  func_0xffed282a();
  iVar2 = cVar1 + 0x97;
  *(int *)(extraout_r3 + -0x66) = iVar3;
  if (-1 < iVar2) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (unaff_r7 == 0) {
    iVar2 = *(int *)(extraout_r3 + -0x9e);
    iVar3 = *(int *)(extraout_r3 + -0x9a);
    unaff_r7 = *(int *)(extraout_r3 + -0x92);
    *(undefined4 *)(DAT_00c05f48 + 0x70) = *(undefined4 *)(extraout_r3 + -0xa2);
  }
  *(int *)(iVar2 + -0x14) = iVar3;
  *(undefined1 *)(iVar2 + -0x18 + unaff_r7) = in_stack_0000006c;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c08b76 size=10 instr=5 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c08b76(void)

{
  int unaff_r4;
  int unaff_r6;
  
  *(int *)(unaff_r6 + unaff_r4) = unaff_r4;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c08de2 size=98 instr=46 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c08cf6) */
/* WARNING: Removing unreachable block (ram,0x00c08cf8) */
/* WARNING: Removing unreachable block (ram,0x00c08d36) */

void FUN_00c08de2(undefined4 param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  int unaff_r4;
  int *unaff_r5;
  int unaff_r6;
  int unaff_r7;
  undefined4 unaff_r8;
  char in_CY;
  undefined4 in_cr3;
  undefined4 in_cr11;
  
  if (in_CY == '\0') {
    *(undefined4 *)(param_2 + 0xea) = param_3;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  bVar1 = *(byte *)(unaff_r7 + 7);
  *(byte *)((int)unaff_r5 + (uint)bVar1) = bVar1;
  *unaff_r5 = bVar1 - 0x72;
  unaff_r5[1] = 0;
  unaff_r5[2] = 0;
  unaff_r5[3] = unaff_r4;
  unaff_r5[4] = (uint)*(ushort *)((int)unaff_r5 + 0x22);
  coprocessor_moveto(3,0,6,unaff_r8,in_cr11,in_cr3);
  uRam00c08d68 = 0;
  iRam00c08d6c = (int)*(short *)(unaff_r6 + (short)unaff_r5[0x30235f]);
  iRam00c08d70 = (int)(short)unaff_r5[0x30235f];
  uRam00c08d74 = (uint)bRam00000066;
  iRam00c08d78 = unaff_r6;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c08e20 size=62 instr=29 vfp=1 callers=0
// falhou

//#### FUNC 00c09034 size=16 instr=8 vfp=0 callers=0

void FUN_00c09034(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  int *piVar2;
  int iVar3;
  int unaff_r7;
  int iVar4;
  
  iVar3 = *(int *)(unaff_r7 + 0xc);
  iVar4 = *(int *)(unaff_r7 + 0x10);
  piVar2 = *(int **)(param_1 + 0x34);
  *(undefined4 *)(param_1 * 2) = param_4;
  *piVar2 = param_1;
  piVar2[1] = (int)piVar2;
  piVar2[2] = iVar3;
  piVar2[3] = iVar4;
                    /* WARNING: Does not return */
  pcVar1 = (code *)software_udf(0xf3,0xc09042);
  (*pcVar1)();
}



//#### FUNC 00c091cc size=4 instr=1 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void thunk_EXT_FUN_0040d3ac(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c09724 size=6 instr=3 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c09724(void)

{
  return *_DAT_00c0972c;
}



//#### FUNC 00c0978c size=6 instr=3 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c0978c(void)

{
  return *_DAT_00c09794;
}



//#### FUNC 00c09a30 size=18 instr=7 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c09a30(uint param_1)

{
  if (param_1 < 4) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c09bb4 size=6 instr=2 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c09bb4(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c09bec size=2 instr=1 vfp=0 callers=0

void FUN_00c09bec(void)

{
  return;
}



//#### FUNC 00c09c48 size=80 instr=38 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_00c09c48(undefined4 param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_r4;
  int *piVar5;
  undefined4 unaff_r5;
  undefined4 *unaff_r6;
  int *piVar6;
  undefined8 uVar7;
  uint in_stack_00000004;
  uint *in_stack_00000008;
  
  uVar2 = *_DAT_00c09c54;
  *unaff_r6 = param_1;
  unaff_r6[1] = unaff_r4;
  unaff_r6[2] = unaff_r5;
  piVar6 = unaff_r6 + 3;
  uVar4 = uVar2 << 0x18 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18;
  param_2 = param_2 + *(int *)((int)piVar6 + uVar2);
  if (param_2 < 0) {
    iVar3 = *(int *)(in_stack_00000004 + 0x2c);
    unaff_r6[0x1e] = (int)in_stack_00000008 * 0x100000;
    piVar5 = (int *)(uint)*(ushort *)(uVar4 + 0x10);
    *in_stack_00000008 = (uint)piVar6 >> 0x17;
    in_stack_00000008[1] = in_stack_00000004;
    in_stack_00000008[2] = uVar4;
    in_stack_00000008[3] = (uint)piVar5;
    in_stack_00000008[4] = (uint)piVar6;
    in_stack_00000008[5] = (uint)in_stack_00000008;
    *piVar6 = (int)in_stack_00000008 * 0x100000 + 0x62;
    unaff_r6[4] = iVar3;
    unaff_r6[5] = in_stack_00000004;
    unaff_r6[6] = piVar5;
    unaff_r6[7] = piVar6;
    unaff_r6[8] = in_stack_00000008;
    uVar1 = *(ushort *)(((uint)piVar6 >> 0x17) + 4);
    *piVar5 = iVar3 + 0x22;
    piVar5[1] = (uint)uVar1;
    piVar5[2] = in_stack_00000004;
    piVar5[3] = (int)piVar5;
    piVar5[4] = (int)piVar6;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  iVar3 = *(int *)(param_2 + 0x14);
  if (iVar3 == 0) {
    return 0;
  }
                    /* WARNING: Could not recover jumptable at 0x00c091e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar7 = (**(code **)(iVar3 + 0x18))();
  return uVar7;
}



//#### FUNC 00c09c6c size=42 instr=16 vfp=0 callers=0

void FUN_00c09c6c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_18 = 0;
  uStack_14 = 0;
  uStack_10 = param_3;
  iVar1 = func_0x00407afc(*(undefined4 *)(param_1 + 0xe8),&uStack_18,param_2);
  if (iVar1 == 1) {
    func_0x0101e950(param_1,uStack_18,uStack_14);
  }
  return;
}



//#### FUNC 00c0a900 size=2 instr=1 vfp=0 callers=0

void FUN_00c0a900(void)

{
  return;
}



//#### FUNC 00c0a902 size=2 instr=1 vfp=0 callers=0

void FUN_00c0a902(void)

{
  return;
}



//#### FUNC 00c0a954 size=56 instr=21 vfp=0 callers=1

void FUN_00c0a954(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  longlong lVar2;
  longlong lVar3;
  
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  uVar1 = DAT_00c0a98c;
  lVar2 = (**(code **)(param_1 + 0x40))();
  lVar3 = (ulonglong)*(uint *)(param_1 + 0x30) * (ulonglong)uVar1;
  lVar3 = func_0x003da630((int)lVar3,
                          uVar1 * *(int *)(param_1 + 0x34) + (int)((ulonglong)lVar3 >> 0x20),
                          *(undefined4 *)(param_1 + 0x4c),0,param_4);
  *(longlong *)(param_1 + 0x38) = lVar2 - lVar3;
  *(int *)(param_1 + 0x50) = (int)lVar2;
  return;
}



//#### FUNC 00c0a990 size=36 instr=10 vfp=0 callers=1

void FUN_00c0a990(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 0x30);
  *(uint *)(param_1 + 0x30) = uVar2 + param_2;
  *(uint *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + (uint)CARRY4(uVar2,param_2);
  func_0x003e8eb6();
  uVar1 = func_0x003e8ea6();
  *(undefined4 *)(param_1 + 0x44) = uVar1;
  return;
}



//#### FUNC 00c0a9b4 size=114 instr=45 vfp=0 callers=0

void FUN_00c0a9b4(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_20;
  int local_1c;
  int iStack_18;
  
  if (((param_1 != 0) && (*(byte *)(param_1 + 0x62) != 0)) && (*(byte *)(param_1 + 99) != 0)) {
    uVar3 = param_3 * (int)(short)(ushort)*(byte *)(param_1 + 0x62) *
                      (int)(short)(ushort)*(byte *)(param_1 + 99);
    local_20 = param_1;
    local_1c = param_2;
    iStack_18 = param_3;
    if ((*(char *)(param_1 + 0x65) == '\x01') &&
       (FUN_00c0a990(param_1,param_3), *(char *)(param_1 + 100) == '\0')) {
      FUN_00c0a954(param_1);
    }
    for (; uVar3 != 0; uVar3 = uVar3 - uVar1) {
      func_0x00bdefac(param_1,&local_20,&local_1c);
      if (local_20 == 0) {
        return;
      }
      uVar1 = local_20;
      if (uVar3 <= local_20) {
        uVar1 = uVar3;
      }
      func_0x004428c0(local_1c,param_2,uVar1);
      param_2 = param_2 + uVar1;
      uVar2 = uVar1 + *(int *)(param_1 + 0xc);
      *(uint *)(param_1 + 0xc) =
           uVar2 - *(uint *)(param_1 + 0x10) * (uVar2 / *(uint *)(param_1 + 0x10));
    }
  }
  return;
}



//#### FUNC 00c0aa26 size=64 instr=28 vfp=0 callers=5

void FUN_00c0aa26(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uStack_20;
  int iStack_1c;
  uint uStack_18;
  
  uStack_20 = param_1;
  iStack_1c = param_2;
  uStack_18 = param_3;
  for (; param_3 != 0; param_3 = param_3 - uVar1) {
    func_0x00bdef7a(param_1,&uStack_20,&iStack_1c);
    uVar1 = uStack_20;
    if (param_3 <= uStack_20) {
      uVar1 = param_3;
    }
    func_0x004428c0(param_2,iStack_1c,uVar1);
    param_2 = param_2 + uVar1;
    uVar2 = uVar1 + *(int *)(param_1 + 8);
    *(uint *)(param_1 + 8) = uVar2 - *(uint *)(param_1 + 0x10) * (uVar2 / *(uint *)(param_1 + 0x10))
    ;
  }
  return;
}



//#### FUNC 00c0aa66 size=146 instr=52 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0aa66(int param_1)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  
  do {
    do {
      iVar3 = (**(code **)(param_1 + 0x40))();
      uVar2 = _DAT_00c0aaf8;
      iVar9 = *(int *)(param_1 + 0x44);
    } while (*(int *)(param_1 + 0x34) != *(int *)(param_1 + 0x34) ||
             *(uint *)(param_1 + 0x30) != *(uint *)(param_1 + 0x30));
  } while (iVar9 != *(int *)(param_1 + 0x44));
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x30) * (ulonglong)_DAT_00c0aaf8;
  iVar4 = func_0x003da630((int)lVar1,
                          _DAT_00c0aaf8 * *(int *)(param_1 + 0x34) + (int)((ulonglong)lVar1 >> 0x20)
                          ,*(undefined4 *)(param_1 + 0x4c),0);
  func_0x003e8eb6();
  iVar5 = func_0x003e8ea6();
  iVar6 = *(int *)(param_1 + 0x38);
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x28) * (ulonglong)uVar2;
  iVar7 = func_0x003da630((int)lVar1,
                          uVar2 * *(int *)(param_1 + 0x2c) + (int)((ulonglong)lVar1 >> 0x20),48000,0
                         );
  iVar9 = (*(int *)(param_1 + 0x4c) * (((iVar3 - (iVar4 + (iVar5 - iVar9))) - iVar6) - iVar7)) /
          (int)uVar2;
  if (iVar9 < 3) {
    if (-3 < iVar9) {
      *(undefined4 *)(param_1 + 0x48) = 0;
      return;
    }
    uVar8 = 0xffffffff;
  }
  else {
    uVar8 = 1;
  }
  *(undefined4 *)(param_1 + 0x48) = uVar8;
  *(int *)(param_1 + 0x50) = iVar3;
  return;
}



//#### FUNC 00c0aafc size=394 instr=120 vfp=46 callers=1

void FUN_00c0aafc(int param_1,short *param_2,int param_3)

{
  short sVar1;
  float fVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  uint uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint in_fpscr;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  if (*(int *)(param_1 + 0x48) < 1) {
    if (*(int *)(param_1 + 0x48) == 0) {
      FUN_00c0aa26();
      goto LAB_00c0ab90;
    }
    FUN_00c0aa26();
    fVar2 = fRam00c0ac88;
    iVar3 = 1;
    psVar4 = param_2;
    iVar9 = (int)param_2[3];
    iVar8 = (int)param_2[2];
    do {
      iVar11 = (int)psVar4[4];
      iVar10 = (int)psVar4[5];
      fVar12 = (float)VectorSignedToFloat(iVar3 * (iVar11 - iVar8),(byte)(in_fpscr >> 0x16) & 3);
      fVar13 = (float)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
      psVar4[2] = (short)(int)(fVar13 + fVar12 * fVar2);
      fVar12 = (float)VectorSignedToFloat(iVar3 * (iVar10 - iVar9),(byte)(in_fpscr >> 0x16) & 3);
      fVar13 = (float)VectorSignedToFloat(iVar9,(byte)(in_fpscr >> 0x16) & 3);
      iVar3 = iVar3 + 1;
      psVar4[3] = (short)(int)(fVar13 + fVar12 * fVar2);
      psVar4 = psVar4 + 2;
      iVar9 = iVar10;
      iVar8 = iVar11;
    } while (iVar3 != 0x7f);
    FUN_00c0aa26(param_1,param_2 + (uint)*(byte *)(param_1 + 99) * 0x7f,
                 (uint)*(byte *)(param_1 + 99) * (uint)*(byte *)(param_1 + 0x62));
    fVar12 = (float)VectorSignedToFloat((param_2[0xfe] - iVar11) * 0x7f,(byte)(in_fpscr >> 0x16) & 3
                                       );
    fVar13 = (float)VectorSignedToFloat(iVar11,(byte)(in_fpscr >> 0x16) & 3);
    param_2[0xfe] = (short)(int)(fVar13 + fVar12 * fVar2);
    fVar12 = (float)VectorSignedToFloat((param_2[0xff] - iVar10) * 0x7f,(byte)(in_fpscr >> 0x16) & 3
                                       );
    fVar13 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
    sVar7 = (short)(int)(fVar13 + fVar12 * fVar2);
  }
  else {
    FUN_00c0aa26(param_1,param_2,
                 param_3 - (uint)*(byte *)(param_1 + 0x62) * (uint)*(byte *)(param_1 + 99));
    fVar2 = fRam00c0ac88;
    iVar3 = 1;
    psVar4 = param_2;
    iVar9 = (int)*param_2;
    iVar8 = (int)param_2[1];
    do {
      sVar1 = psVar4[2];
      iVar11 = (int)sVar1;
      sVar7 = psVar4[3];
      iVar10 = (int)sVar7;
      fVar14 = (float)VectorSignedToFloat(iVar3 * (iVar9 - iVar11),(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (float)VectorSignedToFloat(iVar11,(byte)(in_fpscr >> 0x16) & 3);
      iVar9 = iVar3 * (iVar8 - iVar10);
      iVar3 = iVar3 + 1;
      fVar13 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
      fVar15 = (float)VectorSignedToFloat(iVar9,(byte)(in_fpscr >> 0x16) & 3);
      psVar4[2] = (short)(int)(fVar12 + fVar14 * fVar2);
      psVar4[3] = (short)(int)(fVar13 + fVar15 * fVar2);
      psVar4 = psVar4 + 2;
      iVar9 = iVar11;
      iVar8 = iVar10;
    } while (iVar3 != 0x7f);
    param_2[0xfe] = sVar1;
  }
  param_2[0xff] = sVar7;
LAB_00c0ab90:
  uVar6 = *(uint *)(param_1 + 0x28);
  uVar5 = *(uint *)(param_1 + 0x48);
  *(uint *)(param_1 + 0x28) = uVar6 + uVar5;
  *(uint *)(param_1 + 0x2c) =
       *(int *)(param_1 + 0x2c) + ((int)uVar5 >> 0x1f) + (uint)CARRY4(uVar6,uVar5);
  return;
}



//#### FUNC 00c0ac8c size=128 instr=46 vfp=0 callers=0

undefined4 FUN_00c0ac8c(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  
  bVar1 = *(byte *)(param_1 + 0x62);
  bVar2 = *(byte *)(param_1 + 99);
  uVar3 = func_0x00bdef58();
  iVar5 = param_3 * (int)(short)(ushort)bVar1 * (int)(short)(ushort)bVar2;
  if (uVar3 < iVar5 + 4U) {
    *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(param_1 + 0x5e);
    *(undefined1 *)(param_1 + 100) = 0;
    func_0x00442924(param_2,0,iVar5);
    uVar4 = 0xffffffff;
  }
  else {
    *(undefined1 *)(param_1 + 100) = 1;
    *(short *)(param_1 + 0x5c) = *(short *)(param_1 + 0x60) + 4;
    if (*(char *)(param_1 + 0x65) == '\x01') {
      FUN_00c0aa66(param_1);
      FUN_00c0aafc(param_1,param_2,iVar5);
    }
    else {
      FUN_00c0aa26(param_1,param_2,iVar5,*(char *)(param_1 + 0x65),param_4);
    }
    func_0x00bdf9c0(param_1 + 0x14,param_2,param_3);
    uVar4 = 0;
  }
  return uVar4;
}



//#### FUNC 00c0af48 size=288 instr=102 vfp=15 callers=0

undefined4 FUN_00c0af48(int param_1,int param_2,uint param_3,short *param_4,char param_5)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  float fVar8;
  
  fVar8 = *(float *)(param_4 + 2);
  if ((((12.0 < fVar8) || (fVar8 < -12.0)) || (0x5dab < ((ushort)param_4[1] - 0x14 & 0xffff))) ||
     ((16.0 < *(float *)(param_4 + 4) || (*(float *)(param_4 + 4) == 0.0)))) {
    uVar3 = 0xffffffff;
  }
  else {
    uVar6 = (uint)*param_4;
    iVar5 = (int)(short)param_2;
    if (((((uVar6 - 3 & 0xffff) < 3) || ((uVar4 = (uVar6 & 0xfff) >> 8, uVar4 == 3 || (uVar4 == 5)))
         ) || (fVar8 != 0.0)) &&
       (((int)(uint)(ushort)param_4[1] < *(int *)(param_1 + 4) / 2 && (param_5 == '\0')))) {
      func_0x0101cf08(param_2 * 0x118 + (short)param_3 * 0x14 + 0x14 + param_1,param_4);
      uVar6 = ((int)*param_4 & 0xfffU) >> 8;
      if ((uVar6 == 3) || (uVar6 == 5)) {
        iVar2 = param_1 + iVar5 * 2;
        uVar7 = *(ushort *)(iVar2 + 8);
        uVar1 = (ushort)(1 << (param_3 + 1 & 0xff));
        if (((int)*param_4 & 0xfU) < 3) {
          uVar7 = uVar7 & ~uVar1;
        }
        else {
          uVar7 = uVar7 | uVar1;
        }
        *(ushort *)(iVar2 + 8) = uVar7;
      }
      param_1 = param_1 + iVar5 * 2;
      uVar7 = (ushort)(1 << (param_3 & 0xff)) | *(ushort *)(param_1 + 8);
    }
    else {
      uVar6 = (uVar6 & 0xfff) >> 8;
      if ((uVar6 == 3) || (uVar6 == 5)) {
        iVar2 = param_1 + iVar5 * 2;
        *(ushort *)(iVar2 + 8) = *(ushort *)(iVar2 + 8) & ~(ushort)(1 << (param_3 + 1 & 0xff));
      }
      param_1 = param_1 + iVar5 * 2;
      uVar7 = *(ushort *)(param_1 + 8) & ~(ushort)(1 << (param_3 & 0xff));
    }
    *(ushort *)(param_1 + 8) = uVar7;
    uVar3 = 0;
  }
  return uVar3;
}



//#### FUNC 00c0b204 size=32 instr=13 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c0b204(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (8 >= param_1) {
    func_0x00bddd30(_DAT_00c0b224,param_1 * 0x1000 + 0x60001,0x62b,param_4,param_4);
  }
  return 8 < param_1;
}



//#### FUNC 00c0b228 size=32 instr=13 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c0b228(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (7 >= param_1) {
    func_0x00bddd30(_DAT_00c0b248,param_1 * 0x1000 + 0x69001,0x807,param_4,param_4);
  }
  return 7 < param_1;
}



//#### FUNC 00c0b24c size=322 instr=126 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b24c(void)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  byte *pbVar4;
  short *psVar5;
  byte *pbVar6;
  ushort *puVar7;
  undefined4 *puVar8;
  short sVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  byte *pbVar13;
  uint uVar14;
  byte *pbVar15;
  bool bVar16;
  
  puVar8 = _DAT_00c0b3a8;
  puVar7 = _DAT_00c0b3a4;
  pbVar6 = _DAT_00c0b3a0;
  psVar5 = _DAT_00c0b39c;
  pbVar4 = _DAT_00c0b394;
  piVar3 = _DAT_00c0b390;
  if ((*_DAT_00c0b390 == 0) || (uVar10 = (uint)*_DAT_00c0b394, uVar10 < 2)) {
    return;
  }
  bVar16 = uVar10 == 2;
  pbVar13 = _DAT_00c0b394;
  if (bVar16) {
    pbVar13 = _DAT_00c0b398;
  }
  if (bVar16) {
    *pbVar13 = 4;
    pbVar13[1] = 0xf0;
    pbVar13 = (byte *)0x3;
  }
  bVar2 = false;
  if (bVar16) {
    *pbVar4 = (byte)pbVar13;
  }
  pbVar13 = _DAT_00c0b398;
  sVar9 = *psVar5;
  uVar14 = (uint)*pbVar6;
  uVar12 = (uint)*puVar7;
  pbVar15 = (byte *)*puVar8;
  if (!bVar16) {
    uVar10 = 0;
  }
  bVar16 = false;
  bVar1 = false;
  do {
    uVar11 = uVar10;
    if ((uVar10 & 3) == 0) {
      pbVar13[uVar10] = 4;
      uVar11 = uVar10 + 1 & 0xff;
    }
    if (uVar14 < 8) {
      if (sVar9 == 0) {
        uVar10 = uVar11 + 1 & 0xff;
        if (uVar14 == 0) {
          if (bVar1) {
            *_DAT_00c0b39c = 0;
            *_DAT_00c0b3a8 = pbVar15;
          }
          if (bVar16) {
            *puVar7 = (ushort)uVar12;
          }
          if (bVar2) {
            *pbVar6 = 0;
          }
          pbVar13[uVar11] = 0xf7;
          pbVar13[uVar11 & 0xfffffffc] = ((byte)uVar11 & 3) + 4;
          for (; (uVar10 & 3) != 0; uVar10 = uVar10 + 1 & 0xff) {
            pbVar13[uVar10] = 0;
          }
          *pbVar4 = 0;
          goto LAB_00be5388;
        }
        pbVar13[uVar11] = (byte)uVar12 & 0x7f;
        uVar14 = 0;
      }
      else {
        sVar9 = sVar9 + -8;
        bVar16 = true;
        uVar12 = uVar12 | (uint)*pbVar15 << uVar14 & 0xffff;
        uVar14 = uVar14 + 8 & 0xff;
        pbVar15 = pbVar15 + 1;
        bVar1 = true;
        uVar10 = uVar11;
      }
    }
    else {
      pbVar13[uVar11] = (byte)uVar12 & 0x7f;
      uVar12 = uVar12 >> 7;
      uVar10 = uVar11 + 1 & 0xff;
      uVar14 = uVar14 - 7 & 0xff;
      bVar16 = true;
    }
    bVar2 = true;
  } while (uVar10 < 0x40);
  if (bVar1) {
    *psVar5 = sVar9;
    *puVar8 = pbVar15;
  }
  if (bVar16) {
    *puVar7 = (ushort)uVar12;
  }
  *pbVar6 = (byte)uVar14;
LAB_00be5388:
  *piVar3 = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c0b50c size=84 instr=36 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b50c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uStack_14;
  
  piVar1 = _DAT_00c0b560;
  uStack_14 = _DAT_00c0b564;
  if (*_DAT_00c0b560 + 1 < 0x40) {
    *_DAT_00c0b560 = *_DAT_00c0b560 + 1;
  }
  else {
    *_DAT_00c0b560 = 0;
    func_0x00bdddda(0x72000,1,param_3,0,param_1,param_2,param_3);
  }
  func_0x00bddd92(param_1,(*piVar1 + 0x1c80) * 0x40,0x30,0,1);
  func_0x00bddd92(&uStack_14,*piVar1 * 0x40 + 0x7203c,4,0,1);
  return;
}



//#### FUNC 00c0b568 size=114 instr=43 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c0b580: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c0b5ac: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c0b5c6: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c0b5b0) */
/* WARNING: Removing unreachable block (ram,0x00c0b5c0) */
/* WARNING: Removing unreachable block (ram,0x00c0b584) */
/* WARNING: Removing unreachable block (ram,0x00c0b58c) */
/* WARNING: Removing unreachable block (ram,0x00c0b58e) */
/* WARNING: Removing unreachable block (ram,0x00c0b590) */
/* WARNING: Removing unreachable block (ram,0x00c0b5a4) */
/* WARNING: Removing unreachable block (ram,0x00c0b5a6) */
/* WARNING: Removing unreachable block (ram,0x00c0b5a8) */
/* WARNING: Removing unreachable block (ram,0x00c0b5ca) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b568(void)

{
  if (*_DAT_00c0b5e0 != *_DAT_00c0b5dc) {
    *_DAT_00c0b5e0 = *_DAT_00c0b5dc;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c0b5e4 size=70 instr=31 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b5e4(void)

{
  byte *pbVar1;
  ushort *puVar2;
  uint uVar3;
  byte bVar4;
  ushort uVar5;
  
  puVar2 = _DAT_00c0b634;
  pbVar1 = _DAT_00c0b630;
  if (*_DAT_00c0b62c == '\0') {
    uVar5 = *_DAT_00c0b634;
    *_DAT_00c0b630 = 0;
    *puVar2 = uVar5 & 0xff7f;
  }
  else {
    bVar4 = *_DAT_00c0b630 + 1;
    if (10 < bVar4) {
      bVar4 = 0;
    }
    *_DAT_00c0b630 = bVar4;
    uVar3 = func_0x00be0cd4();
    if ((uVar3 < 5) && (4 < *pbVar1)) {
      uVar5 = *puVar2 & 0xff7f;
    }
    else {
      uVar5 = *puVar2 | 0x80;
    }
    *puVar2 = uVar5;
  }
  return;
}



//#### FUNC 00c0b638 size=24 instr=10 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b638(void)

{
  ushort uVar1;
  
  if (*(char *)(_DAT_00c0b650 + 1) == '\0') {
    uVar1 = *_DAT_00c0b654 & 0xfeff;
  }
  else {
    uVar1 = *_DAT_00c0b654 | 0x100;
  }
  *_DAT_00c0b654 = uVar1;
  return;
}



//#### FUNC 00c0b658 size=90 instr=40 vfp=0 callers=1

void FUN_00c0b658(void)

{
  byte bVar1;
  undefined1 *puVar2;
  uint uVar3;
  ushort uVar4;
  
  puVar2 = DAT_00c0b6c4;
  uVar3 = (uint)*(ushort *)(DAT_00c0b6b4 + 0xc);
  uVar4 = *DAT_00c0b6b8 & 0x180;
  if (uVar3 != 0xffff) {
    if (uVar3 % 0x21 < 0xf) {
      bVar1 = *DAT_00c0b6c0;
    }
    else if (uVar3 % 0x21 < 0x12) {
      bVar1 = DAT_00c0b6c0[1];
    }
    else {
      bVar1 = DAT_00c0b6c0[2];
    }
    uVar4 = uVar4 | (ushort)(1 << *(sbyte *)(DAT_00c0b6bc + (uVar3 / 0x21 & 0xff))) |
            (ushort)(1 << (uint)bVar1);
  }
  *DAT_00c0b6b8 = uVar4;
  *puVar2 = 0;
  *DAT_00c0b6c8 = 0;
  return;
}



//#### FUNC 00c0b6cc size=420 instr=176 vfp=6 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b6cc(void)

{
  byte *pbVar1;
  ushort *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte bVar5;
  int iVar6;
  ushort uVar7;
  uint uVar8;
  
  puVar2 = _DAT_00c0b874;
  pbVar1 = _DAT_00c0b870;
  uVar7 = *_DAT_00c0b874;
  bVar5 = *_DAT_00c0b870 + 1;
  if (0xf < bVar5) {
    bVar5 = 0;
  }
  *_DAT_00c0b870 = bVar5;
  pbVar4 = _DAT_00c0b890;
  pbVar3 = _DAT_00c0b88c;
  uVar8 = uVar7 & 0x180;
  if ((*_DAT_00c0b878 == '\x01') || (*pbVar1 < 8)) {
    if (*(char *)(_DAT_00c0b87c + 0x10) != '\0') {
      uVar8 = uVar8 | 0xc800;
    }
    if (*(char *)(_DAT_00c0b87c + 0x63c) != '\0') {
      uVar8 = uVar8 | 0x1000;
    }
    if ((*(char *)(_DAT_00c0b87c + 0x694) != '\0') && (0.0 < *_DAT_00c0b880)) {
      uVar8 = uVar8 | 0x2006;
    }
    if (*(char *)(_DAT_00c0b87c + 0x6e0) != '\0') {
      uVar8 = uVar8 | 0x40;
    }
    if (*(char *)(_DAT_00c0b87c + 0x764) != '\0') {
      uVar8 = uVar8 | 0x20;
    }
  }
  else {
    if (*(char *)(_DAT_00c0b87c + 0x10) != '\0') {
      if (*_DAT_00c0b884 == *_DAT_00c0b888) {
        uVar8 = uVar8 | 0x800;
      }
      if (_DAT_00c0b884[1] == _DAT_00c0b888[1]) {
        uVar8 = uVar8 | 0x4000;
      }
      if (_DAT_00c0b884[2] == _DAT_00c0b888[2]) {
        uVar8 = uVar8 | 0x8000;
      }
    }
    if ((*(char *)(_DAT_00c0b87c + 0x63c) != '\0') && (_DAT_00c0b884[8] == _DAT_00c0b888[8])) {
      uVar8 = uVar8 | 0x1000;
    }
    if ((*(char *)(_DAT_00c0b87c + 0x694) != '\0') && (0.0 < *_DAT_00c0b880)) {
      if (_DAT_00c0b884[6] == _DAT_00c0b888[6]) {
        uVar8 = uVar8 | 0x2000;
      }
      if (_DAT_00c0b884[4] == _DAT_00c0b888[4]) {
        uVar8 = uVar8 | 2;
      }
      if (_DAT_00c0b884[7] == _DAT_00c0b888[7]) {
        uVar8 = uVar8 | 4;
      }
    }
    if ((*(char *)(_DAT_00c0b87c + 0x6e0) != '\0') && (_DAT_00c0b884[3] == _DAT_00c0b888[3])) {
      uVar8 = uVar8 | 0x40;
    }
    if ((*(char *)(_DAT_00c0b87c + 0x764) != '\0') && (_DAT_00c0b884[9] == _DAT_00c0b888[9])) {
      uVar8 = uVar8 | 0x20;
    }
    if (_DAT_00c0b884[5] != _DAT_00c0b888[5]) goto LAB_00c0b7e2;
  }
  uVar8 = uVar8 | 0x10;
LAB_00c0b7e2:
  uVar7 = (ushort)uVar8;
  if (*_DAT_00c0b88c == 0) {
    if (*_DAT_00c0b878 == '\0') {
      if ((byte)(*_DAT_00c0b890 + 1) < 0x10) {
        *_DAT_00c0b890 = *_DAT_00c0b890 + 1;
      }
      else {
        *_DAT_00c0b890 = 0;
      }
      if (*pbVar4 < 8) {
        iVar6 = 0;
        do {
          if (_DAT_00c0b884[iVar6 + 10] != '\0') {
            uVar8 = uVar8 | 1 << *(sbyte *)(iVar6 + _DAT_00c0b898) & 0xffffU;
          }
          uVar7 = (ushort)uVar8;
          iVar6 = iVar6 + 1;
        } while (iVar6 != 3);
      }
    }
    else if (*_DAT_00c0b89c < 3) {
      uVar7 = uVar7 | (ushort)(1 << *(sbyte *)(_DAT_00c0b898 + (uint)*_DAT_00c0b89c));
    }
  }
  else {
    if (*_DAT_00c0b890 == 5) {
      FUN_00c0b50c(_DAT_00c0b894);
    }
    if ((int)((uint)*pbVar4 << 0x1f) < 0) {
      uVar7 = uVar7 | (ushort)(1 << *(sbyte *)(_DAT_00c0b898 + (uint)*pbVar3 + -1));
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



//#### FUNC 00c0b99c size=376 instr=146 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0b99c(void)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  iVar3 = func_0x00442654(0x21800);
  uVar6 = (uint)(iVar3 == 0);
  iVar3 = func_0x00442654(0x22000);
  if (iVar3 == 0) {
    uVar6 = uVar6 | 2;
  }
  iVar4 = func_0x00442654(0x14800);
  iVar3 = _DAT_00c0bb18;
  puVar2 = _DAT_00c0bb14;
  if (iVar4 == 0) {
    uVar6 = uVar6 | 4;
  }
  uVar5 = 0;
  do {
    iVar4 = uVar5 * 2;
    cVar1 = puVar2[iVar4 + 1];
    if (((int)uVar6 >> (uVar5 & 0xff) & 1U) == 0) {
      if (cVar1 == '\x01') {
        cVar1 = puVar2[iVar4];
        puVar2[iVar4] = cVar1 + 1U;
        if (1 < (byte)(cVar1 + 1U)) {
          if (puVar2[1] == '\x01') {
            if (puVar2[3] == '\x01') {
              if (puVar2[5] != '\0') goto LAB_00c0ba78;
              (**(code **)(iVar3 + 0xc))(0);
              puVar2[3] = 2;
              puVar2[1] = 2;
              puVar2[2] = 0;
            }
            else {
              if ((puVar2[3] != '\0') || (puVar2[5] != '\x01')) goto LAB_00c0ba78;
              (**(code **)(iVar3 + 0x10))(0);
              puVar2[5] = 2;
              puVar2[1] = 2;
              puVar2[4] = 0;
            }
            *puVar2 = 0;
          }
          else {
LAB_00c0ba78:
            (**(code **)(iVar3 + uVar5 * 4))(0);
          }
          puVar2[iVar4 + 1] = 0;
          goto LAB_00c0ba52;
        }
      }
      else {
        if (cVar1 != '\x02') goto LAB_00c0ba52;
        cVar1 = puVar2[iVar4];
        puVar2[iVar4] = cVar1 + 1U;
        if (1 < (byte)(cVar1 + 1U)) {
          puVar2[iVar4 + 1] = 0;
          puVar2[iVar4] = 0;
        }
      }
    }
    else if (cVar1 == '\0') {
      cVar1 = puVar2[iVar4];
      puVar2[iVar4] = cVar1 + 1U;
      if (1 < (byte)(cVar1 + 1U)) {
        puVar2[iVar4 + 1] = 1;
        puVar2[iVar4] = 0;
      }
    }
    else if (cVar1 == '\x01') {
      cVar1 = puVar2[iVar4];
      puVar2[iVar4] = cVar1 + 1U;
      if (0x18 < (byte)(cVar1 + 1U)) {
        if (puVar2[1] == '\x01') {
          if (puVar2[3] == '\x01') {
            if (puVar2[5] != '\0') goto LAB_00c0bae0;
            (**(code **)(iVar3 + 0xc))(1);
            puVar2[3] = 2;
            puVar2[1] = 2;
            puVar2[2] = 0;
            *puVar2 = 0;
          }
          else {
            if ((puVar2[3] != '\0') || (puVar2[5] != '\x01')) goto LAB_00c0bae0;
            (**(code **)(iVar3 + 0x10))();
            puVar2[5] = 2;
            puVar2[1] = 2;
            puVar2[4] = 0;
            *puVar2 = 0;
          }
        }
        else {
LAB_00c0bae0:
          puVar2[iVar4 + 1] = 2;
          puVar2[iVar4] = 0;
          (**(code **)(iVar3 + uVar5 * 4))(1);
        }
      }
    }
    else {
LAB_00c0ba52:
      puVar2[iVar4] = 0;
    }
    uVar5 = uVar5 + 1;
    if (uVar5 == 3) {
      return;
    }
  } while( true );
}



//#### FUNC 00c0bb1c size=26 instr=13 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c0bb1c(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (param_1 < *(byte *)(uVar1 + _DAT_00c0bb38)) {
      return uVar1 & 0xff;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 != 8);
  return 8;
}



//#### FUNC 00c0bb3c size=88 instr=42 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0bb3c(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  
  puVar2 = _DAT_00c0bb98;
  puVar1 = _DAT_00c0bb94;
  uVar3 = FUN_00c0bb1c(*_DAT_00c0bb94);
  bVar6 = puVar1[1];
  *puVar2 = uVar3;
  puVar2[1] = bVar6 >> 4;
  uVar3 = puVar1[9];
  puVar2[2] = (byte)puVar1[2] >> 3;
  puVar2[8] = (byte)puVar1[8] >> 3;
  puVar2[6] = (byte)puVar1[6] >> 2;
  puVar2[4] = puVar1[4];
  if ((byte)puVar1[7] < 10) {
    cVar4 = '\0';
  }
  else {
    cVar4 = puVar1[7] - 10;
  }
  puVar2[7] = cVar4;
  if ((byte)puVar1[3] < 5) {
    uVar5 = 0;
  }
  else {
    uVar5 = (undefined1)((int)((byte)puVar1[3] - 3) >> 3);
  }
  puVar2[3] = uVar5;
  uVar3 = FUN_00c0bb1c(uVar3);
  bVar6 = puVar1[5];
  puVar2[9] = uVar3;
  if (bVar6 < 9) {
    bVar6 = 0;
  }
  puVar2[5] = bVar6;
  return;
}



//#### FUNC 00c0bb9c size=838 instr=336 vfp=3 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0bb9c(char *param_1)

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
  
  pcVar3 = _DAT_00c0be44;
  pcVar6 = param_1;
  if (*_DAT_00c0be44 == '\x01') {
    *_DAT_00c0be48 = 0;
    do {
      iVar4 = func_0x01027424();
      pcVar6 = _DAT_00c0be4c;
    } while (iVar4 != 0);
    *pcVar3 = '\0';
    pcVar6[0xc] = -1;
    pcVar6[0xb] = -1;
    pcVar6[10] = -1;
    pcVar6 = (char *)0x0;
  }
  pcVar3 = _DAT_00c0be4c;
  if (_DAT_00c0be4c[0xc] != param_1[0xc]) {
    *_DAT_00c0be48 = 0;
    do {
      iVar5 = func_0x01027424();
      iVar4 = _DAT_00c0be50;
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
    *_DAT_00c0be48 = 0;
    do {
      iVar5 = func_0x01027424();
      iVar4 = _DAT_00c0be50;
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
    *_DAT_00c0be48 = 0;
    do {
      iVar5 = func_0x01027424();
      iVar4 = _DAT_00c0be50;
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
      *_DAT_00c0be48 = 0;
      do {
        iVar4 = func_0x01027424();
      } while (iVar4 != 0);
      *(undefined1 *)(_DAT_00c0be50 + 0x10) = 0;
      *pcVar3 = *param_1;
      pcVar6 = (char *)FUN_00c0b204();
      pcVar3[2] = -1;
      pcVar3[1] = -1;
    }
    iVar4 = _DAT_00c0be50;
    if (pcVar3[1] != param_1[1]) {
      pcVar3[1] = param_1[1];
      *(char *)(iVar4 + 0x11) = param_1[1];
    }
    bVar2 = param_1[2];
    if ((uint)(byte)pcVar3[2] != (uint)bVar2) {
      pcVar3[2] = bVar2;
      puVar9 = _DAT_00c0be58;
      puVar15 = (undefined4 *)((0xf - (uint)bVar2) * 0x38 + _DAT_00c0be54);
      uVar7 = puVar15[1];
      uVar10 = puVar15[2];
      uVar12 = puVar15[3];
      *_DAT_00c0be58 = *puVar15;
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
  iVar4 = _DAT_00c0be50;
  if (pcVar3[0xb] == '\0') goto LAB_00c0bd70;
  bVar2 = param_1[6];
  if (pcVar3[6] == bVar2) {
    uVar11 = (uint)(byte)param_1[4];
    if ((byte)pcVar3[4] == uVar11) {
      uVar11 = (uint)(byte)param_1[7];
      if ((byte)pcVar3[7] == uVar11) goto LAB_00c0bcec;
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
LAB_00c0bcec:
  puVar15 = _DAT_00c0be64;
  puVar9 = _DAT_00c0be5c;
  if (*(char *)(iVar4 + 0x694) == '\0') {
    puVar16 = _DAT_00c0be5c + 1;
    puVar13 = _DAT_00c0be5c + -1;
    *_DAT_00c0be5c = _DAT_00c0be60;
    *puVar13 = _DAT_00c0be68;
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
  if (uVar11 == uVar14) goto LAB_00c0bd70;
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
  if ((char *)(uVar14 - 7) < (char *)0x2) {
    if (iVar5 == 0xff) goto LAB_00c0bd70;
    uVar11 = 0;
    iVar5 = 0xff;
LAB_00c0bdfa:
    *_DAT_00c0be48 = 0;
    pcVar8 = (char *)(uVar14 - 7);
    do {
      pcVar6 = (char *)func_0x01027424(pcVar6,pcVar8);
      iVar17 = _DAT_00c0be7c;
      pcVar8 = pcVar6;
    } while (pcVar6 != (char *)0x0);
    func_0x00442924(_DAT_00c0be7c,0,0x58);
    puVar9 = _DAT_00c0be74;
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
      uVar7 = _DAT_00c0be78;
      uVar10 = puVar9[0xd];
      *(undefined4 *)(iVar17 + 0x44) = puVar9[0xc];
      *(undefined4 *)(iVar17 + 0x48) = uVar10;
      *(undefined4 *)(iVar17 + 0x4c) = uVar7;
      goto LAB_00c0bd4e;
    }
    if (iVar5 != 1) goto LAB_00c0bd70;
    *(undefined1 *)(iVar4 + 0x63d) = 2;
    *(undefined2 *)(iVar4 + 0x640) = 0x201;
    *(undefined4 *)(iVar17 + 0x18) = _DAT_00c0bf20;
    *(undefined4 *)(iVar17 + 0xc) = _DAT_00c0bf24;
    *(undefined4 *)(iVar17 + 0x10) = _DAT_00c0bf28;
    *(undefined4 *)(iVar17 + 0x14) = _DAT_00c0bf2c;
LAB_00c0beac:
    uVar7 = *(undefined4 *)(_DAT_00c0bf30 + uVar11 * 4);
    puVar9 = _DAT_00c0bf34;
  }
  else {
    if (6 < uVar14) {
      uVar11 = uVar14 - 9 & 0xff;
      if (iVar5 != 1) {
        iVar5 = 1;
        goto LAB_00c0bdfa;
      }
      goto LAB_00c0beac;
    }
    uVar11 = 6 - uVar14 & 0xff;
    if (iVar5 != 0) {
      iVar5 = 0;
      goto LAB_00c0bdfa;
    }
LAB_00c0bd4e:
    puVar15 = (undefined4 *)(_DAT_00c0be6c + uVar11 * 8);
    puVar9 = _DAT_00c0be70 + 1;
    *_DAT_00c0be70 = *puVar15;
    uVar7 = puVar15[1];
  }
  *puVar9 = uVar7;
  if (*(char *)(iVar4 + 0x63c) == '\0') {
    *(undefined1 *)(iVar4 + 0x63c) = 1;
  }
LAB_00c0bd70:
  if (pcVar3[10] != '\0') {
    bVar2 = param_1[3];
    uVar11 = (uint)bVar2;
    if ((byte)pcVar3[3] != uVar11) {
      pcVar3[3] = bVar2;
      iVar4 = _DAT_00c0be50;
      if (uVar11 == 0) {
        *(byte *)(_DAT_00c0be50 + 0x6e0) = bVar2;
      }
      else {
        if (*(char *)(_DAT_00c0be50 + 0x6e0) == '\0') {
          func_0x004428c0(_DAT_00c0be50 + 0x6e0,_DAT_00c0bf38,0x84);
        }
        iVar5 = _DAT_00c0bf40;
        iVar17 = uVar11 - 1;
        puVar9 = (undefined4 *)(iVar17 * 0xc + _DAT_00c0bf3c);
        *(undefined4 *)(iVar4 + 0x6ea) = *puVar9;
        *(undefined4 *)(iVar5 + 4) = puVar9[1];
        *(undefined4 *)(iVar5 + 8) = puVar9[2];
        puVar9 = (undefined4 *)(_DAT_00c0bf44 + iVar17 * 8);
        uVar7 = puVar9[1];
        *(undefined4 *)(iVar5 + 0x1e) = *puVar9;
        *(undefined4 *)(iVar5 + 0x22) = uVar7;
        *(undefined1 *)(iVar4 + 0x6e2) = *(undefined1 *)(_DAT_00c0bf48 + iVar17);
        if (*(char *)(iVar4 + 0x6e0) == '\0') {
          *(undefined1 *)(iVar4 + 0x6e0) = 1;
        }
      }
    }
    if (pcVar3[9] != param_1[9]) {
      *_DAT_00c0be48 = 0;
      do {
        iVar4 = func_0x01027424();
      } while (iVar4 != 0);
      cVar1 = param_1[9];
      pcVar3[9] = cVar1;
      iVar4 = _DAT_00c0be50;
      *(undefined1 *)(_DAT_00c0be50 + 0x764) = 0;
      if (cVar1 != '\0') {
        FUN_00c0b228(cVar1 + -1);
        *(undefined1 *)(iVar4 + 0x764) = 1;
      }
    }
  }
  return;
}



//#### FUNC 00c0c184 size=694 instr=204 vfp=107 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0c184(float *param_1,int param_2,char *param_3)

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
  
  psVar8 = _DAT_00c0c464;
  pfVar15 = _DAT_00c0c448;
  pfVar6 = _DAT_00c0c444;
  puVar5 = _DAT_00c0c43c;
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    FUN_00c0f2d0(param_1,_DAT_00c0c448,param_2,_DAT_00c0c440);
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
LAB_00c0c22e:
        *puVar5 = uVar12;
      }
      else if ((int)(uint)uVar12 < (int)*(short *)(param_3 + 2)) {
        uVar12 = uVar12 + 1;
        goto LAB_00c0c22e;
      }
      iVar9 = _DAT_00c0c468;
      fVar18 = fRam00c0c44c;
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
      fVar16 = (float)FUN_00c0cef6(*pfVar6);
      fVar21 = fRam00c0c450;
      fVar29 = *(float *)(param_3 + 8);
      fVar17 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar17 = fVar17 - (fVar24 * fVar16 * fVar29 + fVar24 * (1.0 - fVar28));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar17 < 0.0) {
        fVar17 = fVar17 + fRam00c0c454;
      }
      iVar22 = (int)fVar17;
      iVar11 = iVar22 + 1;
      if (0x3fff < iVar11) {
        iVar11 = iVar22 + -0x3fff;
      }
      fVar24 = (float)VectorSignedToFloat(iVar22,(byte)(in_fpscr >> 0x16) & 3);
      fVar25 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar11 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar25 = fVar25 * fRam00c0c450;
      fVar23 = (float)VectorSignedToFloat((int)*(short *)(iVar9 + iVar22 * 2),
                                          (byte)(in_fpscr >> 0x16) & 3);
      fVar23 = fVar23 * fRam00c0c450;
      uVar12 = *puVar5;
      fVar28 = (float)FUN_00c0cef6(*pfVar6);
      fVar30 = (float)VectorUnsignedToFloat((uint)uVar12,(byte)(in_fpscr >> 0x16) & 3);
      fVar16 = (float)VectorSignedToFloat((int)*psVar8,(byte)(in_fpscr >> 0x16) & 3);
      fVar16 = fVar16 - (fVar30 * fVar28 * *(float *)(param_3 + 8) + fVar30 * (1.0 - fVar29));
      in_fpscr = in_fpscr & 0xfffffff;
      if (fVar16 < 0.0) {
        fVar16 = fVar16 + fRam00c0c454;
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
      fVar18 = (float)func_0x00be429c((fVar25 * (fVar17 - fVar24) +
                                      (1.0 - (fVar17 - fVar24)) * fVar23) * fVar18 +
                                      (fVar29 * fVar21 * (fVar16 - fVar28) +
                                      (1.0 - (fVar16 - fVar28)) * fVar30 * fVar21) * fVar18,
                                      param_3 + 0x10,_DAT_00c0c458,2);
      fVar21 = *pfVar15;
      pfVar15 = pfVar15 + 1;
      iVar11 = VectorFloatToSignedFixed(fVar21 + *(float *)(param_3 + 4) * fVar18,0x20,0xf);
      if (iVar11 < 0x8000) {
        if (iVar11 < _DAT_00c0c45c) {
          iVar11 = _DAT_00c0c45c;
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
      psVar7 = _DAT_00c0c460;
      fVar28 = (float)VectorSignedToFloat((int)*_DAT_00c0c460,(byte)(in_fpscr >> 0x16) & 3);
      *param_1 = fVar27 * fVar21 + (fVar28 + fVar18) * fVar26 * 0.5;
      param_1[1] = fVar27 * param_1[1] + fVar26 * fVar18;
      *psVar7 = (short)(int)fVar18;
      param_1 = param_1 + 2;
    }
  }
  return;
}



//#### FUNC 00c0c46c size=82 instr=22 vfp=19 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0c46c(float param_1)

{
  float *pfVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  pfVar2 = _DAT_00c0c4c4;
  pfVar1 = _DAT_00c0c4c0;
  fVar9 = _DAT_00c0c4c0[1];
  fVar4 = _DAT_00c0c4c4[2];
  fVar8 = *_DAT_00c0c4c0;
  *_DAT_00c0c4c0 = param_1;
  fVar5 = pfVar2[1];
  pfVar1[1] = fVar8;
  fVar6 = *pfVar2;
  fVar3 = pfVar1[3];
  fVar7 = pfVar2[4];
  pfVar1[3] = pfVar1[2];
  pfVar1[2] = (fVar9 * fVar4 + fVar8 * fVar5 + fVar6 * param_1) -
              (fVar3 * fVar7 + pfVar1[2] * pfVar2[3]);
  return;
}



//#### FUNC 00c0c4c8 size=142 instr=40 vfp=29 callers=1

float FUN_00c0c4c8(float param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  float *pfVar3;
  uint in_fpscr;
  int iVar4;
  float fVar5;
  
  uVar1 = in_fpscr & 0xfffffff | (uint)(param_1 < 0.0) << 0x1f | (uint)(param_1 == 0.0) << 0x1e;
  bVar2 = (byte)(uVar1 >> 0x18);
  if ((bool)(bVar2 >> 6 & 1) || (bool)(bVar2 >> 7) != NAN(param_1)) {
    iVar4 = (int)(param_1 * fRam00c0c55c);
    if (iVar4 < 0xff) {
      fVar5 = (float)VectorSignedToFloat(iVar4,(byte)(uVar1 >> 0x16) & 3);
      pfVar3 = (float *)(param_2 + iVar4 * 4);
      fVar5 = param_1 * fRam00c0c55c - fVar5;
      fVar5 = fVar5 * pfVar3[1] + *pfVar3 * (1.0 - fVar5);
    }
    else {
      fVar5 = *(float *)(param_2 + 0x3fc);
    }
    return -fVar5;
  }
  iVar4 = (int)(param_1 * fRam00c0c558);
  if (iVar4 < 0xff) {
    fVar5 = (float)VectorSignedToFloat(iVar4,(byte)(uVar1 >> 0x16) & 3);
    pfVar3 = (float *)(param_2 + iVar4 * 4);
    fVar5 = param_1 * fRam00c0c558 - fVar5;
    return fVar5 * pfVar3[1] + *pfVar3 * (1.0 - fVar5);
  }
  return *(float *)(param_2 + 0x3fc);
}



//#### FUNC 00c0c560 size=132 instr=37 vfp=29 callers=1

float FUN_00c0c560(float param_1,float param_2)

{
  if (param_2 + 1.0 < param_1) {
    param_1 = fRam00c0c5e4;
  }
  else if (param_1 <= param_2) {
    if (param_1 < -(param_2 + 1.0)) {
      param_1 = fRam00c0c5ec;
    }
    else if (param_1 < -param_2) {
      param_1 = -param_2 + -(fRam00c0c5e4 - param_2) * SQRT(-param_1 - param_2);
    }
  }
  else {
    param_1 = param_2 + (fRam00c0c5e4 - param_2) * SQRT(param_1 - param_2);
  }
  return param_1 * fRam00c0c5e8;
}



//#### FUNC 00c0c5f0 size=596 instr=179 vfp=89 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0c5f0(float *param_1,int param_2,char *param_3)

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
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  
  pfVar7 = _DAT_00c0c87c;
  pfVar6 = _DAT_00c0c878;
  fVar12 = fRam00c0c84c;
  pfVar3 = _DAT_00c0c848;
  pfVar2 = _DAT_00c0c844;
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    fVar11 = *_DAT_00c0c848;
    fVar14 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0x2c);
    fVar13 = *(float *)(param_3 + (uint)(byte)param_3[1] * 4 + 0xc) * *(float *)(param_3 + 0x118);
    if (fVar11 < *_DAT_00c0c844) {
      *_DAT_00c0c844 = *_DAT_00c0c844 - fRam00c0c850;
    }
    if (*pfVar2 < fVar11) {
      *pfVar2 = fVar11;
    }
    for (iVar9 = 0; pbVar5 = _DAT_00c0c858, pbVar4 = _DAT_00c0c854, iVar9 < param_2;
        iVar9 = iVar9 + 1) {
      fStack_40 = *pfVar6;
      fVar11 = *param_1;
      *pfVar6 = fVar11;
      fStack_3c = (fStack_40 + fVar11) * 0.5;
      fVar11 = *pfVar7;
      if (fVar13 <= fVar11) {
        if (fVar11 != fVar13) {
          fVar10 = fVar11 - fRam00c0c85c;
          if (fVar11 - fRam00c0c85c < fVar13) {
            fVar10 = fVar13;
          }
          goto LAB_00c0c6fa;
        }
      }
      else {
        fVar10 = fVar11 + fRam00c0c85c;
        if (fVar13 < fVar11 + fRam00c0c85c) {
          fVar10 = fVar13;
        }
LAB_00c0c6fa:
        *pfVar7 = fVar10;
      }
      pfVar8 = &fStack_40;
      do {
        func_0x00be42ce(*pfVar8 * *pfVar7,param_3 + 0x50,_DAT_00c0c860,10);
        fVar11 = (float)FUN_00c0c4c8(param_3 + 0x11c);
        fVar11 = (float)func_0x00be42ce(fVar11 * fVar14,param_3 + 0x51c,_DAT_00c0c864,10);
        *pfVar8 = *(float *)(param_3 + 0x5e4) * fVar11;
        pfVar8 = pfVar8 + 1;
      } while (pfVar8 != &fStack_38);
      func_0x00be429c((fStack_40 + fStack_3c) * 0.5,param_3 + 0x5e8,_DAT_00c0c868,2);
      fStack_40 = (float)func_0x00be429c(_DAT_00c0c86c,_DAT_00c0c870,2);
      fVar11 = (float)FUN_00c0c560(fStack_40 * *(float *)(param_3 + 0x620) +
                                   *param_1 * *(float *)(param_3 + 0x624),
                                   *(undefined4 *)(param_3 + 0x628));
      *param_1 = fVar11;
      fVar10 = (float)FUN_00c0c46c();
      fVar11 = *pfVar3;
      if (fVar12 < ABS(fVar10)) {
        fVar12 = ABS(fVar10);
      }
      if (*pfVar2 < fVar11) {
        fVar10 = *pfVar2 + fRam00c0c850;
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
      *_DAT_00c0c858 = 0;
      bVar1 = *pbVar4;
      if (bVar1 < 5) {
        *pbVar4 = bVar1 + 1;
      }
      else {
        *pfVar3 = 1.0;
      }
    }
    else {
      *_DAT_00c0c854 = 0;
      bVar1 = *pbVar5;
      if (bVar1 < 0x14) {
        *pbVar5 = bVar1 + 1;
      }
      else {
        fVar13 = fRam00c0c874;
        if (fVar11 * fRam00c0c874 <= fVar12) {
          fVar13 = (fVar11 - fVar12) / fVar11;
        }
        *pfVar3 = fVar13;
      }
    }
  }
  return;
}



//#### FUNC 00c0c880 size=76 instr=20 vfp=18 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0c880(float param_1)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar3 = fRam00c0c8d4;
  fVar2 = fRam00c0c8d0;
  pfVar1 = _DAT_00c0c8cc;
  fVar7 = _DAT_00c0c8cc[1];
  fVar6 = *_DAT_00c0c8cc;
  *_DAT_00c0c8cc = param_1;
  pfVar1[1] = fVar6;
  fVar4 = fRam00c0c8d8;
  fVar5 = pfVar1[3];
  pfVar1[3] = pfVar1[2];
  pfVar1[2] = (fVar7 * fVar2 + fVar6 * fVar3 + param_1 * fVar2) -
              (fVar5 * fVar4 + pfVar1[2] * fRam00c0c8dc);
  return;
}



//#### FUNC 00c0c8e0 size=40 instr=18 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0c8e0(int param_1)

{
  if (*_DAT_00c0c908 != param_1) {
    *_DAT_00c0c908 = (char)param_1;
    if ((*_DAT_00c0c90c == '\x01') || (*_DAT_00c0c90c == '\x02')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return;
}



//#### FUNC 00c0ce30 size=154 instr=56 vfp=6 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0ce30(float *param_1,int param_2,char *param_3,undefined4 param_4)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar2 = _DAT_00c0cecc;
  cVar1 = *param_3;
  if (cVar1 != '\0') {
    if (cVar1 == '\x01') {
      *param_3 = '\x02';
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    func_0x004428c0(*_DAT_00c0cecc,param_1,param_2 * 4,cVar1,param_4);
    *piVar2 = *piVar2 + param_2 * 4;
    for (iVar5 = 0; iVar3 = _DAT_00c0ced0, iVar4 = *piVar2, iVar5 < param_2; iVar5 = iVar5 + 8) {
      func_0x00be436a(param_1 + (param_2 - iVar5),param_3 + 8,iVar5 * -4 + iVar4,0x200);
    }
    if (iVar4 == _DAT_00c0ced0) {
      *piVar2 = iVar4 + -0x800;
      func_0x004428c0(iVar4 + -0x1000,iVar4 + -0x800,0x800,iVar3,param_4);
    }
    for (iVar5 = 0; iVar5 < param_2; iVar5 = iVar5 + 1) {
      *param_1 = (1.0 - *(float *)(param_3 + 4)) * *param_1;
      param_1 = param_1 + 1;
    }
  }
  return;
}



//#### FUNC 00c0cef6 size=40 instr=11 vfp=8 callers=2

float FUN_00c0cef6(float param_1)

{
  float fVar1;
  
  fVar1 = (float)func_0x00439950(fRam00c0cf24 + param_1 * fRam00c0cf20);
  return (fVar1 + 1.0) * 0.5;
}



//#### FUNC 00c0cf28 size=106 instr=30 vfp=19 callers=1

float FUN_00c0cf28(float param_1)

{
  int iVar1;
  uint in_fpscr;
  float fVar2;
  int iVar3;
  float fVar4;
  
  fVar2 = (float)VectorSignedToFloat((int)*DAT_00c0cf94,(byte)(in_fpscr >> 0x16) & 3);
  fVar2 = (fVar2 - param_1) - 1.0;
  if (fVar2 < 0.0) {
    fVar2 = fVar2 + DAT_00c0cf9c;
  }
  iVar3 = (int)fVar2;
  iVar1 = iVar3 + 1;
  if (899 < iVar1) {
    iVar1 = 0;
  }
  fVar4 = (float)VectorSignedToFloat(iVar3,(byte)((in_fpscr & 0xfffffff) >> 0x16) & 3);
  return (fVar2 - fVar4) * *(float *)(DAT_00c0cf98 + iVar1 * 4) +
         *(float *)(DAT_00c0cf98 + iVar3 * 4) * (1.0 - (fVar2 - fVar4));
}



//#### FUNC 00c0cfa0 size=36 instr=14 vfp=1 callers=1

void FUN_00c0cfa0(undefined4 param_1)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  short sVar5;
  
  iVar4 = DAT_00c0cfc8;
  psVar3 = DAT_00c0cfc4;
  sVar1 = *DAT_00c0cfc4;
  sVar2 = sVar1 + 1;
  *DAT_00c0cfc4 = sVar2;
  sVar5 = sVar2;
  if (899 < sVar2) {
    sVar5 = 0;
  }
  *(undefined4 *)(iVar4 + sVar1 * 4) = param_1;
  if (899 < sVar2) {
    *psVar3 = sVar5;
  }
  return;
}



//#### FUNC 00c0cfcc size=40 instr=12 vfp=8 callers=1

float FUN_00c0cfcc(float param_1,float param_2)

{
  param_1 = param_1 + param_2;
  if (1.0 < param_1) {
    return param_1 - 1.0;
  }
  if (param_1 < 0.0) {
    param_1 = param_1 + 1.0;
  }
  return param_1;
}



//#### FUNC 00c0cff4 size=158 instr=46 vfp=21 callers=0

void FUN_00c0cff4(float *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  float fVar6;
  undefined4 extraout_s15;
  float fVar7;
  
  iVar2 = DAT_00c0d09c;
  iVar1 = DAT_00c0d098;
  fVar7 = *(float *)(param_3 + 8) * DAT_00c0d094;
  iVar4 = DAT_00c0d098 + 0x10;
  for (iVar3 = 0; iVar3 < param_2; iVar3 = iVar3 + 1) {
    uVar5 = FUN_00c0cfcc(*(undefined4 *)(param_3 + 0x50),*(undefined4 *)(param_3 + 0xc));
    *(undefined4 *)(param_3 + 0x50) = uVar5;
    fVar6 = (float)(**(code **)(iVar2 + (uint)*(byte *)(param_3 + 4) * 4))();
    FUN_00c0cf28(fVar6 * fVar7);
    fVar6 = (float)func_0x00be42fe(param_3 + 0x14,iVar1);
    FUN_00c0cfa0(*param_1 + *(float *)(param_3 + 0x10) * fVar6);
    fVar6 = (float)func_0x00be42fe(extraout_s15,param_3 + 0x30,iVar4);
    *param_1 = (1.0 - *(float *)(param_3 + 0x4c)) * *param_1 + *(float *)(param_3 + 0x4c) * fVar6;
    param_1 = param_1 + 1;
  }
  return;
}



//#### FUNC 00c0d564 size=50 instr=23 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0d564(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte *pbVar1;
  
  pbVar1 = _DAT_00c0d598;
  if (*param_3 == '\0') {
    return;
  }
  if ((*param_3 == '\x01') || ((uint)*_DAT_00c0d598 != (uint)(byte)param_3[1])) {
    *param_3 = '\x02';
    *pbVar1 = param_3[1];
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Could not recover jumptable at 0x00c0d590. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(_DAT_00c0d59c + (uint)*_DAT_00c0d598 * 4))();
  return;
}



//#### FUNC 00c0d5a0 size=32 instr=11 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c0d5a0(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = (0x200 - param_2) * param_1 * 0x20 + param_2 * *(int *)(_DAT_00c0d5c0 + param_3 * 4);
  *(int *)(_DAT_00c0d5c0 + param_3 * 4) = iVar2 >> 9;
  iVar2 = iVar2 >> 0xe;
  uVar1 = SignedSaturate(iVar2,0xf);
  SignedDoesSaturate(iVar2,0xf);
  return uVar1;
}



//#### FUNC 00c0d5c4 size=104 instr=36 vfp=10 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0d5c4(float param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short *psVar4;
  float *pfVar5;
  float *pfVar6;
  float fVar7;
  
  psVar4 = _DAT_00c0d62c;
  pfVar5 = (float *)(_DAT_00c0d630[1] + _DAT_00c0d62c[1] * 4);
  pfVar6 = (float *)(*_DAT_00c0d630 + *_DAT_00c0d62c * 4);
  sVar2 = *_DAT_00c0d62c + 1;
  param_1 = param_1 + (*pfVar5 + -param_1 * fRam00c0d634) * fRam00c0d634;
  sVar3 = _DAT_00c0d62c[1] + 1;
  fVar7 = *pfVar6 + -param_1 * fRam00c0d634;
  *pfVar6 = param_1 + fVar7 * fRam00c0d634;
  *pfVar5 = fVar7;
  sVar1 = *(short *)(param_2 + 0x22);
  *psVar4 = sVar2;
  if (sVar1 <= sVar2) {
    *psVar4 = 0;
  }
  sVar1 = *(short *)(param_2 + 0x24);
  psVar4[1] = sVar3;
  if (sVar1 <= sVar3) {
    psVar4[1] = 0;
  }
  return;
}



//#### FUNC 00c0d638 size=530 instr=182 vfp=31 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0d638(int param_1,int param_2,char *param_3)

{
  short sVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  float *pfVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  int iStack_44;
  
  FUN_00c0f2d0(param_1,_DAT_00c0d850,param_2,_DAT_00c0d84c);
  if (*param_3 != '\0') {
    if (*param_3 == '\x01') {
      *param_3 = '\x02';
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    for (uVar6 = 0; psVar11 = _DAT_00c0d860, uVar7 = uVar6 & 0xffff, (int)uVar7 < param_2 >> 1;
        uVar6 = uVar6 + 1) {
      if (*(short *)(param_3 + 0x26) == 0) {
        iStack_44 = VectorFloatToSignedFixed(*(float *)(uVar7 * 4 + param_1) * 0.25,0x20,0xf);
      }
      else {
        sVar3 = *_DAT_00c0d860;
        iStack_44 = (int)*(short *)(*_DAT_00c0d864 + sVar3 * 2);
        uVar15 = VectorFloatToSignedFixed(*(float *)(uVar7 * 4 + _DAT_00c0d850) * 0.25,0x20,0xf);
        *(short *)(*_DAT_00c0d864 + sVar3 * 2) = (short)uVar15;
        sVar1 = *(short *)(param_3 + 0x26);
        *psVar11 = sVar3 + 1;
        if (sVar1 <= (short)(sVar3 + 1)) {
          *psVar11 = 0;
        }
      }
      iVar2 = _DAT_00c0d870;
      psVar11 = (short *)(param_3 + 0x16);
      uVar10 = 0;
      iVar14 = iStack_44;
      do {
        if (*psVar11 != 0) {
          sVar3 = psVar11[-6];
          iVar8 = *(int *)(_DAT_00c0d854 + uVar10 * 4);
          sVar1 = *(short *)(iVar8 + *(short *)(iVar2 + uVar10 * 2) * 2);
          iVar13 = (int)sVar1;
          iVar14 = iVar14 + ((int)(short)param_3[1] * (int)sVar1 >> 7);
          uVar9 = uVar10 & 0xff;
          iVar4 = FUN_00c0d5a0(iVar13,(int)param_3[uVar10 + 3],uVar9);
          iVar12 = uVar10 * 2;
          if (iStack_44 + (sVar3 * iVar4 >> 0xe) < 0x8000) {
            sVar3 = psVar11[-6];
            iVar4 = FUN_00c0d5a0(iVar13,(int)param_3[uVar10 + 3],uVar9);
            if (iStack_44 + (sVar3 * iVar4 >> 0xe) < -0x8000) {
              sVar3 = (short)_DAT_00c0d868;
            }
            else {
              sVar3 = psVar11[-6];
              iVar4 = FUN_00c0d5a0(iVar13,(int)param_3[uVar10 + 3],uVar9);
              sVar3 = (short)iStack_44 + (short)(sVar3 * iVar4 >> 0xe);
            }
          }
          else {
            sVar3 = 0x7fff;
          }
          *(short *)(iVar8 + *(short *)(iVar12 + iVar2) * 2) = sVar3;
          sVar3 = *(short *)(iVar12 + iVar2) + 1;
          *(short *)(iVar12 + iVar2) = sVar3;
          if (*psVar11 <= sVar3) {
            *(undefined2 *)(iVar12 + iVar2) = 0;
          }
        }
        uVar10 = uVar10 + 1;
        psVar11 = psVar11 + 1;
      } while (uVar10 != 6);
      if (iVar14 < 0x8000) {
        if (iVar14 < -0x8000) {
          uVar15 = 0xbf800000;
        }
        else {
          uVar15 = VectorSignedFixedToFloat(iVar14,0x20,0xf);
        }
      }
      else {
        uVar15 = uRam00c0d86c;
      }
      FUN_00c0d5c4(uVar15,param_3);
      fVar16 = (float)func_0x00be429c(param_3 + 0x30,_DAT_00c0d858,3);
      pfVar5 = (float *)(param_1 + uVar7 * 8);
      fVar17 = *pfVar5;
      fVar18 = *_DAT_00c0d85c;
      *_DAT_00c0d85c = fVar16;
      *pfVar5 = (fVar16 + fVar18) * 0.5 * *(float *)(param_3 + 0x2c) +
                fVar17 * *(float *)(param_3 + 0x28);
      pfVar5 = (float *)(uVar7 * 8 + 4 + param_1);
      *pfVar5 = fVar16 * *(float *)(param_3 + 0x2c) + *pfVar5 * *(float *)(param_3 + 0x28);
    }
  }
  return;
}



//#### FUNC 00c0d874 size=122 instr=44 vfp=7 callers=1

float FUN_00c0d874(float *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  undefined4 *puVar5;
  float fVar6;
  float fVar7;
  
  pfVar4 = param_1 + 1;
  puVar5 = (undefined4 *)(param_2 + 0x40);
  do {
    iVar1 = func_0x00442974(pfVar4,pfVar4 + -1,0x30,pfVar4,param_4);
    pfVar4 = (float *)(iVar1 + 0x34);
    puVar5 = puVar5 + -1;
    *(undefined4 *)(iVar1 + -4) = *puVar5;
  } while (pfVar4 != param_1 + 0xd1);
  pfVar4 = param_1 + 0x193;
  iVar1 = 0;
  fVar6 = fRam00c0d8f0;
  do {
    if (iVar1 < 8) {
      pfVar3 = param_1;
      do {
        pfVar2 = pfVar3 + 0xd0;
        fVar7 = *pfVar3;
        pfVar3 = pfVar3 + 1;
        fVar6 = fVar6 + *pfVar2 * fVar7;
      } while (pfVar3 != param_1 + 0xd);
    }
    else {
      pfVar3 = pfVar4 + 0xd;
      pfVar2 = param_1;
      do {
        pfVar3 = pfVar3 + -1;
        fVar7 = *pfVar2;
        pfVar2 = pfVar2 + 1;
        fVar6 = fVar6 + *pfVar3 * fVar7;
      } while (pfVar3 != pfVar4);
    }
    iVar1 = iVar1 + 1;
    param_1 = param_1 + 0xd;
    pfVar4 = pfVar4 + -0xd;
  } while (iVar1 != 0x10);
  return fVar6;
}



//#### FUNC 00c0d8f4 size=440 instr=144 vfp=46 callers=1

undefined2 FUN_00c0d8f4(float param_1,float *param_2)

{
  char cVar1;
  float *pfVar2;
  byte bVar3;
  uint uVar4;
  float *pfVar5;
  byte bVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  if ((param_1 <= 20.0) || (DAT_00c0daac <= param_1)) {
    bVar3 = *(byte *)param_2;
    pfVar2 = param_2 + 0x33;
    while (pfVar5 = pfVar2, pfVar5 != (float *)((short)(ushort)bVar3 * 0x21 + (int)(param_2 + 0x33))
          ) {
      pfVar2 = (float *)((int)pfVar5 + 1);
      if (*(byte *)pfVar5 != 0) {
        *(byte *)pfVar5 = *(byte *)pfVar5 - 1;
      }
    }
    if (*(byte *)((int)param_2 + 0x46) == 0) {
      return 0xffff;
    }
    *(byte *)((int)param_2 + 0x46) = *(byte *)((int)param_2 + 0x46) - 1;
  }
  else {
    for (; param_1 < param_2[0x10]; param_1 = param_1 + param_1) {
    }
    for (; param_2[0xf] < param_1; param_1 = param_1 * 0.5) {
    }
    uVar4 = 0;
    bVar3 = *(byte *)param_2;
    fVar11 = 10.0;
    uVar8 = 0;
    fVar12 = DAT_00c0dab0;
    pfVar2 = param_2;
LAB_00c0d974:
    pfVar2 = pfVar2 + 1;
    if ((int)uVar4 < (int)(uint)bVar3) {
      fVar13 = *pfVar2 * param_1;
      if ((DAT_00c0dab4 <= fVar13) || (fVar13 <= DAT_00c0dab8)) goto LAB_00c0da06;
      iVar10 = 4;
      uVar9 = 0x10;
      uVar8 = 8;
      do {
        cVar1 = (char)uVar8;
        if (fVar13 < param_2[uVar9 + 0x12]) {
          cVar1 = -cVar1;
        }
        bVar6 = (char)uVar9 + cVar1;
        iVar10 = iVar10 + -1;
        uVar9 = (uint)bVar6;
        uVar8 = uVar8 >> 1;
      } while (iVar10 != 0);
      if (DAT_00c0dabc <= fVar13 / param_2[uVar9 + 0x12]) {
        if (DAT_00c0dac0 < fVar13 / param_2[uVar9 + 0x12]) {
          bVar6 = bVar6 + 1;
          goto LAB_00c0da68;
        }
      }
      else {
        bVar6 = bVar6 - 1;
LAB_00c0da68:
        uVar9 = (uint)bVar6;
      }
      uVar7 = (short)uVar9 + (short)uVar4 + (short)(uVar4 << 5);
      goto LAB_00c0d98c;
    }
    uVar8 = uVar8 * 0x21;
    if (1.0 <= fVar12) {
      uVar7 = (short)uVar8 + 0x20;
LAB_00c0d98c:
      uVar8 = (uint)uVar7;
    }
    pfVar2 = param_2 + 0x33;
    while (pfVar5 = pfVar2, (float *)((short)(ushort)bVar3 * 0x21 + (int)(param_2 + 0x33)) != pfVar5
          ) {
      pfVar2 = (float *)((int)pfVar5 + 1);
      if (*(byte *)pfVar5 != 0) {
        *(byte *)pfVar5 = *(byte *)pfVar5 - 1;
      }
    }
    bVar3 = *(byte *)((int)param_2 + uVar8 + 0xcc) + 3;
    if (3 < bVar3) {
      bVar3 = 3;
    }
    *(byte *)((int)param_2 + uVar8 + 0xcc) = bVar3;
    if (*(byte *)((int)param_2 + 0x46) != 0) {
      *(byte *)((int)param_2 + 0x46) = *(byte *)((int)param_2 + 0x46) - 1;
    }
    bVar3 = *(byte *)((int)param_2 + uVar8 + 0xcc);
    if (*(byte *)((int)param_2 + 0x46) < bVar3) {
      *(byte *)((int)param_2 + 0x46) = bVar3;
      *(short *)(param_2 + 0x11) = (short)uVar8;
    }
  }
  if (*(byte *)((int)param_2 + 0x46) < 2) {
    return 0xffff;
  }
  return *(undefined2 *)(param_2 + 0x11);
LAB_00c0da06:
  if (ABS(1.0 - fVar13) < fVar11) {
    uVar8 = uVar4 & 0xff;
    fVar12 = fVar13;
    fVar11 = ABS(1.0 - fVar13);
  }
  uVar4 = uVar4 + 1;
  goto LAB_00c0d974;
}



//#### FUNC 00c0dac4 size=74 instr=25 vfp=1 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c0dac4(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  undefined4 extraout_r2;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar2 = _DAT_00c0db10;
  iVar5 = 0;
  while (iVar3 = _DAT_00c0db10, iVar5 < param_2) {
    uVar1 = *(ushort *)(iVar2 + 0x4e0);
    iVar4 = uVar1 + 1;
    *(short *)(iVar2 + 0x4e0) = (short)iVar4;
    uVar6 = FUN_00c0d874(iVar3,param_1 + iVar5 * 4,param_3,iVar4,param_4);
    iVar5 = iVar5 + 0x10;
    *(undefined4 *)(iVar2 + (uVar1 + 0x53a) * 4 + 4) = uVar6;
    param_3 = extraout_r2;
    if (0x7ff < *(ushort *)(iVar2 + 0x4e0)) {
      *(undefined2 *)(iVar2 + 0x4e0) = 0;
    }
  }
  return;
}



//#### FUNC 00c0f2d0 size=100 instr=30 vfp=19 callers=2

void FUN_00c0f2d0(float *param_1,int param_2,int param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar2 = fRam00c0f338;
  fVar1 = fRam00c0f334;
  fVar7 = *param_4;
  for (iVar3 = 0; iVar3 < param_3; iVar3 = iVar3 + 1) {
    fVar5 = *param_1;
    param_1 = param_1 + 1;
    if (-1 < iVar3 << 0x1f) {
      fVar8 = param_4[1];
      fVar6 = param_4[2];
      fVar4 = fVar5 + -fVar8 * fVar1;
      fVar7 = fVar7 + -fVar6 * fVar2;
      param_4[1] = fVar4;
      param_4[2] = fVar7;
      *(float *)(param_2 + (iVar3 >> 1) * 4) = (fVar8 + fVar4 * fVar1 + fVar6 + fVar7 * fVar2) * 0.5
      ;
    }
    fVar7 = fVar5;
  }
  *param_4 = fVar7;
  return;
}



//#### FUNC 00c0f33c size=40 instr=12 vfp=8 callers=0

float FUN_00c0f33c(float param_1)

{
  if (param_1 <= fRam00c0f364) {
    if (param_1 < fRam00c0f368) {
      param_1 = fRam00c0f368;
    }
    return param_1;
  }
  return fRam00c0f364;
}



//#### FUNC 00c0f36c size=32 instr=15 vfp=0 callers=1

int FUN_00c0f36c(int param_1,int param_2)

{
  int iVar1;
  byte *pbVar2;
  
  iVar1 = 0;
  pbVar2 = (byte *)(param_2 + -1);
  do {
    pbVar2 = pbVar2 + 1;
    if ((3 < *pbVar2) && ((int)(*pbVar2 - 3) <= param_1)) {
      iVar1 = iVar1 + 1;
    }
  } while (pbVar2 != (byte *)(param_2 + 9));
  return iVar1;
}



//#### FUNC 00c0f38e size=488 instr=159 vfp=40 callers=0

void FUN_00c0f38e(char *param_1)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  float *pfVar6;
  int iVar7;
  float *pfVar8;
  undefined4 *puVar9;
  int iVar10;
  float fVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float extraout_s13;
  float extraout_s14;
  float extraout_s15;
  float fVar19;
  float fVar20;
  
  iVar3 = DAT_00c0f5a0;
  while (*param_1 != -2) {
    if (*param_1 == '\x04') {
      uVar12 = (uint)*(ushort *)(iVar3 + 0x4e0);
      fVar11 = *DAT_00c0f578;
      pfVar8 = DAT_00c0f578 + -0x800;
      if (uVar12 < 0x201) {
        func_0x004428c0(DAT_00c0f578 + -0xa00,pfVar8 + uVar12 + 0x600,(0x200 - uVar12) * 4);
        iVar10 = (uVar12 + 0x600) * 4 + -0x1800;
        pfVar6 = (float *)(uVar12 * -4 + DAT_00c0f57c + 0x800);
      }
      else {
        iVar10 = 0x800;
        pfVar8 = pfVar8 + uVar12 + 0x3ffffe00;
        pfVar6 = DAT_00c0f578 + -0xa00;
      }
      func_0x004428c0(pfVar6,pfVar8,iVar10);
      pbVar2 = DAT_00c0f580;
      func_0x004428c0(DAT_00c0f57c + -0x808,DAT_00c0f57c,0x800);
      func_0x004394b0(DAT_00c0f584,9);
      func_0x00be461c(DAT_00c0f584,DAT_00c0f584,9);
      fVar16 = DAT_00c0f588;
      iVar10 = 0;
      pbVar2[0] = 0;
      pbVar2[1] = 0;
      pbVar2[2] = 0;
      pbVar2[3] = 0;
      pbVar2[4] = 0;
      pbVar2[5] = 0;
      pbVar2[6] = 0;
      pbVar2[7] = 0;
      pbVar2[8] = 0;
      pbVar2[9] = 0;
      iVar15 = 0xff;
      do {
        iVar14 = 0;
        fVar19 = fVar16;
        for (iVar13 = 1; iVar13 <= iVar15; iVar13 = iVar13 + 1) {
          iVar7 = FUN_00c0f36c(iVar13,pbVar2);
          fVar19 = extraout_s15;
          if (((iVar7 == 0) && (fVar11 < extraout_s14)) && (extraout_s15 < extraout_s14)) {
            iVar14 = iVar13;
            fVar19 = extraout_s14;
          }
          fVar16 = extraout_s13;
        }
        if (iVar14 != 0) {
          iVar15 = iVar14 + -1;
          *(char *)(iVar3 + iVar10 + 0x34f4) = (char)iVar14;
          if (iVar10 == 0) {
            fVar11 = fVar19 * *(float *)(pbVar2 + -4);
          }
        }
        fVar19 = DAT_00c0f590;
        iVar14 = DAT_00c0f584;
        iVar10 = iVar10 + 1;
      } while (iVar10 != 10);
      bVar1 = *pbVar2;
      if (bVar1 == 0) {
        fVar11 = -1.0;
      }
      else {
        fVar11 = (float)func_0x00be4586(DAT_00c0f580,DAT_00c0f584);
        puVar9 = (undefined4 *)(iVar14 + (bVar1 + 0x3ffffffe) * 4);
        fVar16 = (float)func_0x00be4544(*puVar9,puVar9[1],puVar9[2]);
        fVar20 = fVar16 + fVar19;
        fVar16 = fVar16 - fVar19;
        fVar19 = (fVar20 + fVar16) * 0.5;
        iVar14 = iVar14 + 0x808;
        iVar10 = 10;
        do {
          fVar17 = (float)func_0x00be44d0(fVar20,iVar14,9);
          fVar18 = (float)func_0x00be44d0(fVar19,iVar14,9);
          if (fVar17 * fVar18 <= 0.0) {
            fVar16 = fVar19;
          }
          else {
            fVar20 = fVar19;
          }
          iVar10 = iVar10 + -1;
          fVar19 = (fVar20 + fVar16) * 0.5;
        } while (iVar10 != 0);
        fVar11 = (fVar19 * DAT_00c0f594 * DAT_00c0f598) / fVar11;
      }
      uVar4 = FUN_00c0d8f4(fVar11,DAT_00c0f59c);
      *(undefined2 *)(param_1 + 0xc) = uVar4;
      FUN_00c0b658();
      uVar5 = 5;
    }
    else {
      uVar5 = 2;
    }
    func_0x003e8f50(uVar5);
  }
  *param_1 = -1;
  return;
}



//#### FUNC 00c12000 size=72 instr=30 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c12000(char *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (((*param_1 != 's') || (param_1[1] != 'l')) || (param_1[2] != 't')) {
    return 0;
  }
  uVar1 = *(uint *)(param_1 + 3);
  if ((uVar1 << 0x18 | (uVar1 >> 8 & 0xff) << 0x10 | (uVar1 >> 0x10 & 0xff) << 8 | uVar1 >> 0x18) +
      0xf < 0x1f) {
    uVar3 = _DAT_00c12048;
  }
  else {
    iVar2 = FUN_00c2acfc();
    if (iVar2 != 1) {
      return 3;
    }
    uVar3 = _DAT_00c1204c;
  }
  FUN_00c1714c(param_2,uVar3);
  FUN_00c2ad34();
  FUN_00c202c0();
  return 3;
}



//#### FUNC 00c12060 size=86 instr=42 vfp=0 callers=1

void FUN_00c12060(char *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  FUN_00c2009c();
  if (*param_1 == '\0') {
    if (param_1[1] != '\0') {
      return;
    }
    if (param_1[2] != '\0') {
      return;
    }
    if (param_1[3] != '\0') {
      return;
    }
    if (param_1[4] != '\0') {
      return;
    }
    if (param_1[5] != '\0') {
      return;
    }
  }
  else {
    if (*param_1 != -1) {
      return;
    }
    if (param_1[1] != -1) {
      return;
    }
    if (param_1[2] != -1) {
      return;
    }
    if (param_1[3] != -1) {
      return;
    }
    if (param_1[4] != -1) {
      return;
    }
    if (param_1[5] != -1) {
      return;
    }
  }
  uVar2 = *DAT_00c120b8;
  *(undefined2 *)(param_1 + 4) = *(undefined2 *)(DAT_00c120b8 + 1);
  puVar1 = DAT_00c120bc;
  *(undefined4 *)param_1 = uVar2;
  *(undefined4 *)param_1 = *puVar1;
  return;
}



//#### FUNC 00c120c0 size=40 instr=19 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c120c0(char *param_1,undefined1 *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  FUN_00c2006e();
  puVar1 = _DAT_00c120e8;
  if (0xfd < (byte)(*param_1 - 1U)) {
    *(undefined4 *)param_1 = *_DAT_00c120e8;
    uVar2 = puVar1[1];
    param_1[8] = *(char *)(puVar1 + 2);
    *(undefined4 *)(param_1 + 4) = uVar2;
    *param_2 = 8;
  }
  return;
}



//#### FUNC 00c120ec size=4 instr=1 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00c2fe30(int param_1,uint param_2)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_00c2fe78;
  *_DAT_00c2fe78 = *_DAT_00c2fe78 | 1;
  puVar2 = _DAT_00c2fe7c;
  if (param_1 == 0) {
    *_DAT_00c2fe7c = *_DAT_00c2fe7c & 0xfffffdff;
  }
  else {
    *_DAT_00c2fe7c = *_DAT_00c2fe7c | 0x200;
    *puVar2 = *puVar2 & 0xffffffe0;
    *puVar2 = param_2 | *puVar2;
    *puVar2 = *puVar2 | 0x100;
    do {
    } while ((int)(*puVar2 << 0x17) < 0);
  }
  *puVar1 = *puVar1 & 0xfffffffe;
  return;
}



//#### FUNC 00c120f0 size=18 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c120f0(int param_1,undefined1 param_2)

{
  if (param_1 == 1) {
    *_DAT_00c12670 = param_2;
    return;
  }
  return;
}



//#### FUNC 00c120fc size=2 instr=1 vfp=0 callers=1

void FUN_00c120fc(void)

{
  return;
}



//#### FUNC 00c120fe size=42 instr=15 vfp=0 callers=0

void FUN_00c120fe(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iStack_1c;
  int aiStack_18 [2];
  
  iVar1 = FUN_00c20c10();
  if (iVar1 == 1) {
    uVar2 = 3;
  }
  else {
    iVar1 = FUN_00c20c10();
    if (iVar1 != 2) {
      return;
    }
    uVar2 = 5;
  }
  iVar1 = -1;
  iStack_1c = -1;
  iVar3 = *DAT_00c20ad8;
  aiStack_18[0] = 0;
  aiStack_18[1] = 0;
  if (iVar3 == 0) {
    return;
  }
  switch(uVar2) {
  case 1:
    if (*(char *)(iVar3 + 0xf6) == '\x02') {
      FUN_00c20978(5,0xffffffff);
    }
    if (*(char *)(iVar3 + 0xf6) == '\x01') {
      return;
    }
    aiStack_18[0] = 1;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c21184();
    FUN_00c21176();
    break;
  default:
    goto switchD_00c20990_caseD_2;
  case 3:
    iStack_1c = 0;
    func_0x00009a94(*(undefined4 *)(iVar3 + 0xf0),0xffffffff,uVar2 - 1,0,uVar2);
    if (*(int *)(iVar3 + 0xe0) != 0) {
      FUN_00c21156(*(int *)(iVar3 + 0xe0),1,&iStack_1c);
    }
    func_0x00009a54(*(undefined4 *)(iVar3 + 0xf0));
    if (iStack_1c == 2) {
      aiStack_18[0] = iStack_1c;
      *(undefined1 *)(iVar3 + 0xf6) = 3;
      func_0x000099a0(*(undefined4 *)(iVar3 + 0xe8),aiStack_18,0xffffffff);
      iVar4 = 0x191;
      while ((*(char *)(iVar3 + 0xf6) != '\0' && (iVar4 = iVar4 + -1, iVar4 != 0))) {
        func_0x0000f250(1);
      }
    }
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    aiStack_18[0] = 3;
    FUN_00c21184();
    goto LAB_00c20a60;
  case 4:
    if (*(char *)(iVar3 + 0xf6) == '\x01') {
      FUN_00c20978(3,0xffffffff);
    }
    if (*(char *)(iVar3 + 0xf6) == '\x02') {
      return;
    }
    aiStack_18[0] = 4;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c499d2();
    uVar2 = 2;
    break;
  case 5:
    func_0x0000f250(0x32);
    aiStack_18[0] = 5;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c499d4();
LAB_00c20a60:
    uVar2 = 0;
    break;
  case 6:
    func_0x00009a94(*(undefined4 *)(iVar3 + 0xf0),0xffffffff,uVar2 - 1,0,uVar2);
    if (*(char *)(iVar3 + 0xf6) == '\x02') {
      iStack_1c = FUN_00c230f2(0xffffffff);
      if (*(int *)(iVar3 + 0xe4) != 0) {
        FUN_00c499e6(*(int *)(iVar3 + 0xe4),4,&iStack_1c);
      }
    }
    func_0x00009a54(*(undefined4 *)(iVar3 + 0xf0));
    return;
  case 7:
    *(undefined2 *)(iVar3 + 0xf4) = 0xffff;
    goto switchD_00c20990_caseD_2;
  }
  func_0x000099a0(*(undefined4 *)(iVar3 + 0xe8),aiStack_18,0xffffffff);
  for (; (*(byte *)(iVar3 + 0xf6) != uVar2 && (iVar1 != 0)); iVar1 = iVar1 + -1) {
    func_0x0000f250(1);
  }
switchD_00c20990_caseD_2:
  return;
}



//#### FUNC 00c12140 size=76 instr=28 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c12140(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iStack_1c;
  int aiStack_18 [2];
  
  if (*(char *)(_DAT_00c1218c + 1) == '\x03') {
    iVar1 = func_0x0080b0d0();
    if (iVar1 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    uVar2 = 4;
  }
  else {
    iVar1 = func_0x0080b0d0();
    if (iVar1 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    uVar2 = 1;
  }
  iVar1 = -1;
  iStack_1c = -1;
  iVar3 = *DAT_00c20ad8;
  aiStack_18[0] = 0;
  aiStack_18[1] = 0;
  if (iVar3 == 0) {
    return;
  }
  switch(uVar2) {
  case 1:
    if (*(char *)(iVar3 + 0xf6) == '\x02') {
      FUN_00c20978(5,0xffffffff,uVar2 - 1,2,uVar2);
    }
    if (*(char *)(iVar3 + 0xf6) == '\x01') {
      return;
    }
    aiStack_18[0] = 1;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c21184();
    FUN_00c21176();
    break;
  default:
    goto switchD_00c20990_caseD_2;
  case 3:
    iStack_1c = 0;
    func_0x00009a94(*(undefined4 *)(iVar3 + 0xf0),0xffffffff);
    if (*(int *)(iVar3 + 0xe0) != 0) {
      FUN_00c21156(*(int *)(iVar3 + 0xe0),1,&iStack_1c);
    }
    func_0x00009a54(*(undefined4 *)(iVar3 + 0xf0));
    if (iStack_1c == 2) {
      aiStack_18[0] = iStack_1c;
      *(undefined1 *)(iVar3 + 0xf6) = 3;
      func_0x000099a0(*(undefined4 *)(iVar3 + 0xe8),aiStack_18,0xffffffff);
      iVar4 = 0x191;
      while ((*(char *)(iVar3 + 0xf6) != '\0' && (iVar4 = iVar4 + -1, iVar4 != 0))) {
        func_0x0000f250(1);
      }
    }
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    aiStack_18[0] = 3;
    FUN_00c21184();
    goto LAB_00c20a60;
  case 4:
    if (*(char *)(iVar3 + 0xf6) == '\x01') {
      FUN_00c20978(3,0xffffffff,uVar2 - 1,1,uVar2);
    }
    if (*(char *)(iVar3 + 0xf6) == '\x02') {
      return;
    }
    aiStack_18[0] = 4;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c499d2();
    uVar2 = 2;
    break;
  case 5:
    func_0x0000f250(0x32);
    aiStack_18[0] = 5;
    *(undefined1 *)(iVar3 + 0xf6) = 3;
    FUN_00c499d4();
LAB_00c20a60:
    uVar2 = 0;
  }
  func_0x000099a0(*(undefined4 *)(iVar3 + 0xe8),aiStack_18,0xffffffff);
  for (; (*(byte *)(iVar3 + 0xf6) != uVar2 && (iVar1 != 0)); iVar1 = iVar1 + -1) {
    func_0x0000f250(1);
  }
switchD_00c20990_caseD_2:
  return;
}



//#### FUNC 00c12490 size=24 instr=10 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c12490(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_00c124a8;
  while (*pcVar1 == '\x03') {
    func_0x00804450(1);
    func_0x008314e0();
  }
  return;
}



//#### FUNC 00c124ac size=150 instr=52 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c124ac(void)

{
  int iVar1;
  char cVar2;
  
  FUN_00c46c08();
  FUN_00c12490();
  FUN_00c4d20c(100);
  thunk_FUN_00c49878();
  *(undefined1 *)(_DAT_00c46cfc + 1) = 3;
  iVar1 = FUN_00c12720();
  if (iVar1 != 0) {
    cVar2 = 'd';
    do {
      iVar1 = FUN_00c1270c();
      if (iVar1 == 0) break;
      cVar2 = cVar2 + -1;
      func_0x0000f250(10);
    } while (cVar2 != '\0');
  }
  iVar1 = _DAT_00c46d00;
  thunk_FUN_00c126d0();
  FUN_00c12564();
  if (*(char *)(iVar1 + 0x24) == '\x01') {
    FUN_00c24004(0);
    FUN_00c46c04(0x11,0);
    *(undefined1 *)(iVar1 + 0x24) = 0;
  }
  FUN_00c20b7c();
  iVar1 = FUN_00c23a78();
  if (iVar1 != 0) {
    FUN_00c4d20c(100);
    FUN_00c23818();
    FUN_00c4d264(100);
  }
  *_DAT_00c46d04 = 0;
  FUN_00c4d264(100);
  *_DAT_00c46d08 = 0xffffffff;
  return;
}



//#### FUNC 00c124d0 size=104 instr=41 vfp=0 callers=1

void FUN_00c124d0(void)

{
  FUN_00c23878();
  FUN_00c128a4(*DAT_00c12538);
  func_0x00008ed0(DAT_00c12544,DAT_00c12540,0x100,0,0x13,DAT_00c1253c,0,0);
  func_0x00008ed0(DAT_00c12550,DAT_00c1254c,0x100,0,7,DAT_00c12548,0,0);
  func_0x00008ed0(DAT_00c1255c,DAT_00c12558,0x140,0,9,DAT_00c12554,0,0);
  *DAT_00c12560 = 1;
  return;
}



//#### FUNC 00c12564 size=92 instr=33 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c12564(void)

{
  int iVar1;
  char cVar2;
  
  *_DAT_00c125c0 = 0;
  cVar2 = '\x15';
  while ((iVar1 = func_0x008095cc(), iVar1 == 1 && (cVar2 = cVar2 + -1, cVar2 != '\0'))) {
    func_0x0000f250(100);
  }
  func_0x00806294(0xb);
  func_0x00009084(*_DAT_00c125c4);
  func_0x00009084(*_DAT_00c125c8);
  func_0x00009084(*_DAT_00c125cc);
  FUN_00c129c0();
  FUN_00c12968();
  func_0x0001fd20();
  FUN_00c483a0(0x10);
  return 0x40;
}



//#### FUNC 00c125d0 size=152 instr=61 vfp=0 callers=2

void FUN_00c125d0(uint *param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_00c3c388(10);
  if ((iVar1 != 0) && (iVar1 = FUN_00c3c388(0xb), iVar1 != 0)) {
    *param_1 = 0;
    uVar2 = FUN_00c3c388(9);
    *param_1 = *param_1 | uVar2 & 0xf;
    uVar2 = FUN_00c3c388(8);
    *param_1 = *param_1 | (uVar2 & 7) << 4;
    uVar2 = FUN_00c3c388(7);
    *param_1 = *param_1 | (uVar2 & 0x1ff) << 7;
    uVar2 = FUN_00c3c388(6);
    *param_1 = *param_1 | (uVar2 & 0xf) << 0x10;
    uVar2 = FUN_00c3c388(5);
    *param_1 = *param_1 | (uVar2 & 0xf) << 0x14;
    uVar2 = FUN_00c3c388(4);
    *param_1 = *param_1 | (uVar2 & 7) << 0x18;
    uVar2 = FUN_00c3c388(3);
    *param_1 = *param_1 | (uVar2 & 7) << 0x1b;
  }
  return;
}



//#### FUNC 00c12674 size=16 instr=7 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c12674(void)

{
  undefined4 *puVar1;
  undefined4 *puVar3;
  undefined4 *puVar2;
  
  puVar1 = _DAT_00c12688;
  puVar2 = _DAT_00c12684;
  do {
    puVar3 = puVar2 + 1;
    *puVar2 = 0;
    puVar2 = puVar3;
  } while (puVar3 != puVar1);
  return;
}



//#### FUNC 00c1268c size=22 instr=9 vfp=0 callers=9

bool FUN_00c1268c(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = func_0x00c1c020(*(undefined2 *)(*param_1 + 0xe),*(undefined1 *)((int)param_1 + 7),param_2,
                          *param_1,param_4);
  return iVar1 == 0;
}



//#### FUNC 00c126a4 size=40 instr=18 vfp=0 callers=1

bool FUN_00c126a4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_18 = param_1;
  uStack_14 = param_2;
  uStack_10 = param_3;
  iVar1 = FUN_00c23a98(&uStack_18);
  if (-1 < iVar1) {
    FUN_00c1a2f4(&uStack_18,*DAT_00c126cc,param_1,param_2);
  }
  return -1 < iVar1;
}



//#### FUNC 00c126d0 size=188 instr=80 vfp=0 callers=1

/* WARNING: Possible PIC construction at 0x00c126e2: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_00c126d0(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  ushort *in_r3;
  ushort *puVar9;
  ushort *unaff_r4;
  ushort *unaff_r5;
  ushort *unaff_r6;
  ushort *unaff_r7;
  ushort *unaff_lr;
  ushort *puStack_8;
  
  puVar6 = _DAT_00c12708;
  if ((*(byte *)(_DAT_00c12700 + 0x24) & 7) == 0) {
    if (-1 < (int)((uint)*(byte *)(_DAT_00c12708 + 2) << 0x1b)) {
      return _DAT_00c12708;
    }
    *(undefined1 *)((int)_DAT_00c12708 + 0x11) = 0;
    uVar1 = *_DAT_00c12704;
    puVar9 = in_r3;
  }
  else {
    puVar6 = (undefined4 *)(_DAT_00c12700 + 0x1e);
    uVar1 = *_DAT_00c12704;
    unaff_lr = (ushort *)0xc126e7;
    puVar9 = _DAT_00c12704;
    register0x00000054 = (BADSPACEBASE *)&puStack_8;
  }
  puStack_8 = in_r3;
  *(ushort **)((int)register0x00000054 + -4) = unaff_lr;
  *(ushort **)((int)register0x00000054 + -8) = unaff_r7;
  *(ushort **)((int)register0x00000054 + -0xc) = unaff_r6;
  *(ushort **)((int)register0x00000054 + -0x10) = unaff_r5;
  *(ushort **)((int)register0x00000054 + -0x14) = unaff_r4;
  *(ushort **)((int)register0x00000054 + -0x18) = puVar9;
  uVar2 = *_DAT_00c1a9c4;
  iVar7 = func_0x00807f10(puVar6,0,6);
  iVar5 = _DAT_00c1a9c8;
  if (iVar7 == 0) {
    return (undefined4 *)0x0;
  }
  uVar1 = uVar1 & uVar2;
  if (uVar1 == 0) {
LAB_00c1a968:
    puVar6 = (undefined4 *)0x0;
  }
  else {
    if (((*(byte *)(_DAT_00c1a9c8 + 8) & 0x10) == 0) && (*(char *)(_DAT_00c1a9c8 + 0x24) == '\0')) {
      puVar8 = *(undefined4 **)(_DAT_00c1a9c8 + 0x2c);
      *puVar8 = *puVar6;
      *(undefined2 *)(puVar8 + 1) = *(undefined2 *)(puVar6 + 1);
      *(undefined2 *)(iVar5 + 0x28) = 0;
      *(ushort *)(iVar5 + 0x26) = uVar1;
      FUN_00c1a64e(iVar5 + 0x24);
      cVar4 = *(char *)(iVar5 + 0x24);
    }
    else {
      iVar7 = func_0x00068caa(_DAT_00c1a9c8,puVar6,6);
      if (iVar7 != 0) goto LAB_00c1a968;
      sVar3 = *(short *)(iVar5 + 0x28);
      if (sVar3 == 0) {
        *(ushort *)(iVar5 + 0x26) = uVar1;
      }
      else {
        *(ushort *)(iVar5 + 0x26) = *(ushort *)(iVar5 + 0x26) | uVar1;
      }
      iVar7 = *(int *)(iVar5 + 0x2c);
      *(ushort *)(iVar7 + 0x18) =
           *(ushort *)(iVar7 + 0x18) & ~*(ushort *)(iVar5 + 0x26) | *(ushort *)(iVar7 + 0x1a);
      if (sVar3 == 0) {
        FUN_00c1a64e(_DAT_00c1a9cc);
      }
      cVar4 = *(char *)(iVar5 + 0x24);
    }
    puVar6 = (undefined4 *)(uint)(cVar4 != '\0');
  }
  return puVar6;
}



//#### FUNC 00c1270c size=16 instr=6 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte FUN_00c1270c(void)

{
  byte bVar1;
  
  bVar1 = *(byte *)(_DAT_00c1271c + 0x24) & 7;
  if ((*(byte *)(_DAT_00c1271c + 0x24) & 7) != 0) {
    bVar1 = 1;
  }
  return bVar1;
}



//#### FUNC 00c12720 size=46 instr=18 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte FUN_00c12720(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined4 extraout_r2;
  
  if (*_DAT_00c12750 == '\x11') {
    func_0x00807c4c(_DAT_00c12754);
    func_0x0000f250(10);
    param_3 = extraout_r2;
  }
  bVar1 = *(byte *)(_DAT_00c12758 + 0x24) & 7;
  if ((*(byte *)(_DAT_00c12758 + 0x24) & 7) != 0) {
    FUN_00c14c14(*(undefined2 *)(_DAT_00c12758 + 0x1c),0x13,param_3,_DAT_00c12758,param_4);
    bVar1 = 1;
  }
  return bVar1;
}



//#### FUNC 00c1275c size=26 instr=10 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte FUN_00c1275c(void)

{
  byte bVar1;
  
  bVar1 = *(byte *)(_DAT_00c12778 + 0x24) & 7;
  if ((*(byte *)(_DAT_00c12778 + 0x24) & 7) != 0) {
    bVar1 = (*(byte *)(_DAT_00c12778 + 8) & 7) == 1;
  }
  return bVar1;
}



//#### FUNC 00c12848 size=258 instr=107 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c12848(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 unaff_lr;
  
  puVar3 = _DAT_00c12834;
  if (param_1 == 0) {
    if (((*(byte *)(_DAT_00c12834 + 4) & 7) == 1) &&
       (iVar5 = func_0x008079c0(_DAT_00c12834 + 1,1,param_3,param_4), puVar4 = _DAT_00c12838,
       iVar5 != 0)) {
      *_DAT_00c12838 = 0;
      *(undefined2 *)(puVar4 + 1) = 0;
      iVar5 = func_0x00068caa(puVar3 + 1,puVar4,6);
      if (iVar5 == 0) {
        uVar6 = 1;
      }
      else {
        uVar1 = *puVar3;
        *(char *)puVar4 = (char)uVar1;
        *(char *)((int)puVar4 + 1) = (char)((ushort)uVar1 >> 8);
        *(undefined1 *)((int)puVar4 + 2) = 0x13;
        iVar5 = func_0x0080846a(0x406,3,puVar4);
        uVar6 = (uint)(iVar5 != 0);
      }
    }
    else {
      uVar6 = 0;
    }
    return uVar6;
  }
  iVar5 = FUN_00c1275c();
  if (iVar5 == 1) {
    return 1;
  }
  uVar6 = func_0x00807070();
  iVar5 = _DAT_00c1b968;
  puVar2 = _DAT_00c127d8;
  iVar7 = (uint)*(byte *)(_DAT_00c1b968 + 0x50) << 0x1b;
  if (iVar7 < 0) {
    if ((*(char *)(_DAT_00c1b968 + 0x4d) != '\0') && (*(char *)(_DAT_00c1b968 + 0x4d) != -0x6f)) {
      uVar6 = func_0x00c1c020(*(undefined2 *)(*(int *)(_DAT_00c1b968 + 0x48) + 0xe),
                              *(undefined1 *)(_DAT_00c1b968 + 0x4f),_DAT_00c1b96c);
      *(undefined1 *)(iVar5 + 0x4d) = 0x91;
    }
    return uVar6;
  }
  uVar6 = *(byte *)(_DAT_00c127d4 + 0x24) & 7;
  if ((*(byte *)(_DAT_00c127d4 + 0x24) & 7) != 0) {
    uVar1 = *(undefined2 *)(_DAT_00c127d4 + 0x1c);
    *_DAT_00c127d8 = (char)uVar1;
    puVar2[1] = (char)((ushort)uVar1 >> 8);
    puVar2[2] = 0x40;
    puVar2[3] = 0x1f;
    puVar2[4] = 0;
    puVar2[5] = 0;
    puVar2[6] = 0x40;
    puVar2[7] = 0x1f;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[0xd] = 0;
    puVar2[10] = 0xff;
    puVar2[0xb] = 0xff;
    puVar2[0xc] = 0x60;
    puVar2[0xe] = 0xff;
    puVar2[0xf] = 0x88;
    puVar2[0x10] = 3;
    iVar5 = func_0x0080846a(0x428,0x11,puVar2,3,iVar7,unaff_lr);
    uVar6 = 0;
    if (iVar5 != 0) {
      uVar6 = 1;
    }
  }
  return uVar6;
}



//#### FUNC 00c12878 size=6 instr=3 vfp=0 callers=1

void FUN_00c12878(undefined1 param_1)

{
  *(undefined1 *)(DAT_00c12880 + 7) = param_1;
  return;
}



//#### FUNC 00c128a4 size=28 instr=10 vfp=0 callers=1

void FUN_00c128a4(uint param_1)

{
  ushort uVar1;
  
  if ((param_1 & 0x18) == 0) {
    param_1 = param_1 | 0x4000;
  }
  else {
    param_1 = param_1 | 0x5000;
  }
  uVar1 = (ushort)param_1;
  if ((int)(param_1 << 0x1a) < 0) {
    uVar1 = uVar1 | 0x2000;
  }
  *DAT_00c128c0 = uVar1;
  return;
}



//#### FUNC 00c128c4 size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_00c128c4(void)

{
  return *_DAT_00c128cc;
}



//#### FUNC 00c128d0 size=74 instr=35 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c128d0(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  puVar1 = _DAT_00c12900;
  *_DAT_00c128fc = 0;
  *_DAT_00c12904 = 0;
  *_DAT_00c12908 = 0;
  *_DAT_00c1290c = 0;
  *_DAT_00c12910 = 0;
  *puVar1 = 1;
  iVar2 = _DAT_00c12914;
  *(undefined1 *)(_DAT_00c12914 + 3) = 0;
  iVar3 = _DAT_00c12918;
  *(undefined1 *)(iVar2 + 1) = 1;
  *(undefined1 *)(iVar3 + 3) = 1;
  *(undefined1 *)(iVar3 + 4) = 1;
  pcVar4 = _DAT_00c16e54;
  if (*_DAT_00c16e54 != '\0') {
    func_0x0080708c(_DAT_00c16e58);
  }
  *(undefined1 *)(_DAT_00c16e5c + 1) = 1;
  *_DAT_00c16e60 = 0;
  *pcVar4 = '\0';
  return;
}



//#### FUNC 00c12964 size=4 instr=1 vfp=0 callers=1

/* WARNING: Possible PIC construction at 0x00c126e2: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * thunk_FUN_00c126d0(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  ushort *in_r3;
  ushort *puVar9;
  ushort *unaff_r4;
  ushort *unaff_r5;
  ushort *unaff_r6;
  ushort *unaff_r7;
  ushort *unaff_lr;
  ushort *puStack_8;
  
  puVar6 = _DAT_00c12708;
  if ((*(byte *)(_DAT_00c12700 + 0x24) & 7) == 0) {
    if (-1 < (int)((uint)*(byte *)(_DAT_00c12708 + 2) << 0x1b)) {
      return _DAT_00c12708;
    }
    *(undefined1 *)((int)_DAT_00c12708 + 0x11) = 0;
    uVar1 = *_DAT_00c12704;
    puVar9 = in_r3;
  }
  else {
    puVar6 = (undefined4 *)(_DAT_00c12700 + 0x1e);
    uVar1 = *_DAT_00c12704;
    unaff_lr = (ushort *)0xc126e7;
    puVar9 = _DAT_00c12704;
    register0x00000054 = (BADSPACEBASE *)&puStack_8;
  }
  puStack_8 = in_r3;
  *(ushort **)((int)register0x00000054 + -4) = unaff_lr;
  *(ushort **)((int)register0x00000054 + -8) = unaff_r7;
  *(ushort **)((int)register0x00000054 + -0xc) = unaff_r6;
  *(ushort **)((int)register0x00000054 + -0x10) = unaff_r5;
  *(ushort **)((int)register0x00000054 + -0x14) = unaff_r4;
  *(ushort **)((int)register0x00000054 + -0x18) = puVar9;
  uVar2 = *_DAT_00c1a9c4;
  iVar7 = func_0x00807f10(puVar6,0,6);
  iVar5 = _DAT_00c1a9c8;
  if (iVar7 == 0) {
    return (undefined4 *)0x0;
  }
  uVar1 = uVar1 & uVar2;
  if (uVar1 == 0) {
LAB_00c1a968:
    puVar6 = (undefined4 *)0x0;
  }
  else {
    if (((*(byte *)(_DAT_00c1a9c8 + 8) & 0x10) == 0) && (*(char *)(_DAT_00c1a9c8 + 0x24) == '\0')) {
      puVar8 = *(undefined4 **)(_DAT_00c1a9c8 + 0x2c);
      *puVar8 = *puVar6;
      *(undefined2 *)(puVar8 + 1) = *(undefined2 *)(puVar6 + 1);
      *(undefined2 *)(iVar5 + 0x28) = 0;
      *(ushort *)(iVar5 + 0x26) = uVar1;
      FUN_00c1a64e(iVar5 + 0x24);
      cVar4 = *(char *)(iVar5 + 0x24);
    }
    else {
      iVar7 = func_0x00068caa(_DAT_00c1a9c8,puVar6,6);
      if (iVar7 != 0) goto LAB_00c1a968;
      sVar3 = *(short *)(iVar5 + 0x28);
      if (sVar3 == 0) {
        *(ushort *)(iVar5 + 0x26) = uVar1;
      }
      else {
        *(ushort *)(iVar5 + 0x26) = *(ushort *)(iVar5 + 0x26) | uVar1;
      }
      iVar7 = *(int *)(iVar5 + 0x2c);
      *(ushort *)(iVar7 + 0x18) =
           *(ushort *)(iVar7 + 0x18) & ~*(ushort *)(iVar5 + 0x26) | *(ushort *)(iVar7 + 0x1a);
      if (sVar3 == 0) {
        FUN_00c1a64e(_DAT_00c1a9cc);
      }
      cVar4 = *(char *)(iVar5 + 0x24);
    }
    puVar6 = (undefined4 *)(uint)(cVar4 != '\0');
  }
  return puVar6;
}



//#### FUNC 00c12968 size=18 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c12968(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c1297c;
  if (*_DAT_00c1297c != 0) {
    func_0x000097fc();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c129c0 size=32 instr=14 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c129c0(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c129e0;
  if (*_DAT_00c129e0 != 0) {
    func_0x000097fc();
    *piVar1 = 0;
  }
  piVar1 = _DAT_00c129e4;
  if (*_DAT_00c129e4 != 0) {
    func_0x000097fc();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c1386c size=40 instr=17 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c1386c(void)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = 1;
  puVar1 = _DAT_00c13894;
  while ((puVar1 = puVar1 + 1, (_DAT_00c13898 & *puVar1) == 0 ||
         (*(char *)((int)_DAT_00c13894 + iVar2 + 0x93) != '\x01'))) {
    iVar2 = iVar2 + 1;
    if (iVar2 == 5) {
      return 0;
    }
  }
  return 1;
}



//#### FUNC 00c13a94 size=92 instr=40 vfp=0 callers=0

void FUN_00c13a94(int param_1)

{
  byte *pbVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  byte bVar4;
  
  uVar3 = DAT_00c13af8;
  puVar2 = DAT_00c13af4;
  pbVar1 = DAT_00c13af0;
  if (param_1 == 0) {
    bVar4 = *DAT_00c13af0;
    if (bVar4 == 0) {
      *DAT_00c13af0 = 1;
    }
    else if (bVar4 == 1) {
      *DAT_00c13af4 = 0xffffffff;
      puVar2[1] = 0xffffffff;
      *(undefined2 *)(puVar2 + 2) = 0xffff;
      func_0x00068c24(uVar3,0xff,0x10);
      puVar2 = DAT_00c13afc;
      *pbVar1 = 0;
      *puVar2 = 0x3f800000;
      *DAT_00c13b00 = 1;
    }
    else {
      *DAT_00c13af0 = bVar4 & 0x7f;
    }
  }
  else if (param_1 == 1) {
    bVar4 = *DAT_00c13af0;
    if ((int)((uint)bVar4 << 0x18) < 0) {
      bVar4 = bVar4 & 0x7f;
    }
    else {
      bVar4 = bVar4 | 0x80;
    }
    *DAT_00c13af0 = bVar4;
  }
  return;
}



//#### FUNC 00c13b04 size=120 instr=52 vfp=0 callers=0

void FUN_00c13b04(int param_1)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  byte *pbVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  undefined4 *puVar8;
  undefined4 *puVar7;
  
  puVar4 = DAT_00c13b84;
  puVar5 = DAT_00c13b80;
  pbVar3 = DAT_00c13b7c;
  if (param_1 == 0) {
    bVar6 = *DAT_00c13b7c;
    if (bVar6 == 0) {
      bVar6 = 1;
    }
    else {
      if (bVar6 == 1) {
        *DAT_00c13b84 = *DAT_00c13b80;
        puVar4[1] = puVar5[1];
        *(undefined2 *)(puVar4 + 2) = *(undefined2 *)(puVar5 + 2);
        puVar4 = DAT_00c13b88;
        puVar7 = puVar5;
        do {
          puVar8 = puVar7 + 1;
          *puVar4 = *puVar7;
          puVar2 = DAT_00c13b90;
          puVar4 = puVar4 + 1;
          puVar7 = puVar8;
        } while (puVar8 != puVar5 + 4);
        uVar1 = *DAT_00c13b8c;
        *(undefined1 *)(DAT_00c13b90 + 3) = *(undefined1 *)(DAT_00c13b8c + 1);
        puVar5 = DAT_00c13b94;
        *(undefined2 *)((int)puVar2 + 10) = uVar1;
        puVar4 = puVar2;
        do {
          puVar7 = puVar4 + 1;
          *puVar5 = *puVar4;
          puVar5 = puVar5 + 1;
          puVar4 = puVar7;
        } while (puVar7 != puVar2 + 4);
        *pbVar3 = 0;
        *DAT_00c13b98 = 1;
        return;
      }
      bVar6 = bVar6 & 0x7f;
    }
  }
  else {
    if (param_1 != 1) {
      return;
    }
    bVar6 = *DAT_00c13b9c == 0;
    pbVar3 = DAT_00c13b9c;
  }
  *pbVar3 = bVar6;
  return;
}



//#### FUNC 00c14000 size=118 instr=48 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14000(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  
  uVar2 = DAT_00c14080;
  *DAT_00c14078 = DAT_00c1407c;
  puVar3 = DAT_00c14084;
  *DAT_00c14084 = DAT_00c14088;
  puVar3[1] = DAT_00c1408c;
  puVar3[2] = DAT_00c14090;
  puVar3[3] = DAT_00c14094;
  puVar3[4] = DAT_00c14098;
  puVar3[5] = DAT_00c1409c;
  puVar3[6] = DAT_00c140a0;
  *DAT_00c140a4 = DAT_00c140a8;
  *DAT_00c140ac = DAT_00c140b0;
  func_0x0001fb0c(0x39,uVar2);
  iVar4 = DAT_00c140b4;
  uVar5 = 0;
  do {
    func_0x0001fb9c((uVar5 & 0xff) << 8 | 0x39,0);
    iVar1 = uVar5 * 0x208;
    uVar5 = uVar5 + 1;
    func_0x00068c24(iVar1 + iVar4,0,0x208);
  } while (uVar5 != 4);
  func_0x0001cbec(1,2);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c140b8 size=62 instr=21 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c140b8(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = _DAT_00c140f8;
  uVar3 = 0;
  do {
    func_0x0001fb9c((uVar3 & 0xff) << 8 | 0x39,0);
    iVar1 = uVar3 * 0x208;
    uVar3 = uVar3 + 1;
    func_0x00068c24(iVar1 + iVar2,0,0x208);
  } while (uVar3 != 4);
  func_0x0001cbec(1,2);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1411e size=54 instr=22 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1411e(void)

{
  uint *puVar1;
  undefined2 *puVar2;
  undefined4 *puVar3;
  undefined2 *puVar5;
  undefined2 *puVar4;
  
  puVar1 = _DAT_00c14154;
  *_DAT_00c14154 = *_DAT_00c14154 & 0xfffffeff;
  *puVar1 = *puVar1 | 0x80000000;
  puVar2 = _DAT_00c1415c;
  do {
  } while ((int)*puVar1 < 0);
  puVar4 = _DAT_00c14158;
  do {
    puVar5 = puVar4 + 1;
    *puVar4 = 0x6000;
    puVar3 = _DAT_00c14160;
    puVar4 = puVar5;
  } while (puVar5 != puVar2);
  *_DAT_00c14160 = 0;
  puVar3[3] = 0xffffffff;
  return;
}



//#### FUNC 00c14164 size=198 instr=99 vfp=0 callers=1

void FUN_00c14164(void)

{
  undefined1 *puVar1;
  
  *DAT_00c1422c = 0x1c;
  *DAT_00c14230 = 100;
  *DAT_00c14234 = 0x32;
  *DAT_00c14238 = 6;
  *DAT_00c1423c = 7;
  *DAT_00c14240 = 9;
  *DAT_00c14244 = 0;
  puVar1 = DAT_00c1424c;
  *DAT_00c14248 = 0x1e;
  *puVar1 = 3;
  *DAT_00c14250 = 7;
  *DAT_00c14254 = 8;
  *DAT_00c14258 = 9;
  *DAT_00c1425c = 10;
  *DAT_00c14260 = 0xb;
  *DAT_00c14264 = 0xc;
  *DAT_00c14268 = 0xd;
  *DAT_00c1426c = 0xe;
  *DAT_00c14270 = 0xf;
  *DAT_00c14274 = 0x10;
  *DAT_00c14278 = 0x11;
  *DAT_00c1427c = 0x12;
  *DAT_00c14280 = 0x13;
  *DAT_00c14284 = 0x1c;
  *DAT_00c14288 = 1;
  *DAT_00c1428c = 2;
  *DAT_00c14290 = 3;
  *DAT_00c14294 = 0x1e;
  *DAT_00c14298 = 0xe;
  *DAT_00c1429c = 2;
  *DAT_00c142a0 = 0x12;
  puVar1 = DAT_00c142a8;
  *DAT_00c142a4 = 2;
  *puVar1 = 0x16;
  *DAT_00c142ac = 3;
  *DAT_00c142b0 = 0x16;
  *DAT_00c142b4 = 3;
  *DAT_00c142b8 = 10;
  *DAT_00c142bc = 2;
  return;
}



//#### FUNC 00c142c0 size=98 instr=43 vfp=0 callers=1

void FUN_00c142c0(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = DAT_00c14324;
  *(undefined1 *)(DAT_00c14324 + 0x1b) = 0xfa;
  *(undefined1 *)(iVar1 + 0x1c) = 10;
  iVar1 = DAT_00c1432c;
  puVar2 = DAT_00c14328;
  *(ushort *)(DAT_00c1432c + 0xfa) = (ushort)*(byte *)((int)DAT_00c14328 + 0x31) << 7;
  *(ushort *)(iVar1 + 0xfc) = (ushort)*(byte *)((int)puVar2 + 0x32) << 7;
  *(undefined1 *)(iVar1 + 0xfe) = *(undefined1 *)((int)puVar2 + 0x33);
  *DAT_00c14330 = 1;
  puVar2[4] = DAT_00c14334;
  puVar2[3] = DAT_00c14338;
  puVar2[2] = DAT_00c1433c;
  *puVar2 = DAT_00c14340;
  puVar2[1] = DAT_00c14344;
  puVar2[8] = DAT_00c14348;
  puVar2[5] = DAT_00c1434c;
  puVar2[6] = DAT_00c14350;
  puVar2[7] = DAT_00c14354;
  puVar2[9] = DAT_00c14358;
  puVar2[10] = DAT_00c1435c;
  puVar2[0xb] = DAT_00c14360;
  return;
}



//#### FUNC 00c14364 size=788 instr=316 vfp=0 callers=2

void FUN_00c14364(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint *puVar6;
  uint *puVar7;
  uint uVar8;
  undefined4 uVar9;
  char cVar10;
  undefined1 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined2 *puVar16;
  undefined2 *puVar15;
  int iVar17;
  undefined4 *puVar18;
  undefined4 *puVar19;
  uint uVar20;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  
  local_28 = param_1;
  local_24 = param_2;
  uStack_20 = param_3;
  FUN_00c14164();
  puVar14 = DAT_00c14644;
  *DAT_00c14644 = DAT_00c14648;
  puVar14[1] = DAT_00c1464c;
  puVar14[2] = DAT_00c14650;
  puVar14[3] = DAT_00c14654;
  puVar14[4] = DAT_00c14658;
  puVar14[5] = DAT_00c1465c;
  puVar14[6] = DAT_00c14660;
  puVar14[7] = DAT_00c14664;
  puVar14 = DAT_00c14668;
  DAT_00c14668[0x11] = DAT_00c1466c;
  *puVar14 = DAT_00c14670;
  puVar14[1] = DAT_00c14674;
  puVar14[2] = DAT_00c14678;
  puVar14[3] = DAT_00c1467c;
  puVar14[5] = DAT_00c14680;
  puVar14[6] = DAT_00c14684;
  puVar14[7] = DAT_00c14688;
  puVar14[8] = DAT_00c1468c;
  puVar14[9] = DAT_00c14690;
  puVar14[4] = DAT_00c14694;
  puVar14[0xb] = DAT_00c14698;
  puVar14[0x13] = DAT_00c1469c;
  puVar14[0x14] = DAT_00c146a0;
  puVar14[0x15] = DAT_00c146a4;
  puVar14[0x16] = DAT_00c146a8;
  puVar14[0x17] = DAT_00c146ac;
  puVar14[0xc] = DAT_00c146b0;
  puVar14[0xd] = DAT_00c146b4;
  puVar13 = DAT_00c146b8;
  DAT_00c146b8[1] = DAT_00c146bc;
  puVar14[10] = DAT_00c146c0;
  puVar14[0xf] = DAT_00c146c4;
  puVar14[0xe] = DAT_00c146c8;
  puVar14[0x10] = DAT_00c146cc;
  *puVar13 = DAT_00c146d0;
  puVar13[2] = DAT_00c146d4;
  puVar13 = DAT_00c146e0;
  puVar14 = DAT_00c146dc;
  func_0x00068c24(DAT_00c146d8,0,0x124);
  func_0x00068c24(DAT_00c146e4,0,0x28);
  func_0x00068c24(DAT_00c146e8,0,0x270);
  func_0x00068c24(DAT_00c146ec,0,0xd0);
  *puVar14 = 0;
  puVar14[1] = 0;
  func_0x00068c24(DAT_00c146f0,0,0x3c);
  func_0x00068c24(DAT_00c146f4,0,0x5c);
  func_0x00068c24(DAT_00c146f8,0,0x468);
  func_0x00068c24(DAT_00c146fc,0,0x6c);
  func_0x00068c24(DAT_00c14700,0,0x94);
  uVar9 = DAT_00c14704;
  *puVar13 = 0;
  puVar13[1] = 0;
  puVar13[2] = 0;
  func_0x0001fb0c(0x3b,uVar9);
  local_28 = *DAT_00c14708;
  local_24 = CONCAT22(local_24._2_2_,*(undefined2 *)(DAT_00c14708 + 1));
  FUN_00c12060(&local_28);
  func_0x0002aba0(&local_28);
  FUN_00c142c0();
  puVar3 = DAT_00c14714;
  puVar11 = DAT_00c1470c;
  puVar15 = DAT_00c14710;
  do {
    puVar16 = puVar15 + 1;
    *puVar15 = 0x6000;
    puVar11 = puVar11 + 1;
    *puVar11 = 0xff;
    puVar15 = puVar16;
  } while (puVar16 != puVar3);
  func_0x0001f7a6();
  func_0x0002c360();
  uVar4 = DAT_00c1471c;
  uVar9 = DAT_00c14718;
  uVar20 = 0;
  do {
    uVar8 = uVar20 & 0xff;
    uVar20 = uVar20 + 1;
    func_0x000295b8(uVar8,uVar4,uVar9);
    uVar5 = DAT_00c14720;
    iVar17 = DAT_00c146f4;
    iVar2 = DAT_00c146e4;
    iVar1 = DAT_00c146d8;
  } while (uVar20 != 7);
  *(undefined2 *)(DAT_00c146f4 + 0x34) = 0x2000;
  *(undefined2 *)(iVar17 + 0x42) = 0x38;
  *(undefined2 *)(iVar1 + 0x120) = 0;
  *(undefined1 *)(iVar17 + 0x41) = 0;
  *(undefined1 *)(iVar17 + 0x5b) = 0;
  *(undefined1 *)(iVar17 + 0x3d) = 0;
  *(undefined1 *)(iVar17 + 0x59) = 1;
  *(undefined1 *)(iVar17 + 0x5a) = 1;
  *(undefined1 *)(iVar2 + 0x19) = 1;
  *(undefined1 *)((int)puVar14 + 1) = 1;
  func_0x00068c24(uVar5,0,0xf0);
  *DAT_00c14724 = DAT_00c14728;
  iVar17 = DAT_00c1472c;
  *(undefined1 *)(iVar1 + 0xf8) = 0;
  *(undefined1 *)(iVar17 + 0x30) = 0xe;
  puVar11 = DAT_00c14730;
  *(undefined1 *)(iVar1 + 0x100) = 0;
  *puVar11 = 0xe;
  *(undefined4 *)(iVar1 + 0x108) = 0x1b;
  *(undefined4 *)(iVar1 + 0x10c) = DAT_00c14734;
  iVar17 = DAT_00c146ec;
  *(undefined1 *)(iVar1 + 0xff) = 0;
  *(undefined1 *)(iVar17 + 0xae) = 1;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined1 *)puVar13 = 0;
  *(undefined1 *)(iVar2 + 0x1a) = 0;
  *(undefined1 *)(iVar2 + 0x1d) = 0;
  func_0x0002d074();
  func_0x000286f8();
  FUN_00c4d68c();
  func_0x00068bc0(DAT_00c146e8,DAT_00c14738,0x46);
  func_0x00068bc0(DAT_00c14740,DAT_00c1473c,0x46);
  puVar19 = DAT_00c14744 + 4;
  puVar14 = DAT_00c14748;
  puVar13 = DAT_00c14744;
  do {
    puVar18 = puVar13;
    puVar12 = puVar14;
    uVar9 = puVar18[1];
    *puVar12 = *puVar18;
    puVar12[1] = uVar9;
    puVar13 = puVar18 + 2;
    puVar14 = puVar12 + 2;
  } while (puVar13 != puVar19);
  uVar9 = *puVar13;
  *(undefined1 *)(puVar12 + 3) = *(undefined1 *)(puVar18 + 3);
  puVar12[2] = uVar9;
  puVar14 = DAT_00c1474c;
  iVar1 = DAT_00c146e8;
  iVar17 = 0;
  do {
    cVar10 = (char)iVar17;
    if (*(char *)(iVar17 * 3 + DAT_00c146e8 + 0x8c) == -1) goto LAB_00c1459e;
    iVar17 = iVar17 + 1;
  } while (iVar17 != 7);
  cVar10 = '\a';
LAB_00c1459e:
  *(char *)(DAT_00c146e8 + 0x14a) = cVar10 + -1;
  puVar13 = DAT_00c14750;
  puVar19 = puVar14;
  do {
    puVar18 = puVar19 + 1;
    puVar12 = puVar13 + 1;
    *puVar13 = *puVar19;
    puVar13 = puVar12;
    puVar19 = puVar18;
  } while (puVar18 != puVar14 + 5);
  *(undefined1 *)puVar12 = *(undefined1 *)puVar18;
  puVar14 = DAT_00c14754;
  iVar17 = 0;
  do {
    cVar10 = (char)iVar17;
    if (*(char *)(iVar17 * 3 + iVar1 + 0xa1) == -1) goto LAB_00c145d6;
    iVar17 = iVar17 + 1;
  } while (iVar17 != 7);
  cVar10 = '\a';
LAB_00c145d6:
  *(char *)(iVar1 + 0x14b) = cVar10 + -1;
  puVar13 = DAT_00c14758;
  puVar19 = puVar14;
  do {
    puVar12 = puVar19 + 1;
    *puVar13 = *puVar19;
    puVar13 = puVar13 + 1;
    puVar19 = puVar12;
  } while (puVar12 != puVar14 + 4);
  puVar19 = DAT_00c1475c + 4;
  puVar14 = DAT_00c14760;
  puVar13 = DAT_00c1475c;
  do {
    puVar12 = puVar13 + 1;
    *puVar14 = *puVar13;
    puVar6 = DAT_00c14764;
    puVar14 = puVar14 + 1;
    puVar13 = puVar12;
  } while (puVar12 != puVar19);
  *DAT_00c14764 = *DAT_00c14764 & 0xfebf8fff;
  *puVar6 = *puVar6 | 0x200000;
  puVar14 = DAT_00c14768;
  *DAT_00c14768 = 0;
  puVar14[1] = 0;
  puVar14[-2] = DAT_00c1476c;
  *(undefined4 *)(iVar2 + 4) = DAT_00c14770;
  if (*DAT_00c14774 == '\0') {
    *(undefined1 *)(iVar2 + 3) = 0xf8;
    *(undefined1 *)(iVar2 + 4) = 0x5b;
    *(undefined1 *)(iVar2 + 5) = 0x1c;
  }
  uVar9 = DAT_00c147ac;
  *puVar6 = *puVar6 | 0x17;
  *DAT_00c147b0 = uVar9;
  puVar7 = DAT_00c147b8;
  *DAT_00c147b8 = *DAT_00c147b4 | 0x8000;
  *(byte *)(puVar7 + -0x26) = (byte)puVar7[-0x26] | 8;
  *puVar6 = *puVar6 | 0x100;
  return;
}



//#### FUNC 00c148e0 size=36 instr=18 vfp=0 callers=1

void FUN_00c148e0(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00c14904;
  *DAT_00c14904 = DAT_00c14908;
  puVar1[1] = DAT_00c1490c;
  puVar1[2] = DAT_00c14910;
  puVar1[3] = DAT_00c14914;
  puVar1[4] = DAT_00c14918;
  puVar1[5] = DAT_00c1491c;
  puVar1[6] = DAT_00c14920;
  puVar1[7] = DAT_00c14924;
  return;
}



//#### FUNC 00c14928 size=34 instr=15 vfp=0 callers=2

void FUN_00c14928(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 in_r3;
  
  iVar1 = func_0x00068c24(DAT_00c1494c,0,0x58,DAT_00c1494c,in_r3);
  *(undefined2 *)(iVar1 + 0x12) = 0xffff;
  uVar2 = DAT_00c14950[1];
  *(undefined4 *)(iVar1 + 0x58) = *DAT_00c14950;
  *(undefined4 *)(iVar1 + 0x5c) = uVar2;
  return;
}



//#### FUNC 00c14954 size=80 instr=27 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14954(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_00c149a4;
  FUN_00c148e0();
  func_0x00068c24(iVar1,0,0xe0);
  uVar2 = DAT_00c149a8;
  *(undefined1 *)(iVar1 + 3) = 7;
  *(undefined4 *)(iVar1 + -4) = param_1;
  func_0x0001fb0c(0x3c,uVar2);
  func_0x0001fb9c(0x3c,0);
  func_0x0001f620(iVar1 + 0x6c);
  func_0x0001f620(iVar1 + 0x74);
  FUN_00c149b0();
  FUN_00c14928();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c149b0 size=24 instr=11 vfp=0 callers=1

void FUN_00c149b0(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_00c149c8;
  if (*DAT_00c149c8 == 0) {
    iVar2 = func_0x000094f4(1);
    *piVar1 = iVar2;
  }
  *(undefined1 *)(DAT_00c149cc + 6) = 1;
  return;
}



//#### FUNC 00c14aa4 size=258 instr=93 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14aa4(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  
  func_0x0001f8d2();
  func_0x0001f7a6();
  *(undefined2 *)(DAT_00c14ad0 + 0x36) = 0x14;
  FUN_00c14b62(0);
  FUN_00c14954();
  FUN_00c14364();
  FUN_00c14000();
  puVar2 = DAT_00c14898;
  puVar1 = DAT_00c14894;
  func_0x00068c24(DAT_00c14894,0,0x220,in_r3);
  func_0x00068c24(puVar2,0,0x54);
  *DAT_00c1489c = DAT_00c148a0;
  *DAT_00c148a4 = DAT_00c148a8;
  *DAT_00c148ac = DAT_00c148b0;
  *DAT_00c148b4 = DAT_00c148b8;
  *DAT_00c148bc = DAT_00c148c0;
  func_0x0001f8d2();
  *(undefined1 *)(puVar1 + 0x86) = 1;
  *(undefined1 *)((int)puVar1 + 0x21a) = 1;
  *(undefined2 *)(puVar2 + 6) = 0x1fa0;
  *(undefined2 *)(puVar2 + 8) = 0;
  *(undefined2 *)(puVar2 + 0x50) = 5;
  puVar2[4] = 0;
  func_0x00068c24((int)puVar1 + 0x1d,0,0xf8);
  *(undefined1 *)(puVar1 + 7) = 0;
  *puVar2 = 0;
  func_0x000206d4(puVar2 + 10);
  puVar2[2] = 7;
  puVar2[3] = 0x10;
  puVar2[1] = 0;
  func_0x00027ebc();
  func_0x00021b68();
  func_0x000203f8();
  *(undefined2 *)((int)puVar1 + 10) = 0x80;
  *(undefined2 *)((int)puVar1 + 0x12) = 0x80;
  *(undefined1 *)((int)puVar1 + 0x216) = 0;
  *(undefined2 *)(puVar1 + 3) = 0x400;
  *(undefined2 *)(puVar1 + 5) = 0x400;
  *(undefined1 *)((int)puVar1 + 0x21d) = 0;
  *(undefined1 *)((int)puVar1 + 0x219) = 0;
  uVar3 = func_0x0001f8a8(0x400);
  puVar1[1] = uVar3;
  uVar3 = func_0x0001f8a8(0x400);
  *(undefined2 *)((int)puVar1 + 0x20e) = 0x8b33;
  *puVar1 = uVar3;
  *(undefined1 *)(puVar1 + 0x84) = 0x9e;
  func_0x00021054();
  func_0x0001fb0c(0x38,DAT_00c148c4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14ad4 size=34 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14ad4(void)

{
  func_0x0002cf28();
  FUN_00c14928();
  FUN_00c1411e();
  FUN_00c14364();
  FUN_00c140b8();
  func_0x00c147bc();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14af8 size=54 instr=23 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14af8(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  FUN_00c14ba0();
  puVar1 = DAT_00c14b30;
  *DAT_00c14b30 = DAT_00c14b34;
  puVar1[1] = DAT_00c14b38;
  puVar1[2] = DAT_00c14b3c;
  puVar1[3] = DAT_00c14b40;
  FUN_00c14aa4();
  iVar2 = DAT_00c14b44;
  *(undefined1 *)(DAT_00c14b44 + 3) = 1;
  *(undefined1 *)(iVar2 + 4) = 0;
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c14b48 size=22 instr=6 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14b48(void)

{
  func_0x0002cf28();
  func_0x0001fd20();
  FUN_00c14ad4();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14b62 size=14 instr=7 vfp=0 callers=1

undefined4 FUN_00c14b62(int param_1)

{
  if ((param_1 == 0) || (param_1 == 2)) {
    return DAT_00c14b70;
  }
  return 0;
}



//#### FUNC 00c14b74 size=24 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14b74(void)

{
  undefined4 in_r3;
  
  func_0x00068c24(DAT_00c14b8c,0,0x4c,in_r3,in_r3);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14ba0 size=54 instr=19 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14ba0(void)

{
  undefined4 *puVar1;
  
  func_0x00020014();
  *DAT_00c14bd0 = DAT_00c14bd4;
  *DAT_00c14bd8 = DAT_00c14bdc;
  puVar1 = DAT_00c14be0;
  DAT_00c14be0[2] = 0;
  puVar1[3] = 0;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  FUN_00c14b74();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14be4 size=30 instr=11 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14be4(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00c128c4();
  FUN_00c1a2f4(param_1,uVar1,0x14,1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14c08 size=8 instr=4 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14c08(void)

{
  *(undefined1 *)(_DAT_00c14c10 + 7) = 7;
  return;
}



//#### FUNC 00c14c14 size=66 instr=29 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c14c14(undefined4 param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = func_0x008079fc(param_1,1);
  puVar1 = _DAT_00c14c58;
  uVar3 = 0;
  if (iVar2 != 0) {
    *_DAT_00c14c58 = 0;
    *(undefined2 *)(puVar1 + 1) = 0;
    iVar2 = func_0x00068caa(iVar2 + 2,puVar1,6);
    if (iVar2 == 0) {
      uVar3 = 1;
    }
    else {
      *(char *)puVar1 = (char)param_1;
      *(char *)((int)puVar1 + 1) = (char)((uint)param_1 >> 8);
      *(undefined1 *)((int)puVar1 + 2) = param_2;
      iVar2 = func_0x0080846a(0x406,3,puVar1);
      uVar3 = 0;
      if (iVar2 != 0) {
        uVar3 = 1;
      }
    }
  }
  return uVar3;
}



//#### FUNC 00c14c5c size=64 instr=30 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14c5c(undefined4 *param_1)

{
  undefined2 uVar1;
  undefined4 *puVar2;
  
  puVar2 = _DAT_00c14c9c;
  *_DAT_00c14c9c = *param_1;
  uVar1 = *(undefined2 *)(param_1 + 1);
  *(undefined1 *)((int)puVar2 + 7) = 0x1f;
  *(undefined1 *)((int)puVar2 + 0xb) = 0x1f;
  *(undefined1 *)((int)puVar2 + 0xe) = 0xe;
  *(undefined2 *)(puVar2 + 1) = uVar1;
  *(undefined1 *)(puVar2 + 4) = 0x60;
  *(undefined1 *)((int)puVar2 + 6) = 0x40;
  *(undefined1 *)(puVar2 + 2) = 0;
  *(undefined1 *)((int)puVar2 + 9) = 0;
  *(undefined1 *)((int)puVar2 + 10) = 0x40;
  *(undefined1 *)(puVar2 + 3) = 0;
  *(undefined1 *)((int)puVar2 + 0xd) = 0;
  *(undefined1 *)((int)puVar2 + 0xf) = 0;
  *(undefined1 *)((int)puVar2 + 0x11) = 0;
  *(undefined1 *)((int)puVar2 + 0x13) = 0x8f;
  *(undefined1 *)((int)puVar2 + 0x12) = 3;
  *(undefined1 *)(puVar2 + 5) = 3;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14cb8 size=22 instr=9 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14cb8(undefined4 param_1)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c14cd0;
  *_DAT_00c14cd0 = (char)param_1;
  puVar1[1] = (char)((uint)param_1 >> 8);
  puVar1[2] = 1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14cd4 size=14 instr=5 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14cd4(undefined1 param_1)

{
  *_DAT_00c14ce4 = param_1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14ce8 size=28 instr=12 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c14ce8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00c14d04;
  *_DAT_00c14d04 = (char)param_1;
  puVar1[1] = (char)((uint)param_1 >> 8);
  iVar2 = func_0x0080846a(0x809,2,puVar1,param_4,param_4);
  return iVar2 != 0;
}



//#### FUNC 00c14d08 size=28 instr=12 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c14d08(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00c14d24;
  *_DAT_00c14d24 = (char)param_1;
  puVar1[1] = (char)((uint)param_1 >> 8);
  iVar2 = func_0x0080846a(0x41d,2,puVar1,param_4,param_4);
  return iVar2 != 0;
}



//#### FUNC 00c14d5c size=10 instr=3 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14d5c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14d66 size=10 instr=3 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14d66(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14dc8 size=80 instr=35 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c14dc8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined2 *)func_0x008079c0(param_1,0,param_3,param_4,param_4);
  puVar1 = _DAT_00c14e18;
  uVar4 = 0;
  if (puVar2 != (undefined2 *)0x0) {
    *_DAT_00c14e18 = 0;
    *(undefined2 *)(puVar1 + 1) = 0;
    iVar3 = func_0x00068caa(puVar2 + 1,puVar1,6);
    if ((iVar3 == 0) || ((*(byte *)(puVar2 + 4) & 7) != 1)) {
      uVar4 = 1;
    }
    else {
      *(char *)puVar1 = (char)*puVar2;
      *(char *)((int)puVar1 + 1) = (char)((ushort)*puVar2 >> 8);
      *(undefined1 *)((int)puVar1 + 2) = 0x13;
      iVar3 = func_0x0080846a(0x406,3,puVar1);
      uVar4 = 0;
      if (iVar3 != 0) {
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}



//#### FUNC 00c14e1c size=10 instr=3 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14e1c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14e26 size=14 instr=5 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14e26(undefined1 param_1)

{
  *_DAT_00c14e34 = param_1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14e38 size=40 instr=17 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c14e38(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c14e60;
  *_DAT_00c14e60 = (char)param_1;
  puVar1[3] = (char)param_3;
  puVar1[5] = (char)param_4;
  puVar1[1] = (char)((uint)param_1 >> 8);
  puVar1[2] = param_2;
  puVar1[4] = (char)((uint)param_3 >> 8);
  puVar1[6] = (char)((uint)param_4 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14e94 size=6 instr=2 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c14e94(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c14fb0 size=48 instr=19 vfp=0 callers=0

void FUN_00c14fb0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (undefined2 *)func_0x008079c0(param_1 + 2,1,param_3,param_4,param_4);
  if ((puVar1 == (undefined2 *)0x0) || (iVar2 = FUN_00c1c1fc(*puVar1), iVar2 == 0)) {
    return;
  }
  if ((*(byte *)(iVar2 + 0x57) & 3) == 0) {
    *(byte *)(iVar2 + 0x57) = *(byte *)(iVar2 + 0x57) & 0xfc | 1;
  }
  return;
}



//#### FUNC 00c14fd0 size=188 instr=79 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c14fd0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_lr;
  
  param_1 = param_1 + 2;
  puVar2 = (undefined2 *)func_0x008079c0(param_1,1,param_3,param_4,param_4);
  iVar4 = 0;
  if ((puVar2 != (undefined2 *)0x0) && (iVar3 = FUN_00c1c1fc(*puVar2), iVar4 = 0, iVar3 != 0)) {
    FUN_00c1af7c(iVar3 + 0x48);
    if (*(char *)(iVar3 + 0x44) == '\x03') {
      *(undefined1 *)(iVar3 + 0x44) = 0x83;
    }
    puVar2 = (undefined2 *)FUN_00c15892(param_1,1);
    iVar4 = 0;
    if ((((puVar2 != (undefined2 *)0x0) &&
         (iVar3 = FUN_00c1c1fc(*puVar2), iVar4 = iVar3, iVar3 != 0)) &&
        ((*(char *)(iVar3 + 0x53) == '\x01' || (*(byte *)(iVar3 + 0x55) - 2 < 2)))) &&
       (iVar4 = FUN_00c15892(param_1,0), iVar4 == 0)) {
      puVar2 = (undefined2 *)func_0x008079c0(iVar3 + 4,1);
      puVar1 = _DAT_00c14dc4;
      iVar4 = 0;
      if (puVar2 != (undefined2 *)0x0) {
        *_DAT_00c14dc4 = (char)*puVar2;
        puVar1[1] = (char)((ushort)*puVar2 >> 8);
        puVar1[2] = 0x40;
        puVar1[3] = 0x1f;
        puVar1[4] = 0;
        puVar1[5] = 0;
        puVar1[6] = 0x40;
        puVar1[7] = 0x1f;
        puVar1[8] = 0;
        puVar1[9] = 0;
        puVar1[0xd] = 0;
        puVar1[10] = 0xff;
        puVar1[0xb] = 0xff;
        puVar1[0xc] = 0x60;
        puVar1[0xe] = 0xff;
        puVar1[0xf] = 0x8f;
        puVar1[0x10] = 3;
        iVar3 = func_0x0080846a(0x428,0x11,puVar1,3,param_4,unaff_lr);
        iVar4 = 0;
        if (iVar3 != 0) {
          iVar4 = 1;
        }
      }
      return iVar4;
    }
  }
  return iVar4;
}



//#### FUNC 00c154b0 size=414 instr=159 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c154b0(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  bool bVar7;
  undefined4 uVar8;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  *(undefined1 *)(_DAT_00c15650 + 0x10) = 0;
  uVar8 = param_1;
  uStack_24 = param_2;
  uStack_20 = param_3;
  uStack_1c = param_4;
  puVar2 = (undefined2 *)func_0x008079fc();
  if ((puVar2 == (undefined2 *)0x0) &&
     (puVar2 = (undefined2 *)func_0x008079fc(param_1,1), puVar2 == (undefined2 *)0x0)) {
    return;
  }
  iVar5 = _DAT_00c15654;
  bVar1 = *(byte *)(puVar2 + 4);
  puVar6 = (undefined4 *)(puVar2 + 1);
  if ((bVar1 & 0x30) != 0x10) {
    iVar5 = FUN_00c15892(puVar6,0,bVar1 & 0x30,bVar1,uVar8);
    if ((iVar5 == 0) || (bVar1 = *(byte *)(iVar5 + 8), (bVar1 & 7) != 3)) {
      *(bool *)_DAT_00c15678 = *_DAT_00c15674 == '\0';
    }
    else {
      *(byte *)(iVar5 + 8) = bVar1 & 0xf8 | 4;
      puVar6 = _DAT_00c15684;
      if ((bVar1 & 0x30) == 0x20) {
        FUN_00c14c5c();
      }
      else {
        *_DAT_00c15684 = *(undefined4 *)(iVar5 + 2);
        *(undefined2 *)(puVar6 + 1) = *(undefined2 *)(iVar5 + 6);
        *(char *)((int)puVar6 + 6) = (char)((*(byte *)(iVar5 + 8) & 0xf) >> 3);
        func_0x0080846a(0x409,7);
      }
    }
    FUN_00c14fd0(puVar2);
    FUN_00c15804(puVar2);
    func_0x0080708c(_DAT_00c15680);
    return;
  }
  if ((*(char *)(_DAT_00c15654 + 3) != '\0') && ((int)((uint)bVar1 << 0x18) < 0)) {
    if ((int)((uint)*(byte *)((int)puVar2 + 9) << 0x1e) < 0) {
      *(byte *)((int)puVar2 + 9) = *(byte *)((int)puVar2 + 9) & 0xfd;
    }
  }
  FUN_00c1a2d0(puVar6);
  FUN_00c1d980(*puVar2);
  uStack_20 = *puVar6;
  uStack_1c = CONCAT22(uStack_1c._2_2_,puVar2[3]);
  FUN_00c15804(puVar2);
  iVar3 = func_0x00807ef0(1);
  FUN_00c483a0(0x10);
  func_0x0080708c(_DAT_00c15658);
  *_DAT_00c1565c = 1;
  FUN_00c14c08();
  uStack_24._0_2_ = (undefined2)param_1;
  func_0x0080846a(0xc08,2,&uStack_24);
  FUN_00c15934((int)register0x00000054 + -0x26,(int)register0x00000054 + -0x25);
  FUN_00c1597e((int)register0x00000054 + -0x26,(int)register0x00000054 + -0x25);
  if ((param_2 == 8) || (param_2 == 0x14)) {
    FUN_00c14be4(&uStack_20);
    iVar4 = func_0x00068caa(_DAT_00c15660,&uStack_20,6);
    if (iVar4 == 0) {
      bVar7 = *(char *)(iVar5 + 9) == '\x01';
    }
    else {
      bVar7 = false;
    }
    iVar5 = FUN_00c1a448(&uStack_20,bVar7);
    if (iVar5 == 0) goto LAB_00c1558e;
    if (iVar3 != 0) goto LAB_00c155b2;
  }
  else {
LAB_00c1558e:
    if (iVar3 != 0) {
      FUN_00c4d6e8(0);
      goto LAB_00c155b2;
    }
    FUN_00c4d6e8(1);
  }
  *_DAT_00c15664 = 0;
  *_DAT_00c15668 = 0;
  *_DAT_00c1566c = 0;
LAB_00c155b2:
  *(undefined1 *)(_DAT_00c15670 + 1) = 1;
  iVar5 = FUN_00c1b2b4();
  if (iVar5 == 0) {
    *(bool *)_DAT_00c15678 = *_DAT_00c15674 == '\0';
  }
  func_0x0080444a(_DAT_00c1567c);
  return;
}



//#### FUNC 00c15804 size=40 instr=15 vfp=0 callers=4

void FUN_00c15804(undefined2 *param_1)

{
  func_0x00068c24(param_1 + 4,0,0x14);
  *param_1 = 0xffff;
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  param_1[3] = 0xffff;
  param_1[7] = 0xffff;
  param_1[8] = 0xffff;
  return;
}



//#### FUNC 00c1582c size=22 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1582c(void)

{
  undefined2 *puVar1;
  
  puVar1 = _DAT_00c15844;
  FUN_00c15804(_DAT_00c15844 + 0xe);
  func_0x00068c24(puVar1 + 4,0,0x14);
  *puVar1 = 0xffff;
  *(undefined4 *)(puVar1 + 1) = 0xffffffff;
  puVar1[3] = 0xffff;
  puVar1[7] = 0xffff;
  puVar1[8] = 0xffff;
  return;
}



//#### FUNC 00c15884 size=64 instr=24 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c15884(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  int iVar3;
  int iVar4;
  
  FUN_00c1582c();
  iVar1 = _DAT_00c15880;
  iVar4 = _DAT_00c1587c;
  func_0x00068c24(_DAT_00c1587c,0,0x180,in_r3,in_r3);
  iVar3 = 0;
  do {
    func_0x00068c24(iVar1 + iVar3,0,0x55);
    iVar2 = iVar1 + 5 + iVar3;
    iVar3 = iVar3 + 0x59;
    *(int *)(iVar4 + 8) = iVar2;
    iVar4 = iVar4 + 0xc;
  } while (iVar3 != 0xb20);
  return;
}



//#### FUNC 00c15892 size=46 instr=20 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c15892(undefined4 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = _DAT_00c158c0;
  if (param_2 != 1) {
    uVar3 = _DAT_00c158c0 - 0x1c;
  }
  uVar2 = *(byte *)(uVar3 + 8) & 7;
  if ((*(byte *)(uVar3 + 8) & 7) != 0) {
    iVar1 = func_0x00068caa(uVar3 + 2,param_1,6);
    uVar2 = uVar3;
    if (iVar1 == 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}



//#### FUNC 00c15934 size=34 instr=17 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c15934(char *param_1,char *param_2)

{
  char cVar1;
  int *piVar2;
  char cVar3;
  int *piVar4;
  char cVar5;
  
  piVar4 = (int *)_DAT_00c15958[1];
  cVar5 = '\0';
  while( true ) {
    piVar2 = _DAT_00c15958;
    cVar1 = '\0';
    if (piVar4 == (int *)0x0) break;
    piVar4 = (int *)*piVar4;
    cVar5 = cVar5 + '\x01';
  }
  do {
    cVar3 = cVar1;
    piVar2 = (int *)*piVar2;
    cVar1 = cVar3 + '\x01';
  } while (piVar2 != (int *)0x0);
  *param_1 = cVar3;
  *param_2 = cVar5;
  return;
}



//#### FUNC 00c1597e size=48 instr=22 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1597e(void)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = _DAT_00c1598c;
  *_DAT_00c15990 = _DAT_00c1598c;
  for (uVar1 = 1; uVar1 < 6; uVar1 = uVar1 + 1) {
    *puVar2 = puVar2 + 0x103;
    *(undefined1 *)(puVar2 + 1) = 0xaa;
    *(undefined1 *)((int)puVar2 + 5) = 0xbb;
    puVar2 = puVar2 + 0x103;
  }
  *puVar2 = 0;
  return;
}



//#### FUNC 00c15994 size=20 instr=10 vfp=0 callers=1

bool FUN_00c15994(void)

{
  if (*(char *)(DAT_00c159a8 + 0x17) == '\0') {
    return *(char *)(DAT_00c159a8 + 0x18) != '\0';
  }
  return true;
}



//#### FUNC 00c16000 size=146 instr=55 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c16000(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  iVar2 = *(int *)(param_1 + 5);
  if (param_2 == 0) {
    uVar3 = 2;
  }
  else {
    *(byte *)(iVar2 + 0x12) = *(byte *)(iVar2 + 0x12) | 8;
    uVar3 = 0xc;
  }
  iVar1 = _DAT_00c16094;
  *(byte *)(_DAT_00c16094 + 4) = *(char *)(iVar2 + 0x4c) << 4 | 2;
  *(undefined1 *)(iVar1 + 8) = 7;
  *(undefined1 *)(iVar1 + 9) = 6;
  *(undefined1 *)(iVar1 + 0xc) = 0xff;
  *(undefined1 *)(iVar1 + 5) = uVar3;
  *(undefined1 *)(iVar1 + 0xd) = 0xff;
  *(undefined1 *)(iVar1 + 0xf) = 0x35;
  *(undefined1 *)(iVar1 + 0xe) = 2;
  *(undefined1 *)(iVar1 + 0x11) = 2;
  *(undefined1 *)(iVar1 + 0x12) = 2;
  *(undefined1 *)(iVar1 + 6) = 1;
  *(undefined1 *)(iVar1 + 7) = 0;
  *(undefined1 *)(iVar1 + 10) = 0;
  *(undefined1 *)(iVar1 + 0xb) = 0;
  *(undefined1 *)(iVar1 + 0x10) = 4;
  *(undefined1 *)(iVar1 + 0x13) = 0;
  func_0x008073b8(*(undefined2 *)(param_1 + 3),0x10);
  return 1;
}



//#### FUNC 00c16098 size=60 instr=20 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16098(int param_1,byte param_2,undefined1 param_3)

{
  int iVar1;
  
  iVar1 = _DAT_00c160d4;
  *(byte *)(_DAT_00c160d4 + 4) = *(char *)(*(int *)(param_1 + 5) + 0x4c) << 4 | 3;
  *(byte *)(iVar1 + 5) = param_2 & 0x3f;
  *(undefined1 *)(iVar1 + 6) = param_3;
  *(undefined1 *)(iVar1 + 7) = 0x31;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c160d8 size=16 instr=8 vfp=0 callers=1

void FUN_00c160d8(undefined2 param_1)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_00c160e8;
  DAT_00c160e8[1] = param_1;
  *puVar1 = 0;
  *(undefined1 *)((int)puVar1 + 5) = 0;
  puVar1[3] = 0;
  *(undefined1 *)(puVar1 + 5) = 0;
  return;
}



//#### FUNC 00c160ec size=128 instr=56 vfp=0 callers=0

undefined4 FUN_00c160ec(undefined2 param_1,undefined2 param_2,undefined4 *param_3)

{
  byte bVar1;
  undefined2 *puVar2;
  int iVar3;
  bool bVar4;
  
  puVar2 = (undefined2 *)FUN_00c175f4(param_3);
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = (undefined2 *)FUN_00c17614();
    if (puVar2 != (undefined2 *)0x0) {
      *(undefined1 *)((int)puVar2 + 0xf) = 2;
      *puVar2 = param_2;
      *(undefined4 *)(puVar2 + 1) = *param_3;
      puVar2[3] = *(undefined2 *)(param_3 + 1);
      *(undefined1 *)(puVar2 + 0xe) = 2;
      *(undefined2 *)((int)puVar2 + 0x1f) = param_1;
      *(undefined1 *)(puVar2 + 0xf) = 0;
      goto LAB_00c16126;
    }
  }
  else {
    *puVar2 = param_2;
    bVar4 = *(char *)((int)puVar2 + 0x11) != '\0';
    bVar1 = *(byte *)((int)puVar2 + (uint)bVar4 * 9 + 0x1c);
    if ((bVar1 < 0x16) && (bVar1 != 4)) {
      *(undefined1 *)((int)puVar2 + (uint)bVar4 * 9 + 0x1c) = 2;
      *(undefined2 *)((int)puVar2 + (uint)bVar4 * 9 + 0x1f) = param_1;
      *(bool *)((int)puVar2 + (uint)bVar4 * 9 + 0x1e) = bVar4;
LAB_00c16126:
      iVar3 = func_0x008071a4(puVar2 + 1);
      if (((iVar3 != 0) && (*(undefined2 **)(iVar3 + 0x18) == puVar2)) &&
         (*(char *)(iVar3 + 8) == '\x03')) {
        *(undefined1 *)(iVar3 + 8) = 4;
      }
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c1616c size=30 instr=13 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1616c(undefined1 *param_1)

{
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[2] = 0;
  *(undefined1 *)(*(int *)(param_1 + 5) + 0xc) = 0;
  *(undefined1 *)(*(int *)(param_1 + 5) + 0x11) = 0;
  *(undefined1 *)(_DAT_00c1618c + 1) = 1;
  return;
}



//#### FUNC 00c161c8 size=116 instr=46 vfp=0 callers=1

undefined4 FUN_00c161c8(uint param_1,undefined4 param_2)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_00c175d8(param_2);
  if (iVar2 == 0) {
LAB_00c16238:
    uVar3 = 0;
  }
  else {
    if (*(ushort *)(iVar2 + 0x1f) == param_1) {
      iVar4 = iVar2 + 0x1c;
      bVar1 = false;
    }
    else {
      if (*(ushort *)(iVar2 + 0x28) != param_1) goto LAB_00c16238;
      iVar4 = iVar2 + 0x25;
      bVar1 = true;
    }
    FUN_00c17748(iVar2);
    if (*(char *)(iVar4 + 2) == '\0') {
      if (*(char *)(iVar2 + 0x25) != '\0') {
        *(undefined1 *)(iVar2 + 0x25) = 0x19;
      }
      if (*(char *)(iVar2 + 0x2e) != '\0') {
        *(undefined1 *)(iVar2 + 0x2e) = 0x19;
      }
    }
    FUN_00c1616c(iVar4);
    if (!bVar1) {
      *(undefined1 *)(iVar2 + 0x11) = 0;
    }
    *(undefined1 *)(iVar2 + 9) = 0;
    *(undefined1 *)(iVar2 + 0xc) = 0;
    *(undefined1 *)(iVar2 + 0xb) = 0;
    iVar4 = FUN_00c17656(iVar2);
    if (iVar4 != 0) {
      FUN_00c176a4(iVar2);
    }
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c1623c size=72 instr=31 vfp=0 callers=1

void FUN_00c1623c(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = FUN_00c175f4();
  if (iVar2 == 0) {
    return;
  }
  cVar1 = *(char *)(iVar2 + 0x1c);
  if (cVar1 == '\x04') {
    if (*(char *)(iVar2 + 0x11) != '\0') {
      *(undefined1 *)(iVar2 + 0x11) = 0x88;
      return;
    }
  }
  else if ((cVar1 == '\0') || (cVar1 == '\x1a')) goto LAB_00c1625e;
  *(undefined1 *)(iVar2 + 0x1c) = 0x19;
LAB_00c1625e:
  if ((*(char *)(iVar2 + 0x25) != '\0') && (*(char *)(iVar2 + 0x1c) != '\x1a')) {
    *(undefined1 *)(iVar2 + 0x25) = 0x19;
  }
  if ((*(char *)(iVar2 + 0x2e) != '\0') && (*(char *)(iVar2 + 0x2e) != '\x1a')) {
    *(undefined1 *)(iVar2 + 0x2e) = 0x19;
  }
  return;
}



//#### FUNC 00c16284 size=44 instr=20 vfp=0 callers=0

undefined4 FUN_00c16284(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_00c175d8(param_2);
  uVar3 = 0;
  if (iVar1 != 0) {
    if (*(ushort *)(iVar1 + 0x1f) == param_1) {
      puVar2 = (undefined1 *)(iVar1 + 0x1c);
    }
    else {
      if (*(ushort *)(iVar1 + 0x28) != param_1) {
        return 0;
      }
      puVar2 = (undefined1 *)(iVar1 + 0x25);
    }
    *puVar2 = 3;
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c162b0 size=88 instr=36 vfp=0 callers=1

undefined4 FUN_00c162b0(uint param_1,undefined4 param_2)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_00c175d8(param_2);
  if (iVar2 == 0) {
LAB_00c16304:
    uVar3 = 0;
  }
  else {
    if (*(ushort *)(iVar2 + 0x1f) == param_1) {
      iVar4 = iVar2 + 0x1c;
      bVar1 = false;
    }
    else {
      if (*(ushort *)(iVar2 + 0x28) != param_1) goto LAB_00c16304;
      iVar4 = iVar2 + 0x25;
      bVar1 = true;
    }
    FUN_00c17748(iVar2);
    FUN_00c1616c(iVar4);
    if (!bVar1) {
      *(undefined1 *)(iVar2 + 0x11) = 0;
    }
    *(undefined1 *)(iVar2 + 9) = 0;
    *(undefined1 *)(iVar2 + 0xc) = 0;
    *(undefined1 *)(iVar2 + 0xb) = 0;
    iVar4 = FUN_00c17656(iVar2);
    if (iVar4 != 0) {
      FUN_00c176a4(iVar2);
    }
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c16308 size=56 instr=18 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16308(int param_1,byte param_2,undefined1 param_3)

{
  char cVar1;
  int iVar2;
  
  iVar2 = _DAT_00c16340;
  cVar1 = *(char *)(*(int *)(param_1 + 5) + 0x4c);
  *(byte *)(_DAT_00c16340 + 5) = param_2 & 0x3f;
  *(undefined1 *)(iVar2 + 6) = param_3;
  *(byte *)(iVar2 + 4) = cVar1 << 4 | 3;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c16344 size=324 instr=125 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c16344(int param_1,uint param_2,byte *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  int iVar5;
  uint uVar6;
  undefined1 uVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  
  iVar10 = *(int *)(param_1 + 5);
  bVar1 = *param_3;
  bVar3 = bVar1 & 0xf0 | 2;
  if (param_3[2] >> 2 == 1) {
    if (*(char *)(iVar10 + 0x4a) == '\0') {
      *(undefined1 *)(iVar10 + 0x4d) = 0;
      uVar6 = 4;
LAB_00c16396:
      do {
        iVar5 = _DAT_00c16488;
        if (param_2 <= uVar6) {
          bVar4 = false;
LAB_00c1639c:
          if (((*(byte *)(iVar10 + 0x52) < 2) || (0x35 < *(byte *)(iVar10 + 0x53))) ||
             (((*(byte *)(iVar10 + 0x4e) & 0xf0) != 0 ||
              ((*(char *)(iVar10 + 0x4f) != '\0' || (bVar4)))))) {
            *(undefined1 *)(_DAT_00c16488 + 5) = 3;
            *(byte *)(iVar5 + 4) = bVar1 & 0xf0 | 3;
            *(undefined1 *)(iVar5 + 6) = 7;
            if (bVar4) {
              uVar7 = 0x23;
            }
            else {
              uVar7 = 0x29;
            }
            *(undefined1 *)(iVar5 + 7) = uVar7;
            uVar8 = 4;
            iVar10 = _DAT_00c16488;
          }
          else {
            *(undefined1 *)(*(int *)(param_1 + 5) + 0x4a) = 0;
            *(byte *)(*(int *)(param_1 + 5) + 0x49) = param_3[3] >> 2;
            *(byte *)(iVar5 + 4) = bVar3;
            *(undefined1 *)(iVar5 + 5) = 3;
            uVar8 = 2;
            iVar10 = iVar5;
          }
          func_0x008073b8(*(undefined2 *)(param_1 + 3),uVar8,iVar10,iVar5,param_1,CONCAT11(3,bVar3),
                          param_3);
          return 1;
        }
        bVar2 = param_3[uVar6];
        uVar11 = (uint)param_3[uVar6 + 1 & 0xffff];
        uVar9 = uVar6 + 2 & 0xffff;
        if (bVar2 == 7) {
          if (uVar11 != 6) {
            bVar4 = true;
            goto LAB_00c1639c;
          }
          *(byte *)(iVar10 + 0x4e) = param_3[uVar9];
          *(byte *)(iVar10 + 0x4f) = param_3[uVar9 + 1];
          *(byte *)(iVar10 + 0x50) = param_3[uVar9 + 2];
          *(byte *)(iVar10 + 0x51) = param_3[uVar9 + 3];
          *(byte *)(iVar10 + 0x52) = param_3[uVar9 + 4];
          *(byte *)(iVar10 + 0x53) = param_3[uVar9 + 5];
          uVar6 = uVar6 + 8 & 0xffff;
          goto LAB_00c16396;
        }
        if (bVar2 == 1) {
          bVar4 = true;
          if (uVar11 != 0) goto LAB_00c1639c;
          uVar6 = uVar9;
        }
        else {
          uVar6 = uVar9 + uVar11 & 0xffff;
          if (((bVar2 == 4) && (uVar11 == 2)) && (CONCAT11(param_3[uVar9 + 1],param_3[uVar9]) == 2))
          {
            *(undefined1 *)(*(int *)(param_1 + 5) + 0x4d) = 1;
          }
        }
      } while( true );
    }
    uVar8 = 0x13;
  }
  else {
    uVar8 = 0x12;
  }
  FUN_00c16308(param_1,3,uVar8);
  return 1;
}



//#### FUNC 00c164b8 size=102 instr=33 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c164b8(int param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = _DAT_00c16520;
  bVar1 = *(char *)(*(int *)(param_1 + 5) + 0x4c) << 4;
  *(byte *)(_DAT_00c16520 + 6) = (*(byte *)(*(int *)(param_1 + 5) + 0x4a) & 1) << 1 | 4;
  *(undefined1 *)(iVar2 + 5) = 1;
  *(byte *)(iVar2 + 4) = bVar1 | 2;
  *(undefined1 *)(iVar2 + 7) = 8;
  *(undefined1 *)(iVar2 + 8) = 8;
  *(undefined1 *)(iVar2 + 9) = 8;
  func_0x008073b8(*(undefined2 *)(param_1 + 3),6,iVar2,8,param_1,CONCAT11(1,bVar1 | 2),param_3);
  return 1;
}



//#### FUNC 00c16524 size=84 instr=26 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16524(int param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  
  cVar1 = *(char *)(*(int *)(param_1 + 5) + 0x4b);
  *(char *)(*(int *)(param_1 + 5) + 0x4b) = cVar1 + '\x01';
  iVar3 = _DAT_00c16578;
  cVar2 = *(char *)(*(int *)(param_1 + 5) + 0x49);
  *(char *)(_DAT_00c16578 + 4) = cVar1 << 4;
  *(undefined1 *)(iVar3 + 5) = 2;
  *(char *)(iVar3 + 6) = cVar2 << 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1657c size=84 instr=26 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1657c(int param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  
  cVar1 = *(char *)(*(int *)(param_1 + 5) + 0x4b);
  *(char *)(*(int *)(param_1 + 5) + 0x4b) = cVar1 + '\x01';
  iVar3 = _DAT_00c165d0;
  cVar2 = *(char *)(*(int *)(param_1 + 5) + 0x49);
  *(char *)(_DAT_00c165d0 + 4) = cVar1 << 4;
  *(undefined1 *)(iVar3 + 5) = 7;
  *(char *)(iVar3 + 6) = cVar2 << 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c16674 size=190 instr=82 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c16674(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 *puVar5;
  
  iVar1 = FUN_00c175d8(*(undefined2 *)(param_1 + 10));
  iVar2 = _DAT_00c16734;
  if (iVar1 == 0) {
LAB_00c1672e:
    iVar2 = 0;
  }
  else {
    if (*(short *)(iVar1 + 0x1f) == *(short *)(param_1 + 0xc)) {
      puVar5 = (undefined1 *)(iVar1 + 0x1c);
      iVar4 = 0;
    }
    else {
      if (*(short *)(iVar1 + 0x28) != *(short *)(param_1 + 0xc)) goto LAB_00c1672e;
      puVar5 = (undefined1 *)(iVar1 + 0x25);
      iVar4 = 1;
    }
    *puVar5 = 4;
    *(undefined1 *)(iVar2 + 1) = 1;
    iVar2 = FUN_00c17638(iVar1);
    if (iVar2 == 0) {
      iVar2 = FUN_00c17768(iVar1);
      if ((iVar2 != 0) && (*(char *)(iVar1 + 0x2e) == '\0')) {
        *(undefined1 *)(iVar1 + 0x2e) = 0x10;
      }
    }
    else {
      *(undefined1 *)(iVar1 + 0xf) = 4;
    }
    if (iVar4 == 0) {
      iVar2 = func_0x008071a4(iVar1 + 2);
      if (((iVar2 != 0) && (*(int *)(iVar2 + 0x18) == iVar1)) && (*(char *)(iVar2 + 8) == '\x03')) {
        *(undefined1 *)(iVar2 + 8) = 4;
      }
    }
    else if (*_DAT_00c16738 == 0) {
      FUN_00c17672(*(undefined2 *)(puVar5 + 3));
      iVar2 = func_0x008079c0(iVar1 + 2,iVar4);
      if (((iVar2 != 0) && ((_DAT_00c1673c & *(uint *)(iVar2 + 8)) == _DAT_00c16740)) &&
         (*(char *)(iVar2 + 0xc) == '\0')) {
        *(undefined1 *)(iVar1 + 0x11) = 0x87;
        uVar3 = func_0x0000a38c();
        *(undefined4 *)(iVar1 + 0x18) = uVar3;
        return iVar4;
      }
    }
    iVar2 = 1;
  }
  return iVar2;
}



//#### FUNC 00c16744 size=54 instr=18 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c16744(int param_1,undefined4 param_2)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = _DAT_00c1677c;
  bVar2 = *(char *)(*(int *)(param_1 + 5) + 0x4c) << 4 | 2;
  *(byte *)(_DAT_00c1677c + 5) = (byte)param_2 & 0x3f;
  *(byte *)(iVar1 + 4) = bVar2;
  func_0x008073b8(*(undefined2 *)(param_1 + 3),2,iVar1,bVar2,param_1,param_2);
  return 1;
}



//#### FUNC 00c16780 size=50 instr=16 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16780(int param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  
  iVar2 = _DAT_00c167b4;
  cVar1 = *(char *)(*(int *)(param_1 + 5) + 0x4c);
  *(byte *)(_DAT_00c167b4 + 5) = param_2 & 0x3f;
  *(byte *)(iVar2 + 4) = cVar1 << 4 | 1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c167b8 size=264 instr=123 vfp=0 callers=1

undefined1 FUN_00c167b8(undefined1 *param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  byte bVar3;
  char cVar4;
  
  if (((*param_2 & 0xf0) == 0) && (param_2[1] == 0)) {
    uVar2 = (uint)param_2[2];
    if ((int)(uVar2 << 0x1f) < 0) {
      bVar1 = param_1[2];
      bVar3 = 1;
    }
    else if ((int)(uVar2 << 0x1e) < 0) {
      bVar1 = param_1[2];
      bVar3 = 2;
    }
    else if ((int)(uVar2 << 0x1d) < 0) {
      bVar1 = param_1[2];
      bVar3 = 4;
    }
    else {
      if (-1 < (int)(uVar2 << 0x1c)) {
        return 1;
      }
      bVar1 = param_1[2];
      bVar3 = 8;
    }
    param_1[2] = bVar1 & 0xf0 | bVar3;
    uVar2 = (uint)(param_2[2] >> 4);
    if ((int)(uVar2 << 0x1f) < 0) {
      bVar1 = param_1[2];
      cVar4 = '\x01';
    }
    else if ((int)(uVar2 << 0x1e) < 0) {
      bVar1 = param_1[2];
      cVar4 = '\x02';
    }
    else if ((int)(uVar2 << 0x1d) < 0) {
      bVar1 = param_1[2];
      cVar4 = '\x04';
    }
    else {
      if (-1 < (int)(uVar2 << 0x1c)) {
        return 1;
      }
      bVar1 = param_1[2];
      cVar4 = '\b';
    }
    param_1[2] = bVar1 & 0xf | cVar4 << 4;
    if ((int)((uint)param_2[3] << 0x1f) < 0) {
      bVar1 = param_1[3];
      bVar3 = 1;
    }
    else {
      if (-1 < (int)((uint)param_2[3] << 0x1e)) {
        return 1;
      }
      bVar1 = param_1[3];
      bVar3 = 2;
    }
    param_1[3] = bVar1 & 0xfc | bVar3;
    uVar2 = (param_2[3] & 0xf) >> 2;
    if ((int)(uVar2 << 0x1f) < 0) {
      bVar1 = param_1[3];
      cVar4 = '\x01';
    }
    else {
      if (-1 < (int)(uVar2 << 0x1e)) {
        return 1;
      }
      bVar1 = param_1[3];
      cVar4 = '\x02';
    }
    param_1[3] = bVar1 & 0xf3 | cVar4 << 2;
    uVar2 = (uint)(param_2[3] >> 4);
    if ((int)(uVar2 << 0x1f) < 0) {
      bVar1 = param_1[3];
      cVar4 = '\x01';
    }
    else if ((int)(uVar2 << 0x1e) < 0) {
      bVar1 = param_1[3];
      cVar4 = '\x02';
    }
    else if ((int)(uVar2 << 0x1d) < 0) {
      bVar1 = param_1[3];
      cVar4 = '\x04';
    }
    else {
      if (-1 < (int)(uVar2 << 0x1c)) {
        return 1;
      }
      bVar1 = param_1[3];
      cVar4 = '\b';
    }
    param_1[3] = bVar1 & 0xf | cVar4 << 4;
    bVar1 = param_2[4];
    if (bVar1 < 0x36) {
      if (bVar1 < 3) {
        bVar1 = 2;
      }
      param_1[4] = bVar1;
      bVar1 = param_2[5];
      if (bVar1 != 0) {
        if (0x34 < bVar1) {
          bVar1 = 0x35;
        }
        param_1[5] = bVar1;
        *param_1 = 0;
        param_1[1] = 0;
        return 0;
      }
    }
  }
  return 1;
}



//#### FUNC 00c168c0 size=88 instr=40 vfp=0 callers=1

bool FUN_00c168c0(int param_1,uint param_2,int param_3,undefined4 param_4)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar3 = 0;
  *(undefined1 *)(param_1 + 4) = 0;
  if (1 < param_2) {
    while (uVar3 < param_2) {
      pcVar1 = (char *)(param_3 + uVar3);
      uVar5 = (uint)*(byte *)(param_3 + (uVar3 + 1 & 0xff));
      uVar4 = uVar3 + 2 & 0xff;
      if (*pcVar1 == '\a') {
        if (uVar5 == 6) {
          iVar2 = FUN_00c167b8(param_1 + 5,param_3 + uVar4,param_3,uVar3 + 2,param_4);
          return iVar2 == 0;
        }
        return false;
      }
      uVar3 = uVar5 + uVar4 & 0xff;
      if (((*pcVar1 == '\x04') && (uVar5 == 2)) &&
         (CONCAT11(*(undefined1 *)(param_3 + uVar4 + 1),*(undefined1 *)(param_3 + uVar4)) == 2)) {
        *(undefined1 *)(param_1 + 4) = 1;
      }
    }
  }
  return false;
}



//#### FUNC 00c16e64 size=24 instr=12 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c16e64(uint param_1)

{
  int iVar1;
  
  if (*(char *)(_DAT_00c16e7c + 0xf) == '\0') {
    return 0;
  }
  iVar1 = _DAT_00c16e7c + 0x2e;
  if (*(ushort *)(_DAT_00c16e7c + 0x34) != param_1) {
    iVar1 = 0;
  }
  return iVar1;
}



//#### FUNC 00c16e80 size=80 instr=33 vfp=0 callers=0

undefined4 FUN_00c16e80(undefined2 param_1,undefined2 param_2,undefined4 *param_3)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)FUN_00c175f4(param_3);
  if (puVar1 == (undefined2 *)0x0) {
    puVar1 = (undefined2 *)FUN_00c17614();
    if (puVar1 != (undefined2 *)0x0) {
      *(undefined1 *)((int)puVar1 + 0xf) = 2;
      *puVar1 = param_2;
      *(undefined4 *)(puVar1 + 1) = *param_3;
      puVar1[3] = *(undefined2 *)(param_3 + 1);
      *(undefined1 *)(puVar1 + 0x17) = 2;
      goto LAB_00c16ea8;
    }
  }
  else {
    *puVar1 = param_2;
    if ((*(byte *)(puVar1 + 0x17) < 0x16) && (*(byte *)(puVar1 + 0x17) != 4)) {
      *(undefined1 *)(puVar1 + 0x17) = 2;
LAB_00c16ea8:
      puVar1[0x1a] = param_1;
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c16ed0 size=112 instr=49 vfp=0 callers=3

undefined4
FUN_00c16ed0(char *param_1,undefined1 param_2,undefined1 param_3,uint param_4,undefined1 *param_5)

{
  char cVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  if (*param_1 == '\x04') {
    if ((byte)(param_1[0xc] + 1U) < 0x10) {
      param_1[0xc] = param_1[0xc] + 1U;
    }
    else {
      param_1[0xc] = '\0';
    }
    iVar2 = DAT_00c16f40;
    cVar1 = param_1[0xc];
    *(undefined1 *)(DAT_00c16f40 + 7) = param_2;
    *(char *)(iVar2 + 4) = cVar1 << 4;
    *(undefined1 *)(iVar2 + 8) = 0x48;
    *(undefined1 *)(iVar2 + 5) = 0x11;
    *(undefined1 *)(iVar2 + 0xb) = 0x19;
    *(undefined1 *)(iVar2 + 0xc) = 0x58;
    *(undefined1 *)(iVar2 + 6) = 0xe;
    *(undefined1 *)(iVar2 + 9) = 0;
    *(undefined1 *)(iVar2 + 10) = 0;
    *(undefined1 *)(iVar2 + 0xd) = param_3;
    *(undefined1 *)(iVar2 + 0xe) = 0;
    *(undefined1 *)(iVar2 + 0xf) = 0;
    puVar4 = (undefined1 *)(iVar2 + 0x10);
    *puVar4 = (char)param_4;
    for (puVar3 = param_5; ((int)puVar3 - (int)param_5 & 0xffU) < param_4; puVar3 = puVar3 + 1) {
      puVar4 = puVar4 + 1;
      *puVar4 = *puVar3;
    }
    func_0x008073b8(*(undefined2 *)(param_1 + 6),param_4 + 0xd,DAT_00c16f40,param_4,param_4);
  }
  return 1;
}



//#### FUNC 00c16f44 size=58 instr=24 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16f44(undefined4 param_1,byte *param_2)

{
  undefined4 *puVar1;
  byte *pbVar3;
  byte *pbVar2;
  
  puVar1 = _DAT_00c16f80;
  pbVar3 = param_2;
  do {
    pbVar2 = pbVar3 + 4;
    *puVar1 = *(undefined4 *)pbVar3;
    puVar1 = puVar1 + 1;
    pbVar3 = pbVar2;
  } while (pbVar2 != param_2 + 0x18);
  *(byte *)(_DAT_00c16f84 + 4) = *param_2 | 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c16f88 size=86 instr=31 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c16f88(int param_1,undefined1 param_2,undefined1 param_3,uint param_4,int param_5)

{
  uint uVar1;
  byte bStack_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  undefined4 uStack_24;
  undefined1 uStack_20;
  undefined1 uStack_1f;
  undefined2 uStack_1e;
  undefined1 uStack_1c;
  undefined1 auStack_1b [11];
  
  uStack_26 = 0xe;
  uStack_24 = _DAT_00c16fe0;
  _bStack_28 = CONCAT11(0x11,*(char *)(param_1 + 0xd) << 4 | 2);
  uStack_1e = 0;
  uStack_1c = (undefined1)param_4;
  uStack_20 = 0x58;
  for (uVar1 = 0; (uVar1 & 0xff) < param_4; uVar1 = uVar1 + 1) {
    auStack_1b[uVar1] = *(undefined1 *)(param_5 + uVar1);
  }
  uStack_25 = param_2;
  uStack_1f = param_3;
  FUN_00c16f44(param_1,&bStack_28);
  return;
}



//#### FUNC 00c16fe4 size=34 instr=14 vfp=0 callers=1

void FUN_00c16fe4(int param_1,undefined4 param_2,undefined4 param_3,undefined3 param_4)

{
  undefined1 auStackY_98 [128];
  
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)(param_1 + 2) = 0;
  FUN_00c16ed0(param_1,1,0x10,1,auStackY_98 + 0x8f,param_2,param_3,CONCAT13(3,param_4));
  return;
}



//#### FUNC 00c17006 size=56 instr=24 vfp=0 callers=1

undefined4 FUN_00c17006(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_00c175d8(*(undefined2 *)(param_1 + 10));
  iVar2 = DAT_00c17040;
  if ((iVar1 == 0) || (*(short *)(iVar1 + 0x34) != *(short *)(param_1 + 0xc))) {
    uVar3 = 0;
  }
  else {
    *(undefined1 *)(iVar1 + 0x2e) = 4;
    *(undefined1 *)(iVar2 + 1) = 1;
    FUN_00c16fe4((undefined1 *)(iVar1 + 0x2e));
    iVar2 = FUN_00c17638(iVar1);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar1 + 0xf) = 4;
    }
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c17072 size=30 instr=13 vfp=0 callers=0

undefined4 FUN_00c17072(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00c175d8(param_2);
  uVar2 = 0;
  if (iVar1 != 0) {
    if (*(ushort *)(iVar1 + 0x34) == param_1) {
      *(undefined1 *)(iVar1 + 0x2e) = 3;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



//#### FUNC 00c1714c size=36 instr=17 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1714c(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = _DAT_00c17170;
  *(undefined1 *)(_DAT_00c17170 + 4) = 0x73;
  *(undefined1 *)(iVar1 + 5) = 0x6c;
  *(undefined1 *)(iVar1 + 6) = 0x74;
  *(char *)(iVar1 + 7) = (char)((uint)param_2 >> 0x18);
  *(char *)(iVar1 + 8) = (char)((uint)param_2 >> 0x10);
  *(char *)(iVar1 + 10) = (char)param_2;
  *(char *)(iVar1 + 9) = (char)((uint)param_2 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c17174 size=38 instr=18 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17174(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  puVar1 = (undefined1 *)func_0x00068c24(param_1,0,0x1b);
  *(int *)(puVar1 + 8) = iVar2;
  *(undefined1 *)(iVar2 + 0xd) = 0;
  iVar2 = _DAT_00c1719c;
  *(undefined1 *)(*(int *)(puVar1 + 8) + 0xb) = 0;
  *(undefined1 *)(*(int *)(puVar1 + 8) + 0xe) = 0;
  *puVar1 = 0;
  puVar1[0x13] = 0;
  *(undefined1 *)(iVar2 + 1) = 1;
  return;
}



//#### FUNC 00c171a0 size=56 instr=23 vfp=0 callers=2

undefined4 FUN_00c171a0(uint param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_00c175d8(param_2);
  if ((iVar1 == 0) || (*(ushort *)(iVar1 + 0x34) != param_1)) {
    uVar3 = 0;
  }
  else {
    FUN_00c17174(iVar1 + 0x2e);
    *(byte *)(iVar1 + 0x10) = *(byte *)(iVar1 + 0x10) & 0xfe;
    iVar2 = FUN_00c17656(iVar1);
    if (iVar2 != 0) {
      FUN_00c176a4(iVar1);
    }
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c171d8 size=4 instr=1 vfp=0 callers=1

undefined4 thunk_FUN_00c171a0(uint param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_00c175d8(param_2);
  if ((iVar1 == 0) || (*(ushort *)(iVar1 + 0x34) != param_1)) {
    uVar3 = 0;
  }
  else {
    FUN_00c17174(iVar1 + 0x2e);
    *(byte *)(iVar1 + 0x10) = *(byte *)(iVar1 + 0x10) & 0xfe;
    iVar2 = FUN_00c17656(iVar1);
    if (iVar2 != 0) {
      FUN_00c176a4(iVar1);
    }
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c171dc size=812 instr=356 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c171dc(int param_1,byte *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uStack_30;
  byte bStack_2c;
  
  bVar1 = param_2[5];
  uStack_30 = (uint)bVar1;
  if (uStack_30 == 0) {
    param_2[0xb] = bVar1;
    if (0xb < param_2[0xc]) {
      param_2[0xc] = 0xb;
    }
  }
  else if (0x10 < param_2[7]) {
    param_2[7] = 0x10;
  }
  if ((int)((uint)*param_2 << 0x1e) < 0) {
    if (uStack_30 != 0) {
      if (uStack_30 == 0x7c) {
        if ((*(char *)(param_1 + 0x13) == '\x03') || (*(char *)(param_1 + 0x13) == '\x05')) {
          *(byte *)(param_1 + 0x15) = param_2[6];
          return 0;
        }
        return 0;
      }
      goto LAB_00c17206;
    }
    bVar4 = param_2[3] & 0xf;
    bStack_2c = bVar1;
    if (bVar4 != 0xd) {
      if (bVar4 == 0xc) {
        if (param_2[9] == 0x10) {
          if (param_2[0xd] != 3) {
            return 0;
          }
          uStack_30._1_3_ = 0;
          for (uVar8 = 0; uVar9 = uVar8 & 0xff, uVar9 < param_2[0xe]; uVar8 = uVar8 + 1) {
            uStack_30._0_1_ = 1;
            if (param_2[uVar9 + 0xf] == 1) {
              *(byte *)(param_1 + 2) = *(byte *)(param_1 + 2) | 1;
              iVar7 = func_0x008079fc(**(undefined2 **)(param_1 + 8));
              if ((iVar7 != 0) &&
                 ((*(short *)(iVar7 + 0x10) == 0x5ac || (*(short *)(iVar7 + 0x10) == 0x4c)))) {
                *(byte *)(param_1 + 2) = *(byte *)(param_1 + 2) | 0x40;
              }
            }
            else {
              uStack_30._0_1_ = bVar1;
            }
            if ((byte)uStack_30 != 0) {
              uStack_30._0_1_ = param_2[uVar9 + 0xf];
              if ((byte)uStack_30 == 5) {
                bStack_2c = 1;
              }
              else {
                bStack_2c = bVar1;
              }
              FUN_00c16ed0(param_1,3,0x31,5,&uStack_30);
            }
          }
          *(byte *)(param_1 + 2) = *(byte *)(param_1 + 2) | 0x80;
          return 0;
        }
        if (param_2[9] != 0x20) {
          return 0;
        }
        if (*(char *)(param_1 + 3) == '\0') {
          return 0;
        }
        *(undefined1 *)(param_1 + 3) = 2;
        return 0;
      }
      if (bVar4 != 0xf) {
        if (bVar4 != 10) {
          return 0;
        }
        if ((param_2[9] & 0xdf) == 0x10) {
          *(byte *)(param_1 + 2) = bVar1;
          return 0;
        }
        return 0;
      }
      if (param_2[0xd] != 1) {
        return 0;
      }
      if ((param_2[0xe] == 1) || (param_2[0xe] - 3 < 2)) {
        uVar5 = 1;
      }
      else {
        uVar5 = 2;
      }
      *(undefined1 *)(*(int *)(param_1 + 8) + 0xd) = uVar5;
      iVar7 = _DAT_00c17508;
      iVar6 = *(int *)(param_1 + 8);
      uVar5 = *(undefined1 *)(iVar6 + 0xd);
      *(undefined1 *)(_DAT_00c17508 + 9) = uVar5;
      *(undefined4 *)(iVar7 + 10) = *(undefined4 *)(iVar6 + 2);
      *(undefined2 *)(iVar7 + 0xe) = *(undefined2 *)(iVar6 + 6);
      *(undefined1 *)(iVar6 + 0xe) = uVar5;
      iVar7 = *(int *)(param_1 + 8);
      if (-1 < (int)((uint)*(byte *)(iVar7 + 0x30) << 0x19)) {
        return 0;
      }
      cVar3 = *(char *)(iVar7 + 0xd);
      if (*(char *)(iVar7 + 0xb) == cVar3) {
        return 0;
      }
      if (*(char *)(iVar7 + 0xc) != '\x01') {
        cVar3 = '\x02';
      }
      *(char *)(iVar7 + 0xb) = cVar3;
      if (*(char *)(*(int *)(param_1 + 8) + 0xb) == '\x01') {
        thunk_FUN_00c17710();
        return 0;
      }
      *(undefined1 *)(*(int *)(param_1 + 8) + 9) = 3;
      iVar7 = *(int *)(param_1 + 8);
      uVar2 = func_0x0000a38c();
      *(undefined4 *)(iVar7 + 0x14) = uVar2;
      return 0;
    }
    bVar1 = param_2[0xd];
    uVar8 = (uint)bVar1;
    if (uVar8 == 1) {
      if ((param_2[0xe] == 1) || (param_2[0xe] - 3 < 2)) {
        uVar5 = 1;
      }
      else {
        uVar5 = 2;
      }
      *(undefined1 *)(*(int *)(param_1 + 8) + 0xd) = uVar5;
      iVar7 = _DAT_00c17508;
      iVar6 = *(int *)(param_1 + 8);
      uVar5 = *(undefined1 *)(iVar6 + 0xd);
      *(undefined1 *)(_DAT_00c17508 + 9) = uVar5;
      *(undefined4 *)(iVar7 + 10) = *(undefined4 *)(iVar6 + 2);
      *(undefined2 *)(iVar7 + 0xe) = *(undefined2 *)(iVar6 + 6);
      *(undefined1 *)(iVar6 + 0xe) = uVar5;
      iVar7 = *(int *)(param_1 + 8);
      if ((int)((uint)*(byte *)(iVar7 + 0x30) << 0x19) < 0) {
        cVar3 = *(char *)(iVar7 + 0xd);
        if (*(char *)(iVar7 + 0xb) != cVar3) {
          if (*(char *)(iVar7 + 0xc) != '\x01') {
            cVar3 = '\x02';
          }
          *(char *)(iVar7 + 0xb) = cVar3;
          if (*(char *)(*(int *)(param_1 + 8) + 0xb) == '\x01') {
            thunk_FUN_00c17710();
          }
          else {
            *(undefined1 *)(*(int *)(param_1 + 8) + 9) = 3;
            iVar7 = *(int *)(param_1 + 8);
            uVar2 = func_0x0000a38c();
            *(undefined4 *)(iVar7 + 0x14) = uVar2;
          }
          goto LAB_00c1727e;
        }
      }
      else if ((*(short *)(iVar7 + 0xc) == 0x101) && (3 < *(byte *)(iVar7 + 9))) {
        *(undefined1 *)(iVar7 + 9) = 3;
        goto LAB_00c1727e;
      }
    }
    else {
LAB_00c1727e:
      if (1 < uVar8 - 1) {
        if (uVar8 == 5) {
          bStack_2c = 1;
          goto LAB_00c172be;
        }
        if ((uVar8 != 8) && (uVar8 != 0xd)) {
          return 0;
        }
      }
    }
    bStack_2c = 0;
LAB_00c172be:
    uStack_30 = CONCAT31(uStack_30._1_3_,bVar1);
    FUN_00c16ed0(param_1,3,0x31,5,&uStack_30);
    return 0;
  }
  if (0x31 < uStack_30) {
    if (uStack_30 == 0x7c) {
      bVar1 = param_2[6];
      if ((bVar1 & 0x7f) == 0x41) {
        if (-1 < (int)((uint)bVar1 << 0x18)) {
          uVar2 = _DAT_00c1750c;
LAB_00c1747c:
          func_0x0080708c(uVar2);
        }
      }
      else {
        if ((bVar1 & 0x7f) != 0x42) goto LAB_00c17206;
        if (-1 < (int)((uint)bVar1 << 0x18)) {
          uVar2 = _DAT_00c17510;
          goto LAB_00c1747c;
        }
      }
      bVar1 = 9;
    }
    else {
LAB_00c17206:
      bVar1 = 8;
    }
LAB_00c174ba:
    param_2[3] = bVar1;
    return 1;
  }
  if (0x2f < uStack_30) {
LAB_00c174b8:
    bVar1 = 0xc;
    goto LAB_00c174ba;
  }
  if (uStack_30 != 0) goto LAB_00c17206;
  bVar4 = param_2[9];
  if (bVar4 == 0x31) {
    bVar4 = param_2[0xd];
    if (bVar4 == 0xd) {
      if ((int)((uint)*(byte *)(_DAT_00c17508 + 7) << 0x1f) < 0) {
        *(byte *)(param_1 + 0xd) = *param_2 >> 4;
        param_2[0xc] = 2;
        param_2[0xd] = bVar4;
        bVar1 = FUN_00c484bc();
        param_2[0xe] = bVar1;
        param_2[3] = 0xf;
        *(byte *)(*(int *)(param_1 + 8) + 0x10) = *(byte *)(*(int *)(param_1 + 8) + 0x10) | 1;
        return 1;
      }
      goto LAB_00c174ea;
    }
    if (bVar4 - 1 < 0xd) goto LAB_00c174ea;
    param_2[0xb] = bVar1;
    param_2[7] = 6;
    param_2[0xc] = 1;
    param_2[0xd] = 1;
  }
  else {
    if (bVar4 == 0x10) {
      if ((*(byte *)(_DAT_00c17508 + 7) & 1) == 0) {
        param_2[0xc] = 2;
        param_2[0xd] = 3;
        param_2[0xe] = bVar1;
      }
      else {
        param_2[0xc] = 3;
        param_2[0xd] = 3;
        param_2[0xe] = 1;
        param_2[0xf] = 0xd;
      }
      goto LAB_00c174b8;
    }
    if (((bVar4 == 0x50) && (param_2[0xc] == 1)) &&
       ((int)((uint)*(byte *)(*(int *)(param_1 + 8) + 0x10) << 0x1f) < 0)) {
      FUN_00c4847a(param_2[0xd] & 0x7f);
      bVar1 = 9;
      goto LAB_00c174e6;
    }
LAB_00c174ea:
    param_2[7] = 6;
    param_2[0xb] = 0;
    param_2[0xc] = 1;
    param_2[0xd] = 0;
  }
  bVar1 = 10;
LAB_00c174e6:
  param_2[3] = bVar1;
  return 1;
}



//#### FUNC 00c175b4 size=70 instr=27 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c175b4(void)

{
  int iVar1;
  undefined1 uStack_14;
  undefined1 uStack_13;
  
  if ((int)((uint)*(byte *)((uint)*_DAT_00c175d0 * 0x54 + _DAT_00c175d4 + 0x10) << 0x1f) < 0) {
    iVar1 = (uint)*_DAT_00c175d0 * 0x54 + _DAT_00c175d4;
    uStack_14 = 0xd;
    uStack_13 = FUN_00c484bc();
    FUN_00c16f88(iVar1 + 0x2e,0xd,0x31,2,&uStack_14);
    return;
  }
  return;
}



//#### FUNC 00c175d8 size=22 instr=11 vfp=0 callers=9

ushort * FUN_00c175d8(uint param_1)

{
  ushort *puVar1;
  
  if (*(char *)((int)DAT_00c175f0 + 0xf) == '\0') {
    return (ushort *)0x0;
  }
  puVar1 = DAT_00c175f0;
  if (*DAT_00c175f0 != param_1) {
    puVar1 = (ushort *)0x0;
  }
  return puVar1;
}



//#### FUNC 00c175f4 size=28 instr=13 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c175f4(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = _DAT_00c17610;
  iVar3 = 0;
  if ((*(char *)(_DAT_00c17610 + 0xf) != '\0') &&
     (iVar2 = func_0x00068caa(_DAT_00c17610 + 2,param_1,6), iVar3 = iVar1, iVar2 != 0)) {
    iVar3 = 0;
  }
  return iVar3;
}



//#### FUNC 00c17614 size=30 instr=12 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c17614(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c17634;
  if (*(char *)(_DAT_00c17634 + 0xf) == '\0') {
    *(undefined1 *)(_DAT_00c17634 + 0x3c) = 0;
    *(undefined1 *)(iVar1 + 0x4a) = 0;
    *(undefined1 *)(iVar1 + 0x49) = 0x3f;
    *(undefined1 *)(iVar1 + 0xf) = 1;
    return iVar1;
  }
  return 0;
}



//#### FUNC 00c17638 size=30 instr=13 vfp=0 callers=2

bool FUN_00c17638(int param_1)

{
  if ((*(char *)(param_1 + 0x2e) == '\x04') && (*(char *)(param_1 + 0x1c) == '\x04')) {
    return *(char *)(param_1 + 0x25) == '\x04';
  }
  return false;
}



//#### FUNC 00c17656 size=28 instr=11 vfp=0 callers=3

bool FUN_00c17656(int param_1)

{
  bool bVar1;
  
  if (*(char *)(param_1 + 0x2e) == '\0') {
    bVar1 = false;
    if (*(char *)(param_1 + 0x1c) == '\0') {
      bVar1 = *(char *)(param_1 + 0x25) == '\0';
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}



//#### FUNC 00c17672 size=32 instr=15 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17672(void)

{
  int iVar1;
  undefined1 uVar2;
  
  *_DAT_00c17694 = 0;
  iVar1 = _DAT_00c17698;
  *_DAT_00c1769c = *(undefined2 *)(_DAT_00c17698 + 0x28);
  if (*(char *)(iVar1 + 0x4d) == '\0') {
    uVar2 = 0xd;
  }
  else {
    uVar2 = 0xe;
  }
  *_DAT_00c176a0 = uVar2;
  return;
}



//#### FUNC 00c176a4 size=38 instr=15 vfp=0 callers=5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c176a4(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = *(undefined1 *)(param_1 + 10);
  iVar3 = func_0x00068c24(param_1,0,0x54);
  iVar2 = _DAT_00c176cc;
  *(undefined1 *)(iVar3 + 0xf) = 0;
  *(undefined1 *)(iVar3 + 10) = uVar1;
  *(undefined1 *)(iVar2 + 1) = 1;
  *(int *)(iVar3 + 0x36) = iVar3;
  *(int *)(iVar3 + 0x21) = iVar3;
  *(int *)(iVar3 + 0x2a) = iVar3;
  return;
}



//#### FUNC 00c176d0 size=18 instr=6 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c176d0(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined4 in_r3;
  
  iVar3 = FUN_00c175d8();
  if (iVar3 == 0) {
    return;
  }
  uVar1 = *(undefined1 *)(iVar3 + 10);
  iVar2 = func_0x00068c24(iVar3,0,0x54,in_r3);
  iVar3 = _DAT_00c176cc;
  *(undefined1 *)(iVar2 + 0xf) = 0;
  *(undefined1 *)(iVar2 + 10) = uVar1;
  *(undefined1 *)(iVar3 + 1) = 1;
  *(int *)(iVar2 + 0x36) = iVar2;
  *(int *)(iVar2 + 0x21) = iVar2;
  *(int *)(iVar2 + 0x2a) = iVar2;
  return;
}



//#### FUNC 00c176e2 size=42 instr=13 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c176e2(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c1770c;
  *(undefined1 *)(_DAT_00c1770c + 10) = 0;
  FUN_00c176a4(iVar1);
  FUN_00c17174(iVar1 + 0x2e);
  FUN_00c1616c(iVar1 + 0x1c);
  *(undefined1 *)(iVar1 + 0x25) = 0;
  *(undefined1 *)(iVar1 + 0x28) = 0;
  *(undefined1 *)(iVar1 + 0x29) = 0;
  *(undefined1 *)(iVar1 + 0x27) = 0;
  *(undefined1 *)(*(int *)(iVar1 + 0x2a) + 0xc) = 0;
  *(undefined1 *)(*(int *)(iVar1 + 0x2a) + 0x11) = 0;
  *(undefined1 *)(_DAT_00c1618c + 1) = 1;
  return;
}



//#### FUNC 00c17710 size=32 instr=15 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17710(void)

{
  int iVar1;
  undefined1 uVar2;
  
  *_DAT_00c17730 = 0;
  iVar1 = _DAT_00c17734;
  *_DAT_00c17738 = *(undefined2 *)(_DAT_00c17734 + 0x28);
  if (*(char *)(iVar1 + 0x4d) == '\0') {
    uVar2 = 0xd;
  }
  else {
    uVar2 = 0xe;
  }
  *_DAT_00c1773c = uVar2;
  return;
}



//#### FUNC 00c17740 size=4 instr=1 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00c17710(void)

{
  int iVar1;
  undefined1 uVar2;
  
  *_DAT_00c17730 = 0;
  iVar1 = _DAT_00c17734;
  *_DAT_00c17738 = *(undefined2 *)(_DAT_00c17734 + 0x28);
  if (*(char *)(iVar1 + 0x4d) == '\0') {
    uVar2 = 0xd;
  }
  else {
    uVar2 = 0xe;
  }
  *_DAT_00c1773c = uVar2;
  return;
}



//#### FUNC 00c17748 size=16 instr=8 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17748(void)

{
  *_DAT_00c17758 = 0;
  *_DAT_00c1775c = 0;
  *_DAT_00c17760 = 0;
  return;
}



//#### FUNC 00c17768 size=22 instr=10 vfp=0 callers=1

bool FUN_00c17768(int param_1)

{
  if (*(char *)(param_1 + 0x1c) == '\x04') {
    return *(char *)(param_1 + 0x25) == '\x04';
  }
  return false;
}



//#### FUNC 00c1777e size=40 instr=15 vfp=0 callers=4

void FUN_00c1777e(int param_1)

{
  uint uVar1;
  undefined1 extraout_r1;
  
  uVar1 = func_0x00807aa0();
  if (uVar1 < 7) {
    if (uVar1 < 3) {
      return;
    }
    if (*(char *)(param_1 + 0x2e) == '\0') {
      *(undefined1 *)(param_1 + 0x2e) = 0x10;
    }
  }
  if (*(char *)(param_1 + 0x41) == '\0') {
    *(undefined1 *)(param_1 + 0x42) = extraout_r1;
  }
  return;
}



//#### FUNC 00c177a6 size=6 instr=2 vfp=0 callers=1

void FUN_00c177a6(int param_1)

{
  uint uVar1;
  undefined1 extraout_r1;
  
  uVar1 = func_0x00807aa0(param_1,0x44);
  if (uVar1 < 7) {
    if (uVar1 < 3) {
      return;
    }
    if (*(char *)(param_1 + 0x2e) == '\0') {
      *(undefined1 *)(param_1 + 0x2e) = 0x10;
    }
  }
  if (*(char *)(param_1 + 0x41) == '\0') {
    *(undefined1 *)(param_1 + 0x42) = extraout_r1;
  }
  return;
}



//#### FUNC 00c177ac size=6 instr=2 vfp=0 callers=1

void FUN_00c177ac(int param_1)

{
  uint uVar1;
  undefined1 extraout_r1;
  
  uVar1 = func_0x00807aa0(param_1,0x46);
  if (uVar1 < 7) {
    if (uVar1 < 3) {
      return;
    }
    if (*(char *)(param_1 + 0x2e) == '\0') {
      *(undefined1 *)(param_1 + 0x2e) = 0x10;
    }
  }
  if (*(char *)(param_1 + 0x41) == '\0') {
    *(undefined1 *)(param_1 + 0x42) = extraout_r1;
  }
  return;
}



//#### FUNC 00c17804 size=22 instr=8 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17804(void)

{
  uint uVar1;
  int iVar2;
  undefined1 extraout_r1;
  
  iVar2 = (uint)*_DAT_00c17814 * 0x54 + _DAT_00c17818;
  uVar1 = func_0x00807aa0(iVar2,0x4b);
  if (uVar1 < 7) {
    if (uVar1 < 3) {
      return;
    }
    if (*(char *)(iVar2 + 0x2e) == '\0') {
      *(undefined1 *)(iVar2 + 0x2e) = 0x10;
    }
  }
  if (*(char *)(iVar2 + 0x41) == '\0') {
    *(undefined1 *)(iVar2 + 0x42) = extraout_r1;
  }
  return;
}



//#### FUNC 00c1781c size=22 instr=8 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1781c(void)

{
  uint uVar1;
  int iVar2;
  undefined1 extraout_r1;
  
  iVar2 = (uint)*_DAT_00c1782c * 0x54 + _DAT_00c17830;
  uVar1 = func_0x00807aa0(iVar2,0x4c);
  if (uVar1 < 7) {
    if (uVar1 < 3) {
      return;
    }
    if (*(char *)(iVar2 + 0x2e) == '\0') {
      *(undefined1 *)(iVar2 + 0x2e) = 0x10;
    }
  }
  if (*(char *)(iVar2 + 0x41) == '\0') {
    *(undefined1 *)(iVar2 + 0x42) = extraout_r1;
  }
  return;
}



//#### FUNC 00c17834 size=78 instr=33 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c17834(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = _DAT_00c17800;
  puVar1 = _DAT_00c177fc;
  iVar3 = (uint)*_DAT_00c17844 * 0x54 + _DAT_00c17848;
  if (((*(byte *)(iVar3 + 0xe) & 0x7f) == 1) && ((*(byte *)(iVar3 + 0xc) & 0x7f) == 1)) {
    *(undefined1 *)(iVar3 + 0xe) = 0x82;
    FUN_00c177ac();
    *puVar1 = 0;
    *(undefined1 *)(iVar2 + 1) = 1;
  }
  else {
    *(undefined1 *)(iVar3 + 0xe) = 0x81;
    FUN_00c177a6(iVar3);
    *puVar1 = 1;
    *(undefined1 *)(iVar2 + 1) = 1;
  }
  return;
}



//#### FUNC 00c18000 size=22 instr=11 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_00c18000(uint param_1)

{
  char *pcVar1;
  
  if (*_DAT_00c18018 == '\0') {
    return (char *)0x0;
  }
  pcVar1 = _DAT_00c18018;
  if (*(ushort *)(_DAT_00c18018 + 2) != param_1) {
    pcVar1 = (char *)0x0;
  }
  return pcVar1;
}



//#### FUNC 00c1801c size=36 instr=17 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1801c(uint param_1)

{
  short sVar1;
  
  if (*(ushort *)(_DAT_00c18040 + 2) == param_1) {
    sVar1 = 0;
  }
  else {
    if (*(ushort *)(_DAT_00c18040 + 8) != param_1) {
      return 0;
    }
    sVar1 = 1;
  }
  return _DAT_00c18040 + sVar1 * 6;
}



//#### FUNC 00c18044 size=24 instr=12 vfp=0 callers=14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c18044(uint param_1,undefined1 param_2)

{
  uint uVar1;
  
  if (((*(int *)(_DAT_00c1805c + 4) != 0) && (*(ushort *)(_DAT_00c1805c + 2) <= param_1)) &&
     (uVar1 = param_1 - *(ushort *)(_DAT_00c1805c + 2) & 0xffff, uVar1 < 0x80)) {
    *(undefined1 *)(*(int *)(_DAT_00c1805c + 4) + uVar1) = param_2;
  }
  return;
}



//#### FUNC 00c18060 size=16 instr=7 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c18060(int param_1)

{
  if (param_1 == 0) {
    return _DAT_00c18074;
  }
  return _DAT_00c18070 + (param_1 + -1) * 2;
}



//#### FUNC 00c18078 size=24 instr=10 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_00c18078(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  
  iVar2 = _DAT_00c18090 + param_1 * 8;
  uVar1 = *(undefined2 *)(iVar2 + 0x18);
  func_0x00068bc0(_DAT_00c18094,*(undefined4 *)(iVar2 + 0x1c),uVar1);
  return uVar1;
}



//#### FUNC 00c18098 size=16 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_00c18098(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_00c180a8;
  if (*_DAT_00c180a8 == '\0') {
    *_DAT_00c180a8 = '\x01';
    return pcVar1;
  }
  return (char *)0x0;
}



//#### FUNC 00c180ac size=22 instr=11 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_00c180ac(uint param_1)

{
  char *pcVar1;
  
  if (*_DAT_00c180c4 == '\0') {
    return (char *)0x0;
  }
  pcVar1 = _DAT_00c180c4;
  if (*(ushort *)(_DAT_00c180c4 + 4) != param_1) {
    pcVar1 = (char *)0x0;
  }
  return pcVar1;
}



//#### FUNC 00c180c8 size=36 instr=17 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_00c180c8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  
  pcVar3 = _DAT_00c180ec;
  cVar1 = *_DAT_00c180ec;
  if ((cVar1 == '\0') ||
     (iVar2 = func_0x00068caa(_DAT_00c180ec + 6,param_1,6,param_4,param_4), iVar2 != 0)) {
    pcVar3 = (char *)0x0;
  }
  else if (cVar1 != '\x1a') {
    *pcVar3 = '\x19';
  }
  return pcVar3;
}



//#### FUNC 00c180f0 size=34 instr=15 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_00c180f0(void)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = _DAT_00c18114;
  iVar2 = 0;
  if (*_DAT_00c18114 != '\0') {
    if (_DAT_00c18114[6] != '\0') {
      return (char *)0x0;
    }
    iVar2 = 1;
  }
  _DAT_00c18114[iVar2 * 6] = '\x01';
  return pcVar1 + iVar2 * 6;
}



//#### FUNC 00c18118 size=30 instr=13 vfp=0 callers=1

void FUN_00c18118(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = (undefined1 *)FUN_00c180f0();
  if (puVar1 != (undefined1 *)0x0) {
    iVar2 = FUN_00c1d812(1,param_1);
    if (iVar2 == 0) {
      *puVar1 = 0;
    }
    *(short *)(puVar1 + 2) = (short)iVar2;
  }
  return;
}



//#### FUNC 00c18136 size=34 instr=15 vfp=0 callers=0

void FUN_00c18136(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = (undefined1 *)FUN_00c180ac(param_2);
  if (puVar1 != (undefined1 *)0x0) {
    iVar2 = FUN_00c18118(param_1);
    *(short *)(puVar1 + 2) = (short)iVar2;
    if (iVar2 == 0) {
      *puVar1 = 0;
    }
    else {
      *puVar1 = 1;
    }
  }
  return;
}



//#### FUNC 00c18158 size=410 instr=161 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c18158(undefined4 param_1,undefined4 param_2,int param_3,int param_4,short param_5,
                 short param_6,short param_7)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  short *psVar4;
  int iVar5;
  byte bVar6;
  undefined1 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  
  psVar4 = _DAT_00c182f4;
  if (*_DAT_00c182f4 == 0) {
    *_DAT_00c182f4 = 1;
  }
  iVar5 = _DAT_00c182f8;
  sVar1 = *psVar4;
  *psVar4 = sVar1 + 1;
  *(undefined1 *)(iVar5 + 9) = 0x35;
  uVar8 = param_3 + 1U & 0xff;
  uVar9 = (int)(short)uVar8 * (int)(short)param_4;
  uVar10 = uVar9 & 0xff;
  cVar3 = (char)uVar9;
  *(char *)(iVar5 + 10) = cVar3;
  uVar9 = 0xb;
  for (iVar11 = 0; param_4 != iVar11; iVar11 = iVar11 + 1) {
    if (param_3 == 0x10) {
      uVar7 = 0x1c;
    }
    else if (param_3 == 4) {
      uVar7 = 0x1a;
    }
    else {
      uVar7 = 0x19;
    }
    *(undefined1 *)(iVar5 + uVar9) = uVar7;
    func_0x00068bc0(iVar5 + (uVar9 + 1 & 0xff),param_2,param_3);
    uVar9 = uVar9 + uVar8 & 0xff;
  }
  *(undefined1 *)(iVar5 + uVar9) = 0;
  *(undefined1 *)(iVar5 + (uVar10 + 0xc & 0xff)) = 100;
  *(undefined1 *)(iVar5 + (uVar10 + 0xd & 0xff)) = 0x35;
  uVar8 = uVar10 + 0xe & 0xff;
  uVar9 = uVar10 + 0xf & 0xff;
  if ((param_6 == 0) && (param_5 == 0)) {
    if (param_7 == 0) {
      iStack_34 = _DAT_00c182fc;
      iStack_30 = _DAT_00c182fc + 0x20002;
      iStack_2c = _DAT_00c182fc + 0x40004;
      *(undefined1 *)(iVar5 + uVar8) = 0x12;
      iVar11 = 0;
      do {
        uVar2 = *(undefined2 *)((int)&iStack_34 + iVar11 * 2);
        *(undefined1 *)(iVar5 + uVar9) = 9;
        *(char *)(iVar5 + (uVar9 + 1 & 0xff)) = (char)((ushort)uVar2 >> 8);
        iVar11 = iVar11 + 1;
        *(char *)(iVar5 + (uVar9 + 2 & 0xff)) = (char)uVar2;
        uVar9 = uVar9 + 3 & 0xff;
      } while (iVar11 != 6);
      *(undefined1 *)(iVar5 + (uVar10 + 0x21 & 0xff)) = 0;
      bVar6 = cVar3 + 0x22;
    }
    else {
      *(undefined1 *)(iVar5 + uVar8) = 3;
      *(undefined1 *)(iVar5 + uVar9) = 9;
      *(char *)(iVar5 + (uVar10 + 0x10 & 0xff)) = (char)((ushort)param_7 >> 8);
      bVar6 = cVar3 + 0x13;
      *(char *)(iVar5 + (uVar10 + 0x11 & 0xff)) = (char)param_7;
      *(undefined1 *)(iVar5 + (uVar10 + 0x12 & 0xff)) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar5 + uVar8) = 5;
    *(undefined1 *)(iVar5 + uVar9) = 10;
    *(char *)(iVar5 + (uVar10 + 0x10 & 0xff)) = (char)((ushort)param_5 >> 8);
    *(char *)(iVar5 + (uVar10 + 0x11 & 0xff)) = (char)param_5;
    *(char *)(iVar5 + (uVar10 + 0x12 & 0xff)) = (char)((ushort)param_6 >> 8);
    *(char *)(iVar5 + (uVar10 + 0x13 & 0xff)) = (char)param_6;
    *(undefined1 *)(iVar5 + (uVar10 + 0x14 & 0xff)) = 0;
    bVar6 = cVar3 + 0x15;
  }
  *(undefined1 *)(iVar5 + 4) = 6;
  *(char *)(iVar5 + 5) = (char)((ushort)sVar1 >> 8);
  *(undefined1 *)(iVar5 + 7) = 0;
  iVar11 = _DAT_00c182f8;
  *(char *)(iVar5 + 6) = (char)sVar1;
  *(byte *)(iVar5 + 8) = bVar6 - 9;
  func_0x008073b8(param_1,bVar6 - 4,iVar11);
  return;
}



//#### FUNC 00c18300 size=20 instr=9 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c18300(void)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c18314;
  *_DAT_00c18314 = 0;
  *(undefined2 *)(puVar1 + 2) = 0;
  puVar1[6] = 0;
  *(undefined2 *)(puVar1 + 8) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1831c size=44 instr=22 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1831c(uint param_1)

{
  int iVar1;
  short sVar2;
  
  if (*(ushort *)(_DAT_00c18348 + 2) == param_1) {
    sVar2 = 0;
  }
  else {
    if (*(ushort *)(_DAT_00c18348 + 8) != param_1) {
      return 0;
    }
    sVar2 = 1;
  }
  iVar1 = _DAT_00c18348 + sVar2 * 6;
  *(undefined1 *)(_DAT_00c18348 + sVar2 * 6) = 0;
  *(undefined2 *)(iVar1 + 2) = 0;
  return 1;
}



//#### FUNC 00c18378 size=16 instr=7 vfp=0 callers=0

bool FUN_00c18378(undefined2 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00c180f0();
  if (iVar1 != 0) {
    *(undefined2 *)(iVar1 + 2) = param_1;
  }
  return iVar1 != 0;
}



//#### FUNC 00c18388 size=32 instr=14 vfp=0 callers=0

undefined4 FUN_00c18388(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  
  uVar3 = FUN_00c1801c(param_1,param_1,param_3,param_4,param_4);
  uVar2 = 0;
  if ((int)uVar3 != 0) {
    *(short *)((int)uVar3 + 2) = (short)((ulonglong)uVar3 >> 0x20);
    puVar1 = (undefined1 *)FUN_00c18000((int)((ulonglong)uVar3 >> 0x20));
    if (puVar1 != (undefined1 *)0x0) {
      *puVar1 = 3;
      puVar1[0xd] = 0;
    }
    uVar2 = 1;
  }
  return uVar2;
}



//#### FUNC 00c183a8 size=58 instr=25 vfp=0 callers=1

undefined4 FUN_00c183a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 uVar4;
  
  uVar4 = FUN_00c1801c(param_1,param_1,param_3,param_4,param_4);
  uVar2 = 0;
  if ((undefined1 *)uVar4 != (undefined1 *)0x0) {
    *(undefined1 *)uVar4 = 2;
    puVar1 = (undefined1 *)FUN_00c18000((int)((ulonglong)uVar4 >> 0x20));
    if (puVar1 != (undefined1 *)0x0) {
      *puVar1 = 4;
      iVar3 = func_0x008071a4(puVar1 + 6);
      if (((iVar3 != 0) && (puVar1 == *(undefined1 **)(iVar3 + 0x18))) &&
         (*(char *)(iVar3 + 8) == '\x03')) {
        *(undefined1 *)(iVar3 + 8) = 4;
      }
    }
    uVar2 = 1;
  }
  return uVar2;
}



//#### FUNC 00c183e6 size=28 instr=11 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c183e6(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  short sVar4;
  undefined8 uVar5;
  
  uVar5 = FUN_00c18000(param_1,param_1,param_3,param_4,param_4);
  uVar3 = (uint)((ulonglong)uVar5 >> 0x20);
  puVar2 = (undefined1 *)uVar5;
  if (puVar2 != (undefined1 *)0x0) {
    *puVar2 = 0;
    *(undefined2 *)(puVar2 + 2) = 0;
    puVar2[0xd] = 0;
  }
  if (*(ushort *)(_DAT_00c18348 + 2) == uVar3) {
    sVar4 = 0;
  }
  else {
    if (*(ushort *)(_DAT_00c18348 + 8) != uVar3) {
      return 0;
    }
    sVar4 = 1;
  }
  iVar1 = _DAT_00c18348 + sVar4 * 6;
  *(undefined1 *)(_DAT_00c18348 + sVar4 * 6) = 0;
  *(undefined2 *)(iVar1 + 2) = 0;
  return 1;
}



//#### FUNC 00c18402 size=24 instr=10 vfp=0 callers=1

void FUN_00c18402(undefined4 param_1)

{
  undefined1 *puVar1;
  
  FUN_00c1831c();
  puVar1 = (undefined1 *)FUN_00c18000(param_1);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0;
    *(undefined2 *)(puVar1 + 2) = 0;
  }
  return;
}



//#### FUNC 00c1841a size=40 instr=18 vfp=0 callers=2

undefined4 FUN_00c1841a(uint param_1,char *param_2,uint param_3)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar2 = param_2;
  do {
    pcVar1 = pcVar2;
    if (param_1 <= ((int)pcVar1 - (int)param_2 & 0xffffU)) {
      return 0;
    }
    pcVar2 = pcVar1 + 1;
  } while ((*pcVar1 != '\x19') || (param_3 != CONCAT11(*pcVar2,pcVar1[2])));
  return 1;
}



//#### FUNC 00c18442 size=128 instr=51 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short FUN_00c18442(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  ushort *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  undefined2 *puVar7;
  uint uVar8;
  short sVar9;
  
  puVar2 = _DAT_00c184c8;
  iVar1 = _DAT_00c184c4;
  uVar8 = 0;
  sVar9 = 0;
  do {
    if (((int)(uint)*puVar2 >> (uVar8 & 0xff)) << 0x1f < 0) {
      uVar3 = FUN_00c18078(uVar8 & 0xff);
      iVar5 = 0;
      puVar7 = (undefined2 *)(param_2 + -2);
      do {
        if (puVar7 == (undefined2 *)(param_2 + -2) + param_1) {
          if (iVar5 != 0) {
            sVar6 = sVar9 * 4;
            FUN_00c18044(sVar6,*(undefined1 *)(iVar1 + 4));
            FUN_00c18044(sVar6 + 1,*(undefined1 *)(iVar1 + 5));
            FUN_00c18044(sVar6 + 2,*(undefined1 *)(iVar1 + 6));
            sVar9 = sVar9 + 1;
            FUN_00c18044(sVar6 + 3,*(undefined1 *)(iVar1 + 7));
          }
          break;
        }
        puVar7 = puVar7 + 1;
        iVar4 = FUN_00c1841a(uVar3,iVar1,*puVar7,iVar5,param_4);
        iVar5 = 1;
      } while (iVar4 != 0);
    }
    uVar8 = uVar8 + 1;
    if (uVar8 == 8) {
      return sVar9;
    }
  } while( true );
}



//#### FUNC 00c184cc size=142 instr=67 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c184cc(int param_1,undefined4 param_2,uint param_3,undefined4 param_4,undefined4 param_5)

{
  short *psVar1;
  int iVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  psVar1 = _DAT_00c1855c;
  sVar3 = *(short *)(param_1 + 4);
  _DAT_00c1855c[1] = sVar3;
  if (sVar3 == 0) {
    uVar4 = FUN_00c18442(param_4,param_5,param_3,0,param_4);
    *psVar1 = (short)uVar4;
  }
  else {
    sVar3 = FUN_00c18442(param_4,param_5,param_3,sVar3,param_4);
    *psVar1 = sVar3;
    uVar4 = (uint)(ushort)(sVar3 - psVar1[1]);
  }
  iVar2 = _DAT_00c18560;
  if (param_3 < uVar4) {
    *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + (short)param_3;
    uVar5 = param_3 * 4 + 7;
    iVar6 = param_3 * 4 + iVar2;
    *(char *)(iVar2 + 0xb) = (char)(param_3 >> 8);
    *(char *)(iVar2 + 0xc) = (char)param_3;
    *(undefined1 *)(iVar6 + 0xd) = 2;
    *(char *)(iVar6 + 0xe) = (char)((ushort)*(undefined2 *)(param_1 + 4) >> 8);
    *(char *)(iVar6 + 0xf) = (char)*(undefined2 *)(param_1 + 4);
  }
  else {
    uVar5 = uVar4 * 4 + 5;
    iVar6 = uVar4 * 4 + _DAT_00c18560;
    *(char *)(_DAT_00c18560 + 0xc) = (char)uVar4;
    *(char *)(iVar2 + 0xb) = (char)(uVar4 >> 8);
    *(undefined1 *)(iVar6 + 0xd) = 0;
    *(undefined2 *)(param_1 + 4) = 0;
  }
  *(undefined1 *)(iVar2 + 4) = 3;
  *(char *)(iVar2 + 5) = (char)((uint)param_2 >> 8);
  *(char *)(iVar2 + 7) = (char)((uVar5 & 0xffff) >> 8);
  sVar3 = *psVar1;
  *(char *)(iVar2 + 8) = (char)(uVar5 & 0xffff);
  *(char *)(iVar2 + 10) = (char)sVar3;
  *(char *)(iVar2 + 6) = (char)param_2;
  *(char *)(iVar2 + 9) = (char)((ushort)sVar3 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c18564 size=42 instr=17 vfp=0 callers=7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c18564(byte *param_1)

{
  byte *pbVar1;
  int iVar2;
  byte bVar3;
  ushort uVar4;
  
  pbVar1 = _DAT_00c18668;
  bVar3 = *param_1 >> 3;
  uVar4 = *param_1 & 7;
  switch(uVar4) {
  case 1:
  case 2:
  case 4:
    if (uVar4 == 1) {
      iVar2 = 3;
    }
    else {
      iVar2 = (int)(short)uVar4 * (int)(short)uVar4 + 1;
    }
    if (((bVar3 == 2) || (bVar3 == 3)) || (bVar3 == 1)) {
      *_DAT_00c18668 = bVar3;
      return iVar2;
    }
    break;
  case 3:
    if ((bVar3 == 1) || (bVar3 == 2)) {
      *_DAT_00c18668 = bVar3;
      return 9;
    }
    break;
  case 5:
  case 6:
    if (uVar4 == 5) {
      *DAT_00c1866c = (ushort)param_1[1];
      iVar2 = 2;
    }
    else {
      *DAT_00c1866c = CONCAT11(param_1[1],param_1[2]);
      iVar2 = 3;
    }
    switch(bVar3) {
    case 4:
      bVar3 = 4;
      break;
    default:
code_r0x00c1860e:
      *DAT_00c1866c = 0;
      goto LAB_00c185b2;
    case 6:
      bVar3 = 6;
      break;
    case 7:
      bVar3 = 7;
      break;
    case 8:
      bVar3 = 8;
    }
    *pbVar1 = bVar3;
    return iVar2;
  case 7:
    *DAT_00c1866c = CONCAT11(param_1[3],param_1[4]);
    switch(bVar3) {
    case 4:
      bVar3 = 4;
      break;
    default:
      goto code_r0x00c1860e;
    case 6:
      bVar3 = 6;
      break;
    case 7:
      bVar3 = 7;
      break;
    case 8:
      bVar3 = 8;
    }
    *pbVar1 = bVar3;
    return 5;
  default:
    switch(bVar3) {
    case 0:
      *_DAT_00c18668 = 0;
      return 1;
    case 1:
      bVar3 = 1;
      break;
    case 2:
      *_DAT_00c18668 = 2;
      return 2;
    default:
      goto LAB_00c185b2;
    case 5:
      bVar3 = 5;
    }
    *_DAT_00c18668 = bVar3;
    return 2;
  }
LAB_00c185b2:
  *pbVar1 = 9;
  return -1;
}



//#### FUNC 00c18730 size=114 instr=47 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short FUN_00c18730(int param_1)

{
  char cVar1;
  char *pcVar2;
  ushort *puVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  uint uVar7;
  uint uVar8;
  
  pcVar2 = _DAT_00c187a4;
  uVar7 = 0;
  do {
    iVar4 = FUN_00c18564(param_1 + uVar7);
    puVar3 = _DAT_00c187a8;
    cVar1 = *pcVar2;
    uVar7 = uVar7 + iVar4 & 0xffff;
    if (cVar1 == '\x06') {
      sVar5 = 0;
      sVar6 = 0;
      for (uVar8 = 0; uVar8 < *puVar3; uVar8 = iVar4 + uVar8 & 0xffff) {
        iVar4 = FUN_00c18564(uVar7 + uVar8 + param_1);
        if (*pcVar2 == '\x01') {
          if ((short)iVar4 == 3) {
            sVar6 = sVar6 + 1;
          }
          else if ((short)iVar4 == 5) {
            sVar5 = sVar5 + 1;
          }
        }
      }
      goto LAB_00c18756;
    }
  } while ((cVar1 != '\x01') || (iVar4 != 5));
  sVar6 = 0;
  sVar5 = 1;
LAB_00c18756:
  return sVar6 + sVar5 * 0x100;
}



//#### FUNC 00c187ac size=82 instr=33 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c187ac(int param_1)

{
  char *pcVar1;
  ushort *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  
  pcVar1 = _DAT_00c18800;
  uVar4 = 0;
  *_DAT_00c18800 = '\0';
  do {
    iVar3 = FUN_00c18564(param_1 + uVar4);
    puVar2 = _DAT_00c18804;
    uVar4 = uVar4 + iVar3 & 0xffff;
  } while (*pcVar1 != '\x06');
  uVar5 = 0;
  for (uVar6 = 0; uVar6 < *puVar2; uVar6 = uVar6 + iVar3 & 0xffff) {
    iVar3 = FUN_00c18564(uVar6 + uVar4 + param_1);
    bVar7 = *pcVar1 == '\x03';
    if (bVar7) {
      uVar5 = uVar5 + 1;
    }
    if (bVar7) {
      uVar5 = uVar5 & 0xff;
    }
  }
  return uVar5;
}



//#### FUNC 00c18900 size=272 instr=116 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c18900(uint param_1,int param_2,int param_3,uint param_4)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  uint uVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  undefined1 *puVar11;
  bool bVar12;
  uint uStack_3c;
  
  uVar7 = 0;
  cVar10 = '\0';
  uStack_3c = 0;
  uVar8 = 0;
  do {
    if (param_1 <= uVar8) {
      return uStack_3c;
    }
    puVar11 = (undefined1 *)(param_2 + uVar8);
    if (*(char *)(param_2 + uVar8) == '\t') {
      *_DAT_00c18a10 = 0;
      uVar5 = FUN_00c18564(uVar8 + 3 + param_2);
      uVar1 = CONCAT11(puVar11[1],puVar11[2]);
      bVar12 = false;
      if (*(ushort *)(param_3 + 8) != 0) {
        bVar4 = 0;
        do {
          uVar6 = (uint)bVar4;
          if (*(ushort *)(param_3 + 8) <= uVar6) {
            bVar12 = false;
            goto LAB_00c1894e;
          }
          bVar4 = bVar4 + 1;
        } while (*(ushort *)(*(int *)(param_3 + 0xc) + uVar6 * 2) != uVar1);
        cVar10 = cVar10 + '\x01';
        bVar12 = true;
      }
LAB_00c1894e:
      if (*(ushort *)(param_3 + 10) == 0) {
LAB_00c1899c:
        if (bVar12) goto LAB_00c1899e;
      }
      else {
        uVar2 = *(ushort *)(*(int *)(param_3 + 0x14) + (short)uVar7 * 2);
        if (uVar1 < *(ushort *)(*(int *)(param_3 + 0x10) + (short)uVar7 * 2)) {
          if (uVar2 < uVar1) goto LAB_00c18968;
          goto LAB_00c1899c;
        }
        if (uVar2 < uVar1) {
LAB_00c18968:
          if (uVar7 < *(ushort *)(param_3 + 10)) {
            uVar7 = uVar7 + 1 & 0xff;
          }
          goto LAB_00c1899c;
        }
LAB_00c1899e:
        uVar9 = *_DAT_00c18a10 + 3 + (uint)uVar5 & 0xffff;
        uVar6 = param_4 + uVar9;
        for (; param_4 != (uVar6 & 0xffff); param_4 = param_4 + 1 & 0xffff) {
          FUN_00c18044(param_4,*puVar11);
          puVar11 = puVar11 + 1;
        }
        uStack_3c = uStack_3c + uVar9 & 0xffff;
      }
      uVar8 = (uint)uVar5 + (uVar8 + *_DAT_00c18a10 & 0xffff) & 0xffff;
      uVar1 = *(ushort *)(param_3 + 10);
      if (*(short *)(param_3 + 8) == 0) {
        if (uVar1 != 0) {
LAB_00c189d8:
          bVar12 = (uVar1 & 0xff) == uVar7;
          goto LAB_00c189fc;
        }
      }
      else {
        cVar3 = (char)*(short *)(param_3 + 8);
        if (uVar1 == 0) {
          bVar12 = cVar10 == cVar3;
LAB_00c189fc:
          if (bVar12) {
            return uStack_3c;
          }
        }
        else if (cVar10 == cVar3) goto LAB_00c189d8;
      }
    }
    uVar8 = uVar8 + 1 & 0xffff;
  } while( true );
}



//#### FUNC 00c18a14 size=146 instr=57 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c18a14(ushort *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  bool bVar2;
  ushort *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  
  uVar4 = _DAT_00c18aac;
  puVar3 = _DAT_00c18aa8;
  uVar10 = 0;
  uVar7 = 3;
  do {
    if (((int)(uint)*puVar3 >> (uVar10 & 0xff)) << 0x1f < 0) {
      uVar5 = FUN_00c18078(uVar10 & 0xff);
      uVar8 = 0;
      uVar1 = *param_1;
      bVar2 = false;
      do {
        if ((uint)uVar1 <= (uVar8 & 0xffff)) {
          if (bVar2) {
            uVar9 = uVar7 + 3 & 0xffff;
            uVar8 = FUN_00c18900(uVar5,uVar4,param_1,uVar9);
            if (uVar8 != 0) {
              FUN_00c18044(uVar7,0x36);
              FUN_00c18044(uVar7 + 1 & 0xffff,(uVar8 & 0xffff) >> 8);
              FUN_00c18044(uVar7 + 2 & 0xffff,uVar8 & 0xff);
              uVar7 = uVar9 + uVar8 & 0xffff;
            }
          }
          break;
        }
        iVar6 = FUN_00c1841a(uVar5,uVar4,*(undefined2 *)(*(int *)(param_1 + 2) + uVar8 * 2),
                             *(int *)(param_1 + 2),param_4);
        uVar8 = uVar8 + 1;
        bVar2 = true;
      } while (iVar6 != 0);
    }
    uVar10 = uVar10 + 1;
    if (uVar10 == 8) {
      return uVar7;
    }
  } while( true );
}



//#### FUNC 00c18ab0 size=298 instr=124 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c18ab0(int param_1,undefined4 param_2,uint param_3,undefined4 param_4,uint param_5)

{
  short sVar1;
  undefined1 uVar2;
  char cVar3;
  undefined4 uVar4;
  undefined2 *puVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  
  uVar8 = 0;
  while( true ) {
    uVar2 = (undefined1)((uint)param_2 >> 8);
    if ((((int)(uint)*_DAT_00c18bb4 >> (uVar8 & 0xff)) << 0x1f < 0) &&
       (uVar7 = *(uint *)(*(int *)(_DAT_00c18bc0 + uVar8 * 8 + 4) + 4),
       param_5 ==
       (uVar7 << 0x18 | (uVar7 >> 8 & 0xff) << 0x10 | (uVar7 >> 0x10 & 0xff) << 8 | uVar7 >> 0x18)))
    break;
    uVar8 = uVar8 + 1;
    if (uVar8 == 8) {
LAB_00c1834c:
      iVar6 = _DAT_00c18374;
      *(undefined1 *)(_DAT_00c18374 + 4) = 1;
      *(char *)(iVar6 + 6) = (char)param_2;
      *(undefined1 *)(iVar6 + 7) = 0;
      *(undefined1 *)(iVar6 + 8) = 2;
      *(undefined1 *)(iVar6 + 9) = 0;
      *(undefined1 *)(iVar6 + 10) = 2;
      *(undefined1 *)(iVar6 + 5) = uVar2;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  uVar10 = param_4;
  iVar6 = FUN_00c18078(uVar8 & 0xff);
  puVar5 = _DAT_00c18bc4;
  uVar4 = _DAT_00c18bb8;
  if (iVar6 != 0) {
    sVar1 = *(short *)(param_1 + 4);
    _DAT_00c18bc4[1] = sVar1;
    if (sVar1 == 0) {
      uVar8 = FUN_00c18900(iVar6,uVar4,param_4,3,uVar10);
      FUN_00c18044(0,0x36);
      FUN_00c18044(1,(uVar8 & 0xffff) >> 8);
      FUN_00c18044(2,uVar8 & 0xff);
      uVar8 = uVar8 + 3;
      *puVar5 = (short)uVar8;
    }
    else {
      iVar6 = FUN_00c18900(iVar6,uVar4,param_4,3,uVar10);
      *puVar5 = (short)(iVar6 + 3U);
      uVar8 = (iVar6 + 3U & 0xffff) - (uint)(ushort)puVar5[1];
    }
    iVar6 = _DAT_00c18bbc;
    uVar8 = uVar8 & 0xffff;
    if (0xf5 < param_3) {
      param_3 = 0xf6;
    }
    if (param_3 < uVar8) {
      *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + (short)param_3;
      cVar3 = (char)param_3 + '\x05';
      *(char *)(iVar6 + 10) = (char)param_3;
      iVar9 = param_3 + iVar6;
      *(undefined1 *)(iVar6 + 9) = 0;
      *(undefined1 *)(iVar9 + 0xb) = 2;
      *(char *)(iVar9 + 0xc) = (char)((ushort)*(undefined2 *)(param_1 + 4) >> 8);
      *(char *)(iVar9 + 0xd) = (char)*(undefined2 *)(param_1 + 4);
    }
    else {
      *(char *)(_DAT_00c18bbc + 10) = (char)uVar8;
      cVar3 = (char)uVar8 + '\x03';
      *(undefined1 *)(iVar6 + 9) = 0;
      *(undefined1 *)(uVar8 + iVar6 + 0xb) = 0;
      *(undefined2 *)(param_1 + 4) = 0;
    }
    *(undefined1 *)(iVar6 + 4) = 5;
    *(undefined1 *)(iVar6 + 5) = uVar2;
    *(undefined1 *)(iVar6 + 7) = 0;
    *(char *)(iVar6 + 8) = cVar3;
    *(char *)(iVar6 + 6) = (char)param_2;
    halt_baddata();
  }
  goto LAB_00c1834c;
}



//#### FUNC 00c18bc8 size=196 instr=76 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c18bc8(int param_1,undefined4 param_2,uint param_3,int param_4)

{
  short *psVar1;
  int iVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  
  psVar1 = _DAT_00c18c8c;
  sVar3 = *(short *)(param_1 + 4);
  _DAT_00c18c8c[1] = sVar3;
  iVar2 = _DAT_00c18c90;
  if (sVar3 == 0) {
    if (*(int *)(param_4 + 8) != 0) {
      uVar4 = FUN_00c18a14(param_4);
      *psVar1 = (short)uVar4;
      FUN_00c18044(0,0x36);
      FUN_00c18044(1,(uVar4 - 3 & 0xffff) >> 8);
      FUN_00c18044(2,uVar4 - 3 & 0xff);
      goto LAB_00c18c0c;
    }
    *psVar1 = 0;
    uVar4 = 0;
  }
  else {
    sVar3 = FUN_00c18a14(param_4);
    *psVar1 = sVar3;
    uVar4 = (uint)(ushort)(sVar3 - psVar1[1]);
LAB_00c18c0c:
    if (param_3 < uVar4) {
      *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + (short)param_3;
      iVar5 = iVar2 + param_3;
      *(char *)(iVar2 + 9) = (char)(param_3 >> 8);
      *(char *)(iVar2 + 10) = (char)param_3;
      *(undefined1 *)(iVar5 + 0xb) = 2;
      *(char *)(iVar5 + 0xc) = (char)((ushort)*(undefined2 *)(param_1 + 4) >> 8);
      param_3 = param_3 + 5;
      *(char *)(iVar5 + 0xd) = (char)*(undefined2 *)(param_1 + 4);
      goto SUB_008073b8;
    }
  }
  *(char *)(iVar2 + 10) = (char)uVar4;
  param_3 = uVar4 + 3;
  *(char *)(iVar2 + 9) = (char)(uVar4 >> 8);
  *(undefined1 *)(uVar4 + iVar2 + 0xb) = 0;
  *(undefined2 *)(param_1 + 4) = 0;
SUB_008073b8:
  *(undefined1 *)(iVar2 + 4) = 7;
  *(char *)(iVar2 + 5) = (char)((uint)param_2 >> 8);
  *(char *)(iVar2 + 8) = (char)(param_3 & 0xffff);
  *(char *)(iVar2 + 6) = (char)param_2;
  *(char *)(iVar2 + 7) = (char)((param_3 & 0xffff) >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c18c94 size=500 instr=196 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c18c94(int param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  char *pcVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  undefined2 auStack_40 [2];
  int iStack_3c;
  undefined2 uStack_38;
  undefined2 uStack_36;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  
  uVar1 = *(undefined1 *)(param_4 + 3);
  uVar2 = *(undefined1 *)(param_4 + 4);
  func_0x00068c24(auStack_40,0,0x18);
  if (param_1 == 6) {
    uVar4 = FUN_00c187ac(param_4 + 5);
    pcVar7 = _DAT_00c18e90;
    iVar3 = _DAT_00c18e88;
    uVar11 = (uint)uVar4;
    if (uVar11 == 0) {
      return 3;
    }
    if (0xc < uVar11) {
      return 6;
    }
    uVar10 = 0;
    uVar9 = 5;
    do {
      iVar5 = FUN_00c18564(param_4 + uVar9);
      if (iVar5 < 0) {
        return 3;
      }
      uVar9 = uVar9 + iVar5 & 0xffff;
      if (*pcVar7 == '\x03') {
        if (iVar5 == 5) {
LAB_00c18d04:
          iVar5 = 0;
        }
        else {
          if (iVar5 != 0x11) {
            if (iVar5 != 3) {
              return 3;
            }
            goto LAB_00c18d04;
          }
          iVar5 = 0xc;
        }
        *(ushort *)(iVar3 + uVar10 * 2) =
             CONCAT11(*(undefined1 *)(param_4 + (uVar9 - (iVar5 + 2))),
                      *(undefined1 *)(param_4 + (uVar9 - (iVar5 + 1))));
        uVar10 = uVar10 + 1 & 0xffff;
      }
    } while (uVar10 != uVar11);
    auStack_40[0] = (undefined2)uVar10;
    uVar4 = CONCAT11(*(undefined1 *)(param_4 + uVar9),*(undefined1 *)(param_4 + uVar9 + 1));
    if (0x7f < uVar4) {
      uVar4 = 0x80;
    }
    uVar11 = uVar9 + 2 & 0xffff;
    uVar9 = 0;
  }
  else if (param_1 == 4) {
    uVar11 = *(uint *)(param_4 + 5);
    uVar4 = CONCAT11(*(undefined1 *)(param_4 + 9),*(undefined1 *)(param_4 + 10));
    uVar9 = uVar11 << 0x18 | (uVar11 >> 8 & 0xff) << 0x10 | (uVar11 >> 0x10 & 0xff) << 8 |
            uVar11 >> 0x18;
    if (uVar4 == 0) {
      return 3;
    }
    if (0x7f < uVar4) {
      uVar4 = 0x80;
    }
    uVar11 = 0xb;
  }
  else {
    uVar9 = 0;
    uVar11 = 5;
    uVar4 = 0;
  }
  uVar10 = FUN_00c18730(param_4 + uVar11);
  iVar3 = _DAT_00c18e8c;
  if (uVar10 == 0) {
    return 3;
  }
  uVar8 = uVar10 & 0xff;
  uVar6 = (uVar10 & 0xffffff) >> 8;
  uStack_38 = (undefined2)uVar8;
  uStack_36 = (undefined2)((uVar10 & 0xffffff) >> 8);
  if ((0xc < uVar8) || (0xc < uVar6)) {
    return 6;
  }
  uVar12 = 0;
  uVar10 = 0;
  while (pcVar7 = (char *)(param_4 + uVar11), (uVar6 + uVar8 & 0xffff) != uVar10 + uVar12) {
    iVar5 = FUN_00c18564();
    if (iVar5 < 0) {
      return 3;
    }
    uVar11 = uVar11 + iVar5 & 0xffff;
    if (*_DAT_00c18e90 == '\x01') {
      iVar13 = param_4 + uVar11;
      if (iVar5 == 3) {
        *(ushort *)(_DAT_00c18e94 + uVar10 * 2) =
             CONCAT11(*(undefined1 *)(iVar13 + -2),*(undefined1 *)(iVar13 + -1));
        uVar10 = uVar10 + 1 & 0xffff;
      }
      else if (iVar5 == 5) {
        *(ushort *)(_DAT_00c18e98 + uVar12 * 2) =
             CONCAT11(*(undefined1 *)(iVar13 + -4),*(undefined1 *)(iVar13 + -3));
        *(ushort *)(iVar3 + uVar12 * 2) =
             CONCAT11(*(undefined1 *)(iVar13 + -2),*(undefined1 *)(iVar13 + -1));
        uVar12 = uVar12 + 1 & 0xffff;
      }
    }
  }
  if (*pcVar7 == '\0') {
    if (uVar11 - 4 != (uint)CONCAT11(uVar1,uVar2)) {
      return 3;
    }
    *(undefined2 *)(param_2 + 4) = 0;
  }
  else if (*(short *)(param_2 + 4) != CONCAT11(pcVar7[1],pcVar7[2])) {
    return 5;
  }
  iStack_3c = _DAT_00c18e88;
  iStack_34 = _DAT_00c18e94;
  iStack_30 = _DAT_00c18e98;
  iStack_2c = _DAT_00c18e8c;
  if (param_1 == 4) {
    FUN_00c18ab0(param_2,param_3,uVar4,auStack_40,uVar9);
  }
  else {
    FUN_00c18bc8(param_2,param_3,uVar4,auStack_40);
  }
  return 0;
}



//#### FUNC 00c1a010 size=94 instr=35 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1a010(undefined4 param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = func_0x00807090();
  if (iVar1 != 0) {
    if ((param_2 == 0) || (*(byte *)(iVar1 + 0x4f) != param_2)) {
      if (*(byte *)(iVar1 + 0x66) == param_2) {
        FUN_00c1a1bc(iVar1 + 100,param_3,*(undefined1 *)(_DAT_00c1a070 + 1));
      }
    }
    else {
      FUN_00c1b35c(iVar1 + 0x48,param_3);
      if (*(byte *)(iVar1 + 0x55) - 2 < 2) {
        FUN_00c1aa84(iVar1 + 0x48);
      }
      else {
        *(byte *)(iVar1 + 0x57) = *(byte *)(iVar1 + 0x57) & 0xfb;
      }
    }
  }
  return 0;
}



//#### FUNC 00c1a074 size=88 instr=36 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1a074(undefined4 param_1,undefined4 param_2,undefined4 *param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar7;
  undefined4 *puVar6;
  undefined4 *puVar8;
  
  uVar4 = param_2;
  puVar8 = param_3;
  iVar1 = FUN_00c1c140();
  if (iVar1 == 0) {
    uVar4 = 0xff;
  }
  else {
    uVar2 = FUN_00c1c000(iVar1,param_2);
    puVar5 = _DAT_00c1a0cc;
    puVar6 = param_3;
    do {
      puVar7 = puVar6 + 1;
      *puVar5 = *puVar6;
      puVar5 = puVar5 + 1;
      puVar6 = puVar7;
    } while (puVar7 != param_3 + 4);
    puVar3 = _DAT_00c1a0d0;
    for (puVar5 = param_3; param_4 != ((int)puVar5 - (int)param_3 & 0xffU);
        puVar5 = (undefined4 *)((int)puVar5 + 1)) {
      puVar3 = puVar3 + 1;
      *puVar3 = *(undefined1 *)puVar5;
    }
    uVar4 = FUN_00c1caf8(iVar1,param_2,uVar2,param_4,_DAT_00c1a0d4,uVar4,puVar8);
  }
  return uVar4;
}



//#### FUNC 00c1a0d8 size=24 instr=11 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a0d8(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00c1a0f0;
  iVar2 = FUN_00c1a010(*(undefined2 *)(_DAT_00c1a0f0 + 4),_DAT_00c1a0f0[2],
                       *(undefined4 *)(_DAT_00c1a0f0 + 8));
  if (iVar2 == 0) {
    *(undefined2 *)(puVar1 + 4) = 0;
    puVar1[2] = 0;
    *puVar1 = 0;
  }
  return;
}



//#### FUNC 00c1a11c size=14 instr=7 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a11c(int param_1)

{
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined1 *)(param_1 + 2) = 0;
  *(undefined1 *)(_DAT_00c1a12c + 1) = 1;
  return;
}



//#### FUNC 00c1a1b8 size=2 instr=1 vfp=0 callers=4

void FUN_00c1a1b8(void)

{
  return;
}



//#### FUNC 00c1a1bc size=14 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a1bc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if ((code *)*_DAT_00c1a1cc == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c1a1c6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*_DAT_00c1a1cc)(param_2,param_3);
  return;
}



//#### FUNC 00c1a1d0 size=84 instr=37 vfp=0 callers=0

undefined4 FUN_00c1a1d0(byte *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  param_1[8] = 0;
  *param_1 = *param_1 & 0xf7;
  iVar1 = FUN_00c18098();
  uVar2 = 0;
  if (iVar1 != 0) {
    puVar3 = *(undefined4 **)(param_1 + 0x14);
    *(int *)(param_1 + 0x18) = iVar1;
    *(undefined4 *)(iVar1 + 6) = *puVar3;
    *(undefined2 *)(iVar1 + 10) = *(undefined2 *)(puVar3 + 1);
    *(undefined1 *)(iVar1 + 0xe) = 0;
    uVar4 = (uint)*(ushort *)(param_1 + 0x12);
    if ((int)(uVar4 << 0x13) < 0) {
      *(undefined1 *)(iVar1 + 0xe) = 2;
      param_1[3] = 0;
    }
    if ((int)(uVar4 << 0x12) < 0) {
      *(byte *)(iVar1 + 0xe) = *(byte *)(iVar1 + 0xe) | 9;
      param_1[2] = 0;
      param_1[5] = 0;
    }
    if ((int)(uVar4 << 0x11) < 0) {
      *(byte *)(iVar1 + 0xe) = *(byte *)(iVar1 + 0xe) | 0x10;
    }
    uVar2 = 1;
  }
  return uVar2;
}



//#### FUNC 00c1a224 size=16 instr=7 vfp=0 callers=1

void FUN_00c1a224(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_1 + 8);
  iVar1 = func_0x00068c24(param_1,0,0x10);
  *(undefined4 *)(iVar1 + 8) = uVar2;
  return;
}



//#### FUNC 00c1a234 size=16 instr=7 vfp=0 callers=1

void FUN_00c1a234(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_1 + 0x14);
  iVar1 = func_0x00068c24(param_1,0,0x1c);
  *(undefined4 *)(iVar1 + 0x14) = uVar2;
  return;
}



//#### FUNC 00c1a244 size=114 instr=46 vfp=0 callers=0

undefined4 FUN_00c1a244(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  
  bVar1 = param_1[3];
  bVar2 = param_1[5];
  param_1[8] = 0;
  *param_1 = *param_1 & 0xf7;
  iVar4 = FUN_00c1c218(*(undefined4 *)(param_1 + 0x14));
  if (((iVar4 == 0) && (bVar1 != 0 || bVar2 != 0)) && (iVar4 = FUN_00c1c1dc(), iVar4 != 0)) {
    puVar6 = *(undefined4 **)(param_1 + 0x14);
    *(int *)(param_1 + 0x18) = iVar4;
    *(undefined4 *)(iVar4 + 4) = *puVar6;
    *(undefined2 *)(iVar4 + 8) = *(undefined2 *)(puVar6 + 1);
    uVar3 = *(ushort *)(param_1 + 0x12);
    if ((uVar3 & 0x18) != 0) {
      *(byte *)(iVar4 + 0x4e) = param_1[3];
    }
    if ((int)((uint)uVar3 << 0x1a) < 0) {
      *(byte *)(iVar4 + 0x66) = param_1[5];
    }
    *(bool *)(iVar4 + 0x4c) = *(char *)(iVar4 + 0x4e) != '\0';
    *(bool *)(iVar4 + 100) = *(char *)(iVar4 + 0x66) != '\0';
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  return uVar5;
}



//#### FUNC 00c1a2b6 size=22 instr=10 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a2b6(void)

{
  int iVar1;
  undefined4 in_r3;
  
  iVar1 = func_0x00068c24(_DAT_00c1a2cc,0,0x34,_DAT_00c1a2cc,in_r3);
  *(int *)(iVar1 + 0x1c) = iVar1;
  *(int *)(iVar1 + 0x2c) = iVar1;
  return;
}



//#### FUNC 00c1a2d0 size=30 instr=12 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a2d0(void)

{
  int iVar1;
  
  iVar1 = func_0x008071a4();
  if (iVar1 != 0) {
    FUN_00c1a234();
    FUN_00c1a224(*(int *)(iVar1 + 0x14) + 0x24);
    *(undefined1 *)(_DAT_00c1a2f0 + 1) = 1;
  }
  return;
}



//#### FUNC 00c1a2f4 size=172 instr=76 vfp=0 callers=2

undefined4 FUN_00c1a2f4(undefined4 *param_1,ushort param_2,byte param_3,uint param_4)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  undefined4 *puVar6;
  
  param_2 = *DAT_00c1a3a0 & param_2;
  if ((param_2 != 0) && (iVar4 = func_0x00807f10(param_1,0,6,DAT_00c1a3a0,param_4), iVar4 != 0)) {
    pbVar5 = (byte *)func_0x008071a4(param_1);
    iVar3 = DAT_00c1a3ac;
    iVar4 = DAT_00c1a3a4;
    if (pbVar5 == (byte *)0x0) {
      if ((-1 < (int)((uint)*(byte *)(DAT_00c1a3ac + 8) << 0x1b)) &&
         (*(char *)(DAT_00c1a3ac + 0x24) == '\0')) {
        puVar6 = *(undefined4 **)(DAT_00c1a3ac + 0x1c);
        *puVar6 = *param_1;
        *(undefined2 *)(puVar6 + 1) = *(undefined2 *)(param_1 + 1);
        bVar1 = *(byte *)(iVar3 + 8);
        *DAT_00c1a3a8 = iVar3 + 8;
        iVar4 = DAT_00c1a3a4;
        *(ushort *)(iVar3 + 0x18) = param_2;
        *(undefined1 *)(iVar4 + 1) = 1;
        *(undefined2 *)(iVar3 + 0x1a) = 0;
        *(byte *)(iVar3 + 0xf) = param_3;
        *(byte *)(iVar3 + 8) = bVar1 & 0xde | 0x12 | (byte)((param_4 & 1) << 5);
        return 1;
      }
    }
    else if ((*(short *)(*(int *)(pbVar5 + 0x14) + 0x28) == 0) ||
            ((param_2 & *(ushort *)(*(int *)(pbVar5 + 0x14) + 0x26)) == 0)) {
      if (*(short *)(pbVar5 + 0x12) == 0) {
        *(ushort *)(pbVar5 + 0x10) = param_2;
        *pbVar5 = *pbVar5 | 0x12;
        piVar2 = DAT_00c1a3a8;
        pbVar5[0x12] = 0;
        pbVar5[0x13] = 0;
        *piVar2 = (int)pbVar5;
        *(undefined1 *)(iVar4 + 1) = 1;
        pbVar5[7] = param_3;
        *pbVar5 = *pbVar5 & 0xde | (byte)((param_4 & 1) << 5);
      }
      else {
        pbVar5[7] = param_3;
        *(ushort *)(pbVar5 + 0x10) = param_2 | *(ushort *)(pbVar5 + 0x10);
        pbVar5[9] = param_3;
      }
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c1a3b0 size=54 instr=23 vfp=0 callers=0

undefined4 FUN_00c1a3b0(byte *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  param_1[8] = 0;
  *param_1 = *param_1 & 0xf7;
  iVar1 = FUN_00c175f4(*(undefined4 *)(param_1 + 0x14));
  if ((iVar1 == 0) && (iVar1 = FUN_00c17614(), iVar1 != 0)) {
    puVar3 = *(undefined4 **)(param_1 + 0x14);
    *(int *)(param_1 + 0x18) = iVar1;
    *(undefined4 *)(iVar1 + 2) = *puVar3;
    *(undefined2 *)(iVar1 + 6) = *(undefined2 *)(puVar3 + 1);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c1a3e6 size=48 instr=20 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1a3e6(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  
  iVar3 = func_0x008071a4();
  iVar4 = iVar3;
  if ((iVar3 != 0) && (*(short *)(iVar3 + 0x12) != 0)) {
    iVar4 = func_0x0000a38c();
    *(int *)(iVar3 + 0xc) = iVar4;
    if ((param_2 != 0) &&
       (uVar1 = *(ushort *)(*(int *)(iVar3 + 0x14) + 0x28), (uVar1 & *(ushort *)(iVar3 + 0x12)) != 0
       )) {
      iVar3 = func_0x008079fc(param_2,1,uVar1,param_4,unaff_r4,unaff_r5);
      puVar2 = _DAT_00c14c58;
      iVar4 = 0;
      if (iVar3 != 0) {
        *_DAT_00c14c58 = 0;
        *(undefined2 *)(puVar2 + 1) = 0;
        iVar4 = func_0x00068caa(iVar3 + 2,puVar2,6);
        if (iVar4 == 0) {
          iVar4 = 1;
        }
        else {
          *(char *)puVar2 = (char)param_2;
          *(char *)((int)puVar2 + 1) = (char)((uint)param_2 >> 8);
          *(undefined1 *)((int)puVar2 + 2) = 0x13;
          iVar3 = func_0x0080846a(0x406,3,puVar2);
          iVar4 = 0;
          if (iVar3 != 0) {
            iVar4 = 1;
          }
        }
      }
      return iVar4;
    }
  }
  return iVar4;
}



//#### FUNC 00c1a416 size=44 instr=18 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1a416(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = _DAT_00c1a444;
  uVar3 = (uint)*(byte *)(_DAT_00c1a444 + 8) << 0x1b;
  if (((((int)uVar3 < 0) || (uVar3 = (uint)*(byte *)(_DAT_00c1a444 + 0x24), uVar3 != 0)) &&
      (iVar2 = func_0x008079c0(_DAT_00c1a444,1,param_3,uVar3,param_4), iVar2 == 0)) &&
     (param_1 == 0)) {
    *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xfb | 1;
  }
  return;
}



//#### FUNC 00c1a448 size=22 instr=9 vfp=0 callers=1

bool FUN_00c1a448(undefined4 param_1,byte param_2)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)func_0x008071a4();
  if (pbVar1 != (byte *)0x0) {
    *pbVar1 = *pbVar1 & 0xfb | (param_2 & 1) << 2;
  }
  return pbVar1 != (byte *)0x0;
}



//#### FUNC 00c1a45e size=26 instr=10 vfp=0 callers=0

void FUN_00c1a45e(void)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)func_0x008071a4();
  if ((pbVar1 != (byte *)0x0) && (*(short *)(pbVar1 + 0x12) != 0)) {
    *pbVar1 = *pbVar1 & 0xfb | 1;
  }
  return;
}



//#### FUNC 00c1a64e size=180 instr=76 vfp=0 callers=2

void FUN_00c1a64e(undefined1 *param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined2 *puVar3;
  ushort uVar4;
  
  uVar4 = *(ushort *)(param_1 + 2) & ~*(ushort *)(param_1 + 4);
  *param_1 = 2;
  *(ushort *)(param_1 + 2) = uVar4;
  if ((uVar4 & *(ushort *)(*(int *)(param_1 + 8) + 0x1a)) != 0) {
    *(ushort *)(param_1 + 4) = *(ushort *)(*(int *)(param_1 + 8) + 0x1a);
    return;
  }
  if ((uVar4 & 0x38) != 0) {
    *(ushort *)(param_1 + 4) = uVar4 & 0x38;
    iVar2 = FUN_00c1c25a();
    *(int *)(param_1 + 0xc) = iVar2;
    if (iVar2 != 0) goto LAB_00c1a67c;
    param_3 = (uint)*(ushort *)(param_1 + 4);
    *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & ~*(ushort *)(param_1 + 4);
  }
  if ((*(ushort *)(param_1 + 2) & 0x7000) != 0) {
    *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 2) & 0x7000;
    iVar2 = FUN_00c180c8(*(undefined4 *)(param_1 + 8));
    *(int *)(param_1 + 0xc) = iVar2;
    if (iVar2 != 0) goto LAB_00c1a67c;
    param_3 = (uint)*(ushort *)(param_1 + 4);
    *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & ~*(ushort *)(param_1 + 4);
  }
  if ((*(ushort *)(param_1 + 2) & 7) != 0) {
    *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 2) & 7;
    iVar2 = FUN_00c1623c(*(undefined4 *)(param_1 + 8));
    *(int *)(param_1 + 0xc) = iVar2;
    if (iVar2 != 0) goto LAB_00c1a67c;
    param_3 = (uint)*(ushort *)(param_1 + 4);
    *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & ~*(ushort *)(param_1 + 4);
  }
  *(undefined2 *)(param_1 + 4) = 0;
  if ((((*(short *)(*(int *)(param_1 + 8) + 0x1a) != 0) ||
       (puVar3 = (undefined2 *)func_0x008079c0(*(int *)(param_1 + 8),1,param_3,0,param_4),
       puVar3 == (undefined2 *)0x0)) || (iVar2 = FUN_00c1d90c(*puVar3), iVar2 == 0)) ||
     (iVar2 = FUN_00c14c14(*puVar3,0x13), iVar2 == 0)) {
    *param_1 = 0;
    return;
  }
  *(undefined2 **)(param_1 + 0xc) = puVar3;
  *param_1 = 1;
LAB_00c1a67c:
  uVar1 = func_0x0000a38c();
  param_1[1] = uVar1;
  return;
}



//#### FUNC 00c1a9d0 size=36 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1a9d0(int param_1,uint param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  uint uVar6;
  undefined4 *puVar7;
  char *pcVar8;
  uint uVar9;
  char *pcVar10;
  
  pcVar2 = _DAT_00c1a9f4;
  cVar1 = (char)(param_2 / 10);
  _DAT_00c1a9f4[7] = cVar1 + '0';
  pcVar2[8] = (char)param_2 + cVar1 * -10 + '0';
  uVar6 = (uint)*(byte *)(param_1 + 7);
  uVar9 = uVar6;
  pcVar10 = pcVar2;
  iVar3 = FUN_00c1c140();
  if (iVar3 == 0) {
    uVar4 = 0xff;
  }
  else {
    uVar4 = FUN_00c1c000(iVar3,uVar6);
    puVar7 = _DAT_00c1c074;
    pcVar5 = pcVar2;
    do {
      pcVar8 = pcVar5 + 4;
      *puVar7 = *(undefined4 *)pcVar5;
      puVar7 = puVar7 + 1;
      pcVar5 = pcVar8;
    } while (pcVar8 != pcVar2 + 0x10);
    pcVar5 = _DAT_00c1c078;
    pcVar8 = pcVar2;
    while( true ) {
      if (*pcVar8 == '\0') break;
      pcVar5 = pcVar5 + 1;
      *pcVar5 = *pcVar8;
      pcVar8 = pcVar8 + 1;
    }
    uVar4 = FUN_00c1caf8(iVar3,uVar6,uVar4,(int)pcVar8 - (int)pcVar2 & 0xff,_DAT_00c1c07c,uVar9,
                         pcVar10);
  }
  return uVar4;
}



//#### FUNC 00c1aa06 size=120 instr=53 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1aa06(int *param_1,undefined1 param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  iVar1 = _DAT_00c1aa80;
  uVar4 = *(byte *)(param_1 + 5) - 1;
  uVar3 = uVar4 & 0xff;
  if (uVar3 < 0xc) {
    uVar4 = _DAT_00c1aa80 + uVar4 * 2;
    param_2 = 0x30;
  }
  if (uVar3 < 0xc) {
    *(undefined1 *)(uVar4 + 7) = param_2;
  }
  if (uVar3 < 0xc) {
    uVar4 = (uint)*(byte *)(param_1 + 5);
  }
  uVar2 = *(byte *)((int)param_1 + 0x15) - 1;
  if (0xb < uVar3) {
    uVar4 = 0;
  }
  if ((uVar2 & 0xff) < 0xc) {
    *(undefined1 *)(iVar1 + uVar2 * 2 + 7) = 0x30;
    if (uVar4 < *(byte *)((int)param_1 + 0x15)) {
      uVar4 = (uint)*(byte *)((int)param_1 + 0x15);
    }
  }
  uVar3 = *(byte *)((int)param_1 + 0x16) - 1;
  if ((uVar3 & 0xff) < 0xc) {
    *(undefined1 *)(iVar1 + uVar3 * 2 + 7) = 0x30;
    if (uVar4 < *(byte *)((int)param_1 + 0x16)) {
      uVar4 = (uint)*(byte *)((int)param_1 + 0x16);
    }
  }
  *(undefined1 *)(iVar1 + (uVar4 + 3) * 2) = 0xd;
  *(undefined1 *)(iVar1 + (uVar4 + 3) * 2 + 1) = 0;
  if (uVar4 != 0) {
    func_0x00c1c020(*(undefined2 *)(*param_1 + 0xe),*(undefined1 *)((int)param_1 + 7),_DAT_00c1aa80)
    ;
  }
  return uVar4 != 0;
}



//#### FUNC 00c1aa84 size=34 instr=15 vfp=0 callers=1

void FUN_00c1aa84(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0xf);
  if (*(byte *)(param_1 + 0xd) - 2 < 2) {
    if ((int)((uint)bVar1 << 0x1d) < 0) {
      return;
    }
    if (*(char *)(param_1 + 5) != '\x01') {
      return;
    }
    bVar1 = bVar1 | 4;
  }
  else {
    bVar1 = bVar1 & 0xfb;
  }
  *(byte *)(param_1 + 0xf) = bVar1;
  return;
}



//#### FUNC 00c1aaa6 size=18 instr=8 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c1aaa6(int *param_1)

{
  int iVar1;
  undefined1 uVar2;
  
  switch(*(undefined1 *)((int)param_1 + 5)) {
  case 0x82:
    if (-1 < (int)((uint)*(byte *)(param_1 + 2) << 0x1b)) goto code_r0x00c1aaec;
    uVar2 = 0xe;
    break;
  case 0x83:
    uVar2 = 4;
    break;
  case 0x84:
    iVar1 = func_0x008079fc(*(undefined2 *)(*param_1 + 2),1);
    if ((iVar1 != 0) && ((*(short *)(iVar1 + 0x10) == 0x5ac || (*(short *)(iVar1 + 0x10) == 0x4c))))
    {
      *(byte *)(param_1 + 2) = *(byte *)(param_1 + 2) | 4;
    }
    uVar2 = 5;
    break;
  case 0x85:
    if (-1 < (int)((uint)*(byte *)(param_1 + 2) << 0x1e)) goto code_r0x00c1aaf8;
    uVar2 = 6;
    break;
  case 0x86:
    uVar2 = 7;
    break;
  case 0x87:
code_r0x00c1aaf8:
    uVar2 = 8;
    break;
  case 0x88:
    uVar2 = 9;
    break;
  case 0x89:
    if (-1 < (int)((uint)*(byte *)(iRam00c1ab6c + 8) << 0x1f)) goto code_r0x00c1ab5e;
    uVar2 = 10;
    break;
  case 0x8a:
code_r0x00c1ab5e:
    uVar2 = 0xb;
    break;
  case 0x8b:
    uVar2 = 0xc;
    break;
  case 0x8c:
    uVar2 = 0xd;
    break;
  case 0x8d:
    *(undefined1 *)(iRam00c1ab70 + 1) = 1;
    *(undefined1 *)((int)param_1 + 5) = 1;
    iVar1 = func_0x008079fc(*(undefined2 *)(*param_1 + 2));
    if ((iVar1 != 0) && ((*(short *)(iVar1 + 0x10) == 0x5ac || (*(short *)(iVar1 + 0x10) == 0x4c))))
    {
      *(byte *)(param_1 + 2) = *(byte *)(param_1 + 2) | 4;
    }
    if ((int)((uint)*(byte *)(param_1 + 2) << 0x1f) < 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    return;
  case 0x8e:
code_r0x00c1aaec:
    uVar2 = 3;
    break;
  case 0x8f:
  case 0x91:
    uVar2 = 1;
    break;
  default:
    goto LAB_00c1aad2;
  }
  *(undefined1 *)((int)param_1 + 5) = uVar2;
LAB_00c1aad2:
  return;
}



//#### FUNC 00c1ad18 size=380 instr=153 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1ad18(int param_1,int param_2,uint param_3,uint param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  
  cVar6 = '\0';
  cVar5 = '\0';
  uVar9 = 6;
  uVar10 = param_4;
  do {
    if (param_3 <= uVar9) {
      return;
    }
    iVar2 = func_0x00068caa(param_2 + uVar9,_DAT_00c1ae94,2,param_4,uVar10);
    if (iVar2 == 0) {
      uVar8 = uVar9 + 2 & 0xff;
      cVar5 = cVar5 + '\x01';
      if (param_3 <= uVar8) {
        return;
      }
      iVar7 = param_2 + uVar8;
      iVar2 = func_0x00068caa(iVar7,_DAT_00c1ae98,10);
      if (iVar2 == 0) {
        uVar9 = uVar9 + 0xc & 0xff;
        if (param_3 <= uVar9) {
          return;
        }
        *(char *)(param_1 + 0x11) = cVar5;
      }
      else {
        iVar2 = func_0x00068caa(iVar7,_DAT_00c1ae9c,5);
        if (iVar2 == 0) {
          uVar9 = uVar9 + 7 & 0xff;
          if (param_3 <= uVar9) {
            return;
          }
          *(char *)(param_1 + 0x12) = cVar5;
        }
        else {
          iVar2 = func_0x00068caa(iVar7,_DAT_00c1aea0,9);
          if (iVar2 == 0) {
            uVar9 = uVar9 + 0xb & 0xff;
            if (param_3 <= uVar9) {
              return;
            }
            *(char *)(param_1 + 0x10) = cVar5;
          }
          else {
            iVar2 = func_0x00068caa(iVar7,_DAT_00c1aea4,7);
            if (iVar2 == 0) {
              uVar9 = uVar9 + 9 & 0xff;
              if (param_3 <= uVar9) {
                return;
              }
              *(char *)(param_1 + 0x15) = cVar5;
            }
            else {
              iVar2 = func_0x00068caa(iVar7,_DAT_00c1aea8,8);
              if (iVar2 == 0) {
                uVar9 = uVar9 + 10 & 0xff;
                if (param_3 <= uVar9) {
                  return;
                }
                *(char *)(param_1 + 0x16) = cVar5;
              }
              else {
                iVar2 = func_0x00068caa(iVar7,_DAT_00c1aeac,8);
                if (iVar2 == 0) {
                  uVar9 = uVar9 + 10 & 0xff;
                  if (param_3 <= uVar9) {
                    return;
                  }
                  *(char *)(param_1 + 0x14) = cVar5;
                }
                else {
                  uVar9 = uVar8;
                }
              }
            }
          }
        }
      }
    }
    else {
      uVar4 = (uint)*(byte *)(param_2 + uVar9);
      uVar8 = uVar4 - 0x30 & 0xff;
      if (uVar8 < 10) {
        uVar9 = uVar9 + 1 & 0xff;
        cVar1 = *(char *)(param_2 + uVar9);
        if (((cVar1 == ',') || (cVar1 == '\n')) ||
           ((cVar1 == '\r' && (*(char *)(param_2 + uVar9 + 1) == '\n')))) {
          if (param_3 < uVar9) {
            return;
          }
          cVar6 = cVar6 + '\x01';
          if (*(char *)(param_1 + 0x11) == cVar6) {
            *(char *)(param_1 + 0xd) = (char)(uVar4 - 0x30);
            if (uVar8 == 1) {
              uVar3 = _DAT_00c1aeb0;
            }
            else {
              if (1 < uVar4 - 0x32) goto LAB_00c1ae7c;
              uVar3 = _DAT_00c1aeb4;
            }
LAB_00c1ae50:
            func_0x0080708c(uVar3);
          }
          else {
            if (((*(char *)(param_1 + 0x14) == cVar6) || (*(char *)(param_1 + 0x15) == cVar6)) ||
               (*(char *)(param_1 + 0x12) != cVar6)) goto LAB_00c1ad70;
            if (uVar4 == 0x30) {
              *(undefined1 *)(param_1 + 0xb) = 0;
            }
            else if (uVar4 == 0x31) {
              *(undefined1 *)(param_1 + 0xb) = 1;
              uVar3 = _DAT_00c1aebc;
              goto LAB_00c1ae50;
            }
          }
LAB_00c1ae7c:
          *(undefined1 *)(_DAT_00c1aeb8 + 1) = 1;
        }
      }
    }
LAB_00c1ad70:
    param_4 = uVar9 + 1;
    uVar9 = param_4 & 0xff;
  } while( true );
}



//#### FUNC 00c1af34 size=34 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1af34(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_00c1af5c;
  *_DAT_00c1af58 = 0;
  if (*_DAT_00c1af60 == '\0') {
    *(bool *)_DAT_00c1af64 = *pcVar1 == '\0';
  }
  *(undefined1 *)(_DAT_00c1af68 + 1) = 1;
  return;
}



//#### FUNC 00c1af7c size=26 instr=10 vfp=0 callers=1

void FUN_00c1af7c(int param_1)

{
  if ((*(byte *)(param_1 + 0xf) & 3) == 2) {
    param_1 = FUN_00c1af34();
  }
  *(byte *)(param_1 + 0xf) = *(byte *)(param_1 + 0xf) & 0xfc;
  return;
}



//#### FUNC 00c1af96 size=24 instr=10 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1af96(int param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = _DAT_00c1afb0;
  *(char *)(_DAT_00c1afb0 + 0x13) = param_2 + '0';
  piVar2 = (int *)(param_1 * 0x6c + 0x48 + _DAT_00c1afb4);
  iVar3 = *piVar2;
  iVar1 = func_0x00c1c020(*(undefined2 *)(iVar3 + 0xe),*(undefined1 *)((int)piVar2 + 7),iVar1,iVar3,
                          _DAT_00c1afb4);
  return iVar1 == 0;
}



//#### FUNC 00c1afb8 size=62 instr=25 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1afb8(uint param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  
  puVar2 = _DAT_00c1affc;
  iVar1 = _DAT_00c1aff8;
  if (*(char *)(_DAT_00c1aff8 + 0x4d) == '\x01') {
    if (((int)((uint)*(byte *)(_DAT_00c1aff8 + 0x50) << 0x1f) < 0) &&
       (*(byte *)(_DAT_00c1aff8 + 0x51) != param_1)) {
      *_DAT_00c1affc = 1;
      iVar3 = FUN_00c1af96(0,param_1);
      if (iVar3 != 0) {
        *(char *)(iVar1 + 0x51) = (char)param_1;
      }
      *puVar2 = 0;
    }
  }
  else {
    *(undefined1 *)(_DAT_00c1aff8 + 0x51) = 0xff;
  }
  return;
}



//#### FUNC 00c1b000 size=28 instr=14 vfp=0 callers=1

undefined4 FUN_00c1b000(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if (*(byte *)(param_1 + 0xb) != 1) {
    if (*(char *)(param_1 + 0xe) == '\0') {
      if (*(byte *)(param_1 + 0xb) - 4 < 2) {
        uVar1 = 0xff;
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  return uVar1;
}



//#### FUNC 00c1b174 size=162 instr=67 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c1b174(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  int *piVar5;
  undefined4 uVar6;
  int *piVar7;
  int iVar8;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  if ((*(char *)((int)_DAT_00c1b1a4 + 0x55) == '\0') &&
     (*(char *)((int)_DAT_00c1b1a4 + 0x52) == '\0')) {
    if (*(char *)((int)_DAT_00c1b1a4 + 0x56) == '\0') {
      if (*(char *)((int)_DAT_00c1b1a4 + 0x53) != '\x01') {
        return _DAT_00c1b1a4;
      }
      piVar5 = _DAT_00c1b1a4 + 0x12;
      if (*(char *)((int)_DAT_00c1b1a4 + 0x53) != '\x01') {
        return piVar5;
      }
      iVar3 = func_0x008079c0(*piVar5 + 4,0);
      iVar8 = *piVar5;
      if (iVar3 == 0) {
        puVar4 = (undefined2 *)func_0x008079c0(iVar8 + 4,1);
        puVar1 = _DAT_00c14dc4;
        piVar5 = (int *)0x0;
        if (puVar4 != (undefined2 *)0x0) {
          *_DAT_00c14dc4 = (char)*puVar4;
          puVar1[1] = (char)((ushort)*puVar4 >> 8);
          puVar1[2] = 0x40;
          puVar1[3] = 0x1f;
          puVar1[4] = 0;
          puVar1[5] = 0;
          puVar1[6] = 0x40;
          puVar1[7] = 0x1f;
          puVar1[8] = 0;
          puVar1[9] = 0;
          puVar1[0xd] = 0;
          puVar1[10] = 0xff;
          puVar1[0xb] = 0xff;
          puVar1[0xc] = 0x60;
          puVar1[0xe] = 0xff;
          puVar1[0xf] = 0x8f;
          puVar1[0x10] = 3;
          iVar3 = func_0x0080846a(0x428,0x11,puVar1,3,iVar8,unaff_lr);
          piVar5 = (int *)0x0;
          if (iVar3 != 0) {
            piVar5 = (int *)0x1;
          }
        }
        return piVar5;
      }
      puVar4 = (undefined2 *)func_0x008079c0(iVar8 + 4,0);
      puVar2 = _DAT_00c14e18;
      piVar5 = (int *)0x0;
      if (puVar4 != (undefined2 *)0x0) {
        *_DAT_00c14e18 = 0;
        *(undefined2 *)(puVar2 + 1) = 0;
        iVar3 = func_0x00068caa(puVar4 + 1,puVar2,6,0,iVar8,unaff_r4);
        if ((iVar3 == 0) || ((*(byte *)(puVar4 + 4) & 7) != 1)) {
          piVar5 = (int *)0x1;
        }
        else {
          *(char *)puVar2 = (char)*puVar4;
          *(char *)((int)puVar2 + 1) = (char)((ushort)*puVar4 >> 8);
          *(undefined1 *)((int)puVar2 + 2) = 0x13;
          iVar3 = func_0x0080846a(0x406,3,puVar2);
          piVar5 = (int *)0x0;
          if (iVar3 != 0) {
            piVar5 = (int *)0x1;
          }
        }
      }
      return piVar5;
    }
    if ((*(char *)((int)_DAT_00c1b1a4 + 0x4f) != *(char *)((int)_DAT_00c1b1a4 + 0x4e)) ||
       ((int *)(uint)*(byte *)((int)_DAT_00c1b1a4 + 0x56) == (int *)0x0)) {
      return _DAT_00c1b1a4 + 0x12;
    }
    piVar5 = _DAT_00c1b1a4 + 0x12;
    uVar6 = _DAT_00c1b080;
    piVar7 = (int *)(uint)*(byte *)((int)_DAT_00c1b1a4 + 0x56);
  }
  else {
    if (*(char *)((int)_DAT_00c1b1a8 + 7) != *(char *)((int)_DAT_00c1b1a8 + 6)) {
      return _DAT_00c1b1a8;
    }
    piVar5 = _DAT_00c1b1a8;
    piVar7 = _DAT_00c1b1a8;
    if (*(char *)((int)_DAT_00c1b1a8 + 10) == '\x01') {
      uVar6 = _DAT_00c1b0b4;
    }
    else {
      if (*(char *)((int)_DAT_00c1b1a8 + 0xd) == '\0') {
        if (*(char *)((int)_DAT_00c1b1a8 + 0xe) != '\0') {
          uVar6 = _DAT_00c1b0bc;
          goto FUN_00c1268c;
        }
        if (*(char *)((int)_DAT_00c1b1a8 + 0xb) == '\0') {
          return _DAT_00c1b1a8;
        }
      }
      uVar6 = _DAT_00c1b0b8;
    }
  }
FUN_00c1268c:
  iVar3 = func_0x00c1c020(*(undefined2 *)(*piVar5 + 0xe),*(undefined1 *)((int)piVar5 + 7),uVar6,
                          *piVar5,piVar7);
  return (int *)(uint)(iVar3 == 0);
}



//#### FUNC 00c1b1cc size=30 instr=11 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c1b1cc(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined2 *puVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  if (*(char *)((int)_DAT_00c1b1ec + 0x56) != '\0') {
    if ((*(char *)((int)_DAT_00c1b1ec + 0x4f) == *(char *)((int)_DAT_00c1b1ec + 0x4e)) &&
       (*(char *)((int)_DAT_00c1b1ec + 0x56) != '\0')) {
      iVar5 = _DAT_00c1b1ec[0x12];
      iVar5 = func_0x00c1c020(*(undefined2 *)(iVar5 + 0xe),
                              *(undefined1 *)((int)_DAT_00c1b1ec + 0x4f),_DAT_00c1b080,iVar5,
                              *(char *)((int)_DAT_00c1b1ec + 0x56));
      return (int *)(uint)(iVar5 == 0);
    }
    return _DAT_00c1b1ec + 0x12;
  }
  if (*(char *)((int)_DAT_00c1b1ec + 0x53) != '\x01') {
    return _DAT_00c1b1ec;
  }
  piVar4 = _DAT_00c1b1ec + 0x12;
  if (*(char *)((int)_DAT_00c1b1ec + 0x53) != '\x01') {
    return piVar4;
  }
  iVar5 = func_0x008079c0(*piVar4 + 4,0);
  iVar6 = *piVar4;
  if (iVar5 == 0) {
    puVar3 = (undefined2 *)func_0x008079c0(iVar6 + 4,1);
    puVar1 = _DAT_00c14dc4;
    piVar4 = (int *)0x0;
    if (puVar3 != (undefined2 *)0x0) {
      *_DAT_00c14dc4 = (char)*puVar3;
      puVar1[1] = (char)((ushort)*puVar3 >> 8);
      puVar1[2] = 0x40;
      puVar1[3] = 0x1f;
      puVar1[4] = 0;
      puVar1[5] = 0;
      puVar1[6] = 0x40;
      puVar1[7] = 0x1f;
      puVar1[8] = 0;
      puVar1[9] = 0;
      puVar1[0xd] = 0;
      puVar1[10] = 0xff;
      puVar1[0xb] = 0xff;
      puVar1[0xc] = 0x60;
      puVar1[0xe] = 0xff;
      puVar1[0xf] = 0x8f;
      puVar1[0x10] = 3;
      iVar5 = func_0x0080846a(0x428,0x11,puVar1,3,iVar6,unaff_lr);
      piVar4 = (int *)0x0;
      if (iVar5 != 0) {
        piVar4 = (int *)0x1;
      }
    }
    return piVar4;
  }
  puVar3 = (undefined2 *)func_0x008079c0(iVar6 + 4,0);
  puVar2 = _DAT_00c14e18;
  piVar4 = (int *)0x0;
  if (puVar3 != (undefined2 *)0x0) {
    *_DAT_00c14e18 = 0;
    *(undefined2 *)(puVar2 + 1) = 0;
    iVar5 = func_0x00068caa(puVar3 + 1,puVar2,6,0,iVar6,unaff_r4);
    if ((iVar5 == 0) || ((*(byte *)(puVar3 + 4) & 7) != 1)) {
      piVar4 = (int *)0x1;
    }
    else {
      *(char *)puVar2 = (char)*puVar3;
      *(char *)((int)puVar2 + 1) = (char)((ushort)*puVar3 >> 8);
      *(undefined1 *)((int)puVar2 + 2) = 0x13;
      iVar5 = func_0x0080846a(0x406,3,puVar2);
      piVar4 = (int *)0x0;
      if (iVar5 != 0) {
        piVar4 = (int *)0x1;
      }
    }
  }
  return piVar4;
}



//#### FUNC 00c1b228 size=34 instr=12 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1b228(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_00c1b24c;
  iVar2 = param_1 % 10 + 0x30;
  *(char *)(_DAT_00c1b24c + 7) = (char)(param_1 / 10) + '0';
  *(char *)(iVar1 + 8) = (char)iVar2;
  iVar1 = func_0x00c1c020(*(undefined2 *)(*_DAT_00c1b250 + 0xe),
                          *(undefined1 *)((int)_DAT_00c1b250 + 7),iVar1,*_DAT_00c1b250,iVar2);
  return iVar1 == 0;
}



//#### FUNC 00c1b254 size=32 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1b254(void)

{
  byte *pbVar1;
  uint uVar2;
  
  uVar2 = FUN_00c48544();
  pbVar1 = _DAT_00c1b278;
  if (*(char *)(_DAT_00c1b274 + 7) == '\x01') {
    if (*_DAT_00c1b278 != uVar2) {
      FUN_00c1b228();
      *pbVar1 = (byte)uVar2;
    }
  }
  return;
}



//#### FUNC 00c1b27c size=16 instr=8 vfp=0 callers=2

byte FUN_00c1b27c(int param_1)

{
  return *(byte *)(param_1 + 0xe) |
         *(byte *)(param_1 + 0xd) | *(byte *)(param_1 + 0xb) | *(byte *)(param_1 + 10);
}



//#### FUNC 00c1b28c size=192 instr=85 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c1b28c(void)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined1 uVar6;
  undefined4 in_r3;
  undefined4 unaff_lr;
  
  piVar4 = (int *)func_0x0080711a(_DAT_00c1b2ac);
  if ((-1 < (int)piVar4 << 0x1b) ||
     (piVar4 = (int *)FUN_00c1b27c(_DAT_00c1b2b0), piVar2 = _DAT_00c1b2b0, piVar4 != (int *)0x0)) {
    return piVar4;
  }
  if (*(char *)(*_DAT_00c1b2b0 + 0x18) != '\x03') {
    return _DAT_00c1b2b0;
  }
  if (*(char *)((int)_DAT_00c1b2b0 + 5) != '\x01') {
    return _DAT_00c1b2b0;
  }
  if (*(char *)((int)_DAT_00c1b2b0 + 7) == '\0') {
    return _DAT_00c1b2b0;
  }
  if (*(char *)((int)_DAT_00c1b2b0 + 6) != *(char *)((int)_DAT_00c1b2b0 + 7)) {
    return _DAT_00c1b2b0;
  }
  cVar1 = *(char *)((int)_DAT_00c1b2b0 + 10);
  if (*(char *)((int)_DAT_00c1b2b0 + 0xd) == '\0') {
    if (cVar1 != '\0') {
      if (cVar1 == '\x01') goto LAB_00c1b0fa;
      goto LAB_00c1b144;
    }
    piVar4 = (int *)FUN_00c1b000();
    if (piVar4 == (int *)0x1) {
      if (*(char *)((int)piVar2 + 0xe) == '\0') {
        iVar3 = FUN_00c1268c(piVar2,_DAT_00c1b16c);
        if (iVar3 == 0) {
          return (int *)0x0;
        }
        *(undefined1 *)((int)piVar2 + 0xb) = 5;
        *(undefined1 *)((int)piVar2 + 0x13) = 1;
        goto LAB_00c1b11e;
      }
      uVar5 = _DAT_00c1b160;
      goto LAB_00c1b0fc;
    }
    if (piVar4 != (int *)0x0) {
      return piVar4;
    }
    if (*(char *)((int)piVar2 + 0xb) == '\x04') {
      return (int *)0x0;
    }
    iVar3 = FUN_00c1268c(piVar2,_DAT_00c1b170);
    if (iVar3 == 0) {
      return (int *)0x0;
    }
    uVar6 = 4;
  }
  else {
    if (cVar1 == '\x01') {
LAB_00c1b0fa:
      uVar5 = _DAT_00c1b164;
LAB_00c1b0fc:
code_r0x00c1268c:
      iVar3 = func_0x00c1c020(*(undefined2 *)(*piVar2 + 0xe),*(undefined1 *)((int)piVar2 + 7),uVar5,
                              *piVar2,in_r3,unaff_lr);
      return (int *)(uint)(iVar3 == 0);
    }
    if (*(char *)((int)_DAT_00c1b2b0 + 0xd) == '\x01') {
      uVar5 = _DAT_00c1b168;
      goto code_r0x00c1268c;
    }
LAB_00c1b144:
    if (*(char *)((int)_DAT_00c1b2b0 + 0xb) == '\x05') {
      return _DAT_00c1b2b0;
    }
    iVar3 = FUN_00c1268c(_DAT_00c1b2b0,_DAT_00c1b16c);
    if (iVar3 == 0) {
      return (int *)0x0;
    }
    uVar6 = 5;
  }
  *(undefined1 *)((int)piVar2 + 0xb) = uVar6;
  *(undefined1 *)((int)piVar2 + 0x13) = 1;
LAB_00c1b11e:
  piVar4 = (int *)func_0x0000a38c();
  piVar2[6] = (int)piVar4;
  return piVar4;
}



//#### FUNC 00c1b2b4 size=16 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1b2b4(void)

{
  int iVar1;
  
  iVar1 = FUN_00c1b27c(_DAT_00c1b2c4);
  return iVar1 != 0;
}



//#### FUNC 00c1b2c8 size=6 instr=2 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c1b2c8(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(char *)((int)_DAT_00c1b2d0 + 7) != *(char *)((int)_DAT_00c1b2d0 + 6)) {
    return _DAT_00c1b2d0;
  }
  if (*(char *)((int)_DAT_00c1b2d0 + 10) == '\x01') {
    uVar2 = _DAT_00c1b0b4;
  }
  else {
    if (*(char *)((int)_DAT_00c1b2d0 + 0xd) == '\0') {
      if (*(char *)((int)_DAT_00c1b2d0 + 0xe) != '\0') {
        uVar2 = _DAT_00c1b0bc;
        goto LAB_00c1b096;
      }
      if (*(char *)((int)_DAT_00c1b2d0 + 0xb) == '\0') {
        return _DAT_00c1b2d0;
      }
    }
    uVar2 = _DAT_00c1b0b8;
  }
LAB_00c1b096:
  iVar1 = func_0x00c1c020(*(undefined2 *)(*_DAT_00c1b2d0 + 0xe),
                          *(undefined1 *)((int)_DAT_00c1b2d0 + 7),uVar2,*_DAT_00c1b2d0,_DAT_00c1b2d0
                         );
  return (int *)(uint)(iVar1 == 0);
}



//#### FUNC 00c1b2d4 size=48 instr=20 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1b2d4(void)

{
  if ((*(char *)(_DAT_00c1b304 + 0x55) == '\x01') || (*(char *)(_DAT_00c1b304 + 0x52) != '\0')) {
    return (bool)2;
  }
  if (*(char *)(_DAT_00c1b304 + 0x55) != '\0') {
    return (bool)3;
  }
  if (*(char *)(_DAT_00c1b304 + 0x56) == '\0') {
    return *(char *)(_DAT_00c1b304 + 0x53) == '\x01';
  }
  return (bool)4;
}



//#### FUNC 00c1b35c size=1402 instr=577 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1b35c(int param_1,int param_2)

{
  bool bVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  uint uVar8;
  undefined1 uVar9;
  uint uVar10;
  char *pcVar11;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  char *pcVar12;
  byte bVar13;
  undefined4 unaff_r6;
  uint uVar14;
  undefined4 unaff_r7;
  uint uVar15;
  char *pcVar16;
  uint uVar17;
  uint uVar18;
  undefined4 unaff_lr;
  
  uVar14 = 0;
  uVar10 = (uint)*(byte *)(param_1 + 7);
  uVar18 = 0;
LAB_00c1b374:
  do {
    if (*(byte *)(_DAT_00c1b63c + 1) <= uVar14) {
      return 0;
    }
    pcVar12 = (char *)(param_2 + uVar14);
    uVar15 = 0;
    pcVar16 = pcVar12;
    do {
      if (*pcVar16 == '\r') {
        if (pcVar16[1] == '\n') {
          bVar13 = (char)uVar14 + 2;
LAB_00c1b39c:
          uVar14 = (uint)bVar13;
          if (uVar15 == 0) goto LAB_00c1b374;
          break;
        }
      }
      else if (*pcVar16 == '\n') {
        bVar13 = (char)uVar14 + 1;
        goto LAB_00c1b39c;
      }
      uVar14 = uVar14 + 1 & 0xff;
      uVar15 = uVar15 + 1 & 0xff;
      pcVar16 = pcVar16 + 1;
    } while (*(byte *)(_DAT_00c1b63c + 1) != uVar14);
    iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b640,2);
    if (iVar3 == 0) {
      FUN_00c1aaa6(param_1);
    }
    iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b644,5);
    if (iVar3 == 0) break;
    iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b648,6);
    if (iVar3 != 0) {
      iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b66c,4);
      if (iVar3 == 0) {
        FUN_00c1268c(param_1,_DAT_00c1b670);
        pcVar12 = pcVar12 + 8;
        func_0x0080708c(_DAT_00c1b664);
        iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b674,6);
        if (iVar3 == 0) {
          bVar1 = false;
          uVar17 = 0;
          for (uVar8 = 6; uVar8 <= uVar15; uVar8 = uVar8 + 1 & 0xff) {
            if (pcVar12[uVar8] == '\"') {
              if (bVar1) goto LAB_00c1b7da;
              uVar8 = uVar8 + 1 & 0xff;
              bVar1 = true;
              uVar17 = uVar8;
            }
          }
        }
      }
      else {
        iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b678,6);
        puVar2 = _DAT_00c1b67c;
        if (iVar3 == 0) {
          if (0x17 < uVar15) {
            pcVar12 = pcVar12 + 0x11;
            uVar15 = 0;
            do {
              pcVar12 = pcVar12 + 1;
              uVar8 = uVar15 & 0xff;
              if (*pcVar12 == '\"') goto LAB_00c1b61a;
              uVar17 = uVar15 + 1;
              puVar2[uVar15 + 1] = *pcVar12;
              uVar15 = uVar17;
            } while (uVar17 != 0x18);
            uVar8 = 0x17;
LAB_00c1b61a:
            *puVar2 = (char)uVar8;
            if (*(char *)(param_1 + 0xd) == '\x01') {
              pcVar12 = _DAT_00c1b680;
              goto LAB_00c1b626;
            }
          }
        }
        else {
          iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8c4,4);
          if (iVar3 == 0) {
            pbVar6 = (byte *)(pcVar12 + 3);
            uVar17 = 4;
            do {
              if (uVar15 <= uVar17) goto LAB_00c1b6c8;
              pbVar6 = pbVar6 + 1;
              uVar17 = uVar17 + 1 & 0xff;
            } while (9 < *pbVar6 - 0x30);
            uVar18 = (uint)*pbVar6 * 10 + 0x20 & 0xff;
            if ((byte)(pcVar12[uVar17] - 0x30) < 10) {
              uVar18 = uVar18 + (byte)(pcVar12[uVar17] - 0x30) & 0xff;
            }
            else {
              uVar18 = uVar18 / 10;
            }
LAB_00c1b6c8:
            if (*(char *)(_DAT_00c1b8c8 + 7) == '\x01') {
              FUN_00c484fc(uVar18);
            }
          }
          else {
            iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8cc,4);
            if (iVar3 != 0) {
              iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8d0,5);
              if (iVar3 == 0) {
                pbVar6 = (byte *)(pcVar12 + 5);
                uVar17 = 0;
                for (uVar8 = 6; uVar8 < uVar15; uVar8 = uVar8 + 1 & 0xff) {
                  pbVar6 = pbVar6 + 1;
                  if ((*pbVar6 - 0x30 & 0xff) < 10) {
                    uVar17 = (*pbVar6 - 0x30) + uVar17 * 10 & 0xffff;
                  }
                }
                if ((int)(uVar17 << 0x1f) < 0) {
                  bVar13 = *(byte *)(param_1 + 8) | 2;
                }
                else {
                  bVar13 = *(byte *)(param_1 + 8) & 0xfd;
                }
                *(byte *)(param_1 + 8) = bVar13;
                if ((int)(uVar17 << 0x16) < 0) {
                  bVar13 = *(byte *)(param_1 + 8) | 0x10;
                }
                else {
                  bVar13 = *(byte *)(param_1 + 8) & 0xef;
                }
                *(byte *)(param_1 + 8) = bVar13;
              }
              else {
                iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8d4,0xb);
                if (((((iVar3 == 0) ||
                      (iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8d8,10), iVar3 == 0)) ||
                     (iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8dc,7), iVar3 == 0)) ||
                    ((iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8e0,4), iVar3 == 0 ||
                     (iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8e4,3), iVar3 == 0)))) ||
                   ((iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8e8,7), iVar3 == 0 ||
                    ((iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8ec,7), iVar3 == 0 ||
                     (iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8f0,7), iVar3 == 0)))))) {
                  pcVar12 = _DAT_00c1ad08;
SUB_00c1c020:
                  uVar18 = uVar10;
                  pcVar16 = pcVar12;
                  iVar3 = FUN_00c1c140();
                  if (iVar3 == 0) {
                    uVar4 = 0xff;
                  }
                  else {
                    uVar4 = FUN_00c1c000(iVar3,uVar10);
                    puVar7 = _DAT_00c1c074;
                    pcVar5 = pcVar12;
                    do {
                      pcVar11 = pcVar5 + 4;
                      *puVar7 = *(undefined4 *)pcVar5;
                      puVar7 = puVar7 + 1;
                      pcVar5 = pcVar11;
                    } while (pcVar11 != pcVar12 + 0x10);
                    pcVar5 = _DAT_00c1c078;
                    pcVar11 = pcVar12;
                    while( true ) {
                      if (*pcVar11 == '\0') break;
                      pcVar5 = pcVar5 + 1;
                      *pcVar5 = *pcVar11;
                      pcVar11 = pcVar11 + 1;
                    }
                    uVar4 = FUN_00c1caf8(iVar3,uVar10,uVar4,(int)pcVar11 - (int)pcVar12 & 0xff,
                                         _DAT_00c1c07c,uVar18,pcVar16,unaff_r4,unaff_r5,unaff_r6,
                                         unaff_r7,unaff_lr);
                  }
                  return uVar4;
                }
                iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8f4,6);
                if (iVar3 == 0) {
                  bVar1 = false;
                  uVar17 = 0;
                  for (uVar8 = 6; uVar8 <= uVar15; uVar8 = uVar8 + 1 & 0xff) {
                    if (pcVar12[uVar8] == '\"') {
                      if (bVar1) goto LAB_00c1b7da;
                      uVar8 = uVar8 + 1 & 0xff;
                      bVar1 = true;
                      uVar17 = uVar8;
                    }
                  }
                }
                else {
                  iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8e8,3);
                  if (iVar3 == 0) {
                    pcVar12 = _DAT_00c1ad14;
                    goto SUB_00c1c020;
                  }
                  iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8f8,6);
                  if (iVar3 == 0) {
                    FUN_00c1ad18(param_1,pcVar12,uVar15);
                  }
                  else {
                    iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b8fc,5);
                    if (iVar3 == 0) {
                      *(undefined1 *)(param_1 + 10) = 1;
                    }
                    else {
                      iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b900,5);
                      puVar2 = _DAT_00c1b904;
                      if (iVar3 == 0) {
                        if ((pcVar12[5] == '2') || (pcVar12[6] == '2')) {
                          *(undefined1 *)(param_1 + 5) = 0xf;
                          uVar9 = 1;
                        }
                        else {
                          *(undefined1 *)(param_1 + 5) = 0x10;
                          uVar9 = 0;
                        }
                        *(undefined1 *)(param_1 + 0xc) = uVar9;
                        *puVar2 = uVar9;
                      }
                      else {
                        iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b908,10);
                        if (iVar3 == 0) {
                          uVar4 = _DAT_00c1b90c;
LAB_00c1b862:
                          func_0x0080708c(uVar4);
                        }
                        else {
                          iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b910,8);
                          if (iVar3 == 0) {
                            uVar4 = _DAT_00c1b914;
                            goto LAB_00c1b862;
                          }
                          iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b918,8);
                          if (iVar3 == 0) {
                            uVar4 = _DAT_00c1b91c;
                            goto LAB_00c1b862;
                          }
                          iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b920,5);
                          if (iVar3 == 0) {
                            *(byte *)(param_1 + 8) = *(byte *)(param_1 + 8) | 1;
                            goto LAB_00c1b3d4;
                          }
                          iVar3 = func_0x00068caa(pcVar12,_DAT_00c1b924,5);
                          if (iVar3 == 0) {
                            if (pcVar12[7] == '0') {
                              bVar13 = *(byte *)(param_1 + 0xf) & 0xf7;
                            }
                            else {
                              bVar13 = *(byte *)(param_1 + 0xf) | 8;
                            }
                            *(byte *)(param_1 + 0xf) = bVar13;
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      goto LAB_00c1b374;
    }
    for (uVar17 = 6; uVar17 < uVar15; uVar17 = uVar17 + 1 & 0xff) {
      uVar8 = (uint)(byte)pcVar12[uVar17];
      if (uVar8 == *(byte *)(param_1 + 0x11) + 0x30) {
        uVar8 = uVar17 + 1 & 0xff;
        pcVar16 = pcVar12 + uVar8;
        if (*(byte *)(param_1 + 0xb) - 4 < 2) {
          *(undefined1 *)(param_1 + 0xb) = 0;
        }
        *(undefined1 *)(param_1 + 0x13) = 0;
        iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b658,2);
        if (iVar3 == 0) {
          uVar8 = uVar17 + 3 & 0xff;
          *(undefined1 *)(param_1 + 0xd) = 0;
LAB_00c1b482:
          *(undefined1 *)(param_1 + 10) = 0;
        }
        else {
          iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b64c,2);
          if (iVar3 == 0) {
            uVar9 = 3;
          }
          else {
            iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b65c,2);
            if (iVar3 != 0) {
              iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b660,2);
              if (iVar3 == 0) {
                uVar8 = uVar17 + 3 & 0xff;
                *(undefined1 *)(param_1 + 0xd) = 1;
                uVar4 = _DAT_00c1b664;
                goto LAB_00c1b42c;
              }
              goto LAB_00c1b430;
            }
            uVar9 = 2;
          }
          uVar4 = _DAT_00c1b650;
          uVar8 = uVar17 + 3 & 0xff;
          *(undefined1 *)(param_1 + 0xd) = uVar9;
LAB_00c1b42c:
          func_0x0080708c(uVar4);
        }
LAB_00c1b430:
        *(undefined1 *)(_DAT_00c1b654 + 1) = 1;
        uVar17 = uVar8;
      }
      else {
        if (uVar8 == *(byte *)(param_1 + 0x12) + 0x30) {
          uVar8 = uVar17 + 1 & 0xff;
          *(undefined1 *)(param_1 + 0x13) = 0;
          iVar3 = func_0x00068caa(pcVar12 + uVar8,_DAT_00c1b658,2);
          if (iVar3 == 0) {
            *(undefined1 *)(param_1 + 0xb) = 0;
            uVar8 = uVar17 + 3 & 0xff;
            if (*(char *)(param_1 + 10) == '\0') {
              *(undefined1 *)(param_1 + 0xd) = 0;
            }
            else {
              *(undefined1 *)(param_1 + 10) = 0;
            }
            if ((int)((uint)*(byte *)(param_1 + 8) << 0x1d) < 0) {
              *(undefined1 *)(param_1 + 0xe) = 0;
            }
          }
          else {
            iVar3 = func_0x00068caa(pcVar12 + uVar8,_DAT_00c1b660,2);
            if (iVar3 == 0) {
              *(undefined1 *)(param_1 + 0xd) = 0;
              uVar8 = uVar17 + 3 & 0xff;
              *(undefined1 *)(param_1 + 0xb) = 1;
              uVar4 = _DAT_00c1b668;
              goto LAB_00c1b42c;
            }
          }
          goto LAB_00c1b430;
        }
        if (uVar8 == *(byte *)(param_1 + 0x14) + 0x30) {
LAB_00c1b528:
          uVar17 = uVar17 + 2 & 0xff;
        }
        else {
          if (uVar8 == *(byte *)(param_1 + 0x10) + 0x30) {
            uVar8 = uVar17 + 1 & 0xff;
            pcVar16 = pcVar12 + uVar8;
            iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b658,2);
            if (iVar3 == 0) {
              uVar8 = uVar17 + 3 & 0xff;
              *(undefined1 *)(param_1 + 0xe) = 0;
            }
            else {
              iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b660,2);
              if (iVar3 == 0) {
                uVar9 = 1;
              }
              else {
                iVar3 = func_0x00068caa(pcVar16,_DAT_00c1b65c,2);
                if (iVar3 != 0) goto LAB_00c1b430;
                uVar9 = 2;
              }
              uVar8 = uVar17 + 3 & 0xff;
              *(undefined1 *)(param_1 + 0xe) = uVar9;
            }
            goto LAB_00c1b482;
          }
          if ((uVar8 == *(byte *)(param_1 + 0x15) + 0x30) ||
             (uVar8 == *(byte *)(param_1 + 0x16) + 0x30)) goto LAB_00c1b528;
        }
      }
    }
  } while( true );
  if (*(char *)(param_1 + 0xb) == '\x05') {
    *(undefined1 *)(param_1 + 0x13) = 0;
    *(undefined1 *)(param_1 + 0xb) = 1;
  }
  else if (*(char *)(param_1 + 0xb) == '\x04') {
    *(undefined1 *)(param_1 + 0x13) = 0;
    *(undefined1 *)(param_1 + 0xb) = 0;
  }
  if (*(byte *)(param_1 + 6) == uVar10) {
LAB_00c1b3d4:
    FUN_00c1aaa6(param_1);
  }
  goto LAB_00c1b374;
LAB_00c1b7da:
  uVar8 = uVar8 - uVar17 & 0xff;
  pcVar12 = pcVar12 + uVar17;
LAB_00c1b626:
  FUN_00c120fc(pcVar12,uVar8);
  goto LAB_00c1b374;
}



//#### FUNC 00c1c000 size=32 instr=14 vfp=0 callers=2

undefined4 FUN_00c1c000(int param_1,uint param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_2 != 0) {
    if (*(byte *)(*(int *)(param_1 + 4) + 0x4e) == param_2) {
      uVar1 = 1;
    }
    else if (*(byte *)(*(int *)(param_1 + 4) + 0x66) == param_2) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0xff;
    }
  }
  return uVar1;
}



//#### FUNC 00c1c0d8 size=100 instr=40 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c0d8(int param_1,uint param_2,int param_3,byte param_4)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar1 = _DAT_00c1c13c;
  *(byte *)(_DAT_00c1c13c + 4) =
       (param_4 & 1) << 1 | 1 | (byte)((param_2 & 1) << 2) | (byte)((param_2 >> 1 & 0x1f) << 3);
  *(undefined1 *)(iVar1 + 5) = 0x73;
  *(undefined1 *)(iVar1 + 6) = 1;
  uVar2 = func_0x008096f0(3);
  iVar3 = param_3 * 10 + param_1;
  *(undefined1 *)(iVar1 + 7) = uVar2;
  if (*(char *)(iVar3 + 0xc) == '\x01') {
    *(undefined1 *)(iVar3 + 0xc) = 2;
  }
  else if ((*(char *)(iVar3 + 0xc) == '\x04') &&
          (*(undefined1 *)(iVar3 + 0xc) = 0, *(char *)(param_1 + 0x38) == '\x02')) {
    *(undefined1 *)(param_1 + 0x38) = 0x82;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1c140 size=16 instr=8 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1c140(uint param_1)

{
  int iVar1;
  
  iVar1 = _DAT_00c1c150 + 0xc;
  if (*(ushort *)(_DAT_00c1c150 + 0xe) != param_1) {
    iVar1 = 0;
  }
  return iVar1;
}



//#### FUNC 00c1c154 size=60 instr=25 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c154(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = func_0x00068c24(param_1,0,0x68,param_4,param_4);
  *(undefined1 *)(iVar2 + 0x51) = 0xff;
  *(int *)(iVar2 + 0x48) = iVar2;
  *(int *)(iVar2 + 0x68) = iVar2;
  *(int *)(iVar2 + 0x10) = iVar2;
  iVar1 = _DAT_00c1c190;
  *(undefined1 *)(iVar2 + 0xc) = 0;
  *(undefined1 *)(iVar2 + 0x18) = 0;
  *(undefined1 *)(iVar2 + 0x22) = 0;
  *(undefined1 *)(iVar2 + 0x2c) = 0;
  *(undefined1 *)(iVar2 + 0x36) = 0;
  *(undefined1 *)(iVar1 + 1) = 1;
  *(undefined2 *)(iVar2 + 0x1c) = 0x9c;
  *(undefined2 *)(iVar2 + 0x26) = 0x9c;
  *(undefined2 *)(iVar2 + 0x30) = 0x9c;
  *(undefined2 *)(iVar2 + 0x3a) = 0x9c;
  return;
}



//#### FUNC 00c1c194 size=54 instr=22 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1c194(uint param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = _DAT_00c1c1cc;
  if ((_DAT_00c1c1cc[0xc] == '\0') || (*(ushort *)(_DAT_00c1c1cc + 0xe) != param_1)) {
    uVar3 = 0;
  }
  else {
    iVar2 = func_0x008079c0(_DAT_00c1c1cc + 4,0);
    if (iVar2 != 0) {
      FUN_00c14fd0();
    }
    if (puVar1[0x65] != '\0') {
      FUN_00c1a1b8(*puVar1);
    }
    FUN_00c1c154(_DAT_00c1c1cc);
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c1c1d0 size=6 instr=2 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c1d0(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  
  iVar2 = func_0x00068c24(_DAT_00c1c1d8,0,0x68,in_r3,in_r3);
  *(undefined1 *)(iVar2 + 0x51) = 0xff;
  *(int *)(iVar2 + 0x48) = iVar2;
  *(int *)(iVar2 + 0x68) = iVar2;
  *(int *)(iVar2 + 0x10) = iVar2;
  iVar1 = _DAT_00c1c190;
  *(undefined1 *)(iVar2 + 0xc) = 0;
  *(undefined1 *)(iVar2 + 0x18) = 0;
  *(undefined1 *)(iVar2 + 0x22) = 0;
  *(undefined1 *)(iVar2 + 0x2c) = 0;
  *(undefined1 *)(iVar2 + 0x36) = 0;
  *(undefined1 *)(iVar1 + 1) = 1;
  *(undefined2 *)(iVar2 + 0x1c) = 0x9c;
  *(undefined2 *)(iVar2 + 0x26) = 0x9c;
  *(undefined2 *)(iVar2 + 0x30) = 0x9c;
  *(undefined2 *)(iVar2 + 0x3a) = 0x9c;
  return;
}



//#### FUNC 00c1c1dc size=26 instr=12 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1c1dc(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c1c1f8;
  if (*(char *)(_DAT_00c1c1f8 + 0xc) == '\0') {
    FUN_00c1c154(_DAT_00c1c1f8);
    *(undefined1 *)(iVar1 + 0xc) = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



//#### FUNC 00c1c1fc size=22 instr=11 vfp=0 callers=5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1c1fc(uint param_1)

{
  int iVar1;
  
  if (*(char *)(_DAT_00c1c214 + 0xc) == '\0') {
    return 0;
  }
  iVar1 = _DAT_00c1c214;
  if (*(ushort *)(_DAT_00c1c214 + 2) != param_1) {
    iVar1 = 0;
  }
  return iVar1;
}



//#### FUNC 00c1c218 size=28 instr=13 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1c218(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = _DAT_00c1c234;
  iVar3 = 0;
  if ((*(char *)(_DAT_00c1c234 + 0xc) != '\0') &&
     (iVar2 = func_0x00068caa(_DAT_00c1c234 + 4,param_1,6), iVar3 = iVar1, iVar2 != 0)) {
    iVar3 = 0;
  }
  return iVar3;
}



//#### FUNC 00c1c25a size=90 instr=31 vfp=0 callers=1

void FUN_00c1c25a(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_00c1c218();
  if (((iVar1 != 0) && (*(char *)(iVar1 + 0xc) != '\0')) && (*(char *)(iVar1 + 0xc) != '\x1a')) {
    if (param_2 << 0x1c < 0) {
      *(byte *)(iVar1 + 0x45) = *(byte *)(iVar1 + 0x45) | 2;
    }
    if (param_2 << 0x1a < 0) {
      *(byte *)(iVar1 + 0x45) = *(byte *)(iVar1 + 0x45) | 8;
    }
    if ((*(byte *)(iVar1 + 0x45) & 0xe) == 0xe) {
      *(byte *)(iVar1 + 0x45) = *(byte *)(iVar1 + 0x45) | 1;
    }
    if ((*(char *)(iVar1 + 0x45) != '\0') && (*(char *)(iVar1 + 0x44) == '\0')) {
      *(undefined1 *)(iVar1 + 0x44) = 0x81;
    }
  }
  return;
}



//#### FUNC 00c1c308 size=104 instr=47 vfp=0 callers=0

undefined4 FUN_00c1c308(undefined2 param_1,undefined2 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  iVar1 = FUN_00c1c218(param_3);
  if (iVar1 == 0) {
    iVar1 = FUN_00c1c1dc();
    if (iVar1 != 0) {
      puVar4 = (undefined1 *)(param_3 + -1);
      *(undefined2 *)(iVar1 + 2) = param_2;
      puVar3 = (undefined1 *)(iVar1 + 4);
      do {
        puVar4 = puVar4 + 1;
        *puVar3 = *puVar4;
        puVar3 = puVar3 + 1;
      } while (puVar4 != (undefined1 *)(param_3 + 5));
      goto LAB_00c1c34a;
    }
  }
  else {
    *(undefined2 *)(iVar1 + 2) = param_2;
    if ((*(byte *)(iVar1 + 0xc) < 2) || (*(byte *)(iVar1 + 0xc) - 0x10 < 6)) {
LAB_00c1c34a:
      *(undefined1 *)(iVar1 + 0xc) = 2;
      *(undefined2 *)(iVar1 + 0xe) = param_1;
      *(undefined1 *)(iVar1 + 0x14) = 0;
      iVar2 = func_0x008071a4(iVar1 + 4);
      if ((iVar2 != 0) && ((*(int *)(iVar2 + 0x18) == iVar1 && (*(char *)(iVar2 + 8) == '\x03')))) {
        *(undefined1 *)(iVar2 + 8) = 4;
      }
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c1c370 size=16 instr=7 vfp=0 callers=0

bool FUN_00c1c370(void)

{
  int iVar1;
  
  iVar1 = func_0x00807090();
  if (iVar1 != 0) {
    *(undefined1 *)(iVar1 + 0xc) = 3;
  }
  return iVar1 != 0;
}



//#### FUNC 00c1c380 size=10 instr=4 vfp=0 callers=1

undefined4 FUN_00c1c380(void)

{
  FUN_00c1c194();
  return 1;
}



//#### FUNC 00c1c38a size=2 instr=1 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00c1c194(uint param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = _DAT_00c1c1cc;
  if ((_DAT_00c1c1cc[0xc] == '\0') || (*(ushort *)(_DAT_00c1c1cc + 0xe) != param_1)) {
    uVar3 = 0;
  }
  else {
    iVar2 = func_0x008079c0(_DAT_00c1c1cc + 4,0);
    if (iVar2 != 0) {
      FUN_00c14fd0();
    }
    if (puVar1[0x65] != '\0') {
      FUN_00c1a1b8(*puVar1);
    }
    FUN_00c1c154(_DAT_00c1c1cc);
    uVar3 = 1;
  }
  return uVar3;
}



//#### FUNC 00c1c38c size=58 instr=27 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1c38c(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = func_0x00807090();
  iVar3 = _DAT_00c1c3c8;
  uVar2 = 0;
  if (iVar1 != 0) {
    if (*(byte *)(iVar1 + 0xc) - 2 < 2) {
      *(undefined1 *)(iVar1 + 0xc) = 4;
      *(undefined1 *)(iVar3 + 1) = 1;
      iVar3 = func_0x008071a4(iVar1 + 4);
      if (((iVar3 != 0) && (*(int *)(iVar3 + 0x18) == iVar1)) && (*(char *)(iVar3 + 8) == '\x03')) {
        *(undefined1 *)(iVar3 + 8) = 4;
      }
    }
    uVar2 = 1;
  }
  return uVar2;
}



//#### FUNC 00c1c3cc size=32 instr=13 vfp=0 callers=1

void FUN_00c1c3cc(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  
  uVar4 = func_0x00807090(*(undefined2 *)(param_1 + 2));
  iVar2 = (int)uVar4;
  if (iVar2 != 0) {
    uVar3 = (uint)((ulonglong)uVar4 >> 0x21);
    uVar1 = (undefined1)((ulonglong)uVar4 >> 0x20);
    if (uVar3 == 1) {
      *(undefined1 *)(iVar2 + 0x4e) = uVar1;
    }
    else if (uVar3 == 3) {
      *(undefined1 *)(iVar2 + 0x66) = uVar1;
    }
  }
  return;
}



//#### FUNC 00c1c3ec size=38 instr=16 vfp=0 callers=1

undefined1 FUN_00c1c3ec(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  
  uVar4 = func_0x00807090(*(undefined2 *)(param_1 + 2));
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  iVar2 = (int)uVar4;
  if (iVar2 == 0) {
    uVar1 = 0xff;
  }
  else if (iVar3 == 1) {
    uVar1 = *(undefined1 *)(iVar2 + 0x4e);
  }
  else if (iVar3 == 3) {
    uVar1 = *(undefined1 *)(iVar2 + 0x66);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//#### FUNC 00c1c412 size=94 instr=38 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c412(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  
  uVar5 = func_0x00807090(*(undefined2 *)(param_1 + 2));
  iVar1 = _DAT_00c1c464;
  iVar4 = (int)((ulonglong)uVar5 >> 0x20);
  iVar2 = (int)uVar5;
  if (iVar2 != 0) {
    if (iVar4 == 3) {
      *(undefined1 *)(iVar2 + 0x65) = 1;
      *(undefined1 *)(iVar1 + 1) = 1;
    }
    else if (((iVar4 - 1U < 2) && (*(char *)(iVar2 + 0x4d) != '\x01')) &&
            ((*(byte *)(iVar4 * 10 + param_1 + 0xb) & 6) == 6)) {
      uVar3 = FUN_00c1c3ec(param_1);
      *(char *)(iVar2 + 0x4f) = (char)uVar3;
      if (*(byte *)(iVar2 + 0x4e) == uVar3) {
        *(undefined1 *)(iVar2 + 0x4d) = 2;
      }
      return;
    }
  }
  return;
}



//#### FUNC 00c1c468 size=82 instr=34 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte * FUN_00c1c468(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  int iVar2;
  undefined4 unaff_lr;
  undefined8 uVar3;
  
  uVar3 = func_0x00807090(*(undefined2 *)(param_1 + 2));
  iVar2 = (int)((ulonglong)uVar3 >> 0x20);
  pbVar1 = (byte *)uVar3;
  if (iVar2 == 0) {
    if (param_1[0xc] == '\x01') {
      *param_1 = 0x19;
    }
  }
  else {
    if (iVar2 == 1) {
      pbVar1 = (byte *)func_0x00068c24(pbVar1 + 0x48,0,0x1c,param_4,param_4,unaff_lr);
      iVar2 = _DAT_00c1aed8;
      pbVar1[9] = 0xff;
      *(undefined1 *)(iVar2 + 1) = 1;
      return pbVar1;
    }
    if (iVar2 == 3) {
      FUN_00c1a11c(pbVar1 + 100);
      return (byte *)(uint)*pbVar1;
    }
  }
  return pbVar1;
}



//#### FUNC 00c1c4e6 size=40 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c4e6(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c1c510;
  *_DAT_00c1c510 = 0;
  *(undefined4 *)((int)puVar1 + 3) = 0;
  *(undefined1 *)puVar1 = 3;
  *(byte *)((int)puVar1 + 1) = *(byte *)((int)puVar1 + 1) | 3;
  *(byte *)((int)puVar1 + 6) = *(byte *)((int)puVar1 + 6) | 3;
  *(byte *)((int)puVar1 + 5) = *(byte *)((int)puVar1 + 5) | 0x31;
  return;
}



//#### FUNC 00c1c514 size=30 instr=13 vfp=0 callers=4

uint FUN_00c1c514(int param_1,uint param_2)

{
  if (param_2 != 0) {
    if (*(byte *)(*(int *)(param_1 + 4) + 0x4e) == param_2) {
      param_2 = 1;
    }
    else if (*(byte *)(*(int *)(param_1 + 4) + 0x66) == param_2) {
      param_2 = 3;
    }
  }
  return param_2;
}



//#### FUNC 00c1c580 size=92 instr=37 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c1c580(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = FUN_00c1c514();
  iVar4 = _DAT_00c1c5dc;
  if ((param_1 == 0) || (3 < uVar3)) {
    bVar2 = false;
  }
  else {
    *(undefined1 *)(_DAT_00c1c5dc + 6) = 1;
    *(byte *)(iVar4 + 4) = *(byte *)(iVar4 + 4) | 1;
    *(byte *)(iVar4 + 4) =
         (*(byte *)(param_1 + 8) & 1) << 1 | 1 | (byte)((param_2 & 1) << 2) |
         (byte)((param_2 >> 1 & 0x1f) << 3);
    *(undefined1 *)(iVar4 + 5) = 0x53;
    uVar1 = func_0x008096f0(3);
    *(undefined1 *)(iVar4 + 7) = uVar1;
    *(undefined1 *)(uVar3 * 10 + param_1 + 0xc) = 4;
    iVar4 = func_0x008073b8(*(undefined2 *)(param_1 + 2),4,iVar4,10,param_4);
    bVar2 = iVar4 == 0;
  }
  return bVar2;
}



//#### FUNC 00c1c624 size=110 instr=44 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1c624(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined8 uVar7;
  int iVar8;
  
  iVar8 = param_4;
  uVar7 = FUN_00c1c140();
  iVar3 = _DAT_00c1c694;
  uVar6 = (uint)((ulonglong)uVar7 >> 0x20);
  if ((int)uVar7 == 0) {
    uVar5 = 0xff;
  }
  else {
    if (param_3 < 0x80) {
      pbVar1 = (byte *)(_DAT_00c1c694 + 4);
      *(byte *)(_DAT_00c1c694 + 6) = (byte)((param_3 & 0x7f) << 1) | 1;
      *(byte *)(iVar3 + 4) = *pbVar1 | 1;
      *(undefined1 *)(iVar3 + 5) = 0xef;
      bVar2 = *(byte *)((int)uVar7 + 8);
      *(byte *)(iVar3 + 4) =
           (bVar2 & 1) << 1 | 1 | (byte)((uVar6 & 1) << 2) | (byte)((uVar6 >> 1 & 0x1f) << 3);
      if (param_4 != iVar3 + 7) {
        func_0x00068bc0(iVar3 + 7,param_4,param_3,bVar2,iVar8);
      }
      uVar4 = func_0x008096f0(2);
      *(undefined1 *)(iVar3 + param_3 + 7) = uVar4;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar5 = 0x10;
  }
  return uVar5;
}



//#### FUNC 00c1c698 size=124 instr=47 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c698(int param_1,uint param_2,int param_3,undefined4 param_4,ushort param_5,int param_6
                 )

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar2 = _DAT_00c1c714;
  uVar6 = (uint)param_5;
  bVar1 = *(byte *)(param_1 + 8);
  uVar4 = (uint)*(ushort *)(param_3 * 10 + param_1 + 0x10);
  *(char *)(_DAT_00c1c714 + 7) = (char)param_4;
  uVar5 = uVar4;
  if (uVar4 <= uVar6) {
    uVar5 = uVar4 - 1;
  }
  if (uVar4 <= uVar6) {
    uVar5 = uVar5 & 0xffff;
  }
  if (uVar6 < uVar4) {
    uVar5 = uVar6;
  }
  *(byte *)(iVar2 + 4) =
       (bVar1 & 1) << 1 | 1 | (byte)((param_2 & 1) << 2) | (byte)((param_2 >> 1 & 0x1f) << 3);
  if (uVar5 < 0x80) {
    *(byte *)(iVar2 + 6) = (byte)((uVar5 & 0x7f) << 1) | 1;
  }
  *(undefined1 *)(iVar2 + 5) = 0xff;
  if (param_6 != 0) {
    func_0x00068bc0(_DAT_00c1c718,param_6,uVar5,param_4,param_4);
  }
  uVar3 = func_0x008096f0(2);
  *(undefined1 *)(iVar2 + uVar6 + 8) = uVar3;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1c7a0 size=190 instr=66 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c7a0(int param_1,byte param_2,byte param_3,uint param_4,undefined2 param_5,char param_6
                 )

{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = _DAT_00c1c860;
  *(byte *)(_DAT_00c1c860 + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
  *(undefined1 *)(iVar1 + 5) = 0xef;
  *(undefined1 *)(iVar1 + 6) = 0x15;
  *(byte *)(iVar1 + 9) = param_2 & 0x3f;
  *(undefined1 *)(iVar1 + 8) = 0x11;
  *(byte *)(iVar1 + 7) = (byte)((param_4 & 1) << 1) | 0x81;
  if (param_4 == 0) {
    if (param_6 == '\0') {
      *(undefined1 *)(iVar1 + 10) = 0;
      *(undefined1 *)(iVar1 + 0x10) = 0;
      goto SUB_008073b8;
    }
    uVar2 = 0xe0;
  }
  else {
    uVar2 = 0xf0;
  }
  *(undefined1 *)(iVar1 + 10) = uVar2;
  *(undefined1 *)(iVar1 + 0x10) = 7;
SUB_008073b8:
  *(undefined2 *)(iVar1 + 0xd) = param_5;
  *(byte *)(iVar1 + 0xb) = param_3 & 0x3f;
  *(undefined1 *)(iVar1 + 0xc) = 0;
  *(undefined1 *)(iVar1 + 0xf) = 0;
  uVar2 = func_0x008096f0(2);
  *(undefined1 *)(iVar1 + 0x11) = uVar2;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1c978 size=118 instr=42 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1c978(int param_1,uint param_2,undefined1 param_3,byte param_4)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  
  iVar2 = _DAT_00c1c9f0;
  bVar1 = *(byte *)(param_1 + 8);
  *(undefined1 *)(_DAT_00c1c9f0 + 10) = param_3;
  *(byte *)(iVar2 + 4) = (bVar1 & 1) << 1 | 1;
  *(undefined1 *)(iVar2 + 5) = 0xef;
  *(undefined1 *)(iVar2 + 6) = 9;
  *(undefined1 *)(iVar2 + 8) = 5;
  *(byte *)(iVar2 + 7) = (param_4 & 1) << 1 | 0xe1;
  *(byte *)(iVar2 + 9) = (byte)((param_2 & 1) << 2) | 3 | (byte)((param_2 >> 1 & 0x1f) << 3);
  uVar3 = func_0x008096f0();
  *(undefined1 *)(iVar2 + 0xb) = uVar3;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1caf8 size=144 instr=60 vfp=0 callers=2

int FUN_00c1caf8(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  if ((param_3 & 0xc0) == 0) {
    iVar2 = param_3 * 10 + param_1;
    if (*(short *)(iVar2 + 0x10) == 0) {
      iVar1 = 0xfe;
    }
    else if (((*(char *)(param_1 + 0xc) == '\x03') && (*(char *)(iVar2 + 0xc) != '\x05')) &&
            (param_2 != 0)) {
      iVar1 = 0;
      uVar4 = 0;
      for (; param_4 != 0; param_4 = param_4 - uVar3 & 0xffff) {
        if (((param_3 != 3) && (*(char *)(iVar2 + 0x12) != '\0')) &&
           (*(char *)(iVar2 + 0xe) == '\0')) {
          *(char *)(param_1 + 0x32) = *(char *)(param_1 + 0x32) + '\x01';
          return 0x13;
        }
        *(undefined1 *)(param_1 + 0x32) = 0;
        uVar3 = (uint)*(ushort *)(iVar2 + 0x10);
        if (param_4 <= *(ushort *)(iVar2 + 0x10)) {
          uVar3 = param_4;
        }
        iVar1 = FUN_00c1c624(*(undefined2 *)(param_1 + 2),param_2,uVar3,param_5 + uVar4);
        if ((iVar1 == 0) && (*(char *)(iVar2 + 0x12) != '\0')) {
          *(char *)(iVar2 + 0xe) = *(char *)(iVar2 + 0xe) + -1;
        }
        uVar4 = uVar4 + uVar3 & 0xff;
      }
    }
    else {
      iVar1 = 0x12;
    }
  }
  else {
    iVar1 = 0x11;
  }
  return iVar1;
}



//#### FUNC 00c1cb88 size=1324 instr=502 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c1c8f2) */
/* WARNING: Removing unreachable block (ram,0x00c1c932) */
/* WARNING: Removing unreachable block (ram,0x00c1c952) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1cb88(int param_1,byte *param_2,uint param_3,uint param_4)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined1 uVar5;
  uint uVar6;
  uint uVar7;
  ushort uVar8;
  int iVar9;
  byte bVar10;
  int iVar11;
  int iVar12;
  byte *pbVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  undefined8 uVar17;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar4 = _DAT_00c1cdb4;
  iVar9 = _DAT_00c1caf4;
  iVar11 = _DAT_00c1ca74;
  iVar12 = _DAT_00c1c798;
  bVar10 = param_2[1] >> 1;
  if ((int)((uint)param_2[1] << 0x1f) < 0) {
    pbVar13 = param_2 + 2;
    uVar6 = (uint)bVar10;
  }
  else {
    pbVar13 = param_2 + 3;
    uVar6 = ((param_2[2] & 1) << 7 | (uint)bVar10) + (uint)(param_2[2] >> 1) * 0x100;
  }
  bVar1 = *param_2;
  bVar2 = bVar1 >> 2;
  iVar15 = (uint)bVar1 << 0x1e;
  uStack_20 = param_3;
  uStack_1c = param_4;
  if (bVar2 == 0x18) {
LAB_00c1cc3a:
    if (-1 < iVar15) {
      return;
    }
    if (bVar2 == 0x28) {
      uVar5 = 3;
    }
    else {
      uVar5 = 5;
    }
    *(undefined1 *)(param_1 + 0xc) = uVar5;
    iVar12 = _DAT_00c1c8c4;
    *(byte *)(_DAT_00c1c8c4 + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
    *(undefined1 *)(iVar12 + 5) = 0xef;
    *(undefined1 *)(iVar12 + 6) = 5;
    *(undefined1 *)(iVar12 + 8) = 1;
    *(undefined1 *)(iVar12 + 7) = 0x61;
    uVar5 = func_0x008096f0();
    *(undefined1 *)(iVar12 + 9) = uVar5;
  }
  else {
    if (bVar2 < 0x19) {
      if (bVar2 == 8) {
        if (bVar1 >> 1 == 0x10) {
          return;
        }
        *(byte *)(_DAT_00c1c798 + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
        *(undefined1 *)(iVar12 + 5) = 0xef;
        if (uVar6 + 2 < 0x80) {
          *(byte *)(iVar12 + 6) = (byte)((uVar6 + 2 & 0x7f) << 1) | 1;
        }
        uVar3 = _DAT_00c1c79c;
        *(byte *)(iVar12 + 8) = (byte)((uVar6 & 0x7f) << 1) | 1;
        *(undefined1 *)(iVar12 + 7) = 0x21;
        func_0x00068bc0(uVar3,pbVar13,uVar6);
        uVar5 = func_0x008096f0(2);
        *(undefined1 *)(iVar12 + uVar6 + 9) = uVar5;
        halt_baddata();
      }
      if (bVar2 == 0x14) {
        if (iVar15 < 0) {
          bVar10 = *pbVar13;
          bVar1 = pbVar13[1];
          *(byte *)(_DAT_00c1ca74 + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
          *(undefined1 *)(iVar11 + 5) = 0xef;
          *(undefined1 *)(iVar11 + 6) = 9;
          *(undefined1 *)(iVar11 + 8) = 5;
          *(undefined1 *)(iVar11 + 7) = 0x51;
          *(byte *)(iVar11 + 9) = (bVar10 >> 2 & 1) << 2 | 3 | bVar10 & 0xf8;
          *(byte *)(iVar11 + 10) = bVar1 & 0xf;
          uVar5 = func_0x008096f0();
          *(undefined1 *)(iVar11 + 0xb) = uVar5;
          halt_baddata();
        }
        return;
      }
      if (bVar2 == 4) {
        return;
      }
    }
    else {
      if (bVar2 == 0x24) {
        if (-1 < iVar15) {
          return;
        }
        bVar10 = *pbVar13;
        if (uVar6 != 1) {
          *_DAT_00c1cdb4 = *(undefined4 *)(pbVar13 + 1);
          *(byte *)(puVar4 + 1) = pbVar13[5];
          *(undefined2 *)((int)puVar4 + 5) = *(undefined2 *)(pbVar13 + 6);
        }
        iVar11 = _DAT_00c1c970;
        iVar12 = _DAT_00c1c96c;
        *(byte *)(_DAT_00c1c96c + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
        *(undefined1 *)(iVar12 + 5) = 0xef;
        *(undefined1 *)(iVar12 + 6) = 0x15;
        *(byte *)(iVar12 + 9) = (bVar10 >> 2 & 1) << 2 | 3 | bVar10 & 0xf8;
        *(undefined1 *)(iVar12 + 7) = 0x91;
        puVar4 = _DAT_00c1c974;
        *(undefined1 *)(iVar12 + 8) = 0x11;
        *(undefined4 *)(iVar12 + 10) = *puVar4;
        *(undefined2 *)(iVar11 + 4) = *(undefined2 *)(puVar4 + 1);
        *(undefined1 *)(iVar11 + 6) = *(undefined1 *)((int)puVar4 + 6);
        uVar5 = func_0x008096f0(2);
        *(undefined1 *)(iVar12 + 0x11) = uVar5;
        halt_baddata();
      }
      if (bVar2 < 0x25) {
        if (bVar2 == 0x20) {
          func_0x00068bc0(&uStack_20,pbVar13,uVar6);
          if (iVar15 < 0) {
            FUN_00c1c3cc(param_1,uStack_20 & 0x3f);
          }
          uVar6 = uStack_20;
          uVar14 = uStack_20 & 0x3f;
          uVar7 = FUN_00c1c514(param_1,uVar14);
          if (3 < uVar7) {
            return;
          }
          iVar12 = uVar7 * 10 + param_1;
          *(byte *)(iVar12 + 0xd) = uStack_20._2_1_ & 0x3f;
          uVar16 = uStack_1c & 0xffff;
          if (0x9b < uVar16) {
            uVar16 = 0x9c;
          }
          uVar8 = uStack_20._1_1_ & 0xf0;
          if (-1 < iVar15) {
            if (uVar8 == 0xe0) {
              *(undefined1 *)(iVar12 + 0xe) = uStack_1c._3_1_;
              *(undefined1 *)(iVar12 + 0xf) = 7;
              *(undefined1 *)(iVar12 + 0x12) = 1;
            }
            *(undefined1 *)(iVar12 + 0xb) = 0;
            if (uVar8 != 0xe0) {
              *(undefined1 *)(iVar12 + 0x12) = 0;
              *(undefined2 *)(iVar12 + 0xe) = 0;
            }
            *(short *)(uVar7 * 10 + param_1 + 0x10) = (short)uVar16;
            iVar12 = _DAT_00c1c57c;
            *(byte *)(_DAT_00c1c57c + 4) = *(byte *)(_DAT_00c1c57c + 4) | 1;
            *(undefined1 *)(iVar12 + 6) = 1;
            *(byte *)(iVar12 + 4) =
                 (*(byte *)(param_1 + 8) & 1) << 1 | 1 | (byte)((uVar6 & 1) << 2) |
                 (byte)((uVar14 >> 1) << 3);
            *(undefined1 *)(iVar12 + 5) = 0x3f;
            uVar5 = func_0x008096f0(3);
            param_1 = uVar7 * 10 + param_1;
            *(undefined1 *)(iVar12 + 7) = uVar5;
            *(undefined1 *)(param_1 + 0xc) = 1;
            *(undefined1 *)(param_1 + 0xb) = 0;
            halt_baddata();
          }
          *(undefined1 *)(iVar12 + 0xb) = 0;
          if ((uStack_20 & 0xf000) == 0) {
            *(char *)(iVar12 + 0x12) = (char)uVar8;
            *(ushort *)(iVar12 + 0xe) = uVar8;
          }
          else if ((uVar7 - 1 & 0xff) < 3) {
            *(undefined1 *)(iVar12 + 0xe) = uStack_1c._3_1_;
            *(undefined1 *)(iVar12 + 0xf) = 7;
            *(undefined1 *)(iVar12 + 0x12) = 1;
          }
          iVar12 = uVar7 * 10 + param_1;
          *(short *)(iVar12 + 0x10) = (short)uVar16;
          FUN_00c1c7a0(param_1,uVar14,uStack_20._2_1_ & 0x3f,0,uVar16,*(undefined1 *)(iVar12 + 0x12)
                      );
          return;
        }
      }
      else {
        if (bVar2 == 0x28) goto LAB_00c1cc3a;
        if (bVar2 == 0x38) {
          bVar1 = *pbVar13;
          bVar2 = bVar1 >> 2;
          uVar6 = FUN_00c1c514(param_1,bVar2,(uint)bVar10,0x38,param_1,param_2);
          iVar12 = _DAT_00c1c620;
          if (3 < uVar6) {
            return;
          }
          iVar11 = uVar6 * 10 + param_1;
          if (*(char *)(iVar11 + 0xc) == '\0') {
            *(undefined1 *)(_DAT_00c1c620 + 6) = 1;
            *(byte *)(iVar12 + 4) = *(byte *)(iVar12 + 4) | 1;
            *(byte *)(iVar12 + 4) =
                 (*(byte *)(param_1 + 8) & 1) << 1 | 1 | (bVar2 & 1) << 2 | bVar1 & 0xf8;
            *(undefined1 *)(iVar12 + 5) = 0x1f;
            uVar5 = func_0x008096f0(3);
            *(undefined1 *)(iVar12 + 7) = uVar5;
            halt_baddata();
          }
          if (iVar15 < 0) {
            bVar10 = pbVar13[1];
            if (*(char *)(iVar11 + 0x12) == '\0') {
              if ((bVar10 & 2) == 0) {
                uVar5 = 3;
              }
              else {
                uVar5 = 5;
              }
              *(undefined1 *)(uVar6 * 10 + param_1 + 0xc) = uVar5;
            }
            FUN_00c1c978(param_1,bVar2,bVar10,0);
            iVar11 = uVar6 * 10 + param_1;
            bVar10 = *(byte *)(iVar11 + 0xb) | 4;
          }
          else {
            *(undefined1 *)(iVar11 + 0xc) = 3;
            bVar10 = *(byte *)(iVar11 + 0xb) | 2;
          }
          *(byte *)(iVar11 + 0xb) = bVar10;
          uVar17 = func_0x00807090(*(undefined2 *)(param_1 + 2),uVar6);
          iVar12 = _DAT_00c1c464;
          iVar9 = (int)((ulonglong)uVar17 >> 0x20);
          iVar11 = (int)uVar17;
          if (iVar11 != 0) {
            if (iVar9 == 3) {
              *(undefined1 *)(iVar11 + 0x65) = 1;
              *(undefined1 *)(iVar12 + 1) = 1;
            }
            else if (((iVar9 - 1U < 2) && (*(char *)(iVar11 + 0x4d) != '\x01')) &&
                    ((*(byte *)(iVar9 * 10 + param_1 + 0xb) & 6) == 6)) {
              uVar6 = FUN_00c1c3ec(param_1);
              *(char *)(iVar11 + 0x4f) = (char)uVar6;
              if (*(byte *)(iVar11 + 0x4e) == uVar6) {
                *(undefined1 *)(iVar11 + 0x4d) = 2;
              }
              return;
            }
          }
          return;
        }
      }
    }
    *(byte *)(_DAT_00c1caf4 + 4) = (*(byte *)(param_1 + 8) & 1) << 1 | 1;
    *(undefined1 *)(iVar9 + 5) = 0xef;
    *(undefined1 *)(iVar9 + 6) = 7;
    *(undefined1 *)(iVar9 + 7) = 0x11;
    *(undefined1 *)(iVar9 + 8) = 3;
    *(byte *)(iVar9 + 9) = (byte)(((int)(uint)bVar1 >> 1 & 1U) << 1) | 1 | bVar1 & 0xfc;
    uVar5 = func_0x008096f0(2);
    *(undefined1 *)(iVar9 + 10) = uVar5;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1cdb8 size=20 instr=8 vfp=0 callers=0

undefined4 FUN_00c1cdb8(undefined4 param_1,undefined4 param_2,byte *param_3,undefined4 param_4)

{
  FUN_00c3a000(param_1,0x2f,*param_3 >> 2,(*param_3 & 3) >> 1,param_4);
  return 0;
}



//#### FUNC 00c1cdcc size=20 instr=8 vfp=0 callers=0

undefined4 FUN_00c1cdcc(undefined4 param_1,undefined4 param_2,byte *param_3,undefined4 param_4)

{
  FUN_00c3a000(param_1,99,*param_3 >> 2,(*param_3 & 3) >> 1,param_4);
  return 0;
}



//#### FUNC 00c1cde0 size=20 instr=8 vfp=0 callers=0

undefined4 FUN_00c1cde0(undefined4 param_1,undefined4 param_2,byte *param_3,undefined4 param_4)

{
  FUN_00c3a000(param_1,0x43,*param_3 >> 2,(*param_3 & 3) >> 1,param_4);
  return 0;
}



//#### FUNC 00c1cdf4 size=20 instr=8 vfp=0 callers=0

undefined4 FUN_00c1cdf4(undefined4 param_1,undefined4 param_2,byte *param_3,undefined4 param_4)

{
  FUN_00c3a000(param_1,0xf,*param_3 >> 2,(*param_3 & 3) >> 1,param_4);
  return 0;
}



//#### FUNC 00c1cfb8 size=26 instr=12 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1cfb8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0x38 + _DAT_00c1cfd4;
    if (*(char *)(iVar1 + 2) == '\0') {
      return iVar1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 8);
  return 0;
}



//#### FUNC 00c1cfd8 size=20 instr=10 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_00c1cfd8(void)

{
  ushort *puVar1;
  ushort uVar2;
  
  puVar1 = _DAT_00c1cfec;
  uVar2 = *_DAT_00c1cfec + 1;
  if (uVar2 < 0x40) {
    uVar2 = 0x40;
  }
  *_DAT_00c1cfec = uVar2;
  return *puVar1;
}



//#### FUNC 00c1cff0 size=32 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1cff0(ushort param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0x38 + _DAT_00c1d010;
    if (*(ushort *)(iVar1 + 10) == (param_1 & 0xfff)) {
      return iVar1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 8);
  return 0;
}



//#### FUNC 00c1d014 size=20 instr=9 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char FUN_00c1d014(void)

{
  char *pcVar1;
  char cVar2;
  
  pcVar1 = _DAT_00c1d028;
  cVar2 = *_DAT_00c1d028 + '\x01';
  if (cVar2 == '\0') {
    cVar2 = '\x01';
  }
  *_DAT_00c1d028 = cVar2;
  return *pcVar1;
}



//#### FUNC 00c1d02c size=34 instr=15 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char FUN_00c1d02c(ushort param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  cVar1 = '\0';
  do {
    iVar3 = _DAT_00c1d050 + iVar2;
    iVar2 = iVar2 + 0x38;
    if (*(ushort *)(iVar3 + 10) == (param_1 & 0xfff)) {
      cVar1 = cVar1 + '\x01';
    }
  } while (iVar2 != 0x1c0);
  return cVar1;
}



//#### FUNC 00c1d054 size=32 instr=15 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1d054(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = iVar1 * 0x38 + _DAT_00c1d074;
    if (*(byte *)(iVar2 + 1) == param_1) {
      return iVar2;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 8);
  return 0;
}



//#### FUNC 00c1d078 size=40 instr=19 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d078(void)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c1d0a0;
  _DAT_00c1d0a0[2] = 1;
  puVar1[4] = 1;
  puVar1[5] = *(undefined1 *)(_DAT_00c1d0a4 + 5);
  *puVar1 = 6;
  puVar1[6] = 2;
  puVar1[1] = 0;
  puVar1[3] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d0a8 size=60 instr=29 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d0a8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00c1d0e4;
  _DAT_00c1d0e4[2] = 1;
  puVar1[4] = 1;
  iVar2 = _DAT_00c1d0e8;
  puVar1[10] = (char)param_2;
  puVar1[5] = *(undefined1 *)(iVar2 + 5);
  *puVar1 = 10;
  puVar1[6] = 6;
  puVar1[0xc] = (char)param_3;
  puVar1[0xb] = (char)((uint)param_2 >> 8);
  puVar1[0xd] = (char)((uint)param_3 >> 8);
  puVar1[1] = 0;
  puVar1[3] = 0;
  puVar1[7] = 0;
  puVar1[8] = 2;
  puVar1[9] = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d0ec size=54 instr=26 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d0ec(int param_1)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  puVar2 = _DAT_00c1d124;
  *_DAT_00c1d124 = 8;
  puVar2[2] = 1;
  puVar2[1] = 0;
  puVar2[3] = 0;
  puVar2[4] = 2;
  puVar2[5] = *(undefined1 *)(param_1 + 1);
  puVar2[6] = 4;
  puVar2[7] = 0;
  uVar1 = *(undefined2 *)(param_1 + 0x10);
  puVar2[8] = (char)uVar1;
  puVar2[9] = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_1 + 0xc);
  puVar2[10] = (char)uVar1;
  puVar2[0xb] = (char)((ushort)uVar1 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d128 size=80 instr=33 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d128(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,
                 undefined2 param_5,undefined2 param_6)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_00c1d178;
  _DAT_00c1d178[5] = param_2;
  *puVar1 = 0xc;
  puVar1[2] = 1;
  puVar1[8] = (char)param_3;
  puVar1[10] = (char)param_4;
  puVar1[0xc] = (char)param_5;
  puVar1[0xe] = (char)param_6;
  puVar1[6] = 8;
  puVar1[9] = (char)((uint)param_3 >> 8);
  puVar1[1] = 0;
  puVar1[3] = 0;
  puVar1[4] = 3;
  puVar1[7] = 0;
  puVar1[0xb] = (char)((uint)param_4 >> 8);
  puVar1[0xd] = (char)((ushort)param_5 >> 8);
  puVar1[0xf] = (char)((ushort)param_6 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d17c size=102 instr=45 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d17c(int param_1,undefined4 param_2,uint param_3)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  
  *(undefined2 *)(param_1 + 0x18) = 0;
  puVar2 = _DAT_00c1d1e4;
  if ((param_3 & 1) == 0) {
    puVar3 = _DAT_00c1d1e4 + 0xc;
  }
  else {
    uVar1 = *(undefined2 *)(param_1 + 0x12);
    _DAT_00c1d1e4[0xe] = (char)uVar1;
    puVar2[0xc] = 1;
    puVar2[0xd] = 2;
    puVar2[0xf] = (char)((ushort)uVar1 >> 8);
    puVar3 = puVar2 + 0x10;
  }
  uVar4 = (int)puVar3 - (int)puVar2 & 0xff;
  iVar5 = uVar4 - 4;
  *puVar2 = (char)iVar5;
  puVar2[1] = (char)((uint)iVar5 >> 8);
  puVar2[2] = 1;
  puVar2[3] = 0;
  puVar2[4] = 4;
  puVar2[5] = *(undefined1 *)(param_1 + 1);
  iVar5 = uVar4 - 8;
  puVar2[6] = (char)iVar5;
  puVar2[7] = (char)((uint)iVar5 >> 8);
  uVar1 = *(undefined2 *)(param_1 + 0xe);
  puVar2[8] = (char)uVar1;
  puVar2[9] = (char)((ushort)uVar1 >> 8);
  puVar2[10] = 0;
  puVar2[0xb] = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d1e8 size=52 instr=23 vfp=0 callers=1

int FUN_00c1d1e8(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 extraout_r1;
  
  if (*(char *)(param_1 + 2) == '\x04') {
    *(undefined1 *)(param_1 + 2) = 3;
  }
  if (*(char *)(param_1 + 2) == '\x03') {
    uVar1 = FUN_00c1d014();
    *(undefined1 *)(param_1 + 1) = uVar1;
    iVar2 = FUN_00c1d17c(param_1,extraout_r1,param_3);
    if (iVar2 != 0) {
      *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 2;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}



//#### FUNC 00c1d278 size=162 instr=75 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d278(undefined1 *param_1,undefined4 param_2,int param_3)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined4 *puVar4;
  undefined4 *puVar3;
  undefined1 *puVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  
  puVar5 = _DAT_00c1d31c;
  if (param_3 << 0x1f < 0) {
    uVar1 = *(undefined2 *)(param_1 + 0x14);
    _DAT_00c1d31c[0x10] = (char)uVar1;
    puVar5[0xe] = 1;
    puVar5[0xf] = 2;
    puVar5[0x11] = (char)((ushort)uVar1 >> 8);
    puVar5 = puVar5 + 0x12;
  }
  else {
    puVar5 = _DAT_00c1d320;
  }
  if (param_3 << 0x1e < 0) {
    uVar1 = *(undefined2 *)(param_1 + 0x16);
    puVar5[2] = (char)uVar1;
    *puVar5 = 2;
    puVar5[1] = 2;
    puVar5[3] = (char)((ushort)uVar1 >> 8);
    puVar5 = puVar5 + 4;
  }
  if (param_3 << 0x1d < 0) {
    *puVar5 = 3;
    puVar5[1] = 0x16;
    puVar3 = (undefined4 *)(param_1 + 0x1c);
    puVar7 = (undefined4 *)(puVar5 + 2);
    do {
      puVar4 = puVar3 + 1;
      puVar8 = puVar7 + 1;
      *puVar7 = *puVar3;
      puVar3 = puVar4;
      puVar7 = puVar8;
    } while (puVar4 != (undefined4 *)(param_1 + 0x30));
    *(undefined2 *)puVar8 = *(undefined2 *)puVar4;
    puVar5 = puVar5 + 0x18;
  }
  puVar2 = _DAT_00c1d31c;
  uVar6 = (int)puVar5 - (int)_DAT_00c1d31c & 0xff;
  iVar9 = uVar6 - 4;
  *_DAT_00c1d31c = (char)iVar9;
  puVar2[1] = (char)((uint)iVar9 >> 8);
  puVar2[2] = 1;
  puVar2[3] = 0;
  puVar2[4] = 5;
  puVar2[5] = *param_1;
  iVar9 = uVar6 - 8;
  puVar2[6] = (char)iVar9;
  puVar2[7] = (char)((uint)iVar9 >> 8);
  uVar1 = *(undefined2 *)(param_1 + 0xe);
  puVar2[8] = (char)uVar1;
  puVar2[9] = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_1 + 0x18);
  puVar2[10] = (char)uVar1;
  puVar2[0xc] = (char)param_2;
  puVar2[0xd] = (char)((uint)param_2 >> 8);
  puVar2[0xb] = (char)((ushort)uVar1 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d3e4 size=184 instr=76 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1d3e4(int param_1,int param_2)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  int iVar7;
  int iVar8;
  undefined8 uVar9;
  
  iVar7 = param_1;
  if (param_2 == 0) {
    *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x10;
  }
  else if (param_2 == 1) {
    iVar7 = FUN_00c1d1e8(param_1,0x12c0,1);
  }
  if (*(char *)(param_1 + 3) != '3') {
    return iVar7;
  }
  *(undefined1 *)(param_1 + 2) = 4;
  if (0x2a0 < *(ushort *)(param_1 + 0x12)) {
    *(undefined1 *)(param_1 + 2) = 5;
    uVar3 = FUN_00c1d014();
    *(undefined1 *)(param_1 + 1) = uVar3;
    puVar6 = _DAT_00c1d3e0;
    *_DAT_00c1d3e0 = 8;
    puVar6[2] = 1;
    puVar6[1] = 0;
    puVar6[3] = 0;
    puVar6[4] = 6;
    puVar6[5] = *(undefined1 *)(param_1 + 1);
    puVar6[6] = 4;
    puVar6[7] = 0;
    uVar1 = *(undefined2 *)(param_1 + 0xe);
    puVar6[8] = (char)uVar1;
    puVar6[9] = (char)((ushort)uVar1 >> 8);
    uVar1 = *(undefined2 *)(param_1 + 0xc);
    puVar6[10] = (char)uVar1;
    puVar6[0xb] = (char)((ushort)uVar1 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar2 = *(ushort *)(param_1 + 0x10);
  if (uVar2 == 3) {
    iVar8 = func_0x00807090(*(undefined2 *)(param_1 + 0xc));
    iVar4 = _DAT_00c1c3c8;
    iVar7 = 0;
    if (iVar8 != 0) {
      if (*(byte *)(iVar8 + 0xc) - 2 < 2) {
        *(undefined1 *)(iVar8 + 0xc) = 4;
        *(undefined1 *)(iVar4 + 1) = 1;
        iVar7 = func_0x008071a4(iVar8 + 4);
        if (((iVar7 != 0) && (*(int *)(iVar7 + 0x18) == iVar8)) && (*(char *)(iVar7 + 8) == '\x03'))
        {
          *(undefined1 *)(iVar7 + 8) = 4;
        }
      }
      iVar7 = 1;
    }
    return iVar7;
  }
  if (uVar2 < 4) {
    if (uVar2 != 1) {
      return iVar7;
    }
    uVar9 = FUN_00c1801c(*(undefined2 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 0xc));
    iVar7 = 0;
    if ((undefined1 *)uVar9 != (undefined1 *)0x0) {
      *(undefined1 *)uVar9 = 2;
      puVar6 = (undefined1 *)FUN_00c18000((int)((ulonglong)uVar9 >> 0x20));
      if (puVar6 != (undefined1 *)0x0) {
        *puVar6 = 4;
        iVar7 = func_0x008071a4(puVar6 + 6);
        if (((iVar7 != 0) && (puVar6 == *(undefined1 **)(iVar7 + 0x18))) &&
           (*(char *)(iVar7 + 8) == '\x03')) {
          *(undefined1 *)(iVar7 + 8) = 4;
        }
      }
      iVar7 = 1;
    }
    return iVar7;
  }
  if (uVar2 == 0x17) {
    iVar4 = FUN_00c175d8(*(undefined2 *)(param_1 + 10));
    iVar7 = DAT_00c17040;
    if ((iVar4 == 0) || (*(short *)(iVar4 + 0x34) != *(short *)(param_1 + 0xc))) {
      iVar7 = 0;
    }
    else {
      *(undefined1 *)(iVar4 + 0x2e) = 4;
      *(undefined1 *)(iVar7 + 1) = 1;
      FUN_00c16fe4((undefined1 *)(iVar4 + 0x2e));
      iVar7 = FUN_00c17638(iVar4);
      if (iVar7 != 0) {
        *(undefined1 *)(iVar4 + 0xf) = 4;
      }
      iVar7 = 1;
    }
    return iVar7;
  }
  if (uVar2 != 0x19) {
    return iVar7;
  }
  iVar4 = FUN_00c175d8(*(undefined2 *)(param_1 + 10));
  iVar7 = _DAT_00c16734;
  if (iVar4 == 0) {
LAB_00c1672e:
    iVar7 = 0;
  }
  else {
    if (*(short *)(iVar4 + 0x1f) == *(short *)(param_1 + 0xc)) {
      puVar6 = (undefined1 *)(iVar4 + 0x1c);
      iVar8 = 0;
    }
    else {
      if (*(short *)(iVar4 + 0x28) != *(short *)(param_1 + 0xc)) goto LAB_00c1672e;
      puVar6 = (undefined1 *)(iVar4 + 0x25);
      iVar8 = 1;
    }
    *puVar6 = 4;
    *(undefined1 *)(iVar7 + 1) = 1;
    iVar7 = FUN_00c17638(iVar4);
    if (iVar7 == 0) {
      iVar7 = FUN_00c17768(iVar4);
      if ((iVar7 != 0) && (*(char *)(iVar4 + 0x2e) == '\0')) {
        *(undefined1 *)(iVar4 + 0x2e) = 0x10;
      }
    }
    else {
      *(undefined1 *)(iVar4 + 0xf) = 4;
    }
    if (iVar8 == 0) {
      iVar7 = func_0x008071a4(iVar4 + 2);
      if (((iVar7 != 0) && (*(int *)(iVar7 + 0x18) == iVar4)) && (*(char *)(iVar7 + 8) == '\x03')) {
        *(undefined1 *)(iVar7 + 8) = 4;
      }
    }
    else if (*_DAT_00c16738 == 0) {
      FUN_00c17672(*(undefined2 *)(puVar6 + 3));
      iVar7 = func_0x008079c0(iVar4 + 2,iVar8);
      if (((iVar7 != 0) && ((_DAT_00c1673c & *(uint *)(iVar7 + 8)) == _DAT_00c16740)) &&
         (*(char *)(iVar7 + 0xc) == '\0')) {
        *(undefined1 *)(iVar4 + 0x11) = 0x87;
        uVar5 = func_0x0000a38c();
        *(undefined4 *)(iVar4 + 0x18) = uVar5;
        return iVar8;
      }
    }
    iVar7 = 1;
  }
  return iVar7;
}



//#### FUNC 00c1d466 size=54 instr=26 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d466(undefined1 *param_1)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  puVar2 = _DAT_00c1d49c;
  *_DAT_00c1d49c = 8;
  puVar2[2] = 1;
  puVar2[1] = 0;
  puVar2[3] = 0;
  puVar2[4] = 7;
  puVar2[5] = *param_1;
  puVar2[6] = 4;
  puVar2[7] = 0;
  uVar1 = *(undefined2 *)(param_1 + 0xc);
  puVar2[8] = (char)uVar1;
  puVar2[9] = (char)((ushort)uVar1 >> 8);
  uVar1 = *(undefined2 *)(param_1 + 0xe);
  puVar2[10] = (char)uVar1;
  puVar2[0xb] = (char)((ushort)uVar1 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d4fc size=152 instr=72 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c1d544: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c1d548) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d4fc(undefined4 param_1,undefined1 param_2,int param_3,int param_4,undefined2 param_5)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  
  puVar3 = _DAT_00c1d558;
  puVar2 = _DAT_00c1cfb4;
  uVar1 = (undefined1)((uint)param_4 >> 8);
  if (param_3 == 2) {
    _DAT_00c1cfb4[5] = param_2;
    *puVar2 = 0xc;
    puVar2[2] = 1;
    puVar2[6] = 8;
    puVar2[10] = (char)param_4;
    puVar2[8] = 2;
    puVar2[0xb] = uVar1;
    puVar2[0xd] = 2;
    puVar2[1] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0xb;
    puVar2[7] = 0;
    puVar2[9] = 0;
    puVar2[0xc] = 0;
    puVar2[0xe] = 0;
    puVar2[0xf] = 0;
  }
  else {
    *_DAT_00c1d558 = 10;
    puVar3[1] = 0;
    puVar3[2] = 1;
    puVar3[3] = 0;
    puVar3[5] = param_2;
    puVar3[7] = 0;
    puVar3[8] = (char)param_3;
    puVar3[0xc] = (char)param_5;
    puVar3[4] = 0xb;
    puVar3[6] = 6;
    puVar3[9] = (char)((uint)param_3 >> 8);
    puVar3[10] = (char)param_4;
    puVar3[0xb] = uVar1;
    puVar3[0xd] = (char)((ushort)param_5 >> 8);
    if (param_4 != 0) {
      *puVar3 = 8;
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1d614 size=50 instr=21 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c1d614(uint param_1)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  int iVar4;
  int extraout_r1;
  
  if (*(ushort *)(_DAT_00c1d648 + 4) == param_1) {
    *_DAT_00c1d648 = 0;
  }
  iVar4 = func_0x00807360();
  if (iVar4 == 0) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
    if (*(char *)(iVar4 + 2) != '\0') {
      *(undefined1 *)(iVar4 + 2) = 5;
      uVar3 = FUN_00c1d014();
      *(undefined1 *)(extraout_r1 + 1) = uVar3;
      puVar2 = _DAT_00c1d3e0;
      *_DAT_00c1d3e0 = 8;
      puVar2[2] = 1;
      puVar2[1] = 0;
      puVar2[3] = 0;
      puVar2[4] = 6;
      puVar2[5] = *(undefined1 *)(extraout_r1 + 1);
      puVar2[6] = 4;
      puVar2[7] = 0;
      uVar1 = *(undefined2 *)(extraout_r1 + 0xe);
      puVar2[8] = (char)uVar1;
      puVar2[9] = (char)((ushort)uVar1 >> 8);
      uVar1 = *(undefined2 *)(extraout_r1 + 0xc);
      puVar2[10] = (char)uVar1;
      puVar2[0xb] = (char)((ushort)uVar1 >> 8);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return uVar3;
}



//#### FUNC 00c1d678 size=26 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d678(undefined2 *param_1)

{
  undefined4 uVar1;
  
  *param_1 = 0x100;
  uVar1 = _DAT_00c1d694;
  *(undefined4 *)(param_1 + 6) = 0;
  *(undefined4 *)(param_1 + 8) = uVar1;
  *(undefined4 *)(param_1 + 10) = 0xffffffff;
  *(undefined4 *)(param_1 + 2) = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  return;
}



//#### FUNC 00c1d698 size=108 instr=42 vfp=0 callers=1

int FUN_00c1d698(undefined4 param_1,undefined2 param_2,uint param_3)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = func_0x008079fc(param_1,1);
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = FUN_00c1cfb8((undefined4 *)(iVar2 + 2),param_3);
    if (iVar3 != 0) {
      *(undefined2 *)(iVar3 + 2) = 0;
      *(undefined4 *)(iVar3 + 4) = *(undefined4 *)(iVar2 + 2);
      *(undefined2 *)(iVar3 + 8) = *(undefined2 *)(iVar2 + 6);
      *(ushort *)(iVar3 + 10) = (ushort)param_1 & 0xfff;
      if (*(ushort *)(iVar3 + 0x10) != param_3) {
        uVar1 = FUN_00c1cfd8();
        *(undefined2 *)(iVar3 + 0xc) = uVar1;
      }
      *(undefined2 *)(iVar3 + 0x12) = 0x2a0;
      *(undefined2 *)(iVar3 + 0x14) = 0x2a0;
      *(undefined2 *)(iVar3 + 0x16) = 0xffff;
      *(short *)(iVar3 + 0x10) = (short)param_3;
      *(undefined2 *)(iVar3 + 0xe) = param_2;
      FUN_00c1d678(iVar3 + 0x1c);
      *(undefined2 *)(iVar3 + 0x18) = 0;
      *(undefined1 *)(iVar3 + 0x34) = 0;
    }
  }
  return iVar3;
}



//#### FUNC 00c1d704 size=22 instr=9 vfp=0 callers=2

void FUN_00c1d704(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = func_0x00068c24(param_1,0,0x38,param_4,param_4);
  *(undefined1 *)(iVar1 + 2) = 0;
  *(undefined2 *)(iVar1 + 10) = 0xfff;
  return;
}



//#### FUNC 00c1d71a size=34 instr=15 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d71a(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_00c1d73c;
  iVar2 = 0;
  do {
    if (param_1 != 0) {
      if (*(short *)(iVar1 + iVar2 + 0xc) == *(short *)(param_1 + 0xc)) {
        FUN_00c1d704();
      }
    }
    iVar2 = iVar2 + 0x38;
  } while (iVar2 != 0x1c0);
  return;
}



//#### FUNC 00c1d812 size=76 instr=33 vfp=0 callers=1

undefined2 FUN_00c1d812(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  
  if (((param_1 << 0x1f < 0) &&
      (puVar3 = (undefined2 *)func_0x008079c0(param_2,1,param_3,param_1 << 0x1f,param_4),
      puVar3 != (undefined2 *)0x0)) && (iVar4 = FUN_00c1d698(*puVar3,0,param_1), iVar4 != 0)) {
    uVar1 = FUN_00c1d014();
    *(undefined1 *)(iVar4 + 1) = uVar1;
    *(short *)(iVar4 + 0x10) = (short)param_1;
    *(undefined1 *)(iVar4 + 2) = 1;
    iVar5 = FUN_00c1d0ec(iVar4);
    if (iVar5 == 0) {
      FUN_00c1d71a(iVar4);
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined2 *)(iVar4 + 0xc);
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c1d8e4 size=30 instr=13 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d8e4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = _DAT_00c1d904;
  iVar3 = 0;
  do {
    iVar1 = iVar3 * 0x38;
    iVar3 = iVar3 + 1;
    FUN_00c1d704(iVar1 + iVar2);
  } while (iVar3 != 8);
  *_DAT_00c1d908 = 0;
  return;
}



//#### FUNC 00c1d90c size=42 instr=16 vfp=0 callers=1

bool FUN_00c1d90c(uint param_1)

{
  bool bVar1;
  int iVar2;
  
  param_1 = param_1 & 0xfff;
  iVar2 = FUN_00c175d8(param_1);
  if ((iVar2 == 0) && (iVar2 = FUN_00c1c1fc(param_1), iVar2 == 0)) {
    iVar2 = FUN_00c180ac(param_1);
    bVar1 = iVar2 == 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}



//#### FUNC 00c1d936 size=74 instr=31 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d936(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = *(ushort *)(param_1 + 0x10);
  if (uVar1 == 3) {
    thunk_FUN_00c1c194(*(undefined2 *)(param_1 + 0xc));
  }
  else if (uVar1 < 4) {
    if (uVar1 == 1) {
      FUN_00c18402(*(undefined2 *)(param_1 + 0xc));
    }
  }
  else if (uVar1 == 0x17) {
    thunk_FUN_00c171a0(*(undefined2 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 10),param_1 + 4);
  }
  else if (uVar1 == 0x19) {
    FUN_00c162b0(*(undefined2 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 10),param_1 + 4);
  }
  iVar2 = _DAT_00c1d73c;
  iVar3 = 0;
  do {
    if (param_1 != 0) {
      if (*(short *)(iVar2 + iVar3 + 0xc) == *(short *)(param_1 + 0xc)) {
        FUN_00c1d704();
      }
    }
    iVar3 = iVar3 + 0x38;
  } while (iVar3 != 0x1c0);
  return;
}



//#### FUNC 00c1d980 size=88 instr=33 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d980(ushort param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 extraout_r3;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_lr;
  
  iVar1 = _DAT_00c1d9b8;
  param_1 = param_1 & 0xfff;
  iVar5 = 0;
  do {
    iVar4 = iVar1 + iVar5;
    if ((*(ushort *)(iVar4 + 10) == param_1) && (*(char *)(iVar4 + 2) != '\0')) {
      FUN_00c1f8c8(*(undefined2 *)(iVar4 + 0xc),0);
    }
    iVar5 = iVar5 + 0x38;
  } while (iVar5 != 0x1c0);
  FUN_00c176d0(param_1);
  puVar2 = (undefined1 *)FUN_00c1c1fc(param_1);
  if (puVar2 == (undefined1 *)0x0) {
    return;
  }
  uVar3 = 0;
  if (puVar2[0x65] != '\0') {
    FUN_00c1a1b8(*puVar2);
    uVar3 = extraout_r3;
  }
  iVar5 = func_0x00068c24(puVar2,0,0x68,uVar3,uVar3,unaff_lr);
  *(undefined1 *)(iVar5 + 0x51) = 0xff;
  *(int *)(iVar5 + 0x48) = iVar5;
  *(int *)(iVar5 + 0x68) = iVar5;
  *(int *)(iVar5 + 0x10) = iVar5;
  iVar1 = _DAT_00c1c190;
  *(undefined1 *)(iVar5 + 0xc) = 0;
  *(undefined1 *)(iVar5 + 0x18) = 0;
  *(undefined1 *)(iVar5 + 0x22) = 0;
  *(undefined1 *)(iVar5 + 0x2c) = 0;
  *(undefined1 *)(iVar5 + 0x36) = 0;
  *(undefined1 *)(iVar1 + 1) = 1;
  *(undefined2 *)(iVar5 + 0x1c) = 0x9c;
  *(undefined2 *)(iVar5 + 0x26) = 0x9c;
  *(undefined2 *)(iVar5 + 0x30) = 0x9c;
  *(undefined2 *)(iVar5 + 0x3a) = 0x9c;
  return;
}



//#### FUNC 00c1d9bc size=38 instr=17 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1d9bc(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_00c1d9e4;
  iVar2 = 0;
  do {
    if ((*(ushort *)(iVar1 + iVar2 + 0xc) == param_1) && (*(char *)(iVar1 + iVar2 + 2) != '\0')) {
      FUN_00c1f8c8(param_1,0);
    }
    iVar2 = iVar2 + 0x38;
  } while (iVar2 != 0x1c0);
  return;
}



//#### FUNC 00c1e000 size=42 instr=18 vfp=0 callers=3

int FUN_00c1e000(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = DAT_00c1e02c + iVar2 * 10;
    if (*(char *)(iVar1 + 0xa1) == '\0') {
      iVar2 = DAT_00c1e02c + iVar2 * 10 + 0xa1;
      *(undefined1 *)(iVar1 + 0xa1) = 1;
      return iVar2;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 5);
  return 0;
}



//#### FUNC 00c1e30c size=60 instr=21 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1e30c(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = _DAT_00c1e348;
  if ((param_1 & 0x7f) < 4) {
    if ((*(byte *)(_DAT_00c1e348 + 0xd3) & 0xfd) == 1) {
      iVar2 = _DAT_00c1e348 + ((param_1 & 0x7f) + 0x44) * 2;
      func_0x0002cf28();
      *(short *)(iVar1 + 0x88) = *(short *)(iVar1 + 0x88) + *(short *)(iVar2 + 2);
      *(undefined2 *)(iVar2 + 2) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return;
}



//#### FUNC 00c1e34c size=68 instr=26 vfp=0 callers=0

undefined4 FUN_00c1e34c(uint param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_10 = param_1;
  uStack_c = param_2;
  func_0x0002ab4c(&uStack_10);
  uVar1 = param_1 & 3;
  if (uVar1 == 0) {
    uStack_10._2_1_ = uStack_10._2_1_ & 1;
  }
  else {
    if (uVar1 != 1) {
      if ((uVar1 == 2) && (-1 < (char)uStack_10._1_1_)) {
        return 0x11;
      }
      goto LAB_00c1e384;
    }
    uStack_10._2_1_ = uStack_10._1_1_ & 0x40;
  }
  if (uStack_10._2_1_ == 0) {
    return 0x11;
  }
LAB_00c1e384:
  *(short *)(DAT_00c1e390 + 0x94) = (short)param_1;
  return 0;
}



//#### FUNC 00c1e408 size=32 instr=13 vfp=0 callers=1

uint FUN_00c1e408(uint param_1)

{
  uint uVar1;
  
  uVar1 = func_0x0001f9cc();
  if ((uVar1 < 3) && ((param_1 & 0x7f) < 4)) {
    uVar1 = (param_1 & 0x7f) << 8 | 0x39;
  }
  else {
    uVar1 = 0xff;
  }
  return uVar1;
}



//#### FUNC 00c1e428 size=178 instr=66 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1e428(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort *puVar4;
  uint uVar5;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_lr;
  bool bVar6;
  bool bVar7;
  
  uVar3 = FUN_00c1e408(param_2);
  *(undefined2 *)(param_1 + 10) = uVar3;
  if ((char)uVar3 != -1) {
    return;
  }
  uVar5 = (uint)*(ushort *)(param_1 + 8);
  if (uVar5 < 0xe412) {
    if ((0xe409 < uVar5) || (uVar5 == 0xe019)) goto LAB_00c1e460;
    if (uVar5 < 0xe019) goto LAB_00c1e394;
    bVar7 = 7 < uVar5 - 0xe400;
    bVar6 = uVar5 - 0xe400 == 8;
  }
  else {
    if (uVar5 == 0xe415) goto LAB_00c1e460;
    if (uVar5 < 0xe415) goto LAB_00c1e394;
    bVar7 = uVar5 != 0xe41d;
    bVar6 = uVar5 == 0xe41e;
  }
  if (bVar7 && !bVar6) {
LAB_00c1e394:
    puVar4 = (ushort *)func_0x0001fc5c(0xe455,0x3c,0x39,6,param_4,unaff_r4,unaff_r5,unaff_lr);
    bVar1 = *(byte *)(_DAT_00c1e3c4 + 0x45);
    bVar2 = *(byte *)(_DAT_00c1e3c4 + 0x46);
    puVar4[2] = (ushort)param_2;
    *puVar4 = (ushort)bVar2 | (ushort)bVar1 << 10;
    *(undefined1 *)(puVar4 + 1) = 2;
    halt_baddata();
  }
LAB_00c1e460:
  puVar4 = (ushort *)func_0x0001fc5c(0xe454,0x3c,0x39,4,param_4);
  *puVar4 = (ushort)*(byte *)(_DAT_00c1e4ac + 0x46) | (ushort)*(byte *)(_DAT_00c1e4ac + 0x45) << 10;
  *(undefined1 *)(puVar4 + 1) = 2;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1e5a4 size=6 instr=2 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c1e5a4(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c1e5fc size=74 instr=34 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1e5fc(uint param_1,undefined4 param_2,undefined1 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  
  iVar1 = _DAT_00c1e648;
  if (*(ushort *)(_DAT_00c1e648 + 0x10) == param_1) {
    iVar5 = 0;
  }
  else {
    if (*(ushort *)(_DAT_00c1e648 + 0x12) != param_1) {
      return 0xc;
    }
    iVar5 = 1;
  }
  func_0x0002cf28();
  puVar4 = *(undefined4 **)(iVar1 + 8);
  if (puVar4 == (undefined4 *)0x0) {
    uVar2 = 7;
  }
  else {
    uVar2 = *puVar4;
    *(undefined1 *)(puVar4 + 2) = param_3;
    *puVar4 = 0;
    puVar3 = *(undefined4 **)(iVar1 + (iVar5 + 2) * 4);
    puVar4[1] = param_2;
    if (puVar3 != (undefined4 *)0x0) {
      *puVar3 = puVar4;
    }
    *(undefined4 *)(iVar1 + 8) = uVar2;
    uVar2 = 0;
  }
  func_0x0002cf34();
  return uVar2;
}



//#### FUNC 00c1e650 size=58 instr=23 vfp=0 callers=0

undefined4 FUN_00c1e650(int param_1,undefined1 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  
  func_0x0002cf28();
  iVar1 = DAT_00c1e68c;
  param_1 = param_1 + 2;
  iVar5 = *(int *)(DAT_00c1e68c + param_1 * 4);
  if (iVar5 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(undefined4 *)(iVar5 + 4);
    *param_2 = *(undefined1 *)(iVar5 + 8);
    puVar3 = *(undefined4 **)(iVar1 + param_1 * 4);
    uVar2 = *puVar3;
    *puVar3 = *(undefined4 *)(iVar1 + 8);
    uVar4 = *(undefined4 *)(iVar1 + param_1 * 4);
    *(undefined4 *)(iVar1 + param_1 * 4) = uVar2;
    *(undefined4 *)(iVar1 + 8) = uVar4;
  }
  func_0x0002cf34();
  return uVar6;
}



//#### FUNC 00c1e690 size=18 instr=7 vfp=0 callers=0

void FUN_00c1e690(undefined2 param_1,int param_2,undefined1 param_3)

{
  int iVar1;
  
  iVar1 = DAT_00c1e6a4;
  *(undefined2 *)(DAT_00c1e6a4 + (param_2 + 8) * 2) = param_1;
  *(undefined1 *)(iVar1 + param_2 + 0x10) = param_3;
  return;
}



//#### FUNC 00c1e6bc size=24 instr=12 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c1e6bc(uint param_1)

{
  undefined4 uVar1;
  
  if (*(ushort *)(_DAT_00c1e6d4 + 0x10) == param_1) {
    return 0;
  }
  if (*(ushort *)(_DAT_00c1e6d4 + 0x12) == param_1) {
    uVar1 = 1;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}



//#### FUNC 00c1e8bc size=16 instr=8 vfp=0 callers=11

void FUN_00c1e8bc(undefined1 *param_1,undefined4 param_2)

{
  *param_1 = (char)param_2;
  param_1[1] = (char)((uint)param_2 >> 8);
  param_1[2] = (char)((uint)param_2 >> 0x10);
  param_1[3] = (char)((uint)param_2 >> 0x18);
  return;
}



//#### FUNC 00c1f198 size=112 instr=50 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1f198(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  int extraout_r2;
  undefined2 uVar4;
  int iVar5;
  
  *(char *)(param_1 + 0x11) = (char)*(undefined2 *)(param_1 + 0x12);
  *(char *)(param_1 + 0x12) = (char)((ushort)*(undefined2 *)(param_1 + 0x12) >> 8);
  *(undefined1 *)(param_1 + 0x13) = *(undefined1 *)(param_1 + 0x14);
  FUN_00c1e8bc(param_1 + 0x14,*(undefined4 *)(param_1 + 0x18),param_1,
               *(undefined1 *)(param_1 + 0x14),param_4);
  cVar3 = *(char *)(_DAT_00c1e91c + 7) + '\x01';
  *(char *)(_DAT_00c1e91c + 7) = cVar3;
  if (*(char *)(extraout_r2 + 0xc) == '8') {
    iVar5 = *(ushort *)(extraout_r2 + 8) - 0xe065;
    iVar2 = _DAT_00c1e920;
  }
  else {
    if (*(char *)(extraout_r2 + 0xc) != '9') {
      uVar1 = 0;
      uVar4 = 0;
      goto LAB_00c1e8fa;
    }
    iVar5 = *(ushort *)(extraout_r2 + 8) - 0xe427;
    iVar2 = _DAT_00c1e924;
  }
  iVar2 = iVar2 + iVar5 * 8;
  uVar4 = *(undefined2 *)(iVar2 + 2);
  uVar1 = (uint)*(byte *)(iVar2 + 1);
LAB_00c1e8fa:
  *(char *)(extraout_r2 + 0xe) = (char)uVar4;
  *(undefined1 *)(extraout_r2 + 0xb) = 0xe;
  *(char *)(extraout_r2 + 0xc) = (char)uVar1 + '\x03';
  *(char *)(extraout_r2 + 0xd) = cVar3;
  *(char *)(extraout_r2 + 0xf) = (char)((ushort)uVar4 >> 8);
  return uVar1 + 5;
}



//#### FUNC 00c1f3e4 size=42 instr=17 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1f3e4(int param_1)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  undefined2 uVar4;
  int iVar5;
  
  *(char *)(param_1 + 0x11) = (char)*(undefined2 *)(param_1 + 0x12);
  *(char *)(param_1 + 0x12) = (char)((ushort)*(undefined2 *)(param_1 + 0x12) >> 8);
  *(undefined1 *)(param_1 + 0x13) = *(undefined1 *)(param_1 + 0x14);
  *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(param_1 + 0x15);
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(param_1 + 0x19);
  *(undefined2 *)(param_1 + 0x1c) = *(undefined2 *)(param_1 + 0x1d);
  cVar3 = *(char *)(_DAT_00c1e91c + 7) + '\x01';
  *(char *)(_DAT_00c1e91c + 7) = cVar3;
  if (*(char *)(param_1 + 0xc) == '8') {
    iVar5 = *(ushort *)(param_1 + 8) - 0xe065;
    iVar2 = _DAT_00c1e920;
  }
  else {
    if (*(char *)(param_1 + 0xc) != '9') {
      uVar1 = 0;
      uVar4 = 0;
      goto LAB_00c1e8fa;
    }
    iVar5 = *(ushort *)(param_1 + 8) - 0xe427;
    iVar2 = _DAT_00c1e924;
  }
  iVar2 = iVar2 + iVar5 * 8;
  uVar4 = *(undefined2 *)(iVar2 + 2);
  uVar1 = (uint)*(byte *)(iVar2 + 1);
LAB_00c1e8fa:
  *(char *)(param_1 + 0xe) = (char)uVar4;
  *(undefined1 *)(param_1 + 0xb) = 0xe;
  *(char *)(param_1 + 0xc) = (char)uVar1 + '\x03';
  *(char *)(param_1 + 0xd) = cVar3;
  *(char *)(param_1 + 0xf) = (char)((ushort)uVar4 >> 8);
  return uVar1 + 5;
}



//#### FUNC 00c1f40e size=38 instr=16 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c1f40e(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  int extraout_r2;
  undefined2 uVar5;
  int iVar6;
  
  uVar1 = *(ushort *)(param_1 + 0x12);
  *(char *)(param_1 + 0x11) = (char)uVar1;
  *(char *)(param_1 + 0x12) = (char)(uVar1 >> 8);
  FUN_00c1e8bc(param_1 + 0x13,*(undefined4 *)(param_1 + 0x14),param_1,uVar1 >> 8,param_4);
  *(char *)(extraout_r2 + 0x17) = (char)*(undefined2 *)(extraout_r2 + 0x18);
  *(char *)(extraout_r2 + 0x18) = (char)((ushort)*(undefined2 *)(extraout_r2 + 0x18) >> 8);
  cVar4 = *(char *)(_DAT_00c1e91c + 7) + '\x01';
  *(char *)(_DAT_00c1e91c + 7) = cVar4;
  if (*(char *)(extraout_r2 + 0xc) == '8') {
    iVar6 = *(ushort *)(extraout_r2 + 8) - 0xe065;
    iVar3 = _DAT_00c1e920;
  }
  else {
    if (*(char *)(extraout_r2 + 0xc) != '9') {
      uVar2 = 0;
      uVar5 = 0;
      goto LAB_00c1e8fa;
    }
    iVar6 = *(ushort *)(extraout_r2 + 8) - 0xe427;
    iVar3 = _DAT_00c1e924;
  }
  iVar3 = iVar3 + iVar6 * 8;
  uVar5 = *(undefined2 *)(iVar3 + 2);
  uVar2 = (uint)*(byte *)(iVar3 + 1);
LAB_00c1e8fa:
  *(char *)(extraout_r2 + 0xe) = (char)uVar5;
  *(undefined1 *)(extraout_r2 + 0xb) = 0xe;
  *(char *)(extraout_r2 + 0xc) = (char)uVar2 + '\x03';
  *(char *)(extraout_r2 + 0xd) = cVar4;
  *(char *)(extraout_r2 + 0xf) = (char)((ushort)uVar5 >> 8);
  return uVar2 + 5;
}



//#### FUNC 00c1f4f0 size=70 instr=28 vfp=0 callers=0

undefined4 FUN_00c1f4f0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int extraout_r2;
  int extraout_r2_00;
  int extraout_r2_01;
  
  *(undefined1 *)(param_1 + 0xe) = 0xd;
  *(undefined1 *)(param_1 + 0xf) = 0x15;
  *(char *)(param_1 + 0x11) = (char)*(undefined2 *)(param_1 + 0x12);
  *(char *)(param_1 + 0x12) = (char)((ushort)*(undefined2 *)(param_1 + 0x12) >> 8);
  *(undefined1 *)(param_1 + 0x13) = *(undefined1 *)(param_1 + 0x14);
  *(undefined1 *)(param_1 + 0x14) = *(undefined1 *)(param_1 + 0x15);
  FUN_00c1e8bc(param_1 + 0x15,*(undefined4 *)(param_1 + 0x18),param_1,
               *(undefined1 *)(param_1 + 0x15),param_4);
  FUN_00c1e8bc(extraout_r2 + 0x19,*(undefined4 *)(extraout_r2 + 0x1c));
  FUN_00c1e8bc(extraout_r2_00 + 0x1d,*(undefined4 *)(extraout_r2_00 + 0x20));
  FUN_00c1e8bc(extraout_r2_01 + 0x21,*(undefined4 *)(extraout_r2_01 + 0x24));
  return 0x17;
}



//#### FUNC 00c1f5e0 size=74 instr=30 vfp=0 callers=0

undefined4 FUN_00c1f5e0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int extraout_r2;
  int extraout_r2_00;
  int extraout_r2_01;
  
  *(undefined1 *)(param_1 + 0xe) = 0x21;
  *(undefined1 *)(param_1 + 0xf) = 0x16;
  *(char *)(param_1 + 0x11) = (char)*(undefined2 *)(param_1 + 0x12);
  *(char *)(param_1 + 0x12) = (char)((ushort)*(undefined2 *)(param_1 + 0x12) >> 8);
  *(undefined1 *)(param_1 + 0x13) = *(undefined1 *)(param_1 + 0x14);
  *(undefined1 *)(param_1 + 0x14) = *(undefined1 *)(param_1 + 0x15);
  *(undefined1 *)(param_1 + 0x15) = *(undefined1 *)(param_1 + 0x16);
  FUN_00c1e8bc(param_1 + 0x16,*(undefined4 *)(param_1 + 0x18),param_1,
               *(undefined1 *)(param_1 + 0x16),param_4);
  FUN_00c1e8bc(extraout_r2 + 0x1a,*(undefined4 *)(extraout_r2 + 0x1c));
  FUN_00c1e8bc(extraout_r2_00 + 0x1e,*(undefined4 *)(extraout_r2_00 + 0x20));
  FUN_00c1e8bc(extraout_r2_01 + 0x22,*(undefined4 *)(extraout_r2_01 + 0x24));
  return 0x18;
}



//#### FUNC 00c1f73e size=22 instr=10 vfp=0 callers=0

undefined4 FUN_00c1f73e(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined1 *)(param_1 + 0xe) = 0x3b;
  *(undefined1 *)(param_1 + 0xf) = 10;
  FUN_00c1e8bc(param_1 + 0x16,*(undefined4 *)(param_1 + 0x18),param_3,10,param_4);
  return 0xc;
}



//#### FUNC 00c1f76c size=30 instr=11 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1f76c(void)

{
  undefined2 *puVar1;
  
  FUN_00c1c1d0();
  FUN_00c1c4e6();
  puVar1 = _DAT_00c1a00c;
  _DAT_00c1a00c[2] = 0;
  *puVar1 = 0;
  *(undefined1 *)(puVar1 + 1) = 0;
  return;
}



//#### FUNC 00c1f8c8 size=118 instr=49 vfp=0 callers=2

bool FUN_00c1f8c8(undefined4 param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = func_0x00807360();
  if (iVar3 != 0) {
    uVar1 = *(ushort *)(iVar3 + 0x10);
    if (uVar1 == 3) {
      FUN_00c1c380(param_1);
    }
    else if (uVar1 < 4) {
      if (uVar1 == 1) {
        FUN_00c183e6(param_1);
      }
    }
    else if (uVar1 == 0x17) {
      FUN_00c171a0(*(undefined2 *)(iVar3 + 0xc),*(undefined2 *)(iVar3 + 10),iVar3 + 4);
    }
    else if (uVar1 == 0x19) {
      FUN_00c161c8(*(undefined2 *)(iVar3 + 0xc),*(undefined2 *)(iVar3 + 10),iVar3 + 4);
    }
    if (param_2 != 0) {
      *(undefined1 *)(iVar3 + 2) = 0;
      iVar2 = FUN_00c1d466();
      if (iVar2 != 0) {
        FUN_00c1d71a(iVar3);
      }
      return iVar2 != 0;
    }
    FUN_00c1d71a();
  }
  return true;
}



//#### FUNC 00c1f926 size=36 instr=17 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c1f926(void)

{
  undefined2 *puVar1;
  
  FUN_00c1d8e4();
  *_DAT_00c1f94c = 0;
  *_DAT_00c1f950 = 0;
  puVar1 = _DAT_00c1f954;
  *_DAT_00c1f954 = 0;
  puVar1[2] = 0;
  puVar1[4] = 0;
  puVar1[6] = 0;
  puVar1[8] = 0;
  puVar1[10] = 0;
  puVar1[0xc] = 0;
  puVar1[0xe] = 0;
  return;
}



//#### FUNC 00c20000 size=36 instr=14 vfp=0 callers=1

void FUN_00c20000(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  do {
    uVar2 = uVar3 & 0xff;
    uVar1 = param_1 >> 8;
    param_1 = (param_1 & 0x7fff) << 1;
    uVar3 = uVar3 + 1;
    if ((int)((param_2 << uVar2 ^ uVar1) << 0x18) < 0) {
      param_1 = param_1 ^ 0x1021;
    }
  } while (uVar3 != 8);
  return;
}



//#### FUNC 00c20024 size=22 instr=9 vfp=0 callers=2

void FUN_00c20024(undefined4 param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  
  puVar1 = param_2 + param_3;
  for (; param_2 != puVar1; param_2 = param_2 + 1) {
    param_1 = FUN_00c20000(param_1,*param_2);
  }
  return;
}



//#### FUNC 00c20054 size=20 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c20054(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = _DAT_00c20068;
  if (*_DAT_00c20068 == 0) {
    iVar2 = func_0x000094a8(1,0,3);
    *piVar1 = iVar2;
  }
  return;
}



//#### FUNC 00c2006e size=36 instr=17 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2006e(undefined4 param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  do {
    uVar2 = uVar1 & 0xff;
    if (*(char *)(_DAT_00c20094 + uVar1 + 0x14) == '\0') goto LAB_00c20086;
    uVar1 = uVar1 + 1;
  } while (uVar1 != 0x20);
  uVar2 = 0x20;
LAB_00c20086:
  func_0x00068bc0(param_1,_DAT_00c20098,uVar2,uVar1,param_4);
  *param_2 = (char)uVar2;
  return;
}



//#### FUNC 00c2009c size=14 instr=7 vfp=0 callers=1

void FUN_00c2009c(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = DAT_00c200ac;
  *param_1 = *(undefined4 *)(DAT_00c200ac + 0x34);
  *(undefined2 *)(param_1 + 1) = *(undefined2 *)(iVar1 + 0x38);
  return;
}



//#### FUNC 00c201d8 size=296 instr=115 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c201d8(void)

{
  uint uVar1;
  
  uVar1 = *(uint *)(_DAT_00c201e8 + 0x14) | 0x10;
  *(uint *)(_DAT_00c201e8 + 0x14) = uVar1;
  func_0x00008574(0,0,0,uVar1,uVar1);
  func_0x00008574(0,1);
  func_0x00008574(1,0);
  func_0x00008574(1,1,0);
  func_0x00008574(2,0);
  func_0x00008574(2,1,0);
  func_0x00008574(3,0);
  func_0x00008574(3,1,0);
  func_0x00804234(0);
  func_0x00804234(0,1);
  func_0x00804234(1,0);
  func_0x00804234(1);
  func_0x00804234(2,0);
  func_0x00804234(2,1);
  func_0x00804234(3,0);
  func_0x00804234(3,1);
  func_0x0000853e(1,0);
  func_0x0000853e(2,0);
  func_0x0000853e(3,0);
  func_0x0000853e(1,_DAT_00c201cc,0);
  func_0x0000853e(2,_DAT_00c201d0,_DAT_00c201d4 + _DAT_00c201d0);
  func_0x00008574(0,0,1);
  func_0x00008574(0,1);
  func_0x00008574(1,0);
  func_0x00008574(1,1);
  func_0x00008574(2,0,1);
  func_0x00008574(2,1);
  func_0x00806338(0x28,0);
  func_0x008062e8(0x28);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2023c size=66 instr=30 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2023c(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined1 auStack_80 [48];
  undefined4 auStack_50 [16];
  
  iVar1 = _DAT_00c20280;
  func_0x00804030(auStack_80,*(undefined4 *)(_DAT_00c20280 + 8),0x30);
  puVar4 = param_1 + 0x10;
  puVar3 = auStack_50;
  do {
    uVar2 = param_1[1];
    *puVar3 = *param_1;
    puVar3[1] = uVar2;
    puVar3 = puVar3 + 2;
    param_1 = param_1 + 2;
  } while (param_1 != puVar4);
  if (_DAT_00c20284 <= *(uint *)(iVar1 + 8)) {
    func_0x00804092(auStack_80,*(uint *)(iVar1 + 8),0x70,1,1);
  }
  return;
}



//#### FUNC 00c20288 size=14 instr=5 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c20288(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c202c0 size=82 instr=32 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c202c0(undefined1 param_1)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_80 [38];
  undefined2 uStack_5a;
  undefined1 uStack_58;
  undefined1 uStack_57;
  
  iVar1 = _DAT_00c20314;
  func_0x00804030(auStack_80,*(undefined4 *)(_DAT_00c20314 + 8),0x70);
  uStack_5a = 0xaa55;
  uStack_57 = 0xbb;
  uStack_58 = param_1;
  iVar2 = FUN_00c4cee4();
  if (iVar2 != 0) {
    FUN_00c4d20c(100);
  }
  if (_DAT_00c20318 <= *(uint *)(iVar1 + 8)) {
    func_0x00804092(auStack_80,*(uint *)(iVar1 + 8),0x70,1,1);
  }
  if (iVar2 != 0) {
    FUN_00c4d264(100);
  }
  return;
}



//#### FUNC 00c2032e size=28 instr=10 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2032e(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  func_0x00806338(1,8,param_3,param_4,param_4);
  func_0x00000d84(1,_DAT_00c2034c);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2037e size=42 instr=14 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2037e(void)

{
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined4 unaff_lr;
  
  FUN_00c2032e();
  func_0x00806338(2,8,extraout_r2,in_r3,in_r3,unaff_lr);
  func_0x00000d84(2,_DAT_00c20374);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2038c size=26 instr=8 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c2038c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  func_0x008042ce(0x12000,0,param_3,param_4,param_4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c203dc size=24 instr=8 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c203dc(void)

{
  func_0x00000e94(3);
  func_0x0000104c(0x12);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c20406 size=48 instr=15 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c20406(int param_1)

{
  if (param_1 == 0) {
    func_0x008042ce(0x12000,0x780);
    func_0x00804306(0x12000,0);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  FUN_00c2038c();
  return;
}



//#### FUNC 00c20466 size=128 instr=44 vfp=0 callers=5

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c20454: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c20458) */
/* WARNING: Removing unreachable block (ram,0x008042ea) */
/* WARNING: Removing unreachable block (ram,0x00c2043c) */

void FUN_00c20466(uint param_1)

{
  byte *pbVar1;
  
  pbVar1 = DAT_00c2049c;
  if (*DAT_00c2049c == param_1) {
    return;
  }
  *DAT_00c2049c = (byte)param_1;
  pbVar1[0xe] = 0;
  if (param_1 == 1) {
    FUN_00c2038c();
    func_0x008042ce(0x11800,0);
  }
  else {
    if (param_1 == 2) {
      FUN_00c20406();
    }
    func_0x008042ce(0x11800,0x780);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c204a0 size=134 instr=51 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c204a0(void)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  
  FUN_00c203dc();
  piVar2 = _DAT_00c20530;
  puVar1 = _DAT_00c2052c;
  func_0x00068912(_DAT_00c20528);
  func_0x00068912(_DAT_00c20534);
  iVar3 = _DAT_00c20538;
  *puVar1 = 0;
  puVar1[0x10] = 0;
  *(undefined1 *)(iVar3 + 4) = 0;
  *(undefined1 *)(iVar3 + 5) = 0;
  FUN_00c20466(1);
  func_0x00068994(0x12000,0x8010);
  func_0x00068994(0x11800,0x8010);
  if (*piVar2 == 0) {
    iVar3 = func_0x00008c0c(_DAT_00c20544,(uint)(*_DAT_00c2053c * 100) / 1000,1,1,_DAT_00c20540);
    *piVar2 = iVar3;
    if (iVar3 != 0) {
      uVar4 = func_0x0000a38c();
      func_0x00008c46(iVar3,1,uVar4,0,10);
    }
  }
  *(undefined4 *)(puVar1 + 8) = 0xffffffff;
  return;
}



//#### FUNC 00c2055e size=66 instr=26 vfp=0 callers=0

void FUN_00c2055e(int *param_1)

{
  int iVar1;
  
  iVar1 = *DAT_00c20590;
  *param_1 = iVar1 + 0x32;
  *(undefined4 *)(iVar1 + 0x2c) = 0x7f007f;
  func_0x0080b85c(DAT_00c20594);
  *DAT_00c20598 = DAT_00c2059c;
  func_0x0080b880();
  thunk_EXT_FUN_000069a0(DAT_00c205a0);
  *DAT_00c49cac = 0;
  *DAT_00c49cb0 = 0;
  *DAT_00c49cb4 = 1;
  return;
}



//#### FUNC 00c205f0 size=74 instr=27 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c205f0(void)

{
  int iVar1;
  
  FUN_00c498f0();
  func_0x000689aa(0x12000,0);
  func_0x00804306(0x12000,5);
  func_0x008042ce(0x12000,0);
  FUN_00c20466(1);
  iVar1 = _DAT_00c2063c;
  *(undefined1 *)(_DAT_00c2063c + 0xe) = 0;
  *(undefined1 *)(iVar1 + 0xd) = 0;
  if (*_DAT_00c20640 != 0) {
    func_0x00008c46(*_DAT_00c20640,3,0,0,10);
  }
  return;
}



//#### FUNC 00c20644 size=2 instr=1 vfp=0 callers=1

void FUN_00c20644(void)

{
  return;
}



//#### FUNC 00c2068c size=22 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2068c(void)

{
  *(undefined1 *)(_DAT_00c206a4 + 0xd) = 0;
  *_DAT_00c206ac = _DAT_00c206b0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c206b4 size=58 instr=19 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c206b4(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  FUN_00c2068c();
  func_0x00000ea0(3);
  piVar1 = _DAT_00c498ec;
  func_0x0000f22e(5);
  func_0x00000e94(3);
  if (*piVar1 == 0) {
    iVar2 = func_0x00068cce(0x274);
    *piVar1 = iVar2;
  }
  piVar1 = DAT_00c2a1c8;
  if (*DAT_00c2a1c4 == '\0') {
    *DAT_00c2a1c4 = '\x01';
    puVar3 = (undefined4 *)*piVar1;
    puVar3[4] = DAT_00c2a1cc;
    puVar3[5] = DAT_00c2a1d0;
    puVar3[6] = DAT_00c2a1d4;
    puVar3[7] = DAT_00c2a1d8;
    puVar3[8] = DAT_00c2a1dc;
    puVar3[9] = DAT_00c2a1e0;
    puVar3[10] = DAT_00c2a1e4;
    *puVar3 = DAT_00c2a1e8;
    puVar3[1] = DAT_00c2a1ec;
    puVar3[2] = DAT_00c2a1f0;
    puVar3[3] = DAT_00c2a1f4;
    FUN_00c20758();
    iVar2 = *piVar1;
    FUN_00c2077c(iVar2,iVar2 + 0x10);
    FUN_00c207fc();
    *(undefined4 *)(DAT_00c2a1f8 + 8) = DAT_00c2a1fc;
    FUN_00c20708(0x5555);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c20708 size=6 instr=3 vfp=0 callers=1

void FUN_00c20708(undefined2 param_1)

{
  *DAT_00c20710 = param_1;
  return;
}



//#### FUNC 00c20714 size=12 instr=5 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c20714(void)

{
  *(uint *)(_DAT_00c20720 + 0xc) = *(uint *)(_DAT_00c20720 + 0xc) & 0xbfffffff;
  return;
}



//#### FUNC 00c20758 size=26 instr=10 vfp=0 callers=1

void FUN_00c20758(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar4;
  undefined4 *puVar3;
  
  puVar1 = DAT_00c20778 + 5;
  puVar2 = (undefined4 *)(*(int *)(DAT_00c20774 + 0x20) + 0x10);
  puVar3 = DAT_00c20778;
  do {
    puVar4 = puVar3 + 1;
    *puVar2 = *puVar3;
    puVar2 = puVar2 + 1;
    puVar3 = puVar4;
  } while (puVar4 != puVar1);
  return;
}



//#### FUNC 00c2077c size=86 instr=35 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c2077c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00c207d8;
  iVar1 = DAT_00c207d4;
  func_0x00068c24(DAT_00c207d4,0,0x228,param_4,param_4);
  *(undefined4 *)(iVar1 + 0x224) = DAT_00c207dc;
  func_0x00005d20(iVar1,iVar2,0);
  *(undefined4 *)(iVar2 + 0x1c) = DAT_00c207e0;
  iVar1 = DAT_00c207e4;
  *(undefined4 *)(DAT_00c207e4 + 8) = DAT_00c207e8;
  *(undefined4 *)(iVar1 + 0x1c) = DAT_00c207ec;
  func_0x00068074(param_1,param_2);
  *DAT_00c207f0 = DAT_00c207f4;
  *DAT_00c207f8 = 0x119;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c207fc size=12 instr=6 vfp=0 callers=1

void FUN_00c207fc(void)

{
  int iVar1;
  
  iVar1 = DAT_00c20808;
  *(undefined4 *)(DAT_00c20808 + 0x14) = DAT_00c2080c;
  *(undefined4 *)(iVar1 + 0x10) = DAT_00c20810;
  return;
}



//#### FUNC 00c20978 size=344 instr=120 vfp=1 callers=6

void FUN_00c20978(uint param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int local_1c;
  int local_18 [2];
  
  iVar1 = *DAT_00c20ad8;
  local_18[0] = 0;
  local_18[1] = 0;
  if (iVar1 == 0) {
    return;
  }
  local_1c = param_2;
  switch(param_1) {
  case 1:
    if (*(char *)(iVar1 + 0xf6) == '\x02') {
      FUN_00c20978(5,0xffffffff);
    }
    if (*(char *)(iVar1 + 0xf6) == '\x01') {
      return;
    }
    local_18[0] = 1;
    *(undefined1 *)(iVar1 + 0xf6) = 3;
    FUN_00c21184();
    FUN_00c21176();
    break;
  default:
    goto switchD_00c20990_caseD_2;
  case 3:
    local_1c = 0;
    func_0x00009a94(*(undefined4 *)(iVar1 + 0xf0),0xffffffff,param_1 - 1,0,param_1);
    if (*(int *)(iVar1 + 0xe0) != 0) {
      FUN_00c21156(*(int *)(iVar1 + 0xe0),1,&local_1c);
    }
    func_0x00009a54(*(undefined4 *)(iVar1 + 0xf0));
    if (local_1c == 2) {
      local_18[0] = local_1c;
      *(undefined1 *)(iVar1 + 0xf6) = 3;
      func_0x000099a0(*(undefined4 *)(iVar1 + 0xe8),local_18,0xffffffff);
      iVar2 = 0x191;
      while ((*(char *)(iVar1 + 0xf6) != '\0' && (iVar2 = iVar2 + -1, iVar2 != 0))) {
        func_0x0000f250(1);
      }
    }
    *(undefined1 *)(iVar1 + 0xf6) = 3;
    local_18[0] = 3;
    FUN_00c21184();
    goto LAB_00c20a60;
  case 4:
    if (*(char *)(iVar1 + 0xf6) == '\x01') {
      FUN_00c20978(3,0xffffffff);
    }
    if (*(char *)(iVar1 + 0xf6) == '\x02') {
      return;
    }
    local_18[0] = 4;
    *(undefined1 *)(iVar1 + 0xf6) = 3;
    FUN_00c499d2();
    param_1 = 2;
    break;
  case 5:
    func_0x0000f250(0x32);
    local_18[0] = 5;
    *(undefined1 *)(iVar1 + 0xf6) = 3;
    FUN_00c499d4();
LAB_00c20a60:
    param_1 = 0;
    break;
  case 6:
    func_0x00009a94(*(undefined4 *)(iVar1 + 0xf0),0xffffffff,param_1 - 1,0,param_1);
    if (*(char *)(iVar1 + 0xf6) == '\x02') {
      local_1c = FUN_00c230f2(param_2);
      if (*(int *)(iVar1 + 0xe4) != 0) {
        FUN_00c499e6(*(int *)(iVar1 + 0xe4),4,&local_1c);
      }
    }
    func_0x00009a54(*(undefined4 *)(iVar1 + 0xf0));
    return;
  case 7:
    *(short *)(iVar1 + 0xf4) = (short)param_2;
    goto switchD_00c20990_caseD_2;
  }
  func_0x000099a0(*(undefined4 *)(iVar1 + 0xe8),local_18,0xffffffff);
  for (; (*(byte *)(iVar1 + 0xf6) != param_1 && (param_2 != 0)); param_2 = param_2 + -1) {
    func_0x0000f250(1);
  }
switchD_00c20990_caseD_2:
  return;
}



//#### FUNC 00c20adc size=138 instr=55 vfp=0 callers=1

void FUN_00c20adc(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  piVar1 = DAT_00c20b68;
  if (*DAT_00c20b68 == 0) {
    iVar2 = func_0x000094a8(1,0,3);
    *piVar1 = iVar2;
    if (iVar2 == 0) {
      return;
    }
  }
  iVar2 = func_0x00068cc6(0xf8);
  if (iVar2 != 0) {
    func_0x00068c24(iVar2,0,0xf8);
    uVar3 = func_0x000094a8(10,8,0);
    *(undefined4 *)(iVar2 + 0xe8) = uVar3;
    uVar3 = func_0x000094f4(1);
    *(undefined4 *)(iVar2 + 0xf0) = uVar3;
    iVar4 = func_0x00008ed0(DAT_00c20b70,DAT_00c20b6c,0x100,iVar2,6,iVar2 + 0xec,0,0);
    if (iVar4 != 0) {
      *DAT_00c20b74 = *(undefined4 *)(iVar2 + 0xec);
      *DAT_00c20b78 = iVar2;
      return;
    }
    func_0x00068cca(iVar2);
  }
  if (*piVar1 != 0) {
    func_0x000097fc();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c20b7c size=138 instr=52 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c20b7c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 uVar6;
  int iVar7;
  int iVar8;
  
  piVar1 = _DAT_00c20c08;
  iVar7 = *_DAT_00c20c08;
  if (iVar7 == 0) {
    return;
  }
  if (*(char *)(iVar7 + 0xf6) == '\x01') {
    uVar3 = 3;
    uVar6 = 1;
  }
  else {
    if (*(char *)(iVar7 + 0xf6) != '\x02') goto LAB_00c20b94;
    uVar3 = 5;
    uVar6 = 2;
  }
  FUN_00c20978(uVar3,0,param_3,uVar6,param_4);
LAB_00c20b94:
  do {
    func_0x0000a5cc(1);
  } while (*(char *)(iVar7 + 0xf6) != '\0');
  if (*(int *)(iVar7 + 0xe8) != 0) {
    func_0x000097fc();
  }
  if (*(int *)(iVar7 + 0xf0) != 0) {
    func_0x000097fc();
  }
  if (*(int *)(iVar7 + 0xec) != 0) {
    func_0x00009084();
    iVar4 = func_0x00804188();
    iVar8 = 10000;
    while ((iVar5 = func_0x00804188(), iVar5 == iVar4 && (iVar8 = iVar8 + -1, iVar8 != 0))) {
      func_0x0000f250(1);
    }
  }
  piVar2 = _DAT_00c20c0c;
  *piVar1 = 0;
  func_0x00068cca(iVar7);
  if (*piVar2 != 0) {
    func_0x000097fc();
    *piVar2 = 0;
  }
  return;
}



//#### FUNC 00c20c10 size=10 instr=4 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c20c10(void)

{
  return *(undefined1 *)(*_DAT_00c20c1c + 0xf6);
}



//#### FUNC 00c20c20 size=6 instr=2 vfp=0 callers=0

undefined4 FUN_00c20c20(void)

{
  return 0x4000;
}



//#### FUNC 00c20c26 size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c20c26(void)

{
  return 0;
}



//#### FUNC 00c20c98 size=94 instr=32 vfp=0 callers=0

undefined4 FUN_00c20c98(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_10;
  undefined4 uStack_c;
  
  iStack_10 = param_1;
  uStack_c = param_2;
  iVar1 = FUN_00c4cfb0(2);
  if (iVar1 < 0) {
    uVar2 = 0xffffffff;
  }
  else {
    iVar1 = FUN_00c499ea();
    *(bool *)(param_1 + 0x72) = iVar1 != 0;
    iVar1 = FUN_00c4cee4();
    if (iVar1 != 0) {
      *(byte *)(param_1 + 0x72) = *(byte *)(param_1 + 0x72) & 0xfe;
    }
    *(undefined2 *)(param_1 + 0x70) = 0x101;
    FUN_00c49c58(&iStack_10,&uStack_c);
    func_0x000352a0(iStack_10,uStack_c);
    uVar2 = FUN_00c4ced8();
    *(undefined4 *)(param_1 + 0x68) = uVar2;
    uVar2 = FUN_00c4cf08();
    *(undefined4 *)(param_1 + 0x6c) = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c20cf6 size=120 instr=48 vfp=0 callers=1

undefined4 FUN_00c20cf6(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined1 *)(param_1 + 0x1d) = 1;
  if (param_1[0x1a] != 0) {
    FUN_00c240e4(param_1[0x1a],2,1,param_4,param_4);
    FUN_00c240d4(param_1[0x1a]);
  }
  if (*(char *)((int)param_1 + 0x73) == '\x05') {
    if (param_1[1] == 0) goto LAB_00c20d24;
    FUN_00c4b6d4();
  }
  else {
    if (param_1[1] == 0) goto LAB_00c20d24;
    FUN_00c4b86c();
  }
  param_1[1] = 0;
LAB_00c20d24:
  if (param_1[0xd] != 0) {
    func_0x000490fa();
    param_1[0xd] = 0;
  }
  if (param_1[0x16] != 0) {
    func_0x000632b8();
    param_1[0x16] = 0;
  }
  if (param_1[0x17] != 0) {
    func_0x0003537c();
    param_1[0x17] = 0;
  }
  if (*param_1 != 0) {
    func_0x0003537c();
    *param_1 = 0;
  }
  *(undefined1 *)(param_1 + 0x1d) = 0;
  FUN_00c4cfd0(2);
  return 0;
}



//#### FUNC 00c20d6e size=540 instr=201 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c20d6e(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined4 *puVar4;
  undefined4 uStack_28;
  undefined4 uStack_24;
  int3 iStack_20;
  undefined1 uStack_1d;
  undefined4 uStack_1c;
  
  iVar1 = func_0x00831444();
  if (iVar1 < 0) {
    return iVar1;
  }
  if (*_DAT_00c20f8c == '\x02') {
    uVar3 = 5;
  }
  else {
    uVar3 = 8;
  }
  *(undefined1 *)((int)param_1 + 0x73) = uVar3;
  if (*(char *)((int)param_1 + 0x73) == '\x05') {
    uVar2 = 700;
  }
  else {
    uVar2 = 0x77;
  }
  uVar2 = func_0x000352c8(uVar2);
  *param_1 = uVar2;
  do {
    do {
      iVar1 = func_0x008056fc(param_1,*param_1,param_1 + 10);
    } while (iVar1 == -1);
    if (iVar1 == -2) {
      return -2;
    }
    if (*(char *)((int)param_1 + 0x73) == '\x05') {
      iVar1 = FUN_00c4b6ec(0);
      param_1[1] = iVar1;
      if (iVar1 == 0) {
        return -2;
      }
      FUN_00c4b72c(iVar1,*param_1,*(undefined2 *)(param_1 + 0xc),param_1 + 2);
      param_1[0x18] = 0x400;
      param_1[7] = (uint)*(ushort *)(param_1 + 0xc);
      goto LAB_00c20df2;
    }
    func_0x000402e0(*param_1,param_1 + 2);
    FUN_00c4b8d8(*param_1,param_1 + 0x18);
  } while (param_1[7] == 0);
  iVar1 = FUN_00c4b890(param_1 + 2);
  param_1[1] = iVar1;
  if (iVar1 == 0) {
    return -2;
  }
LAB_00c20df2:
  puVar4 = param_1 + 0xe;
  FUN_00c24694(puVar4);
  FUN_00c2469c(puVar4,param_1[5],2,param_1[6]);
  FUN_00c246a8(puVar4,0,300);
  FUN_00c4cfe8(0x100);
  if ((int)((uint)*(byte *)((int)param_1 + 0x72) << 0x1e) < 0) {
    if (param_1[5] != 48000) {
      uVar3 = 2;
    }
    else {
      uStack_28 = 3;
      uVar3 = 0x80;
    }
    if (param_1[5] != 48000) {
      uStack_28._0_1_ = uVar3;
    }
    uStack_28 = (uint)CONCAT12(1,CONCAT11(3,(undefined1)uStack_28));
    uStack_24 = CONCAT13((char)((uint)uStack_24 >> 0x18),0x2000);
    iVar1 = func_0x0004911c(&uStack_28);
    param_1[0xd] = iVar1;
    if (iVar1 == 0) goto LAB_00c20f64;
  }
  if ((int)((uint)*(byte *)((int)param_1 + 0x72) << 0x1f) < 0) {
    uStack_28 = param_1[0x18];
    uStack_24 = param_1[5];
    _iStack_20 = param_1[6];
    uStack_1c = 1;
    iVar1 = func_0x00063374(&uStack_28);
    param_1[0x16] = iVar1;
    if (iVar1 != 0) goto LAB_00c20e8e;
  }
  else {
LAB_00c20e8e:
    iVar1 = func_0x000352c8(param_1[0x18] << 2);
    param_1[0x17] = iVar1;
    if (iVar1 != 0) {
      uStack_24 = param_1[5];
      uStack_28 = CONCAT31(uStack_28._1_3_,2);
      _iStack_20 = CONCAT13(2,(uint3)(byte)param_1[6] << 0x10);
      _iStack_20 = CONCAT22(stack0xffffffe2,0xc00);
      iVar1 = FUN_00c240c2(param_1[0x1a],&uStack_28);
      if (-1 < iVar1) {
        FUN_00c240e4(param_1[0x1a],1);
        iVar1 = func_0x00831498(param_1,((uint)*(ushort *)(param_1 + 0x19) * param_1[5]) /
                                        (uint)(param_1[0x18] * 1000),param_1 + 10);
        if (iVar1 < 0) {
          return iVar1;
        }
        iVar1 = FUN_00c4cee4();
        if (iVar1 != 0) {
          param_1[0x12] = _DAT_00c20f90;
          return 0;
        }
        uVar2 = _DAT_00c20f90;
        if ((int)param_1[5] % 8000 != 0) {
          uVar2 = _DAT_00c20f94;
        }
        param_1[0x12] = uVar2;
        return 0;
      }
      func_0x0003537c(param_1[0x17]);
      param_1[0x17] = 0;
    }
    if (param_1[0x16] != 0) {
      func_0x000632b8();
      param_1[0x16] = 0;
    }
  }
  if (param_1[0xd] != 0) {
    func_0x000490fa();
    param_1[0xd] = 0;
  }
LAB_00c20f64:
  if (*(char *)((int)param_1 + 0x73) == '\x05') {
    if (param_1[1] == 0) {
      return -2;
    }
    FUN_00c4b6d4();
  }
  else {
    if (param_1[1] == 0) {
      return -2;
    }
    FUN_00c4b86c();
  }
  param_1[1] = 0;
  return -2;
}



//#### FUNC 00c210d0 size=134 instr=47 vfp=0 callers=0

undefined4 FUN_00c210d0(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (*(char *)(param_1 + 0x74) == '\x02') {
    iVar1 = func_0x008059f8();
    if (*(uint *)(param_1 + 0x14) != 0) {
      FUN_00c246a8(param_1 + 0x38,1,
                   (uint)(*(int *)(param_1 + 0x60) * 1000 * iVar1) / *(uint *)(param_1 + 0x14));
      FUN_00c4cfe8(0x100);
      FUN_00c49aa8();
      uVar3 = func_0x008058e0(param_1);
      goto LAB_00c210de;
    }
  }
  uVar3 = 0;
LAB_00c210de:
  iVar1 = FUN_00c4cee4();
  if (iVar1 == 0) {
    func_0x0000f1b6();
    iVar1 = func_0x0000f1a8();
    do {
      iVar2 = (**(code **)(*(int *)(param_1 + 0x6c) + 0x10))();
      if (iVar2 != 2) break;
      func_0x0000f250();
      func_0x0000f1b6();
      iVar2 = func_0x0000f1a8();
    } while ((uint)(iVar2 - iVar1) < 0x3e9);
  }
  FUN_00c4d004(0x100);
  FUN_00c20cf6(param_1);
  return uVar3;
}



//#### FUNC 00c21156 size=26 instr=11 vfp=0 callers=1

undefined4 FUN_00c21156(int param_1,int param_2,uint *param_3)

{
  if (param_2 == 1) {
    *param_3 = (uint)*(byte *)(param_1 + 0x74);
  }
  else if (param_2 == 2) {
    *(short *)(param_1 + 100) = (short)param_3;
  }
  return 0;
}



//#### FUNC 00c21176 size=8 instr=4 vfp=0 callers=1

void FUN_00c21176(void)

{
  *DAT_00c21180 = 1;
  return;
}



//#### FUNC 00c21184 size=24 instr=9 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c21184(void)

{
  *DAT_00c2119c = 0;
  FUN_00c4d438();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c22000 size=72 instr=26 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c22000(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint *puVar1;
  int iVar2;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_c = param_2;
  uStack_8 = param_3;
  func_0x00000e94(1);
  func_0x00000e94(5);
  func_0x00000e94(2);
  func_0x0000104c(0x13);
  iVar2 = func_0x008047bc();
  puVar1 = _DAT_00c2204c;
  if (iVar2 == _DAT_00c22048) {
    *_DAT_00c2204c = *_DAT_00c2204c | 0x100;
    puVar1[0x10] = puVar1[0x10] | 5;
  }
  uStack_c = 0xb;
  FUN_00c22c40(&uStack_c);
  return;
}



//#### FUNC 00c22054 size=114 instr=41 vfp=0 callers=2

undefined4 FUN_00c22054(uint param_1)

{
  if (param_1 == 16000) {
    return 0x300;
  }
  if (param_1 < 0x3e81) {
    if (param_1 == 0x2b11) {
      return 0x200;
    }
    if (param_1 == 12000) {
      return 0x100;
    }
    if (param_1 == 8000) {
      return 0;
    }
  }
  else {
    if (param_1 == 24000) {
      return 0x400;
    }
    if (param_1 < 0x5dc1) {
      if (param_1 == 0x5622) {
        return 0x500;
      }
    }
    else {
      if (param_1 == 32000) {
        return 0x600;
      }
      if (param_1 == 0xac44) {
        return 0x800;
      }
    }
  }
  return 0x700;
}



//#### FUNC 00c22130 size=178 instr=72 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c22130(void)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  
  piVar2 = _DAT_00c221e8;
  puVar1 = _DAT_00c221e4;
  *_DAT_00c221e4 = *_DAT_00c221e4 | 2;
  iVar8 = _DAT_00c221f4;
  iVar4 = _DAT_00c221f0;
  iVar3 = _DAT_00c221ec;
  *(uint *)(_DAT_00c221ec + 0x40) = *(uint *)(_DAT_00c221ec + 0x40) | 2;
  puVar1[2] = puVar1[2] & 0xffe0ffff | piVar2[1];
  *(uint *)(iVar3 + 0x40) = *(uint *)(iVar3 + 0x40) & 0xffffff07 | piVar2[3];
  iVar5 = _DAT_00c221f8;
  *(uint *)(iVar4 + 4) = *(uint *)(iVar4 + 4) & 0xfffeffff;
  *(uint *)(iVar5 + 4) = *(uint *)(iVar5 + 4) & 0xfffeffff;
  iVar6 = _DAT_00c221fc;
  *(uint *)(_DAT_00c221fc + 4) = *(uint *)(_DAT_00c221fc + 4) & 0xfffeffff;
  *(uint *)(iVar8 + 4) = *(uint *)(iVar8 + 4) & 0xfffeffff;
  *(uint *)(iVar8 + 0x24) = *(uint *)(iVar8 + 0x24) & 0xfffeffff;
  puVar1[4] = puVar1[4] & 0xefffefff;
  *(undefined2 *)(piVar2 + 5) = 0;
  *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) | 0x3f;
  uVar7 = _DAT_00c22200;
  iVar8 = *piVar2;
  if (iVar8 << 0x1e < 0) {
    *(undefined4 *)(iVar4 + 0xc) = _DAT_00c22200;
    *(undefined4 *)(iVar5 + 0xc) = uVar7;
    *(undefined4 *)(iVar6 + 0xc) = uVar7;
    *(uint *)(iVar3 + 0x10) = *(uint *)(iVar3 + 0x10) | 0xe38e00;
    *(uint *)(iVar3 + 4) = *(uint *)(iVar3 + 4) | 0x888000;
  }
  if (iVar8 << 0x1f < 0) {
    _DAT_00c221e4[7] = _DAT_00c221e4[7] & 0xffffff30 | 0x87;
  }
  return 0;
}



//#### FUNC 00c22224 size=122 instr=47 vfp=0 callers=2

undefined4
FUN_00c22224(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint extraout_r2;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined8 uVar7;
  
  puVar1 = DAT_00c222a0;
  uVar7 = FUN_00c22054(*param_1,*param_1,*DAT_00c222a0 & 0xfffff0ff,param_4,param_4);
  *puVar1 = (uint)uVar7 | extraout_r2;
  uVar3 = DAT_00c222a8;
  if ((uint)((ulonglong)uVar7 >> 0x20) % 8000 == 0) {
    uVar3 = DAT_00c222a4;
  }
  FUN_00c4824c(uVar3);
  func_0x0000104c(0);
  puVar2 = DAT_00c222a0;
  uVar5 = puVar1[2];
  uVar6 = uVar5 & 0xfffffffb;
  if (param_1[1] == 2) {
    uVar4 = 4;
  }
  else {
    uVar4 = 0;
  }
  if (param_1[2] == 1) {
    uVar6 = uVar5 & 0xfffffff9;
  }
  uVar4 = uVar6 | 0x80 | uVar4;
  if (param_1[2] != 1) {
    uVar4 = uVar4 | 2;
  }
  DAT_00c222a0[2] = uVar4 & 0xffe0ffff | *(int *)(DAT_00c222ac + 4) << 0x10;
  *puVar2 = *puVar2 | 0xc;
  return 0;
}



//#### FUNC 00c222b0 size=48 instr=20 vfp=0 callers=1

undefined4 FUN_00c222b0(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00c222e4;
  if (-1 < *DAT_00c222e0 << 0x1c) {
    *DAT_00c222e4 = *DAT_00c222e4 & 0xfffffff3;
    *puVar1 = *puVar1 | 1;
    *puVar1 = *puVar1 & 0xfffffffe;
  }
  DAT_00c222e4[2] = DAT_00c222e4[2] & 0xffffff7f;
  return 0;
}



//#### FUNC 00c222e8 size=204 instr=76 vfp=0 callers=2

undefined4 FUN_00c222e8(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = DAT_00c223b4;
  if ((DAT_00c223b4[2] & 0x300) != 0) {
    return 0;
  }
  func_0x0000f212(500);
  uVar3 = DAT_00c223bc;
  iVar2 = DAT_00c223b8;
  *puVar1 = *puVar1 | 0x40000000;
  puVar1[3] = puVar1[3] | 1;
  puVar1[2] = puVar1[2] | 1;
  puVar1[2] = puVar1[2] | 2;
  func_0x0000f212(500);
  puVar1[2] = puVar1[2] | 0x38e000;
  puVar1[2] = puVar1[2] | 0x100;
  puVar1[2] = puVar1[2] | 0x200;
  puVar1[2] = puVar1[2] | 0x80;
  puVar1[2] = puVar1[2] | 0x800;
  puVar1[2] = puVar1[2] | 0x20000;
  func_0x0000f212(200);
  puVar1[2] = puVar1[2] | 0x1000;
  puVar1[2] = puVar1[2] | 0x40000;
  uVar4 = 7;
  uVar5 = 7;
  do {
    uVar6 = (uint)*(byte *)(iVar2 + 0x15);
    if (*(byte *)(iVar2 + 0x14) == uVar5) {
      if (uVar4 == uVar6) {
        return 0;
      }
LAB_00c22394:
      uVar6 = uVar4 - 1 & 0xff;
    }
    else {
      uVar5 = uVar5 - 1 & 0xff;
      if (uVar4 != uVar6) goto LAB_00c22394;
    }
    uVar4 = uVar6;
    func_0x0000f212(800);
    puVar1[2] = uVar4 << 0xd | uVar5 << 0x13 | puVar1[2] & uVar3;
  } while( true );
}



//#### FUNC 00c22462 size=224 instr=99 vfp=0 callers=2

undefined4
FUN_00c22462(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  uint *puVar5;
  undefined4 uVar6;
  uint extraout_r2;
  uint uVar7;
  undefined8 uVar8;
  
  puVar3 = DAT_00c2254c;
  puVar2 = DAT_00c22548;
  puVar1 = DAT_00c22544;
  *DAT_00c2254c = 0;
  *puVar1 = 0;
  *puVar2 = 0;
  iVar4 = DAT_00c22550;
  if (param_1[2] == 3) {
    *puVar3 = 1;
    if (*(char *)(iVar4 + 0x12) == '\0') {
      *puVar1 = 1;
    }
    else {
      *puVar1 = 5;
    }
    if (*(char *)(iVar4 + 0x13) == '\0') goto LAB_00c224ba;
LAB_00c2248e:
    uVar6 = 5;
  }
  else {
    uVar7 = (uint)*(byte *)(DAT_00c22550 + 0x10);
    if (((int)(uVar7 << 0x1f) < 0) || ((int)((uint)*(byte *)(DAT_00c22550 + 0x11) << 0x1f) < 0)) {
      *puVar3 = 1;
    }
    if (((int)(uVar7 << 0x1e) < 0) || ((int)((uint)*(byte *)(iVar4 + 0x11) << 0x1e) < 0)) {
      uVar6 = 1;
LAB_00c224b4:
      *DAT_00c22544 = uVar6;
    }
    else if (*(char *)(iVar4 + 0x12) != '\0') {
      uVar6 = 5;
      goto LAB_00c224b4;
    }
    if (-1 < (int)(uVar7 << 0x1d)) {
      if (*(char *)(iVar4 + 0x13) == '\0') goto LAB_00c224d2;
      goto LAB_00c2248e;
    }
LAB_00c224ba:
    uVar6 = 1;
  }
  *puVar2 = uVar6;
LAB_00c224d2:
  puVar5 = DAT_00c22554;
  *DAT_00c22554 = *DAT_00c22554 | 0x15;
  puVar5[0x10] = puVar5[0x10] | 1;
  uVar7 = puVar5[0x10];
  puVar5[0x10] = uVar7 & 0xfffffffe;
  uVar8 = FUN_00c22054(*param_1,*param_1,puVar5[0x10] & 0xfffff0ff,uVar7 & 0xfffffffe,param_4);
  puVar5[0x10] = (uint)uVar8 | extraout_r2;
  uVar6 = DAT_00c2255c;
  if ((uint)((ulonglong)uVar8 >> 0x20) % 8000 == 0) {
    uVar6 = DAT_00c22558;
  }
  FUN_00c4824c(uVar6);
  func_0x0000104c(0);
  if (param_1[1] == 2) {
    uVar7 = 4;
  }
  else {
    uVar7 = 0;
  }
  puVar5[0x12] = puVar5[0x12] & 0xfffffff8 | 0x80 | uVar7 | param_1[2];
  return 0;
}



//#### FUNC 00c22560 size=42 instr=15 vfp=0 callers=1

undefined4 FUN_00c22560(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00c2258c;
  *DAT_00c2258c = *DAT_00c2258c & 0xfffffffe;
  puVar1[8] = puVar1[8] & 0xfffffffe;
  puVar1[0x10] = puVar1[0x10] & 0xfffffffe;
  puVar1[-6] = puVar1[-6] & 0xffffff7f;
  return 0;
}



//#### FUNC 00c22590 size=144 instr=57 vfp=0 callers=2

undefined4 FUN_00c22590(void)

{
  uint *puVar1;
  uint *puVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = DAT_00c22620;
  *DAT_00c22620 = *DAT_00c22620 | 0x40000000;
  puVar1[3] = puVar1[3] | 1;
  puVar1[2] = puVar1[2] | 3;
  iVar4 = DAT_00c22628;
  piVar3 = DAT_00c22624;
  puVar2 = DAT_00c22620;
  uVar5 = *puVar1;
  if (-1 < *DAT_00c22624 << 0x1b) {
    uVar5 = uVar5 | 0x8000000;
  }
  if ((int)((uVar5 | puVar1[1]) << 0x1f) < 0) {
    uVar5 = uVar5 | 0x10c0000;
  }
  if (((int)(uVar5 << 0x1d) < 0) || ((int)(puVar1[1] << 0x1a) < 0)) {
    uVar5 = uVar5 | 0x2300000;
  }
  if ((int)(uVar5 << 0x1b) < 0) {
    uVar5 = uVar5 | 0x4c00000;
  }
  *DAT_00c22620 = uVar5;
  *(uint *)(iVar4 + 8) = *(uint *)(iVar4 + 8) | 0x80000000;
  *(uint *)(iVar4 + 0x28) = *(uint *)(iVar4 + 0x28) | 0x80000000;
  *(uint *)(iVar4 + 0x48) = *(uint *)(iVar4 + 0x48) | 0x80000000;
  uVar5 = (uint)*(byte *)(piVar3 + 4);
  uVar6 = *puVar2 & 0xffffffea;
  if ((int)(uVar5 << 0x1f) < 0) {
    uVar6 = uVar6 | 1;
  }
  if ((int)(uVar5 << 0x1e) < 0) {
    uVar6 = uVar6 | 4;
  }
  if ((int)(uVar5 << 0x1d) < 0) {
    uVar6 = uVar6 | 0x10;
  }
  *DAT_00c22620 = uVar6;
  return 0;
}



//#### FUNC 00c2262c size=56 instr=21 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2262c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_14 = param_2;
  uStack_10 = param_3;
  uStack_c = param_4;
  FUN_00c4a838(0x2a,1,param_3,param_4,param_1);
  FUN_00c4a838(0x2b,1);
  puVar1 = _DAT_00c22664;
  *_DAT_00c22664 = 3;
  puVar1[8] = 3;
  uStack_14 = 48000;
  uStack_10 = 4;
  uStack_c = 2;
  FUN_00c22462(&uStack_14);
  FUN_00c22590();
  return;
}



//#### FUNC 00c22668 size=28 instr=13 vfp=0 callers=1

undefined4 FUN_00c22668(void)

{
  uint uVar1;
  
  if ((*DAT_00c22684 & 0x10) == 0) {
    uVar1 = DAT_00c22690;
  }
  else {
    uVar1 = DAT_00c2268c;
  }
  *DAT_00c22688 = uVar1 & *DAT_00c22688;
  return 0;
}



//#### FUNC 00c22754 size=10 instr=4 vfp=0 callers=2

uint FUN_00c22754(void)

{
  return (*DAT_00c22760 & 7) >> 2;
}



//#### FUNC 00c22764 size=180 instr=66 vfp=0 callers=1

undefined4 FUN_00c22764(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  int local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar6 = param_3[1];
  if (*(char *)(param_1 + 0x7c) == '\0') {
    uVar4 = 0xac43;
  }
  else {
    uVar4 = 47999;
  }
  *(bool *)(param_1 + 0x78) = uVar6 <= uVar4;
  uVar2 = DAT_00c22818;
  uVar3 = param_3[2];
  uVar5 = *param_3;
  if (*(char *)(param_1 + 0x78) == '\0') {
    *(undefined4 *)(param_1 + 0x34) = DAT_00c22820;
    local_28 = DAT_00c22824;
    *(undefined4 *)(param_1 + 0x68) = uVar5;
    *(uint *)(param_1 + 0x60) = uVar6;
    *(undefined4 *)(param_1 + 100) = uVar3;
    local_20 = param_3;
    local_1c = param_4;
  }
  else {
    local_1c = CONCAT13((char)((uint)param_4 >> 0x18),0x20000);
    local_1c._0_2_ = CONCAT11((char)uVar3,(char)uVar5);
    local_20 = (undefined4 *)CONCAT22(48000,(short)uVar6);
    local_28 = param_1;
    uStack_24 = param_2;
    FUN_00c4a128(&local_20);
    uVar3 = FUN_00c4a224();
    local_28 = DAT_00c2281c;
    *(undefined4 *)(param_1 + 0x34) = uVar3;
    *(undefined4 *)(param_1 + 100) = 4;
    uVar3 = *param_3;
    *(undefined4 *)(param_1 + 0x60) = 48000;
    *(undefined4 *)(param_1 + 0x68) = uVar3;
  }
  uStack_24 = uVar2;
  iVar1 = FUN_00c3e1bc(param_1,param_2,param_3,&local_28);
  if (iVar1 == 0) {
    FUN_00c22224(param_1 + 0x60);
    iVar1 = 0x20;
    do {
      iVar1 = iVar1 + -1;
      **(undefined4 **)(param_1 + 0x34) = 0;
    } while (iVar1 != 0);
    FUN_00c222e8();
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}



//#### FUNC 00c228bc size=70 instr=32 vfp=0 callers=0

int FUN_00c228bc(int param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 0) {
    if (*DAT_00c22904 << 0x1d < 0) {
      iVar1 = FUN_00c499ba();
    }
    else {
      iVar1 = FUN_00c22764();
    }
  }
  else if (param_2 == 1) {
    *(undefined4 *)(param_1 + 0x6c) = param_3[1];
    uVar2 = *param_3;
    *(undefined4 *)(param_1 + 0x70) = param_3[2];
    *(undefined4 *)(param_1 + 0x74) = uVar2;
    iVar1 = FUN_00c3e1bc();
    iVar1 = -(uint)(iVar1 != 0);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



//#### FUNC 00c229ac size=140 instr=54 vfp=0 callers=0

undefined4 FUN_00c229ac(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_2 != 0) {
    if (param_2 == 1) {
      FUN_00c3e270();
      FUN_00c22668();
      FUN_00c22560();
      FUN_00c3e2d4(param_1,1);
    }
    return 0;
  }
  if (*DAT_00c229e8 << 0x1d < 0) {
    uVar1 = FUN_00c499be();
    return uVar1;
  }
  FUN_00c3e270();
  iVar2 = 0x20;
  do {
    iVar2 = iVar2 + -1;
    **(undefined4 **)(param_1 + 0x34) = 0;
  } while (iVar2 != 0);
  if (*DAT_00c22960 << 0x1c < 0) {
    if (*(char *)(param_1 + 0x7c) != '\0') goto LAB_00c2293c;
    func_0x0080b94a();
  }
  else {
    if (*(char *)(param_1 + 0x7c) != '\0') goto LAB_00c2293c;
    func_0x0080b94a();
    func_0x0080b978();
  }
  FUN_00c222b0();
LAB_00c2293c:
  if (*(char *)(param_1 + 0x78) != '\0') {
    FUN_00c4a200();
  }
  FUN_00c3e2d4(param_1,0);
  return 0;
}



//#### FUNC 00c229fe size=50 instr=19 vfp=0 callers=0

undefined4 FUN_00c229fe(int param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    if ((*DAT_00c22a30 & 4) != 0) {
      uVar1 = FUN_00c499c2();
      return uVar1;
    }
    FUN_00c3e252();
    func_0x0080b948();
  }
  else if (param_2 == 1) {
    FUN_00c22462(param_1 + 0x6c);
    FUN_00c22590();
  }
  return 0;
}



//#### FUNC 00c22aa0 size=92 instr=37 vfp=0 callers=0

undefined4 FUN_00c22aa0(int param_1,int param_2,uint param_3)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    if (param_3 < 2) {
      if (*DAT_00c22ad0 << 0x1d < 0) {
        uVar1 = FUN_00c499c6();
        return uVar1;
      }
      if (*(char *)(param_1 + 0x3d) == '\x04') {
        FUN_00c22224(param_1 + 0x60);
        FUN_00c222e8();
        func_0x0080b948();
      }
      FUN_00c3e302(param_1,0,param_3);
      return 0;
    }
  }
  else if ((param_2 == 1) && (param_3 < 2)) {
    FUN_00c3e302();
  }
  return 0;
}



//#### FUNC 00c22c40 size=76 instr=34 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c22c40(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  puVar3 = (undefined4 *)func_0x00068c24(_DAT_00c22c8c,0,0x18);
  puVar3[1] = 4;
  puVar3[2] = 4;
  puVar1 = _DAT_00c22c90;
  *puVar3 = *param_1;
  *(undefined1 *)(puVar1 + 0x1f) = 0;
  *puVar1 = PTR_LAB_00c220c6_1_00c22c94;
  puVar1[1] = PTR_FUN_00c228bc_1_00c22c98;
  puVar1[2] = PTR_FUN_00c229ac_1_00c22c9c;
  puVar1[3] = PTR_FUN_00c229fe_1_00c22ca0;
  puVar1[4] = PTR_FUN_00c22aa0_1_00c22ca4;
  puVar1[5] = PTR_LAB_00c22bfc_1_00c22ca8;
  puVar1[6] = PTR_LAB_00c22114_1_00c22cac;
  FUN_00c22130();
  iVar2 = _DAT_00c22cb0;
  puVar1[0xd] = _DAT_00c22cb0;
  puVar1[0xe] = iVar2 + -0xc0;
  return;
}



//#### FUNC 00c22cb8 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c22cb8(void)

{
  return DAT_00c22cbc;
}



//#### FUNC 00c22cc0 size=38 instr=12 vfp=7 callers=6

void FUN_00c22cc0(undefined4 param_1,undefined4 *param_2,int param_3,undefined1 param_4,
                 undefined1 param_5)

{
  float fVar1;
  uint in_fpscr;
  float fVar2;
  
  *(undefined1 *)((int)param_2 + 0xd) = param_5;
  fVar1 = DAT_00c22ce8;
  *(undefined1 *)(param_2 + 3) = param_4;
  fVar2 = (float)VectorUnsignedToFloat(param_3 * 0xfa,(byte)(in_fpscr >> 0x16) & 3);
  param_2[2] = param_1;
  *param_2 = param_1;
  param_2[1] = fVar2 / fVar1;
  return;
}



//#### FUNC 00c22cec size=6 instr=2 vfp=1 callers=6

void FUN_00c22cec(undefined4 param_1,int param_2)

{
  *(undefined4 *)(param_2 + 8) = param_1;
  return;
}



//#### FUNC 00c22d48 size=60 instr=24 vfp=0 callers=1

/* WARNING: Removing unreachable block (ram,0x00c4d142) */

undefined4 FUN_00c22d48(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  int extraout_r3;
  undefined4 unaff_lr;
  
  bVar1 = *DAT_00c22d50;
  *(byte *)(DAT_00c4d1cc + 0x46) = bVar1;
  FUN_00c4d0aa();
  if (bVar1 < 0xc) {
    uVar4 = *(undefined1 *)(DAT_00c4d1d0 + (uint)bVar1);
    iVar2 = DAT_00c4d1d0;
  }
  else {
    uVar4 = 0;
    iVar2 = extraout_r3;
  }
                    /* WARNING: Could not recover jumptable at 0x00c4d11a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar3 = (*(code *)((uint)DAT_00c4d12c * 2 + 0xc4d11e))(0xe,uVar4,uVar4,iVar2,iVar2,unaff_lr);
  return uVar3;
}



//#### FUNC 00c22d7c size=126 instr=53 vfp=0 callers=2

undefined4 * FUN_00c22d7c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  
  if (param_1 == 0) {
    puVar1 = (undefined4 *)func_0x00068cce(0x4c);
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = DAT_00c22db8;
      puVar1[1] = DAT_00c22dbc;
      puVar1[2] = DAT_00c22dc0;
      puVar1[3] = DAT_00c22dc4;
      *(undefined1 *)((int)puVar1 + 0x3e) = 100;
      puVar1[0xe] = 0x640064;
    }
  }
  else {
    if (param_1 == 1) {
      puVar1 = (undefined4 *)func_0x00068cce(0x60);
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = DAT_00c230b4;
        puVar1[1] = DAT_00c230b8;
        puVar1[2] = DAT_00c230bc;
        puVar1[3] = DAT_00c230c0;
        *(undefined1 *)((int)puVar1 + 0x3e) = 100;
        puVar1[0xe] = 0x640064;
        iVar2 = func_0x000094a8(1,0,3,0x640064,param_4);
        puVar1[0x16] = iVar2;
        if (iVar2 == 0) {
          func_0x00068cca(puVar1);
          puVar1 = (undefined4 *)0x0;
        }
      }
      return puVar1;
    }
    puVar1 = (undefined4 *)0x0;
  }
  return puVar1;
}



//#### FUNC 00c22dc8 size=8 instr=3 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c22dc8(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c22dd0 size=264 instr=106 vfp=0 callers=0

undefined4 FUN_00c22dd0(int param_1,undefined4 *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  undefined4 local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  func_0x00805b78();
  FUN_00c48394();
  FUN_00c4839e(2);
  FUN_00c22ef8(param_1,param_2);
  iVar3 = func_0x00805c54();
  *(char *)(param_1 + 0x48) = (char)iVar3;
  iVar3 = FUN_00c3e19c(iVar3 == 1);
  if (iVar3 == 0) {
    return 0xffffffff;
  }
  local_40 = (uint)*(byte *)((int)param_2 + 0xe);
  local_3c = (uint)*(byte *)((int)param_2 + 0xf);
  local_38 = *param_2;
  if (*(byte *)(param_1 + 0x3f) < 2) {
    local_34 = (uint)*(ushort *)((int)param_2 + 10);
    local_30 = (uint)*(ushort *)(param_2 + 3);
    if (local_34 == 0) {
      local_34 = 0x80;
    }
    if (local_30 == 0) {
      local_30 = 2;
    }
    local_2c = local_34 * local_30;
  }
  else {
    if (*(byte *)(param_1 + 0x3f) != 2) goto LAB_00c22e1c;
    local_34 = (uint)*(ushort *)((int)param_2 + 10);
    local_30 = (uint)*(ushort *)(param_2 + 3);
    if (local_34 == 0) {
      local_34 = 0x20;
    }
    if (local_30 == 0) {
      local_30 = 4;
    }
    local_2c = local_34 * local_30 >> 1;
  }
  local_28 = 0;
LAB_00c22e1c:
  FUN_00c49c78(&local_48,&local_44);
  if (local_40 * local_34 * local_30 * local_3c <= local_44) {
    local_24 = local_48;
    if (*(char *)(param_1 + 0x48) == '\x01') {
      FUN_00c22d48(*(undefined1 *)(param_1 + 0x3f));
    }
    iVar3 = FUN_00c3e000(*(undefined1 *)(param_1 + 0x48),2,&local_40);
    *(int *)(param_1 + 0x44) = iVar3;
    if (iVar3 != 0) {
      if (*(char *)(param_1 + 0x48) == '\0') {
        *(undefined1 *)(param_1 + 0x40) = 1;
        uVar4 = *param_2;
        uVar2 = *(undefined1 *)((int)param_2 + 0xe);
        uVar1 = *(undefined1 *)((int)param_2 + 0xf);
        FUN_00c23154();
        FUN_00c22cc0(param_1 + 0x10,uVar4,uVar2,uVar1);
      }
      else {
        FUN_00c49a58(*(undefined1 *)(param_1 + 0x3e));
      }
      return 0;
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c22ed8 size=32 instr=12 vfp=0 callers=0

undefined4 FUN_00c22ed8(int param_1,int param_2,undefined1 param_3)

{
  if ((param_2 == 0) && (*(char *)(param_1 + 0x48) != '\0')) {
    *(undefined1 *)(param_1 + 0x3e) = param_3;
    FUN_00c49a58();
  }
  else {
    FUN_00c22f52();
  }
  return 0;
}



//#### FUNC 00c22ef8 size=86 instr=34 vfp=0 callers=2

undefined4 FUN_00c22ef8(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_2;
  *(int *)(param_1 + 0x30) = iVar1;
  *(undefined1 *)(param_1 + 0x3c) = *(undefined1 *)((int)param_2 + 0xe);
  *(undefined1 *)(param_1 + 0x3d) = *(undefined1 *)((int)param_2 + 0xf);
  *(char *)(param_1 + 0x3f) = (char)param_2[4];
  *(short *)(param_1 + 0x38) = (short)param_2[1];
  *(undefined2 *)(param_1 + 0x3a) = *(undefined2 *)((int)param_2 + 6);
  iVar2 = param_1 + 0x20;
  *(uint *)(param_1 + 0x34) = ((uint)*(ushort *)(param_2 + 2) * iVar1) / 1000;
  FUN_00c24694(iVar2);
  FUN_00c2469c(iVar2,*param_2,*(undefined1 *)((int)param_2 + 0xf),
               *(undefined1 *)((int)param_2 + 0xe));
  FUN_00c246a8(iVar2,0,*(undefined2 *)(param_1 + 0x38));
  return 0;
}



//#### FUNC 00c22f4e size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c22f4e(void)

{
  return 0;
}



//#### FUNC 00c22f52 size=54 instr=22 vfp=0 callers=2

undefined4 FUN_00c22f52(int param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  
  if (param_2 == 0) {
    *(char *)(param_1 + 0x3e) = (char)param_3;
    FUN_00c23154(param_3);
    FUN_00c22cec(param_1 + 0x10);
  }
  else if (param_2 == 1) {
    if (param_3 != 0) {
      uVar1 = *(undefined2 *)(param_1 + 0x3a);
    }
    else {
      uVar1 = *(undefined2 *)(param_1 + 0x38);
    }
    FUN_00c246a8(param_1 + 0x20,param_3 != 0,uVar1);
  }
  return 0;
}



//#### FUNC 00c22f88 size=10 instr=4 vfp=0 callers=0

undefined4 FUN_00c22f88(void)

{
  FUN_00c22f52();
  return 0;
}



//#### FUNC 00c22f92 size=54 instr=21 vfp=0 callers=1

undefined4 FUN_00c22f92(int param_1)

{
  undefined4 uVar1;
  
  FUN_00c22f4e();
  if (*(char *)(param_1 + 0x3f) == '\x01') {
    FUN_00c499ca(6,0);
  }
  else {
    uVar1 = FUN_00c4cee4();
    FUN_00c46120(uVar1,0x1a,0);
  }
  if (*(int *)(param_1 + 0x5c) != 0) {
    func_0x0003537c();
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  return 0;
}



//#### FUNC 00c22fc8 size=150 instr=59 vfp=0 callers=0

undefined4 FUN_00c22fc8(int param_1,int param_2)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  FUN_00c22f92();
  FUN_00c22ef8(param_1,param_2);
  if (*(short *)(param_2 + 0xe) == 0x201) {
    iVar3 = func_0x00035300(0x800);
    *(int *)(param_1 + 0x5c) = iVar3;
    if (iVar3 != 0) {
      cVar1 = *(char *)(param_1 + 0x3f);
      *(int *)(param_1 + 0x44) = iVar3;
      *(undefined4 *)(param_1 + 0x48) = 0x800;
      *(undefined4 *)(param_1 + 0x4c) = 0;
      *(undefined4 *)(param_1 + 0x54) = 0x1000;
      *(undefined4 *)(param_1 + 0x50) = 0;
      puVar2 = DAT_00c23060;
      if (cVar1 == '\x01') {
        *DAT_00c23060 = DAT_00c23064;
        puVar2[2] = param_1;
        FUN_00c499ca(6);
        return 0;
      }
      if (cVar1 == '\0') {
        uVar4 = FUN_00c4cee4();
        puVar2 = DAT_00c23060;
        *DAT_00c23060 = DAT_00c23068;
        puVar2[1] = DAT_00c2306c;
        puVar2[2] = param_1;
        FUN_00c46120(uVar4,0x1a);
        return 0;
      }
      if (cVar1 == '\x03') {
        uVar4 = FUN_00c4cee4();
        puVar2 = DAT_00c23060;
        *DAT_00c23060 = DAT_00c2306c;
        puVar2[1] = DAT_00c23064;
        puVar2[2] = param_1;
        FUN_00c46120(uVar4,0x1a);
        return 0;
      }
      return 0;
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c230c4 size=46 instr=18 vfp=0 callers=1

void FUN_00c230c4(void)

{
  undefined4 in_r3;
  
  FUN_00c3e3a4(1,0x13);
  FUN_00c3e3a4(1,0x14);
  FUN_00c3e3a4(1,0x15);
  FUN_00c3e3a4(1,0x16,0,in_r3);
  return;
}



//#### FUNC 00c230f2 size=22 instr=7 vfp=3 callers=5

undefined4 FUN_00c230f2(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 1) {
    uVar1 = DAT_00c23108;
  }
  else {
    uVar1 = VectorSignedFixedToFloat(param_1 + -100,0x20,1);
  }
  return uVar1;
}



//#### FUNC 00c2310c size=66 instr=20 vfp=10 callers=4

undefined4 FUN_00c2310c(float param_1,int param_2)

{
  undefined4 uVar1;
  uint in_fpscr;
  undefined4 extraout_s1;
  float fVar2;
  
  if (param_2 < 1) {
    uVar1 = 0;
  }
  else {
    fVar2 = (float)VectorSignedToFloat(param_2 + -100,(byte)(in_fpscr >> 0x16) & 3);
    uVar1 = func_0x0000041c((param_1 + fVar2 * 0.5) * DAT_00c23150);
    uVar1 = FUN_00c4d790(uVar1);
    uVar1 = FUN_00c496cc(uVar1,extraout_s1);
  }
  return uVar1;
}



//#### FUNC 00c23154 size=64 instr=21 vfp=6 callers=10

undefined4 FUN_00c23154(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int extraout_r2;
  float fVar2;
  undefined4 extraout_s1;
  
  fVar2 = (float)FUN_00c230f2(param_1,param_2,param_1,param_4,param_4);
  if (extraout_r2 < 1) {
    uVar1 = 0;
  }
  else if (extraout_r2 < 100) {
    uVar1 = func_0x0000041c(fVar2 * DAT_00c23194);
    uVar1 = FUN_00c4d790(uVar1);
    uVar1 = FUN_00c496cc(uVar1,extraout_s1);
  }
  else {
    uVar1 = 0x3f800000;
  }
  return uVar1;
}



//#### FUNC 00c23198 size=68 instr=21 vfp=7 callers=3

void FUN_00c23198(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  float fVar2;
  
  if (param_1 == 0) {
    uVar1 = 0x100;
  }
  else if (param_1 == 100) {
    uVar1 = 0x1ff;
  }
  else {
    fVar2 = (float)FUN_00c230f2();
    uVar1 = (int)(((fVar2 + DAT_00c231dc) - 0.75) / 0.75) & 0x1ff;
  }
  FUN_00c3e3a4(1,0x17,uVar1,param_4);
  return;
}



//#### FUNC 00c231e0 size=170 instr=71 vfp=0 callers=2

undefined4 * FUN_00c231e0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  
  puVar2 = DAT_00c23794;
  if (param_1 - 1U < 2) {
    if (param_1 == 1) {
      puVar2 = DAT_00c23260;
    }
    else {
      puVar2 = (undefined4 *)func_0x00068cce(0x68);
      if (puVar2 == (undefined4 *)0x0) goto LAB_00c231f8;
    }
    func_0x00068c24(puVar2 + 7,0,0x4c);
    *puVar2 = DAT_00c23264;
    puVar2[1] = DAT_00c23268;
    puVar2[2] = DAT_00c2326c;
    puVar2[3] = DAT_00c23270;
    puVar2[4] = DAT_00c23274;
    puVar2[5] = DAT_00c23278;
    puVar2[6] = DAT_00c2327c;
    FUN_00c23414(puVar2,param_1);
    if (param_1 == 1) {
      uVar1 = func_0x00805c58();
      *(undefined1 *)((int)puVar2 + 0x66) = uVar1;
    }
    else {
      *(undefined1 *)((int)puVar2 + 0x66) = 0;
    }
    *(undefined1 *)((int)puVar2 + 0x65) = 100;
    puVar2[0x17] = 0x3f800000;
  }
  else {
    if (param_1 == 3) {
      func_0x00068c24(DAT_00c23794 + 4,0,0x50,param_4);
      *puVar2 = DAT_00c23798;
      puVar2[1] = DAT_00c2379c;
      puVar2[2] = DAT_00c237a0;
      puVar2[3] = DAT_00c237a4;
      FUN_00c23414(puVar2,3);
      return puVar2;
    }
LAB_00c231f8:
    puVar2 = (undefined4 *)0x0;
  }
  return puVar2;
}



//#### FUNC 00c23280 size=2 instr=1 vfp=0 callers=2

void FUN_00c23280(void)

{
  return;
}



//#### FUNC 00c23284 size=18 instr=7 vfp=0 callers=2

undefined4 FUN_00c23284(int param_1)

{
  *(undefined1 *)(param_1 + 0x55) = 0;
  func_0x00009a54(*(undefined4 *)(param_1 + 0x1c));
  return 0;
}



//#### FUNC 00c23296 size=184 instr=65 vfp=0 callers=2

undefined4 FUN_00c23296(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  *(undefined1 *)(param_1 + 0x55) = 0;
  iVar4 = func_0x00009a94(*(undefined4 *)(param_1 + 0x1c),0,param_3,param_4,param_4);
  if (iVar4 == 1) {
    iVar4 = param_2[1];
    *(int *)(param_1 + 0x44) = iVar4;
    *(undefined1 *)(param_1 + 0x50) = *(undefined1 *)((int)param_2 + 0x12);
    *(undefined1 *)(param_1 + 0x51) = *(undefined1 *)((int)param_2 + 0x13);
    *(undefined1 *)(param_1 + 0x54) = *(undefined1 *)(param_2 + 5);
    *(undefined2 *)(param_1 + 0x4c) = *(undefined2 *)(param_2 + 3);
    *(undefined2 *)(param_1 + 0x4e) = *(undefined2 *)((int)param_2 + 0xe);
    iVar5 = param_1 + 0x30;
    *(uint *)(param_1 + 0x48) = ((uint)*(ushort *)(param_2 + 4) * iVar4) / 1000;
    FUN_00c24694(iVar5);
    FUN_00c2469c(iVar5,param_2[1],*(undefined1 *)((int)param_2 + 0x13),
                 *(undefined1 *)((int)param_2 + 0x12));
    if (*(char *)(param_1 + 0x54) != '\x01') {
      FUN_00c246a8(iVar5,0,*(undefined2 *)(param_1 + 0x4c));
    }
    if (*(char *)(param_1 + 0x56) != '\0') {
      uVar6 = param_2[1];
      uVar1 = *(undefined1 *)((int)param_2 + 0x12);
      uVar2 = *(undefined1 *)((int)param_2 + 0x13);
      if (*(char *)(param_1 + 0x54) == '\x01') {
        uVar3 = *(undefined1 *)(param_1 + 0x53);
      }
      else {
        uVar3 = *(undefined1 *)(param_1 + 0x52);
      }
      FUN_00c23154(uVar3);
      FUN_00c22cc0(param_1 + 0x20,uVar6,uVar1,uVar2);
    }
    *(undefined4 *)(param_1 + 0x40) = *param_2;
    uVar6 = 0;
  }
  else {
    uVar6 = 0xffffffff;
  }
  return uVar6;
}



//#### FUNC 00c2334e size=182 instr=66 vfp=0 callers=2

undefined4 FUN_00c2334e(int param_1,undefined4 param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  
  switch(param_2) {
  case 0:
    *(char *)(param_1 + 0x52) = (char)param_3;
    if ((*(char *)(param_1 + 0x56) != '\0') && ((*(byte *)(param_1 + 0x54) & 0xfd) != 1)) {
      FUN_00c23154((uint)param_3 & 0xff);
      FUN_00c22cec(param_1 + 0x20);
      return param_2;
    }
    break;
  case 1:
    *(char *)(param_1 + 0x53) = (char)param_3;
    if ((*(char *)(param_1 + 0x56) != '\0') && (*(char *)(param_1 + 0x54) == '\x01')) {
      FUN_00c23154((uint)param_3 & 0xff);
      FUN_00c22cec(param_1 + 0x20);
    }
    break;
  default:
    return 0xffffffff;
  case 3:
    uVar2 = (uint)*(ushort *)(param_1 + 0x4c);
    goto LAB_00c233c0;
  case 4:
    *(short *)(param_1 + 0x4c) = (short)param_3;
    break;
  case 5:
    uVar2 = (uint)*(ushort *)(param_1 + 0x4e);
    goto LAB_00c233c0;
  case 6:
    *(short *)(param_1 + 0x4e) = (short)param_3;
    break;
  case 7:
    if (param_3 == (uint *)0x0) {
      FUN_00c246a8(param_1 + 0x30,0,*(undefined2 *)(param_1 + 0x4c));
      return 0;
    }
    FUN_00c246a8(param_1 + 0x30,1,*(undefined2 *)(param_1 + 0x4e));
    break;
  case 8:
    iVar1 = func_0x008048a8(param_1 + 0x30);
    uVar2 = 0;
    if (iVar1 != 4) {
      *param_3 = 1;
      return 0;
    }
    goto LAB_00c233c0;
  case 0xb:
    uVar2 = DAT_00c23410;
LAB_00c233c0:
    *param_3 = uVar2;
  }
  return 0;
}



//#### FUNC 00c23414 size=36 instr=13 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c23414(int param_1)

{
  undefined4 uVar1;
  
  *(undefined2 *)(param_1 + 0x52) = 0;
  *(undefined4 *)(param_1 + 0x4c) = DAT_00c23438;
  *(undefined1 *)(param_1 + 0x56) = 1;
  uVar1 = func_0x000094a8(1,0,3);
  *(undefined4 *)(param_1 + 0x1c) = uVar1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2343c size=124 instr=49 vfp=1 callers=0

undefined4 FUN_00c2343c(int param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00c2334e();
  if (iVar1 < 0) {
    if (param_2 == 9) {
      if (*(char *)(param_1 + 0x55) == '\x01') {
        uVar2 = 1;
        if (*(char *)(*(int *)(*(int *)(param_1 + 0x58) + 0x50) + 0x3d) == '\x04') {
          uVar2 = 2;
        }
      }
      else {
        uVar2 = 0;
      }
      *param_3 = uVar2;
    }
    else if (param_2 == 10) {
      *(undefined1 *)(param_1 + 100) = 1;
      *(undefined4 **)(param_1 + 0x60) = param_3;
    }
    else if (param_2 == 2) {
      *(char *)(param_1 + 0x65) = (char)param_3;
      if (*(char *)(param_1 + 0x56) == '\0') {
        if (*(char *)(param_1 + 0x54) == '\x03') {
          FUN_00c23198();
        }
      }
      else {
        uVar2 = FUN_00c23154(param_3);
        *(undefined4 *)(param_1 + 0x5c) = uVar2;
        if (*(char *)(param_1 + 0x54) == '\x03') {
          FUN_00c22cec(param_1 + 0x20);
        }
      }
    }
  }
  return 0;
}



//#### FUNC 00c234b8 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c234b8(void)

{
  return 0;
}



//#### FUNC 00c234bc size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c234bc(void)

{
  return 0;
}



//#### FUNC 00c234c0 size=74 instr=28 vfp=0 callers=2

undefined4 FUN_00c234c0(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar1 = func_0x00804e82();
    if (iVar1 == 2) {
      func_0x0000f1b6();
      iVar1 = func_0x0000f1a8();
      do {
        iVar2 = func_0x00804e9c(*(undefined4 *)(param_1 + 0x58));
        if (iVar2 == 0) break;
        func_0x0000f250(1);
        func_0x0000f1b6();
        iVar2 = func_0x0000f1a8();
      } while ((uint)(iVar2 - iVar1) < 0x3e9);
    }
    FUN_00c3e142(*(undefined4 *)(param_1 + 0x58));
    *(undefined4 *)(param_1 + 0x58) = 0;
  }
  return 0;
}



//#### FUNC 00c2350a size=42 instr=15 vfp=0 callers=0

undefined4 FUN_00c2350a(int param_1)

{
  FUN_00c234c0();
  if (*(char *)(param_1 + 0x66) == '\x01') {
    FUN_00c234bc(param_1);
  }
  FUN_00c48394();
  FUN_00c483a0(1);
  FUN_00c23284(param_1);
  return 0;
}



//#### FUNC 00c23534 size=442 instr=170 vfp=1 callers=0

undefined4 FUN_00c23534(int param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  bool bVar4;
  undefined4 local_40;
  undefined1 auStack_3c [4];
  uint local_38;
  undefined4 local_34;
  undefined4 local_30;
  uint local_2c;
  uint local_28;
  int local_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  
  FUN_00c23296();
  FUN_00c234c0(param_1);
  if (*(char *)(param_1 + 0x54) != '\x02') {
    FUN_00c48394();
    FUN_00c4839e(1);
  }
  uVar3 = *(uint *)(param_2 + 4);
  if ((40000 < uVar3 - 8000) || ((uVar3 % 8000 != 0 && (uVar3 % 0x2b11 != 0)))) {
    return 0xfffffffe;
  }
  iVar2 = func_0x00805c58();
  *(char *)(param_1 + 0x66) = (char)iVar2;
  iVar2 = FUN_00c3e19c(iVar2 == 1);
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  if ((undefined4 *)*DAT_00c236f4 != (undefined4 *)0x0) {
    local_34._0_2_ = CONCAT11(*(undefined1 *)(param_2 + 0x12),*(undefined1 *)(param_2 + 0x13));
    local_38 = *(uint *)(param_2 + 4);
    (**(code **)*DAT_00c236f4)(&local_38);
  }
  func_0x00068c24(&local_2c,0,0x1c);
  local_38 = (uint)*(byte *)(param_2 + 0x12);
  local_30 = *(undefined4 *)(param_2 + 4);
  local_34 = (uint)*(byte *)(param_2 + 0x13);
  switch(*(undefined1 *)(param_1 + 0x54)) {
  case 0:
  case 1:
  case 2:
    iVar2 = FUN_00c22754();
    if (iVar2 == 0) {
      local_2c = (uint)*(ushort *)(param_2 + 8);
      if (local_2c == 0) {
        local_2c = 0x80;
      }
      local_28 = (uint)*(ushort *)(param_2 + 10);
      if (local_28 == 0) {
        local_28 = 2;
      }
    }
    else {
      local_2c = 0x10;
      local_28 = 0x20;
    }
    break;
  case 3:
    iVar2 = FUN_00c22754();
    if (iVar2 == 0) {
      local_2c = (uint)*(ushort *)(param_2 + 8);
      if (local_2c == 0) {
        local_2c = 0x20;
      }
      local_28 = (uint)*(ushort *)(param_2 + 10);
      if (*(int *)(param_2 + 4) != 8000) {
        bVar4 = local_28 == 0;
        goto LAB_00c2369c;
      }
      if (local_28 == 0) {
        local_28 = 4;
      }
    }
    else {
      local_28 = 0x10;
      local_2c = 0x10;
      bVar4 = *(int *)(param_2 + 4) == 8000;
LAB_00c2369c:
      if (bVar4) {
        local_28 = 8;
      }
    }
    local_24 = local_2c * local_28;
  }
  FUN_00c49c68(&local_40,auStack_3c);
  local_1c = local_40;
  local_14 = *(undefined1 *)(param_1 + 100);
  local_18 = *(undefined4 *)(param_1 + 0x60);
  *(undefined1 *)(param_1 + 100) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  iVar2 = FUN_00c3e000(*(undefined1 *)(param_1 + 0x66),1,&local_38);
  *(int *)(param_1 + 0x58) = iVar2;
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  if (*(char *)(param_1 + 0x66) == '\x01') {
    FUN_00c230c4();
  }
  if (*(char *)(param_1 + 0x56) == '\0') {
    if (*(char *)(param_1 + 0x54) == '\x01') {
      uVar1 = *(undefined1 *)(param_1 + 0x53);
    }
    else if (*(char *)(param_1 + 0x54) == '\x03') {
      uVar1 = *(undefined1 *)(param_1 + 0x65);
    }
    else {
      uVar1 = *(undefined1 *)(param_1 + 0x52);
    }
    FUN_00c23198(uVar1);
  }
  else {
    FUN_00c23198(100);
    if (*(char *)(param_1 + 0x54) == '\x03') {
      FUN_00c22cc0(*(undefined4 *)(param_1 + 0x5c),param_1 + 0x20,*(undefined4 *)(param_2 + 4),
                   *(undefined1 *)(param_2 + 0x12),*(undefined1 *)(param_2 + 0x13));
    }
  }
  if (*(char *)(param_1 + 0x66) == '\x01') {
    FUN_00c234b8(param_1,*(undefined4 *)(param_2 + 4),*(undefined1 *)(param_2 + 0x12),
                 *(undefined1 *)(param_2 + 0x13));
  }
  return 0;
}



//#### FUNC 00c236f8 size=36 instr=16 vfp=0 callers=0

undefined4 FUN_00c236f8(int param_1,int param_2,uint *param_3)

{
  int iVar1;
  
  iVar1 = FUN_00c2334e();
  if ((iVar1 < 0) && (param_2 == 9)) {
    *param_3 = (uint)(*(char *)(param_1 + 0x55) == '\x01');
  }
  return 0;
}



//#### FUNC 00c2371c size=18 instr=8 vfp=0 callers=2

undefined4 FUN_00c2371c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (*(int *)(param_1 + 0x58) != 0) {
    FUN_00c46120(*(int *)(param_1 + 0x58),4,1,param_4,param_4);
  }
  return 0;
}



//#### FUNC 00c2372e size=20 instr=8 vfp=0 callers=0

void FUN_00c2372e(int param_1)

{
  FUN_00c2371c();
  FUN_00c23284(param_1);
  *(undefined4 *)(param_1 + 0x58) = 0;
  return;
}



//#### FUNC 00c23742 size=38 instr=14 vfp=0 callers=0

undefined4 FUN_00c23742(int param_1,int param_2)

{
  undefined4 uVar1;
  
  FUN_00c23296();
  FUN_00c2371c(param_1);
  uVar1 = FUN_00c4cee4();
  *(undefined4 *)(param_1 + 0x58) = uVar1;
  *(undefined1 *)(param_1 + 0x5d) = *(undefined1 *)(param_2 + 0x13);
  *(undefined1 *)(param_1 + 0x5c) = 1;
  return 0;
}



//#### FUNC 00c237a8 size=46 instr=18 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c237a8(int param_1)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = _DAT_00c237d8;
  bVar2 = *(byte *)(param_1 + 0x19);
  if (100 < bVar2) {
    bVar2 = 100;
  }
  *(byte *)(_DAT_00c237d8 + 0x4c) = bVar2;
  if (*(byte *)(iVar1 + 0x4c) < 0x1e) {
    *(undefined1 *)(iVar1 + 0x4c) = 0x1e;
  }
  *_DAT_00c237dc = *(undefined4 *)(param_1 + 0xf8);
  *_DAT_00c237e0 = *(undefined4 *)(param_1 + 0xf4);
  return;
}



//#### FUNC 00c237e4 size=40 instr=15 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c237e4(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  *(undefined1 *)(_DAT_00c2380c + 0x4c) = 100;
  *(undefined1 *)(param_1 + 0x19) = 100;
  uVar2 = func_0x0080baa8();
  puVar1 = _DAT_00c23810;
  *(undefined4 *)(param_1 + 0xf8) = uVar2;
  *puVar1 = uVar2;
  uVar2 = func_0x0080baa8();
  puVar1 = _DAT_00c23814;
  *(undefined4 *)(param_1 + 0xf4) = uVar2;
  *puVar1 = uVar2;
  return;
}



//#### FUNC 00c23818 size=42 instr=18 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c23818(void)

{
  undefined4 in_r3;
  
  FUN_00c23b30(*_DAT_00c23844,_DAT_00c23848,0x5e,_DAT_00c23844,in_r3);
  func_0x0080b25c();
  if (_DAT_00c23850 <= *(uint *)(_DAT_00c2384c + 0xc)) {
    func_0x008040da(*(uint *)(_DAT_00c2384c + 0xc),1);
  }
  *_DAT_00c23848 = 0xff;
  return;
}



//#### FUNC 00c23878 size=14 instr=7 vfp=0 callers=1

void FUN_00c23878(void)

{
  *DAT_00c23888 = 0;
  *DAT_00c2388c = 0xff;
  return;
}



//#### FUNC 00c23890 size=60 instr=27 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c23890(int param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  int iVar5;
  
  piVar4 = _DAT_00c238d4;
  pcVar3 = _DAT_00c238d0;
  iVar2 = _DAT_00c238cc;
  iVar5 = *(int *)(_DAT_00c238cc + 0xc);
  *_DAT_00c238d4 = param_1;
  func_0x00804030(pcVar3,iVar5 + param_1,0x5e);
  cVar1 = *pcVar3;
  if (cVar1 != -0x56) {
    func_0x00804030(pcVar3,*(int *)(iVar2 + 0x10) + *piVar4,0x5e);
  }
  else {
    FUN_00c23b30(*piVar4,pcVar3,0x5e);
  }
  return cVar1 == -0x56;
}



//#### FUNC 00c238d8 size=28 instr=14 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c238d8(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = _DAT_00c238f4;
  iVar4 = 0;
  do {
    iVar3 = iVar2 + iVar4;
    iVar4 = iVar4 + 0x17;
    bVar1 = *(byte *)(iVar3 + 2);
    if (bVar1 - 1 < 3) {
      *(byte *)(iVar3 + 2) = bVar1 + 1;
    }
  } while (iVar4 != 0x5c);
  return;
}



//#### FUNC 00c238f8 size=44 instr=20 vfp=0 callers=1

uint FUN_00c238f8(int param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  uint uVar5;
  
  uVar3 = 0;
  uVar2 = 0;
  bVar4 = 0;
  do {
    uVar5 = uVar3 & 0xff;
    bVar1 = *(byte *)(param_1 + uVar3 * 0x17);
    if (bVar1 == 0) {
      return uVar3;
    }
    uVar3 = uVar3 + 1;
    if (bVar4 < bVar1) {
      uVar2 = uVar5;
      bVar4 = bVar1;
    }
  } while (uVar3 != 4);
  return uVar2;
}



//#### FUNC 00c23924 size=62 instr=24 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c23924(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = _DAT_00c23964;
  iVar4 = 0;
  iVar5 = _DAT_00c23964 + 3;
  while( true ) {
    uVar3 = *(byte *)(iVar1 + iVar4 * 0x17 + 2) - 1;
    if ((uVar3 < 4) &&
       (iVar2 = func_0x00068caa(iVar4 * 0x17 + iVar5,param_1,6,uVar3,param_4), iVar2 == 0)) break;
    iVar4 = iVar4 + 1;
    if (iVar4 == 4) {
      return -1;
    }
  }
  return iVar4;
}



//#### FUNC 00c23968 size=100 instr=43 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c23968(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar5;
  undefined4 *puVar4;
  undefined4 *puVar6;
  
  uVar2 = FUN_00c23924();
  iVar1 = _DAT_00c239cc;
  if ((int)uVar2 < 0) {
    uVar2 = FUN_00c238f8(_DAT_00c239cc + 2);
  }
  else if (*(byte *)(uVar2 * 0x17 + _DAT_00c239cc + 2) < 2) goto LAB_00c23994;
  FUN_00c238d8(uVar2 & 0xff);
LAB_00c23994:
  iVar3 = uVar2 * 0x17;
  *(char *)(iVar1 + 1) = (char)uVar2 + '\x01';
  *(undefined1 *)(iVar1 + iVar3 + 2) = 1;
  *(undefined4 *)(iVar1 + iVar3 + 3) = *param_1;
  *(undefined2 *)(iVar1 + iVar3 + 3 + 4) = *(undefined2 *)(param_1 + 1);
  puVar4 = param_2;
  puVar6 = (undefined4 *)(iVar1 + iVar3 + 9);
  do {
    puVar5 = puVar4 + 1;
    *puVar6 = *puVar4;
    puVar4 = puVar5;
    puVar6 = puVar6 + 1;
  } while (puVar5 != param_2 + 4);
  *_DAT_00c239d0 = 1;
  return;
}



//#### FUNC 00c239d4 size=46 instr=20 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c239d4(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  
  iVar2 = FUN_00c23924();
  iVar1 = _DAT_00c23a04;
  if (-1 < iVar2) {
    if ((uint)*(byte *)(_DAT_00c23a04 + 1) == iVar2 + 1U) {
      *(undefined1 *)(_DAT_00c23a04 + 1) = 0;
    }
    func_0x00068c24(iVar2 * 0x17 + iVar1 + 2,0,0x17,iVar1,in_r3);
    *_DAT_00c23a08 = 1;
  }
  return;
}



//#### FUNC 00c23a0c size=96 instr=38 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c23a0c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 uStack_70;
  char cStack_6f;
  undefined1 auStack_6d [6];
  undefined1 auStack_67 [91];
  
  iVar3 = _DAT_00c23a70;
  func_0x00804030(&uStack_70,*(int *)(_DAT_00c23a6c + 0x10) + *_DAT_00c23a74,0x5e);
  if ((*(char *)(iVar3 + 1) == cStack_6f) &&
     (iVar1 = (int)(char)(*(char *)(iVar3 + 1) + -1), -1 < iVar1)) {
    iVar1 = iVar1 * 0x17;
    iVar2 = func_0x00068caa(iVar1 + 3 + iVar3,auStack_6d + iVar1,6);
    if (iVar2 == 0) {
      iVar3 = func_0x00068caa(iVar1 + 9 + iVar3,auStack_67 + iVar1,0x10);
      return iVar3 == 0;
    }
  }
  return false;
}



//#### FUNC 00c23a78 size=26 instr=11 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c23a78(void)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = FUN_00c23a0c();
  if (iVar1 == 0) {
    bVar2 = *_DAT_00c23a94 == -0x56;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}



//#### FUNC 00c23a98 size=52 instr=23 vfp=0 callers=2

undefined4 FUN_00c23a98(undefined4 *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = (uint)(byte)(*(char *)(DAT_00c23acc + 1) - 1);
  if ((uVar2 < 4) && (*(byte *)(uVar2 * 0x17 + DAT_00c23acc + 2) - 1 < 4)) {
    iVar3 = uVar2 * 0x17 + DAT_00c23acc;
    *param_1 = *(undefined4 *)(iVar3 + 3);
    *(undefined2 *)(param_1 + 1) = *(undefined2 *)(iVar3 + 7);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



//#### FUNC 00c23ad0 size=86 instr=35 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c23ad0(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar7;
  undefined4 *puVar6;
  
  uVar3 = FUN_00c23924();
  iVar1 = _DAT_00c23b28;
  if ((int)uVar3 < 0) {
    uVar4 = 0xffffffff;
  }
  else {
    iVar5 = uVar3 * 0x17 + _DAT_00c23b28;
    puVar6 = (undefined4 *)(iVar5 + 9);
    do {
      puVar7 = puVar6 + 1;
      *param_2 = *puVar6;
      param_2 = param_2 + 1;
      puVar6 = puVar7;
    } while (puVar7 != (undefined4 *)(iVar5 + 0x19));
    iVar5 = uVar3 * 0x17 + iVar1;
    if ((uint)*(byte *)(iVar1 + 1) != uVar3 + 1) {
      *(char *)(iVar1 + 1) = (char)(uVar3 + 1);
    }
    if (1 < *(byte *)(iVar5 + 2)) {
      FUN_00c238d8(uVar3 & 0xff);
      puVar2 = _DAT_00c23b2c;
      *(undefined1 *)(iVar5 + 2) = 1;
      *puVar2 = 1;
    }
    uVar4 = 0;
  }
  return uVar4;
}



//#### FUNC 00c23b30 size=8 instr=3 vfp=0 callers=7

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c23b30(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c23b4c size=48 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c23b4c(void)

{
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = _DAT_00c23b7c;
  func_0x00068c24(_DAT_00c23b7c,0,0x100);
  FUN_00c237e4(iVar1);
  uVar2 = FUN_00c20024(0x9527,iVar1,0xfc);
  *(undefined2 *)(iVar1 + 0xfc) = uVar2;
  *(undefined2 *)(iVar1 + 0xfe) = 0x534c;
  return;
}



//#### FUNC 00c23b80 size=104 instr=39 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c23b80(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = _DAT_00c23bec;
  iVar4 = _DAT_00c23be8;
  func_0x00804030(_DAT_00c23be8,*(undefined4 *)(_DAT_00c23bec + 0x10),0x100);
  uVar3 = FUN_00c20024(0x9527,iVar4,0xfc);
  if ((*(short *)(iVar4 + 0xfe) == 0x534c) && (*(ushort *)(iVar4 + 0xfc) == uVar3)) {
    FUN_00c237a8(iVar4);
    bVar1 = false;
  }
  else {
    FUN_00c23b4c();
    bVar1 = true;
  }
  iVar4 = FUN_00c23890(0x90);
  if ((((bVar1) || (iVar4 != 0)) && (func_0x0080b25c(), iVar4 != 0)) &&
     (_DAT_00c23bf0 <= *(uint *)(iVar2 + 0xc))) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c24000 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c24000(void)

{
  return 0;
}



//#### FUNC 00c24004 size=2 instr=1 vfp=0 callers=6

void FUN_00c24004(void)

{
  return;
}



//#### FUNC 00c24006 size=6 instr=2 vfp=0 callers=1

undefined4 FUN_00c24006(void)

{
  return 0xffffffff;
}



//#### FUNC 00c24060 size=60 instr=22 vfp=0 callers=0

undefined4 FUN_00c24060(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  if (*(char *)(param_1 + 0x74) == '\x01') {
    func_0x0000f1b6();
    iVar1 = func_0x0000f1a8();
    while (uVar2 = func_0x0080535e(param_1), 0x7f < uVar2) {
      func_0x0000f1b6();
      iVar3 = func_0x0000f1a8();
      if (1000 < (uint)(iVar3 - iVar1)) {
        return 0;
      }
      func_0x0000f250(5);
    }
  }
  return 0;
}



//#### FUNC 00c2409c size=12 instr=6 vfp=0 callers=1

void FUN_00c2409c(void)

{
  if (*DAT_00c240a8 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c240a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_00c240a8 + 0x10))();
  return;
}



//#### FUNC 00c240ac size=12 instr=6 vfp=0 callers=1

void FUN_00c240ac(void)

{
  if (*DAT_00c240b8 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c240b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_00c240b8 + 0x14))();
  return;
}



//#### FUNC 00c240c2 size=14 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c240c2(void)

{
  undefined4 uVar1;
  
  if (*_DAT_00c240d0 == 0) {
    return 0;
  }
                    /* WARNING: Could not recover jumptable at 0x00c240ca. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (**(code **)(*_DAT_00c240d0 + 0x18))();
  return uVar1;
}



//#### FUNC 00c240d4 size=12 instr=6 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c240d4(void)

{
  if (*_DAT_00c240e0 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c240dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*_DAT_00c240e0 + 0x1c))();
  return;
}



//#### FUNC 00c240e4 size=30 instr=13 vfp=0 callers=3

undefined4 FUN_00c240e4(int param_1,undefined4 param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iStack_18;
  uint *puStack_14;
  
  if (param_1 == 0) {
    return 0xffffffff;
  }
  iStack_18 = param_1;
  puStack_14 = (uint *)param_2;
  switch(param_2) {
  case 1:
    if (*(char *)(param_1 + 0x74) != '\x01') {
      iStack_18 = 1;
      puStack_14 = param_3;
      iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x3c),&iStack_18,0xffffffff);
      if (iVar1 != 1) {
        return 0xffffffff;
      }
      func_0x00009a54(*(undefined4 *)(param_1 + 0x68));
      iVar1 = 5000;
      do {
        if (*(char *)(param_1 + 0x74) != '\0') {
          return 0;
        }
        func_0x0000f250(2);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    break;
  case 2:
    if (*(char *)(param_1 + 0x74) == '\x01') {
      *(byte *)(param_1 + 0x77) = *(byte *)(param_1 + 0x77) & 0xfe;
      *(undefined4 *)(param_1 + 0x70) = 0;
      iVar1 = func_0x0080b0d0();
      if ((iVar1 != 4) && (iVar1 = func_0x0080b0f0(), iVar1 == 2)) {
        FUN_00c24060(param_1);
      }
      iStack_18 = 2;
      puStack_14 = param_3;
      iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x3c),&iStack_18,0xffffffff);
      if (iVar1 != 1) {
        return 0xffffffff;
      }
      func_0x00009a54(*(undefined4 *)(param_1 + 0x68));
      iVar1 = 5000;
      do {
        if (*(char *)(param_1 + 0x74) == '\0') {
          return 0;
        }
        func_0x0000f250(2);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    break;
  case 3:
    iVar1 = FUN_00c499a8();
    if ((iVar1 != 0) && (*(char *)(param_1 + 0x74) == '\x01')) {
      iVar1 = 1000;
      while (iVar1 = iVar1 + -1, iVar1 != 0) {
        uVar2 = func_0x0080535e(param_1);
        if (0x7f < uVar2) {
          func_0x0000f250(1);
        }
      }
    }
    *puRam00c242a0 = 0;
    return 0;
  case 4:
    if ((*(byte *)(param_1 + 0x77) & 2) == 0) {
      iStack_18 = 4;
      puStack_14 = param_3;
      iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x3c),&iStack_18,
                              *(byte *)(param_1 + 0x77) & 2);
      if (iVar1 != 1) {
        return 0xffffffff;
      }
      func_0x00009a54(*(undefined4 *)(param_1 + 0x68));
    }
    break;
  case 5:
    if (param_3 == (uint *)0x0) {
      func_0x0000a244(*(undefined4 *)(param_1 + 0x60));
    }
    else {
      iStack_18 = 5;
      puStack_14 = param_3;
      iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x3c),&iStack_18,0);
      if (iVar1 != 1) {
        return 0xffffffff;
      }
      while (iVar1 = func_0x0000a0dc(*(undefined4 *)(param_1 + 0x60)), iVar1 != 3) {
        func_0x0000f250(1);
      }
    }
    break;
  case 6:
    *(char *)(param_1 + 0x76) = (char)param_3;
    uVar3 = FUN_00c23154((uint)param_3 & 0xff);
    goto code_r0x00c2415a;
  case 7:
    uVar2 = (uint)*(byte *)(param_1 + 0x76);
    goto code_r0x00c24164;
  case 8:
    *(byte *)(param_1 + 0x77) = *(byte *)(param_1 + 0x77) & 0xf7 | (param_3 != (uint *)0x0) << 3;
    uVar3 = uRam00c242a4;
    if (param_3 == (uint *)0x0) {
      uVar3 = FUN_00c23154(*(undefined1 *)(param_1 + 0x76));
    }
code_r0x00c2415a:
    FUN_00c22cec(uVar3,param_1 + 0x28);
    break;
  case 9:
    uVar2 = (*(byte *)(param_1 + 0x77) & 0xf) >> 3;
code_r0x00c24164:
    *param_3 = uVar2;
    break;
  case 10:
    *(byte *)(param_1 + 0x77) = *(byte *)(param_1 + 0x77) | 1;
    *(uint **)(param_1 + 0x70) = param_3;
  }
  return 0;
}



//#### FUNC 00c242b0 size=88 instr=30 vfp=1 callers=0

void FUN_00c242b0(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  FUN_00c4ad16();
  iVar1 = func_0x0080b0d0();
  if ((iVar1 - 1U < 2) && (*(char *)(param_1 + 0x1c) != '\x01')) {
    uVar2 = *(byte *)(param_1 + 0x77) | 4;
    *(char *)(param_1 + 0x77) = (char)uVar2;
    if ((int)(uVar2 << 0x1c) < 0) {
      uVar3 = DAT_00c24308;
    }
    else {
      uVar3 = FUN_00c23154(*(undefined1 *)(param_1 + 0x76));
    }
    FUN_00c22cc0(uVar3,param_1 + 0x28,48000,2,4);
  }
  else {
    *(byte *)(param_1 + 0x77) = *(byte *)(param_1 + 0x77) & 0xfb;
  }
  *(undefined1 *)(param_1 + 0x74) = 1;
  return;
}



//#### FUNC 00c2430c size=58 instr=24 vfp=0 callers=0

void FUN_00c2430c(int param_1)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined1 local_c;
  
  (**(code **)(*(int *)(param_1 + 0x50) + 8))();
  func_0x0000a73c(0);
  local_20 = *(undefined4 *)(param_1 + 0x38);
  local_c = *(undefined1 *)(param_1 + 0x1c);
  local_1c = 48000;
  uStack_18 = 0;
  local_14 = DAT_00c24348;
  uStack_10 = DAT_00c2434c;
  (*(code *)**(undefined4 **)(param_1 + 0x50))(*(undefined4 **)(param_1 + 0x50),&local_20);
  return;
}



//#### FUNC 00c24350 size=396 instr=147 vfp=0 callers=0

int FUN_00c24350(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  uint uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined1 uStack_14;
  
  iVar2 = func_0x00068cce(0x78);
  if (iVar2 == 0) {
    return 0;
  }
  *(byte *)(iVar2 + 0x77) = *(byte *)(iVar2 + 0x77) & 0xef | (*DAT_00c244dc == '\0') << 4;
  uVar3 = FUN_00c4cefc();
  *(undefined4 *)(iVar2 + 0x50) = uVar3;
  iVar4 = func_0x000094a8(1,0,3);
  *(int *)(iVar2 + 0x40) = iVar4;
  if (iVar4 == 0) goto LAB_00c244d2;
  func_0x00009a54();
  iVar4 = func_0x000094a8(1,0,3);
  *(int *)(iVar2 + 100) = iVar4;
  if (iVar4 != 0) {
    iVar4 = func_0x000094a8(1,0,3);
    *(int *)(iVar2 + 0x68) = iVar4;
    if (iVar4 != 0) {
      iVar4 = func_0x000094a8(10,8,0);
      *(int *)(iVar2 + 0x3c) = iVar4;
      if (iVar4 != 0) {
        *(undefined1 *)(iVar2 + 0x75) = 2;
        iVar4 = func_0x000352c8(0x200);
        *(int *)(iVar2 + 0x44) = iVar4;
        if (iVar4 == 0) {
LAB_00c244b0:
          func_0x0003537c(*(undefined4 *)(iVar2 + 0x48));
          *(undefined4 *)(iVar2 + 0x48) = 0;
        }
        else {
          iVar4 = func_0x000352c8(0x400);
          *(int *)(iVar2 + 0x48) = iVar4;
          if (iVar4 != 0) {
            iVar4 = FUN_00c4cf20();
            *(int *)(iVar2 + 0x4c) = iVar4;
            if (iVar4 != 0) {
              FUN_00c4ce94(iVar4,iVar2,DAT_00c244e0);
              uStack_34 = 48000;
              uStack_30 = DAT_00c244e4;
              uStack_2c = 0;
              FUN_00c4c63c(*(undefined4 *)(iVar2 + 0x4c),&uStack_34);
              iVar4 = func_0x00809eb0();
              if ((iVar4 != 0) && ((undefined4 *)*DAT_00c244e8 != (undefined4 *)0x0)) {
                uStack_20 = (uint)*(byte *)(iVar2 + 0x26);
                uStack_28 = 0x1f0000;
                uStack_24 = 48000;
                uVar3 = (**(code **)*DAT_00c244e8)(&uStack_28);
                *(undefined4 *)(iVar2 + 0x5c) = uVar3;
              }
              (**(code **)(*(int *)(iVar2 + 0x50) + 0xc))(*(int *)(iVar2 + 0x50),0xb,iVar2 + 0x38);
              uStack_28 = *(undefined4 *)(iVar2 + 0x38);
              uStack_14 = *(undefined1 *)(iVar2 + 0x1c);
              uStack_24 = 48000;
              uStack_20 = 0;
              uStack_1c = DAT_00c244ec;
              uStack_18 = DAT_00c244f0;
              (*(code *)**(undefined4 **)(iVar2 + 0x50))(*(undefined4 **)(iVar2 + 0x50),&uStack_28);
              *(undefined1 *)(iVar2 + 0x76) = 100;
              uVar1 = DAT_00c244f8;
              uVar3 = DAT_00c244f4;
              *(byte *)(iVar2 + 0x77) = *(byte *)(iVar2 + 0x77) & 0xf7;
              iVar4 = func_0x00008ed0(uVar1,uVar3,0x100,iVar2,9,iVar2 + 0x60,0,0);
              if (iVar4 != 0) {
                *DAT_00c244fc = *(undefined4 *)(iVar2 + 0x60);
                return iVar2;
              }
            }
            func_0x0003537c(*(undefined4 *)(iVar2 + 0x44));
            *(undefined4 *)(iVar2 + 0x44) = 0;
            goto LAB_00c244b0;
          }
        }
        func_0x000097fc(*(undefined4 *)(iVar2 + 0x3c));
      }
      func_0x000097fc(*(undefined4 *)(iVar2 + 0x68));
    }
    func_0x000097fc(*(undefined4 *)(iVar2 + 100));
  }
  func_0x000097fc(*(undefined4 *)(iVar2 + 0x40));
LAB_00c244d2:
  func_0x00068cca(iVar2);
  return 0;
}



//#### FUNC 00c24500 size=166 instr=65 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c24500(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  (**(code **)(*(int *)(param_1 + 0x50) + 8))();
  while (iVar1 = func_0x000097d0(*(undefined4 *)(param_1 + 0x3c)), iVar1 != 0) {
    func_0x0000a5cc(2);
  }
  while (*(char *)(param_1 + 0x74) == '\x01') {
    func_0x0000a5cc(2);
  }
  if (*(int *)(param_1 + 0x4c) != 0) {
    FUN_00c4ccb4();
    *(undefined4 *)(param_1 + 0x4c) = 0;
  }
  if (*(int *)(param_1 + 0x5c) != 0) {
    if (*_DAT_00c245a8 != 0) {
      (**(code **)(*_DAT_00c245a8 + 0xc))();
    }
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  if (*(int *)(param_1 + 0x48) != 0) {
    func_0x0003537c();
    *(undefined4 *)(param_1 + 0x48) = 0;
  }
  if (*(int *)(param_1 + 0x44) != 0) {
    func_0x0003537c();
    *(undefined4 *)(param_1 + 0x44) = 0;
  }
  func_0x00009084(*(undefined4 *)(param_1 + 0x60));
  iVar1 = func_0x00804188();
  iVar3 = 10000;
  while ((iVar2 = func_0x00804188(), iVar2 == iVar1 && (iVar3 = iVar3 + -1, iVar3 != 0))) {
    func_0x0000f250(1);
  }
  func_0x000097fc(*(undefined4 *)(param_1 + 0x3c));
  func_0x000097fc(*(undefined4 *)(param_1 + 0x68));
  func_0x000097fc(*(undefined4 *)(param_1 + 100));
  func_0x000097fc(*(undefined4 *)(param_1 + 0x40));
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c245ac size=188 instr=67 vfp=0 callers=0

undefined4 FUN_00c245ac(int param_1,undefined4 *param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined2 uStack_24;
  undefined2 uStack_22;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  int iStack_1c;
  uint uStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  uVar3 = param_2[1];
  uVar4 = param_2[2];
  *(undefined4 *)(param_1 + 0x1c) = *param_2;
  *(undefined4 *)(param_1 + 0x20) = uVar3;
  *(undefined4 *)(param_1 + 0x24) = uVar4;
  iVar1 = func_0x00009a94(*(undefined4 *)(param_1 + 0x40),0);
  if (iVar1 == 1) {
    uStack_24 = (undefined2)*(undefined4 *)(param_1 + 0x20);
    uStack_22 = 48000;
    uStack_20 = 0x80;
    uStack_1e = 0x202;
    iVar1 = FUN_00c46000(&uStack_24);
    *(int *)(param_1 + 0x58) = iVar1;
    if (iVar1 != 0) {
      uVar2 = thunk_FUN_00c46616();
      uVar5 = (uint)*(ushort *)(param_2 + 2);
      if (0x1fff < uVar5) {
        uVar5 = 0x2000;
      }
      for (; uVar2 < uVar5; uVar5 = uVar5 >> 1) {
      }
      if (((uint)*(byte *)(param_1 + 0x75) << 9 <= uVar5) &&
         (iStack_1c = func_0x000352c8(uVar5), iStack_1c != 0)) {
        uStack_12 = 2;
        uStack_11 = *(undefined1 *)(param_1 + 0x75);
        uStack_14 = 0x80;
        uStack_18 = uVar5;
        FUN_00c4acec(param_1,&iStack_1c);
        *(short *)(param_1 + 0x18) =
             (short)((ulonglong)uVar5 / ((ulonglong)*(byte *)(param_1 + 0x75) << 1));
        *(undefined1 *)(param_1 + 0x1a) = 1;
        return 0;
      }
      if (*(int *)(param_1 + 0x58) != 0) {
        FUN_00c460d0();
        *(undefined4 *)(param_1 + 0x58) = 0;
      }
    }
    *(undefined1 *)(param_1 + 0x74) = 2;
  }
  return 0xffffffff;
}



//#### FUNC 00c24668 size=44 instr=17 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c24668(int *param_1)

{
  if (*param_1 != 0) {
    func_0x0003537c();
    *param_1 = 0;
  }
  FUN_00c4ad16(param_1);
  if (param_1[0x16] != 0) {
    FUN_00c460d0();
    param_1[0x16] = 0;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c24694 size=8 instr=3 vfp=0 callers=3

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c24694(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2469c size=12 instr=6 vfp=0 callers=3

void FUN_00c2469c(int param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4)

{
  *(undefined1 *)(param_1 + 0xd) = param_4;
  *(undefined4 *)(param_1 + 8) = param_2;
  *(undefined1 *)(param_1 + 0xc) = param_3;
  *(undefined1 *)(param_1 + 0xf) = 0;
  return;
}



//#### FUNC 00c246a8 size=84 instr=34 vfp=6 callers=7

void FUN_00c246a8(undefined4 *param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined1 uVar2;
  uint in_fpscr;
  float fVar3;
  
  *(char *)((int)param_1 + 0xe) = (char)param_2;
  uVar1 = (uint)(param_1[2] * param_3) / 1000;
  if (uVar1 != 0) {
    fVar3 = (float)VectorSignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
    uVar1 = (uint)*(byte *)((int)param_1 + 0xf);
    param_1[1] = 1.0 / fVar3;
    if (param_2 == 0) {
      if (uVar1 == 0) {
        *(undefined1 *)((int)param_1 + 0xf) = 2;
        *param_1 = 0;
        return;
      }
      if (1 < uVar1 - 3) {
        return;
      }
      uVar2 = 2;
    }
    else {
      if (uVar1 == 0) {
        *(undefined1 *)((int)param_1 + 0xf) = 4;
        *param_1 = 0x3f800000;
        return;
      }
      if (2 < uVar1) {
        return;
      }
      uVar2 = 4;
    }
    *(undefined1 *)((int)param_1 + 0xf) = uVar2;
  }
  return;
}



//#### FUNC 00c26000 size=16 instr=7 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26000(void)

{
  func_0x00804444(_DAT_00c26010);
  *_DAT_00c26014 = 0;
  return;
}



//#### FUNC 00c26018 size=22 instr=8 vfp=0 callers=0

void FUN_00c26018(void)

{
  undefined4 in_r3;
  
  do {
    func_0x0000ac4c(0,0xffffffff,0,0xffffffff,in_r3);
    FUN_00c264e4();
  } while( true );
}



//#### FUNC 00c2602e size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c2602e(void)

{
  return *_DAT_00c26034;
}



//#### FUNC 00c26038 size=4 instr=1 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool thunk_FUN_00c47fd8(void)

{
  return (*(byte *)(_DAT_00c47fe8 + 0x11) & 0x41) == 1;
}



//#### FUNC 00c2603c size=68 instr=30 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2603c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  pcVar1 = _DAT_00c26080;
  uVar3 = *_DAT_00c26084;
  if (*_DAT_00c26080 == '\0') {
    *_DAT_00c26080 = '\x01';
    uVar2 = func_0x0000a38c();
    func_0x00008c46(uVar3,1,uVar2,0,10,param_2,param_3);
  }
  else {
    func_0x00008c46(uVar3,3,0,0,10,param_2,param_3);
    func_0x00804444(_DAT_00c26088);
    *pcVar1 = '\0';
  }
  return;
}



//#### FUNC 00c2608c size=34 instr=15 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2608c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (*_DAT_00c260b0 != 0) {
    func_0x00008c46(*_DAT_00c260b0,3,0,0,10,param_2,param_3);
  }
  *_DAT_00c260b4 = 0;
  return;
}



//#### FUNC 00c260b8 size=56 instr=20 vfp=0 callers=3

void FUN_00c260b8(uint param_1)

{
  if (param_1 < 0x44c) {
    FUN_00c48084(0);
  }
  FUN_00c263fe(4,((param_1 + 99) / 100) * 100);
  if (param_1 < 0x44c) {
    return;
  }
  FUN_00c48084(1);
  return;
}



//#### FUNC 00c260f0 size=22 instr=9 vfp=0 callers=1

bool FUN_00c260f0(void)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = FUN_00c263a0();
  bVar2 = false;
  if (iVar1 != 0) {
    bVar2 = *(char *)(DAT_00c26108 + 2) == '\b';
  }
  return bVar2;
}



//#### FUNC 00c262da size=410 instr=147 vfp=0 callers=6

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
      uVar5 = func_0x00806138(6);
      uVar5 = uVar5 & 0xff | 1;
      break;
    case 1:
      uVar5 = func_0x00806138(6);
      uVar5 = uVar5 & 0xfe;
      break;
    case 2:
      uVar4 = 7;
      uVar5 = (*param_4 - 600U) / 0x14 & 0xff;
      goto LAB_00c2629c;
    case 3:
      sVar3 = func_0x00806138(7);
      *param_4 = sVar3 * 0x14 + 600;
      return 0;
    default:
      return 1;
    }
    uVar4 = 6;
LAB_00c2629c:
    func_0x008060bc(uVar4,uVar5);
    return 0;
  }
  if (3 < param_2 - 1U) {
    return 1;
  }
  switch(param_3) {
  case 0:
    bVar1 = func_0x00806138(0x2c);
    bVar1 = (byte)(1 << (param_2 - 1U & 0xff)) | bVar1;
    break;
  case 1:
    bVar1 = func_0x00806138(0x2c);
    bVar1 = bVar1 & ~(byte)(1 << (param_2 - 1U & 0xff));
    break;
  case 2:
    switch(param_2) {
    case 1:
      uVar5 = func_0x00806138(0xd);
      uVar5 = uVar5 & 0xe0 | (*param_4 - 0x4b0U) / 100 & 0x1f;
      uVar4 = 0xd;
      goto LAB_00c2617a;
    case 2:
      uVar5 = func_0x00806138(0xe);
      uVar5 = uVar5 & 0xf8;
      uVar7 = (*param_4 - 0xa8cU) / 100 & 7;
      break;
    case 3:
      uVar5 = func_0x00806138(0xe);
      uVar7 = ((*param_4 - 0xa8cU) / 100 & 7) << 4;
      uVar5 = uVar5 & 0x8f;
      break;
    case 4:
      uVar5 = func_0x00806138(0xf);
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
      uVar2 = func_0x00806138(0xd);
      uVar2 = uVar2 & 0x1f;
      iVar6 = 0x4b0;
      goto LAB_00c26240;
    case 2:
      uVar2 = func_0x00806138(0xe);
      uVar2 = uVar2 & 7;
      break;
    case 3:
      uVar5 = func_0x00806138(0xe);
      uVar2 = (ushort)((uVar5 & 0x7f) >> 4);
      break;
    case 4:
      uVar2 = func_0x00806138(0xf);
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
  func_0x008060bc(uVar4,uVar5);
  return 0;
}



//#### FUNC 00c262fc size=40 instr=15 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c26314: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c26318) */

void FUN_00c262fc(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = func_0x00806138(0x30);
  *(undefined1 *)(param_1 + 0xe) = uVar1;
  uVar1 = func_0x00806138(0x31);
  *(undefined1 *)(param_1 + 0xf) = uVar1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c26324 size=84 instr=34 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26324(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_00c47770(_DAT_00c26378,3,param_3,param_4,param_1,param_2);
  if ((param_1 < 7) && (param_1 == 0)) {
    *(uint *)(_DAT_00c2637c + 0xd8) = *(uint *)(_DAT_00c2637c + 0xd8) & 0xfffffffd;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c26380 size=4 instr=1 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void thunk_EXT_FUN_0000f2a0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c26384 size=86 instr=34 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26384(undefined4 param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar2 = func_0x00806138(0x19);
  if (param_2 == 0) {
    bVar2 = (byte)param_1 | bVar2;
  }
  else {
    bVar2 = bVar2 & ~(byte)param_1;
  }
  func_0x008060bc(0x19,bVar2);
  bVar3 = func_0x00806138(0x1a);
  bVar1 = (byte)((uint)param_1 >> 8);
  if (param_2 == 0) {
    bVar3 = bVar1 | bVar3;
  }
  else {
    bVar3 = bVar3 & ~bVar1;
  }
  func_0x008060bc(0x1a,bVar3);
  *_DAT_00c47bb4 = CONCAT11(bVar3,bVar2);
  return 0;
}



//#### FUNC 00c263a0 size=6 instr=3 vfp=0 callers=6

undefined1 FUN_00c263a0(void)

{
  return *(undefined1 *)(DAT_00c263a8 + 0x10);
}



//#### FUNC 00c263ac size=42 instr=16 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c263ac(int param_1)

{
  func_0x00806138(0);
  if (param_1 == 0) {
    *(undefined1 *)(DAT_00c263d8 + 0x10) = 0;
  }
  else {
    *(undefined1 *)(DAT_00c263d8 + 0x10) = 1;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c263dc size=34 instr=12 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c263dc(void)

{
  func_0x00806138(0x1e);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c263fe size=24 instr=9 vfp=0 callers=1

void FUN_00c263fe(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_c;
  undefined4 uStack_8;
  
  local_c = param_2;
  uStack_8 = param_3;
  FUN_00c262da(DAT_00c26418,param_1,2,&local_c,param_1);
  return;
}



//#### FUNC 00c26434 size=130 instr=52 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c26440: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c26454: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c26468: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c2647a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c2648e: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c264a2: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26434(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int extraout_r3;
  
  if (-1 < param_1 << 0x1d) {
    if (param_1 << 0x1f < 0) {
      func_0x00804444(_DAT_00c264bc);
    }
    iVar1 = param_1 << 0x1e;
    if (-1 < iVar1) {
      if (param_1 << 0x1c < 0) {
        func_0x00804444(_DAT_00c264c4);
        iVar1 = extraout_r3;
      }
      if (-1 < param_1 << 0x1b) {
        if (param_1 << 0x1a < 0) {
          FUN_00c26384(0x20,0,param_1 << 0x1a,iVar1,param_4);
        }
        else {
          if (param_1 << 0x19 < 0) {
            func_0x00804444(_DAT_00c264d0);
          }
          if (-1 < param_1 << 0x18) {
            if (param_2 << 0x1f < 0) {
              func_0x00804444(_DAT_00c264d8);
            }
            if ((-1 < param_2 << 0x1e) && (-1 < param_2 << 0x1d)) {
              return;
            }
          }
        }
      }
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c264e4 size=32 instr=11 vfp=0 callers=3

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c264e4(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c26504;
  FUN_00c262fc(_DAT_00c26504);
  FUN_00c26434(*(undefined1 *)(iVar1 + 0xe),*(undefined1 *)(iVar1 + 0xf));
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c26520 size=74 instr=30 vfp=0 callers=3

uint FUN_00c26520(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 < 0xce5) {
    iVar1 = 0;
  }
  else if (param_1 < 0xe91) {
    iVar1 = 1;
  }
  else if (param_1 < 0xee2) {
    iVar1 = 2;
  }
  else if (param_1 < 0xf71) {
    iVar1 = 3;
  }
  else if (param_1 < 0x1069) {
    iVar1 = 4;
  }
  else {
    iVar1 = 5;
  }
  uVar2 = iVar1 * 0x19;
  if (99 < uVar2) {
    uVar2 = 100;
  }
  return uVar2;
}



//#### FUNC 00c2656a size=6 instr=3 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c2656a(void)

{
  return *_DAT_00c26570;
}



//#### FUNC 00c26574 size=106 instr=41 vfp=0 callers=3

void FUN_00c26574(int param_1,uint param_2,uint param_3,undefined2 *param_4,ushort *param_5)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  if (param_2 == param_3) {
    *param_4 = *(undefined2 *)(param_1 + param_2 * 2);
    uStack_20._2_2_ = *(ushort *)(param_1 + param_2 * 2);
  }
  else {
    uVar2 = param_2 + param_3 >> 1;
    uStack_20 = param_3;
    uStack_1c = param_4;
    FUN_00c26574(param_1,param_2,uVar2,&uStack_20,(int)&uStack_20 + 2,param_2);
    FUN_00c26574(param_1,uVar2 + 1 & 0xffff,param_3,&uStack_1c,(int)&uStack_1c + 2);
    uVar1 = (undefined2)uStack_1c;
    if (((uint)uStack_1c & 0xffff) < (uStack_20 & 0xffff)) {
      uVar1 = (undefined2)uStack_20;
    }
    *param_4 = uVar1;
    if (uStack_1c._2_2_ <= uStack_20._2_2_) {
      uStack_20._2_2_ = uStack_1c._2_2_;
    }
  }
  *param_5 = uStack_20._2_2_;
  return;
}



//#### FUNC 00c265de size=208 instr=91 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c265de(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  char *pcVar5;
  short *psVar6;
  char *pcVar7;
  char cVar8;
  undefined4 uVar9;
  int iVar10;
  uint uVar11;
  int extraout_r2;
  byte bVar12;
  int iVar13;
  undefined4 uStack_14;
  
  iVar4 = _DAT_00c266b8;
  pbVar3 = _DAT_00c266b4;
  iVar2 = _DAT_00c266b0;
  uStack_14 = param_4;
  FUN_00c2697c(_DAT_00c266b0);
  *(undefined2 *)(iVar4 + (uint)*pbVar3 * 2) = *(undefined2 *)(iVar2 + 4);
  FUN_00c26574(iVar4,0,9,&uStack_14,(int)&uStack_14 + 2,param_2,param_3);
  pcVar5 = _DAT_00c266bc;
  iVar13 = 0;
  iVar10 = 0;
  do {
    iVar1 = iVar10 * 2;
    iVar10 = iVar10 + 1;
    iVar13 = iVar13 + (uint)*(ushort *)(iVar4 + iVar1);
  } while (iVar10 != 10);
  uVar11 = (iVar13 - (uStack_14 & 0xffff)) - (uStack_14 >> 0x10) >> 3;
  *_DAT_00c266c0 = uVar11;
  cVar8 = FUN_00c26520(uVar11);
  bVar12 = *pbVar3;
  *pcVar5 = cVar8;
  bVar12 = bVar12 + 1;
  if (bVar12 == 10) {
    bVar12 = 0;
  }
  *pbVar3 = bVar12;
  psVar6 = _DAT_00c266cc;
  uVar9 = _DAT_00c266c8;
  if (extraout_r2 - 1U < 0xc1c) {
    if (*_DAT_00c266c4 == '\f') {
LAB_00c26666:
      *(undefined1 *)(iVar2 + 6) = 1;
      uVar9 = _DAT_00c266d0;
      if (*psVar6 == 0x78) {
        *psVar6 = 0;
        func_0x00804444(uVar9);
      }
      *psVar6 = *psVar6 + 1;
      goto LAB_00c26682;
    }
    _DAT_00c266c4[2] = '\n';
  }
  else {
    if (extraout_r2 - 1U < 0xce4) goto LAB_00c26666;
    if (*(char *)(iVar2 + 6) == '\0') goto LAB_00c26682;
    *(undefined1 *)(iVar2 + 6) = 0;
    uVar9 = _DAT_00c266dc;
    *_DAT_00c266cc = 0x77;
  }
  func_0x00804444(uVar9);
LAB_00c26682:
  pcVar7 = _DAT_00c266d4;
  if (*pcVar5 != *_DAT_00c266d4) {
    func_0x0080708c(_DAT_00c266d8);
  }
  *pcVar7 = *pcVar5;
  return;
}



//#### FUNC 00c266e0 size=24 instr=10 vfp=0 callers=4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c266e0(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = _DAT_00c266e8;
  FUN_00c2691e(_DAT_00c26998);
  *(undefined1 *)(iVar1 + 1) = param_1;
  return;
}



//#### FUNC 00c266fc size=120 instr=46 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c266fc(void)

{
  ushort uVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  uint *puVar4;
  int iVar5;
  undefined1 uVar6;
  undefined2 extraout_r2;
  int iVar7;
  
  puVar2 = _DAT_00c26774;
  _DAT_00c26774[2] = 0xce4;
  puVar2[3] = 0x1e;
  puVar2[4] = 400;
  puVar2[5] = 0x10;
  *puVar2 = _DAT_00c26778;
  *(undefined1 *)(puVar2 + 1) = 1;
  puVar2[6] = 0x11f8;
  puVar2[7] = 7;
  FUN_00c26964();
  FUN_00c48014(7,1,0xc1c);
  puVar3 = _DAT_00c2677c;
  FUN_00c48014(8,1,0xce4);
  FUN_00c48014(6,1,0);
  FUN_00c26970(puVar3);
  puVar4 = _DAT_00c26780;
  uVar1 = *(ushort *)(puVar3 + 4);
  *puVar3 = 1;
  *puVar4 = (uint)uVar1;
  uVar6 = FUN_00c26520((uint)uVar1);
  iVar5 = _DAT_00c26788;
  *_DAT_00c26784 = uVar6;
  iVar7 = 0;
  do {
    *(undefined2 *)(iVar5 + iVar7 * 2) = extraout_r2;
    iVar7 = iVar7 + 1;
  } while (iVar7 != 10);
  return;
}



//#### FUNC 00c2691e size=42 instr=17 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2691e(undefined4 param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = func_0x00806138(0x17);
  if (param_2 == 0) {
    bVar1 = bVar1 & 0xfd;
    *_DAT_00c26948 = 0;
  }
  else {
    bVar1 = bVar1 | 2;
    *_DAT_00c26948 = 1;
  }
  func_0x008060bc(0x17,bVar1);
  return 0;
}



//#### FUNC 00c26964 size=324 instr=127 vfp=0 callers=1

undefined4 FUN_00c26964(char *param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  
  func_0x008060bc(0x16,(*(int *)(param_1 + 0x10) - 0x19U) / 0x19 & 0xff);
  uVar2 = *(uint *)(param_1 + 0x18);
  if (uVar2 == 0x109a) {
    uVar2 = 0x20;
  }
  else if (uVar2 < 0x109b) {
    if (uVar2 != 4000) {
      return 1;
    }
    uVar2 = 0;
  }
  else if (uVar2 == 0x11f8) {
    uVar2 = 0x40;
  }
  else {
    if (uVar2 != 0x12c0) {
      return 1;
    }
    uVar2 = 0x60;
  }
  func_0x008060bc(0x14,(((*(int *)(param_1 + 8) - 0xc1cU) / 100 & 0xff) << 3 |
                       ((*(int *)(param_1 + 0xc) - 0xfU) / 0xf & 0xff) << 1) & 0xfe | uVar2);
  bVar1 = func_0x00806138(0x13);
  if (param_1[4] == '\x01') {
    bVar1 = bVar1 | 8;
  }
  else if (param_1[4] == '\0') {
    bVar1 = bVar1 & 0xf7;
  }
  func_0x008060bc(0x13,bVar1);
  uVar2 = func_0x00806138(0x17);
  if (*param_1 == '\x01') {
    uVar2 = uVar2 & 0xff | 2;
  }
  else if (*param_1 == '\0') {
    uVar2 = uVar2 & 0xfffffffd;
  }
  iVar3 = *(int *)(param_1 + 0x14);
  uVar2 = uVar2 & 0xffffff3f;
  if (iVar3 == 0x40) {
    uVar2 = uVar2 | 0x80;
  }
  else if (iVar3 == 0x80) {
    uVar2 = uVar2 | 0xc0;
  }
  else if (iVar3 == 0x20) {
    uVar2 = uVar2 | 0x40;
  }
  if (param_1[1] == '\x01') {
    uVar2 = uVar2 | 4;
  }
  else if (param_1[1] == '\0') {
    uVar2 = uVar2 & 0xfffffffb;
  }
  if (param_1[2] == '\x01') {
    uVar2 = uVar2 | 0x10;
  }
  else if (param_1[2] == '\0') {
    uVar2 = uVar2 & 0xffffffef;
  }
  if (param_1[3] == '\x01') {
    uVar2 = uVar2 | 1;
  }
  else if (param_1[3] == '\0') {
    uVar2 = uVar2 & 0xfffffffe;
  }
  func_0x008060bc(0x17,uVar2 & 0xff);
  if (*(int *)(param_1 + 0x1c) != 0) {
    func_0x008060bc(0x12,uVar2 & 0xff);
    func_0x008060bc(0x12,*(int *)(param_1 + 0x1c) + uVar2 & 0x3f);
  }
  return 0;
}



//#### FUNC 00c26970 size=60 instr=21 vfp=0 callers=2

undefined4 FUN_00c26970(int param_1)

{
  uint uVar1;
  
  uVar1 = func_0x00806138(0x2e);
  *(char *)(param_1 + 2) = (char)((uVar1 & 0x1f) >> 4);
  *(ushort *)(param_1 + 4) = ((ushort)uVar1 & 0xf) * 100 + 0xb54;
  uVar1 = func_0x00806138(0x17);
  *(char *)(param_1 + 1) = (char)((uVar1 & 3) >> 1);
  return 0;
}



//#### FUNC 00c2697c size=42 instr=15 vfp=0 callers=1

undefined4 FUN_00c2697c(int param_1)

{
  ushort uVar1;
  
  uVar1 = func_0x00806138(0x2e);
  *(ushort *)(param_1 + 4) = (uVar1 & 0xf) * 100 + 0xb54;
  return 0;
}



//#### FUNC 00c2699c size=2 instr=1 vfp=0 callers=1

void FUN_00c2699c(void)

{
  return;
}



//#### FUNC 00c26b0e size=90 instr=37 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26b0e(undefined4 param_1,int param_2)

{
  char *pcVar1;
  int iStack_54;
  undefined4 uStack_50;
  undefined1 auStack_4c [54];
  undefined1 uStack_16;
  
  pcVar1 = _DAT_00c26b68;
  *_DAT_00c26b68 = '\0';
  func_0x00068c24(auStack_4c,0,0x3c);
  uStack_16 = 1;
  uStack_50 = param_1;
  FUN_00c24000(&uStack_50);
  if (param_2 != 0) {
    FUN_00c46c04(0x10,0xffffffff);
    do {
      FUN_00c46c04(0xc,&iStack_54);
      if (iStack_54 != 3) goto LAB_00c26b5c;
      func_0x0000f250(1);
    } while (*pcVar1 == '\0');
    *pcVar1 = '\0';
LAB_00c26b5c:
    FUN_00c24004(0);
  }
  return 0;
}



//#### FUNC 00c26b8c size=48 instr=19 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26b8c(void)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  
  iVar2 = _DAT_00c26bbc;
  bVar1 = *(byte *)(_DAT_00c26bbc + 0x4c);
  if (bVar1 < 5) {
    if (bVar1 == 0) {
      return 0;
    }
    cVar3 = '\0';
  }
  else {
    cVar3 = bVar1 - 5;
  }
  *(char *)(_DAT_00c26bbc + 0x4c) = cVar3;
  func_0x00c4cf50();
  FUN_00c23b30(0x19,iVar2 + 0x4c,1);
  return 0;
}



//#### FUNC 00c26bc0 size=48 instr=19 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26bc0(void)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  
  iVar2 = _DAT_00c26bf0;
  bVar1 = *(byte *)(_DAT_00c26bf0 + 0x4c);
  if (bVar1 < 0x60) {
    cVar3 = bVar1 + 5;
  }
  else {
    if (bVar1 == 100) {
      return 0;
    }
    cVar3 = 'd';
  }
  *(char *)(_DAT_00c26bf0 + 0x4c) = cVar3;
  func_0x00c4cf50();
  FUN_00c23b30(0x19,iVar2 + 0x4c,1);
  return 0;
}



//#### FUNC 00c26bf4 size=40 instr=15 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26bf4(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c26c1c;
  if (4 < *(byte *)(_DAT_00c26c1c + 0x4d)) {
    *(byte *)(_DAT_00c26c1c + 0x4d) = *(byte *)(_DAT_00c26c1c + 0x4d) - 5;
    func_0x00c4cf2c();
    FUN_00c23b30(0x1a,iVar1 + 0x4d,1);
  }
  return 0;
}



//#### FUNC 00c26c20 size=40 instr=15 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c26c20(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c26c48;
  if (*(byte *)(_DAT_00c26c48 + 0x4d) < 0x60) {
    *(byte *)(_DAT_00c26c48 + 0x4d) = *(byte *)(_DAT_00c26c48 + 0x4d) + 5;
    func_0x00c4cf2c();
    FUN_00c23b30(0x1a,iVar1 + 0x4d,1);
  }
  return 0;
}



//#### FUNC 00c26d40 size=18 instr=7 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26d40(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00c26e34();
  uVar2 = FUN_00c2a150(iVar1 + 2);
  *(undefined4 *)(_DAT_00c26d54 + 0x30) = uVar2;
  return;
}



//#### FUNC 00c26d94 size=84 instr=36 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26d94(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  
  piVar2 = _DAT_00c26dec;
  puVar1 = _DAT_00c26de8;
  *_DAT_00c26de8 = 3;
  puVar1[3] = 0;
  puVar1[4] = 0;
  FUN_00c204a0();
  if (*piVar2 == 0) {
    iVar3 = func_0x00008c0c(_DAT_00c26df8,(uint)(*_DAT_00c26df0 * 0x14) / 1000,1,1,_DAT_00c26df4,
                            param_2);
    *piVar2 = iVar3;
  }
  iVar3 = *piVar2;
  if (iVar3 != 0) {
    uVar4 = func_0x0000a38c();
    func_0x00008c46(iVar3,1,uVar4,0,10);
  }
  return;
}



//#### FUNC 00c26e02 size=18 instr=8 vfp=0 callers=0

bool FUN_00c26e02(void)

{
  int iVar1;
  
  iVar1 = FUN_00c48420();
  return iVar1 - 2U < 3;
}



//#### FUNC 00c26e14 size=28 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c26e14(int param_1,undefined1 param_2,undefined4 param_3,int param_4)

{
  if (param_1 == 0) {
    *(undefined1 *)(_DAT_00c26e30 + 3) = param_2;
    return;
  }
  if (param_1 == 1) {
    *(undefined1 *)(_DAT_00c26e30 + 4) = param_2;
    return;
  }
  if (param_1 == 2) {
    param_4 = _DAT_00c26e30;
  }
  if (param_1 == 2) {
    *(undefined1 *)(param_4 + 5) = param_2;
  }
  return;
}



//#### FUNC 00c26e34 size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c26e34(void)

{
  return *_DAT_00c26e3c;
}



//#### FUNC 00c28004 size=24 instr=12 vfp=0 callers=1

void FUN_00c28004(void)

{
  *DAT_00c2801c = 0;
  *DAT_00c28020 = 0;
  *DAT_00c28024 = 0;
  *DAT_00c28028 = 0;
  *DAT_00c2802c = 0;
  return;
}



//#### FUNC 00c28030 size=36 instr=17 vfp=0 callers=1

void FUN_00c28030(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  undefined4 *puVar2;
  
  puVar2 = DAT_00c2805c;
  pcVar1 = DAT_00c28054;
  if (*DAT_00c28054 == '\0') {
    *DAT_00c28058 = param_1;
    *puVar2 = param_2;
    puVar2 = DAT_00c28064;
    *DAT_00c28060 = param_1;
    *puVar2 = param_2;
    func_0x00068c24();
    *pcVar1 = '\x01';
  }
  return;
}



//#### FUNC 00c28068 size=42 instr=19 vfp=0 callers=0

void FUN_00c28068(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  
  for (; *param_2 != 0; param_2 = (int *)((int)param_2 + iVar2)) {
    iVar2 = param_2[1] + 8;
    puVar1 = (undefined4 *)func_0x00068c74(param_1,param_2,iVar2,param_1,param_4);
    *(undefined4 **)*puVar1 = puVar1 + 2;
    param_1 = (int)puVar1 + iVar2;
  }
  return;
}



//#### FUNC 00c2a000 size=58 instr=21 vfp=0 callers=0

/* WARNING: Removing unreachable block (ram,0x00c2a09c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a000(void)

{
  undefined4 in_r3;
  
  FUN_00c480d6(0x18,1,0,in_r3,in_r3);
  FUN_00c2a12c();
  FUN_00c2a0b8();
  *(uint *)*_DAT_00c2a114 = *(uint *)*_DAT_00c2a114 | 0x100;
  return;
}



//#### FUNC 00c2a01e size=62 instr=22 vfp=0 callers=1

undefined4 FUN_00c2a01e(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *param_1;
  uVar2 = ((*(uint *)(iVar1 + 4) & 0x7fffff) >> 0x10) + 0x7e2;
  if ((((uVar2 & 3) == 0) && (uVar2 % 100 != 0)) || (uVar2 % 400 == 0)) {
    uVar2 = *(uint *)(iVar1 + 4) | 0x1000000;
  }
  else {
    uVar2 = *(uint *)(iVar1 + 4) & 0xfeffffff;
  }
  *(uint *)(iVar1 + 4) = uVar2;
  return 0;
}



//#### FUNC 00c2a05c size=24 instr=11 vfp=0 callers=1

undefined4 FUN_00c2a05c(int *param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  *(uint *)(iVar1 + 0x28) = *(uint *)(iVar1 + 0x28) | param_2;
  if ((int)(param_2 << 0x1d) < 0) {
    *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 1;
  }
  return 0;
}



//#### FUNC 00c2a0a2 size=20 instr=8 vfp=0 callers=1

void FUN_00c2a0a2(undefined4 *param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)*param_1;
  if (param_2 == 1) {
    uVar1 = uVar1 | 0x10;
  }
  else {
    uVar1 = uVar1 & 0xffffffef;
  }
  *(uint *)*param_1 = uVar1;
  return;
}



//#### FUNC 00c2a0b8 size=60 instr=24 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a0b8(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c2a0f4;
  *_DAT_00c2a0f4 = _DAT_00c2a0f8;
  puVar1[3] = _DAT_00c2a0fc;
  puVar1[1] = _DAT_00c2a100;
  puVar1[2] = _DAT_00c2a104;
  FUN_00c2a01e(puVar1);
  FUN_00c2a0a2(puVar1,0);
  FUN_00c2a05c(puVar1,7);
  func_0x00000d84(0x16,_DAT_00c2a108);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c2a12c size=8 instr=4 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a12c(void)

{
  *_DAT_00c2a134 = _DAT_00c2a138;
  return;
}



//#### FUNC 00c2a13c size=26 instr=11 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a13c(uint param_1,undefined4 param_2)

{
  if (param_1 < 0x10) {
    *(undefined4 *)(*_DAT_00c2a14c + (param_1 + 0x60) * 4) = param_2;
    return;
  }
  return;
}



//#### FUNC 00c2a150 size=18 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2a150(int param_1)

{
  return *(undefined4 *)(*_DAT_00c2a158 + (param_1 + 0x60) * 4);
}



//#### FUNC 00c2a15c size=104 instr=44 vfp=0 callers=3

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c2a15c(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  piVar1 = DAT_00c2a1c8;
  if (*DAT_00c2a1c4 == '\0') {
    *DAT_00c2a1c4 = '\x01';
    puVar3 = (undefined4 *)*piVar1;
    puVar3[4] = DAT_00c2a1cc;
    puVar3[5] = DAT_00c2a1d0;
    puVar3[6] = DAT_00c2a1d4;
    puVar3[7] = DAT_00c2a1d8;
    puVar3[8] = DAT_00c2a1dc;
    puVar3[9] = DAT_00c2a1e0;
    puVar3[10] = DAT_00c2a1e4;
    *puVar3 = DAT_00c2a1e8;
    puVar3[1] = DAT_00c2a1ec;
    puVar3[2] = DAT_00c2a1f0;
    puVar3[3] = DAT_00c2a1f4;
    FUN_00c20758();
    iVar2 = *piVar1;
    FUN_00c2077c(iVar2,iVar2 + 0x10);
    FUN_00c207fc();
    *(undefined4 *)(DAT_00c2a1f8 + 8) = DAT_00c2a1fc;
    FUN_00c20708(0x5555);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c2a200 size=60 instr=24 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a200(void)

{
  int *piVar1;
  
  if (*_DAT_00c2a210 == '\0') {
    return;
  }
  *_DAT_00c2a210 = '\0';
  piVar1 = _DAT_00c20750;
  func_0x00005d72();
  func_0x00005d40();
  FUN_00c20714();
  if (*piVar1 != 0) {
    func_0x00068cca();
    *piVar1 = 0;
  }
  piVar1 = _DAT_00c20754;
  if (*_DAT_00c20754 != 0) {
    func_0x00068cca();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c2a240 size=702 instr=290 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c2a240(uint param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  char cVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  int iStack_1c;
  int aiStack_18 [2];
  
  if (param_1 == _DAT_00c2a2ec) {
    uVar5 = 0x10;
    goto LAB_00c2a2a2;
  }
  if (param_1 < _DAT_00c2a2ec) {
    if (param_1 == _DAT_00c2a2f0) {
      return param_1;
    }
    if (param_1 < _DAT_00c2a2f0) {
      if (param_1 == _DAT_00c2a2f4) {
        *_DAT_00c2a314 = 1;
        return param_1;
      }
      if (param_1 == _DAT_00c2a2f8) {
        puVar1 = (undefined1 *)(_DAT_00c26b88 + 0x4c);
        *puVar1 = (char)(((uint)*(ushort *)(*_DAT_00c2a310 + 0x2c) * 100) / 0x7f);
        func_0x00c4cf50();
        FUN_00c23b30(0x19,puVar1,1);
        return 0;
      }
    }
    else {
      if (param_1 == _DAT_00c2a2fc) {
        uVar5 = 0x20;
        goto LAB_00c2a2a2;
      }
      if (param_1 == _DAT_00c2a2fc + 1) goto LAB_00c2a272;
    }
LAB_00c46f4a:
    if (param_1 == _DAT_00c47128) {
      uVar5 = FUN_00c206b4();
      return uVar5;
    }
    if (param_1 < _DAT_00c47128) {
      if (param_1 == _DAT_00c4712c) {
        uVar5 = FUN_00c264e4();
        return uVar5;
      }
      if (param_1 < _DAT_00c4712c) {
        if (param_1 == _DAT_00c4712c - 3) {
          pcVar8 = _DAT_00c47134;
          goto LAB_00c4704e;
        }
        if (param_1 < _DAT_00c4712c - 3) {
          if (param_1 != _DAT_00c4712c - 5) {
            return param_1;
          }
          uVar6 = 5;
          goto LAB_00c4710a;
        }
        if (param_1 == _DAT_00c47130) {
          uVar5 = FUN_00c2603c();
          return uVar5;
        }
        if (param_1 != _DAT_00c47130 + 1) {
          return param_1;
        }
        goto LAB_00c46f84;
      }
      if (param_1 != _DAT_00c4713c) {
        if (param_1 < _DAT_00c4713c) {
          if (param_1 == _DAT_00c4713c - 2) {
            FUN_00c266e0(1);
            uVar6 = 3;
          }
          else {
            if (param_1 != _DAT_00c4713c - 1) {
              return param_1;
            }
            FUN_00c266e0(0);
            uVar6 = 4;
          }
        }
        else {
          if (param_1 != _DAT_00c47140) {
            if (param_1 == _DAT_00c47144) {
              puVar3 = (undefined4 *)FUN_00c44078();
              uVar5 = FUN_00c49b74(puVar3 + 1,*puVar3);
              return uVar5;
            }
            return param_1;
          }
          uVar6 = 7;
        }
LAB_00c4710a:
        uVar5 = func_0x0080b214(uVar6);
        return uVar5;
      }
      cVar7 = '\b';
    }
    else {
      if (param_1 == _DAT_00c47148) {
        uVar5 = FUN_00c46d36();
        _DAT_00c47138[2] = '\x01';
        return uVar5;
      }
      if (param_1 < _DAT_00c47148) {
        if (param_1 == _DAT_00c4714c) {
LAB_00c470f6:
          uVar5 = FUN_00c205f0();
          return uVar5;
        }
        if (param_1 < _DAT_00c4714c) {
          if (param_1 != _DAT_00c47150) {
            if (param_1 == _DAT_00c47154) {
              uVar5 = FUN_00c20644();
              return uVar5;
            }
            return param_1;
          }
          if (*_DAT_00c47138 == '\x06') {
            uVar5 = func_0x00c46ec0();
            return uVar5;
          }
          goto LAB_00c470f6;
        }
        if (param_1 != _DAT_00c47158) {
          if (param_1 == _DAT_00c47158 + 2) {
            uVar5 = FUN_00c265de(0);
            return uVar5;
          }
          return param_1;
        }
        goto LAB_00c46f96;
      }
      if (param_1 == _DAT_00c4715c) {
        if (*_DAT_00c4716c != '\x01') {
          return param_1;
        }
        uVar5 = FUN_00c2656a();
        puVar1 = _DAT_00c47168;
        if ((uVar5 / 10 & 0xff) == 10) {
          *_DAT_00c47168 = 9;
        }
        else {
          *_DAT_00c47168 = (char)(uVar5 / 10);
        }
        uVar5 = FUN_00c1afb8(*puVar1);
        return uVar5;
      }
      if (_DAT_00c4715c <= param_1) {
        if (param_1 == _DAT_00c47170) {
          iVar4 = FUN_00c23a78();
          uVar5 = 0;
          if (iVar4 != 0) {
            FUN_00c4d20c(100);
            FUN_00c23818();
            uVar5 = FUN_00c4d264(100);
          }
          if (*_DAT_00c4717c == '\0') {
            return uVar5;
          }
          FUN_00c4d6d0((int)aiStack_18 + 0xe,(int)aiStack_18 + 0xf);
          uVar5 = FUN_00c4d6fc((char)((uint)param_2 >> 0x10),(char)((uint)param_2 >> 0x18));
          return uVar5;
        }
        if (param_1 != _DAT_00c47174) {
          return param_1;
        }
        if (*(char *)(_DAT_00c47178 + 0x4f) == '\x01') {
          *(undefined1 *)(_DAT_00c47178 + 0x4f) = 0;
          return param_1;
        }
        return param_1;
      }
      if (param_1 != _DAT_00c47160) {
        if (param_1 != _DAT_00c47164) {
          return param_1;
        }
        uVar5 = FUN_00c2656a();
        puVar1 = _DAT_00c47168;
        if ((uVar5 / 10 & 0xff) == 10) {
          *_DAT_00c47168 = 9;
        }
        else {
          *_DAT_00c47168 = (char)(uVar5 / 10);
        }
        FUN_00c1afb8(*puVar1);
        param_1 = FUN_00c1afb8(*puVar1);
        pcVar8 = _DAT_00c4716c;
LAB_00c4704e:
        *pcVar8 = '\x01';
        return param_1;
      }
LAB_00c46f84:
      if (*_DAT_00c47134 == '\0') {
        return param_1;
      }
      *_DAT_00c47134 = '\0';
      cVar7 = '\x01';
    }
    _DAT_00c47138[2] = cVar7;
LAB_00c46f96:
    uVar5 = func_0x00c46db8(0xb);
    return uVar5;
  }
  if (param_1 == _DAT_00c2a300) {
LAB_00c2a272:
    uVar5 = 8;
    goto LAB_00c2a2a2;
  }
  if (param_1 < _DAT_00c2a300) {
    if (param_1 == _DAT_00c2a300 - 10) {
LAB_00c2a2a0:
      uVar5 = 2;
      goto LAB_00c2a2a2;
    }
    if (param_1 != _DAT_00c2a300 - 9) goto LAB_00c46f4a;
LAB_00c2a28a:
    uVar5 = 1;
LAB_00c2a2a2:
    if (*(char *)(_DAT_00c2a414 + 5) != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    return uVar5;
  }
  if (param_1 == _DAT_00c2a304) goto LAB_00c2a28a;
  if (param_1 != _DAT_00c2a308) {
    if (param_1 != _DAT_00c2a30c) goto LAB_00c46f4a;
    goto LAB_00c2a2a0;
  }
  iVar4 = FUN_00c49b4c();
  if (iVar4 == 0) {
    return 0;
  }
  FUN_00c49b40();
  uVar5 = FUN_00c49b60();
  if (*_DAT_00c49b3c != '\x03') {
    return uVar5;
  }
  if (*(char *)(_DAT_00c1218c + 1) == '\x03') {
    iVar4 = func_0x0080b0d0();
    if (iVar4 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    uVar5 = 4;
  }
  else {
    iVar4 = func_0x0080b0d0();
    if (iVar4 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    uVar5 = 1;
  }
  iVar4 = -1;
  iStack_1c = -1;
  iVar9 = *DAT_00c20ad8;
  aiStack_18[0] = 0;
  aiStack_18[1] = 0;
  if (iVar9 == 0) {
    return uVar5;
  }
  switch(uVar5) {
  case 1:
    uVar2 = uVar5;
    if (*(char *)(iVar9 + 0xf6) == '\x02') {
      uVar2 = FUN_00c20978(5,0xffffffff,uVar5 - 1,2,uVar5);
    }
    if (*(char *)(iVar9 + 0xf6) == '\x01') {
      return uVar2;
    }
    aiStack_18[0] = 1;
    *(undefined1 *)(iVar9 + 0xf6) = 3;
    FUN_00c21184();
    FUN_00c21176();
    uVar2 = uVar5;
    break;
  default:
    goto switchD_00c20990_caseD_2;
  case 3:
    iStack_1c = 0;
    func_0x00009a94(*(undefined4 *)(iVar9 + 0xf0),0xffffffff);
    if (*(int *)(iVar9 + 0xe0) != 0) {
      FUN_00c21156(*(int *)(iVar9 + 0xe0),1,&iStack_1c);
    }
    func_0x00009a54(*(undefined4 *)(iVar9 + 0xf0));
    if (iStack_1c == 2) {
      aiStack_18[0] = iStack_1c;
      *(undefined1 *)(iVar9 + 0xf6) = 3;
      func_0x000099a0(*(undefined4 *)(iVar9 + 0xe8),aiStack_18,0xffffffff);
      iVar10 = 0x191;
      while ((*(char *)(iVar9 + 0xf6) != '\0' && (iVar10 = iVar10 + -1, iVar10 != 0))) {
        func_0x0000f250(1);
      }
    }
    *(undefined1 *)(iVar9 + 0xf6) = 3;
    aiStack_18[0] = 3;
    FUN_00c21184();
    goto LAB_00c20a60;
  case 4:
    if (*(char *)(iVar9 + 0xf6) == '\x01') {
      uVar5 = FUN_00c20978(3,0xffffffff,uVar5 - 1,1,uVar5);
    }
    if (*(char *)(iVar9 + 0xf6) == '\x02') {
      return uVar5;
    }
    aiStack_18[0] = 4;
    *(undefined1 *)(iVar9 + 0xf6) = 3;
    FUN_00c499d2();
    uVar2 = 2;
    break;
  case 5:
    func_0x0000f250(0x32);
    aiStack_18[0] = 5;
    *(undefined1 *)(iVar9 + 0xf6) = 3;
    FUN_00c499d4();
LAB_00c20a60:
    uVar2 = 0;
  }
  uVar5 = func_0x000099a0(*(undefined4 *)(iVar9 + 0xe8),aiStack_18,0xffffffff);
  for (; (*(byte *)(iVar9 + 0xf6) != uVar2 && (iVar4 != 0)); iVar4 = iVar4 + -1) {
    uVar5 = func_0x0000f250(1);
  }
switchD_00c20990_caseD_2:
  return uVar5;
}



//#### FUNC 00c2a318 size=144 instr=56 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c2a318(void)

{
  undefined1 *puVar1;
  int *piVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  
  puVar1 = _DAT_00c2a378;
  if ((*(char *)(_DAT_00c2a374 + 4) == '\0') && (*(char *)(_DAT_00c2a374 + 5) != '\0')) {
    FUN_00c4839e(0x20);
    puVar1[3] = 0;
    FUN_00c20466(2);
    piVar2 = _DAT_00c2a37c;
    func_0x0080b1d8(1,*puVar1,0);
    if (*piVar2 == 0) {
      iVar4 = func_0x00068cce(0x274);
      *piVar2 = iVar4;
    }
    FUN_00c2a15c();
    FUN_00c49b14(6,1);
    return 2;
  }
  _DAT_00c2a378[3] = 1;
  pbVar3 = _DAT_00c46ef4;
  uVar5 = (uint)*_DAT_00c46ef4;
  if ((uVar5 < 9) && (uVar5 != *(uint *)(_DAT_00c46efc + (*_DAT_00c46ef8 % 5) * 8))) {
    return uVar5;
  }
  func_0x00804368(1);
  uVar5 = FUN_00c46d36();
  pbVar3[2] = 2;
  return uVar5;
}



//#### FUNC 00c2a380 size=24 instr=10 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a380(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_00c2a398;
  while (*pcVar1 == '\x06') {
    func_0x00804450(1);
    FUN_00c2a240();
  }
  return;
}



//#### FUNC 00c2a418 size=262 instr=87 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a418(void)

{
  int *piVar1;
  int iVar2;
  
  func_0x0080b930(0);
  iVar2 = FUN_00c263a0();
  if (iVar2 != 0) {
    FUN_00c263dc(1);
  }
  FUN_00c4d3e8();
  func_0x0080b9a4();
  func_0x008042b0(0x21800,0);
  func_0x008042b0(0x22000,0);
  func_0x008042ce(0x21800,0x80);
  func_0x008042ce(0x22000,0x80);
  func_0x0000a37c();
  FUN_00c2608c();
  func_0x008041dc();
  thunk_EXT_FUN_0000f2a0();
  func_0x0000f22e(0);
  FUN_00c483a8(60000,4,0x3ff,0,0);
  func_0x00c2a10c(1);
  *_DAT_00c4a5c0 = *_DAT_00c4a5c0 & 0xfffffffc;
  disableIRQinterrupts();
  iVar2 = FUN_00c4a4d4();
  if (iVar2 != 0) {
    return;
  }
  func_0x00001474(3,10);
  func_0x0000f204(5);
  func_0x008047e0(1);
  func_0x00804818(1);
  func_0x000012f4(6,1);
  func_0x0000f204(5);
  func_0x000011a0(8);
  func_0x000011a0(9);
  piVar1 = _DAT_00c4a5c4;
  func_0x0000f204(5);
  func_0x000011a0(2);
  iVar2 = *piVar1;
  *(undefined4 *)(iVar2 + 0x60) = 1;
  *(uint *)(iVar2 + 0xd8) = *(uint *)(iVar2 + 0xd8) & 0xfffffff9;
  FUN_00c47e64(0);
  FUN_00c47770(piVar1,0);
  func_0x008041dc();
  func_0x008041b0();
  FUN_00c483c0();
  do {
    WaitForInterrupt();
  } while( true );
}



//#### FUNC 00c2a6c0 size=24 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a6c0(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2a6d8;
  *_DAT_00c2a6d8 = *_DAT_00c2a6d8 & 0x7fffffff;
  puVar1[0x25] = puVar1[0x25] | 0x100000;
  return;
}



//#### FUNC 00c2a6dc size=16 instr=6 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2a6dc(void)

{
  *_DAT_00c2a6ec = *_DAT_00c2a6ec & 0xffefffff;
  return 1;
}



//#### FUNC 00c2a6f0 size=248 instr=93 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a6f0(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  undefined4 uVar4;
  
  puVar2 = _DAT_00c2a7ec;
  puVar1 = _DAT_00c2a7e8;
  *_DAT_00c2a7e8 = *_DAT_00c2a7e8 & 0x8fffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 7) << 0x1c;
  puVar1[1] = puVar1[1] & 0x1fffffff;
  puVar1[1] = puVar1[1] | (uint)*(byte *)(param_1 + 6) << 0x1d;
  puVar1[1] = puVar1[1] & 0xe0ffffff;
  puVar1[1] = puVar1[1] | (uint)*(byte *)(param_1 + 0x22) << 0x18;
  puVar1[1] = puVar1[1] & 0xffffff8f;
  puVar1[1] = (*(byte *)(param_1 + 0xd) & 7) << 4 | puVar1[1];
  puVar1[1] = puVar1[1] & 0xfffffcff;
  puVar1[1] = (*(byte *)(param_1 + 0xc) & 3) << 8 | puVar1[1];
  uVar4 = param_4;
  FUN_00c2f72c(2,0,(int)*(short *)(param_1 + 0xe),puVar1,param_4);
  FUN_00c2f72c(1,0,(int)*(short *)(param_1 + 0x10));
  *puVar2 = *puVar2 | 0x100;
  do {
  } while ((*puVar2 & 0x100) != 0);
  FUN_00c2f72c(7,0,(int)*(short *)(param_1 + 0x12),*puVar2,uVar4);
  FUN_00c2f72c(6,0,(int)*(short *)(param_1 + 0x14));
  uVar3 = *puVar2;
  *puVar2 = uVar3 | 0x100;
  do {
  } while ((*puVar2 & 0x100) != 0);
  FUN_00c2f72c(4,0,param_4,uVar3 | 0x100,uVar4);
  *puVar2 = *puVar2 | 0x100;
  do {
  } while ((*puVar2 & 0x100) != 0);
  FUN_00c2f72c(0,0,param_3 | param_2 << 4);
  *puVar2 = *puVar2 | 0x100;
  do {
  } while ((int)(*puVar2 << 0x17) < 0);
  return;
}



//#### FUNC 00c2a7f0 size=254 instr=92 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2a7f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar1 = _DAT_00c2a8f0;
  *_DAT_00c2a8f0 = *_DAT_00c2a8f0 & 0xfffffff8;
  *puVar1 = (uint)*(byte *)(param_1 + 0x19) | *puVar1;
  puVar2 = _DAT_00c2a8f4;
  *_DAT_00c2a8f4 = *_DAT_00c2a8f4 & 0xffffe0ff;
  *puVar2 = *puVar2 | (uint)*(byte *)(param_1 + 0x22) << 8;
  FUN_00c2f72c(10,0,(int)*(char *)(param_1 + 0x1c));
  FUN_00c2f72c(0xb,0,(int)*(char *)(param_1 + 0x1b));
  *puVar1 = *puVar1 | 0x10000;
  do {
  } while ((*puVar1 & 0x10000) != 0);
  FUN_00c2f72c(0xd,0,(int)*(short *)(param_1 + 0x1e));
  FUN_00c2f72c(0xc,0,(int)*(short *)(param_1 + 0x20));
  *puVar1 = *puVar1 | 0x10000;
  do {
  } while ((*puVar1 & 0x10000) != 0);
  FUN_00c2f72c(8,0,param_2);
  FUN_00c2f72c(9,0,param_3);
  *puVar1 = *puVar1 | 0x10000;
  puVar3 = _DAT_00c2a8fc;
  puVar2 = _DAT_00c2a8f8;
  do {
  } while ((int)(*puVar1 << 0xf) < 0);
  *_DAT_00c2a8f8 = *_DAT_00c2a8f8 | 0x4000;
  *puVar3 = *puVar3 | 6;
  puVar1 = _DAT_00c2a900;
  *_DAT_00c2a900 = *_DAT_00c2a900 & 0xfffff8ff | (uint)*(byte *)(param_1 + 0x26) << 8;
  *puVar1 = *puVar1 & 0xfff8ffff | (uint)*(byte *)(param_1 + 0x25) << 0x10;
  *puVar1 = *puVar1 & 0xfffffff | (uint)*(byte *)(param_1 + 0x23) << 0x1c;
  FUN_00c2f690(1000);
  *puVar2 = *puVar2 & 0xffffbfff;
  return;
}



//#### FUNC 00c2aad8 size=50 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2aad8(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2ab0c;
  *_DAT_00c2ab0c = *_DAT_00c2ab0c & 0xfffffffe;
  puVar1[-0x10] = puVar1[-0x10] & 0xfffffffb;
  puVar1[-0xf] = puVar1[-0xf] & 0xfffffffb;
  puVar1[0x141d] = puVar1[0x141d] & 0xfffffffd;
  return;
}



//#### FUNC 00c2ab10 size=198 instr=75 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2ab10(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  
  *_DAT_00c2abd8 = *_DAT_00c2abd8 | 2;
  puVar2 = _DAT_00c2abe0;
  puVar1 = _DAT_00c2abdc;
  *_DAT_00c2abdc = *_DAT_00c2abdc & 0xfffffffe;
  puVar3 = _DAT_00c2abe4;
  *_DAT_00c2abe4 = *_DAT_00c2abe4 & 0xfffffffb;
  puVar4 = _DAT_00c2abe8;
  *_DAT_00c2abe8 = *_DAT_00c2abe8 & 0xfffffffb;
  *puVar2 = *puVar2 | 8;
  *puVar4 = *puVar4 | 4;
  *puVar3 = *puVar3 | 4;
  *puVar1 = *puVar1 | 1;
  puVar1 = _DAT_00c2abec;
  *_DAT_00c2abec = *_DAT_00c2abec & 0xfffffffe;
  puVar1[-8] = puVar1[-8] | 1;
  iVar5 = func_0x008047bc();
  puVar1 = _DAT_00c2abf4;
  if (iVar5 == _DAT_00c2abf0) {
    uVar6 = *_DAT_00c2abf4 | 4;
  }
  else {
    *_DAT_00c2abf4 = *_DAT_00c2abf4 & 0xfffffffb;
    *puVar1 = *puVar1 | 0x40;
    uVar6 = *puVar1 | 0x20;
  }
  *puVar1 = uVar6;
  *puVar1 = *puVar1 | 1;
  puVar1 = _DAT_00c2abf8;
  *_DAT_00c2abf8 = *_DAT_00c2abf8 | 0x80000;
  puVar1[1] = puVar1[1] & 0xfffffff | 0x50000000;
  puVar1 = _DAT_00c2abfc;
  *_DAT_00c2abfc = *_DAT_00c2abfc & 0x8fffffff;
  *puVar1 = *puVar1 & 0xf8ffffff;
  *puVar1 = *puVar1 | 0x1000000;
  return;
}



//#### FUNC 00c2ac00 size=74 instr=25 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2ac00(undefined4 param_1)

{
  undefined1 auStack_38 [52];
  
  func_0x00c4e890(auStack_38,param_1);
  FUN_00c2ab10();
  FUN_00c2f778();
  FUN_00c2f94c(auStack_38);
  FUN_00c2f9c4(auStack_38);
  FUN_00c2fa68(auStack_38);
  FUN_00c2fadc(auStack_38);
  func_0x00c2fca8(auStack_38);
  FUN_00c2fd48();
  FUN_00c2fdc4();
  *_DAT_00c2ac4c = *_DAT_00c2ac4c & 0xfffffffe;
  return;
}



//#### FUNC 00c2ac50 size=106 instr=40 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2ac50(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 auStack_50 [8];
  uint auStack_48 [16];
  
  FUN_00c12674();
  FUN_00c125d0(_DAT_00c2acbc,2);
  iVar1 = FUN_00c2602e();
  if (iVar1 == 0) {
    uVar3 = 1;
  }
  else {
    FUN_00c20288(auStack_48,0x40);
    iVar2 = FUN_00c23a98(auStack_50);
    iVar1 = _DAT_00c2acc0;
    if ((iVar2 == -1) || ((auStack_48[0xf] & 0xff000000) != 0xa5000000)) {
      FUN_00c2ac00(1);
      FUN_00c2023c(_DAT_00c2acc0,0x40);
      goto LAB_00c2ac94;
    }
    iVar2 = 0;
    do {
      *(uint *)(iVar1 + iVar2 * 4) = auStack_48[iVar2];
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0x10);
    uVar3 = 0;
  }
  FUN_00c2ac00(uVar3);
LAB_00c2ac94:
  FUN_00c2f540();
  return;
}



//#### FUNC 00c2acfc size=52 instr=23 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2acfc(int param_1)

{
  uint uVar1;
  
  if (((0x7d < (*_DAT_00c2ad30 & 0xfff) >> 4) && (0x14 < param_1)) ||
     (((*_DAT_00c2ad30 & 0xfff) >> 4 < 2 && (param_1 < -0x14)))) {
    return 1;
  }
  if (param_1 < 1) {
    uVar1 = *_DAT_00c2ad30 - 0x50;
  }
  else {
    uVar1 = *_DAT_00c2ad30 + 0x50;
  }
  *_DAT_00c2ad30 = uVar1;
  return 0;
}



//#### FUNC 00c2ad34 size=10 instr=4 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c2ad34(void)

{
  return (*_DAT_00c2ad40 & 0xfff) >> 4;
}



//#### FUNC 00c2c000 size=178 instr=71 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2c000(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  char *pcVar5;
  short *psVar6;
  char *pcVar7;
  char cVar8;
  undefined4 uVar9;
  uint uVar10;
  int extraout_r2;
  byte bVar11;
  int iVar12;
  int iVar13;
  undefined4 uStack_14;
  
  iVar12 = _DAT_00c266e8;
  iVar4 = _DAT_00c266b8;
  pbVar3 = _DAT_00c266b4;
  iVar2 = _DAT_00c266b0;
  iVar13 = _DAT_00c26504;
  if (param_1 == _DAT_00c2c088) {
    FUN_00c266e0(0);
LAB_00c2c05a:
    *(undefined1 *)(_DAT_00c2c0a0 + 2) = 6;
    func_0x0000b40c();
    iVar13 = 0;
    do {
      if (*(int *)(_DAT_00c46de4 + iVar13 * 8) == 0xb) {
        *_DAT_00c46de8 = iVar13;
        break;
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 != 5);
    FUN_00c46d36();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (param_1 < _DAT_00c2c088) {
    if (param_1 == _DAT_00c2c088 - 3) {
      do {
        param_1 = func_0x0080bac0();
LAB_00c2c042:
        if (param_1 == _DAT_00c2c098) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        uVar10 = _DAT_00c2c09c;
LAB_00c2c03a:
      } while (param_1 == uVar10);
    }
    else if (param_1 < _DAT_00c2c088 - 3) {
      if (param_1 == _DAT_00c2c088 - 7) {
        FUN_00c48024(0x20,0);
        goto LAB_00c2c05a;
      }
    }
    else {
      if (param_1 == _DAT_00c2c08c) {
        FUN_00c262fc(_DAT_00c26504,param_2,param_3,param_4);
        FUN_00c26434(*(undefined1 *)(iVar13 + 0xe),*(undefined1 *)(iVar13 + 0xf));
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
      if (param_1 == _DAT_00c2c08c + 1) {
        FUN_00c2691e(_DAT_00c26998);
        *(undefined1 *)(iVar12 + 1) = 1;
        return;
      }
    }
    return;
  }
  if (param_1 != _DAT_00c2c090) {
    if (_DAT_00c2c090 <= param_1) goto LAB_00c2c042;
    uVar10 = _DAT_00c2c094;
    goto LAB_00c2c03a;
  }
  uStack_14 = param_4;
  FUN_00c2697c(_DAT_00c266b0);
  *(undefined2 *)(iVar4 + (uint)*pbVar3 * 2) = *(undefined2 *)(iVar2 + 4);
  FUN_00c26574(iVar4,0,9,&uStack_14,(int)&uStack_14 + 2,param_2,param_3);
  pcVar5 = _DAT_00c266bc;
  iVar12 = 0;
  iVar13 = 0;
  do {
    iVar1 = iVar13 * 2;
    iVar13 = iVar13 + 1;
    iVar12 = iVar12 + (uint)*(ushort *)(iVar4 + iVar1);
  } while (iVar13 != 10);
  uVar10 = (iVar12 - (uStack_14 & 0xffff)) - (uStack_14 >> 0x10) >> 3;
  *_DAT_00c266c0 = uVar10;
  cVar8 = FUN_00c26520(uVar10);
  bVar11 = *pbVar3;
  *pcVar5 = cVar8;
  bVar11 = bVar11 + 1;
  if (bVar11 == 10) {
    bVar11 = 0;
  }
  *pbVar3 = bVar11;
  psVar6 = _DAT_00c266cc;
  uVar9 = _DAT_00c266c8;
  if (extraout_r2 - 1U < 0xc1c) {
    if (*_DAT_00c266c4 == '\f') {
LAB_00c26666:
      *(undefined1 *)(iVar2 + 6) = 1;
      uVar9 = _DAT_00c266d0;
      if (*psVar6 == 0x78) {
        *psVar6 = 0;
        func_0x00804444(uVar9);
      }
      *psVar6 = *psVar6 + 1;
      goto LAB_00c26682;
    }
    _DAT_00c266c4[2] = '\n';
  }
  else {
    if (extraout_r2 - 1U < 0xce4) goto LAB_00c26666;
    if (*(char *)(iVar2 + 6) == '\0') goto LAB_00c26682;
    *(undefined1 *)(iVar2 + 6) = 0;
    uVar9 = _DAT_00c266dc;
    *_DAT_00c266cc = 0x77;
  }
  func_0x00804444(uVar9);
LAB_00c26682:
  pcVar7 = _DAT_00c266d4;
  if (*pcVar5 != *_DAT_00c266d4) {
    func_0x0080708c(_DAT_00c266d8);
  }
  *pcVar7 = *pcVar5;
  return;
}



//#### FUNC 00c2c0a4 size=80 instr=31 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2c0a4(undefined4 param_1)

{
  if (((*_DAT_00c2c0c4 == '\f') && (0x32 < *_DAT_00c2c0c8)) && (*_DAT_00c2c0cc != '\0')) {
    *_DAT_00c2c0cc = '\0';
    FUN_00c12674();
    FUN_00c4839e(0x20);
    FUN_00c125d0(_DAT_00c2acf4,2);
    FUN_00c2ac00(1);
    FUN_00c2023c(_DAT_00c2acf8,0x40);
    FUN_00c2aad8();
    return 0x20;
  }
  return param_1;
}



//#### FUNC 00c2c0d0 size=26 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c263e8) */

void FUN_00c2c0d0(void)

{
  undefined4 extraout_r2;
  undefined4 in_r3;
  undefined8 uVar1;
  
  func_0x0080b214(3);
  uVar1 = FUN_00c263a0();
  if ((int)uVar1 != 0) {
    func_0x00806138(0x1e,(int)((ulonglong)uVar1 >> 0x20),extraout_r2,in_r3);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c2c0ea size=28 instr=11 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2c0ea(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_00c2c108;
  while (*pcVar1 == '\f') {
    FUN_00c2c0a4();
    func_0x00804450(1);
    FUN_00c2c000();
  }
  return;
}



//#### FUNC 00c2c128 size=40 instr=14 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2c128(void)

{
  int iVar1;
  
  FUN_00c2c0d0();
  FUN_00c2c0ea();
  iVar1 = FUN_00c263a0();
  if (iVar1 != 0) {
    FUN_00c263dc(1);
  }
  *(undefined1 *)(_DAT_00c2c124 + 1) = 0xc;
  return;
}



//#### FUNC 00c2e000 size=50 instr=19 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e000(byte *param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e034;
  *_DAT_00c2e034 = *_DAT_00c2e034 & 0xf0ffffff;
  *puVar1 = *puVar1 | (uint)*param_1 << 0x18;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 | 1;
  return 1;
}



//#### FUNC 00c2e038 size=16 instr=6 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e038(void)

{
  *_DAT_00c2e048 = *_DAT_00c2e048 | 2;
  return 1;
}



//#### FUNC 00c2e04c size=86 instr=33 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e04c(int param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e0a4;
  *_DAT_00c2e0a4 = *_DAT_00c2e0a4 & 0xc0ffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 5) << 0x18;
  *puVar1 = *puVar1 & 0xff0fffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 3) << 0x14;
  *puVar1 = *puVar1 & 0xfffff0ff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 1) << 8;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 | 1;
  return 1;
}



//#### FUNC 00c2e0bc size=50 instr=19 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e0bc(int param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e0f0;
  *_DAT_00c2e0f0 = *_DAT_00c2e0f0 & 0xf0ffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 2) << 0x18;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 | 1;
  return 1;
}



//#### FUNC 00c2e0f4 size=16 instr=6 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e0f4(void)

{
  *_DAT_00c2e104 = *_DAT_00c2e104 | 2;
  return 1;
}



//#### FUNC 00c2e108 size=80 instr=30 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e108(int param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = func_0x008047bc();
  puVar1 = _DAT_00c2e15c;
  if (iVar2 == _DAT_00c2e158) {
    uVar3 = *_DAT_00c2e15c | 4;
  }
  else {
    uVar3 = *_DAT_00c2e15c & 0xfffffffb;
  }
  *_DAT_00c2e15c = uVar3;
  *puVar1 = *puVar1 | 0x40;
  *puVar1 = *puVar1 & 0xfff0ffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 4) << 0x10;
  *puVar1 = *puVar1 | 1;
  *puVar1 = *puVar1 | 0x20;
  return 1;
}



//#### FUNC 00c2e1bc size=44 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e1bc(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e1e8;
  *_DAT_00c2e1e8 = *_DAT_00c2e1e8 & 0xfffffeff;
  *puVar1 = *puVar1 | 0x200;
  FUN_00c2f690(1);
  *puVar1 = *puVar1 | 0x100;
  return 1;
}



//#### FUNC 00c2e1ec size=40 instr=15 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e1ec(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e214;
  *_DAT_00c2e214 = *_DAT_00c2e214 | 0x80000;
  *puVar1 = *puVar1 | 0x10000;
  *puVar1 = *puVar1 | 0x40;
  *puVar1 = *puVar1 | 0x20;
  return 1;
}



//#### FUNC 00c2e218 size=56 instr=21 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e218(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e250;
  *_DAT_00c2e250 = *_DAT_00c2e250 | 0x80000;
  *puVar1 = *puVar1 | 0x10;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 | 2;
  *puVar1 = *puVar1 | 1;
  return 1;
}



//#### FUNC 00c2e254 size=116 instr=43 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e254(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e2c8;
  *_DAT_00c2e2c8 = *_DAT_00c2e2c8 | 0x40000;
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 | 0x20;
  *puVar1 = *puVar1 & 0xfffffeff;
  *puVar1 = *puVar1 & 0xffffff7f;
  *puVar1 = *puVar1 & 0xffffffef;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 & 0xfffffffd;
  FUN_00c2f690(1);
  *puVar1 = *puVar1 | 0x40;
  *puVar1 = *puVar1 | 0x100;
  *puVar1 = *puVar1 | 0x80;
  return 1;
}



//#### FUNC 00c2e2cc size=116 instr=43 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e2cc(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e340;
  *_DAT_00c2e340 = *_DAT_00c2e340 | 0x40000;
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 | 0x20;
  *puVar1 = *puVar1 & 0xfffffeff;
  *puVar1 = *puVar1 & 0xffffff7f;
  *puVar1 = *puVar1 & 0xffffffef;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 | 2;
  FUN_00c2f690(1);
  *puVar1 = *puVar1 | 0x40;
  *puVar1 = *puVar1 | 0x100;
  *puVar1 = *puVar1 | 0x80;
  return 1;
}



//#### FUNC 00c2e344 size=32 instr=12 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e344(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e364;
  *_DAT_00c2e364 = *_DAT_00c2e364 | 0x10;
  *puVar1 = *puVar1 & 0xfffffff7;
  *puVar1 = *puVar1 & 0xfffffffb;
  return 1;
}



//#### FUNC 00c2e3d4 size=162 instr=60 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e3d4(void)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = _DAT_00c2e47c;
  puVar1 = _DAT_00c2e478;
  *_DAT_00c2e478 = *_DAT_00c2e478 | 0x80000000;
  *puVar1 = *puVar1 & 0xffbfffff;
  *puVar1 = *puVar1 | 0x200000;
  *puVar1 = *puVar1 | 0x100000;
  *puVar1 = *puVar1 & 0xfff7ffff;
  *puVar1 = *puVar1 & 0xfffdffff;
  *puVar1 = *puVar1 & 0xfffeffff;
  *puVar2 = *puVar2 & 0xffffff7f;
  FUN_00c2f690(1);
  *puVar1 = *puVar1 | 0x400000;
  *puVar1 = *puVar1 | 0x80000;
  *puVar1 = *puVar1 & 0xfffbffff;
  *puVar1 = *puVar1 | 0x20000;
  *puVar1 = *puVar1 | 0x10000;
  uVar3 = FUN_00c2f6f8(0);
  if ((uVar3 & 0xf0) != 0) {
    *puVar2 = *puVar2 | 0x80;
  }
  FUN_00c2f690(1);
  *puVar1 = *puVar1 & 0xffefffff;
  return 1;
}



//#### FUNC 00c2e480 size=138 instr=52 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e480(void)

{
  uint *puVar1;
  
  *_DAT_00c2e50c = *_DAT_00c2e50c | 0x1000000;
  puVar1 = _DAT_00c2e510;
  *_DAT_00c2e510 = *_DAT_00c2e510 | 0x8000;
  *puVar1 = *puVar1 | 0x4000;
  *puVar1 = *puVar1 | 0x2000;
  *puVar1 = *puVar1 | 0x1000;
  *puVar1 = *puVar1 | 0x800;
  *puVar1 = *puVar1 | 0x400;
  *puVar1 = *puVar1 | 0x200;
  *puVar1 = *puVar1 | 0x100;
  *puVar1 = *puVar1 | 0x80;
  *puVar1 = *puVar1 | 0x40;
  *puVar1 = *puVar1 | 0x20;
  *puVar1 = *puVar1 | 0x10;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 | 2;
  return 1;
}



//#### FUNC 00c2e514 size=36 instr=13 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e514(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2e538;
  *_DAT_00c2e538 = *_DAT_00c2e538 | 1;
  FUN_00c2f690(1);
  *puVar1 = *puVar1 & 0xfffffffe;
  return 1;
}



//#### FUNC 00c2e53c size=80 instr=25 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e53c(undefined4 param_1)

{
  FUN_00c2e0bc();
  FUN_00c2e108(param_1);
  FUN_00c2e480();
  FUN_00c2e0f4();
  FUN_00c2fbfc(param_1,0x98a);
  FUN_00c2e514();
  FUN_00c2e000(param_1);
  FUN_00c2e04c(param_1);
  FUN_00c2e3d4();
  FUN_00c2e038();
  *_DAT_00c2e0b8 = *_DAT_00c2e0b8 | 2;
  return 1;
}



//#### FUNC 00c2e57c size=76 instr=22 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c2e57c(undefined4 param_1)

{
  FUN_00c2e0bc();
  FUN_00c2e108(param_1);
  FUN_00c2e480();
  FUN_00c2e0f4();
  FUN_00c2fbfc(param_1,0x98a);
  FUN_00c2e514();
  FUN_00c2e000(param_1);
  FUN_00c2e04c(param_1);
  FUN_00c2e1ec();
  FUN_00c2e218();
  FUN_00c2e254();
  FUN_00c2e344();
  FUN_00c2e038();
  *_DAT_00c2e0b8 = *_DAT_00c2e0b8 | 2;
  return 1;
}



//#### FUNC 00c2e60c size=134 instr=52 vfp=0 callers=10

void FUN_00c2e60c(int param_1,short *param_2,uint param_3,int param_4,int param_5)

{
  longlong lVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  
  if (param_3 == 0x10) {
    iVar5 = 3;
    goto LAB_00c2e62e;
  }
  if (param_3 < 0x11) {
    if (param_3 == 8) {
      iVar5 = 4;
      goto LAB_00c2e62e;
    }
  }
  else {
    if (param_3 == 0x20) {
      iVar5 = 2;
      goto LAB_00c2e62e;
    }
    if (param_3 == 0x40) {
      iVar5 = 1;
      goto LAB_00c2e62e;
    }
  }
  iVar5 = 0;
LAB_00c2e62e:
  uVar3 = 0;
  iVar4 = 0;
  lVar1 = 0;
  uVar6 = 0;
  psVar2 = param_2;
  while( true ) {
    if (param_2 + param_3 == psVar2) break;
    lVar1 = (int)*psVar2 * (int)*(short *)(param_5 + (uVar6 << iVar5) * 2) + lVar1;
    uVar7 = (int)*(short *)(param_4 + (uVar6 << iVar5) * 2) * (int)*psVar2;
    bVar8 = uVar3 < uVar7;
    uVar3 = uVar3 - uVar7;
    iVar4 = (iVar4 - ((int)uVar7 >> 0x1f)) - (uint)bVar8;
    uVar6 = uVar6 + param_1 & param_3 - 1;
    psVar2 = psVar2 + 1;
  }
  *DAT_00c2e694 = (uint)lVar1 >> 0xe | (int)((ulonglong)lVar1 >> 0x20) << 0x12;
  *DAT_00c2e698 = uVar3 >> 0xe | iVar4 << 0x12;
  return;
}



//#### FUNC 00c2e69c size=36 instr=12 vfp=6 callers=6

float FUN_00c2e69c(float param_1)

{
  return ((float)(DAT_00c2e6c4 + ((int)param_1 >> 1)) +
         param_1 * (float)(DAT_00c2e6c0 - ((int)param_1 >> 1))) * 0.5;
}



//#### FUNC 00c2e6c8 size=40 instr=11 vfp=8 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float FUN_00c2e6c8(float param_1)

{
  float fVar1;
  
  fVar1 = (float)(_DAT_00c2e6f0 - ((int)param_1 >> 1));
  return (-fVar1 * param_1 * 0.5 * fVar1 + 1.5) * fVar1;
}



//#### FUNC 00c2e6fe size=156 instr=64 vfp=0 callers=7

void FUN_00c2e6fe(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  uint *puVar2;
  undefined4 uVar3;
  undefined2 *puVar4;
  int iVar5;
  
  puVar2 = DAT_00c2e79c;
  *DAT_00c2e79c = *DAT_00c2e79c & 0x8000ffff;
  *puVar2 = *puVar2;
  *puVar2 = *puVar2 & 0xffff8000;
  *puVar2 = param_1 * 4 - 4U & 0x7fff | *puVar2;
  *puVar2 = *puVar2 | 0x8000;
  *puVar2 = *puVar2 | 0x80000000;
  do {
  } while ((int)*puVar2 < 0);
  FUN_00c2f690(1);
  for (iVar5 = 0; uVar3 = DAT_00c2e7a0, param_1 * 2 != iVar5; iVar5 = iVar5 + 2) {
    puVar4 = (undefined2 *)((iVar5 + 0x20018000) * 2);
    *(undefined2 *)(param_2 + iVar5) = *puVar4;
    *(undefined2 *)(param_3 + iVar5) = puVar4[1];
  }
  for (iVar5 = 0; iVar5 != param_1; iVar5 = iVar5 + 1) {
    uVar1 = *(ushort *)(param_2 + iVar5 * 2);
    if ((int)(short)uVar1 << 0x14 < 0) {
      *(ushort *)(param_2 + iVar5 * 2) = uVar1 | (ushort)uVar3;
    }
    uVar1 = *(ushort *)(param_3 + iVar5 * 2);
    if ((int)(short)uVar1 << 0x14 < 0) {
      *(ushort *)(param_3 + iVar5 * 2) = uVar1 | (ushort)uVar3;
    }
  }
  return;
}



//#### FUNC 00c2e7a4 size=272 instr=95 vfp=14 callers=3

int FUN_00c2e7a4(int param_1,int param_2,uint param_3,int param_4,undefined4 param_5,
                undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  uint *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  float *pfVar8;
  float *pfVar9;
  int iVar10;
  uint in_fpscr;
  undefined4 uVar11;
  float fVar12;
  float fVar13;
  float local_e4 [46];
  
  uVar3 = func_0x00068cc6(0x100);
  func_0x00068c24(uVar3,0,0x100);
  uVar4 = func_0x00068cc6(0x100);
  func_0x00068c24(uVar4,0,0x100);
  puVar1 = DAT_00c2e8c0;
  fVar13 = DAT_00c2e8b4;
  pfVar8 = local_e4;
  pfVar9 = pfVar8;
  for (iVar10 = param_1; iVar10 <= param_2; iVar10 = iVar10 + param_3) {
    FUN_00c2f72c(7,0,iVar10);
    *puVar1 = *puVar1 | 0x100;
    do {
    } while ((*puVar1 & 0x100) != 0);
    FUN_00c2f690(1);
    *pfVar9 = fVar13;
    for (iVar7 = 0; iVar7 != param_4; iVar7 = iVar7 + 1) {
      FUN_00c2e6fe(param_5,uVar3,uVar4);
      FUN_00c2e60c(param_6,uVar3,param_5,param_7,param_8);
      uVar11 = VectorSignedToFloat(*DAT_00c2e8bc * *DAT_00c2e8bc + *DAT_00c2e8b8 * *DAT_00c2e8b8,
                                   (byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (float)FUN_00c2e69c(uVar11);
      *pfVar9 = *pfVar9 + fVar12;
    }
    pfVar9 = pfVar9 + 1;
  }
  uVar6 = 0;
  for (uVar5 = 1; uVar5 <= (uint)(param_2 - param_1) / param_3; uVar5 = uVar5 + 1) {
    pfVar9 = pfVar8 + 1;
    fVar13 = *pfVar8;
    pfVar8 = pfVar8 + 1;
    uVar2 = uVar5;
    if (fVar13 < *pfVar9) {
      *pfVar8 = fVar13;
      uVar2 = uVar6;
    }
    uVar6 = uVar2;
  }
  func_0x00068cca(uVar3);
  func_0x00068cca(uVar4);
  return param_3 * uVar6 + param_1;
}



//#### FUNC 00c2ec24 size=138 instr=54 vfp=0 callers=2

int FUN_00c2ec24(int param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  uint *puVar3;
  ushort *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  puVar3 = DAT_00c2ecb0;
  *DAT_00c2ecb0 = *DAT_00c2ecb0 & 0x8000ffff;
  *puVar3 = *puVar3;
  *puVar3 = *puVar3 & 0xffff8000;
  *puVar3 = *puVar3 | 0x8000;
  *puVar3 = param_2 * 4 - 4U & 0x7fff | *puVar3;
  *puVar3 = *puVar3 | 0x80000000;
  do {
  } while ((int)*puVar3 < 0);
  uVar7 = 0;
  for (iVar6 = 0; iVar6 != param_2; iVar6 = iVar6 + 1) {
    if (param_1 == 0) {
      puVar4 = (ushort *)((iVar6 + 0x1000c000) * 4);
      uVar1 = *puVar4;
      uVar2 = *puVar4;
    }
    else {
      uVar1 = *(ushort *)(DAT_00c2ecb4 + iVar6 * 4);
      uVar2 = *(ushort *)(DAT_00c2ecb4 + iVar6 * 4);
    }
    uVar5 = (uint)uVar2;
    if ((uVar1 & 0x800) != 0) {
      uVar5 = (uint)(short)(uVar2 | (ushort)DAT_00c2ecb8);
    }
    uVar7 = uVar7 + uVar5;
  }
  return (uVar7 ^ (int)uVar7 >> 0x1f) - ((int)uVar7 >> 0x1f);
}



//#### FUNC 00c2ecbc size=124 instr=47 vfp=0 callers=2

int FUN_00c2ecbc(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 uStack_90;
  int local_8c [26];
  
  puVar1 = DAT_00c2ed38;
  puVar9 = &uStack_90;
  for (iVar8 = param_1; iVar8 <= param_2; iVar8 = iVar8 + param_3) {
    FUN_00c2f72c(0xb,0,iVar8);
    *puVar1 = *puVar1 | 0x10000;
    do {
    } while ((*puVar1 & 0x10000) != 0);
    FUN_00c2f690(1);
    uVar4 = FUN_00c2ec24(0,param_4);
    puVar9 = puVar9 + 1;
    *puVar9 = uVar4;
  }
  uVar3 = 0;
  piVar5 = local_8c;
  for (uVar7 = 1; uVar7 <= (uint)(param_2 - param_1) / param_3; uVar7 = uVar7 + 1) {
    piVar6 = piVar5 + 1;
    uVar2 = uVar7;
    if (*piVar5 < *piVar6) {
      *piVar6 = *piVar5;
      uVar2 = uVar3;
    }
    uVar3 = uVar2;
    piVar5 = piVar6;
  }
  return param_3 * uVar3 + param_1;
}



//#### FUNC 00c2f0a4 size=270 instr=91 vfp=13 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float FUN_00c2f0a4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  float fVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined8 uVar10;
  undefined8 uVar11;
  
  uVar3 = func_0x00068cc6(0x100);
  func_0x00068c24(uVar3,0,0x100);
  uVar4 = func_0x00068cc6(0x100);
  func_0x00068c24(uVar4,0,0x100);
  piVar2 = _DAT_00c2f1bc;
  piVar1 = _DAT_00c2f1b4;
  FUN_00c2e6fe(param_1,uVar3,uVar4);
  FUN_00c2e60c(param_2,uVar3,param_1,param_3,param_4);
  iVar8 = *piVar1;
  iVar5 = *piVar2;
  uVar6 = func_0x000003f8(iVar5 * iVar5 + iVar8 * iVar8);
  uVar9 = FUN_00c4d890(uVar6);
  FUN_00c2e60c(param_2,uVar4,param_1,param_3,param_4);
  iVar8 = *piVar1;
  iVar5 = *piVar2;
  uVar6 = func_0x000003f8(iVar5 * iVar5 + iVar8 * iVar8);
  uVar6 = FUN_00c4d890(uVar6);
  uVar10 = func_0x000004cc(uVar9,extraout_s1,0,_DAT_00c2f1b8);
  func_0x00000160((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0,0);
  FUN_00c496cc();
  uVar10 = func_0x0000041c();
  uVar11 = func_0x000004cc(uVar6,extraout_s1_00,0,_DAT_00c2f1b8);
  uVar10 = func_0x00000160((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),(int)uVar11,
                           (int)((ulonglong)uVar11 >> 0x20));
  func_0x00068cca(uVar3);
  func_0x00068cca(uVar4);
  fVar7 = (float)FUN_00c496cc((int)uVar10,(int)((ulonglong)uVar10 >> 0x20));
  return fVar7 * 0.5;
}



//#### FUNC 00c2f1c0 size=410 instr=135 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c2f308: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c2f30c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2f1c0(int param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  undefined2 *puVar9;
  uint uVar10;
  undefined2 *puVar11;
  undefined2 *puVar12;
  uint uVar13;
  
  iVar5 = func_0x00068cc6(0x100);
  func_0x00068c24(iVar5,0,0x100);
  iVar6 = func_0x00068cc6(0x100);
  func_0x00068c24(iVar6,0,0x100);
  iVar1 = _DAT_00c2f35c;
  uVar10 = 0;
  do {
    uVar13 = uVar10 >> 5;
    iVar8 = uVar10 * 2;
    if (uVar13 == 2) {
      *(short *)(iVar6 + uVar10 * 2) = -*(short *)(iVar8 + iVar1 + -0x80);
      sVar7 = *(short *)(uVar10 * -2 + iVar1 + 0xbe);
LAB_00c2f328:
      sVar7 = -sVar7;
    }
    else if (uVar13 == 3) {
      *(short *)(iVar6 + uVar10 * 2) = -*(short *)(uVar10 * -2 + iVar1 + 0xfe);
      sVar7 = *(short *)(iVar8 + iVar1 + -0xc0);
    }
    else {
      if (uVar13 == 1) {
        *(undefined2 *)(iVar6 + uVar10 * 2) = *(undefined2 *)(uVar10 * -2 + iVar1 + 0x7e);
        sVar7 = *(short *)(iVar8 + iVar1 + -0x40);
        goto LAB_00c2f328;
      }
      *(undefined2 *)(iVar6 + uVar10 * 2) = *(undefined2 *)(iVar1 + iVar8);
      sVar7 = *(short *)(uVar10 * -2 + iVar1 + 0x3e);
    }
    *(short *)(iVar5 + uVar10 * 2) = sVar7;
    uVar10 = uVar10 + 1;
    if (uVar10 == 0x80) {
      FUN_00c2a6c0();
      puVar9 = (undefined2 *)(_DAT_00c2f360 + param_2);
      uVar10 = 0;
      puVar11 = (undefined2 *)(&DAT_40030000 + param_2);
      do {
        puVar12 = puVar11 + 2;
        *puVar11 = *(undefined2 *)(iVar5 + (uVar10 & 0x7f) * 2);
        puVar11[1] = *(undefined2 *)(iVar6 + (uVar10 & 0x7f) * 2);
        puVar4 = _DAT_00c2f374;
        puVar3 = _DAT_00c2f368;
        puVar2 = _DAT_00c2f364;
        uVar10 = uVar10 + param_1 + 1;
        puVar11 = puVar12;
      } while (puVar9 != puVar12);
      *_DAT_00c2f374 = *_DAT_00c2f374 | 0x4000;
      *puVar2 = *puVar2 | 6;
      FUN_00c2f72c(4,0,0xffffffe0);
      *puVar3 = *puVar3 | 0x100;
      do {
      } while ((*puVar3 & 0x100) != 0);
      FUN_00c2f72c(3,0,1);
      *puVar3 = *puVar3 | 0x100;
      puVar2 = _DAT_00c2f36c;
      do {
      } while ((int)(*puVar3 << 0x17) < 0);
      *_DAT_00c2f36c = *_DAT_00c2f36c & 0x8000ffff;
      *puVar2 = _DAT_00c2f370 & param_2 << 0x10 | *puVar2;
      *puVar2 = *puVar2 & 0xffff8000;
      *puVar2 = *puVar2 | 0x1fc;
      *puVar2 = *puVar2 & 0xffff7fff;
      *puVar2 = *puVar2 | 0x80000000;
      FUN_00c2a6dc();
      FUN_00c2f690(100);
      *puVar4 = *puVar4 & 0xffffbfff;
      FUN_00c2f690(100);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}



//#### FUNC 00c2f540 size=290 instr=111 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2f540(void)

{
  undefined2 uVar1;
  uint *puVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  undefined4 auStack_2c [2];
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  ushort uStack_14;
  
  puVar2 = _DAT_00c2f66c;
  puVar4 = auStack_2c;
  puVar9 = _DAT_00c2f664;
  do {
    puVar8 = puVar9;
    puVar7 = puVar4;
    uVar6 = puVar8[1];
    *puVar7 = *puVar8;
    puVar7[1] = uVar6;
    puVar9 = puVar8 + 2;
    puVar4 = puVar7 + 2;
  } while (puVar9 != _DAT_00c2f664 + 6);
  uVar1 = *(undefined2 *)puVar9;
  *(undefined1 *)((int)puVar7 + 10) = *(undefined1 *)((int)puVar8 + 10);
  *(undefined2 *)(puVar7 + 2) = uVar1;
  uVar12 = *(uint *)(_DAT_00c2f668 + 0x34);
  iVar10 = 0;
  do {
    *(byte *)((int)auStack_2c + iVar10) =
         *(char *)((int)auStack_2c + iVar10) - (((byte)(uVar12 >> 0x18) & 0x1f) >> 1);
    iVar10 = iVar10 + 1;
  } while (iVar10 != 0x1b);
  uVar11 = *_DAT_00c2f66c;
  uVar5 = func_0x00001720(6);
  puVar3 = _DAT_00c2f670;
  *puVar2 = uVar11 & 0xfcc0ffff | uVar5 / _DAT_00c2f674 << 0x10;
  *puVar3 = *puVar3 | 0x280;
  puVar3[3] = puVar3[3] & 0xfffffff0 | 7;
  puVar2 = _DAT_00c2f678;
  *_DAT_00c2f678 = *_DAT_00c2f678 & 0xfffffffb | 0x2620;
  puVar2[2] = 1000;
  puVar2[3] = puVar2[3] & 0xffff | 0x30c08000;
  puVar2 = _DAT_00c2f67c;
  *_DAT_00c2f67c = *_DAT_00c2f67c & 0xf0ffff | (uVar12 >> 0x1d) << 0x1f | 0x16800000;
  puVar2[2] = puVar2[2] & 0xffff800e | 0xe00;
  puVar2[4] = puVar2[4] & 0xffffcfff | 0x1000;
  puVar2[8] = _DAT_00c2f680 & puVar2[8] | 0xe80000a7;
  puVar4 = _DAT_00c2f684;
  *_DAT_00c2f684 = auStack_2c[0];
  puVar4[1] = auStack_2c[1];
  puVar4[2] = uStack_24;
  puVar4[3] = uStack_20;
  puVar4[4] = uStack_1c;
  puVar4[5] = uStack_18;
  puVar4[6] = (uint)uStack_14;
  puVar2 = _DAT_00c2f688;
  *_DAT_00c2f688 = *_DAT_00c2f688 & 0x7fffffff;
  puVar2[-10] = puVar2[-10] & 0xffffc0ff | 0x1f00;
  *_DAT_00c2f68c = 1;
  return;
}



//#### FUNC 00c2f690 size=2 instr=1 vfp=0 callers=43

void FUN_00c2f690(void)

{
  return;
}



//#### FUNC 00c2f692 size=44 instr=19 vfp=0 callers=2

undefined4 FUN_00c2f692(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00c2f6c0;
  *DAT_00c2f6c0 = *DAT_00c2f6c0 & 0xffffff00;
  *puVar1 = param_1 | *puVar1;
  *puVar1 = *puVar1 & 0xfffff7ff;
  *puVar1 = *puVar1 | 0x10000;
  do {
  } while ((int)(*puVar1 << 0xf) < 0);
  return *DAT_00c2f6c4;
}



//#### FUNC 00c2f6f8 size=40 instr=18 vfp=0 callers=1

uint FUN_00c2f6f8(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  sbyte sVar4;
  
  if (param_1 < 0x10) {
    sVar4 = PTR_DAT_00c2f720[param_1];
    uVar2 = (uint)(byte)PTR_DAT_00c2f724[param_1];
    uVar3 = *(uint *)(PTR_DAT_00c2f728 + param_1 * 4);
  }
  else {
    uVar3 = 0;
    sVar4 = 0;
    uVar2 = 0;
  }
  iVar1 = FUN_00c2f692(uVar2 + param_2);
  return iVar1 >> sVar4 & uVar3;
}



//#### FUNC 00c2f72c size=106 instr=44 vfp=0 callers=55

void FUN_00c2f72c(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  sbyte sVar5;
  
  if (param_1 < 0x10) {
    uVar3 = (uint)*(byte *)(DAT_00c2f76c + param_1);
    sVar5 = *(sbyte *)(DAT_00c2f770 + param_1);
    uVar4 = *(uint *)(DAT_00c2f774 + param_1 * 4);
  }
  else {
    uVar4 = 0;
    sVar5 = 0;
    uVar3 = 0;
  }
  uVar1 = FUN_00c2f692(uVar3 + param_2);
  puVar2 = DAT_00c2f6f4;
  *DAT_00c2f6f4 = uVar1 & ~(uVar4 << sVar5) | (param_3 & uVar4) << sVar5;
  puVar2 = puVar2 + -1;
  *puVar2 = *puVar2 & 0xffffff00;
  *puVar2 = uVar3 + param_2 | *puVar2;
  *puVar2 = *puVar2 | 0x800;
  *puVar2 = *puVar2 | 0x10000;
  do {
  } while ((int)(*puVar2 << 0xf) < 0);
  return;
}



//#### FUNC 00c2f778 size=394 instr=169 vfp=0 callers=6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2f778(void)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  puVar2 = _DAT_00c2f908;
  puVar1 = _DAT_00c2f904;
  uVar5 = 0;
  do {
    *puVar2 = 0;
    *puVar1 = *puVar1 & 0xffffff00;
    *puVar1 = *puVar1 | uVar5;
    *puVar1 = *puVar1 | 0x800;
    *puVar1 = *puVar1 | 0x10000;
    iVar6 = _DAT_00c2f90c;
    do {
    } while ((*puVar1 & 0x10000) != 0);
    uVar5 = uVar5 + 1;
  } while (uVar5 != 0xc0);
  iVar9 = 0;
  do {
    iVar7 = iVar9 + 1;
    FUN_00c2f72c(0,iVar9,*(undefined1 *)(iVar6 + iVar9));
    iVar8 = _DAT_00c2f910;
    iVar9 = iVar7;
  } while (iVar7 != 0x1a);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(1,iVar6,(int)*(short *)(iVar8 + iVar6 * 2));
    iVar9 = _DAT_00c2f914;
    iVar6 = iVar7;
  } while (iVar7 != 0x1a);
  iVar6 = 0;
  do {
    iVar8 = iVar6 + 1;
    FUN_00c2f72c(2,iVar6,(int)*(short *)(iVar9 + iVar6 * 2));
    puVar3 = PTR_DAT_00c2f918;
    iVar6 = iVar8;
  } while (iVar8 != 0x1a);
  iVar6 = 0;
  do {
    iVar9 = iVar6 + 1;
    FUN_00c2f72c(3,iVar6,puVar3[iVar6]);
    puVar4 = PTR_DAT_00c2f91c;
    iVar6 = iVar9;
  } while (iVar9 != 0x1a);
  iVar6 = 0;
  do {
    iVar9 = iVar6 + 1;
    FUN_00c2f72c(4,iVar6,(int)(char)puVar4[iVar6]);
    puVar3 = PTR_DAT_00c2f920;
    iVar6 = iVar9;
  } while (iVar9 != 0x1a);
  iVar6 = 0;
  do {
    iVar8 = iVar6 + 1;
    FUN_00c2f72c(5,iVar6,puVar3[iVar6]);
    iVar9 = _DAT_00c2f924;
    iVar6 = iVar8;
  } while (iVar8 != 0x1a);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(6,iVar6,(int)*(short *)(iVar9 + iVar6 * 2));
    iVar8 = _DAT_00c2f928;
    iVar6 = iVar7;
  } while (iVar7 != 0x1a);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(7,iVar6,(int)*(short *)(iVar8 + iVar6 * 2));
    iVar9 = _DAT_00c2f92c;
    iVar6 = iVar7;
  } while (iVar7 != 0x1a);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(8,iVar6,*(undefined1 *)(iVar9 + iVar6));
    iVar8 = _DAT_00c2f930;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(9,iVar6,*(undefined1 *)(iVar8 + iVar6));
    iVar9 = _DAT_00c2f934;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(10,iVar6,(int)*(char *)(iVar9 + iVar6));
    iVar8 = _DAT_00c2f938;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(0xb,iVar6,(int)*(char *)(iVar8 + iVar6));
    iVar9 = _DAT_00c2f93c;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(0xc,iVar6,(int)*(short *)(iVar9 + iVar6 * 2));
    iVar8 = _DAT_00c2f940;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(0xd,iVar6,(int)*(short *)(iVar8 + iVar6 * 2));
    iVar9 = _DAT_00c2f944;
    iVar6 = iVar7;
  } while (iVar7 != 0x1b);
  iVar6 = 0;
  do {
    iVar7 = iVar6 + 1;
    FUN_00c2f72c(0xe,iVar6,(int)*(short *)(iVar9 + iVar6 * 2));
    iVar8 = _DAT_00c2f948;
    iVar6 = iVar7;
  } while (iVar7 != 0x56);
  iVar6 = 0;
  do {
    iVar9 = iVar6 + 1;
    FUN_00c2f72c(0xf,iVar6,*(undefined4 *)(iVar8 + iVar6 * 4));
    iVar6 = iVar9;
  } while (iVar9 != 0x56);
  return;
}



//#### FUNC 00c2f94c size=114 instr=45 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2f94c(byte *param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_00c2f9c0;
  *_DAT_00c2f9c0 = *_DAT_00c2f9c0 & 0xf0ffffff;
  *puVar1 = *puVar1 | (uint)*param_1 << 0x18;
  puVar2 = puVar1 + 1;
  *puVar2 = *puVar2 & 0xc0ffffff;
  *puVar2 = *puVar2 | (uint)param_1[5] << 0x18;
  *puVar2 = *puVar2 & 0xff0fffff;
  *puVar2 = *puVar2 | (uint)param_1[3] << 0x14;
  *puVar2 = *puVar2 & 0xfffff0ff;
  *puVar2 = *puVar2 | (uint)param_1[1] << 8;
  puVar1[2] = puVar1[2] & 0xf0ffffff;
  puVar1[2] = puVar1[2] | (uint)param_1[2] << 0x18;
  puVar1[7] = puVar1[7] & 0xfff0ffff;
  puVar1[7] = puVar1[7] | (uint)param_1[4] << 0x10;
  return;
}



//#### FUNC 00c2f9c4 size=160 instr=62 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2f9c4(int param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2fa64;
  *_DAT_00c2fa64 = *_DAT_00c2fa64 & 0x8fffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 7) << 0x1c;
  *puVar1 = *puVar1 & 0xfeffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 9) << 0x18;
  *puVar1 = *puVar1 & 0xfffbffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 8) << 0x12;
  puVar1 = puVar1 + 1;
  *puVar1 = *puVar1 & 0x1fffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 6) << 0x1d;
  *puVar1 = *puVar1 & 0xe0ffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x22) << 0x18;
  *puVar1 = *puVar1 & 0xfffc0fff;
  *puVar1 = *puVar1 | ((uint)*(byte *)(param_1 + 10) | (uint)*(byte *)(param_1 + 0xb) << 3) << 0xc;
  *puVar1 = *puVar1 & 0xfffffcff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0xc) << 8;
  *puVar1 = *puVar1 & 0xffffff8f;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0xd) << 4;
  return;
}



//#### FUNC 00c2fa68 size=110 instr=44 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fa68(int param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2fad8;
  *_DAT_00c2fad8 = *_DAT_00c2fad8 & 0xfcffffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x16) << 0x18;
  *puVar1 = *puVar1 & 0xfffcffff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x17) << 0x10;
  *puVar1 = *puVar1 & 0xffffe0ff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x22) << 8;
  *puVar1 = *puVar1 & 0xfffffff8;
  *puVar1 = (uint)*(byte *)(param_1 + 0x18) | *puVar1;
  puVar1[1] = puVar1[1] & 0xffcfffff;
  puVar1[1] = puVar1[1] | (uint)*(byte *)(param_1 + 0x1a) << 0x14;
  puVar1[8] = puVar1[8] & 0xfffffff8;
  puVar1[8] = (uint)*(byte *)(param_1 + 0x19) | puVar1[8];
  return;
}



//#### FUNC 00c2fadc size=90 instr=28 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fadc(int param_1)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2fb38;
  *_DAT_00c2fb38 = *_DAT_00c2fb38 & 0xfffff8ff | (uint)*(byte *)(param_1 + 0x26) << 8;
  *puVar1 = *puVar1 & 0xfff8ffff | (uint)*(byte *)(param_1 + 0x25) << 0x10;
  *puVar1 = *puVar1 & 0xfffffff | (uint)*(byte *)(param_1 + 0x23) << 0x1c;
  puVar1[-0x1a] = puVar1[-0x1a] & 0xffdfffff;
  puVar1[-0x1a] = puVar1[-0x1a] | (uint)*(byte *)(param_1 + 0x24) << 0x15;
  *_DAT_00c2fb3c = *_DAT_00c2fb3c & 0xfffffff;
  return;
}



//#### FUNC 00c2fbfc size=160 instr=60 vfp=0 callers=5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fbfc(int param_1,int param_2)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_00c2fc9c;
  *_DAT_00c2fc9c = *_DAT_00c2fc9c | 0x200;
  *puVar1 = *puVar1 & 0xffffff80;
  *puVar1 = param_2 - 0x961U | *puVar1;
  *puVar1 = *puVar1 | 0x100;
  puVar2 = _FUN_00c2fca0;
  do {
  } while ((int)(*puVar1 << 0x17) < 0);
  *_FUN_00c2fca0 = *_FUN_00c2fca0 | 1;
  *puVar2 = *puVar2 & 0xfffffffe;
  puVar2[2] = puVar2[2] & 0xffffcfff;
  puVar2[2] = puVar2[2] | (uint)*(byte *)(param_1 + 0x28) << 0xc;
  puVar2[2] = puVar2[2] & 0xfffff8ff;
  puVar2[2] = puVar2[2] | (uint)*(byte *)(param_1 + 0x27) << 8;
  puVar2[2] = puVar2[2] & 0xffffffcf;
  puVar2[2] = puVar2[2] | (uint)*(byte *)(param_1 + 0x29) << 4;
  puVar2[2] = puVar2[2] & 0xfffffffc;
  puVar2[2] = (uint)*(byte *)(param_1 + 0x2a) | puVar2[2];
  *FUN_00c2fca0 = *FUN_00c2fca0 & 0xfffff00f | (uint)*(byte *)(param_1 + 0x2b) << 4;
  return;
}



//#### FUNC 00c2fca0 size=156 instr=59 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fca0(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  
  *(uint *)(param_3 * 2) = param_1;
  puVar1 = _DAT_00c2fd3c;
  param_1 = param_1 & param_2 & param_1;
  *_DAT_00c2fd3c = *_DAT_00c2fd3c | 0x200;
  *puVar1 = *puVar1 & 0xffffff80;
  *puVar1 = *puVar1 | 0x29;
  *puVar1 = *puVar1 | 0x100;
  do {
  } while ((int)(*puVar1 << 0x17) < 0);
  *puVar1 = *puVar1 & 0xfffffdff;
  puVar1 = _DAT_00c2fd40;
  *_DAT_00c2fd40 = *_DAT_00c2fd40 & 0xffffcfff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x28) << 0xc;
  *puVar1 = *puVar1 & 0xfffff8ff;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x27) << 8;
  *puVar1 = *puVar1 & 0xffffffcf;
  *puVar1 = *puVar1 | (uint)*(byte *)(param_1 + 0x29) << 4;
  *puVar1 = *puVar1 & 0xfffffffc;
  *puVar1 = (uint)*(byte *)(param_1 + 0x2a) | *puVar1;
  *_DAT_00c2fd44 = *_DAT_00c2fd44 & 0xfffff00f | (uint)*(byte *)(param_1 + 0x2b) << 4;
  return;
}



//#### FUNC 00c2fd48 size=118 instr=45 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fd48(void)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_00c2fdc0;
  *_DAT_00c2fdc0 = *_DAT_00c2fdc0 & 0xffff80ff;
  *puVar1 = *puVar1 | 0xa00;
  puVar1[0x1c] = puVar1[0x1c] & 0xffffff80;
  puVar1[0x1c] = puVar1[0x1c] | 1;
  puVar1[0x1c] = puVar1[0x1c] & 0xffff80ff;
  puVar1[0x1c] = puVar1[0x1c] | 0x3200;
  puVar2 = puVar1 + -7;
  *puVar2 = *puVar2 & 0xff80ffff;
  *puVar2 = *puVar2 | 0x10000;
  puVar1[0x18] = puVar1[0x18] & 0xffff00ff;
  puVar1[0x18] = puVar1[0x18] | 0x6400;
  puVar1[0x10] = puVar1[0x10] & 0xf00fffff;
  puVar1[0x10] = puVar1[0x10] | 0x6400000;
  puVar1[0x10] = puVar1[0x10] & 0x8fffffff;
  puVar1[0x10] = puVar1[0x10] | 0x40000000;
  return;
}



//#### FUNC 00c2fdc4 size=98 instr=39 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fdc4(void)

{
  uint *puVar1;
  
  puVar1 = _DAT_00c2fe28;
  *_DAT_00c2fe28 = *_DAT_00c2fe28 | 0x20000;
  *puVar1 = *puVar1 & 0xffff80ff;
  *puVar1 = *puVar1 | 0x1a00;
  *puVar1 = *puVar1 | 0x10000;
  do {
  } while ((int)(*puVar1 << 0xf) < 0);
  *puVar1 = *puVar1 & 0xfffdffff;
  puVar1 = _DAT_00c2fe2c;
  *_DAT_00c2fe2c = *_DAT_00c2fe2c | 0x200;
  *puVar1 = *puVar1 & 0xffffffe0;
  *puVar1 = *puVar1 | 0xf;
  *puVar1 = *puVar1 | 0x100;
  do {
  } while ((int)(*puVar1 << 0x17) < 0);
  *puVar1 = *puVar1 & 0xfffffdff;
  return;
}



//#### FUNC 00c2fe30 size=70 instr=29 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c2fe30(int param_1,uint param_2)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = _DAT_00c2fe78;
  *_DAT_00c2fe78 = *_DAT_00c2fe78 | 1;
  puVar2 = _DAT_00c2fe7c;
  if (param_1 == 0) {
    *_DAT_00c2fe7c = *_DAT_00c2fe7c & 0xfffffdff;
  }
  else {
    *_DAT_00c2fe7c = *_DAT_00c2fe7c | 0x200;
    *puVar2 = *puVar2 & 0xffffffe0;
    *puVar2 = param_2 | *puVar2;
    *puVar2 = *puVar2 | 0x100;
    do {
    } while ((int)(*puVar2 << 0x17) < 0);
  }
  *puVar1 = *puVar1 & 0xfffffffe;
  return;
}



//#### FUNC 00c3a000 size=362 instr=144 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte * FUN_00c3a000(int param_1,int param_2,uint param_3,uint param_4)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  int iVar7;
  undefined4 extraout_r3;
  uint uVar8;
  undefined4 unaff_lr;
  undefined8 uVar9;
  
  pbVar4 = (byte *)FUN_00c1c514(param_1,param_3);
  if ((byte *)0x3 < pbVar4) {
    return pbVar4;
  }
  if (param_2 == 0x2f) {
    iVar6 = (int)pbVar4 * 10 + param_1;
    *(char *)(iVar6 + 10) = (char)param_3;
    *(undefined1 *)(iVar6 + 0xb) = 0;
    if (pbVar4 == (byte *)0x0) {
      *(undefined1 *)(param_1 + 0xc) = 3;
      FUN_00c1c412(param_1,0);
    }
    else {
      if (*(char *)(iVar6 + 0xc) != '\x03') {
        *(undefined1 *)(iVar6 + 0xc) = 1;
      }
      *(undefined1 *)(param_1 + 0x35) = 10;
      *(char *)(param_1 + 0x36) = (char)param_3;
      *(char *)(param_1 + 0x37) = (char)pbVar4;
    }
    iVar6 = _DAT_00c1c13c;
    *(byte *)(_DAT_00c1c13c + 4) =
         (byte)((param_4 & 1) << 1) | 1 | (byte)((param_3 & 1) << 2) |
         (byte)((param_3 >> 1 & 0x1f) << 3);
    *(undefined1 *)(iVar6 + 5) = 0x73;
    *(undefined1 *)(iVar6 + 6) = 1;
    uVar3 = func_0x008096f0(3);
    iVar7 = (int)pbVar4 * 10 + param_1;
    *(undefined1 *)(iVar6 + 7) = uVar3;
    if (*(char *)(iVar7 + 0xc) == '\x01') {
      *(undefined1 *)(iVar7 + 0xc) = 2;
    }
    else if ((*(char *)(iVar7 + 0xc) == '\x04') &&
            (*(undefined1 *)(iVar7 + 0xc) = 0, *(char *)(param_1 + 0x38) == '\x02')) {
      *(undefined1 *)(param_1 + 0x38) = 0x82;
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (param_2 == 0xf) {
    pbVar5 = (byte *)FUN_00c1c468(param_1,pbVar4);
    *(undefined1 *)((int)pbVar4 * 10 + param_1 + 0xc) = 0;
  }
  else {
    if (param_2 == 0x43) {
      *(undefined1 *)((int)pbVar4 * 10 + param_1 + 0xc) = 4;
      FUN_00c1c0d8(param_1,param_3,pbVar4,param_4);
      uVar9 = func_0x00807090(*(undefined2 *)(param_1 + 2),pbVar4);
      iVar6 = (int)((ulonglong)uVar9 >> 0x20);
      pbVar4 = (byte *)uVar9;
      if (iVar6 == 1) {
        iVar6 = func_0x008079c0(*(int *)(param_1 + 4) + 4,0);
        if (iVar6 != 0) {
          FUN_00c14fd0();
        }
        pbVar4 = (byte *)func_0x00068c24(pbVar4 + 0x48,0,0x1c,extraout_r3,extraout_r3,unaff_lr);
        iVar6 = _DAT_00c1aed8;
        pbVar4[9] = 0xff;
        *(undefined1 *)(iVar6 + 1) = 1;
        return pbVar4;
      }
      if (iVar6 == 3) {
        FUN_00c1a11c(pbVar4 + 100);
        return (byte *)(uint)*pbVar4;
      }
      return pbVar4;
    }
    if (param_2 != 99) {
      return pbVar4;
    }
    pbVar5 = pbVar4;
    if (pbVar4 == (byte *)0x0) {
      if (*(byte *)(param_1 + 0xc) < 6) {
        uVar8 = 1 << (uint)*(byte *)(param_1 + 0xc);
        if ((uVar8 & 0x2d) != 0) {
          return (byte *)0x0;
        }
        if ((int)(uVar8 << 0x1e) < 0) {
          *(undefined1 *)(param_1 + 0xc) = 3;
          uVar9 = func_0x00807090(*(undefined2 *)(param_1 + 2));
          iVar6 = _DAT_00c1c464;
          iVar7 = (int)((ulonglong)uVar9 >> 0x20);
          pbVar4 = (byte *)uVar9;
          if (pbVar4 != (byte *)0x0) {
            if (iVar7 == 3) {
              pbVar4[0x65] = 1;
              *(undefined1 *)(iVar6 + 1) = 1;
            }
            else if (((iVar7 - 1U < 2) && (pbVar4[0x4d] != 1)) &&
                    ((*(byte *)(iVar7 * 10 + param_1 + 0xb) & 6) == 6)) {
              uVar8 = FUN_00c1c3ec(param_1);
              pbVar4[0x4f] = (byte)uVar8;
              if (pbVar4[0x4e] == uVar8) {
                pbVar4[0x4d] = 2;
              }
              return pbVar4 + 0x48;
            }
          }
          return pbVar4;
        }
        if ((int)(uVar8 << 0x1b) < 0) {
          cVar2 = *(char *)(param_1 + 0x38);
          *(undefined1 *)(param_1 + 0xc) = 0;
          goto LAB_00c3a078;
        }
      }
    }
    else {
      iVar6 = (int)pbVar4 * 10 + param_1;
      if (*(byte *)(iVar6 + 0xc) < 6) {
        uVar8 = 1 << (uint)*(byte *)(iVar6 + 0xc);
        if ((uVar8 & 0x2d) != 0) {
          return pbVar4;
        }
        pbVar5 = (byte *)(uVar8 << 0x1b);
        if ((int)pbVar5 < 0) {
          *(undefined1 *)(iVar6 + 0xc) = 0;
          goto LAB_00c3a074;
        }
        if ((int)(uVar8 << 0x1e) < 0) {
          *(byte *)(iVar6 + 0xb) = *(byte *)(iVar6 + 0xb) & 0xfb;
          iVar6 = _DAT_00c1c9f0;
          bVar1 = *(byte *)(param_1 + 8);
          *(undefined1 *)(_DAT_00c1c9f0 + 10) = 0xd;
          *(byte *)(iVar6 + 4) = (bVar1 & 1) << 1 | 1;
          *(undefined1 *)(iVar6 + 5) = 0xef;
          *(undefined1 *)(iVar6 + 6) = 9;
          *(undefined1 *)(iVar6 + 8) = 5;
          *(undefined1 *)(iVar6 + 7) = 0xe3;
          *(byte *)(iVar6 + 9) = (byte)((param_3 & 1) << 2) | 3 | (byte)((param_3 >> 1 & 0x1f) << 3)
          ;
          uVar3 = func_0x008096f0();
          *(undefined1 *)(iVar6 + 0xb) = uVar3;
          halt_baddata();
        }
      }
    }
    *(undefined1 *)(param_3 * 10 + param_1 + 0xc) = 0;
  }
LAB_00c3a074:
  cVar2 = *(char *)(param_1 + 0x38);
  pbVar4 = pbVar5;
LAB_00c3a078:
  if (cVar2 == '\x02') {
    *(undefined1 *)(param_1 + 0x38) = 0x82;
  }
  return pbVar4;
}



//#### FUNC 00c3c120 size=4 instr=1 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00c3c124(void)

{
  *_DAT_00c3c13c = _DAT_00c3c140;
  func_0x00000e94(0x15);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c3c124 size=24 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c3c124(void)

{
  *_DAT_00c3c13c = _DAT_00c3c140;
  func_0x00000e94(0x15);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c3c144 size=52 instr=19 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c3c144(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined1 uStack_10;
  undefined3 uStack_f;
  undefined4 uStack_c;
  
  uStack_18 = 10;
  uStack_14 = 5000;
  _uStack_10 = CONCAT31((int3)((uint)param_3 >> 8),1);
  uStack_c = _DAT_00c3c178;
  iVar1 = FUN_00c3c224(0,&uStack_18);
  if (iVar1 == 1) {
    FUN_00c3c370(0);
  }
  FUN_00c26324(5);
  return;
}



//#### FUNC 00c3c17c size=2 instr=1 vfp=0 callers=1

void FUN_00c3c17c(void)

{
  return;
}



//#### FUNC 00c3c184 size=54 instr=25 vfp=0 callers=1

undefined1 FUN_00c3c184(int *param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  if (param_1 == (int *)0x0) {
    uVar1 = 1;
  }
  else if (*(char *)((int)param_1 + 0xd) == '\0') {
    *(undefined1 *)((int)param_1 + 0xd) = 2;
    iVar2 = *param_1;
    *(int *)(iVar2 + 0x14) = param_1[2];
    uVar3 = param_1[1];
    *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) & 0xffffff01;
    *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) | uVar3;
    *(undefined1 *)((int)param_1 + 0xd) = 1;
    uVar1 = 0;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}



//#### FUNC 00c3c1ba size=22 instr=10 vfp=0 callers=0

void FUN_00c3c1ba(undefined4 *param_1)

{
  *(undefined1 *)((int)param_1 + 0xd) = 2;
  *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffffe;
  *(undefined1 *)((int)param_1 + 0xd) = 0;
  return;
}



//#### FUNC 00c3c224 size=214 instr=83 vfp=0 callers=1

undefined4 FUN_00c3c224(uint param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  if ((param_2[3] != 0) && (param_1 < 4)) {
    iVar1 = func_0x00000e74(0x11);
    if (iVar1 == 0) {
      func_0x00000e94(0x11);
    }
    iVar1 = DAT_00c3c2fc;
    iVar3 = DAT_00c3c2fc + param_1 * 0x14;
    func_0x00068c24(iVar3,0,0x14);
    *(uint *)(iVar1 + param_1 * 0x14) = param_1 * 0x20 + 0x40082000;
    *(undefined4 *)(iVar3 + 4) = 0x36;
    if (*(char *)(param_2 + 2) == '\0') {
      *(undefined4 *)(iVar3 + 4) = 0xb6;
    }
    iVar1 = param_1 * 0x14 + iVar1;
    *(int *)(iVar1 + 8) = param_2[1] * 3;
    *(undefined4 *)(iVar1 + 0x10) = param_2[3];
    iVar1 = FUN_00c3c184(iVar3);
    if (iVar1 == 0) {
      uVar2 = *param_2;
      if (param_1 == 2) {
        func_0x00806338(0x25,uVar2);
        func_0x00000d84(0x25,DAT_00c3c30c);
        uVar2 = 0x25;
      }
      else if (param_1 == 3) {
        func_0x00806338(0x26,uVar2);
        func_0x00000d84(0x26,DAT_00c3c310);
        uVar2 = 0x26;
      }
      else if (param_1 == 1) {
        func_0x00806338(6,uVar2);
        func_0x00000d84(6,DAT_00c3c308);
        uVar2 = 6;
      }
      else {
        func_0x00806338(5,uVar2);
        func_0x00000d84(5,DAT_00c3c300);
        uVar2 = 5;
      }
      func_0x0080625c(uVar2);
      *DAT_00c3c304 = *DAT_00c3c304 + '\x01';
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c3c370 size=50 instr=20 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c3c370(uint param_1)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  if (3 < param_1) {
    return;
  }
  puVar1 = (undefined4 *)(param_1 * 0x14 + _DAT_00c3c384);
  *(undefined1 *)((int)puVar1 + 0xd) = 2;
  puVar2 = (uint *)*puVar1;
  *puVar2 = *puVar2 | 1;
  do {
  } while ((puVar2[4] & 0x10000000) != 0);
  puVar2[4] = puVar2[4] | 1;
  return;
}



//#### FUNC 00c3c388 size=16 instr=7 vfp=0 callers=9

uint FUN_00c3c388(undefined4 param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  switch(param_1) {
  case 0:
    uVar3 = (uint)*puRam00c3c428;
    break;
  default:
    uVar3 = 0;
    break;
  case 2:
    bVar1 = func_0x00806734(1);
    uVar3 = (uint)bVar1;
    break;
  case 3:
    uVar3 = func_0x00806734(1);
    uVar3 = (uVar3 & 0x7ff) >> 8;
    break;
  case 4:
    uVar3 = func_0x00806734(1);
    uVar3 = (uVar3 & 0x3fff) >> 0xb;
    break;
  case 5:
    uVar3 = func_0x00806734(1);
    uVar3 = (uVar3 & 0x3ffff) >> 0xe;
    break;
  case 6:
    uVar3 = func_0x00806734(1);
    uVar3 = (uVar3 & 0x3fffff) >> 0x12;
    break;
  case 7:
    uVar3 = func_0x00806734(1);
    uVar3 = (uVar3 & 0x7fffffff) >> 0x16;
    break;
  case 8:
    uVar3 = func_0x00806734(1);
    uVar2 = func_0x00806734(2);
    uVar3 = (uVar2 & 3) << 1 | uVar3 >> 0x1f;
    break;
  case 9:
    uVar3 = func_0x00806734(2);
    uVar3 = (uVar3 & 0x3f) >> 2;
    break;
  case 10:
    uVar3 = func_0x00806734(3);
    uVar3 = (uVar3 & 0x7fffffff) >> 0x1e;
    break;
  case 0xb:
    uVar3 = func_0x00806734(3);
    uVar3 = uVar3 >> 0x1f;
  }
  return uVar3;
}



//#### FUNC 00c3c42c size=156 instr=58 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c3c42c(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  int iVar4;
  
  func_0x00068912(0x900);
  func_0x00068912(_DAT_00c3c454);
  uVar3 = _DAT_00c3c45c;
  puVar1 = _DAT_00c3c458;
  *_DAT_00c3c458 = _DAT_00c3c460;
  puVar1[1] = uVar3;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar2 = _DAT_00c3c4e0;
  puVar1 = _DAT_00c3c4dc;
  func_0x00000e94(0x13);
  if (puVar1[1] == _DAT_00c3c4e4) {
    uVar3 = 10;
  }
  else {
    uVar3 = 9;
  }
  func_0x00001474(0x15,uVar3,puVar1[1],_DAT_00c3c4e4,in_r3);
  func_0x0000104c(0x15);
  *puVar2 = _DAT_00c3c4e8;
  puVar2[2] = *puVar1;
  puVar2[1] = puVar1[1];
  iVar4 = puVar1[2];
  puVar2[6] = iVar4;
  puVar2[7] = (uint)(iVar4 != 0);
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[3] = 0;
  *(undefined1 *)(puVar2 + 0xb) = 7;
  func_0x000682dc(puVar2);
  puVar2[10] = _DAT_00c3c4ec;
  func_0x000683b0(puVar2,0x100);
  func_0x00000d84((int)*(char *)(puVar2 + 0xb),_DAT_00c3c4f0);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c3c4fc size=496 instr=154 vfp=54 callers=0

undefined4 FUN_00c3c4fc(int param_1,int param_2)

{
  uint uVar1;
  ushort uVar2;
  byte bVar3;
  short *psVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  undefined4 *puVar11;
  uint in_fpscr;
  float fVar12;
  undefined4 uVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  int iVar17;
  float fVar18;
  
  psVar4 = DAT_00c3c6f8;
  iVar10 = DAT_00c3c6ec;
  iVar17 = *(int *)(param_1 + 4);
  fVar14 = (float)VectorSignedToFloat(iVar17 / 2,(byte)(in_fpscr >> 0x16) & 3);
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x10) = 0x3f800000;
  iVar8 = (int)*(char *)(iVar10 + param_2 * 10);
  if (iVar8 != 0) {
    fVar12 = (float)func_0x0005f9f0(0x41200000);
    fVar15 = (float)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
    uVar13 = func_0x0005fa30((fVar15 * fVar12) / 20.0);
    fVar15 = (float)VectorSignedToFloat((int)*psVar4,(byte)(in_fpscr >> 0x16) & 3);
    fVar12 = (float)VectorSignedToFloat(iVar17,(byte)(in_fpscr >> 0x16) & 3);
    FUN_00c430b4(uVar13,(fVar15 * DAT_00c3c6f0) / fVar12,DAT_00c3c6f4);
    puVar6 = (undefined4 *)(param_1 + 0x14);
    puVar7 = (undefined4 *)(param_1 + 300);
    do {
      puVar11 = puVar6 + 1;
      *puVar7 = *puVar6;
      puVar6 = puVar11;
      puVar7 = puVar7 + 1;
    } while (puVar11 != (undefined4 *)(param_1 + 0x28));
    *(ushort *)(param_1 + 8) = *(ushort *)(param_1 + 8) | 1;
    *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) | 1;
  }
  fVar12 = DAT_00c3c6f0;
  fVar14 = (float)VectorSignedToFloat((int)(fVar14 / 1.4142135),(byte)(in_fpscr >> 0x16) & 3);
  uVar9 = 1;
  while( true ) {
    fVar15 = (float)VectorSignedToFloat((int)psVar4[uVar9],(byte)(in_fpscr >> 0x16) & 3);
    uVar1 = in_fpscr & 0xfffffff | (uint)(fVar14 < fVar15) << 0x1f |
            (uint)(fVar14 == fVar15) << 0x1e;
    in_fpscr = uVar1 | (uint)(NAN(fVar14) || NAN(fVar15)) << 0x1c;
    bVar3 = (byte)(uVar1 >> 0x18);
    if (((bool)(bVar3 >> 6 & 1) || bVar3 >> 7 != ((byte)(in_fpscr >> 0x1c) & 1)) || (uVar9 == 9))
    break;
    iVar8 = (int)*(char *)(iVar10 + param_2 * 10 + uVar9);
    if (iVar8 != 0) {
      fVar18 = (float)VectorSignedToFloat(iVar17,(byte)(in_fpscr >> 0x16) & 3);
      fVar18 = (fVar15 * fVar12) / fVar18;
      fVar15 = (float)func_0x0005f9f0(0x41200000);
      fVar16 = (float)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
      uVar13 = func_0x0005fa30((fVar16 * fVar15) / 20.0);
      puVar11 = (undefined4 *)(param_1 + 0x14 + uVar9 * 0x14);
      func_0x0005d068(uVar13,fVar18,fVar18 / 1.4142135,puVar11);
      puVar6 = puVar11;
      puVar7 = (undefined4 *)(param_1 + 300 + uVar9 * 0x14);
      do {
        puVar5 = puVar6 + 1;
        *puVar7 = *puVar6;
        puVar6 = puVar5;
        puVar7 = puVar7 + 1;
      } while (puVar5 != puVar11 + 5);
      uVar2 = (ushort)(1 << (uVar9 & 0xff));
      *(ushort *)(param_1 + 8) = *(ushort *)(param_1 + 8) | uVar2;
      *(ushort *)(param_1 + 10) = uVar2 | *(ushort *)(param_1 + 10);
    }
    uVar9 = uVar9 + 1;
  }
  iVar10 = (int)*(char *)(param_2 * 10 + iVar10 + uVar9);
  if (iVar10 != 0) {
    fVar18 = (float)VectorSignedToFloat(iVar17,(byte)(in_fpscr >> 0x16) & 3);
    fVar15 = fVar15 * DAT_00c3c6f0;
    fVar14 = (float)func_0x0005f9f0(0x41200000);
    fVar12 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
    puVar11 = (undefined4 *)(param_1 + uVar9 * 0x14 + 0x14);
    uVar13 = func_0x0005fa30((fVar12 * fVar14) / 20.0);
    FUN_00c4315a(uVar13,fVar15 / fVar18,DAT_00c3c6f4,puVar11);
    puVar6 = puVar11;
    puVar7 = (undefined4 *)(uVar9 * 0x14 + 300 + param_1);
    do {
      puVar5 = puVar6 + 1;
      *puVar7 = *puVar6;
      puVar6 = puVar5;
      puVar7 = puVar7 + 1;
    } while (puVar5 != puVar11 + 5);
    uVar2 = (ushort)(1 << (uVar9 & 0xff));
    *(ushort *)(param_1 + 8) = *(ushort *)(param_1 + 8) | uVar2;
    *(ushort *)(param_1 + 10) = uVar2 | *(ushort *)(param_1 + 10);
  }
  return 0;
}



//#### FUNC 00c3e000 size=278 instr=116 vfp=0 callers=2

int FUN_00c3e000(undefined4 param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  code *pcVar4;
  int iVar5;
  byte local_40;
  byte local_3f;
  int local_3c;
  int local_38;
  undefined2 local_34;
  byte local_32;
  byte local_31;
  uint local_30;
  undefined4 local_2c;
  uint local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  iVar1 = func_0x00009ee4(0x54);
  if (iVar1 != 0) {
    func_0x00068c24(iVar1,0,0x54);
    iVar2 = FUN_00c4ad1e(iVar1 + 0x50,param_1);
    if (-1 < iVar2) {
      *(undefined4 *)(iVar1 + 0x10) = param_3[2];
      *(undefined4 *)(iVar1 + 0x18) = param_3[4];
      uVar3 = param_3[3];
      *(char *)(iVar1 + 4) = (char)param_2;
      *(undefined4 *)(iVar1 + 0x14) = uVar3;
      *(undefined1 *)(iVar1 + 0x2c) = *(undefined1 *)(param_3 + 9);
      *(undefined4 *)(iVar1 + 0x28) = param_3[8];
      *(undefined4 *)(iVar1 + 0x24) = param_3[7];
      *(undefined4 *)(iVar1 + 0xc) = param_3[1];
      *(undefined4 *)(iVar1 + 8) = *param_3;
      pcVar4 = (code *)**(undefined4 **)(iVar1 + 0x50);
      if (pcVar4 != (code *)0x0) {
        local_3f = (byte)*param_3;
        local_40 = (byte)param_3[1];
        (*pcVar4)(*(undefined4 **)(iVar1 + 0x50),-1 < param_2 << 0x1f,&local_40);
        iVar2 = *(int *)(iVar1 + 0x14);
        local_38 = iVar2 * (int)(short)(ushort)local_3f * (int)(short)(ushort)local_40;
        *(int *)(iVar1 + 0x4c) = local_38;
        if ((local_3f != 0) && ((local_40 == 2 || (local_40 == 4)))) {
          iVar5 = param_3[5];
          *(int *)(iVar1 + 0x1c) = iVar5;
          if (iVar5 == 0) {
            *(int *)(iVar1 + 0x1c) = iVar2 * *(int *)(iVar1 + 0x18);
          }
          local_3c = *(int *)(iVar1 + 0x24);
          if (local_3c != 0) {
            local_32 = local_3f;
            local_38 = *(int *)(iVar1 + 0x18) * local_38;
            local_34 = (undefined2)iVar2;
            local_31 = local_40;
            FUN_00c4acec(iVar1 + 0x34,&local_3c);
            local_2c = *(undefined4 *)(iVar1 + 0x10);
            local_30 = (uint)local_3f;
            local_28 = (uint)local_40;
            local_20 = *(undefined4 *)(iVar1 + 0x18);
            local_24 = *(undefined4 *)(iVar1 + 0x14);
            iVar2 = *(int *)(iVar1 + 0x50);
            local_1c = iVar1;
            if ((*(byte *)(iVar1 + 4) & 1) == 0) {
              (**(code **)(iVar2 + 4))(iVar2,1,&local_30);
            }
            else {
              (**(code **)(iVar2 + 4))(iVar2,0);
              iVar2 = *(int *)(iVar1 + 0x50);
              *(undefined1 *)(iVar2 + 0x5e) = *(undefined1 *)(iVar1 + 0x2c);
              *(undefined4 *)(iVar2 + 0x44) = *(undefined4 *)(iVar1 + 0x28);
            }
            *(undefined1 *)(iVar1 + 0x30) = 1;
            return iVar1;
          }
        }
      }
    }
    func_0x00009fd0(iVar1);
  }
  return 0;
}



//#### FUNC 00c3e116 size=44 instr=18 vfp=0 callers=1

undefined4 FUN_00c3e116(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    (**(code **)(*(int *)(param_1 + 0x50) + 0x10))
              (*(int *)(param_1 + 0x50),(*(byte *)(param_1 + 4) & 1) == 0,2);
    *(undefined1 *)(param_1 + 0x30) = 2;
    uVar1 = 0;
  }
  return uVar1;
}



//#### FUNC 00c3e142 size=44 instr=19 vfp=0 callers=1

undefined4 FUN_00c3e142(int param_1)

{
  if (param_1 != 0) {
    if (*(char *)(param_1 + 0x30) == '\x03') {
      FUN_00c3e116();
    }
    (**(code **)(*(int *)(param_1 + 0x50) + 8))
              (*(int *)(param_1 + 0x50),-1 < (int)((uint)*(byte *)(param_1 + 4) << 0x1f));
    func_0x00009fd0(param_1);
  }
  return 0;
}



//#### FUNC 00c3e19c size=32 instr=13 vfp=0 callers=2

bool FUN_00c3e19c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int local_c;
  undefined4 uStack_8;
  
  local_c = 0;
  uStack_8 = param_3;
  FUN_00c4ad1e(&local_c,param_1,0,&local_c,param_1);
  return local_c != 0;
}



//#### FUNC 00c3e1bc size=150 instr=62 vfp=0 callers=2

undefined4 FUN_00c3e1bc(int param_1,int param_2,int *param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_2 == 0) {
    *(int *)(param_1 + 0x40) = *param_3 * param_3[2] * param_3[1];
    if (param_4 == 0) {
      *(undefined4 *)(param_1 + 0x2c) = 0;
    }
    else {
      if (*(int *)(param_1 + 0x2c) == 0) {
        uVar1 = FUN_00c4a2c8();
        *(undefined4 *)(param_1 + 0x2c) = uVar1;
      }
      if (*(int *)(param_1 + 0x2c) == 0) {
        return 0xffffffff;
      }
      FUN_00c4a378(*(int *)(param_1 + 0x2c),param_4);
    }
    iVar2 = *param_3;
    *(int *)(param_1 + 0x1c) = param_3[5];
    *(short *)(param_1 + 0x58) = (short)param_3[3] * (short)iVar2 * (short)param_3[2];
    *(undefined1 *)(param_1 + 0x3d) = 0;
  }
  else {
    if (param_2 != 1) {
      return 0;
    }
    if (param_4 == 0) {
      *(undefined4 *)(param_1 + 0x30) = 0;
    }
    else {
      if (*(int *)(param_1 + 0x30) == 0) {
        uVar1 = FUN_00c4a2c8();
        *(undefined4 *)(param_1 + 0x30) = uVar1;
      }
      if (*(int *)(param_1 + 0x30) == 0) {
        return 0xffffffff;
      }
      FUN_00c4a378(*(int *)(param_1 + 0x30),param_4);
    }
    iVar2 = *param_3;
    *(int *)(param_1 + 0x20) = param_3[5];
    *(short *)(param_1 + 0x5a) = (short)param_3[3] * (short)iVar2 * (short)param_3[2];
    *(undefined1 *)(param_1 + 0x3e) = 0;
  }
  return 0;
}



//#### FUNC 00c3e252 size=30 instr=11 vfp=0 callers=1

undefined4 FUN_00c3e252(int param_1,int param_2)

{
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    *(undefined4 *)(param_1 + 0x54) = 0;
    *(undefined1 *)(param_1 + 0x3d) = 1;
    *(undefined1 *)(param_1 + 0x3c) = 1;
    func_0x00804fd8();
  }
  return 0;
}



//#### FUNC 00c3e270 size=100 instr=38 vfp=0 callers=2

undefined4 FUN_00c3e270(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    if (*(int *)(param_1 + 0x2c) != 0) {
      *(undefined1 *)(param_1 + 0x5c) = 1;
      iVar1 = 1000;
      do {
        if (*(char *)(param_1 + 0x3d) != '\x02') break;
        func_0x0000f250(1);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    *(undefined1 *)(param_1 + 0x5c) = 0;
    *(undefined1 *)(param_1 + 0x3d) = 0;
  }
  else if (param_2 == 1) {
    if (*(int *)(param_1 + 0x30) != 0) {
      *(undefined1 *)(param_1 + 0x5d) = 1;
      iVar1 = 1000;
      do {
        if (*(char *)(param_1 + 0x3e) != '\x02') break;
        func_0x0000f250(1);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    *(undefined1 *)(param_1 + 0x5d) = 0;
    *(undefined1 *)(param_1 + 0x3e) = 0;
  }
  return 0;
}



//#### FUNC 00c3e2d4 size=46 instr=21 vfp=0 callers=2

undefined4 FUN_00c3e2d4(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (*(int *)(param_1 + 0x2c) != 0) {
      FUN_00c4a30c();
      *(undefined4 *)(param_1 + 0x2c) = 0;
    }
  }
  else if ((param_2 == 1) && (*(int *)(param_1 + 0x30) != 0)) {
    FUN_00c4a30c();
    *(undefined4 *)(param_1 + 0x30) = 0;
  }
  return 0;
}



//#### FUNC 00c3e302 size=162 instr=59 vfp=0 callers=2

undefined4 FUN_00c3e302(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  if (param_2 == 0) {
    if (param_3 < 2) {
      if (*(char *)(param_1 + 0x3d) == '\x04') {
        iVar3 = *(int *)(param_1 + 0x1c);
        uVar2 = *(uint *)(iVar3 + 0x3c);
        iVar5 = *(int *)(iVar3 + 0x34);
        uVar4 = *(uint *)(iVar3 + 0x38);
        uVar6 = *(uint *)(param_1 + 0x50);
        *(uint *)(param_1 + 0x50) = uVar6 + 1;
        *(uint *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + (uint)(0xfffffffe < uVar6);
        *(undefined1 *)(param_1 + 0x3c) = 2;
        *(undefined1 *)(param_1 + 0x3d) = 2;
        if (*(int *)(param_1 + 0x2c) != 0) {
          func_0x00805aac(*(int *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x34),
                          (uVar2 - uVar4 * (uVar2 / uVar4)) + iVar5,*(undefined2 *)(param_1 + 0x58),
                          param_4);
        }
      }
      else if (*(char *)(param_1 + 0x5e) == '\0') {
        *(undefined1 *)(param_1 + 0x3d) = 2;
      }
      func_0x0000f1b6();
      uVar1 = func_0x0000f1a6();
      *(undefined4 *)(param_1 + 0x48) = uVar1;
    }
  }
  else if ((param_2 == 1) && (param_3 < 2)) {
    *(undefined1 *)(param_1 + 0x3e) = 2;
    if (*(int *)(param_1 + 0x30) != 0) {
      iVar3 = *(int *)(param_1 + 0x20);
      func_0x00805aac(*(int *)(param_1 + 0x30),
                      (*(uint *)(iVar3 + 0x40) -
                      *(uint *)(iVar3 + 0x38) * (*(uint *)(iVar3 + 0x40) / *(uint *)(iVar3 + 0x38)))
                      + *(int *)(iVar3 + 0x34),*(undefined4 *)(param_1 + 0x38),
                      *(undefined2 *)(param_1 + 0x5a),param_4);
    }
  }
  return 0;
}



//#### FUNC 00c3e3a4 size=44 instr=20 vfp=0 callers=25

undefined4 FUN_00c3e3a4(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  int local_14;
  undefined4 uStack_10;
  
  local_14 = param_2;
  uStack_10 = param_3;
  iVar1 = FUN_00c4ad1e(&local_14,param_1,param_3,param_4,param_1);
  if (((iVar1 < 0) || (local_14 == 0)) || (*(code **)(local_14 + 0x14) == (code *)0x0)) {
    uVar2 = 0xffffffff;
  }
  else {
    (**(code **)(local_14 + 0x14))(local_14,param_2,param_3);
    uVar2 = 0;
  }
  return uVar2;
}



//#### FUNC 00c42000 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c42000(void)

{
  return 0;
}



//#### FUNC 00c42004 size=750 instr=296 vfp=9 callers=1

undefined4 FUN_00c42004(int param_1,uint param_2,uint param_3,code *param_4)

{
  uint uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  code *local_3c [2];
  uint local_34;
  undefined4 local_30;
  undefined2 local_2c;
  
  if (((param_2 != 0xfc) && (5 < param_2)) && (4 < param_2 - 0xdd)) {
    return 0;
  }
  local_3c[0] = param_4;
  if (param_1 == 5) {
    iVar4 = FUN_00c42e98(5,1);
    iVar5 = FUN_00c42e98(5,2);
    puVar6 = (undefined4 *)0x0;
    puVar9 = (undefined4 *)0x0;
  }
  else {
    iVar4 = FUN_00c42c9c(param_1);
    iVar5 = FUN_00c42cd0(param_1);
    puVar9 = (undefined4 *)FUN_00c42c2c(param_1);
    puVar6 = (undefined4 *)FUN_00c42c66(param_1);
  }
  iVar8 = DAT_00c422fc;
  if ((iVar4 == 0) && (iVar5 == 0)) {
    return 0;
  }
  if (param_2 - 1 < 2) {
    local_30 = DAT_00c422f4;
    iVar8 = 0;
    while( true ) {
      if (*(byte *)((int)local_3c + iVar8 * 2 + 0xc) == param_2) {
        uVar2 = *(undefined1 *)((int)local_3c + iVar8 * 2 + 0xd);
        FUN_00c42950(iVar4,param_3 & 0xff,uVar2,local_3c,1);
        FUN_00c42950(iVar5,param_3 & 0xff,uVar2,local_3c,1);
      }
      if (iVar8 != 0) break;
      iVar8 = 1;
    }
    if (iVar4 != 0) {
      *(char *)(iVar4 + param_3 * 0x10 + 0xd) = (char)iVar8;
    }
  }
  else {
    if (((param_2 != 0) && (param_2 != 3)) && (param_2 != 0xfc)) {
      if (param_2 == 0xdd) {
        if (puVar9 != (undefined4 *)0x0) {
          *puVar9 = local_3c[0];
          *(undefined1 *)(puVar9 + 1) = 1;
        }
        if (puVar6 == (undefined4 *)0x0) {
          return 1;
        }
        *puVar6 = local_3c[0];
        *(undefined1 *)(puVar6 + 1) = 1;
        return 1;
      }
      if (param_2 == 4) {
        if (local_3c[0] == (code *)0x0) {
          return 1;
        }
        if (iVar4 != 0) {
          iVar4 = iVar4 + param_3 * 0x10;
          (*local_3c[0])(iVar4,param_3 & 0xff);
          *(undefined1 *)(iVar4 + 0xd) = 1;
        }
        if (iVar5 == 0) {
          return 1;
        }
        iVar5 = iVar5 + param_3 * 0x10;
        (*local_3c[0])(iVar5,param_3 & 0xff);
LAB_00c421b6:
        *(undefined1 *)(iVar5 + 0xd) = 1;
        return 1;
      }
      if ((param_2 != 0xde) && (param_2 != 0xe0)) {
        if ((param_2 == 0xe1) || (param_2 == 0xdf)) {
          uVar1 = (uint)(param_2 == 0xdf);
          local_30 = CONCAT22(local_30._2_2_,0xc0a);
          if (param_1 == 3) {
            if (iVar4 == 0) {
              return 1;
            }
            iVar7 = uVar1 * 10 + ((int)(float)local_3c[0] & 0xffU);
            iVar5 = *(char *)((int)local_3c + uVar1 + 0xc) * 0x10;
            *(undefined2 *)(iVar4 + iVar5) = *(undefined2 *)(DAT_00c422fc + iVar7 * 8);
            iVar8 = iVar8 + iVar7 * 8;
            *(undefined1 *)(iVar4 + iVar5 + 0xc) = *(undefined1 *)(iVar8 + 2);
            iVar7 = iVar4 + iVar5 + 0x10;
            *(undefined2 *)(iVar4 + iVar5 + 0x10) = *(undefined2 *)(iVar8 + 4);
            *(undefined1 *)(iVar7 + 0xc) = *(undefined1 *)(iVar8 + 6);
            *(undefined1 *)(iVar4 + iVar5 + 0xd) = 1;
          }
          else {
            if (param_1 != 4) {
              return 1;
            }
            if (iVar5 == 0) {
              return 1;
            }
            iVar7 = uVar1 * 10 + ((int)(float)local_3c[0] & 0xffU);
            iVar4 = *(char *)((int)local_3c + uVar1 + 0xc) * 0x10;
            *(undefined2 *)(iVar5 + iVar4) = *(undefined2 *)(DAT_00c422fc + iVar7 * 8);
            iVar8 = iVar8 + iVar7 * 8;
            *(undefined1 *)(iVar5 + iVar4 + 0xc) = *(undefined1 *)(iVar8 + 2);
            iVar7 = iVar5 + iVar4 + 0x10;
            *(undefined2 *)(iVar5 + iVar4 + 0x10) = *(undefined2 *)(iVar8 + 4);
            *(undefined1 *)(iVar7 + 0xc) = *(undefined1 *)(iVar8 + 6);
            *(undefined1 *)(iVar5 + iVar4 + 0xd) = 1;
          }
          *(undefined1 *)(iVar7 + 0xd) = 1;
          return 1;
        }
        if (param_2 != 5) {
          return 1;
        }
        if (iVar4 != 0) {
          *(undefined1 *)(iVar4 + param_3 * 0x10 + 0xd) = 1;
        }
        if (iVar5 == 0) {
          return 1;
        }
        iVar5 = iVar5 + param_3 * 0x10;
        goto LAB_00c421b6;
      }
      uVar3 = (undefined2)(int)(float)local_3c[0];
      local_30 = CONCAT22(local_30._2_2_,0xc0a);
      if (param_1 == 3) {
        if (iVar4 == 0) {
          return 1;
        }
        iVar8 = *(char *)((int)local_3c + (param_2 == 0xde) + 0xc) * 0x10;
        iVar5 = iVar4 + iVar8;
        iVar4 = iVar4 + iVar8 + 0x10;
        *(undefined2 *)(iVar5 + 2) = uVar3;
        *(undefined2 *)(iVar4 + 2) = uVar3;
        *(undefined1 *)(iVar5 + 0xd) = 1;
        *(undefined1 *)(iVar4 + 0xd) = 1;
        return 1;
      }
      if (param_1 != 4) {
        return 1;
      }
      if (iVar5 == 0) {
        return 1;
      }
      iVar8 = *(char *)((int)local_3c + (param_2 == 0xde) + 0xc) * 0x10;
      iVar4 = iVar5 + iVar8;
      iVar5 = iVar5 + iVar8 + 0x10;
      *(undefined2 *)(iVar4 + 2) = uVar3;
      *(undefined2 *)(iVar5 + 2) = uVar3;
      *(undefined1 *)(iVar4 + 0xd) = 1;
      goto LAB_00c420b0;
    }
    local_34 = (uint)(float)local_3c[0];
    if (param_2 == 3) {
      local_34 = local_34 & 0x1f;
    }
    else if (param_2 == 0xfc) {
      local_34 = (uint)(local_34 == 0);
    }
    local_30 = DAT_00c422f8;
    local_2c = 0x4fc;
    iVar8 = 0;
    do {
      if (*(byte *)((int)local_3c + iVar8 * 2 + 0xc) == param_2) {
        uVar2 = *(undefined1 *)((int)local_3c + iVar8 * 2 + 0xd);
        FUN_00c42950(iVar4,param_3 & 0xff,uVar2,&local_34,1);
        FUN_00c42950(iVar5,param_3 & 0xff,uVar2,&local_34,1);
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 != 3);
    if (iVar4 != 0) {
      *(undefined1 *)(iVar4 + param_3 * 0x10 + 0xd) = 1;
    }
  }
  if (iVar5 == 0) {
    return 1;
  }
  iVar5 = iVar5 + param_3 * 0x10;
LAB_00c420b0:
  *(undefined1 *)(iVar5 + 0xd) = 1;
  return 1;
}



//#### FUNC 00c42300 size=202 instr=75 vfp=9 callers=1

undefined4 FUN_00c42300(int param_1,uint param_2,byte param_3,float param_4)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int local_2c;
  undefined4 local_28;
  int local_24;
  
  if (param_2 - 0x3c < 8) {
    if (param_1 == 5) {
      pbVar2 = (byte *)FUN_00c42e98(5,3);
    }
    else {
      pbVar2 = (byte *)FUN_00c42d04();
    }
    if (pbVar2 != (byte *)0x0) {
      if (param_2 - 0x3e < 4) {
        local_28 = DAT_00c423cc;
        local_2c = (int)param_4;
        local_24 = DAT_00c423cc + 0x2020202;
        iVar3 = 0;
        do {
          if (*(byte *)((int)&local_28 + iVar3 * 2) == param_2) {
            FUN_00c42ae8(pbVar2,param_3,*(undefined1 *)((int)&local_28 + iVar3 * 2 + 1),&local_2c,1)
            ;
          }
          iVar3 = iVar3 + 1;
        } while (iVar3 != 4);
      }
      else if (param_2 == 0x3c) {
        pbVar2[0x28] = (byte)(int)param_4;
      }
      else if (param_2 == 0x3d) {
        bVar1 = (byte)(1 << (uint)param_3);
        if (((int)param_4 & 0xffU) == 0) {
          bVar1 = *pbVar2 & ~bVar1;
        }
        else {
          bVar1 = bVar1 | *pbVar2;
        }
        *pbVar2 = bVar1;
      }
      else if (param_2 != 0x43) {
        return 1;
      }
      pbVar2[0x2a] = 1;
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c423d0 size=130 instr=50 vfp=8 callers=1

undefined4 FUN_00c423d0(undefined4 param_1,int param_2,undefined4 param_3,float param_4)

{
  undefined4 uVar1;
  int iVar2;
  int local_1c;
  
  if ((param_2 - 0x96U < 5) && (iVar2 = FUN_00c42eea(), iVar2 != 0)) {
    if (param_2 - 0x97U < 2) {
      local_1c = (int)param_4;
      uVar1 = 1;
      if (param_2 == 0x98) {
        if (local_1c == 0) {
          local_1c = 1;
        }
        else {
          local_1c = -1;
        }
        uVar1 = 0;
      }
      FUN_00c429b0(iVar2,0,uVar1,&local_1c,1);
    }
    else if (param_2 == 0x96) {
      *(char *)(iVar2 + 4) = (char)(int)param_4;
    }
    else if (param_2 != 0x9a) {
      return 1;
    }
    uVar1 = 1;
    *(undefined1 *)(iVar2 + 6) = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//#### FUNC 00c42452 size=254 instr=110 vfp=5 callers=1

undefined4 FUN_00c42452(undefined4 param_1,int param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  int iVar2;
  code *local_24 [2];
  undefined1 local_19 [5];
  
  if ((8 < param_2 - 0x1eU) || (local_24[0] = param_4, iVar1 = FUN_00c42e36(), iVar1 == 0)) {
    return 0;
  }
  iVar2 = FUN_00c42e68(param_1);
  if (param_2 == 0x21) {
    if (iVar2 == 0) {
      return 0;
    }
  }
  else if (param_2 == 0x1e) {
    local_19[0] = (undefined1)(int)(float)local_24[0];
    FUN_00c429e4(iVar1,0,2,local_19,1);
    *(undefined1 *)(iVar1 + 0x11) = 1;
    if (iVar2 == 0) {
      return 1;
    }
    FUN_00c42a4c(iVar2,0,1,local_19,1);
    *(undefined1 *)(iVar2 + 8) = 1;
    return 1;
  }
  if (param_2 - 0x22U < 2) {
    if (local_24[0] == (code *)0x0) {
      return 1;
    }
    (*local_24[0])(iVar1,0);
LAB_00c4249c:
    *(undefined1 *)(iVar1 + 0x11) = 1;
    return 1;
  }
  if (param_2 == 0x25) {
    if ((local_24[0] != (code *)0x0) && (iVar2 != 0)) {
      (*local_24[0])(iVar2,0);
      *(undefined1 *)(iVar2 + 8) = 1;
    }
    return 1;
  }
  if (param_2 - 0x1fU < 3) {
    if (param_2 - 0x1fU != 2) {
      local_24[0] = (code *)func_0x0005fa30(local_24[0]);
      FUN_00c429e4(iVar1,0,param_2 == 0x1f,local_24,1);
      *(undefined1 *)(iVar1 + 0x11) = 1;
      return 1;
    }
    FUN_00c42a4c(iVar2,0,0,local_24,1);
  }
  else {
    if (param_2 == 0x24) goto LAB_00c4249c;
    if (param_2 != 0x26) {
      return 1;
    }
    if (iVar2 == 0) {
      return 1;
    }
  }
  *(undefined1 *)(iVar2 + 8) = 1;
  return 1;
}



//#### FUNC 00c42550 size=230 instr=89 vfp=3 callers=1

undefined4 FUN_00c42550(undefined4 param_1,uint param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  code *local_2c [2];
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  if ((8 < param_2 - 0x78) || (local_2c[0] = param_4, iVar1 = FUN_00c42d7a(), iVar1 == 0)) {
    return 0;
  }
  if ((param_2 & 0xfffffffb) - 0x78 < 2) {
    local_24 = (int)(float)local_2c[0];
    local_20 = DAT_00c42644;
    local_1c = DAT_00c42648;
    iVar2 = 0;
    do {
      if (*(byte *)((int)local_2c + iVar2 * 2 + 0xc) == param_2) {
        FUN_00c42a80(iVar1,0,*(undefined1 *)((int)local_2c + iVar2 * 2 + 0xd),&local_24,1);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 4);
  }
  else {
    if ((1 < param_2 - 0x7a) && (param_2 != 0x7e)) {
      if (param_2 == 0x7f) {
        if (local_2c[0] == (code *)0x0) {
          return 1;
        }
        (*local_2c[0])(iVar1,0);
      }
      else if (param_2 != 0x80) {
        return 1;
      }
      *(undefined1 *)(iVar1 + 0x18) = 1;
      return 1;
    }
    local_20 = DAT_00c42640;
    local_1c = CONCAT22(local_1c._2_2_,0x7e);
    uVar3 = func_0x0000041c(local_2c[0]);
    func_0x000004cc((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),DAT_00c42638,DAT_00c4263c);
    local_2c[0] = (code *)FUN_00c496cc();
    iVar2 = 0;
    do {
      if (*(byte *)((int)local_2c + iVar2 * 2 + 0xc) == param_2) {
        FUN_00c42a80(iVar1,0,*(undefined1 *)((int)local_2c + iVar2 * 2 + 0xd),local_2c,1);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 3);
  }
  *(undefined1 *)(iVar1 + 0x18) = 1;
  return 1;
}



//#### FUNC 00c4264c size=330 instr=130 vfp=7 callers=1

/* WARNING: Type propagation algorithm not settling */

undefined4 FUN_00c4264c(undefined4 param_1,uint param_2,undefined4 param_3,code *param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  code *local_34 [2];
  int local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined2 local_1c [2];
  
  uVar7 = param_2 - 0x5a;
  if (uVar7 < 0xf) {
    local_34[0] = param_4;
    iVar2 = FUN_00c42dd8();
    if (iVar2 != 0) {
      if ((uVar7 < 0xc) && ((int)((0xd47U >> (uVar7 & 0xff)) << 0x1f) < 0)) {
        local_2c = (int)(float)local_34[0];
        puVar1 = &local_28;
        puVar6 = DAT_00c427a4;
        do {
          puVar5 = puVar6;
          puVar4 = puVar1;
          uVar3 = puVar5[1];
          *puVar4 = *puVar5;
          puVar4[1] = uVar3;
          puVar6 = puVar5 + 2;
          puVar1 = puVar4 + 2;
        } while (puVar6 != DAT_00c427a4 + 2);
        uVar3 = *puVar6;
        *(undefined2 *)(puVar4 + 3) = *(undefined2 *)(puVar5 + 3);
        puVar4[2] = uVar3;
        if ((((param_2 & 0xfffffffd) == 0x60) || (param_2 - 100 < 2)) && (10000 < local_2c)) {
          local_2c = 10000;
        }
        iVar8 = 0;
        do {
          if (*(byte *)((int)&local_28 + iVar8 * 2) == param_2) {
            FUN_00c42ab4(iVar2,0,*(undefined1 *)((int)local_1c + iVar8 * 2 + -0xb),&local_2c,1);
          }
          iVar8 = iVar8 + 1;
        } while (iVar8 != 7);
      }
      else if ((param_2 - 0x5d < 3) || ((param_2 & 0xfffffffd) == 0x61)) {
        local_28 = *DAT_00c427a0;
        uStack_24 = DAT_00c427a0[1];
        local_20._0_2_ = *(undefined2 *)(DAT_00c427a0 + 2);
        if (param_2 - 0x5e < 2) {
          uVar9 = func_0x0000041c(local_34[0]);
          func_0x000004cc((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),DAT_00c42798,DAT_00c4279c);
          local_34[0] = (code *)FUN_00c496cc();
        }
        iVar8 = 0;
        do {
          if (*(byte *)((int)&local_20 + (iVar8 + -4) * 2) == param_2) {
            FUN_00c42ab4(iVar2,0,*(undefined1 *)((int)local_1c + iVar8 * 2 + -0xb),local_34,1);
          }
          iVar8 = iVar8 + 1;
        } while (iVar8 != 5);
      }
      else {
        if (param_2 != 0x66) {
          if (param_2 == 0x67) {
            if (local_34[0] == (code *)0x0) {
              return 1;
            }
            (*local_34[0])(iVar2,0);
          }
          else if (param_2 != 0x68) {
            return 1;
          }
          *(undefined1 *)(iVar2 + 0x25) = 1;
          return 1;
        }
        *(char *)(iVar2 + 0x24) = (char)(int)(float)local_34[0];
      }
      *(undefined1 *)(iVar2 + 0x25) = 1;
      return 1;
    }
  }
  return 0;
}



//#### FUNC 00c427a8 size=180 instr=69 vfp=6 callers=1

undefined4 FUN_00c427a8(undefined4 param_1,uint param_2,undefined4 param_3,float param_4)

{
  undefined2 uVar1;
  char cVar2;
  byte *pbVar3;
  int iVar4;
  undefined4 uVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  uint local_48;
  byte local_44 [4];
  undefined4 uStack_40;
  undefined2 uStack_3c;
  byte abStack_3a [22];
  
  if ((9 < param_2 - 0xa0) || (iVar4 = FUN_00c42e98(param_1,0), iVar4 == 0)) {
    return 0;
  }
  pbVar3 = local_44;
  puVar8 = DAT_00c4285c;
  do {
    puVar7 = puVar8;
    pbVar6 = pbVar3;
    uVar5 = puVar7[1];
    *(undefined4 *)pbVar6 = *puVar7;
    *(undefined4 *)(pbVar6 + 4) = uVar5;
    puVar8 = puVar7 + 2;
    pbVar3 = pbVar6 + 8;
  } while (puVar8 != DAT_00c4285c + 6);
  uVar1 = *(undefined2 *)puVar8;
  pbVar6[10] = *(byte *)((int)puVar7 + 10);
  *(undefined2 *)(pbVar6 + 8) = uVar1;
  cVar2 = *(char *)(iVar4 + 9);
  local_48 = (uint)param_4;
  if (param_2 == 0xa0) {
    local_48 = (uint)(local_48 == 0);
  }
  else if (param_2 == 0xa8) {
    *(undefined1 *)(iVar4 + 0x1c) = 1;
    goto LAB_00c42824;
  }
  *(undefined1 *)(iVar4 + 0x1d) = 1;
LAB_00c42824:
  iVar9 = 0;
  do {
    if (local_44[iVar9] == param_2) {
      FUN_00c42b7c(iVar4,0,local_44[(uint)(cVar2 == '\x01') + iVar9 + 1],&local_48,1);
    }
    iVar9 = iVar9 + 3;
  } while (iVar9 != 0x1b);
  return 1;
}



//#### FUNC 00c42860 size=2 instr=1 vfp=0 callers=1

void FUN_00c42860(void)

{
  return;
}



//#### FUNC 00c42862 size=236 instr=95 vfp=0 callers=0

undefined4 FUN_00c42862(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  byte *pbVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  
  piVar5 = *(int **)(param_2 + 4);
  if (piVar5 != (int *)0x0) {
    pbVar6 = (byte *)(piVar5 + 1);
    iVar9 = *piVar5;
    for (iVar8 = 0; iVar8 < iVar9 / 8; iVar8 = iVar8 + 1) {
      uVar4 = (uint)*pbVar6;
      if ((6 < uVar4) && (uVar4 != 0xfe)) {
        uVar4 = 0xffffffff;
      }
      bVar1 = pbVar6[1];
      bVar2 = pbVar6[2];
      uVar7 = *(undefined4 *)(pbVar6 + 4);
      if (uVar4 < 6) {
        iVar3 = FUN_00c42004(uVar4,bVar1,bVar2,uVar7,param_4);
        if (((((iVar3 == 0) && (iVar3 = FUN_00c42300(uVar4,bVar1,bVar2,uVar7), iVar3 == 0)) &&
             (iVar3 = FUN_00c423d0(uVar4,bVar1,bVar2,uVar7), iVar3 == 0)) &&
            ((iVar3 = FUN_00c42452(uVar4,bVar1,bVar2,uVar7), iVar3 == 0 &&
             (iVar3 = FUN_00c42550(uVar4,bVar1,bVar2,uVar7), iVar3 == 0)))) &&
           (iVar3 = FUN_00c4264c(uVar4,bVar1,bVar2,uVar7), iVar3 == 0)) {
          FUN_00c427a8(uVar4,bVar1,bVar2,uVar7);
        }
      }
      else if ((uVar4 == 0xfe) && (bVar1 == 0xfe)) {
        *(undefined1 *)(param_1 + 0xf) = 0;
        func_0x0080a26c(param_1);
        func_0x0080a29a(param_1);
        FUN_00c42860();
      }
      else {
        iVar3 = FUN_00c42000(uVar4,bVar1,bVar2,uVar7);
        if (iVar3 == 0) break;
      }
      pbVar6 = pbVar6 + 8;
    }
  }
  func_0x0080a29a(param_1);
  FUN_00c4402c();
  return 0;
}



//#### FUNC 00c42950 size=48 instr=19 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c42950(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c429b0 size=46 instr=18 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c429b0(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c429e4 size=48 instr=19 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c429e4(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42a4c size=46 instr=18 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c42a4c(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42a80 size=48 instr=19 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c42a80(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42ab4 size=48 instr=19 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c42ab4(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42ae8 size=144 instr=56 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c42b18: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c42b1c) */
/* WARNING: Removing unreachable block (ram,0x00c42b48) */
/* WARNING: Removing unreachable block (ram,0x00c42b20) */
/* WARNING: Removing unreachable block (ram,0x00c42b2e) */
/* WARNING: Removing unreachable block (ram,0x00c42b30) */

void FUN_00c42ae8(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42b7c size=52 instr=21 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c42b7c(int param_1,undefined4 param_2,int param_3)

{
  if ((param_1 != 0) && (param_3 != 0xff)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c42bb4 size=26 instr=13 vfp=0 callers=12

undefined4 FUN_00c42bb4(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 == 0) || (param_1 - 3U < 3)) {
    return DAT_00c42bd8;
  }
  uVar1 = DAT_00c42bd4;
  if (param_1 - 1U < 2) {
    uVar1 = DAT_00c42bd0;
  }
  return uVar1;
}



//#### FUNC 00c42bec size=54 instr=21 vfp=0 callers=12

void FUN_00c42bec(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 != 0) {
    iVar1 = *(int *)(param_1 + 0x10);
    while ((iVar1 != 0 &&
           (((uVar2 = *(uint *)(iVar1 + 8), (param_2 & 0xff000000) != (uVar2 & 0xff000000) ||
             ((param_2 & 0xff & ~uVar2) != 0)) ||
            ((param_3 != 0 && ((param_2 & 0xffff00 & ~uVar2) != 0))))))) {
      iVar1 = *(int *)(iVar1 + 0x34);
    }
  }
  return;
}



//#### FUNC 00c42c2c size=58 instr=25 vfp=0 callers=1

int FUN_00c42c2c(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x1000000,0);
  iVar4 = 0;
  if ((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) {
    if ((param_1 == 0) || (param_1 - 2 < 2)) {
      iVar4 = iVar4 + 0x1c0;
    }
    else {
      iVar4 = 0;
    }
  }
  return iVar4;
}



//#### FUNC 00c42c66 size=54 instr=22 vfp=0 callers=1

int FUN_00c42c66(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x1000000,0);
  iVar4 = 0;
  if ((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) {
    if ((param_1 & 0xfffffffb) == 0) {
      iVar4 = iVar4 + 0x1c8;
    }
    else {
      iVar4 = 0;
    }
  }
  return iVar4;
}



//#### FUNC 00c42c9c size=52 instr=23 vfp=0 callers=1

int FUN_00c42c9c(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x1000000,0);
  iVar4 = 0;
  if ((((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 0)) &&
     (1 < param_1 - 2)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42cd0 size=52 instr=22 vfp=0 callers=1

int FUN_00c42cd0(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x1000000,0);
  iVar4 = 0;
  if ((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) {
    if ((param_1 & 0xfffffffb) == 0) {
      iVar4 = iVar4 + 0xe0;
    }
    else {
      iVar4 = 0;
    }
  }
  return iVar4;
}



//#### FUNC 00c42d04 size=52 instr=23 vfp=0 callers=1

int FUN_00c42d04(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x3000000,0);
  iVar4 = 0;
  if ((((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 0)) &&
     (2 < param_1 - 2)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42d48 size=50 instr=22 vfp=0 callers=0

void FUN_00c42d48(undefined1 param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  ulonglong uVar4;
  
  uVar4 = FUN_00c42bb4(param_2 & 0xff);
  if (uVar4 < 0x700000000) {
    uVar3 = 1 << ((uint)(uVar4 >> 0x20) & 0xff) & 0xff;
  }
  else {
    uVar3 = 0;
  }
  uVar1 = (*(code *)uVar4)();
  iVar2 = FUN_00c42bec(uVar1,uVar3 | 0x3000000,0);
  if ((iVar2 != 0) && ((param_2 == 0 || (param_2 - 2 < 3)))) {
    *(undefined1 *)(iVar2 + 2) = param_1;
  }
  return;
}



//#### FUNC 00c42d7a size=48 instr=21 vfp=0 callers=1

int FUN_00c42d7a(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x4000000,0);
  iVar4 = 0;
  if (((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 1)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42dd8 size=48 instr=21 vfp=0 callers=1

int FUN_00c42dd8(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x5000000,0);
  iVar4 = 0;
  if (((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 1)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42e36 size=50 instr=21 vfp=0 callers=1

int FUN_00c42e36(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x6000000,0);
  iVar4 = 0;
  if (((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) &&
     ((param_1 & 0xfffffffd) != 0)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42e68 size=48 instr=21 vfp=0 callers=1

int FUN_00c42e68(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x7000000,0);
  iVar4 = 0;
  if (((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 2)) {
    iVar4 = 0;
  }
  return iVar4;
}



//#### FUNC 00c42e98 size=76 instr=35 vfp=0 callers=4

int FUN_00c42e98(uint param_1,int param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar4 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar4 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar4 | 0x8000000,0);
  if (iVar3 == 0) {
    return 0;
  }
  iVar3 = *(int *)(iVar3 + 0x10);
  if (iVar3 == 0) {
    return 0;
  }
  if (param_1 == 5) {
    if (param_2 == 0) {
      return iVar3;
    }
    if (param_2 == 1) {
      return iVar3 + 0x20;
    }
    if (param_2 == 2) {
      return iVar3 + 0x70;
    }
    if (param_2 == 3) {
      return iVar3 + 0xc0;
    }
  }
  return 0;
}



//#### FUNC 00c42eea size=54 instr=24 vfp=0 callers=1

int FUN_00c42eea(uint param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  pcVar1 = (code *)FUN_00c42bb4(param_1 & 0xff);
  if (param_1 < 7) {
    uVar5 = 1 << (param_1 & 0xff) & 0xff;
  }
  else {
    uVar5 = 0;
  }
  uVar2 = (*pcVar1)();
  iVar3 = FUN_00c42bec(uVar2,uVar5 | 0x9000000,0);
  iVar4 = 0;
  if (((iVar3 != 0) && (iVar4 = *(int *)(iVar3 + 0x10), iVar4 != 0)) && (param_1 != 3)) {
    if (param_1 == 4) {
      iVar4 = iVar4 + 8;
    }
    else {
      iVar4 = 0;
    }
  }
  return iVar4;
}



//#### FUNC 00c430b4 size=166 instr=43 vfp=39 callers=1

void FUN_00c430b4(float param_1,float param_2,float param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar1 = (float)func_0x0005fcc8(param_2 * 0.5);
  param_1 = SQRT(param_1);
  fVar3 = fVar1 * fVar1;
  fVar1 = (1.0 / param_3) * fVar1;
  fVar5 = fVar3 / param_1;
  fVar2 = fVar1 / SQRT(param_1);
  fVar1 = fVar1 * SQRT(param_1);
  fVar6 = fVar5 + fVar2 + 1.0;
  fVar4 = fVar3 * param_1 + -1.0;
  param_4[3] = ((fVar5 - 1.0) + (fVar5 - 1.0)) / fVar6;
  *param_4 = (fVar1 + fVar3 * param_1 + 1.0) / fVar6;
  param_4[1] = (fVar4 + fVar4) / fVar6;
  param_4[4] = ((fVar5 - fVar2) + 1.0) / fVar6;
  param_4[2] = (-fVar1 + fVar3 * param_1 + 1.0) / fVar6;
  return;
}



//#### FUNC 00c4315a size=174 instr=45 vfp=41 callers=1

void FUN_00c4315a(float param_1,float param_2,float param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = (float)func_0x0005fcc8(param_2 * 0.5);
  param_1 = SQRT(param_1);
  fVar2 = fVar1 * fVar1;
  fVar4 = (1.0 / param_3) * fVar1 * SQRT(param_1);
  fVar1 = fVar2 * param_1 + -1.0;
  fVar3 = fVar4 + fVar2 * param_1 + 1.0;
  param_4[3] = (fVar1 + fVar1) / fVar3;
  param_4[4] = (-fVar4 + fVar2 * param_1 + 1.0) / fVar3;
  *param_4 = ((fVar4 + param_1 + fVar2) * param_1) / fVar3;
  param_4[1] = (((fVar2 - param_1) + (fVar2 - param_1)) * param_1) / fVar3;
  param_4[2] = (((param_1 - fVar4) + fVar2) * param_1) / fVar3;
  return;
}



//#### FUNC 00c44000 size=32 instr=13 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c44000(void)

{
  if (*_DAT_00c44020 == '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4402c size=16 instr=7 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4402c(void)

{
  if (*DAT_00c4403c == '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c44044 size=38 instr=16 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c44044(void)

{
  char *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = _DAT_00c4406c;
  if (*_DAT_00c4406c == '\x01') {
    uVar2 = func_0x000094a8(1,0,3);
    *_DAT_00c44070 = uVar2;
    *pcVar1 = '\0';
    FUN_00c4402c();
  }
  FUN_00c44000();
  return _DAT_00c44074;
}



//#### FUNC 00c44078 size=4 instr=2 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c44078(void)

{
  return _DAT_00c4407c;
}



//#### FUNC 00c46000 size=188 instr=77 vfp=0 callers=1

int * FUN_00c46000(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  undefined1 auVar2 [4];
  int *piVar3;
  int iVar4;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14 [4];
  
  local_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  local_14 = (undefined1  [4])param_4;
  piVar3 = (int *)func_0x00035300(0x2c);
  if (piVar3 != (int *)0x0) {
    sVar1 = *(short *)(param_1 + 1);
    *(short *)(piVar3 + 8) = sVar1;
    *(short *)((int)piVar3 + 0x22) = sVar1 << 2;
    *(short *)(piVar3 + 9) = sVar1 << 3;
    iVar4 = func_0x00035300((uint)(ushort)(sVar1 << 2) << 1);
    piVar3[2] = iVar4;
    if (iVar4 != 0) {
      iVar4 = func_0x00035300((uint)*(ushort *)(piVar3 + 9) << 1);
      piVar3[3] = iVar4;
      if (iVar4 != 0) {
        iVar4 = FUN_00c4a2c8();
        *piVar3 = iVar4;
        if (iVar4 != 0) {
          local_20 = DAT_00c460bc;
          local_1c = DAT_00c460c0;
          FUN_00c4a378(iVar4,&local_20);
          iVar4 = FUN_00c4a2c8();
          piVar3[1] = iVar4;
          if (iVar4 != 0) {
            local_20 = DAT_00c460c4;
            local_1c = DAT_00c460c8;
            FUN_00c4a378(iVar4,&local_20);
            auVar2 = local_14;
            local_18 = *param_1;
            local_14[1] = 2;
            local_14[0] = *(undefined1 *)((int)param_1 + 6);
            local_14[3] = auVar2[3];
            local_14[2] = 0;
            FUN_00c4a128(&local_18);
            iVar4 = FUN_00c4a224();
            piVar3[5] = iVar4;
            iVar4 = FUN_00c4a22c();
            piVar3[6] = iVar4;
            *(undefined1 *)((int)piVar3 + 0x2a) = *(undefined1 *)((int)param_1 + 7);
            piVar3[7] = 0;
            iVar4 = func_0x000094a8(1,0,3);
            piVar3[4] = iVar4;
            if (iVar4 != 0) {
              *DAT_00c460cc = (int)piVar3;
              return piVar3;
            }
          }
        }
      }
    }
  }
  return (int *)0x0;
}



//#### FUNC 00c460d0 size=78 instr=29 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c46100: Changing call to branch */

void FUN_00c460d0(int *param_1)

{
  if (*param_1 != 0) {
    FUN_00c4a484();
    FUN_00c4a30c(*param_1);
    *param_1 = 0;
  }
  if (param_1[1] != 0) {
    FUN_00c4a484();
    FUN_00c4a30c(param_1[1]);
    param_1[1] = 0;
  }
  FUN_00c4a200();
  if (param_1[2] == 0) {
    if (param_1[3] != 0) {
      func_0x0003537c();
    }
    if (param_1[4] != 0) {
      func_0x000097fc();
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c46120 size=194 instr=69 vfp=1 callers=7

undefined4 FUN_00c46120(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int local_18;
  int iStack_14;
  int iStack_10;
  
  if (param_1 == 0) {
    return 0xffffffff;
  }
  local_18 = param_1;
  iStack_14 = param_3;
  iStack_10 = param_3;
  switch(param_2) {
  case 1:
    local_18 = 1;
    iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x644),&local_18,2000);
    if (iVar1 != 1) {
      return 0xffffffff;
    }
    while (*(char *)(param_1 + 0x60c) == '\0') {
      func_0x0000a5cc(2);
    }
    break;
  case 2:
    local_18 = 2;
    iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x644),&local_18,2000);
    if (iVar1 != 1) {
      return 0xffffffff;
    }
    while (*(char *)(param_1 + 0x60c) != '\0') {
      func_0x0000a5cc(2);
    }
    break;
  case 3:
    *(char *)(param_1 + 0x624) = (char)param_3;
    break;
  case 4:
    *(char *)(param_1 + 0x608) = (char)param_3;
    break;
  case 5:
    *(int *)(param_1 + 0x620) = param_3;
    break;
  case 0x16:
    local_18 = 0x16;
    iVar1 = func_0x000099a0(*(undefined4 *)(param_1 + 0x644),&local_18,2000);
    if (iVar1 == 1) {
      return 0;
    }
    return 0xffffffff;
  case 0x17:
    uVar2 = 5;
    goto LAB_00c461ec;
  case 0x19:
    uVar2 = 2;
LAB_00c461ec:
    if (param_3 == 0) {
      iStack_14 = param_2;
      FUN_00c4d0b0(uVar2);
    }
    else {
      iStack_14 = param_2;
      FUN_00c4d0aa();
    }
    break;
  case 0x1b:
    iStack_14 = param_2;
    uVar2 = FUN_00c23154(param_3);
    *(undefined4 *)(param_1 + 0x63c) = uVar2;
  }
  return 0;
}



//#### FUNC 00c461fe size=6 instr=3 vfp=0 callers=1

undefined4 FUN_00c461fe(void)

{
  return *DAT_00c46204;
}



//#### FUNC 00c46208 size=94 instr=33 vfp=0 callers=1

void FUN_00c46208(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int local_28 [4];
  undefined4 uStack_18;
  undefined1 local_14;
  
  uVar2 = func_0x000352c8(0x200);
  *(undefined4 *)(param_1 + 0x604) = uVar2;
  FUN_00c46a78();
  piVar1 = DAT_00c46824;
  iVar3 = *DAT_00c46824;
  if ((iVar3 != 0) || (iVar3 = func_0x00035300(0xde8), iVar3 != 0)) {
    local_28[0] = iVar3 + 0x68;
    local_28[1] = 0;
    local_28[2] = 48000;
    local_28[3] = DAT_00c46828;
    uStack_18 = DAT_00c4682c;
    local_14 = 1;
    FUN_00c4687c(iVar3,local_28);
    *piVar1 = iVar3;
  }
  return;
}



//#### FUNC 00c46224 size=42 instr=15 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c46232: Changing call to branch */

void FUN_00c46224(int param_1)

{
  FUN_00c46830();
  if (*(int *)(param_1 + 0x604) == 0) {
    if (*DAT_00c46ae0 == 0) {
      return;
    }
    *DAT_00c46ae0 = 0;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4623e size=322 instr=109 vfp=2 callers=1

int FUN_00c4623e(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined1 local_14;
  
  iVar1 = func_0x00068cce(0x648);
  if (iVar1 != 0) {
    FUN_00c4cf74();
    uVar4 = FUN_00c23154();
    *(undefined4 *)(iVar1 + 0x638) = uVar4;
    FUN_00c4cf74();
    uVar4 = FUN_00c23154();
    *(undefined4 *)(iVar1 + 0x63c) = uVar4;
    FUN_00c4d104();
    uVar4 = FUN_00c4d020();
    *(undefined4 *)(iVar1 + 0x620) = uVar4;
    iVar2 = FUN_00c4cf14();
    *(int *)(iVar1 + 0x610) = iVar2;
    if (iVar2 != 0) {
      FUN_00c4ce94(iVar2,iVar1,DAT_00c46380);
      local_1c = 48000;
      uStack_18 = DAT_00c46384;
      local_14 = 1;
      FUN_00c4c63c(*(undefined4 *)(iVar1 + 0x610),&local_1c);
      iVar2 = FUN_00c461fe();
      iVar3 = FUN_00c4b8fc();
      iVar2 = iVar2 - iVar3;
      if (0 < iVar2) {
        iVar3 = func_0x000352c8(iVar2);
        *(int *)(iVar1 + 0x61c) = iVar3;
        if (iVar3 != 0) {
          FUN_00c28030(iVar3,iVar2,0);
        }
      }
      iVar2 = func_0x000094a8(1,0,3);
      *(int *)(iVar1 + 0x62c) = iVar2;
      if (iVar2 != 0) {
        iVar2 = func_0x000094a8(1,0,3);
        *(int *)(iVar1 + 0x630) = iVar2;
        if (iVar2 != 0) {
          iVar2 = func_0x000094a8(1,0,3);
          *(int *)(iVar1 + 0x634) = iVar2;
          if (iVar2 != 0) {
            func_0x00009a54();
            *(undefined1 *)(iVar1 + 0x640) = 0;
            iVar2 = func_0x000094a8(10,8,0);
            *(int *)(iVar1 + 0x644) = iVar2;
            if (iVar2 != 0) {
              FUN_00c46208(iVar1);
              uVar4 = DAT_00c4638c;
              *(undefined1 *)(iVar1 + 0x609) = *DAT_00c46388;
              iVar2 = func_0x00008ed0(DAT_00c46390,uVar4,0x100,iVar1,9,iVar1 + 0x628,0,0);
              if (iVar2 != 0) {
                *DAT_00c46394 = *(undefined4 *)(iVar1 + 0x628);
                return iVar1;
              }
              func_0x000097fc(*(undefined4 *)(iVar1 + 0x644));
            }
            func_0x000097fc(*(undefined4 *)(iVar1 + 0x630));
          }
        }
        func_0x000097fc(*(undefined4 *)(iVar1 + 0x62c));
      }
      FUN_00c4ccb4(*(undefined4 *)(iVar1 + 0x610));
    }
    func_0x00068cca(iVar1);
  }
  return 0;
}



//#### FUNC 00c46398 size=152 instr=48 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c46398(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  while (iVar1 = func_0x000097d0(*(undefined4 *)(param_1 + 0x644)), iVar1 != 0) {
    func_0x0000a5cc(2);
  }
  while (*(char *)(param_1 + 0x60c) == '\x01') {
    func_0x0000a5cc(2);
  }
  func_0x00009084(*(undefined4 *)(param_1 + 0x628));
  iVar1 = func_0x00804188();
  iVar3 = 10000;
  while ((iVar2 = func_0x00804188(), iVar2 == iVar1 && (iVar3 = iVar3 + -1, iVar3 != 0))) {
    func_0x0000f250(1);
  }
  func_0x000097fc(*(undefined4 *)(param_1 + 0x644));
  func_0x000097fc(*(undefined4 *)(param_1 + 0x630));
  func_0x000097fc(*(undefined4 *)(param_1 + 0x62c));
  func_0x000097fc(*(undefined4 *)(param_1 + 0x634));
  FUN_00c4ccb4(*(undefined4 *)(param_1 + 0x610));
  if (*(int *)(param_1 + 0x61c) != 0) {
    func_0x0003537c();
    *(undefined4 *)(param_1 + 0x61c) = 0;
    FUN_00c28004();
  }
  FUN_00c46224(param_1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c46430 size=58 instr=26 vfp=0 callers=2

void FUN_00c46430(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = DAT_00c46470;
  piVar4 = (int *)(*DAT_00c4646c + 8U & 0xfffffff8);
  *DAT_00c46470 = piVar4;
  puVar1[1] = 0;
  iVar3 = *DAT_00c46474 + -8;
  iVar2 = (int)piVar4 + iVar3;
  *DAT_00c46478 = iVar2;
  *(undefined4 *)(iVar2 + 4) = 0;
  *(undefined4 *)((int)piVar4 + iVar3) = 0;
  *piVar4 = iVar2;
  piVar4[1] = iVar3;
  *DAT_00c4647c = *DAT_00c4647c + -8;
  *DAT_00c46480 = 0x80000000;
  return;
}



//#### FUNC 00c46484 size=64 instr=32 vfp=0 callers=2

void FUN_00c46484(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  
  piVar3 = DAT_00c464c4;
  while (piVar2 = (int *)*piVar3, piVar2 < param_1) {
    piVar3 = piVar2;
  }
  if (param_1 == (int *)((int)piVar3 + piVar3[1])) {
    piVar3[1] = param_1[1] + piVar3[1];
    param_1 = piVar3;
  }
  if ((piVar2 == (int *)((int)param_1 + param_1[1])) && (piVar2 != (int *)*DAT_00c464c8)) {
    piVar1 = piVar2 + 1;
    piVar2 = (int *)*piVar2;
    param_1[1] = *piVar1 + param_1[1];
  }
  *param_1 = (int)piVar2;
  if (param_1 != piVar3) {
    *piVar3 = (int)param_1;
  }
  return;
}



//#### FUNC 00c464cc size=28 instr=13 vfp=0 callers=1

void FUN_00c464cc(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  *DAT_00c464e8 = param_1;
  *DAT_00c464ec = param_2;
  uVar1 = param_2 - 8U & 0xfffffff8;
  *DAT_00c464f0 = uVar1;
  *DAT_00c464f4 = uVar1;
  *DAT_00c464f8 = uVar1;
  return;
}



//#### FUNC 00c464fc size=174 instr=71 vfp=0 callers=4

int FUN_00c464fc(uint param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  int *piVar6;
  uint uVar7;
  int *piVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  
  puVar1 = DAT_00c465ac;
  func_0x00009a94(*DAT_00c465ac,0xffffffff);
  piVar2 = DAT_00c465b0;
  if (*DAT_00c465b0 == 0) {
    FUN_00c46430();
  }
  puVar3 = DAT_00c465b8;
  uVar11 = *DAT_00c465b4;
  if ((uVar11 & param_1) == 0) {
    iVar9 = 0;
    if (param_1 == 0) goto LAB_00c46594;
    uVar7 = param_1 + 8;
    if ((param_1 & 7) != 0) {
      uVar7 = (uVar7 & 0xfffffff8) + 8;
    }
    if ((uVar7 != 0) && (uVar10 = *DAT_00c465b8, uVar7 <= uVar10)) {
      piVar6 = DAT_00c465bc;
      piVar8 = (int *)*DAT_00c465bc;
      while ((uVar5 = piVar8[1], uVar5 < uVar7 && ((int *)*piVar8 != (int *)0x0))) {
        piVar6 = piVar8;
        piVar8 = (int *)*piVar8;
      }
      if ((int *)*piVar2 != piVar8) {
        iVar9 = *piVar6;
        *piVar6 = *piVar8;
        uVar5 = uVar5 - uVar7;
        iVar9 = iVar9 + 8;
        if (0x10 < uVar5) {
          *(uint *)((int)piVar8 + uVar7 + 4) = uVar5;
          piVar8[1] = uVar7;
          FUN_00c46484();
        }
        puVar4 = DAT_00c465c0;
        uVar5 = piVar8[1];
        uVar7 = *DAT_00c465c0;
        uVar10 = uVar10 - uVar5;
        *puVar3 = uVar10;
        if (uVar10 < uVar7) {
          *puVar4 = uVar10;
        }
        piVar8[1] = uVar11 | uVar5;
        *piVar8 = 0;
        goto LAB_00c46594;
      }
    }
  }
  iVar9 = 0;
LAB_00c46594:
  func_0x00009a54(*puVar1);
  return iVar9;
}



//#### FUNC 00c465c8 size=24 instr=10 vfp=0 callers=0

int FUN_00c465c8(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00c464fc();
  if (iVar1 != 0) {
    func_0x00068c24(iVar1,0,param_1);
  }
  return iVar1;
}



//#### FUNC 00c465e4 size=26 instr=10 vfp=0 callers=1

void FUN_00c465e4(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = FUN_00c464fc(0x8800);
  if (iVar1 == 0) {
    *param_1 = 0;
  }
  else {
    *param_1 = 0x8800;
  }
  return;
}



//#### FUNC 00c465fe size=24 instr=10 vfp=0 callers=0

int FUN_00c465fe(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = FUN_00c465e4();
  if (iVar1 != 0) {
    func_0x00068c24(iVar1,0,*param_1);
  }
  return iVar1;
}



//#### FUNC 00c46616 size=56 instr=24 vfp=0 callers=1

int FUN_00c46616(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  puVar1 = DAT_00c46650;
  func_0x00009a94(*DAT_00c46650,0xffffffff,param_3,param_4,param_4);
  uVar4 = 0;
  piVar3 = (int *)*DAT_00c46654;
  while ((int *)*piVar3 != (int *)0x0) {
    if (uVar4 < (uint)piVar3[1]) {
      uVar4 = piVar3[1];
    }
    piVar3 = (int *)*piVar3;
  }
  func_0x00009a54(*puVar1);
  if (uVar4 < 9) {
    iVar2 = 0;
  }
  else {
    iVar2 = uVar4 - 8;
  }
  return iVar2;
}



//#### FUNC 00c46658 size=70 instr=25 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c46658(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  
  func_0x00009a94(*DAT_00c466a0,0xffffffff,param_3,param_4,param_4);
  piVar1 = DAT_00c466a8;
  if (param_1 != 0) {
    if (((*(uint *)(param_1 + -4) & *DAT_00c466a4) != 0) && (*(int *)(param_1 + -8) == 0)) {
      uVar3 = *(uint *)(param_1 + -4) & ~*DAT_00c466a4;
      iVar2 = *DAT_00c466a8;
      *(uint *)(param_1 + -4) = uVar3;
      *piVar1 = uVar3 + iVar2;
      FUN_00c46484(param_1 + -8);
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c466b0 size=38 instr=15 vfp=0 callers=0

int FUN_00c466b0(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00c464fc();
  if (iVar1 != 0) {
    iVar2 = 0;
    do {
      if (*(int *)(DAT_00c466d8 + iVar2 * 4) == 0) {
        *(int *)(DAT_00c466d8 + iVar2 * 4) = iVar1;
        return iVar1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 5);
    FUN_00c46658();
  }
  return 0;
}



//#### FUNC 00c466dc size=30 instr=12 vfp=0 callers=0

void FUN_00c466dc(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_00c466fc;
  iVar2 = 0;
  do {
    if (*(int *)(iVar1 + iVar2 * 4) != 0) {
      FUN_00c46658();
      *(undefined4 *)(iVar1 + iVar2 * 4) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 5);
  return;
}



//#### FUNC 00c46700 size=28 instr=11 vfp=0 callers=2

undefined4 FUN_00c46700(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = DAT_00c4671c;
  func_0x00009a94(*DAT_00c4671c,0xffffffff,param_3,param_4,param_4);
  uVar2 = *DAT_00c46720;
  func_0x00009a54(*puVar1);
  return uVar2;
}



//#### FUNC 00c46736 size=94 instr=42 vfp=0 callers=1

void FUN_00c46736(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 local_10;
  undefined4 uStack_c;
  
  *DAT_00c46794 = DAT_00c46798;
  *DAT_00c4679c = DAT_00c467a0;
  *DAT_00c467a4 = DAT_00c467a8;
  *DAT_00c467ac = DAT_00c467b0;
  *DAT_00c467b4 = DAT_00c467b8;
  *DAT_00c467bc = DAT_00c467c0;
  *DAT_00c467c4 = DAT_00c467c8;
  *DAT_00c467cc = DAT_00c467d0;
  piVar1 = DAT_00c467d4;
  *DAT_00c467d8 = DAT_00c467dc;
  local_10 = param_1;
  uStack_c = param_2;
  if (*piVar1 == 0) {
    iVar2 = func_0x000094f4(1);
    *piVar1 = iVar2;
  }
  FUN_00c49c58(&local_10,&uStack_c);
  FUN_00c464cc(local_10,uStack_c);
  FUN_00c46430();
  return;
}



//#### FUNC 00c46830 size=16 instr=7 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c46830(void)

{
  if (*DAT_00c46840 != 0) {
    *DAT_00c46840 = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c46844 size=52 instr=18 vfp=1 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46844(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *_DAT_00c46850;
  if (iVar1 != 0) {
    *(char *)(iVar1 + 0x66) = (char)param_1;
    if (-1 < (int)((uint)*(byte *)(iVar1 + 0x67) << 0x1f)) {
      uVar2 = FUN_00c2310c(*(undefined4 *)(iVar1 + 0x58),param_1);
      *(undefined4 *)(iVar1 + 0x1c) = uVar2;
      return;
    }
  }
  return;
}



//#### FUNC 00c4687c size=116 instr=40 vfp=2 callers=1

void FUN_00c4687c(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  
  if (param_1 != (undefined4 *)0x0) {
    func_0x00068c24(param_1,0,0x68,param_4,param_4);
    uVar5 = param_2[2];
    param_1[0x13] = uVar5;
    uVar3 = *(undefined1 *)((int)param_2 + 0x12);
    *(undefined1 *)((int)param_1 + 0x62) = uVar3;
    uVar4 = *(undefined1 *)((int)param_2 + 0x13);
    *(undefined1 *)((int)param_1 + 99) = uVar4;
    uVar1 = *(ushort *)(param_2 + 3);
    *param_1 = *param_2;
    param_1[1] = (uint)uVar1;
    uVar2 = *(undefined2 *)((int)param_2 + 0xe);
    *(undefined2 *)(param_1 + 0x17) = uVar2;
    *(undefined2 *)((int)param_1 + 0x5e) = uVar2;
    uVar2 = *(undefined2 *)(param_2 + 4);
    param_1[2] = 0;
    param_1[4] = (uint)uVar1 << 1;
    param_1[3] = 0;
    *(undefined2 *)(param_1 + 0x18) = uVar2;
    *(undefined1 *)((int)param_1 + 0x65) = *(undefined1 *)(param_2 + 5);
    *(undefined1 *)((int)param_1 + 0x66) = 0;
    param_1[0x16] = param_2[1];
    FUN_00c2310c();
    FUN_00c22cc0(param_1 + 5,uVar5,uVar4,uVar3);
    param_1[0x10] = DAT_00c468f0;
  }
  return;
}



//#### FUNC 00c46964 size=160 instr=60 vfp=2 callers=1

void FUN_00c46964(int param_1,undefined4 *param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  if (param_1 == 0) {
    return;
  }
  func_0x00068c24(param_1,0,0x70);
  uVar7 = param_2[2];
  *(undefined4 *)(param_1 + 0x50) = uVar7;
  cVar1 = *(char *)((int)param_2 + 0x12);
  *(char *)(param_1 + 0x66) = cVar1;
  cVar2 = *(char *)((int)param_2 + 0x13);
  *(char *)(param_1 + 0x67) = cVar2;
  cVar3 = *(char *)((int)param_2 + 0x15);
  *(char *)(param_1 + 0x69) = cVar3;
  cVar4 = *(char *)(param_2 + 5);
  *(char *)(param_1 + 0x68) = cVar4;
  if (*(short *)(param_1 + 0x66) == *(short *)(param_1 + 0x68)) {
    uVar8 = 0;
  }
  else {
    if ((((cVar1 != '\x02') || (cVar4 != '\x02')) || (cVar2 != '\x01')) || (cVar3 != '\x02'))
    goto LAB_00c469a8;
    uVar8 = DAT_00c46a08;
  }
  *(undefined4 *)(param_1 + 0x5c) = uVar8;
LAB_00c469a8:
  uVar5 = *(ushort *)(param_2 + 3);
  *(undefined4 *)(param_1 + 0x10) = *param_2;
  *(uint *)(param_1 + 0x14) = (uint)uVar5;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(uint *)(param_1 + 0x20) = (uint)uVar5 << 1;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  uVar6 = *(undefined2 *)((int)param_2 + 0xe);
  *(undefined2 *)(param_1 + 0x60) = uVar6;
  *(undefined2 *)(param_1 + 0x62) = uVar6;
  uVar6 = *(undefined2 *)(param_2 + 4);
  *(undefined1 *)(param_1 + 0x6c) = 100;
  uVar8 = param_2[1];
  *(undefined2 *)(param_1 + 100) = uVar6;
  *(undefined4 *)(param_1 + 0x54) = uVar8;
  FUN_00c2310c();
  FUN_00c22cc0(param_1,uVar7,cVar2,cVar1);
  *(undefined4 *)(param_1 + 0x40) = DAT_00c46a04;
  return;
}



//#### FUNC 00c46a3c size=48 instr=16 vfp=1 callers=0

void FUN_00c46a3c(int param_1,int param_2)

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    return;
  }
  *(byte *)(param_1 + 0x6d) = *(byte *)(param_1 + 0x6d) & 0xfe | (byte)param_2 & 1;
  if (param_2 == 0) {
    uVar1 = *(undefined1 *)(param_1 + 0x6c);
  }
  else {
    uVar1 = 0;
  }
  FUN_00c2310c(*(undefined4 *)(param_1 + 0x54),uVar1);
  FUN_00c22cec(param_1);
  return;
}



//#### FUNC 00c46a78 size=76 instr=27 vfp=0 callers=1

void FUN_00c46a78(void)

{
  int *piVar1;
  int iVar2;
  int local_28 [4];
  undefined4 uStack_18;
  undefined2 local_14;
  
  piVar1 = DAT_00c46ac4;
  iVar2 = *DAT_00c46ac4;
  if ((iVar2 != 0) || (iVar2 = func_0x00035300(0x538), iVar2 != 0)) {
    local_28[0] = iVar2 + 0x70;
    local_28[1] = 0;
    local_28[2] = 48000;
    local_28[3] = DAT_00c46ac8;
    uStack_18 = DAT_00c46acc;
    local_14 = 0x202;
    FUN_00c46964(iVar2,local_28);
    *(undefined2 *)(iVar2 + 0x530) = 0x404;
    *piVar1 = iVar2;
  }
  return;
}



//#### FUNC 00c46b00 size=12 instr=5 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46b00(undefined1 param_1)

{
  if (*_DAT_00c46b0c != 0) {
    *(undefined1 *)(*_DAT_00c46b0c + 0x531) = param_1;
  }
  return;
}



//#### FUNC 00c46b2c size=100 instr=39 vfp=0 callers=0

undefined4 FUN_00c46b2c(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uStack_20;
  int iStack_1c;
  
  uVar3 = param_3 << 2;
  uStack_20 = param_1;
  iStack_1c = param_2;
  while( true ) {
    if (uVar3 == 0) {
      return 0;
    }
    func_0x008052ac(param_1 + 0x44,&uStack_20,&iStack_1c);
    if (uStack_20 == 0) break;
    uVar1 = uStack_20;
    if (0x1ff < uStack_20) {
      uVar1 = 0x200;
    }
    uVar2 = uVar3 >> 1;
    if (uVar1 <= uVar3 >> 1) {
      uVar2 = uVar1;
    }
    func_0x00804b12(iStack_1c,param_2,uVar2 >> 1);
    param_2 = param_2 + uVar2 * 2;
    uVar3 = uVar3 + uVar2 * -2;
    uVar2 = uVar2 + *(int *)(param_1 + 0x50);
    *(uint *)(param_1 + 0x50) =
         uVar2 - *(uint *)(param_1 + 0x54) * (uVar2 / *(uint *)(param_1 + 0x54));
    func_0x00009a54(*(undefined4 *)(param_1 + 0x58));
  }
  return 0;
}



//#### FUNC 00c46b90 size=116 instr=44 vfp=0 callers=0

undefined4 FUN_00c46b90(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint local_28;
  int local_24;
  int iStack_20;
  
  iVar3 = param_3;
  local_28 = param_1;
  local_24 = param_2;
  iStack_20 = param_3;
  while (iVar3 != 0) {
    func_0x0080527a(param_1 + 0x44,&local_28,&local_24);
    if (local_28 == 0) {
      func_0x00009a94(*(undefined4 *)(param_1 + 0x58),0xffffffff);
    }
    else {
      uVar1 = local_28;
      if (0x1ff < local_28) {
        uVar1 = 0x200;
      }
      uVar2 = iVar3 << 1;
      if (uVar1 <= (uint)(iVar3 << 1)) {
        uVar2 = uVar1;
      }
      func_0x00068bc0(param_2,local_24,uVar2);
      param_2 = param_2 + uVar2;
      iVar3 = iVar3 - (uVar2 >> 1);
      uVar2 = uVar2 + *(int *)(param_1 + 0x4c);
      *(uint *)(param_1 + 0x4c) =
           uVar2 - *(uint *)(param_1 + 0x54) * (uVar2 / *(uint *)(param_1 + 0x54));
    }
  }
  func_0x00805c00(param_1,param_2,param_3);
  return 0;
}



//#### FUNC 00c46c04 size=4 instr=2 vfp=0 callers=6

undefined4 FUN_00c46c04(void)

{
  return 0;
}



//#### FUNC 00c46c08 size=168 instr=62 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c46c08(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 extraout_r2;
  int extraout_r3;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  func_0x0080b1d8(1,*DAT_00c46c68,0);
  iVar2 = DAT_00c46c6c;
  *(undefined1 *)(DAT_00c46c6c + 1) = 0;
  *(undefined1 *)(iVar2 + 0x24) = 0;
  FUN_00c20adc();
  if (*DAT_00c46c70 == '\0') {
    iVar2 = func_0x0080b0d0();
    if (iVar2 == 1) {
      FUN_00c24004(0);
      FUN_00c46c04(0x11,0);
    }
    FUN_00c20978(1,0xffffffff);
  }
  FUN_00c12878(1);
  FUN_00c124d0();
  uVar3 = func_0x0080b9f8();
  *DAT_00c46c74 = uVar3;
  piVar1 = DAT_00c49868;
  if (*DAT_00c49868 == 0) {
    iVar2 = func_0x00068cce(0x274);
    *piVar1 = iVar2;
  }
  iVar2 = DAT_00c49870;
  if ((*(char *)(DAT_00c4986c + 4) == '\0') && (*(char *)(DAT_00c4986c + 5) != '\0')) {
    *(undefined1 *)(DAT_00c49870 + 3) = 0;
    FUN_00c20466(2);
    FUN_00c2a15c();
    uVar3 = extraout_r2;
    iVar2 = extraout_r3;
  }
  else {
    uVar3 = 0;
    *(undefined1 *)(DAT_00c49870 + 3) = 0;
  }
  FUN_00c49c8a(3,0,uVar3,iVar2,unaff_r4,unaff_lr);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c46d0c size=124 instr=58 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46d0c(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c46d2c;
  *_DAT_00c46d2c = 0;
  puVar1[1] = 0;
  puVar1[2] = 0xff;
  *_DAT_00c46d30 = 7;
  func_0x00c4e7dc();
  *_DAT_00c14a2c = _DAT_00c14a30;
  *_DAT_00c14a34 = _DAT_00c14a38;
  *_DAT_00c14a3c = _DAT_00c14a40;
  *_DAT_00c14a44 = _DAT_00c14a48;
  *_DAT_00c14a4c = _DAT_00c14a50;
  *_DAT_00c14a54 = _DAT_00c14a58;
  *_DAT_00c14a5c = _DAT_00c14a60;
  *_DAT_00c14a64 = _DAT_00c14a68;
  *_DAT_00c14a6c = _DAT_00c14a70;
  *_DAT_00c14a74 = _DAT_00c14a78;
  *_DAT_00c14a7c = _DAT_00c14a80;
  *_DAT_00c14a84 = _DAT_00c14a88;
  *_DAT_00c14a8c = _DAT_00c14a90;
  *_DAT_00c14a94 = _DAT_00c14a98;
  *_DAT_00c14a9c = _DAT_00c14aa0;
  return;
}



//#### FUNC 00c46d36 size=38 instr=15 vfp=0 callers=3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46d36(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = _DAT_00c46d64;
  uVar2 = *_DAT_00c46d5c;
  *_DAT_00c46d60 = (char)*(undefined4 *)(_DAT_00c46d64 + (uVar2 % 5) * 8);
  *_DAT_00c46d68 = *(undefined4 *)(iVar1 + (uVar2 % 5) * 8 + 4);
  return;
}



//#### FUNC 00c46dec size=176 instr=57 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c46e88: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c46e8c) */
/* WARNING: Removing unreachable block (ram,0x00c3c4f8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46dec(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  undefined4 unaff_r4;
  undefined4 *puVar3;
  undefined4 unaff_lr;
  undefined4 uStack_10;
  
  puVar3 = &uStack_10;
  uStack_10 = in_r3;
  FUN_00c20054();
  FUN_00c46d0c();
  FUN_00c23b80();
  FUN_00c3c144();
  FUN_00c3c17c();
  FUN_00c479dc();
  FUN_00c478f0();
  FUN_00c2037e();
  iVar1 = _DAT_00c46e9c;
  *(undefined1 *)(_DAT_00c46e9c + 2) = 0;
  *(undefined1 *)(iVar1 + 1) = 0;
  iVar1 = thunk_FUN_00c47fd8();
  if (iVar1 == 0) {
    FUN_00c4a02c(1);
    FUN_00c49fbc();
    FUN_00c26d94();
    FUN_00c4d748();
    FUN_00c49aac();
    FUN_00c4cf80(100);
    func_0x00c4cf50(100);
    FUN_00c46844(100);
    func_0x00c4cf50(*(undefined1 *)(_DAT_00c46ea0 + 0x4c));
    func_0x0000f250(0x32);
    FUN_00c4d20c(100);
    FUN_00c2ac50();
    thunk_FUN_00c2fe30(0,0x10);
    FUN_00c120f0(0,0x10);
    FUN_00c4d264(100);
    unaff_lr = 0xc46e8d;
    iVar1 = 3;
    unaff_r4 = 0;
  }
  else {
    FUN_00c4a02c(0);
    iVar1 = 0xc;
    puVar3 = (undefined4 *)register0x00000054;
  }
  puVar3[-1] = unaff_lr;
  puVar3[-2] = unaff_r4;
  func_0x0000b40c();
  iVar2 = 0;
  do {
    if (*(int *)(_DAT_00c46de4 + iVar2 * 8) == iVar1) {
      *_DAT_00c46de8 = iVar2;
      break;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 5);
  FUN_00c46d36();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c46ea8 size=20 instr=9 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c46ea8(void)

{
  int *piVar1;
  
  FUN_00c46dec();
  piVar1 = _DAT_00c46ebc;
  do {
    do {
    } while (*piVar1 == 0);
    (*(code *)*piVar1)();
  } while( true );
}



//#### FUNC 00c47180 size=40 instr=12 vfp=5 callers=11

/* WARNING: Control flow encountered bad instruction data */

undefined4 FUN_00c47180(int param_1,int param_2,int param_3)

{
  uint in_fpscr;
  
  if (param_1 != 0) {
    VectorSignedToFloat((param_1 * param_2) / (param_3 * 1000),(byte)(in_fpscr >> 0x16) & 3);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return DAT_00c471a8;
}



//#### FUNC 00c47670 size=1310 instr=389 vfp=211 callers=1

undefined4 FUN_00c47670(int param_1,int param_2,byte *param_3)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  float fVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint in_fpscr;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  
  if (param_2 != 0x1000) {
    if (param_2 == 0x1001) {
      *(undefined4 *)(param_1 + 0xc4) = 0;
      *(undefined4 *)(param_1 + 0xc0) = 0;
      *(undefined4 *)(param_1 + 0xa8) = 0;
      *(undefined4 *)(param_1 + 0xa4) = 0;
      *(undefined4 *)(param_1 + 0x98) = 0;
      *(undefined4 *)(param_1 + 0x94) = 0;
      *(undefined4 *)(param_1 + 0xa0) = 0;
      *(undefined4 *)(param_1 + 0x9c) = 0;
      *(undefined4 *)(param_1 + 0xbc) = 0x3f800000;
      *(undefined4 *)(param_1 + 0xb8) = 0x3f800000;
      *(undefined2 *)(param_1 + 6) = *(undefined2 *)(param_1 + 4);
      func_0x00068c24(param_1 + 200,0,0x7c8);
      uVar7 = 0;
      *(undefined4 *)(param_1 + 0x84) = DAT_00c476e4;
      *(undefined4 *)(param_1 + 0xc) = 0;
      *(undefined4 *)(param_1 + 0x10) = 0;
      *(uint *)(param_1 + 0x910) = (uint)*(byte *)(param_1 + 2);
    }
    else {
      uVar7 = 0xffffffff;
    }
    return uVar7;
  }
  bVar2 = param_3[2];
  fVar21 = (float)VectorUnsignedToFloat((uint)param_3[6],(byte)(in_fpscr >> 0x16) & 3);
  fVar22 = (float)VectorUnsignedToFloat((uint)param_3[9],(byte)(in_fpscr >> 0x16) & 3);
  uVar10 = in_fpscr & 0xfffffff;
  fVar19 = (float)VectorUnsignedToFloat((uint)param_3[3],(byte)(uVar10 >> 0x16) & 3);
  fVar20 = (float)VectorUnsignedToFloat((uint)param_3[0xc],(byte)(uVar10 >> 0x16) & 3);
  if (fVar21 <= 0.0) {
    fVar21 = 1.0;
  }
  if (fVar22 <= 0.0) {
    fVar22 = 1.0;
  }
  if (fVar19 <= 0.0) {
    fVar19 = 1.0;
  }
  if (fVar20 <= 0.0) {
    fVar20 = 1.0;
  }
  if (bVar2 < 6) {
    *(byte *)(param_1 + 0xb) = param_3[1];
    bVar3 = *param_3;
    uVar8 = (uint)*(ushort *)(param_1 + 8);
    *(byte *)(param_1 + 10) = bVar3;
    *(short *)(param_1 + 4) = (short)((uVar8 * bVar2) / 1000);
    *(float *)(param_1 + 0x34) = fVar22;
    *(float *)(param_1 + 0x28) = 1.0 / fVar21;
    *(float *)(param_1 + 0x18) = 1.0 / fVar19;
    *(float *)(param_1 + 0x48) = fVar20;
    fVar22 = DAT_00c47534;
    fVar21 = DAT_00c47520;
    fVar12 = (float)VectorSignedToFloat((int)(char)param_3[4],(byte)(uVar10 >> 0x16) & 3);
    fVar12 = fVar12 * DAT_00c47520;
    *(float *)(param_1 + 0x1c) = fVar12;
    fVar11 = (float)VectorSignedToFloat((int)(char)param_3[7],(byte)(uVar10 >> 0x16) & 3);
    *(float *)(param_1 + 0x2c) = fVar11 * fVar21;
    fVar16 = (float)VectorSignedToFloat((int)(char)param_3[10],(byte)(uVar10 >> 0x16) & 3);
    *(float *)(param_1 + 0x38) = fVar16 * fVar21;
    fVar18 = (float)VectorSignedToFloat((int)(char)param_3[0xd],(byte)(uVar10 >> 0x16) & 3);
    *(float *)(param_1 + 0x40) = fVar18 * fVar21;
    fVar13 = (float)VectorUnsignedToFloat((uint)param_3[5],(byte)(uVar10 >> 0x16) & 3);
    fVar13 = fVar13 * fVar21;
    *(float *)(param_1 + 0x24) = fVar13;
    fVar14 = (float)VectorUnsignedToFloat((uint)param_3[8],(byte)(uVar10 >> 0x16) & 3);
    fVar14 = fVar14 * fVar21;
    *(float *)(param_1 + 0x30) = fVar14;
    fVar15 = (float)VectorUnsignedToFloat((uint)param_3[0xb],(byte)(uVar10 >> 0x16) & 3);
    fVar15 = fVar15 * fVar21;
    *(float *)(param_1 + 0x3c) = fVar15;
    fVar17 = (float)VectorUnsignedToFloat((uint)param_3[0x10],(byte)(uVar10 >> 0x16) & 3);
    uVar9 = bVar3 & 0xc;
    fVar17 = fVar17 * fVar21;
    if ((bVar3 & 3) == 1) {
      *(undefined4 *)(param_1 + 0x28) = 0x3f800000;
    }
    if (uVar9 == 8) {
      *(undefined4 *)(param_1 + 0x34) = 0x3f800000;
    }
    *(float *)(param_1 + 0x4c) = fVar17;
    fVar6 = DAT_00c47524;
    if ((bVar3 & 1) == 0) {
      fVar19 = DAT_00c47530;
      fVar12 = fVar22;
    }
    else {
      if (0.0 < fVar12) {
        uVar9 = 0;
      }
      bVar1 = 1.0 / fVar19 < DAT_00c47524;
      if (0.0 < fVar12) {
        *(uint *)(param_1 + 0x1c) = uVar9;
      }
      if (bVar1) {
        *(float *)(param_1 + 0x18) = fVar6;
      }
      fVar19 = *(float *)(param_1 + 0x18);
      fVar12 = *(float *)(param_1 + 0x1c);
    }
    if ((bVar3 & 2) != 0) {
      if (fVar12 - fVar22 < fVar11 * fVar21) {
        *(float *)(param_1 + 0x2c) = fVar12 - fVar22;
      }
      fVar12 = *(float *)(param_1 + 0x2c);
      if (*(float *)(param_1 + 0x28) < fVar19 + fVar19) {
        *(float *)(param_1 + 0x28) = fVar19 + fVar19;
      }
    }
    if ((bVar3 & 4) == 0) {
      fVar19 = 2.0;
    }
    else {
      if (fVar12 - fVar22 < fVar16 * fVar21) {
        *(float *)(param_1 + 0x38) = fVar12 - fVar22;
      }
      if (*(float *)(param_1 + 0x34) < 4.0) {
        *(undefined4 *)(param_1 + 0x34) = 0x40800000;
      }
      fVar19 = *(float *)(param_1 + 0x34);
      fVar12 = *(float *)(param_1 + 0x38);
    }
    if ((bVar3 & 8) != 0) {
      if (fVar12 - fVar22 < fVar18 * fVar21) {
        *(float *)(param_1 + 0x40) = fVar12 - fVar22;
      }
      if (fVar20 < fVar19 + 2.0) {
        *(float *)(param_1 + 0x48) = fVar19 + 2.0;
      }
    }
    fVar20 = *(float *)(param_1 + 0x2c);
    fVar11 = *(float *)(param_1 + 0x38);
    fVar19 = (*(float *)(param_1 + 0x1c) - fVar20) / *(float *)(param_1 + 0x28) + fVar20;
    *(float *)(param_1 + 0x20) = fVar19;
    fVar12 = (*(float *)(param_1 + 0x40) - fVar11) / *(float *)(param_1 + 0x34) + fVar11;
    *(float *)(param_1 + 0x44) = fVar12;
    if ((bVar3 & 1) == 0) {
      fVar19 = DAT_00c47534;
    }
    else {
      if ((bVar3 & 2) == 0) {
        if ((bVar3 & 4) == 0) {
          fVar16 = DAT_00c47528;
          if ((bVar3 & 8) != 0) {
            fVar16 = fVar12;
          }
        }
        else {
          fVar16 = fVar11;
        }
      }
      else {
        fVar16 = fVar20;
      }
      fVar18 = fVar22 - fVar19;
      if (fVar19 - fVar16 < fVar22 - fVar19) {
        fVar18 = fVar19 - fVar16;
      }
      fVar18 = fVar18 * 0.5;
      uVar10 = uVar10 | (uint)(fVar13 < fVar18) << 0x1f;
      if (fVar13 == fVar18 || SUB41(uVar10 >> 0x1f,0) != (NAN(fVar13) || NAN(fVar18))) {
        fVar18 = fVar13;
      }
      *(float *)(param_1 + 0x24) = fVar18;
    }
    if ((bVar3 & 2) != 0) {
      if ((bVar3 & 4) == 0) {
        fVar22 = DAT_00c47528;
        if ((bVar3 & 8) != 0) {
          fVar22 = fVar12;
        }
      }
      else {
        fVar22 = fVar11;
      }
      fVar13 = fVar19 - fVar20;
      if (fVar20 - fVar22 < fVar19 - fVar20) {
        fVar13 = fVar20 - fVar22;
      }
      fVar13 = fVar13 * 0.5;
      uVar10 = uVar10 & 0xfffffff | (uint)(fVar14 < fVar13) << 0x1f;
      if (fVar14 == fVar13 || SUB41(uVar10 >> 0x1f,0) != (NAN(fVar14) || NAN(fVar13))) {
        fVar13 = fVar14;
      }
      *(float *)(param_1 + 0x30) = fVar13;
      fVar19 = fVar20;
    }
    if ((bVar3 & 4) != 0) {
      fVar20 = DAT_00c47528;
      if ((bVar3 & 8) != 0) {
        fVar20 = fVar12;
      }
      fVar22 = fVar19 - fVar11;
      if (fVar11 - fVar20 < fVar19 - fVar11) {
        fVar22 = fVar11 - fVar20;
      }
      fVar22 = fVar22 * 0.5;
      uVar10 = uVar10 & 0xfffffff | (uint)(fVar15 < fVar22) << 0x1f;
      if (fVar15 == fVar22 || SUB41(uVar10 >> 0x1f,0) != (NAN(fVar15) || NAN(fVar22))) {
        fVar22 = fVar15;
      }
      *(float *)(param_1 + 0x3c) = fVar22;
      fVar19 = fVar11;
    }
    if ((bVar3 & 8) != 0) {
      fVar20 = fVar19 - fVar12;
      if (fVar12 + DAT_00c4752c < fVar19 - fVar12) {
        fVar20 = fVar12 + DAT_00c4752c;
      }
      fVar20 = fVar20 * 0.5;
      uVar10 = uVar10 & 0xfffffff | (uint)(fVar17 < fVar20) << 0x1f;
      if (fVar17 == fVar20 || SUB41(uVar10 >> 0x1f,0) != (NAN(fVar17) || NAN(fVar20))) {
        fVar20 = fVar17;
      }
      *(float *)(param_1 + 0x4c) = fVar20;
    }
    uVar4 = *(undefined2 *)(param_3 + 0x12);
    *(float *)(param_1 + 0x74) = 1.0 / (*(float *)(param_1 + 0x24) + *(float *)(param_1 + 0x24));
    *(float *)(param_1 + 0x78) = 1.0 / (*(float *)(param_1 + 0x30) + *(float *)(param_1 + 0x30));
    *(float *)(param_1 + 0x7c) = 1.0 / (*(float *)(param_1 + 0x3c) + *(float *)(param_1 + 0x3c));
    *(float *)(param_1 + 0x80) = 1.0 / (*(float *)(param_1 + 0x4c) + *(float *)(param_1 + 0x4c));
    fVar19 = (float)VectorSignedToFloat((int)(char)param_3[0x28],(byte)(uVar10 >> 0x16) & 3);
    uVar5 = *(ushort *)(param_3 + 0xe);
    *(float *)(param_1 + 0x70) = fVar19 * fVar21;
    *(int *)(param_1 + 0x14) = (int)(uVar8 * uVar5) / 1000;
    uVar7 = FUN_00c47180(uVar4,uVar8,1);
    uVar4 = *(undefined2 *)(param_3 + 0x14);
    *(undefined4 *)(param_1 + 0x88) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),1);
    uVar4 = *(undefined2 *)(param_3 + 0x16);
    *(undefined4 *)(param_1 + 0x8c) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),1);
    uVar4 = *(undefined2 *)(param_3 + 0x1c);
    *(undefined4 *)(param_1 + 0x90) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x1e);
    *(undefined4 *)(param_1 + 0x58) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x20);
    *(undefined4 *)(param_1 + 0x5c) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x22);
    *(undefined4 *)(param_1 + 0x60) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x18);
    *(undefined4 *)(param_1 + 100) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x1a);
    *(undefined4 *)(param_1 + 0x50) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x24);
    *(undefined4 *)(param_1 + 0x54) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    uVar4 = *(undefined2 *)(param_3 + 0x26);
    *(undefined4 *)(param_1 + 0x68) = uVar7;
    uVar7 = FUN_00c47180(uVar4,*(undefined2 *)(param_1 + 8),*(undefined1 *)(param_1 + 2));
    *(undefined4 *)(param_1 + 0xb0) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x6c) = uVar7;
    *(undefined4 *)(param_1 + 0xb4) = 0x3f800000;
    uVar7 = 0;
  }
  else {
    uVar7 = 0xffffffff;
  }
  return uVar7;
}



//#### FUNC 00c476e8 size=66 instr=21 vfp=10 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c476e8(int param_1,int param_2,float *param_3)

{
  uint in_fpscr;
  float fVar1;
  float fVar2;
  
  if (param_2 == 0xf003) {
    fVar1 = (float)VectorUnsignedToFloat((uint)*(byte *)(param_1 + 1),(byte)(in_fpscr >> 0x16) & 3);
    fVar2 = (float)VectorUnsignedToFloat
                             ((uint)*(ushort *)(param_1 + 8),(byte)(in_fpscr >> 0x16) & 3);
    *param_3 = (fVar1 * 12.0 * fVar2) / _DAT_00c4772c;
  }
  else {
    FUN_00c47670();
  }
  return 0;
}



//#### FUNC 00c47770 size=378 instr=127 vfp=0 callers=2

undefined4 FUN_00c47770(int *param_1,undefined4 param_2)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  
  switch(param_2) {
  case 0:
    uVar3 = func_0x00806138(0x21);
    iVar4 = *param_1;
    *(uint *)(iVar4 + 0xb0) = (uVar3 & 0xfc) << 8 | 0x221;
    *(uint *)(iVar4 + 0xd0) = *(uint *)(iVar4 + 0xd0) | 1;
    cVar1 = *(char *)((int)param_1 + 0xb);
    uVar3 = uVar3 & 0xe7;
    if (cVar1 == '\x02') {
      uVar3 = uVar3 | 0xc;
    }
    else if (cVar1 == '\x04') {
      uVar3 = uVar3 | 0x14;
    }
    else {
      if (cVar1 != '\0') {
        return 1;
      }
      uVar3 = uVar3 | 4;
    }
    *(uint *)(iVar4 + 0xb8) = uVar3 << 0x10 | 0x21 | (uVar3 & 0xfb) << 0x18;
    iVar4 = FUN_00c260f0();
    if (iVar4 != 0) {
      FUN_00c263ac(0);
      func_0x0000f22e(0x40);
    }
    if (*(char *)((int)param_1 + 0x12) != '\0') {
      func_0x008060bc(1,0);
      bVar2 = func_0x00806138(0);
      func_0x008060bc(0,bVar2 | 8);
    }
    *(uint *)(*param_1 + 0xd0) = *(uint *)(*param_1 + 0xd0) | 8;
    break;
  case 1:
    uVar3 = func_0x00806138(1);
    iVar4 = *param_1;
    *(uint *)(iVar4 + 0xb4) = uVar3 << 0x18 | 1 | (uVar3 & 0xff | 0x40) << 0x10;
    *(uint *)(iVar4 + 0xd0) = *(uint *)(iVar4 + 0xd0) & 0xfffffffe;
    uVar3 = func_0x00806138(7);
    iVar4 = *param_1;
    *(uint *)(iVar4 + 0xc0) =
         uVar3 << 0x18 | 7 |
         (((int)(*(ushort *)(param_1 + 2) - 600) / 0x14 | uVar3 & 0xffffffc0) & 0xff) << 0x10;
    *(uint *)(iVar4 + 0xd0) = *(uint *)(iVar4 + 0xd0) | 8;
    do {
    } while (-1 < *(int *)(iVar4 + 0xd0) << 0x1e);
    WaitForInterrupt();
    iVar4 = *param_1;
    *(uint *)(iVar4 + 0xd0) = *(uint *)(iVar4 + 0xd0) | 4;
    do {
    } while ((*(uint *)(iVar4 + 0xd0) & 2) != 0);
    return 0;
  case 2:
    break;
  case 3:
    if (*(char *)((int)param_1 + 0x12) != '\0') {
      func_0x008060bc(1,0);
      bVar2 = func_0x00806138(0);
      func_0x008060bc(0,bVar2 | 8);
    }
    uVar3 = func_0x00806138(0x20);
    *(uint *)(*param_1 + 0xbc) = ((uVar3 | 0xffffff80) & 0xff) << 8 | 0x20;
    break;
  case 4:
    bVar2 = func_0x00806138(0x20);
    func_0x008060bc(0x20,bVar2 | 0x80);
    break;
  default:
    return 1;
  }
  return 0;
}



//#### FUNC 00c478f0 size=80 instr=33 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c478f0(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined1 uVar2;
  int iVar3;
  
  piVar1 = _DAT_00c47940;
  if (*_DAT_00c47940 == 0) {
    iVar3 = func_0x000094f4(1);
    *piVar1 = iVar3;
  }
  iVar3 = _DAT_00c47944;
  FUN_00c26970(_DAT_00c47944);
  piVar1 = _DAT_00c4794c;
  *_DAT_00c47948 = (uint)*(ushort *)(iVar3 + 4);
  uVar2 = FUN_00c26520();
  iVar3 = *piVar1;
  *_DAT_00c47950 = uVar2;
  if (iVar3 == 0) {
    iVar3 = func_0x00008c0c(_DAT_00c4795c,(uint)(*_DAT_00c47954 * 500) / 1000,0,1,_DAT_00c47958,
                            param_2);
    *piVar1 = iVar3;
  }
  return;
}



//#### FUNC 00c47960 size=154 instr=51 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00c4805e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c47960(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_00c47f1c(0x10000,_DAT_00c479d8);
  iVar1 = FUN_00c263a0();
  if (iVar1 != 0) {
    FUN_00c263dc(1);
  }
  FUN_00c26384(0xffff,0);
  iVar1 = FUN_00c263a0();
  if (iVar1 == 0) {
    FUN_00c48004(2,1000);
    FUN_00c48004(1,8000);
    uVar2 = 0x61f;
  }
  else {
    uVar2 = 0x6d8;
  }
  FUN_00c26384(uVar2,1);
  FUN_00c48014(9,0,0xb54);
  FUN_00c266fc();
  func_0x00806138(1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c479dc size=54 instr=21 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c26440: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c26454: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c26468: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c2647a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c2648e: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c264a2: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c26452) */
/* WARNING: Removing unreachable block (ram,0x00c264aa) */
/* WARNING: Removing unreachable block (ram,0x00c26496) */
/* WARNING: Removing unreachable block (ram,0x00c26448) */
/* WARNING: Removing unreachable block (ram,0x00c264a0) */
/* WARNING: Removing unreachable block (ram,0x00c26470) */
/* WARNING: Removing unreachable block (ram,0x00c2643e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c479dc(void)

{
  uint uVar1;
  
  func_0x00008ed0(_DAT_00c47a0c,_DAT_00c47a08,0x40,0,1,_DAT_00c47a04,0,0);
  uVar1 = *(byte *)(_DAT_00c48080 + 0xc) & 0xd8;
  if ((int)(uVar1 << 0x1c) < 0) {
    func_0x00804444(_DAT_00c264c4);
  }
  if (-1 < (int)(uVar1 << 0x1b)) {
    if ((int)(uVar1 << 0x19) < 0) {
      func_0x00804444(_DAT_00c264d0);
    }
    if (-1 < (int)(uVar1 << 0x18)) {
      return;
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c47a16 size=284 instr=103 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c47a16(int *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  *_DAT_00c47b34 = 1;
  *(uint *)(_DAT_00c47b38 + 0x80) = *(uint *)(_DAT_00c47b38 + 0x80) & 0x7fffffff;
  func_0x0000f22e(10);
  *(undefined4 *)(*param_1 + 0x80) = 0;
  uVar1 = func_0x00806138(0x30);
  *(undefined1 *)(param_1 + 3) = uVar1;
  uVar1 = func_0x00806138(0x31);
  *(undefined1 *)((int)param_1 + 0xd) = uVar1;
  func_0x008060bc(0x30,(char)param_1[3]);
  func_0x008060bc(0x31,*(undefined1 *)((int)param_1 + 0xd));
  iVar5 = func_0x00806138(0x27);
  if ((((int)((uint)*(byte *)(param_1 + 3) << 0x1c) < 0) || (iVar5 << 0x1f < 0)) ||
     (uVar7 = func_0x00806138(0x40), (uVar7 & 0x40) != 0)) {
    uVar6 = 1;
  }
  else {
    uVar6 = 0;
  }
  FUN_00c2691e(param_1,uVar6);
  func_0x00068912(_DAT_00c47b3c);
  func_0x000689aa(0x21000,_DAT_00c47b40);
  func_0x008060bc(0x2f,0);
  bVar2 = func_0x00806138(0x11);
  bVar3 = func_0x00806788();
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
    func_0x008060bc(0x11,bVar2);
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



//#### FUNC 00c47e64 size=30 instr=10 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c47e64(void)

{
  func_0x00806138(0);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c47e82 size=16 instr=7 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c47e82(undefined4 param_1)

{
  switch(param_1) {
  case 1:
    func_0x00806138(0xd);
    break;
  case 2:
    func_0x00806138(0xf);
    break;
  case 3:
    func_0x00806138(0xf);
    break;
  case 4:
    func_0x00806138(0xf);
    break;
  default:
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c47f1c size=178 instr=71 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c47f1c(uint param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined1 uStack_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  uint auStack_1c [2];
  
  puVar1 = _DAT_00c47fd0;
  uStack_28 = (undefined1)param_1;
  *_DAT_00c47fd0 = _DAT_00c47fd4;
  *(undefined2 *)((int)puVar1 + 6) = 0x30;
  *(undefined2 *)(puVar1 + 2) = 700;
  if ((param_1 & 0xff) != 0) {
    uStack_28 = 1;
  }
  *(undefined1 *)((int)puVar1 + 5) = uStack_28;
  uStack_26 = (undefined1)(param_1 >> 0x10);
  *(undefined1 *)((int)puVar1 + 0x12) = uStack_26;
  *(undefined1 *)(puVar1 + 1) = 1;
  *(undefined1 *)((int)puVar1 + 0xb) = 2;
  *(undefined1 *)((int)puVar1 + 10) = 2;
  FUN_00c47a16(puVar1);
  FUN_00c47e82(2,1);
  uStack_27 = (undefined1)(param_1 >> 8);
  FUN_00c47e64(uStack_27);
  uVar3 = func_0x00806138(0);
  *(char *)(puVar1 + 4) = (char)((uVar3 & 7) >> 2);
  uVar2 = func_0x00806138(0x27);
  *(undefined1 *)((int)puVar1 + 0x11) = uVar2;
  if ((param_1 & 0xff) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = 4;
  }
  FUN_00c262da(puVar1,uVar4,1,auStack_1c);
  auStack_1c[0] = param_2 & 0xffff;
  FUN_00c262da(_DAT_00c47fd0,2,2,auStack_1c);
  FUN_00c262da(_DAT_00c47fd0,2,0,auStack_1c);
  auStack_1c[0] = param_2 >> 0x10;
  FUN_00c262da(_DAT_00c47fd0,3,2,auStack_1c);
  FUN_00c262da(_DAT_00c47fd0,3,0,auStack_1c);
  return;
}



//#### FUNC 00c47fd8 size=16 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c47fd8(void)

{
  return (*(byte *)(_DAT_00c47fe8 + 0x11) & 0x41) == 1;
}



//#### FUNC 00c48004 size=198 instr=73 vfp=0 callers=2

undefined4 FUN_00c48004(int param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = func_0x00806138(0x24);
  if (param_1 == 1) {
    uVar1 = uVar1 & 0xf3;
    if (param_2 == 8000) {
      uVar1 = uVar1 | 4;
      goto LAB_00c47c42;
    }
    if (8000 < param_2) {
      if (param_2 == 10000) {
        uVar1 = uVar1 | 8;
      }
      else {
        if (param_2 != 12000) {
          return 1;
        }
        uVar1 = uVar1 | 0xc;
      }
      goto LAB_00c47c42;
    }
    bVar2 = param_2 == 6000;
  }
  else {
    if (param_1 == 0) {
      uVar1 = uVar1 & 0xcf;
      if (param_2 == 500) {
        uVar1 = uVar1 | 0x10;
      }
      else if (param_2 < 0x1f5) {
        if (param_2 != 0) {
          return 1;
        }
      }
      else if (param_2 == 1000) {
        uVar1 = uVar1 | 0x20;
      }
      else {
        if (param_2 != 2000) {
          return 1;
        }
        uVar1 = uVar1 | 0x30;
      }
      goto LAB_00c47c42;
    }
    if (param_1 != 2) {
      return 1;
    }
    uVar1 = uVar1 & 0xfc;
    if (param_2 == 2000) {
      uVar1 = uVar1 | 1;
      goto LAB_00c47c42;
    }
    if (2000 < param_2) {
      if (param_2 == 3000) {
        uVar1 = uVar1 | 2;
      }
      else {
        if (param_2 != 4000) {
          return 1;
        }
        uVar1 = uVar1 | 3;
      }
      goto LAB_00c47c42;
    }
    bVar2 = param_2 == 1000;
  }
  if (!bVar2) {
    return 1;
  }
LAB_00c47c42:
  func_0x008060bc(0x24,uVar1);
  return 0;
}



//#### FUNC 00c48014 size=32 instr=14 vfp=0 callers=4

undefined4 FUN_00c48014(undefined4 param_1,int param_2,uint param_3)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  switch(param_1) {
  case 0:
    bVar1 = func_0x00806138(1);
    if (param_2 == 0) {
      bVar1 = bVar1 & 0x7f;
    }
    else {
      bVar1 = bVar1 | 0x80;
    }
    goto code_r0x00c47d00;
  case 1:
    bVar1 = func_0x00806138(1);
    if (param_2 == 0) {
      bVar1 = bVar1 & 0xdf;
    }
    else {
      bVar1 = bVar1 | 0x20;
    }
    goto code_r0x00c47d00;
  case 2:
    bVar1 = func_0x00806138(3);
    if (param_2 == 0) {
      bVar1 = bVar1 & 0xbf;
    }
    else {
      bVar1 = bVar1 | 0x40;
    }
    break;
  case 3:
    bVar1 = func_0x00806138(3);
    bVar1 = bVar1 & 0xe7;
    if (param_3 == 0x1130) {
      bVar1 = bVar1 | 8;
    }
    else if (param_3 < 0x1131) {
      if (param_3 != 0x1036) {
        return 1;
      }
    }
    else if (param_3 == 0x128e) {
      bVar1 = bVar1 | 0x10;
    }
    else {
      if (param_3 != 0x1324) {
        return 1;
      }
      bVar1 = bVar1 | 0x18;
    }
    break;
  case 4:
    bVar1 = func_0x00806138(3);
    if (param_3 == 0x10cc) {
      bVar1 = bVar1 | 4;
    }
    else {
      if (param_3 != 4000) {
        return 1;
      }
      bVar1 = bVar1 & 0xfb;
    }
    break;
  case 5:
    bVar1 = func_0x00806138(3);
    if (param_2 == 0) {
      bVar1 = bVar1 & 0xfe;
    }
    else {
      bVar1 = bVar1 | 1;
    }
    break;
  case 6:
    bVar1 = func_0x00806138(1);
    if (param_2 == 0) {
      bVar1 = bVar1 & 0xef;
    }
    else {
      bVar1 = bVar1 | 0x10;
    }
code_r0x00c47d00:
    uVar2 = 1;
    goto code_r0x00c47d2e;
  case 7:
    bVar1 = func_0x00806138(2);
    bVar1 = bVar1 & 0xf3;
    if (param_3 == 0xaf0) {
code_r0x00c47e1a:
      bVar1 = bVar1 | 4;
    }
    else if (param_3 < 0xaf1) {
      uVar3 = 0xa8c;
code_r0x00c47dd6:
      if (param_3 != uVar3) {
LAB_00c47d34:
        return 1;
      }
    }
    else {
      if (param_3 != 0xb54) {
        uVar3 = 0xc1c;
        goto code_r0x00c47de8;
      }
code_r0x00c47e22:
      bVar1 = bVar1 | 8;
    }
    goto code_r0x00c47e1e;
  case 8:
    bVar1 = func_0x00806138(2);
    bVar1 = bVar1 & 0xf3;
    if (param_3 == 3000) goto code_r0x00c47e1a;
    if (param_3 < 0xbb9) {
code_r0x00c47e06:
      uVar3 = 0xb54;
      goto code_r0x00c47dd6;
    }
    if (param_3 == 0xc1c) goto code_r0x00c47e22;
    uVar3 = 0xce4;
code_r0x00c47de8:
    if (param_3 != uVar3) {
      return 1;
    }
    bVar1 = bVar1 | 0xc;
    goto code_r0x00c47e1e;
  case 9:
    bVar1 = func_0x00806138(2);
    bVar1 = bVar1 & 0xfc;
    if (param_3 == 3000) {
      bVar1 = bVar1 | 1;
    }
    else {
      if (param_3 < 0xbb9) goto code_r0x00c47e06;
      if (param_3 == 0xc1c) {
        bVar1 = bVar1 | 2;
      }
      else {
        if (param_3 != 0xce4) {
          return 1;
        }
        bVar1 = bVar1 | 3;
      }
    }
code_r0x00c47e1e:
    uVar2 = 2;
    goto code_r0x00c47d2e;
  default:
    goto LAB_00c47d34;
  }
  uVar2 = 3;
code_r0x00c47d2e:
  func_0x008060bc(uVar2,bVar1);
  return 0;
}



//#### FUNC 00c48024 size=46 instr=18 vfp=0 callers=1

undefined4 FUN_00c48024(byte param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = func_0x00806138(0x20);
  if (param_2 == 0) {
    bVar1 = bVar1 & ~param_1;
  }
  else {
    bVar1 = bVar1 | param_1;
  }
  func_0x008060bc(0x20,bVar1);
  return 0;
}



//#### FUNC 00c48084 size=82 instr=27 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c48084(int param_1)

{
  if (param_1 == 1) {
    _DAT_40000004 = _DAT_40000004 & 0xf870f870 | 0x4830483;
    _DAT_40000008 = _DAT_40000008 & 0xffffffe0 | 0x13;
  }
  else {
    if (param_1 != 0) {
      return;
    }
    _DAT_40000004 = _DAT_40000004 & 0xf870f870 | 0x5020502;
    _DAT_40000008 = _DAT_40000008 & 0xffffffe0 | 2;
  }
  return;
}



//#### FUNC 00c480d6 size=88 instr=28 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c480d6(uint param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = _DAT_00c48130;
  do {
  } while (*(int *)(_DAT_00c48130 + 0x90) < 0);
  *(uint *)(_DAT_00c48130 + 0x90) =
       (param_1 & 0x1f) << 0xc | *(uint *)(_DAT_00c48130 + 0x90) & 0xfffe0fff;
  uVar2 = *(undefined4 *)(iVar1 + 0x94);
  if (param_2 == 0) {
    uVar3 = *(uint *)(iVar1 + 0xa8) & 0xfffffffb;
  }
  else {
    uVar3 = *(uint *)(iVar1 + 0xa8) | 4;
  }
  *(uint *)(iVar1 + 0xa8) = uVar3;
  if (param_3 == 0) {
    uVar3 = *(uint *)(_DAT_00c48130 + 0xa0) & 0xefffffff;
  }
  else {
    uVar3 = *(uint *)(_DAT_00c48130 + 0xa0) | 0x10000000;
  }
  *(uint *)(_DAT_00c48130 + 0xa0) = uVar3;
  return uVar2;
}



//#### FUNC 00c48134 size=122 instr=42 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c48158: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4815c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c48134(undefined4 param_1)

{
  FUN_00c260b8();
  *_DAT_00c481b0 = param_1;
  func_0x0000f212(100);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c481b8 size=114 instr=44 vfp=0 callers=1

void FUN_00c481b8(uint param_1,undefined4 param_2)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar4 = DAT_00c4822c;
  for (uVar3 = 3; uVar6 = *(uint *)(DAT_00c4822c + uVar3 * 8), param_1 < uVar6;
      uVar3 = uVar3 - 1 & 0xff) {
  }
  uVar2 = func_0x00001720(5);
  piVar1 = DAT_00c48230;
  if (uVar6 != uVar2) {
    if (uVar2 < uVar6) {
      iVar5 = iVar4 + uVar3 * 8;
      if (*(int *)(iVar5 + 4) != *DAT_00c48230) {
        FUN_00c260b8();
        func_0x0000f212(100);
        *piVar1 = *(int *)(iVar5 + 4);
      }
    }
    func_0x0080483c(uVar6,uVar2,param_2);
    piVar1 = DAT_00c48230;
    if (uVar6 < uVar2) {
      iVar4 = iVar4 + uVar3 * 8;
      if (*(int *)(iVar4 + 4) != *DAT_00c48230) {
        FUN_00c260b8();
        *piVar1 = *(int *)(iVar4 + 4);
      }
    }
  }
  return;
}



//#### FUNC 00c4824c size=84 instr=31 vfp=0 callers=2

void FUN_00c4824c(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_00c482a8;
  iVar2 = DAT_00c482ac;
  if (param_1 == DAT_00c482a0) {
    iVar2 = 0x3126;
  }
  if (param_1 == DAT_00c482a0) {
    uVar3 = 0x60;
  }
  else {
    uVar3 = 0x40;
  }
  *(uint *)(DAT_00c482a8 + 8) = DAT_00c482a4 & *(uint *)(DAT_00c482a8 + 8) | 0x3000 | uVar3;
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) & 0x7fffffff;
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) & 0x80003800 | 0x400 | iVar2 << 0xe;
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 0x80000000;
  return;
}



//#### FUNC 00c482b0 size=128 instr=37 vfp=16 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c482b0(undefined4 param_1)

{
  int iVar1;
  uint in_fpscr;
  float fVar2;
  int iVar3;
  float fVar4;
  
  iVar1 = _DAT_00c48334;
  fVar2 = (float)VectorUnsignedToFloat(param_1,(byte)(in_fpscr >> 0x16) & 3);
  fVar4 = (fVar2 * 4.0) / fRam00c48330 - 1.0;
  iVar3 = VectorFloatToUnsigned(fVar4,3);
  *(uint *)(_DAT_00c48334 + 8) = *(uint *)(_DAT_00c48334 + 8) & 0xfffff000 | iVar3 << 5;
  fVar2 = (float)VectorUnsignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) & 0x7fffffff;
  iVar3 = VectorFloatToUnsigned((fVar4 - fVar2) * fRam00c48338,3);
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) & 0x80003800 | 0x400 | iVar3 << 0xe;
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 0x80000000;
  return;
}



//#### FUNC 00c48394 size=2 instr=1 vfp=0 callers=3

void FUN_00c48394(void)

{
  return;
}



//#### FUNC 00c4839e size=2 instr=1 vfp=0 callers=4

void FUN_00c4839e(void)

{
  return;
}



//#### FUNC 00c483a0 size=2 instr=1 vfp=0 callers=5

void FUN_00c483a0(void)

{
  return;
}



//#### FUNC 00c483a8 size=20 instr=8 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c483a8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                 undefined1 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00c483bc;
  *(undefined1 *)(_DAT_00c483bc + 3) = param_4;
  puVar1[2] = param_3;
  *puVar1 = param_1;
  puVar1[1] = param_2;
  *(undefined1 *)((int)puVar1 + 0xd) = param_5;
  return;
}



//#### FUNC 00c483c0 size=82 instr=27 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c483c4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c483c8) */
/* WARNING: Removing unreachable block (ram,0x00c48410) */
/* WARNING: Removing unreachable block (ram,0x00c48400) */

void FUN_00c483c0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c48420 size=26 instr=13 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00c48420(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    if (param_1 == 1) {
      return *(undefined1 *)(_DAT_00c4843c + 4);
    }
    if (param_1 == 2) {
      return *(undefined1 *)(_DAT_00c4843c + 5);
    }
    uVar1 = 2;
  }
  return uVar1;
}



//#### FUNC 00c48440 size=18 instr=8 vfp=0 callers=0

bool FUN_00c48440(void)

{
  int iVar1;
  
  iVar1 = FUN_00c48420();
  return iVar1 == 1 || iVar1 == 4;
}



//#### FUNC 00c48458 size=34 instr=14 vfp=0 callers=2

uint FUN_00c48458(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 % 5;
  if (uVar1 < 3) {
    param_1 = param_1 - uVar1;
  }
  else {
    param_1 = (param_1 + 5) - uVar1;
  }
  return param_1 & 0xff;
}



//#### FUNC 00c4847a size=86 instr=30 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4847a(void)

{
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 in_r3;
  undefined8 uVar5;
  
  uVar5 = func_0x000003f8();
  func_0x000004cc((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uRam00c484b4,uRam00c484b8,in_r3);
  uVar2 = func_0x000008f0();
  uVar3 = FUN_00c48458(uVar2);
  iVar1 = _DAT_00c484b0;
  if (uVar3 < 0x65) {
    *(char *)(_DAT_00c484b0 + 0x4c) = (char)uVar3;
  }
  else {
    *(undefined1 *)(_DAT_00c484b0 + 0x4c) = 100;
  }
  iVar4 = *(int *)(_DAT_00c4cf70 + 0x10);
  *(undefined1 *)(_DAT_00c4cf70 + 0x41) = *(undefined1 *)(iVar1 + 0x4c);
  if (iVar4 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c4cf68. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar4 + 0xc))(iVar4,0);
  return;
}



//#### FUNC 00c484bc size=48 instr=14 vfp=3 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c484bc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  undefined8 uVar3;
  
  uVar3 = func_0x000003f8(*(undefined1 *)(_DAT_00c484f8 + 0x4c));
  func_0x000004cc((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),uRam00c484f0,uRam00c484f4,param_1,
                  param_2,param_3);
  uVar1 = FUN_00c496cc();
  uVar2 = VectorFloatToUnsigned(uVar1,3);
  return uVar2 & 0xff;
}



//#### FUNC 00c484fc size=86 instr=30 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c484fc(void)

{
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 in_r3;
  undefined8 uVar5;
  
  uVar5 = func_0x000003f8();
  func_0x000004cc((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),uRam00c4853c,uRam00c48540,in_r3);
  uVar2 = func_0x000008f0();
  uVar3 = FUN_00c48458(uVar2);
  iVar1 = _DAT_00c48538;
  if (uVar3 < 0x65) {
    *(char *)(_DAT_00c48538 + 0x4d) = (char)uVar3;
  }
  else {
    *(undefined1 *)(_DAT_00c48538 + 0x4d) = 100;
  }
  iVar4 = *(int *)(_DAT_00c4cf4c + 0x14);
  *(undefined1 *)(_DAT_00c4cf4c + 0x42) = *(undefined1 *)(iVar1 + 0x4d);
  if (iVar4 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c4cf44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar4 + 0xc))(iVar4,2);
  return;
}



//#### FUNC 00c48544 size=48 instr=14 vfp=3 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c48544(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  undefined8 uVar3;
  
  uVar3 = func_0x000003f8(*(undefined1 *)(_DAT_00c48580 + 0x4d));
  func_0x000004cc((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),uRam00c48578,uRam00c4857c,param_1,
                  param_2,param_3);
  uVar1 = FUN_00c496cc();
  uVar2 = VectorFloatToUnsigned(uVar1,3);
  return uVar2 & 0xff;
}



//#### FUNC 00c485dc size=10 instr=4 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00c485dc(void)

{
  return *(uint *)(_DAT_00c485e8 + 4) & 0x3ff;
}



//#### FUNC 00c48608 size=12 instr=5 vfp=0 callers=0

uint FUN_00c48608(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return *(uint *)(iRam00c48648 + 0x2c);
  case 1:
    return *(uint *)(iRam00c48648 + 0x34);
  case 2:
    return *(uint *)(iRam00c48648 + 0x38);
  case 3:
    return *(uint *)(iRam00c48648 + 0x2c) & 2;
  case 4:
    return *(uint *)(iRam00c48648 + 0x2c) & 0x40000000;
  case 5:
    return *(uint *)(iRam00c48648 + 0x30);
  default:
    return 0;
  }
}



//#### FUNC 00c49550 size=122 instr=40 vfp=0 callers=1

uint FUN_00c49550(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  if (((int)(param_2 << 1) >> 0x15 == -1 || (int)(param_4 << 1) >> 0x15 == -1) &&
     ((((int)(param_2 << 1) >> 0x15 == -1 && (param_1 != 0 || (param_2 & 0xfffff) != 0)) ||
      (((int)(param_4 << 1) >> 0x15 == -1 && (param_3 != 0 || (param_4 & 0xfffff) != 0)))))) {
    return 1;
  }
  bVar2 = (param_2 & 0x7fffffff) == 0;
  bVar3 = param_1 == 0 && bVar2;
  if (param_1 == 0 && bVar2) {
    bVar3 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
  }
  if (!bVar3) {
    bVar3 = param_2 == param_4;
  }
  if (bVar3 && param_1 == param_3) {
    return 0;
  }
  uVar1 = param_2 ^ param_4;
  bVar2 = uVar1 == 0;
  if (-1 < (int)uVar1) {
    bVar2 = param_2 == param_4;
  }
  bVar3 = -1 < (int)uVar1 && param_4 <= param_2;
  if (bVar2) {
    bVar3 = param_3 <= param_1;
  }
  param_4 = (int)param_4 >> 0x1f;
  if (!bVar3) {
    param_4 = ~param_4;
  }
  return param_4 | 1;
}



//#### FUNC 00c495cc size=14 instr=7 vfp=0 callers=1

void FUN_00c495cc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_00c495dc(param_3,param_4,param_1,param_2);
  return;
}



//#### FUNC 00c495dc size=16 instr=6 vfp=0 callers=4

undefined4 FUN_00c495dc(undefined4 param_1)

{
  FUN_00c49550();
  return param_1;
}



//#### FUNC 00c495ec size=18 instr=6 vfp=0 callers=3

void FUN_00c495ec(void)

{
  code *UNRECOVERED_JUMPTABLE;
  char in_ZR;
  
  FUN_00c495dc();
                    /* WARNING: Could not recover jumptable at 0x00c495fa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(in_ZR != '\0');
  return;
}



//#### FUNC 00c49600 size=18 instr=6 vfp=0 callers=2

bool FUN_00c49600(void)

{
  char in_CY;
  
  FUN_00c495dc();
  return in_CY == '\0';
}



//#### FUNC 00c49614 size=18 instr=6 vfp=0 callers=1

void FUN_00c49614(void)

{
  code *UNRECOVERED_JUMPTABLE;
  undefined1 in_ZR;
  undefined1 in_CY;
  
  FUN_00c495dc();
                    /* WARNING: Could not recover jumptable at 0x00c49622. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(!(bool)in_CY || (bool)in_ZR);
  return;
}



//#### FUNC 00c4963c size=18 instr=6 vfp=0 callers=3

bool FUN_00c4963c(void)

{
  char in_CY;
  
  FUN_00c495cc();
  return in_CY == '\0';
}



//#### FUNC 00c49650 size=44 instr=14 vfp=0 callers=1

undefined4 FUN_00c49650(int param_1,uint param_2,int param_3,uint param_4)

{
  if ((((int)(param_2 << 1) >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) ||
     (((int)(param_4 << 1) >> 0x15 == -1 && (param_3 != 0 || (param_4 & 0xfffff) != 0)))) {
    return 1;
  }
  return 0;
}



//#### FUNC 00c4967c size=78 instr=25 vfp=0 callers=1

uint FUN_00c4967c(uint param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_2 * 2 + 0x200000;
  if (param_2 * 2 < 0xffe00000) {
    if (-1 < iVar2) {
      return 0;
    }
    uVar1 = iVar2 >> 0x15;
    uVar3 = -uVar1 - 0x3e1;
    if (uVar1 < 0xfffffc20 && uVar3 != 0) {
      uVar1 = (param_2 << 0xb | 0x80000000 | param_1 >> 0x15) >> (uVar3 & 0xff);
      if ((param_2 & 0x80000000) != 0) {
        uVar1 = -uVar1;
      }
      return uVar1;
    }
  }
  else if (param_1 != 0 || (param_2 & 0xfffff) != 0) {
    return 0;
  }
  param_2 = param_2 & 0x80000000;
  if (param_2 == 0) {
    param_2 = 0x7fffffff;
  }
  return param_2;
}



//#### FUNC 00c496cc size=158 instr=46 vfp=0 callers=8

uint FUN_00c496cc(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint in_r12;
  bool bVar4;
  bool bVar5;
  
  uVar2 = param_2 * 2;
  bVar5 = uVar2 < 0x70000000;
  uVar3 = uVar2 + 0x90000000;
  uVar1 = uVar3;
  if (!bVar5) {
    in_r12 = uVar2 + 0x8fe00000;
    uVar1 = in_r12;
  }
  bVar4 = uVar1 == 0;
  if (!bVar5 && uVar3 >= 0x200000) {
    bVar4 = in_r12 == 0x1fc00000;
  }
  if (((bVar5 || uVar3 < 0x200000) || 0x1fc00000 < in_r12) || bVar4) {
    if ((param_2 & 0x40000000) != 0) {
      if (((int)uVar2 >> 0x15 == -1) && (param_1 != 0 || (param_2 & 0xfffff) != 0)) {
        return 0x7fc00000;
      }
      return param_2 & 0x80000000 | 0x7f800000;
    }
    if ((int)uVar3 < -0x2e00000) {
      return param_2 & 0x80000000;
    }
    uVar2 = 0x18 - (uVar2 + 0x92e00000 >> 0x15);
    uVar1 = param_1 >> (uVar2 & 0xff);
    if (param_1 << (0x20 - uVar2 & 0xff) != 0) {
      uVar1 = uVar1 | 1;
    }
    uVar3 = param_2 & 0x1fffff | 0x100000;
    param_1 = uVar1 | uVar3 << (0x20 - uVar2 & 0xff);
    uVar3 = (uVar3 >> (uVar2 & 0xff)) << 1;
  }
  uVar1 = (param_2 & 0x80000000 | param_1 >> 0x1d) + uVar3 * 4 + (uint)(0x7fffffff < param_1 * 8);
  if (param_1 * 8 == 0x80000000) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



//#### FUNC 00c4981c size=8 instr=3 vfp=0 callers=0

bool FUN_00c4981c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = 1;
  uStack_18 = 3;
  uStack_10 = param_3;
  iVar1 = FUN_00c23a98(&uStack_18);
  if (-1 < iVar1) {
    FUN_00c1a2f4(&uStack_18,*DAT_00c126cc,3,1);
  }
  return -1 < iVar1;
}



//#### FUNC 00c49878 size=48 instr=21 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c49878(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c498b0;
  if (*(char *)(_DAT_00c498a8 + 3) == '\0') {
    *(undefined1 *)(_DAT_00c498ac + 0xe) = 0;
    FUN_00c2a200();
    if (*piVar1 != 0) {
      func_0x00068cca();
      *piVar1 = 0;
    }
    FUN_00c20466(1);
    if (*(char *)(_DAT_00c498b4 + 3) == '\x04') {
      *(undefined1 *)(_DAT_00c498b4 + 3) = 1;
    }
  }
  return;
}



//#### FUNC 00c498bc size=4 instr=1 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00c49878(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c498b0;
  if (*(char *)(_DAT_00c498a8 + 3) == '\0') {
    *(undefined1 *)(_DAT_00c498ac + 0xe) = 0;
    FUN_00c2a200();
    if (*piVar1 != 0) {
      func_0x00068cca();
      *piVar1 = 0;
    }
    FUN_00c20466(1);
    if (*(char *)(_DAT_00c498b4 + 3) == '\x04') {
      *(undefined1 *)(_DAT_00c498b4 + 3) = 1;
    }
  }
  return;
}



//#### FUNC 00c498f0 size=22 instr=9 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c498f0(void)

{
  int *piVar1;
  
  piVar1 = _DAT_00c49908;
  FUN_00c2a200();
  if (*piVar1 != 0) {
    func_0x00068cca();
    *piVar1 = 0;
  }
  return;
}



//#### FUNC 00c49910 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49910(void)

{
  return 0;
}



//#### FUNC 00c49914 size=2 instr=1 vfp=0 callers=0

void FUN_00c49914(void)

{
  return;
}



//#### FUNC 00c4991a size=2 instr=1 vfp=0 callers=0

void FUN_00c4991a(void)

{
  return;
}



//#### FUNC 00c4991c size=2 instr=1 vfp=0 callers=0

void FUN_00c4991c(void)

{
  return;
}



//#### FUNC 00c4991e size=2 instr=1 vfp=0 callers=0

void FUN_00c4991e(void)

{
  return;
}



//#### FUNC 00c49920 size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c49920(void)

{
  return 0;
}



//#### FUNC 00c49924 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49924(void)

{
  return 0;
}



//#### FUNC 00c49928 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49928(void)

{
  return 2;
}



//#### FUNC 00c4992c size=8 instr=3 vfp=0 callers=1

bool FUN_00c4992c(int param_1)

{
  return param_1 == 0;
}



//#### FUNC 00c49934 size=38 instr=15 vfp=0 callers=1

void FUN_00c49934(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = *(uint *)(param_1 + 8) & 0xff000000;
  if (uVar1 == 0x13000000) {
    uVar2 = DAT_00c4995c;
  }
  else {
    if (uVar1 != 0x17000000) {
      return;
    }
    uVar2 = DAT_00c49960;
  }
  *(undefined4 *)(param_1 + 0x28) = uVar2;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined2 *)(param_1 + 4) = 10;
  return;
}



//#### FUNC 00c49964 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49964(void)

{
  return 0;
}



//#### FUNC 00c49968 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49968(void)

{
  return 0;
}



//#### FUNC 00c4996c size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c4996c(void)

{
  return 0;
}



//#### FUNC 00c49970 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c49970(void)

{
  return 0;
}



//#### FUNC 00c499a8 size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c499a8(void)

{
  return 0;
}



//#### FUNC 00c499ac size=2 instr=1 vfp=0 callers=0

void FUN_00c499ac(void)

{
  return;
}



//#### FUNC 00c499ae size=2 instr=1 vfp=0 callers=0

void FUN_00c499ae(void)

{
  return;
}



//#### FUNC 00c499b0 size=2 instr=1 vfp=0 callers=1

void FUN_00c499b0(void)

{
  return;
}



//#### FUNC 00c499b2 size=2 instr=1 vfp=0 callers=1

void FUN_00c499b2(void)

{
  return;
}



//#### FUNC 00c499b4 size=2 instr=1 vfp=0 callers=0

void FUN_00c499b4(void)

{
  return;
}



//#### FUNC 00c499b6 size=2 instr=1 vfp=0 callers=0

void FUN_00c499b6(void)

{
  return;
}



//#### FUNC 00c499b8 size=2 instr=1 vfp=0 callers=0

void FUN_00c499b8(void)

{
  return;
}



//#### FUNC 00c499ba size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499ba(void)

{
  return 0;
}



//#### FUNC 00c499be size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499be(void)

{
  return 0;
}



//#### FUNC 00c499c2 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499c2(void)

{
  return 0;
}



//#### FUNC 00c499c6 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499c6(void)

{
  return 0;
}



//#### FUNC 00c499ca size=4 instr=2 vfp=0 callers=2

undefined4 FUN_00c499ca(void)

{
  return 0;
}



//#### FUNC 00c499ce size=2 instr=1 vfp=0 callers=0

void FUN_00c499ce(void)

{
  return;
}



//#### FUNC 00c499d2 size=2 instr=1 vfp=0 callers=1

void FUN_00c499d2(void)

{
  return;
}



//#### FUNC 00c499d4 size=2 instr=1 vfp=0 callers=1

void FUN_00c499d4(void)

{
  return;
}



//#### FUNC 00c499da size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c499da(void)

{
  return 0;
}



//#### FUNC 00c499de size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c499de(void)

{
  return 0;
}



//#### FUNC 00c499e6 size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499e6(void)

{
  return 0;
}



//#### FUNC 00c499ea size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c499ea(void)

{
  return 0;
}



//#### FUNC 00c499ee size=106 instr=42 vfp=0 callers=1

void FUN_00c499ee(void)

{
  undefined4 in_r3;
  
  FUN_00c3e3a4(1,0x2f);
  FUN_00c3e3a4(1,0x30);
  FUN_00c3e3a4(1,0x31);
  FUN_00c3e3a4(1,0x2c,7);
  FUN_00c3e3a4(1,0x2d,7);
  FUN_00c3e3a4(1,0x2e,7);
  FUN_00c3e3a4(1,3,0);
  FUN_00c3e3a4(1,4,0);
  FUN_00c3e3a4(1,9);
  FUN_00c3e3a4(1,0xb,7,in_r3);
  return;
}



//#### FUNC 00c49a58 size=140 instr=52 vfp=7 callers=2

void FUN_00c49a58(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  undefined4 extraout_r3_00;
  undefined4 uVar3;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  float fVar4;
  
  uVar1 = FUN_00c4d104();
  uVar3 = extraout_r3;
  if (param_1 == 0) {
    uVar2 = 0x100;
  }
  else if (param_1 == 100) {
    uVar2 = 0;
  }
  else {
    fVar4 = (float)FUN_00c230f2(param_1);
    uVar2 = (int)((fVar4 + DAT_00c49aa4 + DAT_00c49aa4) / 0.75) & 0x1ff;
    uVar1 = extraout_r2;
    uVar3 = extraout_r3_00;
  }
  switch(uVar1) {
  case 0:
  case 9:
    uVar1 = 0xe;
    goto LAB_00c4d0d2;
  case 2:
  case 4:
    goto switchD_00c4d0be_caseD_2;
  case 5:
  case 8:
  case 0xb:
    FUN_00c3e3a4(1,0xe,uVar2,uVar3,unaff_r4,unaff_lr);
  case 1:
  case 3:
  case 10:
    uVar1 = 0xf;
    goto LAB_00c4d0d2;
  case 6:
    uVar1 = 0xe;
    break;
  case 7:
    uVar1 = 0xf;
    break;
  default:
    return;
  }
  FUN_00c3e3a4(1,uVar1,uVar2,uVar3,unaff_r4,unaff_lr);
switchD_00c4d0be_caseD_2:
  uVar1 = 0x10;
LAB_00c4d0d2:
  FUN_00c3e3a4(1,uVar1,uVar2);
  return;
}



//#### FUNC 00c49aa8 size=2 instr=1 vfp=0 callers=2

void FUN_00c49aa8(void)

{
  return;
}



//#### FUNC 00c49aac size=90 instr=33 vfp=0 callers=1

void FUN_00c49aac(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  
  FUN_00c4a234();
  FUN_00c499ee();
  FUN_00c4d0b0(8);
  FUN_00c4d0b0(0);
  FUN_00c4d0b0(7);
  FUN_00c4d0b0(0xb);
  FUN_00c481b8(DAT_00c49b08,1);
  uVar1 = FUN_00c49924();
  uVar2 = FUN_00c49928();
  local_14 = 0xfe;
  local_10 = 1;
  local_c = 0x20;
  FUN_00c4d2bc(&local_14,DAT_00c49b0c,uVar2,DAT_00c49b10,uVar1);
  FUN_00c2699c();
  return;
}



//#### FUNC 00c49b14 size=20 instr=8 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c49b14(int param_1,int param_2)

{
  if ((param_1 == 3) && (param_2 == 0)) {
    *(undefined1 *)(_DAT_00c49b28 + 0x4f) = 0;
    return 0;
  }
  return param_1;
}



//#### FUNC 00c49b40 size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c49b40(void)

{
  return *(undefined4 *)(_DAT_00c49b48 + 0x50);
}



//#### FUNC 00c49b4c size=14 instr=6 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00c49b4c(void)

{
  return *(char *)(_DAT_00c49b5c + 0x4f) == '\x01';
}



//#### FUNC 00c49b60 size=14 instr=5 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c49b60(void)

{
  int iVar1;
  
  iVar1 = _DAT_00c49b70;
  *(undefined1 *)(_DAT_00c49b70 + 0x4f) = 0;
  *(undefined1 *)(iVar1 + 0x4f) = 0;
  return;
}



//#### FUNC 00c49b74 size=166 instr=65 vfp=0 callers=1

/* WARNING: Possible PIC construction at 0x00c49bec: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c49bf0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte * FUN_00c49b74(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 unaff_lr;
  int *piVar8;
  undefined4 uStack_18;
  
  puVar7 = &uStack_18;
  uVar6 = (uint)*param_1;
  uStack_18 = param_4;
  if ((uVar6 == 0) || (uVar6 - 3 < 3)) {
LAB_00c49b84:
    iVar2 = FUN_00c4cf20();
  }
  else {
    if (1 < uVar6 - 1) {
      if (((*param_1 & 0xfe) == 0) || ((param_1[1] & 0xfe) == 0)) {
        return param_1;
      }
      bVar1 = param_1[2];
      if (bVar1 != 0) {
        if (bVar1 != 1) {
          if (bVar1 != 2) {
            return param_1;
          }
          iVar2 = FUN_00c4cf14();
          puVar5 = _DAT_00c49c00;
          puVar3 = _DAT_00c49c00 + 1;
          *_DAT_00c49c00 = param_2;
          func_0x00068bc0(puVar3,param_1,param_2);
          unaff_lr = 0xc49bf1;
          goto SUB_00c4ce78;
        }
        goto LAB_00c49b84;
      }
    }
    iVar2 = FUN_00c4cf14();
  }
  puVar5 = _DAT_00c49c00;
  puVar7 = _DAT_00c49c00 + 1;
  *_DAT_00c49c00 = param_2;
  func_0x00068bc0(puVar7,param_1,param_2);
  puVar7 = (undefined4 *)register0x00000054;
SUB_00c4ce78:
  puVar7[-1] = unaff_lr;
  puVar7[-2] = puVar5;
  puVar7[-3] = 4;
  piVar8 = puVar7 + -4;
  *piVar8 = iVar2;
  *piVar8 = 4;
  puVar7[-3] = puVar5;
  if (iVar2 == 0) {
    pbVar4 = (byte *)0xffffffff;
  }
  else {
    func_0x0080a2ca(iVar2,piVar8);
    pbVar4 = (byte *)0x0;
  }
  return pbVar4;
}



//#### FUNC 00c49c04 size=58 instr=21 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c49c26: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c49c2a) */
/* WARNING: Removing unreachable block (ram,0x00c49c30) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c49c04(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c49c58 size=12 instr=5 vfp=0 callers=2

void FUN_00c49c58(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = DAT_00c49c64;
  *param_2 = 0x9800;
  return;
}



//#### FUNC 00c49c68 size=12 instr=5 vfp=0 callers=1

void FUN_00c49c68(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = DAT_00c49c74;
  *param_2 = 0x800;
  return;
}



//#### FUNC 00c49c78 size=12 instr=5 vfp=0 callers=1

void FUN_00c49c78(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = DAT_00c49c84;
  *param_2 = 0x400;
  return;
}



//#### FUNC 00c49c88 size=2 instr=1 vfp=0 callers=0

void FUN_00c49c88(void)

{
  return;
}



//#### FUNC 00c49c8a size=4 instr=2 vfp=0 callers=2

undefined4 FUN_00c49c8a(void)

{
  return 2;
}



//#### FUNC 00c49c8e size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c49c8e(void)

{
  return 0;
}



//#### FUNC 00c49c92 size=4 instr=2 vfp=0 callers=0

undefined4 FUN_00c49c92(void)

{
  return 2;
}



//#### FUNC 00c49c96 size=2 instr=1 vfp=0 callers=0

void FUN_00c49c96(void)

{
  return;
}



//#### FUNC 00c49f1c size=136 instr=56 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c49f1c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar6;
  undefined4 *puVar5;
  int iStack_c;
  
  piVar1 = _DAT_00c49fa4;
  iVar4 = 0x3f;
  iStack_c = param_4;
  while( true ) {
    *piVar1 = iVar4;
    if ((*piVar1 < 0) ||
       (func_0x00804030(&iStack_c,*piVar1 * 0x40 + 0x7203c,4,iVar4,param_1,param_2,param_3),
       iStack_c != -1)) break;
    iVar4 = *piVar1 + -1;
  }
  if (iStack_c == _DAT_00c49fa8) {
    func_0x00804030(_DAT_00c49fac,(*piVar1 + 0x1c80) * 0x40,0x30,_DAT_00c49fa8,param_1,param_2,
                    param_3);
  }
  else {
    iStack_c = _DAT_00c49fa8;
    puVar2 = _DAT_00c49fb0 + 0xc;
    puVar3 = _DAT_00c49fac;
    puVar5 = _DAT_00c49fb0;
    do {
      puVar6 = puVar5 + 1;
      *puVar3 = *puVar5;
      puVar3 = puVar3 + 1;
      puVar5 = puVar6;
    } while (puVar6 != puVar2);
    func_0x008040da(0x72000,1);
    func_0x00804092(_DAT_00c49fac,0x72000,0x30,0,1);
    func_0x00804092(&iStack_c,_DAT_00c49fb4,4,0,1);
  }
  return;
}



//#### FUNC 00c49fbc size=200 instr=82 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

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
  
  func_0x00068c24(_DAT_00c4a008,0xff,0x14,in_r3,in_r3);
  func_0x00068912(_DAT_00c4a00c);
  func_0x00068912(_DAT_00c4a010);
  func_0x00068912(_DAT_00c4a014);
  func_0x00068912(_DAT_00c4a018);
  func_0x00068912(_DAT_00c4a01c);
  func_0x00068912(_DAT_00c4a020);
  func_0x00000e94(0x1a);
  uVar4 = func_0x00068bc0(_DAT_00c4a024,_DAT_00c4a028,0x48);
  uVar3 = _DAT_00c3c0d4;
  puVar2 = _DAT_00c3c0d0;
  *_DAT_00c3c0d0 = _DAT_00c3c0cc;
  puVar2[1] = uVar3;
  puVar2[3] = 0;
  func_0x00068bc0(puVar2 + 4,uVar4,0x48);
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



//#### FUNC 00c4a02c size=92 instr=32 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4a02c(int param_1)

{
  undefined4 uVar1;
  undefined2 uVar2;
  
  *_DAT_00c4a088 = 0xff;
  uVar2 = 0;
  *_DAT_00c4a08c = 0;
  uVar1 = _DAT_00c4a094;
  if (param_1 == 0) {
    uVar2 = 400;
  }
  *_DAT_00c4a090 = uVar2;
  func_0x00068912(uVar1);
  func_0x00068912(_DAT_00c4a098);
  func_0x00068912(_DAT_00c4a09c);
  func_0x00068912(0x2080);
  func_0x00068912(_DAT_00c4a0a0);
  func_0x00068912(_DAT_00c4a0a4);
  func_0x00068912(_DAT_00c4a0a8);
  func_0x00068912(_DAT_00c4a0ac);
  func_0x008042b0(0x2000,0);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a0b0 size=50 instr=18 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c4a0c6: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4a0ca) */
/* WARNING: Removing unreachable block (ram,0x00c3e3a4) */
/* WARNING: Removing unreachable block (ram,0x00c3e3b6) */
/* WARNING: Removing unreachable block (ram,0x00c3e3ba) */
/* WARNING: Removing unreachable block (ram,0x00c3e3ca) */
/* WARNING: Removing unreachable block (ram,0x00c3e3be) */
/* WARNING: Removing unreachable block (ram,0x00c3e3c6) */

void FUN_00c4a0b0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a128 size=210 instr=77 vfp=0 callers=2

void FUN_00c4a128(ushort *param_1)

{
  ushort uVar1;
  uint *puVar2;
  uint uVar3;
  
  func_0x00000ea0(7);
  func_0x00000e94(7);
  func_0x0000104c(0x25);
  func_0x0000f212(500);
  puVar2 = DAT_00c4a1fc;
  uVar1 = *param_1;
  if ((char)param_1[2] == '\x01') {
    uVar3 = 0x100;
  }
  else {
    uVar3 = 0;
  }
  if (uVar1 == 16000) {
    uVar3 = uVar3 | 0x30;
    goto LAB_00c4a172;
  }
  if (uVar1 < 0x3e81) {
    if (uVar1 == 0x2b11) {
      uVar3 = uVar3 | 0x10;
      goto LAB_00c4a172;
    }
    if (uVar1 == 12000) {
      uVar3 = uVar3 | 0x20;
      goto LAB_00c4a172;
    }
    if (uVar1 == 8000) goto LAB_00c4a172;
  }
  else {
    if (uVar1 == 24000) {
      uVar3 = uVar3 | 0x50;
      goto LAB_00c4a172;
    }
    if (uVar1 < 0x5dc1) {
      if (uVar1 == 0x5622) {
        uVar3 = uVar3 | 0x40;
        goto LAB_00c4a172;
      }
    }
    else {
      if (uVar1 == 32000) {
        uVar3 = uVar3 | 0x60;
        goto LAB_00c4a172;
      }
      if (uVar1 == 0xac44) {
        uVar3 = uVar3 | 0x70;
        goto LAB_00c4a172;
      }
    }
  }
  uVar3 = uVar3 | 0x80;
LAB_00c4a172:
  if (*(char *)((int)param_1 + 5) == '\x02') {
    uVar3 = uVar3 | 8;
  }
  if ((char)param_1[3] == '\0') {
    uVar3 = uVar3 | 4;
  }
  else if ((char)param_1[3] == '\x01') {
    uVar3 = uVar3 | 2;
  }
  *DAT_00c4a1fc = uVar3 | 1;
  puVar2[1] = puVar2[1] | 8;
  puVar2[2] = puVar2[2] | 8;
  return;
}



//#### FUNC 00c4a200 size=32 instr=12 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4a200(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00c4a220;
  DAT_00c4a220[1] = DAT_00c4a220[1] & 0xfffffff7;
  puVar1[2] = puVar1[2] & 0xfffffff7;
  *puVar1 = *puVar1 & 0xfffffffe;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a224 size=4 instr=2 vfp=0 callers=2

undefined4 FUN_00c4a224(void)

{
  return DAT_00c4a228;
}



//#### FUNC 00c4a22c size=4 instr=2 vfp=0 callers=1

undefined4 FUN_00c4a22c(void)

{
  return DAT_00c4a230;
}



//#### FUNC 00c4a234 size=114 instr=44 vfp=0 callers=1

void FUN_00c4a234(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = DAT_00c4a2a8;
  if (*DAT_00c4a2a8 == 0) {
    iVar3 = func_0x000094f4(1);
    *piVar1 = iVar3;
  }
  iVar3 = DAT_00c4a2b0;
  puVar2 = DAT_00c4a2ac;
  *DAT_00c4a2ac = 0;
  *(undefined1 *)(puVar2 + 1) = 0;
  *(undefined4 *)(iVar3 + 4) = DAT_00c4a2b4;
  *(undefined4 *)(iVar3 + 0x14) = 2;
  *(undefined4 *)(iVar3 + 0x3c) = 0;
  *(undefined4 *)(iVar3 + 0x40) = 0;
  *(undefined4 *)(iVar3 + 0x44) = 0;
  *(undefined4 *)(iVar3 + 0x48) = 0;
  *(undefined4 *)(iVar3 + 0x28) = 0;
  func_0x00068bc0(iVar3 + 0x4c,iVar3);
  *(undefined4 *)(iVar3 + 0x50) = DAT_00c4a2b8;
  func_0x00068bc0(iVar3 + 0x98,iVar3,0x4c);
  *(undefined4 *)(iVar3 + 0x9c) = DAT_00c4a2bc;
  func_0x00068bc0(iVar3 + 0xe4,iVar3,0x4c);
  *(undefined4 *)(iVar3 + 0xe8) = DAT_00c4a2c0;
  func_0x00068bc0(iVar3 + 0x130,iVar3,0x4c);
  *(undefined4 *)(iVar3 + 0x134) = DAT_00c4a2c4;
  return;
}



//#### FUNC 00c4a2c8 size=56 instr=24 vfp=0 callers=4

int FUN_00c4a2c8(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = DAT_00c4a300;
  func_0x00009a94(*DAT_00c4a300,0xffffffff);
  iVar3 = DAT_00c4a308;
  iVar2 = 0;
  do {
    if (*(char *)(iVar2 + DAT_00c4a304) == '\0') {
      *(undefined1 *)(DAT_00c4a304 + iVar2) = 1;
      iVar3 = iVar2 * 0x4c + iVar3;
      goto LAB_00c4a2ec;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 5);
  iVar3 = 0;
LAB_00c4a2ec:
  func_0x00009a54(*puVar1);
  return iVar3;
}



//#### FUNC 00c4a30c size=94 instr=38 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4a30c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  func_0x00009a94(*DAT_00c4a36c,0xffffffff,param_3,param_4,param_4);
  func_0x0000f07c(param_1);
  if (param_1 == DAT_00c4a370) {
    iVar1 = 0;
  }
  else if (param_1 == DAT_00c4a370 + 0x4c) {
    iVar1 = 1;
  }
  else if (param_1 == DAT_00c4a370 + 0x98) {
    iVar1 = 2;
  }
  else if (param_1 == DAT_00c4a370 + 0xe4) {
    iVar1 = 3;
  }
  else {
    if (param_1 != DAT_00c4a370 + 0x130) {
      halt_baddata();
    }
    iVar1 = 4;
  }
  *(undefined1 *)(DAT_00c4a374 + iVar1) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a378 size=192 instr=82 vfp=0 callers=4

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4a378(int param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  switch(*param_2) {
  case 0:
    uVar2 = DAT_00c4a470;
    break;
  case 1:
    uVar2 = DAT_00c4a444;
    break;
  case 2:
    uVar2 = DAT_00c4a450;
    break;
  case 3:
    uVar2 = DAT_00c4a454;
    break;
  case 4:
    uVar2 = 0x5220;
    break;
  case 5:
    uVar2 = 0x6220;
    break;
  case 6:
    uVar2 = DAT_00c4a458;
    break;
  case 7:
    uVar2 = DAT_00c4a45c;
    break;
  case 8:
    uVar2 = DAT_00c4a460;
    break;
  case 9:
    uVar2 = DAT_00c4a464;
    break;
  case 10:
    uVar2 = DAT_00c4a468;
    break;
  case 0xb:
    uVar2 = DAT_00c4a46c;
    break;
  default:
    goto switchD_00c4a384_default;
  }
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  *(uint *)(param_1 + 0x1c) =
       ((byte)param_2[3] - 1) * 0x1000000 & 0xf000000 | ((byte)param_2[2] - 1) * 0x10000000;
  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_2 + 4);
  if (param_1 == DAT_00c4a448) {
    uVar1 = 0x20;
    uVar2 = DAT_00c4a474;
  }
  else if (param_1 == DAT_00c4a448 + 0x4c) {
    uVar1 = 0x21;
    uVar2 = DAT_00c4a478;
  }
  else if (param_1 == DAT_00c4a448 + 0x98) {
    uVar1 = 0x22;
    uVar2 = DAT_00c4a47c;
  }
  else if (param_1 == DAT_00c4a448 + 0xe4) {
    uVar1 = 0x23;
    uVar2 = DAT_00c4a480;
  }
  else {
    if (param_1 != DAT_00c4a448 + 0x130) {
switchD_00c4a384_default:
      return;
    }
    uVar1 = 0x2e;
    uVar2 = DAT_00c4a44c;
  }
  func_0x00000d84(uVar1,uVar2);
  func_0x0080625c(uVar1);
  func_0x00806338(uVar1,param_2[1]);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a484 size=76 instr=31 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4a484(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == DAT_00c4a4d0) {
    uVar1 = 0x20;
  }
  else if (param_1 == DAT_00c4a4d0 + 0x4c) {
    uVar1 = 0x21;
  }
  else if (param_1 == DAT_00c4a4d0 + 0x98) {
    uVar1 = 0x22;
  }
  else if (param_1 == DAT_00c4a4d0 + 0xe4) {
    uVar1 = 0x23;
  }
  else {
    if (param_1 != DAT_00c4a4d0 + 0x130) {
      return;
    }
    uVar1 = 0x2e;
  }
  func_0x00806294(uVar1);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4a4d4 size=96 instr=33 vfp=0 callers=1

undefined4 FUN_00c4a4d4(void)

{
  func_0x000011a0(0x11);
  func_0x000011a0(0x12);
  func_0x000011a0(0x13);
  func_0x000011a0(0x14);
  func_0x000011a0(0x16);
  func_0x000011a0(0x17);
  func_0x000011a0(0x18);
  func_0x000011a0(0x19);
  func_0x000011a0(0x1a);
  func_0x000011a0(0x1b);
  func_0x000011a0(0x1c);
  func_0x000011a0(0x1d);
  func_0x000011a0(0x1e);
  func_0x000011a0(0x1f);
  func_0x000011a0(0x20);
  return 0;
}



//#### FUNC 00c4a5c8 size=472 instr=197 vfp=0 callers=1

undefined4 FUN_00c4a5c8(undefined4 param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = DAT_00c4a834;
  switch(param_1) {
  case 2:
    uVar2 = (*DAT_00c4a830 & 0x3fffffff) >> 0x1c;
    break;
  case 3:
    uVar2 = (DAT_00c4a830[2] & 0x3fffff) >> 0x13;
    break;
  case 4:
    uVar2 = (DAT_00c4a830[2] & 0xffff) >> 0xd;
    break;
  case 5:
    uVar3 = DAT_00c4a830[2] & 0x1c000000;
    goto LAB_00c4a752;
  case 6:
    uVar2 = (DAT_00c4a830[7] & 0x3ff) >> 9;
    break;
  case 7:
    uVar2 = (DAT_00c4a830[7] & 0x1ff) >> 8;
    break;
  case 8:
    uVar2 = DAT_00c4a830[7];
    goto LAB_00c4a684;
  case 9:
    uVar3 = DAT_00c4a830[7];
    goto LAB_00c4a698;
  case 10:
    uVar2 = (DAT_00c4a830[7] & 0xf) >> 1;
    break;
  case 0xb:
    uVar2 = (DAT_00c4a830[7] & 0xff) >> 5;
    break;
  case 0xc:
    if ((DAT_00c4a830[7] & 0x100) == 0) {
      uVar3 = 0;
    }
    uVar2 = (DAT_00c4a830[7] & 0xf) >> 1;
    goto LAB_00c4a7c8;
  case 0xd:
    if ((DAT_00c4a830[7] & 0x200) == 0) {
      uVar3 = 0;
    }
    uVar2 = (DAT_00c4a830[7] & 0xff) >> 5;
LAB_00c4a7c8:
    uVar2 = uVar2 | uVar3;
    break;
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
    switch(param_1) {
    case 0xf:
      iVar1 = DAT_00c4a818;
      break;
    case 0x10:
      iVar1 = DAT_00c4a81c;
      break;
    case 0x11:
      iVar1 = DAT_00c4a820;
      break;
    case 0x12:
      iVar1 = DAT_00c4a824;
      break;
    default:
      iVar1 = DAT_00c4a814;
    }
    uVar2 = *(uint *)(iVar1 + 8);
    goto LAB_00c4a654;
  case 0x13:
    uVar2 = (*(uint *)(DAT_00c4a828 + 0x14) & 0x7fffff) >> 0x14;
    break;
  case 0x14:
    uVar2 = (*(uint *)(DAT_00c4a828 + 0x14) & 0x7f) >> 4;
    break;
  case 0x15:
    uVar2 = (*(uint *)(DAT_00c4a828 + 0x14) & 0x7ffff) >> 0x10;
    break;
  case 0x16:
    uVar2 = *(uint *)(DAT_00c4a828 + 0x14) & 7;
    break;
  case 0x17:
    uVar2 = *(uint *)(DAT_00c4a828 + 0x18);
LAB_00c4a654:
    uVar2 = uVar2 & 0x1ff;
    break;
  case 0x18:
    uVar2 = (DAT_00c4a830[1] & 0xffff) >> 0xf;
    break;
  case 0x19:
    uVar2 = (DAT_00c4a830[1] & 0xfffff) >> 0x13;
    break;
  case 0x1a:
    uVar2 = (DAT_00c4a830[1] & 0xffffff) >> 0x17;
    break;
  case 0x1b:
    iVar1 = DAT_00c4a814;
    goto LAB_00c4a732;
  case 0x1c:
    iVar1 = DAT_00c4a818;
    goto LAB_00c4a732;
  case 0x1d:
    iVar1 = DAT_00c4a81c;
    goto LAB_00c4a732;
  case 0x1e:
    iVar1 = DAT_00c4a820;
    goto LAB_00c4a732;
  case 0x1f:
    iVar1 = DAT_00c4a824;
LAB_00c4a732:
    uVar2 = (*(uint *)(iVar1 + 4) & 0x1ffff) >> 0x10;
    break;
  case 0x20:
    uVar3 = *(uint *)(DAT_00c4a828 + 0x10) & 0x10001000;
LAB_00c4a752:
    uVar2 = (uint)(uVar3 != 0);
    break;
  default:
    return 1;
  case 0x27:
    uVar2 = (uint)*(byte *)(DAT_00c4a82c + 0x12);
    break;
  case 0x28:
    uVar2 = (uint)*(byte *)(DAT_00c4a82c + 0x13);
    break;
  case 0x29:
    uVar2 = *DAT_00c4a830;
    goto LAB_00c4a684;
  case 0x2a:
    uVar2 = (*DAT_00c4a830 & 7) >> 2;
    break;
  case 0x2b:
    uVar3 = *DAT_00c4a830;
LAB_00c4a698:
    uVar2 = (uVar3 & 0x1f) >> 4;
    break;
  case 0x2c:
    uVar2 = (*DAT_00c4a830 & 0x3ff) >> 6;
    break;
  case 0x2d:
    uVar2 = (*DAT_00c4a830 & 0x3fff) >> 10;
    break;
  case 0x2e:
    uVar2 = (*DAT_00c4a830 & 0x3ffff) >> 0xe;
    break;
  case 0x2f:
    uVar3 = *DAT_00c4a830;
    goto LAB_00c4a6c0;
  case 0x30:
    uVar2 = (*DAT_00c4a830 & 0xf) >> 3;
    break;
  case 0x31:
    uVar3 = *DAT_00c4a830;
    goto LAB_00c4a6d4;
  case 0x32:
    uVar2 = DAT_00c4a830[1];
LAB_00c4a684:
    uVar2 = uVar2 & 1;
    break;
  case 0x33:
    uVar3 = DAT_00c4a830[1];
LAB_00c4a6d4:
    uVar2 = (uVar3 & 0x3f) >> 5;
    break;
  case 0x34:
    uVar3 = DAT_00c4a830[1] ^ 2;
LAB_00c4a6c0:
    uVar2 = (uVar3 & 3) >> 1;
    break;
  case 0x35:
    uVar3 = DAT_00c4a830[1] ^ 0x40;
    goto LAB_00c4a6f8;
  case 0x36:
    uVar2 = (DAT_00c4a830[1] & 0x1f) >> 2;
    break;
  case 0x37:
    uVar2 = (DAT_00c4a830[1] & 0x3ff) >> 7;
    break;
  case 0x38:
    uVar3 = DAT_00c4a830[6];
LAB_00c4a6f8:
    uVar2 = (uVar3 & 0x7f) >> 6;
  }
  *param_2 = uVar2;
  return 0;
}



//#### FUNC 00c4a838 size=1012 instr=402 vfp=0 callers=3

byte * FUN_00c4a838(int param_1,byte *param_2)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  byte bVar5;
  uint *puVar6;
  uint uVar7;
  
  puVar3 = DAT_00c4ace0;
  puVar6 = DAT_00c4ab5c;
  iVar4 = DAT_00c4ab58;
  switch(param_1) {
  case 1:
    DAT_00c4ab5c[8] =
         (uint)param_2[2] << 2 | (uint)param_2[1] << 4 | (uint)*param_2 |
         DAT_00c4ab5c[8] & 0xffffff02;
    break;
  case 2:
    uVar1 = *DAT_00c4ace0 & 0xcfffffff | (int)param_2 << 0x1c;
    puVar6 = DAT_00c4ace0;
    goto LAB_00c4a98c;
  case 3:
    *(char *)(DAT_00c4ace4 + 0x14) = (char)((uint)param_2 & 7);
    uVar1 = puVar3[2] & 0xffc7ffff | ((uint)param_2 & 7) << 0x13;
    goto LAB_00c4a8d6;
  case 4:
    *(char *)(DAT_00c4ace4 + 0x15) = (char)((uint)param_2 & 7);
    uVar1 = puVar3[2] & 0xffff1fff | ((uint)param_2 & 7) << 0xd;
    goto LAB_00c4a8d6;
  case 5:
    if (param_2 == (byte *)0x0) {
      DAT_00c4ace0[2] = DAT_00c4ace0[2] & 0xe3ffffff;
      return (byte *)0x0;
    }
    DAT_00c4ace0[2] = DAT_00c4ace0[2] | 0x1c000000;
    break;
  case 6:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ace0[7] & 0xfffffdff;
LAB_00c4abd8:
      DAT_00c4ace0[7] = uVar1;
      return param_2;
    }
    uVar1 = DAT_00c4ace0[7] | 0x200;
    goto LAB_00c4abd0;
  case 7:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ace0[7] & 0xfffffeff;
      goto LAB_00c4abd8;
    }
    uVar1 = DAT_00c4ace0[7] | 0x100;
    goto LAB_00c4abd0;
  case 8:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ace0[7] & 0xfffffffe;
      goto LAB_00c4abd8;
    }
    uVar1 = DAT_00c4ace0[7] | 1;
    goto LAB_00c4abd0;
  case 9:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ace0[7] & 0xffffffef;
      goto LAB_00c4abd8;
    }
    uVar1 = DAT_00c4ace0[7] | 0x10;
LAB_00c4abd0:
    DAT_00c4ace0[7] = uVar1;
    break;
  case 10:
    uVar2 = DAT_00c4ace0[7] & 0xfffffff1;
    uVar1 = ((uint)param_2 & 7) << 1;
    goto LAB_00c4ac20;
  case 0xb:
    uVar2 = DAT_00c4ace0[7] & 0xffffff1f;
    uVar1 = ((uint)param_2 & 7) << 5;
LAB_00c4ac20:
    DAT_00c4ace0[7] = uVar1 | uVar2;
    break;
  case 0xc:
    uVar1 = ((uint)param_2 & 7) << 1;
    if (((uint)param_2 & 0xffff0000) == 0) {
      uVar1 = uVar1 | DAT_00c4ace0[7] & 0xfffffef1;
    }
    else {
      uVar1 = uVar1 | DAT_00c4ace0[7] & 0xfffffff1 | 0x100;
    }
    goto LAB_00c4ac4e;
  case 0xd:
    uVar1 = ((uint)param_2 & 7) << 5;
    if (((uint)param_2 & 0xffff0000) == 0) {
      uVar1 = uVar1 | DAT_00c4ace0[7] & 0xfffffd1f;
    }
    else {
      uVar1 = uVar1 | DAT_00c4ace0[7] & 0xffffff1f | 0x200;
    }
LAB_00c4ac4e:
    DAT_00c4ace0[7] = uVar1;
    break;
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
    switch(param_1) {
    case 0xf:
      puVar3 = DAT_00c4ab44;
      break;
    case 0x10:
      puVar3 = DAT_00c4ab48;
      break;
    case 0x11:
      puVar3 = DAT_00c4ab4c;
      break;
    case 0x12:
      puVar3 = DAT_00c4ab50;
      break;
    default:
      puVar3 = DAT_00c4ab40;
    }
    uVar1 = (uint)param_2 | puVar3[2] & DAT_00c4ab3c | 0x80000000;
LAB_00c4a8d6:
    puVar3[2] = uVar1;
    break;
  case 0x13:
    uVar1 = *(uint *)(DAT_00c4ace8 + 0x14) & 0xff8fffff | (int)param_2 << 0x14;
    goto LAB_00c4ac84;
  case 0x14:
    uVar1 = *(uint *)(DAT_00c4ace8 + 0x14) & 0xffffff8f | (int)param_2 << 4;
    goto LAB_00c4ac84;
  case 0x15:
    uVar1 = *(uint *)(DAT_00c4ace8 + 0x14) & 0xfff8ffff | (int)param_2 << 0x10;
    goto LAB_00c4ac84;
  case 0x16:
    uVar1 = (uint)param_2 | *(uint *)(DAT_00c4ace8 + 0x14) & 0xfffffff8;
LAB_00c4ac84:
    *(uint *)(DAT_00c4ace8 + 0x14) = uVar1;
    break;
  case 0x17:
    *(uint *)(DAT_00c4ab54 + 0x18) =
         (uint)param_2 | *(uint *)(DAT_00c4ab54 + 0x18) & 0xfffffe00 | 0x80000000;
    break;
  case 0x18:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ab5c[1] & 0xffff7fff;
      goto LAB_00c4aaa2;
    }
    uVar1 = DAT_00c4ab5c[1] | 0x8000;
    goto LAB_00c4aa9a;
  case 0x19:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ab5c[1] & 0xfff7ffff;
      goto LAB_00c4aaa2;
    }
    uVar1 = DAT_00c4ab5c[1] | 0x80000;
    goto LAB_00c4aa9a;
  case 0x1a:
    if (param_2 == (byte *)0x0) {
      uVar1 = DAT_00c4ab5c[1] & 0xff7fffff;
      goto LAB_00c4aaa2;
    }
    uVar1 = DAT_00c4ab5c[1] | 0x800000;
    goto LAB_00c4aa9a;
  case 0x1b:
    puVar6 = DAT_00c4ab40;
    goto LAB_00c4aacc;
  case 0x1c:
    puVar6 = DAT_00c4ab44;
    goto LAB_00c4aacc;
  case 0x1d:
    puVar6 = DAT_00c4ab48;
    goto LAB_00c4aacc;
  case 0x1e:
    puVar6 = DAT_00c4ab4c;
    goto LAB_00c4aacc;
  case 0x1f:
    puVar6 = DAT_00c4ab50;
LAB_00c4aacc:
    if (param_2 == (byte *)0x0) {
      uVar1 = puVar6[1] & 0xfffeffff;
LAB_00c4aaa2:
      puVar6[1] = uVar1;
      return param_2;
    }
    uVar1 = puVar6[1] | 0x10000;
LAB_00c4aa9a:
    puVar6[1] = uVar1;
    break;
  case 0x20:
    if (param_2 == (byte *)0x0) {
      *(uint *)(DAT_00c4ab54 + 0x10) = *(uint *)(DAT_00c4ab54 + 0x10) & 0xefffefff;
      return (byte *)0x0;
    }
    uVar1 = *(uint *)(DAT_00c4ab54 + 0x10) | 0x10001000;
    goto LAB_00c4aaf6;
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
    uVar7 = (uint)*param_2;
    uVar2 = (uint)*(ushort *)(param_2 + 2);
    uVar1 = (uint)param_2[1];
    if (param_1 != 0x26) {
      switch(param_1) {
      case 0x22:
        iVar4 = DAT_00c4acd0;
        break;
      case 0x23:
        iVar4 = DAT_00c4acd4;
        break;
      case 0x24:
        iVar4 = DAT_00c4acd8;
        break;
      case 0x25:
        iVar4 = DAT_00c4acdc;
        break;
      default:
        iVar4 = DAT_00c4accc;
      }
      *(uint *)(iVar4 + 4) = uVar2 << 8 | uVar7 << 0x10 | uVar1;
      return (byte *)0x0;
    }
    uVar1 = uVar2 << 0x14 | uVar7 << 0x1c | uVar1 | uVar1 << 0x10 | uVar7 << 0xc | uVar2 << 4;
LAB_00c4aaf6:
    *(uint *)(DAT_00c4ab54 + 0x10) = uVar1;
    break;
  case 0x27:
    *(char *)(DAT_00c4ab58 + 0x12) = (char)param_2;
    break;
  case 0x28:
    *(char *)(DAT_00c4ab58 + 0x13) = (char)param_2;
    break;
  case 0x29:
    *DAT_00c4ab5c = (uint)param_2 & 1 | *DAT_00c4ab5c & 0xfffffffe;
    if (param_2 == (byte *)0x0) {
      bVar5 = *(byte *)(iVar4 + 0x10) & 0xfe;
LAB_00c4a930:
      *(byte *)(iVar4 + 0x10) = bVar5;
      return param_2;
    }
    bVar5 = *(byte *)(iVar4 + 0x10) | 1;
    goto LAB_00c4a928;
  case 0x2a:
    *DAT_00c4ab5c = ((uint)param_2 & 1) << 2 | *DAT_00c4ab5c & 0xfffffffb;
    if (param_2 == (byte *)0x0) {
      bVar5 = *(byte *)(iVar4 + 0x10) & 0xfd;
      goto LAB_00c4a930;
    }
    bVar5 = *(byte *)(iVar4 + 0x10) | 2;
    goto LAB_00c4a928;
  case 0x2b:
    *DAT_00c4ab5c = ((uint)param_2 & 1) << 4 | *DAT_00c4ab5c & 0xffffffef;
    if (param_2 == (byte *)0x0) {
      bVar5 = *(byte *)(iVar4 + 0x10) & 0xfb;
      goto LAB_00c4a930;
    }
    bVar5 = *(byte *)(iVar4 + 0x10) | 4;
LAB_00c4a928:
    *(byte *)(iVar4 + 0x10) = bVar5;
    break;
  case 0x2c:
    uVar2 = *DAT_00c4ab5c & 0xfffffc3f;
    uVar1 = ((uint)param_2 & 0xf) << 6;
    goto LAB_00c4a98a;
  case 0x2d:
    uVar2 = *DAT_00c4ab5c & 0xffffc3ff;
    uVar1 = ((uint)param_2 & 0xf) << 10;
    goto LAB_00c4a98a;
  case 0x2e:
    uVar2 = *DAT_00c4ab5c & 0xfffc3fff;
    uVar1 = ((uint)param_2 & 0xf) << 0xe;
    goto LAB_00c4a98a;
  case 0x2f:
    uVar2 = *DAT_00c4ab5c & 0xfffffffd;
    uVar1 = ((uint)param_2 & 1) << 1;
    goto LAB_00c4a98a;
  case 0x30:
    uVar2 = *DAT_00c4ab5c & 0xfffffff7;
    uVar1 = ((uint)param_2 & 1) << 3;
    goto LAB_00c4a98a;
  case 0x31:
    uVar2 = *DAT_00c4ab5c & 0xffffffdf;
    uVar1 = ((uint)param_2 & 1) << 5;
LAB_00c4a98a:
    uVar1 = uVar1 | uVar2;
    puVar6 = DAT_00c4ab5c;
LAB_00c4a98c:
    *puVar6 = uVar1;
    break;
  case 0x32:
    uVar1 = DAT_00c4ab5c[1];
    if (param_2 == (byte *)0x0) {
      *(byte *)(DAT_00c4ab58 + 0x11) = *(byte *)(DAT_00c4ab58 + 0x11) & 0xfe;
      uVar1 = uVar1 & 0xfffffffe;
    }
    else {
      *(byte *)(DAT_00c4ab58 + 0x11) = *(byte *)(DAT_00c4ab58 + 0x11) | 1;
      uVar1 = uVar1 | 1;
    }
    goto LAB_00c4a9f4;
  case 0x33:
    uVar1 = DAT_00c4ab5c[1];
    if (param_2 == (byte *)0x0) {
      *(byte *)(DAT_00c4ab58 + 0x11) = *(byte *)(DAT_00c4ab58 + 0x11) & 0xfd;
      uVar1 = uVar1 & 0xffffffdf;
    }
    else {
      *(byte *)(DAT_00c4ab58 + 0x11) = *(byte *)(DAT_00c4ab58 + 0x11) | 2;
      uVar1 = uVar1 | 0x20;
    }
LAB_00c4a9f4:
    puVar6[1] = uVar1;
    break;
  case 0x34:
    uVar1 = DAT_00c4ab5c[1] & 0xfffffffd | (uint)(param_2 == (byte *)0x0) << 1;
    goto LAB_00c4aa38;
  case 0x35:
    uVar1 = DAT_00c4ab5c[1] & 0xffffffbf | (uint)(param_2 == (byte *)0x0) << 6;
LAB_00c4aa38:
    DAT_00c4ab5c[1] = uVar1;
    break;
  case 0x36:
    uVar2 = DAT_00c4ab5c[1] & 0xffffffe3;
    uVar1 = ((uint)param_2 & 7) << 2;
    goto LAB_00c4aa5e;
  case 0x37:
    uVar2 = DAT_00c4ab5c[1] & 0xfffffc7f;
    uVar1 = ((uint)param_2 & 7) << 7;
LAB_00c4aa5e:
    DAT_00c4ab5c[1] = uVar1 | uVar2;
    break;
  case 0x38:
    if (param_2 == (byte *)0x0) {
      DAT_00c4ace0[6] = DAT_00c4ace0[6] & 0xffffffbf;
      return (byte *)0x0;
    }
    DAT_00c4ace0[6] = DAT_00c4ace0[6] | 0x40;
    break;
  default:
    return (byte *)0x1;
  }
  return (byte *)0x0;
}



//#### FUNC 00c4acec size=42 instr=18 vfp=0 callers=2

undefined4 FUN_00c4acec(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  
  if (param_1 == (undefined4 *)0x0) {
    return 0xffffffff;
  }
  iVar1 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = iVar1;
  param_1[2] = 0;
  param_1[4] = iVar1 << 1;
  param_1[3] = 0;
  *(undefined1 *)((int)param_1 + 0x16) = *(undefined1 *)((int)param_2 + 10);
  *(undefined1 *)((int)param_1 + 0x17) = *(undefined1 *)((int)param_2 + 0xb);
  *(undefined2 *)(param_1 + 5) = *(undefined2 *)(param_2 + 2);
  return 0;
}



//#### FUNC 00c4ad16 size=8 instr=4 vfp=0 callers=2

void FUN_00c4ad16(int param_1)

{
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}



//#### FUNC 00c4ad1e size=40 instr=17 vfp=0 callers=3

int FUN_00c4ad1e(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = FUN_00c49910();
  }
  else {
    if (param_2 != 1) {
      *param_1 = 0;
      goto LAB_00c4ad34;
    }
    iVar1 = FUN_00c22cb8();
  }
  *param_1 = iVar1;
LAB_00c4ad34:
  return -(uint)(*param_1 == 0);
}



//#### FUNC 00c4ad46 size=4 instr=1 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void thunk_EXT_FUN_000069a0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4ad4c size=22 instr=8 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4ad4c(void)

{
  *_DAT_00c4ad64 = _DAT_00c4ad68;
  func_0x0000104c(5);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4ad6c size=6 instr=3 vfp=0 callers=1

void FUN_00c4ad6c(undefined4 param_1)

{
  *DAT_00c4ad74 = param_1;
  return;
}



//#### FUNC 00c4ad78 size=34 instr=13 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4ad78(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 in_r3;
  
  uVar2 = DAT_00c4ada0;
  puVar1 = DAT_00c4ad9c;
  *DAT_00c4ad9c = 1;
  func_0x00000d84(0x1d,uVar2,1,puVar1,in_r3);
  func_0x0080625c(0x1d);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4adc4 size=28 instr=11 vfp=0 callers=1

void FUN_00c4adc4(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_00c4ade0;
  FUN_00c4ad6c();
  FUN_00c4ad78();
  if (*piVar1 == 0) {
    iVar2 = func_0x000094a8(1,0,3);
    *piVar1 = iVar2;
  }
  return;
}



//#### FUNC 00c4ade4 size=32 instr=13 vfp=0 callers=21

uint FUN_00c4ade4(int *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1[1];
  uVar2 = *(uint *)(*param_1 + (uVar1 >> 3));
  param_1[1] = param_2 + uVar1;
  return ((uVar2 << 0x18 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18
          ) << (uVar1 & 7)) >> (0x20U - param_2 & 0xff);
}



//#### FUNC 00c4ae04 size=24 instr=10 vfp=0 callers=8

uint FUN_00c4ae04(int *param_1)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = param_1[1];
  bVar1 = *(byte *)(*param_1 + (uVar2 >> 3));
  param_1[1] = uVar2 + 1;
  return ((uint)bVar1 << (uVar2 & 7) & 0xff) >> 7;
}



//#### FUNC 00c4ae1c size=38 instr=15 vfp=0 callers=3

undefined4 FUN_00c4ae1c(undefined4 param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_r2;
  
  iVar1 = FUN_00c4ade4(param_1,4);
  *param_2 = iVar1;
  if (iVar1 == 0xf) {
    uVar2 = FUN_00c4ade4(param_1,0x18,extraout_r2,param_4);
    return uVar2;
  }
  return *(undefined4 *)(DAT_00c4ae44 + iVar1 * 4);
}



//#### FUNC 00c4ae48 size=26 instr=11 vfp=0 callers=3

int FUN_00c4ae48(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00c4ade4(param_1,5);
  if (iVar1 == 0x1f) {
    iVar1 = FUN_00c4ade4(param_1,6);
    iVar1 = iVar1 + 0x20;
  }
  return iVar1;
}



//#### FUNC 00c4ae62 size=370 instr=143 vfp=0 callers=1

int FUN_00c4ae62(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  bool bVar12;
  
  *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 2;
  FUN_00c4ade4(param_2,4);
  iVar2 = FUN_00c4ade4(param_2,4);
  iVar3 = FUN_00c4ade4(param_2,4);
  iVar4 = FUN_00c4ade4(param_2,4);
  iVar5 = FUN_00c4ade4(param_2,2);
  iVar6 = FUN_00c4ade4(param_2,3);
  iVar7 = FUN_00c4ade4(param_2,4);
  iVar8 = FUN_00c4ae04(param_2);
  if (iVar8 != 0) {
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 4;
  }
  iVar8 = FUN_00c4ae04(param_2);
  if (iVar8 != 0) {
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 4;
  }
  iVar8 = FUN_00c4ade4(param_2,1);
  if (iVar8 != 0) {
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 3;
  }
  iVar8 = iVar2 + iVar3 + iVar4 + iVar5;
  if ((iVar8 + iVar6 + iVar7) * 4 <= *(int *)(param_2 + 8) - *(int *)(param_2 + 4)) {
    iVar11 = 0;
    while (bVar12 = iVar2 != 0, iVar2 = iVar2 + -1, bVar12) {
      cVar1 = FUN_00c4ae04(param_2);
      if (cVar1 == '\x01') {
        iVar10 = 2;
      }
      else {
        iVar10 = 1;
      }
      iVar11 = iVar11 + iVar10;
    }
    iVar2 = 0;
    while (bVar12 = iVar3 != 0, iVar3 = iVar3 + -1, bVar12) {
      cVar1 = FUN_00c4ae04(param_2);
      if (cVar1 == '\x01') {
        iVar10 = 2;
      }
      else {
        iVar10 = 1;
      }
      iVar2 = iVar2 + iVar10;
    }
    iVar3 = 0;
    while (bVar12 = iVar4 != 0, iVar4 = iVar4 + -1, bVar12) {
      cVar1 = FUN_00c4ae04(param_2);
      if (cVar1 == '\x01') {
        iVar10 = 2;
      }
      else {
        iVar10 = 1;
      }
      iVar3 = iVar3 + iVar10;
    }
    iVar5 = iVar5 + iVar2 + iVar11 + iVar3;
    *(int *)(param_1 + 0x24) = iVar5;
    if (2 < iVar5) {
      return -2;
    }
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + iVar6 * 4;
    iVar2 = iVar7;
    while( true ) {
      uVar9 = *(uint *)(param_2 + 4);
      if (iVar2 == 0) break;
      *(uint *)(param_2 + 4) = uVar9 + 1;
      iVar2 = iVar2 + -1;
    }
    param_3 = param_3 - (uVar9 & 7);
    if (param_3 != 0) {
      *(uint *)(param_2 + 4) = param_3 + uVar9;
    }
    iVar2 = FUN_00c4ade4(param_2,8);
    if (iVar2 * 8 <= *(int *)(param_2 + 8) - *(int *)(param_2 + 4)) {
      *(int *)(param_2 + 4) = iVar2 * 8 + *(int *)(param_2 + 4);
      return iVar8 + iVar7;
    }
  }
  return -1;
}



//#### FUNC 00c4afd4 size=342 instr=138 vfp=0 callers=1

int FUN_00c4afd4(int *param_1,int *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int extraout_r3;
  int iVar5;
  
  iVar5 = param_2[1];
  iVar1 = FUN_00c4ae48(param_2);
  *param_1 = iVar1;
  iVar1 = FUN_00c4ae1c(param_2,param_1 + 1);
  param_1[2] = iVar1;
  uVar2 = FUN_00c4ade4(param_2,4);
  iVar1 = extraout_r3;
  if (uVar2 < 8) {
    iVar1 = DAT_00c4b12c;
  }
  param_1[3] = uVar2;
  if (uVar2 < 8) {
    param_1[9] = (uint)*(byte *)(iVar1 + uVar2);
  }
  param_1[4] = -1;
  param_1[10] = -1;
  if (*param_1 == 5) {
LAB_00c4b03c:
    param_1[4] = 1;
    param_1[5] = 5;
    iVar1 = FUN_00c4ae1c(param_2,param_1 + 6);
    param_1[7] = iVar1;
    iVar1 = FUN_00c4ae48(param_2);
    *param_1 = iVar1;
    if (iVar1 == 0x16) {
      iVar1 = FUN_00c4ade4(param_2,4);
      param_1[8] = iVar1;
    }
  }
  else {
    if (*param_1 == 0x1d) {
      uVar2 = *(uint *)(*param_2 + ((uint)param_2[1] >> 3));
      uVar2 = (uVar2 << 0x18 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 |
              uVar2 >> 0x18) << (param_2[1] & 7U);
      if (((uVar2 & 0x60000000) == 0) || ((uVar2 & 0x1f800000) != 0)) {
        param_1[10] = 1;
        goto LAB_00c4b03c;
      }
    }
    param_1[5] = 0;
    param_1[7] = 0;
  }
  iVar1 = param_2[1];
  if ((param_1[5] != 5) && (param_3 != 0)) {
    while (uVar2 = param_2[1], 0xf < (int)(param_2[2] - uVar2)) {
      uVar4 = *(uint *)(*param_2 + (uVar2 >> 3));
      if (((uVar4 << 0x18 | (uVar4 >> 8 & 0xff) << 0x10 | (uVar4 >> 0x10 & 0xff) << 8 |
           uVar4 >> 0x18) << (uVar2 & 7)) >> 0x15 == 0x2b7) {
        FUN_00c4ade4(param_2,0xb);
        iVar3 = FUN_00c4ae48(param_2);
        param_1[5] = iVar3;
        if (iVar3 == 5) {
          iVar3 = FUN_00c4ade4(param_2,1);
          param_1[4] = iVar3;
          if (iVar3 == 1) {
            iVar3 = FUN_00c4ae1c(param_2,param_1 + 6);
            param_1[7] = iVar3;
            if (iVar3 == param_1[2]) {
              param_1[4] = -1;
            }
          }
        }
        if ((0xb < param_2[2] - param_2[1]) && (iVar3 = FUN_00c4ade4(param_2,0xb), iVar3 == 0x548))
        {
          iVar3 = FUN_00c4ade4(param_2,1);
          param_1[10] = iVar3;
        }
        break;
      }
      FUN_00c4ade4(param_2,1);
    }
  }
  if (param_1[4] == 0) {
    param_1[10] = 0;
  }
  if (((param_1[10] == -1) && (*param_1 != 2)) || ((param_1[9] & 0xfffffffeU) != 0)) {
    param_1[10] = 0;
  }
  return iVar1 - iVar5;
}



//#### FUNC 00c4b130 size=182 instr=81 vfp=0 callers=2

int FUN_00c4b130(undefined4 *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  
  local_2c = *param_1;
  uStack_28 = param_1[1];
  uStack_24 = param_1[2];
  uStack_20 = param_1[3];
  local_1c = param_1[4];
  iVar1 = FUN_00c4afd4(param_2,&local_2c,param_4);
  if (iVar1 < 0) {
    return -1;
  }
  if (*param_2 != 2) {
    return -2;
  }
  if (0xc < param_2[1]) {
    return -1;
  }
  param_1[1] = param_1[1] + iVar1;
  iVar2 = param_2[3];
  iVar1 = FUN_00c4ae04(param_1);
  if (iVar1 != 0) {
    return -2;
  }
  param_2[0xb] = 0;
  iVar1 = FUN_00c4ae04(param_1);
  if (iVar1 != 0) {
    param_1[1] = param_1[1] + 0xe;
  }
  iVar1 = FUN_00c4ae04(param_1);
  if (iVar2 == 0) {
    param_1[1] = param_1[1] + 4;
    iVar2 = FUN_00c4ae62(param_2,param_1,param_3);
    if (iVar2 < 0) {
      return iVar2;
    }
  }
  if (param_2[9] < 2) {
    if ((param_2[4] != 1) || (iVar2 = 1, param_2[10] != -1)) goto LAB_00c4b1ac;
  }
  else {
    iVar2 = 0;
  }
  param_2[10] = iVar2;
LAB_00c4b1ac:
  if (iVar1 != 0) {
    iVar1 = FUN_00c4ade4(param_1,3);
    if (iVar1 != 0) {
      return -2;
    }
    param_1[1] = param_1[1] + 1;
  }
  return param_1[1];
}



//#### FUNC 00c4b1e8 size=62 instr=27 vfp=0 callers=1

undefined4 FUN_00c4b1e8(int *param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  if (-1 < param_4) {
    if (DAT_00c4b228 < param_4) {
      param_4 = 0;
      iVar2 = -1;
      param_3 = 0;
    }
    else if (param_3 == 0) {
      iVar2 = -1;
      param_4 = 0;
    }
    else {
      iVar2 = 0;
    }
    *param_1 = param_3;
    param_1[2] = param_4;
    param_1[1] = 0;
    if (iVar2 == 0) {
      uVar1 = FUN_00c4b130();
      return uVar1;
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c4b22c size=34 instr=13 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c4b23a: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4b23e) */

void FUN_00c4b22c(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4b24e size=32 instr=13 vfp=0 callers=15

uint FUN_00c4b24e(int *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1[1];
  uVar2 = *(uint *)(*param_1 + (uVar1 >> 3));
  param_1[1] = param_2 + uVar1;
  return ((uVar2 << 0x18 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18
          ) << (uVar1 & 7)) >> (0x20U - param_2 & 0xff);
}



//#### FUNC 00c4b26e size=62 instr=24 vfp=0 callers=3

uint FUN_00c4b26e(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = FUN_00c4b24e(param_1,2,param_3,param_4,param_4);
  iVar4 = (iVar1 + 1) * 8;
  if (iVar4 == 0) {
    uVar2 = 0;
  }
  else {
    if (iVar4 < 0x1a) {
      uVar2 = param_1[1];
      uVar3 = *(uint *)(*param_1 + (uVar2 >> 3));
      param_1[1] = iVar4 + uVar2;
      return ((uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 |
              uVar3 >> 0x18) << (uVar2 & 7)) >> ((iVar1 + 1) * -8 + 0x20U & 0xff);
    }
    iVar1 = FUN_00c4b24e(param_1,0x10);
    uVar2 = FUN_00c4b24e(param_1);
    uVar2 = uVar2 | iVar1 << (iVar4 - 0x10U & 0xff);
  }
  return uVar2;
}



//#### FUNC 00c4b2b0 size=264 instr=107 vfp=0 callers=1

undefined4 FUN_00c4b2b0(int *param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int local_64;
  int local_60;
  uint uStack_5c;
  int iStack_58;
  int local_54;
  undefined1 auStack_50 [8];
  int local_48;
  int local_44;
  
  iVar5 = *param_1;
  func_0x00068c24(auStack_50,0,0x30);
  iVar4 = param_2[1];
  if (param_3 < 1) {
    if (param_3 != 0) {
      return 0xffffffff;
    }
    local_64 = *param_2;
    local_60 = param_2[1];
    uStack_5c = param_2[2];
    iStack_58 = param_2[3];
    local_54 = param_2[4];
    uVar3 = 0;
  }
  else {
    local_64 = *param_2;
    if (param_2[2] - iVar4 <= param_3) {
      param_3 = param_2[2] - iVar4;
    }
    uStack_5c = param_3 + iVar4;
    if (DAT_00c4b3b8 < uStack_5c) {
      uStack_5c = 0;
      local_64 = 0;
    }
    else if (local_64 == 0) {
      uStack_5c = 0;
    }
    uVar3 = 1;
    local_60 = iVar4;
  }
  if ((0 < param_2[2] - iVar4) &&
     (iVar2 = FUN_00c4b130(&local_64,auStack_50,iVar4,uVar3), iVar4 <= iVar2)) {
    if (param_3 == 0) {
      param_3 = iVar2 - iVar4;
    }
    if (((param_1[1] != 0) && (*(int *)(iVar5 + 0x8708) == local_48)) &&
       (*(int *)(iVar5 + 0x870c) == local_44)) {
LAB_00c4b378:
      param_2[1] = param_3 + param_2[1];
      return 0;
    }
    iVar4 = (param_3 + 7) / 8;
    if (iVar4 < 0x201) {
      local_64 = *param_2;
      local_60 = param_2[1];
      uStack_5c = param_2[2];
      iStack_58 = param_2[3];
      local_54 = param_2[4];
      for (iVar2 = 0; iVar2 < iVar4; iVar2 = iVar2 + 1) {
        uVar1 = FUN_00c4b24e(&local_64,8);
        *(undefined1 *)(*(int *)(iVar5 + 0x8748) + iVar2) = uVar1;
      }
      iVar4 = FUN_00c4b1e8(iVar5,iVar5 + 0x8700,*(undefined4 *)(iVar5 + 0x8748),iVar4 << 3,1);
      if (-1 < iVar4) {
        param_1[1] = 1;
        goto LAB_00c4b378;
      }
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c4b408 size=316 instr=134 vfp=0 callers=1

int FUN_00c4b408(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  cVar1 = FUN_00c4b24e(param_2,1,param_3,param_4,param_4);
  if (cVar1 != '\0') {
    if (*(int *)(param_1 + 4) == 0) {
      return -1;
    }
    goto LAB_00c4b4d2;
  }
  iVar3 = FUN_00c4b24e(param_2,1);
  *(undefined4 *)(param_1 + 8) = 0;
  if (iVar3 != 0) {
    uVar4 = FUN_00c4b24e(param_2,1);
    *(undefined4 *)(param_1 + 8) = uVar4;
  }
  if (*(int *)(param_1 + 8) != 0) {
    return 0;
  }
  if (iVar3 != 0) {
    FUN_00c4b26e(param_2);
  }
  *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 7;
  iVar5 = FUN_00c4b24e(param_2,4);
  if (iVar5 != 0) {
    return -1;
  }
  iVar5 = FUN_00c4b24e(param_2,3);
  if (iVar5 != 0) {
    return -1;
  }
  if (iVar3 == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = FUN_00c4b26e(param_2);
  }
  iVar5 = FUN_00c4b2b0(param_1,param_2,uVar4);
  if (iVar5 < 0) {
    return iVar5;
  }
  uVar4 = FUN_00c4b24e(param_2,3);
  *(undefined4 *)(param_1 + 0xc) = uVar4;
  switch(uVar4) {
  case 0:
    iVar5 = *(int *)(param_2 + 4) + 8;
    break;
  case 1:
    uVar4 = FUN_00c4b24e(param_2,9);
    *(undefined4 *)(param_1 + 0x10) = uVar4;
  default:
    goto LAB_00c4b4ae;
  case 3:
  case 4:
  case 5:
    iVar5 = *(int *)(param_2 + 4) + 6;
    break;
  case 6:
  case 7:
    iVar5 = *(int *)(param_2 + 4) + 1;
  }
  *(int *)(param_2 + 4) = iVar5;
LAB_00c4b4ae:
  iVar5 = FUN_00c4b24e(param_2,1);
  if (iVar5 != 0) {
    if (iVar3 == 0) {
      do {
        iVar3 = FUN_00c4b24e(param_2,1);
        *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 8;
      } while (iVar3 != 0);
    }
    else {
      FUN_00c4b26e(param_2);
    }
  }
  iVar3 = FUN_00c4b24e(param_2,1);
  if (iVar3 != 0) {
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 8;
  }
LAB_00c4b4d2:
  if (*(int *)(param_1 + 8) != 0) {
    return 0;
  }
  uVar6 = *(uint *)(param_1 + 0xc);
  uVar8 = 0;
  if (uVar6 == 0) {
    do {
      iVar3 = *(int *)(param_2 + 8) - *(int *)(param_2 + 4);
      if (iVar3 < 8) {
        return -1;
      }
      bVar2 = FUN_00c4b24e(param_2,8,*(int *)(param_2 + 4),iVar3,param_4);
      uVar8 = uVar8 + bVar2;
    } while (bVar2 == 0xff);
  }
  else if (uVar6 == 1) {
    uVar8 = *(uint *)(param_1 + 0x10);
    if ((int)uVar8 < 0) {
      return -1;
    }
  }
  else {
    uVar8 = 0;
    if (((uVar6 & 0xfffffffb) == 3) || (uVar6 == 5)) {
      *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 2;
    }
  }
  uVar6 = *(int *)(param_2 + 8) - *(int *)(param_2 + 4);
  uVar7 = ((int)uVar8 >> 0x1f) << 3 | uVar8 >> 0x1d;
  iVar3 = (int)uVar6 >> 0x1f;
  bVar9 = uVar6 < uVar8 << 3;
  if ((int)((iVar3 - uVar7) - (uint)bVar9) < 0 !=
      (SBORROW4(iVar3,uVar7) != SBORROW4(iVar3 - uVar7,(uint)bVar9))) {
    return -1;
  }
  if ((int)((uVar8 + 0x20) * 8) < (int)uVar6) {
    return -1;
  }
  return 0;
}



//#### FUNC 00c4b56c size=114 instr=43 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c4b56c(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)func_0x00035300(0x87a0);
  if (piVar1 != (int *)0x0) {
    iVar2 = func_0x000352c8(0x200);
    piVar1[0x21d2] = iVar2;
    if (iVar2 == 0) {
      FUN_00c4b22c(piVar1);
      piVar1 = (int *)0x0;
    }
    else {
      piVar1[0x21ce] = *(int *)(param_1 + 4);
      piVar1[0x21cf] = *(int *)(param_1 + 8);
      piVar1[0x21d0] = *(int *)(param_1 + 0xc);
      piVar1[0x21d1] = *(int *)(param_1 + 0x10);
      piVar1[0x21d3] = 0x200;
      piVar1[3] = 0x200;
      piVar1[2] = 0;
      *piVar1 = iVar2;
      piVar1[0x21d5] = 0;
      iVar2 = _DAT_00c4b5e0;
      piVar1[0x21dd] = _DAT_00c4b5e0;
      piVar1[4] = iVar2;
    }
  }
  return piVar1;
}



//#### FUNC 00c4b6d4 size=24 instr=9 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4b6d4(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    FUN_00c4b22c(*param_1);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4b6ec size=54 instr=21 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00c4b6ec(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  int *piStack_14;
  undefined4 uStack_10;
  int *piStack_c;
  
  piVar1 = (int *)func_0x00035300(0x34);
  if (piVar1 != (int *)0x0) {
    uStack_18 = _DAT_00c4b724;
    uStack_10 = _DAT_00c4b728;
    uStack_1c = 0;
    piStack_14 = piVar1;
    piStack_c = piVar1;
    iVar2 = FUN_00c4b56c(&uStack_1c);
    *piVar1 = iVar2;
    *(undefined4 *)(iVar2 + 0x8770) = 1;
  }
  return piVar1;
}



//#### FUNC 00c4b72c size=132 instr=57 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00c4b72c(int *param_1,int param_2,uint param_3,undefined1 *param_4)

{
  int iVar1;
  int iVar2;
  int aiStack_2c [6];
  
  aiStack_2c[2] = param_3;
  if (0xfffffff < param_3) {
    aiStack_2c[2] = 0xffffffff;
  }
  *(undefined1 *)(param_1 + 0xc) = 0;
  aiStack_2c[2] = aiStack_2c[2] * 8;
  if (_DAT_00c4b7b0 < (uint)aiStack_2c[2]) {
    iVar1 = -1;
    param_2 = 0;
    aiStack_2c[2] = 0;
  }
  else if (param_2 == 0) {
    iVar1 = -1;
    aiStack_2c[2] = 0;
  }
  else {
    iVar1 = 0;
  }
  aiStack_2c[1] = 0;
  if ((iVar1 != -1) &&
     (aiStack_2c[0] = param_2, iVar1 = FUN_00c4b408(param_1,aiStack_2c), -1 < iVar1)) {
    if (param_4 == (undefined1 *)0x0) {
      iVar1 = 0;
    }
    else {
      iVar2 = *param_1;
      iVar1 = 0;
      *(undefined4 *)(param_4 + 0x10) = *(undefined4 *)(iVar2 + 0x8724);
      iVar2 = *(int *)(iVar2 + 0x8708);
      *(int *)(param_4 + 0xc) = iVar2;
      *param_4 = 2;
      *(undefined4 *)(param_4 + 0x1c) = 0;
      *(uint *)(param_4 + 8) = param_3 * 8 * iVar2 >> 10;
      *(uint *)(param_4 + 0x14) = param_3;
      *(undefined4 *)(param_4 + 4) = 0;
    }
  }
  return iVar1;
}



//#### FUNC 00c4b7b4 size=78 instr=32 vfp=0 callers=1

undefined4 FUN_00c4b7b4(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (param_1 != (undefined4 *)0x0) {
    iVar1 = func_0x00068cc6(0x81f);
    param_1[7] = iVar1;
    if (iVar1 != 0) {
      uVar2 = iVar1 + 0xfU & 0xfffffff0;
      param_1[6] = uVar2;
      func_0x00068c24(uVar2,0,0x810);
      if (*(int *)(param_1[6] + 4) == 0) {
        uVar3 = DAT_00c4b80c;
      }
      else {
        uVar3 = DAT_00c4b804;
      }
      *(undefined4 *)(param_1[6] + 0x80c) = uVar3;
      param_1[1] = DAT_00c4b808;
      *param_1 = param_2;
      *(undefined1 *)((int)param_1 + 9) = 0x20;
      *(undefined1 *)((int)param_1 + 10) = 0;
      return 0;
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c4b810 size=84 instr=33 vfp=0 callers=1

undefined4
FUN_00c4b810(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  
  if (param_1 != (undefined4 *)0x0) {
    func_0x00068c24(param_1,0,0x48,param_4,param_4);
    iVar1 = func_0x00068cc6(0x81f);
    param_1[7] = iVar1;
    if (iVar1 != 0) {
      uVar2 = iVar1 + 0xfU & 0xfffffff0;
      param_1[6] = uVar2;
      func_0x00068c24(uVar2,0,0x810);
      iVar1 = param_1[6];
      *(undefined4 *)(iVar1 + 4) = 1;
      *(undefined4 *)(iVar1 + 0x80c) = DAT_00c4b864;
      param_1[1] = DAT_00c4b868;
      *param_1 = param_2;
      *(undefined2 *)(param_1 + 2) = 0x1a00;
      *(undefined1 *)((int)param_1 + 10) = 0;
      return 0;
    }
  }
  return 0xffffffff;
}



//#### FUNC 00c4b86c size=34 instr=13 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c4b874: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4b878) */

void FUN_00c4b86c(int param_1)

{
  if (param_1 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4b890 size=68 instr=29 vfp=0 callers=1

int FUN_00c4b890(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 extraout_r2;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = func_0x00068cce(0x48);
  if (iVar1 != 0) {
    uVar2 = *(undefined4 *)(param_1 + 0x14);
    iVar3 = *(int *)(param_1 + 0x1c);
    *(undefined4 *)(iVar1 + 0x10) = uVar2;
    if (iVar3 == 0) {
      iVar3 = FUN_00c4b7b4(iVar1,0);
      if (iVar3 != 0) {
        func_0x00068cca(iVar1);
        return 0;
      }
    }
    else {
      iVar3 = FUN_00c4b810(iVar1,0,extraout_r2,uVar2,param_4);
      if (iVar3 != 0) {
        func_0x00068cca(iVar1);
        return 0;
      }
    }
    *(undefined4 *)(iVar1 + 0x20) = DAT_00c4b8d4;
  }
  return iVar1;
}



//#### FUNC 00c4b8d8 size=30 instr=12 vfp=0 callers=1

undefined4 FUN_00c4b8d8(int param_1,int *param_2)

{
  int iVar1;
  
  if ((*(byte *)(param_1 + 1) & 1) == 0) {
    iVar1 = 4;
  }
  else {
    iVar1 = 8;
  }
  *param_2 = iVar1 * (((*(byte *)(param_1 + 1) & 0x3f) >> 4) + 1) * 4;
  return 0;
}



//#### FUNC 00c4b8f6 size=4 instr=1 vfp=0 callers=5

int thunk_FUN_00c46616(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  puVar1 = DAT_00c46650;
  func_0x00009a94(*DAT_00c46650,0xffffffff,param_3,param_4,param_4);
  uVar4 = 0;
  piVar3 = (int *)*DAT_00c46654;
  while ((int *)*piVar3 != (int *)0x0) {
    if (uVar4 < (uint)piVar3[1]) {
      uVar4 = piVar3[1];
    }
    piVar3 = (int *)*piVar3;
  }
  func_0x00009a54(*puVar1);
  if (uVar4 < 9) {
    iVar2 = 0;
  }
  else {
    iVar2 = uVar4 - 8;
  }
  return iVar2;
}



//#### FUNC 00c4b8fc size=14 instr=6 vfp=0 callers=1

int FUN_00c4b8fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *DAT_00c4b90c;
  iVar1 = FUN_00c46700();
  return iVar2 - iVar1;
}



//#### FUNC 00c4b910 size=20 instr=6 vfp=2 callers=1

int FUN_00c4b910(void)

{
  float fVar1;
  
  FUN_00c4cfa4();
  fVar1 = (float)FUN_00c230f2();
  return (int)fVar1;
}



//#### FUNC 00c4b964 size=94 instr=39 vfp=0 callers=0

void FUN_00c4b964(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  iVar1 = DAT_00c4b9c4;
  iVar2 = 0;
  puVar3 = param_1;
  do {
    puVar4 = (undefined4 *)(iVar2 * 0xc + iVar1);
    iVar2 = iVar2 + 1;
    *puVar3 = *puVar4;
    puVar3[1] = puVar4[1];
    puVar3[2] = puVar4[2];
    *(undefined1 *)(puVar3 + 3) = 0;
    puVar3 = puVar3 + 4;
  } while (iVar2 != 5);
  iVar2 = 0;
  param_1[0x28] = 0;
  puVar3 = param_1 + 0x14;
  do {
    puVar4 = (undefined4 *)(iVar2 * 0xc + iVar1);
    iVar2 = iVar2 + 1;
    *puVar3 = *puVar4;
    puVar3[1] = puVar4[1];
    puVar3[2] = puVar4[2];
    *(undefined1 *)(puVar3 + 3) = 0;
    puVar3 = puVar3 + 4;
  } while (iVar2 != 5);
  param_1[0x2a] = 0;
  return;
}



//#### FUNC 00c4b9e4 size=30 instr=13 vfp=0 callers=0

void FUN_00c4b9e4(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar4 = DAT_00c4ba04 + 6;
  puVar3 = DAT_00c4ba04;
  do {
    uVar1 = *puVar3;
    uVar2 = puVar3[1];
    puVar3 = puVar3 + 2;
    *param_1 = uVar1;
    param_1[1] = uVar2;
    param_1 = param_1 + 2;
  } while (puVar3 != puVar4);
  return;
}



//#### FUNC 00c4ba6c size=152 instr=63 vfp=0 callers=0

void FUN_00c4ba6c(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  iVar1 = DAT_00c4bb0c;
  puVar5 = DAT_00c4bb08;
  *(bool *)(param_1 + 9) = *DAT_00c4bb04 != '\0';
  *(undefined1 *)(param_1 + 8) = *DAT_00c4bb10;
  *(undefined4 *)(param_1 + 10) = *puVar5;
  puVar7 = DAT_00c4bb14;
  *(undefined4 *)(param_1 + 0xe) = puVar5[1];
  *(undefined4 *)(param_1 + 0x12) = *puVar7;
  *(undefined4 *)(param_1 + 0x16) = puVar7[1];
  iVar3 = 0;
  puVar5 = (undefined4 *)(param_1 + 0x20);
  do {
    puVar7 = (undefined4 *)(iVar3 * 0xc + iVar1);
    iVar3 = iVar3 + 1;
    *puVar5 = *puVar7;
    puVar5[1] = puVar7[1];
    puVar5[2] = puVar7[2];
    *(undefined1 *)(puVar5 + 3) = 0;
    puVar5 = puVar5 + 4;
  } while (iVar3 != 5);
  iVar3 = 0;
  puVar5 = (undefined4 *)(param_1 + 0x70);
  do {
    puVar7 = (undefined4 *)(iVar3 * 0xc + iVar1);
    iVar3 = iVar3 + 1;
    *puVar5 = *puVar7;
    puVar5[1] = puVar7[1];
    puVar5[2] = puVar7[2];
    *(undefined1 *)(puVar5 + 3) = 0;
    puVar5 = puVar5 + 4;
  } while (iVar3 != 5);
  puVar4 = DAT_00c4bb18 + 10;
  puVar5 = (undefined4 *)(param_1 + 0xc0);
  puVar7 = DAT_00c4bb18;
  do {
    puVar6 = puVar7 + 1;
    puVar2 = puVar5 + 1;
    *puVar5 = *puVar7;
    puVar5 = puVar2;
    puVar7 = puVar6;
  } while (puVar6 != puVar4);
  *(undefined2 *)puVar2 = *(undefined2 *)puVar6;
  return;
}



//#### FUNC 00c4bb30 size=400 instr=162 vfp=0 callers=0

void FUN_00c4bb30(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_4c;
  undefined4 local_48 [4];
  int local_38;
  undefined1 local_34;
  undefined1 local_33;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined1 local_24;
  
  iVar4 = *(int *)(param_1 + 0x10);
  func_0x00068c24(&local_34,0,0x14);
  local_4c = 0;
  if (*(char *)(iVar4 + 0x1c) != '\0') {
    local_48[0] = 0;
    local_48[1] = 1;
    local_48[2] = DAT_00c4bcc0;
    local_48[3] = local_48[*(char *)(iVar4 + 8) == '\0'];
    local_38 = 0;
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_4c);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),5,local_48 + 2);
    if (local_38 != 1) {
      if (*(char *)(iVar4 + 8) == '\0') {
        uVar1 = 3;
      }
      else {
        uVar1 = 4;
      }
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),uVar1,DAT_00c4bcc4);
    }
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_4c);
    *(undefined1 *)(iVar4 + 0x1c) = 0;
  }
  if (*(char *)(iVar4 + 0x1d) != '\0') {
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_4c);
    if (*(char *)(iVar4 + 9) == '\0') {
      (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa500);
      pcVar3 = *(code **)(param_1 + 0x2c);
      iVar2 = iVar4 + 0x12;
    }
    else {
      (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa500,1);
      pcVar3 = *(code **)(param_1 + 0x2c);
      iVar2 = iVar4 + 10;
    }
    (*pcVar3)(*(undefined4 *)(param_1 + 0xc),0x1000,iVar2);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1001,1);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_4c);
    *(undefined1 *)(iVar4 + 0x1d) = 0;
  }
  iVar2 = 0;
  while( true ) {
    local_34 = (undefined1)iVar2;
    iVar5 = iVar2 * 0x50 + iVar4;
    iVar6 = 0;
    do {
      if (*(char *)(iVar5 + 0x2d) != '\0') {
        (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_4c);
        local_33 = (undefined1)iVar6;
        local_24 = *(undefined1 *)(iVar5 + 0x2c);
        local_30 = *(undefined4 *)(iVar5 + 0x20);
        uStack_2c = *(undefined4 *)(iVar5 + 0x24);
        local_28 = *(undefined4 *)(iVar5 + 0x28);
        (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa001,&local_34);
        *(undefined1 *)(iVar5 + 0x2d) = 0;
        (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_4c);
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + 0x10;
    } while (iVar6 != 5);
    if (iVar2 != 0) break;
    iVar2 = 1;
  }
  if (*(char *)(iVar4 + 0xea) != '\0') {
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),iVar2,&local_4c);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa100,iVar4 + 0xc0);
    *(undefined1 *)(iVar4 + 0xea) = 0;
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_4c);
  }
  if (param_2 != 0) {
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
  }
  return;
}



//#### FUNC 00c4bcc8 size=220 instr=86 vfp=0 callers=0

void FUN_00c4bcc8(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined1 local_3b;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined1 local_2c;
  
  iVar5 = *(int *)(param_1 + 0x10);
  iVar2 = 0;
  func_0x00068c24(&local_3c,0);
  local_44 = 0;
  local_40 = 0;
  iVar3 = iVar5;
  while( true ) {
    iVar6 = iVar2 * 0x50 + iVar5;
    iVar4 = 0;
    local_3c = (char)iVar2;
    do {
      if ((*(char *)(iVar6 + 0xd) != '\0') && (*(int *)(param_1 + 0x2c) != 0)) {
        func_0x0000f1b6();
        func_0x0000f1a8();
        local_48 = 0;
        (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_48);
        local_3b = (undefined1)iVar4;
        local_2c = *(undefined1 *)(iVar6 + 0xc);
        puVar1 = (undefined4 *)(iVar5 + (iVar4 + iVar2 * 5) * 0x10);
        local_38 = *puVar1;
        uStack_34 = puVar1[1];
        local_30 = puVar1[2];
        (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa001,&local_3c);
        *(undefined1 *)(iVar6 + 0xd) = 0;
        (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_48);
      }
      iVar4 = iVar4 + 1;
      iVar6 = iVar6 + 0x10;
    } while (iVar4 != 5);
    if ((*(char *)(iVar3 + 0xa4) != '\0') && (*(code **)(param_1 + 0x2c) != (code *)0x0)) {
      local_44 = CONCAT31(local_44._1_3_,(char)iVar2);
      local_40 = *(undefined4 *)(iVar3 + 0xa0);
      (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa002,&local_44);
      *(undefined1 *)(iVar3 + 0xa4) = 0;
    }
    iVar3 = iVar3 + 8;
    if (iVar2 != 0) break;
    iVar2 = 1;
  }
  if (param_2 != 0) {
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
  }
  return;
}



//#### FUNC 00c4bda4 size=136 instr=53 vfp=0 callers=0

void FUN_00c4bda4(int param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte *pbVar4;
  int iVar5;
  int local_24;
  undefined4 uStack_20;
  
  pbVar4 = *(byte **)(param_1 + 0x10);
  if (pbVar4[0x2a] != 0) {
    iVar5 = param_1;
    local_24 = param_2;
    uStack_20 = param_3;
    func_0x0000f1b6();
    func_0x0000f1a8();
    local_24 = 0;
    (**(code **)(param_1 + 0x18))
              (*(undefined4 *)(param_1 + 0x14),1,&local_24,*(code **)(param_1 + 0x18),iVar5);
    bVar2 = pbVar4[6];
    bVar3 = pbVar4[9];
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,pbVar4);
    bVar1 = *pbVar4;
    if ((bVar1 & 3) == 1) {
      pbVar4[6] = bVar2;
    }
    if ((bVar1 & 0xc) == 8) {
      pbVar4[9] = bVar3;
    }
    pbVar4[0x2a] = 0;
    if (bVar1 == 0) {
      *(undefined1 *)(param_1 + 1) = 1;
    }
    else {
      *(undefined1 *)(param_1 + 1) = 0;
    }
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_24);
    if (param_2 != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
    }
  }
  return;
}



//#### FUNC 00c4be2c size=124 instr=45 vfp=0 callers=0

void FUN_00c4be2c(int param_1,int param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int local_24;
  undefined1 local_20;
  undefined1 uStack_1f;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined2 local_1a;
  
  bVar1 = false;
  local_20 = 0;
  uStack_1f = 0;
  uStack_1e = 0;
  uStack_1c = 0;
  local_1a = 0;
  puVar2 = *(undefined4 **)(param_1 + 0x10);
  iVar3 = param_1;
  local_24 = param_2;
  while( true ) {
    if (*(char *)((int)puVar2 + 6) != '\0') {
      func_0x0000f1b6();
      func_0x0000f1a8();
      local_24 = 0;
      (**(code **)(param_1 + 0x18))
                (*(undefined4 *)(param_1 + 0x14),1,&local_24,*(code **)(param_1 + 0x18),iVar3);
      uStack_1e = (undefined2)*puVar2;
      uStack_1c = (undefined2)((uint)*puVar2 >> 0x10);
      local_1a = *(undefined2 *)(puVar2 + 1);
      local_20 = bVar1;
      (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,&local_20);
      *(undefined1 *)((int)puVar2 + 6) = 0;
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_24);
      if (param_2 != 0) {
        (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
      }
    }
    puVar2 = puVar2 + 2;
    if (bVar1) break;
    bVar1 = true;
  }
  return;
}



//#### FUNC 00c4bea8 size=156 instr=63 vfp=0 callers=0

void FUN_00c4bea8(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined1 local_2c;
  undefined1 local_2b;
  undefined1 local_2a;
  undefined1 local_29;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  
  puVar1 = *(undefined4 **)(param_1 + 0x10);
  if (*(char *)((int)puVar1 + 0x11) != '\0') {
    local_20 = puVar1[1];
    local_24 = *puVar1;
    local_1c = *(undefined1 *)(puVar1 + 2);
    local_2c = *(undefined1 *)(puVar1 + 3);
    local_2b = *(undefined1 *)((int)puVar1 + 0xd);
    local_2a = *(undefined1 *)((int)puVar1 + 0xe);
    local_29 = *(undefined1 *)((int)puVar1 + 0xf);
    func_0x0000f1b6();
    func_0x0000f1a8();
    local_28 = 0;
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_28);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,&local_24);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa201,&local_2c);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0xa200,(int)*(char *)(puVar1 + 4));
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_28);
    if (param_2 != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
    }
    *(undefined1 *)((int)puVar1 + 0x11) = 0;
  }
  return;
}



//#### FUNC 00c4bf44 size=98 instr=41 vfp=0 callers=0

void FUN_00c4bf44(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  int local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined3 uStack_1b;
  
  puVar1 = *(undefined4 **)(param_1 + 0x10);
  if (*(char *)(puVar1 + 2) != '\0') {
    local_20 = *puVar1;
    _local_1c = CONCAT31((int3)((uint)param_4 >> 8),*(undefined1 *)(puVar1 + 1));
    iVar2 = param_1;
    local_24 = param_2;
    func_0x0000f1b6();
    func_0x0000f1a8();
    local_24 = 0;
    (**(code **)(param_1 + 0x18))
              (*(undefined4 *)(param_1 + 0x14),1,&local_24,*(code **)(param_1 + 0x18),iVar2);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,&local_20);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_24);
    if (param_2 != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
    }
    *(undefined1 *)(puVar1 + 2) = 0;
  }
  return;
}



//#### FUNC 00c4bfa6 size=86 instr=36 vfp=0 callers=0

void FUN_00c4bfa6(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int local_1c;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (*(char *)(iVar1 + 0x18) != '\0') {
    iVar2 = param_1;
    local_1c = param_2;
    func_0x0000f1b6();
    func_0x0000f1a8();
    local_1c = 0;
    (**(code **)(param_1 + 0x18))
              (*(undefined4 *)(param_1 + 0x14),1,&local_1c,*(code **)(param_1 + 0x18),iVar2);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,iVar1);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_1c);
    *(undefined1 *)(iVar1 + 0x18) = 0;
    if (param_2 != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
    }
  }
  return;
}



//#### FUNC 00c4bffc size=166 instr=65 vfp=0 callers=0

void FUN_00c4bffc(int param_1,int param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined2 local_2c [2];
  undefined2 local_28 [2];
  undefined4 local_24 [2];
  
  iVar4 = *(int *)(param_1 + 0x10);
  if (*(char *)(iVar4 + 0x25) != '\0') {
    func_0x0000f1b6();
    func_0x0000f1a8();
    local_24[0] = 0;
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,local_24);
    uVar5 = (uint)*(byte *)(iVar4 + 0x24);
    local_2c[0] = 0x201;
    local_28[0] = 0xf1f;
    uVar1 = *(undefined1 *)((int)local_28 + uVar5);
    *(undefined1 *)(iVar4 + 0x21) = *(undefined1 *)((int)local_2c + uVar5);
    *(undefined1 *)(iVar4 + 0x22) = uVar1;
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,iVar4);
    if (uVar5 == 0) {
      uVar3 = DAT_00c4c0a4;
      uVar2 = DAT_00c4c0a8;
    }
    else {
      uVar3 = DAT_00c4c0a8;
      uVar2 = DAT_00c4c0a4;
    }
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),3,uVar3);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),4,uVar2);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,local_24);
    *(undefined1 *)(iVar4 + 0x25) = 0;
    if (param_2 != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),7,0);
    }
  }
  return;
}



//#### FUNC 00c4c0ac size=84 instr=34 vfp=3 callers=0

void FUN_00c4c0ac(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  uint in_fpscr;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  puVar2 = *(undefined1 **)(param_1 + 0x10);
  if (puVar2[1] != '\0') {
    local_24 = 0;
    local_20 = 0;
    local_1c = 0;
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),1,&local_24);
    uVar1 = FUN_00c4b910();
    local_20 = VectorSignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
    local_1c = CONCAT31(local_1c._1_3_,*puVar2);
    (**(code **)(param_1 + 0x2c))(*(undefined4 *)(param_1 + 0xc),0x1000,&local_20);
    (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x14),2,&local_24);
    puVar2[1] = 0;
  }
  return;
}



//#### FUNC 00c4c100 size=44 instr=18 vfp=0 callers=0

void FUN_00c4c100(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 != 0) {
    iVar2 = param_1;
    do {
      *(undefined1 *)(iVar2 + 0xd) = 1;
      iVar2 = iVar2 + 0x10;
    } while (iVar2 != param_1 + 0xe0);
    *(undefined1 *)(param_1 + 0x1c4) = 1;
    iVar1 = param_1;
    do {
      *(undefined1 *)(iVar1 + 0xed) = 1;
      iVar1 = iVar1 + 0x10;
    } while (iVar1 != iVar2);
    *(undefined1 *)(param_1 + 0x1cc) = 1;
  }
  return;
}



//#### FUNC 00c4c1c8 size=94 instr=39 vfp=0 callers=3

void FUN_00c4c1c8(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  iVar1 = DAT_00c4c228;
  iVar2 = 0;
  puVar3 = param_1;
  do {
    puVar4 = (undefined4 *)(iVar2 * 0xc + iVar1);
    iVar2 = iVar2 + 1;
    *puVar3 = *puVar4;
    puVar3[1] = puVar4[1];
    puVar3[2] = puVar4[2];
    *(undefined1 *)(puVar3 + 3) = 0;
    puVar3 = puVar3 + 4;
  } while (iVar2 != 0xe);
  iVar2 = 0;
  param_1[0x70] = 0;
  puVar3 = param_1 + 0x38;
  do {
    puVar4 = (undefined4 *)(iVar2 * 0xc + iVar1);
    iVar2 = iVar2 + 1;
    *puVar3 = *puVar4;
    puVar3[1] = puVar4[1];
    puVar3[2] = puVar4[2];
    *(undefined1 *)(puVar3 + 3) = 0;
    puVar3 = puVar3 + 4;
  } while (iVar2 != 0xe);
  param_1[0x72] = 0;
  return;
}



//#### FUNC 00c4c230 size=52 instr=16 vfp=0 callers=0

void FUN_00c4c230(void)

{
  int iVar1;
  
  iVar1 = FUN_00c4c1c8();
  if (*DAT_00c4c264 != '\0') {
    *(undefined2 *)(iVar1 + 0xa2) = 20000;
    *(undefined2 *)(iVar1 + 0xb2) = 20000;
    *(undefined2 *)(iVar1 + 0xc2) = 0x14;
    *(undefined2 *)(iVar1 + 0xd2) = 0x14;
    *(undefined2 *)(iVar1 + 0x182) = 20000;
    *(undefined2 *)(iVar1 + 0x192) = 20000;
    *(undefined2 *)(iVar1 + 0x1a2) = 0x14;
    *(undefined2 *)(iVar1 + 0x1b2) = 0x14;
  }
  return;
}



//#### FUNC 00c4c268 size=36 instr=12 vfp=0 callers=0

void FUN_00c4c268(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)FUN_00c4c1c8();
  uVar1 = DAT_00c4c28c;
  *puVar2 = 0x12c0000;
  *(undefined2 *)((int)puVar2 + 0x12) = 600;
  puVar2[8] = uVar1;
  puVar2[0x38] = 0x12c0000;
  *(undefined2 *)((int)puVar2 + 0xf2) = 600;
  puVar2[0x40] = uVar1;
  return;
}



//#### FUNC 00c4c290 size=120 instr=45 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4c290(uint param_1)

{
  param_1 = param_1 & 0xff000000;
  if ((((((param_1 == 0x1000000) || (param_1 == 0x2000000)) || (param_1 == 0x3000000)) ||
       ((param_1 == 0x4000000 || (param_1 == 0x5000000)))) ||
      ((param_1 == 0x6000000 || ((param_1 == 0x7000000 || (param_1 == 0x8000000)))))) ||
     ((param_1 == 0x9000000 || (param_1 == 0xa000000)))) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  FUN_00c49964();
  return;
}



//#### FUNC 00c4c308 size=132 instr=52 vfp=0 callers=1

undefined4 FUN_00c4c308(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = param_1 & 0xff000000;
  if (uVar2 == 0x1000000) {
    if ((param_1 & 0x18) == 0) {
      uVar1 = DAT_00c4c390;
      if ((param_1 & 4) == 0) {
        uVar1 = DAT_00c4c38c;
      }
    }
    else {
      uVar1 = DAT_00c4c394;
    }
  }
  else if (uVar2 == 0x2000000) {
    uVar1 = DAT_00c4c398;
  }
  else if (uVar2 == 0x3000000) {
    uVar1 = DAT_00c4c39c;
  }
  else if (uVar2 == 0x4000000) {
    uVar1 = DAT_00c4c3a0;
  }
  else if (uVar2 == 0x5000000) {
    uVar1 = DAT_00c4c3a4;
  }
  else if (uVar2 == 0x6000000) {
    uVar1 = DAT_00c4c3a8;
  }
  else if (uVar2 == 0x7000000) {
    uVar1 = DAT_00c4c3ac;
  }
  else if (uVar2 == 0x8000000) {
    uVar1 = DAT_00c4c3b0;
  }
  else if (uVar2 == 0x9000000) {
    uVar1 = DAT_00c4c3b4;
  }
  else if (uVar2 == 0xa000000) {
    uVar1 = DAT_00c4c3b8;
  }
  else {
    uVar1 = FUN_00c49968();
  }
  return uVar1;
}



//#### FUNC 00c4c3bc size=112 instr=44 vfp=0 callers=1

undefined4 FUN_00c4c3bc(uint param_1)

{
  undefined4 uVar1;
  
  param_1 = param_1 & 0xff000000;
  if (param_1 == 0x1000000) {
    uVar1 = DAT_00c4c42c;
  }
  else if (param_1 == 0x2000000) {
    uVar1 = DAT_00c4c430;
  }
  else if (param_1 == 0x3000000) {
    uVar1 = DAT_00c4c434;
  }
  else if (param_1 == 0x4000000) {
    uVar1 = DAT_00c4c438;
  }
  else if (param_1 == 0x5000000) {
    uVar1 = DAT_00c4c43c;
  }
  else if (param_1 == 0x6000000) {
    uVar1 = DAT_00c4c440;
  }
  else if (param_1 == 0x7000000) {
    uVar1 = DAT_00c4c444;
  }
  else if (param_1 == 0x8000000) {
    uVar1 = DAT_00c4c448;
  }
  else if (param_1 == 0x9000000) {
    uVar1 = DAT_00c4c44c;
  }
  else if (param_1 == 0xa000000) {
    uVar1 = DAT_00c4c450;
  }
  else {
    uVar1 = FUN_00c4996c();
  }
  return uVar1;
}



//#### FUNC 00c4c454 size=112 instr=44 vfp=0 callers=1

undefined4 FUN_00c4c454(uint param_1)

{
  undefined4 uVar1;
  
  param_1 = param_1 & 0xff000000;
  if (param_1 == 0x1000000) {
    uVar1 = DAT_00c4c4c4;
  }
  else if (param_1 == 0x2000000) {
    uVar1 = DAT_00c4c4c8;
  }
  else if (param_1 == 0x3000000) {
    uVar1 = DAT_00c4c4cc;
  }
  else if (param_1 == 0x4000000) {
    uVar1 = DAT_00c4c4d0;
  }
  else if (param_1 == 0x5000000) {
    uVar1 = DAT_00c4c4d4;
  }
  else if (param_1 == 0x6000000) {
    uVar1 = DAT_00c4c4d8;
  }
  else if (param_1 == 0x7000000) {
    uVar1 = DAT_00c4c4dc;
  }
  else if (param_1 == 0x8000000) {
    uVar1 = DAT_00c4c4e0;
  }
  else if (param_1 == 0x9000000) {
    uVar1 = DAT_00c4c4e4;
  }
  else if (param_1 == 0xa000000) {
    uVar1 = DAT_00c4c4e8;
  }
  else {
    uVar1 = FUN_00c49970();
  }
  return uVar1;
}



//#### FUNC 00c4c4ec size=70 instr=30 vfp=0 callers=2

undefined1 * FUN_00c4c4ec(undefined4 *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined1 *)func_0x00035300(0x38);
  if (puVar1 != (undefined1 *)0x0) {
    uVar3 = *param_1;
    *puVar1 = *(undefined1 *)(param_1 + 1);
    *(undefined4 *)(puVar1 + 0x18) = DAT_00c4c534;
    *(undefined4 *)(puVar1 + 8) = uVar3;
    *(undefined4 *)(puVar1 + 0x14) = param_2;
    uVar2 = FUN_00c4c290(uVar3);
    *(undefined4 *)(puVar1 + 0x10) = uVar2;
    uVar2 = FUN_00c4c308(uVar3);
    *(undefined4 *)(puVar1 + 0x1c) = uVar2;
    uVar2 = FUN_00c4c3bc(uVar3);
    *(undefined4 *)(puVar1 + 0x20) = uVar2;
    uVar2 = FUN_00c4c454(uVar3);
    *(undefined4 *)(puVar1 + 0x24) = uVar2;
    puVar1[2] = 0;
  }
  return puVar1;
}



//#### FUNC 00c4c538 size=32 instr=14 vfp=0 callers=1

void FUN_00c4c538(int param_1)

{
  int iVar1;
  
  while (param_1 != 0) {
    iVar1 = *(int *)(param_1 + 0x34);
    if (*(int *)(param_1 + 0x10) != 0) {
      func_0x0003537c();
      *(undefined4 *)(param_1 + 0x10) = 0;
    }
    func_0x0003537c(param_1);
    param_1 = iVar1;
  }
  return;
}



//#### FUNC 00c4c558 size=138 instr=55 vfp=0 callers=2

int FUN_00c4c558(undefined4 param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = func_0x00068cce(0x20);
  if (iVar2 == 0) {
LAB_00c4c56c:
    iVar2 = 0;
  }
  else {
    iVar3 = func_0x000094a8(1,0,3);
    *(int *)(iVar2 + 0x18) = iVar3;
    if (iVar3 == 0) {
      func_0x00068cca(iVar2);
      return 0;
    }
    thunk_FUN_00c46616();
    if (param_3 != 0) {
      iVar3 = FUN_00c4c4ec(param_2,iVar2);
      if (iVar3 == 0) goto LAB_00c4c56c;
      iVar6 = iVar3;
      for (iVar5 = 1; iVar5 < param_3; iVar5 = iVar5 + 1) {
        iVar4 = FUN_00c4c4ec(param_2 + iVar5 * 8,iVar2);
        if (iVar4 == 0) goto LAB_00c4c56c;
        *(int *)(iVar6 + 0x34) = iVar4;
        iVar6 = iVar4;
      }
      *(undefined4 *)(iVar6 + 0x34) = 0;
      *(int *)(iVar2 + 0x10) = iVar3;
    }
    thunk_FUN_00c46616();
    func_0x00009a54(*(undefined4 *)(iVar2 + 0x18));
    *(char *)(iVar2 + 0xd) = (char)param_1;
    uVar1 = FUN_00c4992c(param_1);
    *(undefined1 *)(iVar2 + 0x1c) = uVar1;
  }
  return iVar2;
}



//#### FUNC 00c4c5e2 size=30 instr=11 vfp=0 callers=2

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4c5e2(int param_1)

{
  if (param_1 != 0) {
    FUN_00c4c538(*(undefined4 *)(param_1 + 0x10));
    func_0x000097fc(*(undefined4 *)(param_1 + 0x18));
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4c600 size=8 instr=4 vfp=0 callers=14

int FUN_00c4c600(int param_1,int param_2)

{
  if (param_2 << 0x12 < 0) {
    param_1 = param_1 >> 1;
  }
  return param_1;
}



//#### FUNC 00c4c608 size=24 instr=12 vfp=0 callers=11

int FUN_00c4c608(int param_1,int param_2)

{
  if (param_2 << 0x11 < 0) {
    if (param_1 == 2) {
      param_1 = 1;
    }
    return param_1;
  }
  if ((param_2 << 0x10 < 0) && (param_1 == 1)) {
    param_1 = 2;
  }
  return param_1;
}



//#### FUNC 00c4c620 size=2 instr=1 vfp=0 callers=2

void FUN_00c4c620(void)

{
  return;
}



//#### FUNC 00c4c622 size=24 instr=12 vfp=0 callers=10

int FUN_00c4c622(int param_1,int param_2)

{
  if (param_2 << 0xf < 0) {
    if (param_1 == 0x20) {
      param_1 = 0x10;
    }
    return param_1;
  }
  if ((param_2 << 0xe < 0) && (param_1 == 0x10)) {
    param_1 = 0x20;
  }
  return param_1;
}



//#### FUNC 00c4c63c size=1492 instr=538 vfp=24 callers=2

undefined4 FUN_00c4c63c(int param_1,undefined4 *param_2)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  char cVar9;
  undefined1 uVar10;
  undefined2 uVar11;
  undefined4 uVar12;
  int iVar13;
  short *psVar14;
  undefined4 *puVar15;
  char *pcVar16;
  uint uVar17;
  uint uVar18;
  int *piVar19;
  int iVar20;
  uint uVar21;
  uint in_fpscr;
  float fVar22;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  piVar2 = DAT_00c4c92c;
  cVar1 = *(char *)(param_1 + 0xd);
  iVar20 = (int)cVar1;
  func_0x0080a26c();
  pcVar16 = *(char **)(param_1 + 0x10);
  thunk_FUN_00c46616();
  do {
    if (pcVar16 == (char *)0x0) {
      func_0x0080a29a(param_1);
      cVar1 = *(char *)(param_2 + 2);
      *(char *)(param_1 + 0xb) = cVar1;
      if (cVar1 != '\0') {
        FUN_00c4adc4(DAT_00c4c8f4);
        *(int *)(DAT_00c4c8f8 + 4) = param_1;
        func_0x00804654(0);
        func_0x00804638();
      }
      *(undefined1 *)(param_1 + 0xe) = 1;
      if (*(char *)(param_1 + 0xd) == '\x01') {
        if (*(ushort *)(param_1 + 8) < 0x18) {
          uVar10 = FUN_00c4d004(2);
        }
        else {
          iVar20 = FUN_00c4cfe8();
          uVar10 = iVar20 == 0;
        }
        *(undefined1 *)(param_1 + 10) = uVar10;
        if (*(char *)(param_1 + 10) != '\0') {
          FUN_00c49aa8();
          *(undefined1 *)(param_1 + 10) = 0;
        }
      }
      return 0;
    }
    uVar21 = *(uint *)(pcVar16 + 8);
    uVar18 = uVar21 & 0xff000000;
    uVar17 = uVar21 & 0xffff00;
    if ((*pcVar16 == '\x01') && (*(int *)(param_1 + 0x14) == 0)) {
      uVar12 = func_0x00035300((int)(short)(ushort)*(byte *)(param_2 + 1) *
                               (int)(short)(ushort)*(byte *)((int)param_2 + 5) *
                               (uint)*(ushort *)((int)param_2 + 6));
      *(undefined4 *)(param_1 + 0x14) = uVar12;
    }
    piVar19 = DAT_00c4ccb0;
    piVar8 = DAT_00c4ccac;
    piVar7 = DAT_00c4cca8;
    piVar6 = DAT_00c4c93c;
    piVar5 = DAT_00c4c938;
    piVar4 = DAT_00c4c934;
    piVar3 = DAT_00c4c930;
    if (uVar18 == 0x1000000) {
      local_3c = FUN_00c4c600(*param_2,uVar17);
      cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
      local_40._0_2_ = CONCAT11(cVar9 + -1,(undefined1)local_40);
      uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
      local_40._0_3_ = CONCAT12(uVar10,(undefined2)local_40);
      local_40 = CONCAT31(local_40._1_3_,1);
      iVar13 = func_0x0006460a(&local_40);
      *(int *)(pcVar16 + 0xc) = iVar13;
      if (iVar13 != 0) {
        *(undefined4 *)(pcVar16 + 0x28) = DAT_00c4c8fc;
        *(undefined4 *)(pcVar16 + 0x2c) = DAT_00c4c900;
        uVar17 = DAT_00c4c904;
LAB_00c4c726:
        uVar17 = uVar17 | 1;
LAB_00c4c78a:
        *(uint *)(pcVar16 + 0x30) = uVar17;
      }
    }
    else if (uVar18 == 0x2000000) {
      if (*DAT_00c4c930 != 0) {
        local_3c = FUN_00c4c600(*param_2,uVar17);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_40._0_2_ = CONCAT11(cVar9 + -1,(undefined1)local_40);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_3_ = CONCAT12(uVar10,(undefined2)local_40);
        local_40 = CONCAT13(5,(undefined3)local_40);
        local_40 = CONCAT31(local_40._1_3_,1);
        iVar13 = (**(code **)*piVar3)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4c908;
          piVar19 = piVar3;
LAB_00c4c77e:
          *(undefined4 *)(pcVar16 + 0x28) = uVar12;
          iVar13 = *piVar19;
LAB_00c4c784:
          uVar17 = *(uint *)(iVar13 + 0xc);
          *(undefined4 *)(pcVar16 + 0x2c) = *(undefined4 *)(iVar13 + 8);
          goto LAB_00c4c78a;
        }
      }
    }
    else if (uVar18 == 0xa000000) {
      if (*DAT_00c4c934 != 0) {
        uVar11 = FUN_00c4c600(*param_2,uVar17);
        local_40 = CONCAT22(local_40._2_2_,uVar11);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_40 = CONCAT13(cVar9 + -1,(undefined3)local_40);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_3_ = CONCAT12(uVar10,(undefined2)local_40);
        iVar13 = (**(code **)*piVar4)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4c90c;
          piVar19 = piVar4;
          goto LAB_00c4c77e;
        }
      }
    }
    else if (uVar18 == 0x3000000) {
      uVar11 = FUN_00c4c600(*param_2,uVar17);
      local_40 = CONCAT22(uVar11,(undefined2)local_40);
      uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
      local_40 = CONCAT31(local_40._1_3_,uVar10);
      cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
      local_40._0_2_ = CONCAT11(cVar9 + -1,(undefined1)local_40);
      iVar13 = func_0x00063ecc(&local_40);
      *(int *)(pcVar16 + 0xc) = iVar13;
      if (iVar13 != 0) {
        *(undefined4 *)(pcVar16 + 0x28) = DAT_00c4c910;
        *(undefined4 *)(pcVar16 + 0x2c) = DAT_00c4c914;
        uVar17 = DAT_00c4c918;
        goto LAB_00c4c726;
      }
    }
    else if (uVar18 == 0x4000000) {
      if (*DAT_00c4c938 != 0) {
        uVar11 = FUN_00c4c600(*param_2,uVar17);
        local_40 = CONCAT22(local_40._2_2_,uVar11);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_3_ = CONCAT12(uVar10,(undefined2)local_40);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_3c = CONCAT22(CONCAT11(local_3c._3_1_,cVar1),*DAT_00c4c91c);
        local_38 = DAT_00c4c920;
        local_40 = CONCAT13(cVar9 + -1,(undefined3)local_40);
        local_34 = param_1;
        iVar13 = (**(code **)*piVar5)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4c924;
          piVar19 = piVar5;
          goto LAB_00c4c77e;
        }
      }
    }
    else if (uVar18 == 0x9000000) {
      if (*DAT_00c4c93c != 0) {
        uVar11 = FUN_00c4c600(*param_2,uVar17);
        local_40 = CONCAT22(local_40._2_2_,uVar11);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_3_ = CONCAT12(uVar10,(undefined2)local_40);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_3c._0_3_ = CONCAT12(cVar1,200);
        local_38 = DAT_00c4c920;
        local_40 = CONCAT13(cVar9 + -1,(undefined3)local_40);
        local_34 = param_1;
        iVar13 = (**(code **)*piVar6)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4c928;
          piVar19 = piVar6;
          goto LAB_00c4c77e;
        }
      }
    }
    else if (uVar18 == 0x5000000) {
      if (*DAT_00c4cca8 != 0) {
        local_40 = FUN_00c4c600(*param_2,uVar17);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_3c = CONCAT31(local_3c._1_3_,uVar10);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_34 = CONCAT31(local_34._1_3_,cVar1);
        local_38 = CONCAT31(local_38._1_3_,*(undefined1 *)(DAT_00c4cc64 + iVar20));
        local_38 = CONCAT22(100,(undefined2)local_38);
        local_30 = DAT_00c4cc68;
        local_3c._0_2_ = CONCAT11(cVar9 + -1,(undefined1)local_3c);
        local_3c = CONCAT22(CONCAT11(*(undefined1 *)(DAT_00c4cc60 + iVar20),
                                     *(undefined1 *)(DAT_00c4cc5c + iVar20)),(undefined2)local_3c);
        local_2c = param_1;
        iVar13 = (**(code **)*piVar7)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4cc6c;
          piVar19 = piVar7;
          goto LAB_00c4c77e;
        }
        pcVar16[0x28] = '\0';
        pcVar16[0x29] = '\0';
        pcVar16[0x2a] = '\0';
        pcVar16[0x2b] = '\0';
      }
    }
    else if (uVar18 == 0x8000000) {
      if (*DAT_00c4ccac != 0) {
        iVar13 = *(int *)(pcVar16 + 0x10);
        local_40 = FUN_00c4c600(*param_2,uVar17);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_3c = CONCAT31(local_3c._1_3_,uVar10);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        uVar12 = local_3c;
        uVar10 = local_3c._3_1_;
        local_3c = CONCAT13(local_3c._3_1_,0x10000);
        local_3c._0_1_ = (undefined1)uVar12;
        local_3c._0_2_ = CONCAT11(cVar9 + -1,(undefined1)local_3c);
        local_38 = DAT_00c4cc68;
        if (iVar13 != 0) {
          local_3c._0_3_ = CONCAT12(*(undefined1 *)(iVar13 + 9),(undefined2)local_3c);
          local_3c = CONCAT13(uVar10,(undefined3)local_3c);
        }
        local_34 = param_1;
        iVar13 = (**(code **)*piVar8)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4cc70;
          piVar19 = piVar8;
          goto LAB_00c4c77e;
        }
      }
    }
    else if (uVar18 == 0x6000000) {
      if (*piVar2 != 0) {
        if (iVar20 == 0) {
          psVar14 = DAT_00c4cc7c;
        }
        else {
          psVar14 = DAT_00c4cc74;
        }
        local_3c = CONCAT22(local_3c._2_2_,(short)((*psVar14 + 7) / 8 << 3));
        uVar11 = FUN_00c4c620(*(undefined2 *)((int)param_2 + 6),uVar17);
        local_3c = CONCAT22(uVar11,(undefined2)local_3c);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_2_ = CONCAT11(uVar10,(undefined1)local_40);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_40 = CONCAT31(local_40._1_3_,cVar9 + -1);
        local_38 = FUN_00c4c600(*param_2,uVar17);
        local_34 = CONCAT31(local_34._1_3_,cVar1);
        local_40._0_3_ = CONCAT12(*DAT_00c4cc78,(undefined2)local_40);
        local_30 = DAT_00c4cc68;
        local_2c = param_1;
        iVar13 = (**(code **)*piVar2)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          iVar13 = *piVar2;
          *(undefined4 *)(pcVar16 + 0x28) = *(undefined4 *)(iVar13 + 4);
          goto LAB_00c4c784;
        }
      }
    }
    else if (uVar18 == 0x7000000) {
      if (*DAT_00c4ccb0 != 0) {
        uVar11 = FUN_00c4c620(*(undefined2 *)((int)param_2 + 6),uVar17);
        local_40 = CONCAT22(uVar11,(undefined2)local_40);
        uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
        local_40._0_2_ = CONCAT11(uVar10,(undefined1)local_40);
        cVar9 = FUN_00c4c622((uint)*(byte *)((int)param_2 + 5) << 3,uVar17);
        local_40 = CONCAT31(local_40._1_3_,cVar9 + -1);
        local_3c = FUN_00c4c600(*param_2,uVar17);
        local_38 = CONCAT31(local_38._1_3_,cVar1);
        local_34 = DAT_00c4cc68;
        local_30 = param_1;
        iVar13 = (**(code **)*piVar19)(&local_40);
        *(int *)(pcVar16 + 0xc) = iVar13;
        if (iVar13 != 0) {
          uVar12 = DAT_00c4cc80;
          goto LAB_00c4c77e;
        }
      }
    }
    else {
      if (uVar18 == 0x16000000) {
        *(undefined4 *)(pcVar16 + 0x28) = DAT_00c4cc84;
        uVar11 = 10;
      }
      else {
        if (uVar18 == 0xb000000) {
          uVar12 = DAT_00c4cc88;
          goto LAB_00c4cb38;
        }
        if (uVar18 == 0x10000000) {
          *(undefined4 *)(pcVar16 + 0x28) = DAT_00c4cc8c;
          uVar12 = FUN_00c4c600(*param_2,uVar17);
          fVar22 = (float)VectorSignedToFloat(uVar12,(byte)(in_fpscr >> 0x16) & 3);
          uVar12 = VectorFloatToUnsigned((fVar22 + fVar22) / DAT_00c4cc90,3);
          *(short *)(pcVar16 + 4) = (short)uVar12;
          if (uVar17 == 0x100) {
            pcVar16[1] = '\x01';
          }
          goto LAB_00c4c78c;
        }
        if (uVar18 == 0x12000000) {
          *(undefined4 *)(pcVar16 + 0x28) = DAT_00c4cc94;
          uVar12 = FUN_00c4c600(*param_2,uVar17);
          fVar22 = (float)VectorSignedToFloat(uVar12,(byte)(in_fpscr >> 0x16) & 3);
          uVar12 = VectorFloatToUnsigned(fVar22 / DAT_00c4cc90,3);
          uVar11 = (undefined2)uVar12;
          goto LAB_00c4cb2c;
        }
        if (uVar18 == 0x11000000) {
          uVar10 = FUN_00c4c608(*(undefined1 *)(param_2 + 1),uVar17);
          piVar3 = DAT_00c4cc98;
          local_40 = CONCAT31(local_40._1_3_,uVar10);
          local_3c = FUN_00c4c600(*param_2,uVar17);
          local_2c = 0;
          if ((uVar21 & 0x1000) != 0) {
            local_2c = DAT_00c4cc9c;
          }
          local_38 = 0xfa;
          local_40._0_2_ = CONCAT11(0x1f,(undefined1)local_40);
          puVar15 = (undefined4 *)*piVar3;
          local_34 = DAT_00c4cc68;
          local_30 = param_1;
          if (puVar15 != (undefined4 *)0x0) {
            iVar13 = (*(code *)*puVar15)(&local_40);
            *(int *)(pcVar16 + 0xc) = iVar13;
            if (iVar13 != 0) {
              iVar13 = *piVar3;
              fVar22 = (float)VectorSignedToFloat(local_3c,(byte)(in_fpscr >> 0x16) & 3);
              *(undefined4 *)(pcVar16 + 0x28) = *(undefined4 *)(iVar13 + 4);
              uVar12 = *(undefined4 *)(iVar13 + 0xc);
              *(undefined4 *)(pcVar16 + 0x2c) = *(undefined4 *)(iVar13 + 8);
              fVar22 = fVar22 * 5.0;
              *(undefined4 *)(pcVar16 + 0x30) = uVar12;
              goto LAB_00c4cc26;
            }
          }
          goto LAB_00c4c78c;
        }
        if (uVar18 == 0xe000000) {
          uVar12 = DAT_00c4cca0;
        }
        else {
          if (uVar18 != 0xf000000) {
            FUN_00c49934(pcVar16,param_2);
            goto LAB_00c4c78c;
          }
          uVar12 = DAT_00c4cca4;
        }
LAB_00c4cb38:
        *(undefined4 *)(pcVar16 + 0x28) = uVar12;
        uVar12 = FUN_00c4c600(*param_2,uVar17);
        fVar22 = (float)VectorSignedToFloat(uVar12,(byte)(in_fpscr >> 0x16) & 3);
        fVar22 = fVar22 + fVar22;
LAB_00c4cc26:
        uVar12 = VectorFloatToUnsigned(fVar22 / DAT_00c4cc90,3);
        uVar11 = (undefined2)uVar12;
      }
LAB_00c4cb2c:
      *(undefined2 *)(pcVar16 + 4) = uVar11;
    }
LAB_00c4c78c:
    thunk_FUN_00c46616();
    if (*(code **)(pcVar16 + 0x24) != (code *)0x0) {
      (**(code **)(pcVar16 + 0x24))(*(undefined4 *)(pcVar16 + 0x10));
    }
    pcVar16 = *(char **)(pcVar16 + 0x34);
  } while( true );
}



//#### FUNC 00c4ccb4 size=46 instr=21 vfp=0 callers=3

void FUN_00c4ccb4(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    for (iVar1 = *(int *)(param_1 + 0x10); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x34)) {
      if ((*(int *)(iVar1 + 0xc) != 0) && (*(code **)(iVar1 + 0x30) != (code *)0x0)) {
        (**(code **)(iVar1 + 0x30))();
        *(undefined4 *)(iVar1 + 0x28) = 0;
        *(undefined4 *)(iVar1 + 0x2c) = 0;
        *(undefined4 *)(iVar1 + 0xc) = 0;
        *(undefined4 *)(iVar1 + 0x30) = 0;
      }
    }
    if (*(int *)(param_1 + 0x14) != 0) {
      func_0x0003537c();
      *(undefined4 *)(param_1 + 0x14) = 0;
    }
  }
  return;
}



//#### FUNC 00c4ce94 size=6 instr=2 vfp=0 callers=2

void FUN_00c4ce94(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  *param_1 = param_3;
  param_1[1] = param_2;
  return;
}



//#### FUNC 00c4ce9a size=60 instr=25 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c4cece: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4ced2) */

void FUN_00c4ce9a(int param_1)

{
  int iVar1;
  
  if (((param_1 != 0) && (*(char *)(param_1 + 0xb) != '\0')) && (*(char *)(param_1 + 0x1c) != '\0'))
  {
    if (*(char *)(param_1 + 0xe) != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    do {
      iVar1 = func_0x00804638();
      if (iVar1 == 3) {
        halt_baddata();
      }
    } while (iVar1 != 4);
    *(undefined1 *)(param_1 + 0xe) = 1;
  }
  return;
}



//#### FUNC 00c4ced8 size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4ced8(void)

{
  return *(undefined4 *)(_DAT_00c4cee0 + 4);
}



//#### FUNC 00c4cee4 size=6 instr=3 vfp=0 callers=8

undefined4 FUN_00c4cee4(void)

{
  return *(undefined4 *)(DAT_00c4ceec + 0x20);
}



//#### FUNC 00c4cefc size=6 instr=3 vfp=0 callers=1

undefined4 FUN_00c4cefc(void)

{
  return *(undefined4 *)(DAT_00c4cf04 + 0x10);
}



//#### FUNC 00c4cf08 size=6 instr=3 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4cf08(void)

{
  return *(undefined4 *)(_DAT_00c4cf10 + 0x14);
}



//#### FUNC 00c4cf14 size=6 instr=3 vfp=0 callers=3

undefined4 FUN_00c4cf14(void)

{
  return *(undefined4 *)(DAT_00c4cf1c + 0x18);
}



//#### FUNC 00c4cf20 size=6 instr=3 vfp=0 callers=3

undefined4 FUN_00c4cf20(void)

{
  return *(undefined4 *)(DAT_00c4cf28 + 0x1c);
}



//#### FUNC 00c4cf74 size=8 instr=3 vfp=0 callers=2

undefined1 FUN_00c4cf74(void)

{
  return *(undefined1 *)(DAT_00c4cf7c + 0x44);
}



//#### FUNC 00c4cf80 size=32 instr=13 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4cf80(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(_DAT_00c4cfa0 + 0x14);
  *(undefined1 *)(_DAT_00c4cfa0 + 0x45) = param_1;
  if (iVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00c4cf98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar1 + 0xc))(iVar1,0);
  return;
}



//#### FUNC 00c4cfa4 size=8 instr=3 vfp=0 callers=1

undefined1 FUN_00c4cfa4(void)

{
  return *(undefined1 *)(DAT_00c4cfac + 0x41);
}



//#### FUNC 00c4cfb0 size=28 instr=12 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4cfb0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = _DAT_00c4cfcc;
  iVar2 = func_0x00009a94(*(undefined4 *)(_DAT_00c4cfcc + 0x38),0,param_3,param_4,param_4);
  if (iVar2 == 1) {
    *(undefined4 *)(iVar1 + 0x3c) = param_1;
    uVar3 = 0;
  }
  else {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}



//#### FUNC 00c4cfd0 size=20 instr=9 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4cfd0(int param_1)

{
  if (*(int *)(_DAT_00c4cfe4 + 0x3c) == param_1) {
    *(undefined4 *)(_DAT_00c4cfe4 + 0x3c) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4cfe8 size=24 instr=11 vfp=0 callers=3

bool FUN_00c4cfe8(uint param_1)

{
  bool bVar1;
  
  bVar1 = (*(uint *)(DAT_00c4d000 + 0x24) & param_1) == 0;
  if (bVar1) {
    *(uint *)(DAT_00c4d000 + 0x24) = *(uint *)(DAT_00c4d000 + 0x24) | param_1;
  }
  return !bVar1;
}



//#### FUNC 00c4d004 size=24 instr=11 vfp=0 callers=2

bool FUN_00c4d004(uint param_1)

{
  bool bVar1;
  
  bVar1 = (*(uint *)(DAT_00c4d01c + 0x24) & param_1) != 0;
  if (bVar1) {
    *(uint *)(DAT_00c4d01c + 0x24) = *(uint *)(DAT_00c4d01c + 0x24) & ~param_1;
  }
  return bVar1;
}



//#### FUNC 00c4d020 size=12 instr=6 vfp=0 callers=1

undefined1 FUN_00c4d020(uint param_1)

{
  undefined1 uVar1;
  
  if (param_1 < 0xc) {
    uVar1 = *(undefined1 *)(DAT_00c4d02c + param_1);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//#### FUNC 00c4d0aa size=116 instr=50 vfp=0 callers=2

void FUN_00c4d0aa(undefined4 param_1)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = 0x29;
    break;
  case 2:
    goto switchD_00c4d038_caseD_2;
  case 3:
    uVar1 = 0x27;
    break;
  case 5:
    FUN_00c3e3a4(1,0x29,1);
  case 1:
    uVar1 = 0x2a;
    break;
  case 6:
    uVar1 = 0x29;
    goto LAB_00c4d06a;
  case 7:
    uVar1 = 0x2a;
LAB_00c4d06a:
    FUN_00c3e3a4(1,uVar1,1);
switchD_00c4d038_caseD_2:
    uVar1 = 0x2b;
    break;
  case 8:
    FUN_00c3e3a4(1,0x27,1);
  case 4:
    uVar1 = 0x28;
    break;
  case 9:
    uVar1 = 0x32;
    break;
  case 0xb:
    FUN_00c3e3a4(1,0x32,1);
  case 10:
    uVar1 = 0x33;
    break;
  default:
    return;
  }
  FUN_00c3e3a4(1,uVar1,1);
  return;
}



//#### FUNC 00c4d0b0 size=6 instr=2 vfp=0 callers=5

void FUN_00c4d0b0(undefined4 param_1)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = 0x29;
    break;
  case 2:
    goto switchD_00c4d038_caseD_2;
  case 3:
    uVar1 = 0x27;
    break;
  case 5:
    FUN_00c3e3a4(1,0x29,0);
  case 1:
    uVar1 = 0x2a;
    break;
  case 6:
    uVar1 = 0x29;
    goto LAB_00c4d06a;
  case 7:
    uVar1 = 0x2a;
LAB_00c4d06a:
    FUN_00c3e3a4(1,uVar1,0);
switchD_00c4d038_caseD_2:
    uVar1 = 0x2b;
    break;
  case 8:
    FUN_00c3e3a4(1,0x27,0);
  case 4:
    uVar1 = 0x28;
    break;
  case 9:
    uVar1 = 0x32;
    break;
  case 0xb:
    FUN_00c3e3a4(1,0x32,0);
  case 10:
    uVar1 = 0x33;
    break;
  default:
    return;
  }
  FUN_00c3e3a4(1,uVar1,0);
  return;
}



//#### FUNC 00c4d104 size=8 instr=3 vfp=0 callers=2

undefined1 FUN_00c4d104(void)

{
  return *(undefined1 *)(DAT_00c4d10c + 0x46);
}



//#### FUNC 00c4d1d4 size=50 instr=19 vfp=0 callers=1

uint FUN_00c4d1d4(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = DAT_00c4d208;
  uVar2 = *(byte *)(DAT_00c4d208 + 0x48) & 1;
  if ((*(byte *)(DAT_00c4d208 + 0x48) & 1) != 0) {
    iVar3 = FUN_00c4623e();
    *(int *)(iVar1 + 0x20) = iVar3;
    if (iVar3 == 0) {
      uVar2 = 0xffffffff;
    }
    else {
      FUN_00c46120(iVar3,4,1);
      FUN_00c46120(*(undefined4 *)(iVar1 + 0x20),1);
      uVar2 = 0;
    }
  }
  return uVar2;
}



//#### FUNC 00c4d20c size=84 instr=37 vfp=0 callers=6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d20c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iStack_14;
  
  iVar3 = *(int *)(_DAT_00c4d260 + 0x14);
  if (iVar3 != 0) {
    iStack_14 = param_2;
    (**(code **)(iVar3 + 0xc))(iVar3,6,param_1,*(code **)(iVar3 + 0xc),param_1);
    (**(code **)(iVar3 + 0xc))(iVar3,7,1);
    func_0x0000f1b6();
    iVar1 = func_0x0000f1a8();
    while( true ) {
      func_0x0000f1b6();
      iVar2 = func_0x0000f1a8();
      if (param_1 + 0x14U <= (uint)(iVar2 - iVar1)) break;
      (**(code **)(iVar3 + 0xc))(iVar3,8,&iStack_14);
      if (iStack_14 != 0) {
        return;
      }
      func_0x0000f250(0x14);
    }
  }
  return;
}



//#### FUNC 00c4d264 size=34 instr=16 vfp=0 callers=6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d264(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(_DAT_00c4d288 + 0x14);
  if (iVar1 == 0) {
    return;
  }
  (**(code **)(iVar1 + 0xc))(iVar1,4,param_1);
                    /* WARNING: Could not recover jumptable at 0x00c4d282. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar1 + 0xc))(iVar1,7,0);
  return;
}



//#### FUNC 00c4d2bc size=294 instr=114 vfp=0 callers=1

undefined4
FUN_00c4d2bc(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  undefined1 local_24 [4];
  undefined4 local_20;
  undefined1 local_1c;
  
  piVar1 = DAT_00c4d3e4;
  DAT_00c4d3e4[0xc] = *param_1;
  *(byte *)(piVar1 + 0x12) = *(byte *)(piVar1 + 0x12) & 0xfe | *(byte *)(param_1 + 1) & 1;
  piVar1[0xd] = param_1[2];
  piVar1[0x10] = 0x64646464;
  *(undefined2 *)(piVar1 + 0x11) = 0x6464;
  FUN_00c46736();
  iVar2 = func_0x000094a8(1,0,3);
  piVar1[0xe] = iVar2;
  func_0x00009a54();
  iVar2 = FUN_00c22d7c(0);
  piVar1[2] = iVar2;
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  iVar2 = FUN_00c231e0(1);
  piVar1[5] = iVar2;
  if (iVar2 == 0) goto LAB_00c4d330;
  if ((int)((uint)*(byte *)(piVar1 + 0x12) << 0x1f) < 0) {
    iVar2 = FUN_00c231e0(3);
    piVar1[4] = iVar2;
    if (iVar2 != 0) goto LAB_00c4d344;
  }
  else {
    piVar1[4] = iVar2;
LAB_00c4d344:
    iVar2 = FUN_00c22d7c(1);
    piVar1[3] = iVar2;
    iVar2 = FUN_00c4c558(0,param_2,param_3);
    piVar1[6] = iVar2;
    if (iVar2 == 0) {
LAB_00c4d3a0:
      FUN_00c4c5e2(piVar1[7]);
      piVar1[7] = 0;
    }
    else {
      func_0x0080a26c();
      iVar2 = FUN_00c4c558(1,param_4,param_5);
      piVar1[7] = iVar2;
      if (iVar2 != 0) {
        func_0x0080a26c();
        if ((-1 < (int)((uint)*(byte *)(piVar1 + 0x12) << 0x1f)) ||
           (iVar2 = FUN_00c4d1d4(), -1 < iVar2)) {
          iVar2 = FUN_00c2409c();
          piVar1[1] = iVar2;
          if (iVar2 != 0) {
            local_24[0] = 1;
            local_20 = 48000;
            local_1c = 2;
            iVar2 = FUN_00c24006(local_24);
            *piVar1 = iVar2;
            if (iVar2 != 0) {
              return 0;
            }
            FUN_00c240ac(piVar1[1]);
            piVar1[1] = 0;
          }
          if (piVar1[8] != 0) {
            FUN_00c46398();
            piVar1[8] = 0;
          }
        }
        FUN_00c4c5e2(piVar1[6]);
        piVar1[6] = 0;
        goto LAB_00c4d3a0;
      }
    }
    FUN_00c23280(piVar1[4]);
    piVar1[4] = 0;
  }
  FUN_00c23280(piVar1[5]);
  piVar1[5] = 0;
LAB_00c4d330:
  FUN_00c22dc8(piVar1[2]);
  piVar1[2] = 0;
  return 0xffffffff;
}



//#### FUNC 00c4d3e8 size=66 instr=26 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4d3e8(void)

{
  int iVar1;
  undefined4 in_r3;
  
  FUN_00c240e4(*(undefined4 *)(_DAT_00c4d400 + 4),5,1,_DAT_00c4d400,in_r3);
  iVar1 = _DAT_00c4d2b8;
  if (*(int *)(_DAT_00c4d2b8 + 0x20) != 0) {
    FUN_00c4d20c(100);
    FUN_00c46120(*(undefined4 *)(iVar1 + 0x20),2,1);
    FUN_00c46398(*(undefined4 *)(iVar1 + 0x20));
    *(undefined4 *)(iVar1 + 0x20) = 0;
    FUN_00c4d264(100);
  }
  return 0;
}



//#### FUNC 00c4d438 size=54 instr=23 vfp=0 callers=1

void FUN_00c4d438(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = DAT_00c4d470;
  *(undefined1 *)(DAT_00c4d470 + 0x1c) = 0;
  while (*(char *)(iVar1 + 0x1f) != '\0') {
    func_0x0000f250(1);
  }
  while (*(char *)(iVar1 + 0x1e) != '\0') {
    func_0x0000f250(1);
  }
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  piVar2 = DAT_00c4d474;
  if (*DAT_00c4d474 != 0) {
    func_0x0003537c();
    *piVar2 = 0;
  }
  return;
}



//#### FUNC 00c4d478 size=216 instr=71 vfp=0 callers=0

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Possible PIC construction at 0x00c4d4f8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00c4d52e: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00c4d4fc) */
/* WARNING: Removing unreachable block (ram,0x00c4d54c) */
/* WARNING: Removing unreachable block (ram,0x00c4d50e) */
/* WARNING: Removing unreachable block (ram,0x00c4d510) */
/* WARNING: Removing unreachable block (ram,0x00c4d532) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d478(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = _DAT_00c4d550;
  iVar3 = (param_1 >> 8) * 0x208 + _DAT_00c4d550;
  if (*(char *)(iVar3 + 0x55) == '\0') {
    func_0x0001920e();
    *(undefined1 *)(iVar3 + 0x55) = 1;
    func_0x000256e4(*(undefined1 *)(iVar3 + 0x41));
  }
  iVar4 = iVar4 + (param_1 >> 8) * 0x208;
  *(undefined1 *)(iVar4 + 0x52) = 1;
  uVar1 = func_0x0002043c(*(undefined2 *)(iVar4 + 0x22),0xff,*(undefined1 *)(iVar4 + 0x6c));
  uVar2 = func_0x00020484(*(undefined2 *)(iVar4 + 0x22),0xfa,*(undefined1 *)(iVar4 + 0x6f),0xdb,
                          *(undefined1 *)(iVar4 + 0x70),0xfd,*(undefined1 *)(iVar4 + 0x71),param_4);
  *(ushort *)(iVar4 + 0x22) = uVar1 | uVar2;
  func_0x00029900(*(undefined1 *)(iVar4 + 0x41));
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4d554 size=306 instr=109 vfp=0 callers=0

undefined4 FUN_00c4d554(undefined4 param_1,int param_2,uint param_3,undefined4 param_4)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  
  uVar7 = param_3 >> 8;
  uVar2 = func_0x0001fc20(param_3);
  if (uVar2 < 0x27) {
    if (0x23 < uVar2) {
      return 0;
    }
    if (uVar2 != 5) {
      if (uVar2 == 0x20) {
        return 0;
      }
      if (uVar2 == 0) {
        return 0;
      }
      return 2;
    }
    iVar3 = func_0x00806f94();
    iVar6 = DAT_00c4d688;
    if ((iVar3 != 0) && (iVar3 = FUN_00c15994(), iVar3 == 0)) {
      iVar3 = iVar6 + uVar7 * 0x208;
      if (*(char *)(iVar3 + 0x46) == '\0') {
        iVar4 = func_0x000209cc(iVar6 + uVar7 * 0x208 + 100,7);
        if ((iVar4 != 0) && ((int)((uint)*(ushort *)(iVar3 + 0x2c) << 0x1d) < 0)) {
          *(undefined1 *)(iVar3 + 0x43) = *(undefined1 *)(param_2 + 1);
          *(undefined2 *)(iVar3 + 0x136) = *(undefined2 *)(param_2 + 4);
          *(undefined2 *)(iVar3 + 300) = *(undefined2 *)(param_2 + 6);
          *(undefined2 *)(iVar3 + 0x132) = *(undefined2 *)(param_2 + 8);
          *(undefined2 *)(iVar3 + 0x134) = *(undefined2 *)(param_2 + 10);
          *(undefined1 *)(iVar3 + 0x143) = *(undefined1 *)(param_2 + 2);
          uVar1 = func_0x0001fc20(param_3);
          *(undefined1 *)(iVar3 + 0x204) = uVar1;
          func_0x0001b978(param_3,uVar7);
          *(undefined1 *)(iVar3 + 0x143) = *(undefined1 *)(param_2 + 2);
          return 0;
        }
        uVar5 = 0x24;
      }
      else {
        uVar5 = 0xc;
      }
      uVar1 = *(undefined1 *)(uVar7 * 0x208 + iVar6 + 0x43);
      goto LAB_00c4d5ea;
    }
    iVar6 = uVar7 * 0x208 + iVar6;
  }
  else {
    if (uVar2 != 0x33) {
      if (uVar2 == 0x43) {
        iVar6 = uVar7 * 0x208 + DAT_00c4d688;
        func_0x0001fb9c(param_3,*(undefined1 *)(iVar6 + 0x204));
        *(undefined1 *)(iVar6 + 0x43) = *(undefined1 *)(param_2 + 1);
        *(undefined2 *)(iVar6 + 0x136) = *(undefined2 *)(param_2 + 4);
        *(undefined2 *)(iVar6 + 300) = *(undefined2 *)(param_2 + 6);
        *(undefined2 *)(iVar6 + 0x132) = *(undefined2 *)(param_2 + 8);
        *(undefined2 *)(iVar6 + 0x134) = *(undefined2 *)(param_2 + 10);
        *(undefined1 *)(iVar6 + 0x143) = *(undefined1 *)(param_2 + 2);
        uVar1 = func_0x0001fc20(param_3);
        *(undefined1 *)(iVar6 + 0x204) = uVar1;
        func_0x0001b978(param_3,uVar7);
        *(undefined1 *)(iVar6 + 0x143) = *(undefined1 *)(param_2 + 2);
        return 0;
      }
      return 2;
    }
    iVar6 = uVar7 * 0x208 + DAT_00c4d688;
  }
  uVar1 = *(undefined1 *)(iVar6 + 0x43);
  uVar5 = 0;
LAB_00c4d5ea:
  func_0x0001015c(uVar7,0x17,uVar5,uVar1,param_4);
  return 0;
}



//#### FUNC 00c4d68c size=8 instr=2 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */

void FUN_00c4d68c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//#### FUNC 00c4d6b8 size=8 instr=4 vfp=0 callers=0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d6b8(void)

{
                    /* WARNING: Could not recover jumptable at 0x00c4d6be. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*_DAT_00c4d6c0 + 0xc))();
  return;
}



//#### FUNC 00c4d6c4 size=12 instr=5 vfp=0 callers=0

undefined4 FUN_00c4d6c4(void)

{
  func_0x00809608(8);
  return 0;
}



//#### FUNC 00c4d6d0 size=14 instr=7 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d6d0(undefined1 *param_1,undefined1 *param_2)

{
  *param_1 = *_DAT_00c4d6e0;
  *param_2 = *_DAT_00c4d6e4;
  return;
}



//#### FUNC 00c4d6e8 size=10 instr=5 vfp=0 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d6e8(undefined1 param_1,undefined1 param_2)

{
  *_DAT_00c4d6f4 = param_1;
  *_DAT_00c4d6f8 = param_2;
  return;
}



//#### FUNC 00c4d6fc size=32 instr=14 vfp=0 callers=1

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d6fc(int param_1,int param_2)

{
  byte bVar1;
  
  if (param_2 == 0) {
    bVar1 = 0;
  }
  else {
    bVar1 = 2;
  }
  if (param_1 != 0) {
    bVar1 = bVar1 | 1;
  }
  *(byte *)(_DAT_00c4d71c + 2) = bVar1;
  if (*_DAT_00c4d720 != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}



//#### FUNC 00c4d748 size=50 instr=19 vfp=0 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00c4d748(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = func_0x00068c24(_DAT_00c4d77c,0,0xf70,_DAT_00c4d77c,param_1,param_2,param_3,param_4);
  func_0x00008ed0(_DAT_00c4d788,_DAT_00c4d784,0x100,uVar1,7,_DAT_00c4d780,0,0);
  return;
}



//#### FUNC 00c4d790 size=220 instr=76 vfp=17 callers=2

undefined8 FUN_00c4d790(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined4 local_50;
  undefined4 local_4c;
  undefined8 local_48;
  undefined8 local_40;
  undefined4 local_38;
  undefined4 uStack_34;
  int local_30;
  
  pcVar1 = DAT_00c4d880;
  uVar5 = CONCAT44(param_2,param_1);
  uVar6 = FUN_00c4d990();
  if (*pcVar1 == -1) {
    return uVar6;
  }
  iVar2 = FUN_00c4ddfc(param_1,param_2);
  if (iVar2 == 0) {
    return uVar6;
  }
  iVar2 = FUN_00c4963c(param_1,param_2,DAT_00c4d870,DAT_00c4d874);
  local_48 = uVar5;
  local_40 = uVar5;
  if (iVar2 == 0) {
    iVar2 = FUN_00c49600(param_1,param_2,DAT_00c4d878,DAT_00c4d87c);
    if (iVar2 == 0) {
      return uVar6;
    }
    local_38 = 0;
    uStack_34 = 0;
    local_50 = 4;
    local_4c = DAT_00c4d884;
    local_30 = 0;
    if (*pcVar1 != '\x02') goto LAB_00c4d808;
  }
  else {
    local_4c = DAT_00c4d884;
    local_50 = 3;
    local_30 = 0;
    if (*pcVar1 == '\0') {
      local_38 = 0xe0000000;
      uStack_34 = DAT_00c4d888;
    }
    else {
      local_38 = 0;
      uStack_34 = DAT_00c4d88c;
      if (*pcVar1 == '\x02') goto LAB_00c4d862;
    }
LAB_00c4d808:
    local_30 = 0;
    DAT_00c4d884 = local_4c;
    iVar2 = FUN_00c4de0c(&local_50);
    if (iVar2 != 0) goto LAB_00c4d810;
  }
LAB_00c4d862:
  puVar4 = (undefined4 *)FUN_00c4e1d4();
  *puVar4 = 0x22;
LAB_00c4d810:
  if (local_30 != 0) {
    piVar3 = (int *)FUN_00c4e1d4();
    *piVar3 = local_30;
  }
  return CONCAT44(uStack_34,local_38);
}



//#### FUNC 00c4d890 size=236 instr=92 vfp=9 callers=2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_00c4d890(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  longlong lVar5;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined8 uStack_30;
  int iStack_28;
  
  lVar5 = FUN_00c4dcc0();
  cVar1 = *_DAT_00c4d97c;
  if (cVar1 == -1) {
    return lVar5;
  }
  iStack_28 = FUN_00c49650(param_1,param_2,param_1,param_2);
  if (iStack_28 != 0) {
    return lVar5;
  }
  iVar2 = FUN_00c49614(param_1,param_2,0,0);
  if (iVar2 == 0) {
    return lVar5;
  }
  uStack_44 = _DAT_00c4d980;
  uStack_40 = param_1;
  uStack_3c = param_2;
  uStack_38 = param_1;
  uStack_34 = param_2;
  if (cVar1 == '\0') {
    uStack_30 = CONCAT44(_DAT_00c4d984,0xe0000000);
    iVar2 = FUN_00c495ec(param_1,param_2,0,0);
    if (iVar2 == 0) {
LAB_00c4d970:
      uStack_48 = 1;
      iVar2 = FUN_00c4de0c(&uStack_48);
      if (iVar2 == 0) goto LAB_00c4d958;
LAB_00c4d960:
      uStack_30 = FUN_00c4de10(_DAT_00c4d98c);
      goto LAB_00c4d914;
    }
LAB_00c4d90c:
    uStack_48 = 2;
    iVar2 = FUN_00c4de0c(&uStack_48);
    if (iVar2 != 0) goto LAB_00c4d914;
  }
  else {
    uStack_30 = (ulonglong)_DAT_00c4d988 << 0x20;
    iVar2 = FUN_00c495ec(param_1,param_2,0,0);
    if (iVar2 == 0) {
      uStack_48 = 1;
      if (cVar1 != '\x02') goto LAB_00c4d970;
LAB_00c4d958:
      puVar3 = (undefined4 *)FUN_00c4e1d4();
      *puVar3 = 0x21;
      goto LAB_00c4d960;
    }
    uStack_48 = 2;
    if (cVar1 != '\x02') goto LAB_00c4d90c;
  }
  puVar3 = (undefined4 *)FUN_00c4e1d4();
  *puVar3 = 0x22;
LAB_00c4d914:
  if (iStack_28 != 0) {
    piVar4 = (int *)FUN_00c4e1d4();
    *piVar4 = iStack_28;
  }
  return uStack_30;
}



//#### FUNC 00c4d990 size=676 instr=235 vfp=14 callers=1

undefined4 FUN_00c4d990(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  ulonglong in_d0;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined8 local_28;
  
  uVar11 = CONCAT44(uStack_2c,local_30);
  uVar8 = (uint)(in_d0 >> 0x20);
  uVar6 = uVar8 & 0x7fffffff;
  iVar2 = (int)uVar8 >> 0x1f;
  if (DAT_00c4dc98 < uVar6) {
    if (DAT_00c4dc9c < uVar6) {
      if ((in_d0 & 0xfffff00000000) != 0 || (int)in_d0 != 0) {
        uVar3 = func_0x00000160();
        return uVar3;
      }
      if ((longlong)in_d0 < 0) {
LAB_00c4d9c4:
        return (int)DAT_00c4dc38;
      }
      goto LAB_00c4dac6;
    }
    iVar1 = FUN_00c4963c();
    if (iVar1 != 0) {
      uVar3 = func_0x000004cc(DAT_00c4dc90,DAT_00c4dc94);
      return uVar3;
    }
    iVar1 = FUN_00c49600();
    if (iVar1 != 0) goto LAB_00c4d9c4;
LAB_00c4daf4:
    puVar10 = (undefined4 *)(DAT_00c4dcac + iVar2 * -8);
    uVar11 = func_0x000004cc();
    func_0x00000160((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),*puVar10,puVar10[1]);
    iVar2 = FUN_00c4967c();
    uVar12 = func_0x000003f8();
    uVar3 = (undefined4)((ulonglong)uVar12 >> 0x20);
    func_0x000004cc((int)uVar12,uVar3,DAT_00c4dc80,DAT_00c4dc84);
    uVar11 = func_0x0000015c();
    local_28 = func_0x000004cc((int)uVar12,uVar3,DAT_00c4dc88,DAT_00c4dc8c);
LAB_00c4db7e:
    uStack_2c = (undefined4)((ulonglong)uVar11 >> 0x20);
    local_30 = (undefined4)uVar11;
    in_d0 = func_0x0000015c(local_30,uStack_2c,(undefined4)local_28,local_28._4_4_);
  }
  else {
    if (DAT_00c4dca0 < uVar6) {
      if (DAT_00c4dcb0 < uVar6) goto LAB_00c4daf4;
      uVar11 = func_0x0000015c();
      local_28 = *(undefined8 *)(DAT_00c4dcb8 + iVar2 * -8);
      iVar2 = iVar2 * 2 + 1;
      goto LAB_00c4db7e;
    }
    if (DAT_00c4dca4 < uVar6) {
      iVar2 = 0;
      uVar11 = CONCAT44(uStack_2c,local_30);
    }
    else {
      uVar12 = func_0x00000160();
      iVar2 = FUN_00c4963c((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),0,DAT_00c4dca8);
      if (iVar2 != 0) {
        uVar6 = func_0x00000160();
        in_d0 = (ulonglong)uVar6;
        goto LAB_00c4dac6;
      }
      iVar2 = 0;
    }
  }
  uVar9 = (undefined4)(in_d0 >> 0x20);
  uVar7 = (undefined4)in_d0;
  uStack_2c = (undefined4)((ulonglong)uVar11 >> 0x20);
  local_30 = (undefined4)uVar11;
  uVar11 = func_0x000004cc(uVar7,uVar9,uVar7,uVar9);
  uVar4 = (undefined4)((ulonglong)uVar11 >> 0x20);
  uVar3 = (undefined4)uVar11;
  uVar11 = func_0x000004cc(uVar3,uVar4,DAT_00c4dc40,DAT_00c4dc44);
  uVar11 = func_0x0000015c((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),DAT_00c4dc48,DAT_00c4dc4c);
  uVar11 = func_0x000004cc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),uVar3,uVar4);
  uVar11 = func_0x00000160((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),DAT_00c4dc50,DAT_00c4dc54);
  uVar11 = func_0x000004cc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),uVar3,uVar4);
  uVar11 = func_0x0000015c((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),DAT_00c4dc58,DAT_00c4dc5c);
  uVar11 = func_0x000004cc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),uVar3,uVar4);
  uVar11 = func_0x00000160((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),DAT_00c4dc60,DAT_00c4dc64);
  uVar11 = func_0x000004cc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),uVar3,uVar4);
  uVar11 = func_0x0000015c(uVar7,uVar9,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
  uVar4 = (undefined4)((ulonglong)uVar11 >> 0x20);
  uVar3 = (undefined4)uVar11;
  uVar11 = func_0x000004cc(uVar7,uVar9,uVar3,uVar4);
  uVar5 = (undefined4)((ulonglong)uVar11 >> 0x20);
  if (iVar2 == 0) {
    uVar12 = func_0x0000015c(uVar3,uVar4,0,0x40000000);
    uVar11 = func_0x00000720((int)uVar11,uVar5,(int)uVar12,(int)((ulonglong)uVar12 >> 0x20));
    uVar11 = func_0x0000015c((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),uVar7,uVar9);
    uVar3 = func_0x0000015c(0,DAT_00c4dca8,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
    return uVar3;
  }
  uVar12 = func_0x0000015c(0,0x40000000,uVar3,uVar4);
  uVar11 = func_0x00000720((int)uVar11,uVar5,(int)uVar12,(int)((ulonglong)uVar12 >> 0x20));
  uVar11 = func_0x0000015c((undefined4)local_28,local_28._4_4_,(int)uVar11,
                           (int)((ulonglong)uVar11 >> 0x20));
  uVar11 = func_0x0000015c((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),local_30,uStack_2c);
  uVar11 = func_0x0000015c(0,DAT_00c4dca8,(int)uVar11,(int)((ulonglong)uVar11 >> 0x20));
  if (-0x3fe < iVar2) {
    return (int)uVar11;
  }
  uVar6 = func_0x000004cc((int)uVar11,(int)((ulonglong)uVar11 >> 0x20) + (iVar2 + 1000) * 0x100000,0
                          ,0x1700000);
  in_d0 = (ulonglong)uVar6;
LAB_00c4dac6:
  return (int)in_d0;
}



//#### FUNC 00c4dcc0 size=276 instr=99 vfp=11 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4dcc0(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  ulonglong in_d0;
  undefined4 extraout_s1;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  if ((longlong)in_d0 < 0x10000000000000) {
    if ((in_d0 & 0x7fffffff00000000) == 0 && (int)in_d0 == 0) {
      uVar1 = func_0x00000720(0,_DAT_00c4ddf8,0,0);
      return uVar1;
    }
    if ((longlong)in_d0 < 0) {
      uVar4 = func_0x0000015c();
      uVar1 = func_0x00000720((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0,0);
      return uVar1;
    }
    in_d0 = func_0x000004cc();
    iVar2 = -0x36;
    if ((int)(in_d0 >> 0x20) <= _DAT_00c4ddf4) {
LAB_00c4dd1c:
      iVar2 = (int)((longlong)in_d0 >> 0x34) + -0x3ff + iVar2;
      uVar4 = func_0x000003f8(iVar2 - (iVar2 >> 0x1f));
      uVar1 = (undefined4)((ulonglong)uVar4 >> 0x20);
      uVar3 = FUN_00c4de20((int)in_d0);
      uVar5 = func_0x000004cc((int)uVar4,uVar1,uRam00c4ddd8,uRam00c4dddc);
      uVar6 = func_0x000004cc(uVar3,extraout_s1,uRam00c4dde0,uRam00c4dde4);
      uVar5 = func_0x00000160((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)uVar6,
                              (int)((ulonglong)uVar6 >> 0x20));
      uVar4 = func_0x000004cc((int)uVar4,uVar1,uRam00c4dde8,uRam00c4ddec);
      uVar1 = func_0x00000160((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)uVar4,
                              (int)((ulonglong)uVar4 >> 0x20));
      return uVar1;
    }
  }
  else {
    iVar2 = 0;
    if ((int)(in_d0 >> 0x20) <= _DAT_00c4ddf4) goto LAB_00c4dd1c;
  }
  uVar1 = (undefined4)(in_d0 >> 0x20);
  uVar1 = func_0x00000160((int)in_d0,uVar1,(int)in_d0,uVar1);
  return uVar1;
}



//#### FUNC 00c4ddfc size=16 instr=5 vfp=1 callers=1

uint FUN_00c4ddfc(undefined4 param_1,uint param_2)

{
  return (param_2 | 0x80000000) + 0x100000 >> 0x1f;
}



//#### FUNC 00c4de0c size=4 instr=2 vfp=0 callers=3

undefined4 FUN_00c4de0c(void)

{
  return 0;
}



//#### FUNC 00c4de10 size=6 instr=2 vfp=1 callers=1

undefined4 FUN_00c4de10(void)

{
  return (int)uRam00c4de18;
}



//#### FUNC 00c4de20 size=834 instr=302 vfp=10 callers=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00c4de20(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  uint extraout_r1;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  int iVar12;
  undefined4 uVar13;
  ulonglong in_d0;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  
  uVar5 = (uint)(in_d0 >> 0x20);
  if ((int)uVar5 < 0x100000) {
    if ((in_d0 & 0x7fffffff00000000) == 0 && (int)in_d0 == 0) {
      uVar3 = func_0x00000720(0,_DAT_00c4e1d0,0,0);
      return uVar3;
    }
    if ((longlong)in_d0 < 0) {
      uVar14 = func_0x0000015c();
      uVar3 = func_0x00000720((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),0,0);
      return uVar3;
    }
    func_0x000004cc();
    iVar12 = -0x36;
    uVar5 = extraout_r1;
    if (_DAT_00c4e1c4 < (int)extraout_r1) {
LAB_00c4dfdc:
      uVar3 = func_0x00000160();
      return uVar3;
    }
  }
  else {
    iVar12 = 0;
    if (_DAT_00c4e1c4 < (int)uVar5) goto LAB_00c4dfdc;
  }
  uVar11 = uVar5 & 0xfffff;
  uVar14 = func_0x0000015c();
  uVar6 = (undefined4)((ulonglong)uVar14 >> 0x20);
  uVar3 = (undefined4)uVar14;
  iVar12 = ((int)uVar5 >> 0x14) + -0x3ff + iVar12 + (uVar11 + 0x95f64 >> 0x14);
  if ((uVar11 + 2 & 0xfffff) < 3) {
    iVar4 = FUN_00c495ec(uVar3,uVar6,0,0);
    if (iVar4 != 0) {
      if (iVar12 == 0) {
        return (int)uRam00c4e1a0;
      }
      uVar14 = func_0x000003f8(iVar12);
      uVar3 = (undefined4)((ulonglong)uVar14 >> 0x20);
      uVar15 = func_0x000004cc((int)uVar14,uVar3,uRam00c4e1b0,uRam00c4e1b4);
      uVar14 = func_0x000004cc((int)uVar14,uVar3,uRam00c4e1b8,uRam00c4e1bc);
      uVar3 = func_0x00000160((int)uVar15,(int)((ulonglong)uVar15 >> 0x20),(int)uVar14,
                              (int)((ulonglong)uVar14 >> 0x20));
      return uVar3;
    }
    uVar14 = func_0x000004cc(uVar3,uVar6,uRam00c4e1a8,uRam00c4e1ac);
    uVar14 = func_0x0000015c(0,_DAT_00c4e1cc,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
    uVar15 = func_0x000004cc(uVar3,uVar6,uVar3,uVar6);
    uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar15,
                             (int)((ulonglong)uVar15 >> 0x20));
    if (iVar12 == 0) {
LAB_00c4e0b6:
      uVar3 = func_0x0000015c(uVar3,uVar6,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      return uVar3;
    }
    uVar15 = func_0x000003f8(iVar12);
  }
  else {
    uVar14 = func_0x00000160();
    uVar14 = func_0x00000720(uVar3,uVar6,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
    uVar7 = (undefined4)((ulonglong)uVar14 >> 0x20);
    uVar13 = (undefined4)uVar14;
    uVar15 = func_0x000003f8(iVar12);
    uVar8 = (undefined4)((ulonglong)uVar15 >> 0x20);
    uVar14 = func_0x000004cc(uVar13,uVar7,uVar13,uVar7);
    uVar9 = (undefined4)((ulonglong)uVar14 >> 0x20);
    uVar1 = (undefined4)uVar14;
    uVar14 = func_0x000004cc(uVar1,uVar9,uVar1,uVar9);
    uVar10 = (undefined4)((ulonglong)uVar14 >> 0x20);
    uVar2 = (undefined4)uVar14;
    uVar14 = func_0x000004cc(uVar2,uVar10,uRam00c4e168,uRam00c4e16c);
    uVar14 = func_0x00000160((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uRam00c4e170,uRam00c4e174)
    ;
    uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar2,uVar10);
    uVar14 = func_0x00000160((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uRam00c4e178,uRam00c4e17c)
    ;
    uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar2,uVar10);
    uVar14 = func_0x00000160((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uRam00c4e180,uRam00c4e184)
    ;
    uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar1,uVar9);
    uVar16 = func_0x000004cc(uVar2,uVar10,uRam00c4e188,uRam00c4e18c);
    uVar16 = func_0x00000160((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uRam00c4e190,uRam00c4e194)
    ;
    uVar16 = func_0x000004cc((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar2,uVar10);
    uVar16 = func_0x00000160((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uRam00c4e198,uRam00c4e19c)
    ;
    uVar16 = func_0x000004cc((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar2,uVar10);
    uVar16 = func_0x00000160((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar16,
                             (int)((ulonglong)uVar16 >> 0x20));
    uVar1 = (undefined4)((ulonglong)uVar16 >> 0x20);
    if (0 < (int)(0x6b851 - uVar11 | uVar11 - 0x6147a)) {
      uVar14 = func_0x000004cc(uVar3,uVar6,0,_DAT_00c4e1cc);
      uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar3,uVar6);
      uVar2 = (undefined4)((ulonglong)uVar14 >> 0x20);
      uVar16 = func_0x00000160((int)uVar16,uVar1,(int)uVar14,uVar2);
      uVar16 = func_0x000004cc((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar13,uVar7);
      uVar13 = (undefined4)((ulonglong)uVar16 >> 0x20);
      if (iVar12 == 0) {
        uVar14 = func_0x0000015c((int)uVar14,uVar2,(int)uVar16,uVar13);
        uVar3 = func_0x0000015c(uVar3,uVar6,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
        return uVar3;
      }
      uVar17 = func_0x000004cc((int)uVar15,uVar8,uRam00c4e1b0,uRam00c4e1b4);
      uVar15 = func_0x000004cc((int)uVar15,uVar8,uRam00c4e1b8,uRam00c4e1bc);
      uVar15 = func_0x00000160((int)uVar15,(int)((ulonglong)uVar15 >> 0x20),(int)uVar16,uVar13);
      goto LAB_00c4e0f8;
    }
    uVar14 = func_0x0000015c(uVar3,uVar6,(int)uVar16,uVar1);
    uVar14 = func_0x000004cc((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar13,uVar7);
    if (iVar12 == 0) goto LAB_00c4e0b6;
  }
  uVar13 = (undefined4)((ulonglong)uVar15 >> 0x20);
  uVar17 = func_0x000004cc((int)uVar15,uVar13,uRam00c4e1b0,uRam00c4e1b4);
  uVar15 = func_0x000004cc((int)uVar15,uVar13,uRam00c4e1b8,uRam00c4e1bc);
LAB_00c4e0f8:
  uVar14 = func_0x0000015c((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar15,
                           (int)((ulonglong)uVar15 >> 0x20));
  uVar14 = func_0x0000015c((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar3,uVar6);
  uVar3 = func_0x0000015c((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),(int)uVar14,
                          (int)((ulonglong)uVar14 >> 0x20));
  return uVar3;
}



//#### FUNC 00c4e1d4 size=6 instr=3 vfp=0 callers=5

undefined4 FUN_00c4e1d4(void)

{
  return *DAT_00c4e1dc;
}


