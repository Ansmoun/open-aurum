// moveMapSword @ 0006a1c0

void moveMapSword(char *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = *(int *)(DAT_0006a2a8 + 0x6a1d4);
  iVar8 = (int)*(short *)(param_1 + 0x92) + *(char *)(param_2 * 2 + iVar7) * 0x12;
  iVar5 = (int)*(short *)(param_1 + 0x94) + *(char *)(iVar7 + param_2 * 2 + 1) * 0x12;
  iVar1 = cPtO(iVar8);
  iVar2 = cPtO(iVar5);
  iVar6 = *(int *)(DAT_0006a2ac + 0x6a212);
  if (0x7f < *(byte *)(iVar6 + iVar1 * 0x33 + iVar2 + DAT_0006a2b0 + 4)) {
    uVar3 = cPtO(iVar8);
    uVar4 = cPtO(iVar5);
    iVar1 = checkPositionMoveO(iVar6,uVar3,uVar4,(int)*param_1,0);
    if (iVar1 == 0) {
      return;
    }
  }
  iVar2 = param_3 * *(char *)(iVar7 + param_2 * 2);
  param_3 = param_3 * *(char *)(iVar7 + param_2 * 2 + 1);
  uVar3 = cPtO(*(short *)(param_1 + 0x92) + iVar2);
  uVar4 = cPtO(*(short *)(param_1 + 0x94) + param_3);
  iVar1 = checkPositionMoveO(iVar6,uVar3,uVar4,(int)*param_1,0);
  if (iVar1 != 0) {
    moveMapP(param_1,param_2,iVar2,param_3,0,0);
  }
  return;
}

