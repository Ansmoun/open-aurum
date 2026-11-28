// checkCashDugeonMap @ 00035aa8

undefined4 checkCashDugeonMap(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(short *)(*(int *)(DAT_00035acc + 0x35ab4) + iVar1) == param_1) {
      return 1;
    }
    iVar1 = iVar1 + 0x18;
  } while (iVar1 != 0x210);
  return 0;
}

