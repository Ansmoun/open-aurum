// checkLefthandEquipGroupTypeItem @ 0006d144

bool checkLefthandEquipGroupTypeItem(int param_1)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = (int)*(short *)(*(int *)(DAT_0006d16c + 0x6d14e) + 0x1a8);
  bVar2 = false;
  if (-1 < iVar1) {
    bVar2 = *(char *)(iVar1 * 9 + *(int *)(DAT_0006d170 + 0x6d160)) == param_1;
  }
  return bVar2;
}

