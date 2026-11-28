// getPackageInsideItemsCount @ 000767d4

uint getPackageInsideItemsCount(int param_1)

{
  uint uVar1;
  
  uVar1 = 5;
  if ((((*(short *)(param_1 + 0x16) < 0) && (uVar1 = 4, *(short *)(param_1 + 0x14) < 0)) &&
      (uVar1 = 3, *(short *)(param_1 + 10) < 0)) && (uVar1 = 2, *(short *)(param_1 + 8) < 0)) {
    uVar1 = (uint)~(int)*(short *)(param_1 + 6) >> 0x1f;
  }
  return uVar1;
}

