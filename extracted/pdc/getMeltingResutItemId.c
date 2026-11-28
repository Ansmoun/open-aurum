// getMeltingResutItemId @ 00075d04

int getMeltingResutItemId(int param_1)

{
  short sVar1;
  uint uVar2;
  
  uVar2 = param_1 + DAT_00075d24 & 0xffff;
  if (uVar2 < 6) {
    sVar1 = *(short *)(uVar2 * 2 + DAT_00075d28 + 0x75d90);
  }
  else {
    sVar1 = (short)DAT_00075d2c;
  }
  return (int)sVar1;
}

