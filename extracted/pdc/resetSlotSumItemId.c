// resetSlotSumItemId @ 00038548

void resetSlotSumItemId(int param_1)

{
  char cVar1;
  char *pcVar2;
  
  cVar1 = '\0';
  pcVar2 = *(char **)(DAT_0003857c + 0x38552);
  while ((*pcVar2 == '\x03' || (*(short *)(pcVar2 + 2) != param_1))) {
    cVar1 = cVar1 + '\x01';
    pcVar2 = pcVar2 + 10;
    if (cVar1 == '\b') {
      return;
    }
  }
  resetSlotSum((int)cVar1);
  return;
}

