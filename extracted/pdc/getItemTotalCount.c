// getItemTotalCount @ 00075018

int getItemTotalCount(short *param_1,int param_2,int param_3)

{
  short sVar1;
  char cVar2;
  
  sVar1 = 0;
  for (cVar2 = '\0'; cVar2 < param_2; cVar2 = cVar2 + '\x01') {
    if (*param_1 == param_3) {
      sVar1 = param_1[1] + sVar1;
    }
    param_1 = param_1 + 0x35;
  }
  return (int)sVar1;
}

