// searchItemFromStash @ 00075708

short * searchItemFromStash(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  iVar2 = 0;
  psVar4 = *(short **)(DAT_0007574c + 0x7571c);
  do {
    iVar3 = iVar2;
    if (**(char **)(DAT_00075748 + 0x75712) <= (char)iVar3) {
      return (short *)0x0;
    }
    sVar1 = *psVar4;
    psVar4 = psVar4 + 0x35;
    iVar2 = iVar3 + 1;
  } while (sVar1 != param_1);
  return *(short **)(DAT_0007574c + 0x7571c) + iVar3 * 0x35;
}

