// initUnitUseSummon @ 00066964

void initUnitUseSummon(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    initBuffStruct(param_1 + iVar1 + 0x160);
  } while (iVar2 != 6);
  return;
}

