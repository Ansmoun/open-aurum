// searchItemFromInven @ 0007295c

short * searchItemFromInven(int param_1)

{
  int iVar1;
  char cVar2;
  short *psVar3;
  char cVar4;
  int iVar5;
  
  iVar5 = DAT_000729bc + 0x72966;
  iVar1 = getItemInvenType();
  if (iVar1 == 1) {
    cVar2 = **(char **)(iVar5 + DAT_000729c8);
    iVar1 = DAT_000729cc;
  }
  else if (iVar1 == 2) {
    cVar2 = **(char **)(iVar5 + DAT_000729d0);
    iVar1 = DAT_000729d4;
  }
  else {
    if (iVar1 != 0) {
      return (short *)0x0;
    }
    cVar2 = **(char **)(iVar5 + DAT_000729c0);
    iVar1 = DAT_000729c4;
  }
  cVar4 = '\0';
  psVar3 = *(short **)(iVar5 + iVar1);
  while( true ) {
    if (cVar2 <= cVar4) {
      return (short *)0x0;
    }
    if (*psVar3 == param_1) break;
    cVar4 = cVar4 + '\x01';
    psVar3 = psVar3 + 0x35;
  }
  return psVar3;
}

