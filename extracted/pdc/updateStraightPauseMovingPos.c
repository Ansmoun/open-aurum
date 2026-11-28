// updateStraightPauseMovingPos @ 00066ddc

void updateStraightPauseMovingPos(int param_1,int param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  int extraout_r1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x28);
  bVar1 = *(byte *)(param_1 + 0xc);
  __aeabi_idivmod(iVar2 - param_2,3,param_3,param_4,param_4);
  if ((extraout_r1 < 1) && (iVar2 < *(int *)(param_1 + 0x2c) + -3)) {
    if ((int)((uint)bVar1 << 0x1f) < 0) {
      param_3 = __divsi3(param_3 * 0x46,100);
    }
    iVar3 = (int)((uint)bVar1 << 0x18) >> 0x17;
    iVar2 = *(int *)(DAT_00066e30 + 0x66e14);
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + param_3 * *(char *)(iVar3 + iVar2);
    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + *(char *)(iVar2 + iVar3 + 1) * param_3;
  }
  return;
}

