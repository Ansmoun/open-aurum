// setNewFreeMove @ 00059370

undefined8 setNewFreeMove(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = param_1;
  iVar6 = param_2;
  iVar1 = getRandom(4);
  uVar3 = (int)*(short *)(param_1 + 0x92) +
          *(char *)(iVar1 * 2 + *(int *)(DAT_000593f8 + 0x59386)) * 0x12;
  uVar4 = (int)*(short *)(param_1 + 0x94) +
          *(char *)(*(int *)(DAT_000593f8 + 0x59386) + iVar1 * 2 + 1) * 0x12;
  if (((uint)(uVar4 < 0x12) == (int)uVar4 >> 0x1f) && ((uint)(uVar3 < 0x12) == (int)uVar3 >> 0x1f))
  {
    uVar2 = 0;
    if (((int)uVar3 < *(short *)(param_2 + DAT_000593fc) + -0x12) &&
       ((int)uVar4 < *(short *)(param_2 + DAT_00059400) + -0x12)) {
      iVar5 = -1;
      setNewTarget(param_1,2,(int)(uVar3 * 0x10000) >> 0x10,(int)(uVar4 * 0x10000) >> 0x10,
                   0xffffffff,iVar6,param_3);
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return CONCAT44(iVar5,uVar2);
}

