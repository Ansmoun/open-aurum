// checkRighthandEquipGroupTypeItem @ 0006d114

bool checkRighthandEquipGroupTypeItem(int param_1)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = (int)*(short *)(*(int *)(DAT_0006d13c + 0x6d11e) + 0x13e);
  bVar2 = false;
  if (-1 < iVar1) {
    bVar2 = *(char *)(iVar1 * 9 + *(int *)(DAT_0006d140 + 0x6d130)) == param_1;
  }
  return bVar2;
}

