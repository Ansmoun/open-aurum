// searchEmptyIdx @ 000727ae

int searchEmptyIdx(short *param_1,int param_2)

{
  char cVar1;
  
  for (cVar1 = '\0'; cVar1 < param_2; cVar1 = cVar1 + '\x01') {
    if (*param_1 < 0) goto LAB_000727d2;
    param_1 = param_1 + 0x35;
  }
  cVar1 = -1;
LAB_000727d2:
  return (int)cVar1;
}

