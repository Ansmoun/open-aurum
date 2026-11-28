// runEvent @ 000376e0

undefined4 runEvent(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar2 = DAT_00037718;
  iVar1 = DAT_00037714;
  uVar5 = 0;
  while( true ) {
    iVar3 = *(int *)(param_1 + iVar2);
    if (*(int *)(param_1 + iVar1) == iVar3) break;
    iVar4 = *(int *)(param_1 + iVar1) + 1;
    *(int *)(param_1 + iVar1) = iVar4;
    if (0x27 < iVar4) {
      *(undefined4 *)(param_1 + iVar1) = 0;
    }
    iVar3 = runEventOneLine(param_1,*(undefined4 *)(param_1 + DAT_00037714),iVar3,DAT_00037714,
                            param_4);
    if (iVar3 != 0) {
      uVar5 = 1;
    }
  }
  return uVar5;
}

