// updateBaseMovingPos @ 00066d80

void updateBaseMovingPos(int param_1,int param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = *(byte *)(param_1 + 0xc);
  if (((*(int *)(param_1 + 4) == 0x1b) &&
      (param_3 = *(int *)(param_1 + 0x2c) + -4, param_3 <= *(int *)(param_1 + 0x28))) &&
     (-1 < *(int *)(param_1 + 0x34))) {
    freeEffectObjectUsingIndex();
    return;
  }
  iVar2 = (uint)bVar1 << 0x1f;
  if (iVar2 < 0) {
    param_2 = __divsi3(param_2 * 0x46,100,param_3,iVar2,param_4);
  }
  iVar3 = (int)((uint)bVar1 << 0x18) >> 0x17;
  iVar2 = *(int *)(DAT_00066dd8 + 0x66dbc);
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + param_2 * *(char *)(iVar3 + iVar2);
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + *(char *)(iVar2 + iVar3 + 1) * param_2;
  return;
}

