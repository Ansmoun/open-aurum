// getSetBonusIdx @ 00075da4

int getSetBonusIdx(int param_1)

{
  short *psVar1;
  char cVar2;
  
  cVar2 = '\0';
  psVar1 = *(short **)(DAT_00075dcc + 0x75dae);
  do {
    if (*psVar1 == param_1) goto LAB_00075dc4;
    cVar2 = cVar2 + '\x01';
    psVar1 = psVar1 + 4;
  } while (cVar2 != 'k');
  cVar2 = -1;
LAB_00075dc4:
  return (int)cVar2;
}

