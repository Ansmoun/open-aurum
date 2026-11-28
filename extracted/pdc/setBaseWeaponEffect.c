// setBaseWeaponEffect @ 00057712

void setBaseWeaponEffect(int param_1,int param_2)

{
  *(char *)(param_1 + 0xd4) = (char)param_2;
  if (param_2 == 0x22) {
    *(undefined1 *)(param_1 + 0xc9) = 0;
    setUnitStatus(param_1,0x2d);
    *(undefined1 *)(param_1 + 0xd5) = 0x1e;
  }
  return;
}

