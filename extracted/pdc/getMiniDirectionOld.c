// getMiniDirectionOld @ 00070d20

int getMiniDirectionOld(int param_1)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = param_1 - 2U & 0xff;
  cVar1 = '\0';
  if (uVar2 < 5) {
    cVar1 = *(char *)(DAT_00070d38 + 0x70d32 + uVar2);
  }
  return (int)cVar1;
}

