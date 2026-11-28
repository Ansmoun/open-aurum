// changeArmor @ 00069884

void changeArmor(int param_1,int param_2)

{
  if (*(byte *)(param_1 + 0xc) < 0x80) {
    freeMyArmor();
  }
  *(char *)(param_1 + 0xc) = (char)param_2;
  if (-1 < param_2) {
    loadMyArmor(param_1);
  }
  return;
}

