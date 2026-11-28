// setBoomerangInitPos @ 00066c94

void setBoomerangInitPos(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = getRotateDirection(param_2,1,param_3,param_4,param_4);
  iVar2 = 0x96;
  if (iVar1 << 0x1f < 0) {
    iVar2 = 0x69;
  }
  iVar3 = *(int *)(DAT_00066ccc + 0x66cb2);
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x10) + iVar2 * *(char *)(iVar1 * 2 + iVar3);
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x14) + *(char *)(iVar3 + iVar1 * 2 + 1) * iVar2;
  return;
}

