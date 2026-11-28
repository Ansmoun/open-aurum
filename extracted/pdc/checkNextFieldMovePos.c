// checkNextFieldMovePos @ 0003452c

int checkNextFieldMovePos
              (undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5,int param_6
              ,undefined1 param_7)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  cVar1 = *(char *)(*(int *)(DAT_00034580 + 0x34540) + param_5 * 2 + 1);
  uVar2 = cPtO(param_2 + param_6 * *(char *)(param_5 * 2 + *(int *)(DAT_00034580 + 0x34540)));
  uVar3 = cPtO(param_3 + param_6 * cVar1);
  iVar4 = checkPositionMove(param_1,uVar2,uVar3,param_4,param_7);
  if (iVar4 == 0) {
    param_6 = -100;
  }
  return param_6;
}

