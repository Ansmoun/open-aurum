// searchUnit @ 000591e4

int searchUnit(int param_1)

{
  short *psVar1;
  int iVar2;
  short sVar3;
  
  iVar2 = 0;
  psVar1 = (short *)(*(int *)(DAT_0005921c + 0x591ee) + 2);
  while( true ) {
    sVar3 = *psVar1;
    if (sVar3 < 0xf) {
      sVar3 = 0;
    }
    if (sVar3 == param_1) break;
    iVar2 = iVar2 + 1;
    psVar1 = psVar1 + 0xf0;
    if (iVar2 == 0x28) {
      return 0;
    }
  }
  return *(int *)(DAT_0005921c + 0x591ee) + iVar2 * 0x1e0;
}

