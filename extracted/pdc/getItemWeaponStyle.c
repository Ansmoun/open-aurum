// getItemWeaponStyle @ 000738c0

int getItemWeaponStyle(uint param_1)

{
  char cVar1;
  
  cVar1 = -1;
  if ((param_1 & 0xff) < 10) {
    cVar1 = *(char *)(DAT_000738d8 + (param_1 & 0xff) + 0x738ec);
  }
  return (int)cVar1;
}

