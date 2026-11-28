// getfluctuantNumber @ 0007bbd4

int getfluctuantNumber(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (param_1 != 0) {
    iVar1 = getRandom(param_1);
    iVar1 = iVar1 + 1;
    iVar2 = decideRunByRandomRate(0x32);
    if (iVar2 != 0) {
      iVar1 = -iVar1;
    }
  }
  return iVar1;
}

