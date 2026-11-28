// freeMyEtclayer @ 00069780

void freeMyEtclayer(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (-1 < param_1[0x10]) {
    pcVar2 = *(char **)(DAT_000697c0 + 0x69796);
    pcVar1 = pcVar2 + 0x4b00;
    do {
      if ((*pcVar2 != *param_1) && (pcVar2[0x10] == param_1[0x10])) goto LAB_000697ba;
      pcVar2 = pcVar2 + 0x1e0;
    } while (pcVar2 != pcVar1);
    checkAndFreeEtclayer();
LAB_000697ba:
    param_1[0x10] = -1;
  }
  return;
}

