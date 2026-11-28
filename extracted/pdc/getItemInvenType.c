// getItemInvenType @ 00072930

int getItemInvenType(int param_1)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = '\0';
  uVar2 = *(byte *)(param_1 * 9 + *(int *)(DAT_00072954 + 0x7293a)) - 0x12 & 0xff;
  if (uVar2 < 0xb) {
    cVar1 = *(char *)(DAT_00072958 + 0x7294e + uVar2);
  }
  return (int)cVar1;
}

