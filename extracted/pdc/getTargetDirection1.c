// getTargetDirection1 @ 00070dd2

int getTargetDirection1(int param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = (param_2 >> 0x1f) << 2;
  }
  else if (param_1 < 1) {
    iVar1 = 1;
    if ((int)param_2 < 1) {
      iVar1 = 3 - (uint)(param_2 == 0);
    }
  }
  else {
    iVar1 = 7;
    if ((int)param_2 < 1) {
      iVar1 = 6 - (uint)(param_2 != 0);
    }
  }
  return iVar1;
}

