// updateShurikenAttakPos @ 00067354

void updateShurikenAttakPos(int param_1,int param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = *(byte *)(param_1 + 0xc);
  iVar2 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(DAT_000673e0 + 0x67368);
  param_2 = *(int *)(param_1 + 0x28) - param_2;
  if ((param_2 == 8) || (param_2 == 0)) {
    *(int *)(param_1 + 0x20) = *(short *)(iVar2 + 0x92) + 0x32;
    iVar2 = *(short *)(iVar2 + 0x94) + -100;
  }
  else {
    if (param_2 != 3) {
      if (8 < param_2 - 9U) {
        return;
      }
      iVar2 = (uint)bVar1 << 0x1f;
      if (iVar2 < 0) {
        param_3 = __divsi3(param_3 * 0x46,100,param_3,iVar2,param_4);
      }
      iVar3 = (int)((uint)bVar1 << 0x18) >> 0x17;
      iVar2 = *(int *)(DAT_000673e4 + 0x673c6);
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + param_3 * *(char *)(iVar3 + iVar2);
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + *(char *)(iVar2 + iVar3 + 1) * param_3;
      return;
    }
    *(int *)(param_1 + 0x20) = (int)*(short *)(iVar2 + 0x92);
    iVar2 = *(short *)(iVar2 + 0x94) + 0x3c;
  }
  *(int *)(param_1 + 0x24) = iVar2;
  return;
}

