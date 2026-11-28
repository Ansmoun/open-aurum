// getExp @ 0006fd74

void getExp(int param_1,int param_2)

{
  int *piVar1;
  
  if (**(short **)(DAT_0006fda4 + 0x6fd7c) != 1) {
    piVar1 = (int *)(param_1 + 0x88);
    *piVar1 = *piVar1 + param_2;
    if (199 < *(short *)(param_1 + 0x90)) {
      *piVar1 = 0;
    }
    checkLevelUp();
  }
  return;
}

