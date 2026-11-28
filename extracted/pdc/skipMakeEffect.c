// skipMakeEffect @ 00066a9c

bool skipMakeEffect(int param_1,int param_2)

{
  int iVar1;
  short *psVar2;
  bool bVar3;
  
  iVar1 = 0;
  bVar3 = false;
  do {
    psVar2 = (short *)(iVar1 + *(int *)(DAT_00066ad4 + 0x66aa8));
    if (param_1 == *psVar2) {
      bVar3 = false;
      if (param_2 != psVar2[3]) {
        bVar3 = param_2 != psVar2[2];
      }
    }
    iVar1 = iVar1 + 8;
  } while (iVar1 != 0x20);
  return bVar3;
}

