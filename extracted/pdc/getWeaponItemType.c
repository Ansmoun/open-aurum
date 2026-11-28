// getWeaponItemType @ 00073894

int getWeaponItemType(int param_1)

{
  uint uVar1;
  char cVar2;
  
  cVar2 = -1;
  if ((-1 < param_1) &&
     (uVar1 = (uint)*(byte *)(param_1 * 9 + *(int *)(DAT_000738b8 + 0x738a4)), uVar1 < 0x11)) {
    cVar2 = *(char *)(DAT_000738bc + 0x738bb + uVar1);
  }
  return (int)cVar2;
}

