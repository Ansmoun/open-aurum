// setInvenSameGroupTypeCooltime @ 0005f294

undefined8 setInvenSameGroupTypeCooltime(int param_1)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  
  iVar3 = DAT_0005f30c + 0x5f2a0;
  pcVar4 = *(char **)(iVar3 + DAT_0005f310);
  pcVar2 = pcVar4 + 0x50;
  bVar1 = false;
  do {
    if (((*pcVar4 != '\x03') &&
        (*(char *)(param_1 * 9 + *(int *)(iVar3 + DAT_0005f314)) ==
         *(char *)(*(short *)(pcVar4 + 2) * 9 + *(int *)(iVar3 + DAT_0005f314)))) &&
       (*(short *)(pcVar4 + 6) < 1)) {
      pcVar4[6] = '<';
      pcVar4[7] = '\0';
      pcVar4[8] = '<';
      pcVar4[9] = '\0';
      bVar1 = true;
    }
    pcVar4 = pcVar4 + 10;
  } while (pcVar4 != pcVar2);
  if (!bVar1) {
    if ((*(char *)(param_1 * 9 + *(int *)(iVar3 + DAT_0005f314)) == '\x1a') &&
       (iVar3 = getInvenCooltimeCounter(), iVar3 == 0)) {
      setInvenCooltimeCounter(0x3c);
    }
  }
  return CONCAT44(param_1 * 8,pcVar2);
}

