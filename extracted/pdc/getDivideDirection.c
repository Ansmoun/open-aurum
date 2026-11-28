// getDivideDirection @ 00070e16

void getDivideDirection(uint param_1,int param_2,uint param_3)

{
  int iVar1;
  
  if (param_2 == 3) {
    param_1 = param_1 + 1 & 0xff;
    iVar1 = 3;
  }
  else {
    iVar1 = __divsi3(8);
  }
  param_1 = param_1 + (param_3 & (int)~param_3 >> 0x1f) * iVar1;
  while( true ) {
    while( true ) {
      if ((char)param_1 < '\b') break;
      param_1 = (param_1 & 0xff) - 8;
    }
    if (-1 < (char)param_1) break;
    param_1 = (param_1 & 0xff) + 8;
  }
  return;
}

