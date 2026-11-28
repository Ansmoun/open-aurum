// searchItemIdx @ 00072784

int searchItemIdx(short *param_1,int param_2,int param_3)

{
  char cVar1;
  
  for (cVar1 = '\0'; cVar1 < param_2; cVar1 = cVar1 + '\x01') {
    if (*param_1 == param_3) goto LAB_000727a8;
    param_1 = param_1 + 0x35;
  }
  cVar1 = -1;
LAB_000727a8:
  return (int)cVar1;
}

