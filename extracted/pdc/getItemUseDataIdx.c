// getItemUseDataIdx @ 00073124

int getItemUseDataIdx(int param_1)

{
  short *psVar1;
  char cVar2;
  
  cVar2 = '\0';
  psVar1 = *(short **)(DAT_0007314c + 0x7312e);
  do {
    if (*psVar1 == param_1) goto LAB_00073144;
    cVar2 = cVar2 + '\x01';
    psVar1 = psVar1 + 4;
  } while (cVar2 != '\"');
  cVar2 = -1;
LAB_00073144:
  return (int)cVar2;
}

