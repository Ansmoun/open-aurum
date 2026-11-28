// checkEquipGroupTypeItem @ 0006d0c0

bool checkEquipGroupTypeItem(int param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  
  iVar1 = DAT_0006d108 + 0x6d0cc;
  iVar2 = (int)*(short *)(*(int *)(iVar1 + DAT_0006d10c) + 0x13e);
  if ((iVar2 < 0) ||
     (bVar3 = true, *(char *)(iVar2 * 9 + *(int *)(iVar1 + DAT_0006d110)) != param_1)) {
    bVar3 = false;
    iVar2 = (int)*(short *)(*(int *)(iVar1 + DAT_0006d10c) + 0x1a8);
    if (-1 < iVar2) {
      bVar3 = *(char *)(iVar2 * 9 + *(int *)(iVar1 + DAT_0006d110)) == param_1;
    }
  }
  return bVar3;
}

