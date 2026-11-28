// getTargetDirection @ 00070da2

int getTargetDirection(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_4 - param_2;
  if (param_3 == param_1) {
    iVar1 = (uVar2 >> 0x1f) << 2;
  }
  else if (param_3 - param_1 < 1) {
    iVar1 = 1;
    if ((int)uVar2 < 1) {
      iVar1 = 3 - (uint)(uVar2 == 0);
    }
  }
  else {
    iVar1 = 7;
    if ((int)uVar2 < 1) {
      iVar1 = 6 - (uint)(uVar2 != 0);
    }
  }
  return iVar1;
}

