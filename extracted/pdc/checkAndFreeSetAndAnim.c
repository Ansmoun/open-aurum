// checkAndFreeSetAndAnim @ 00054d30

void checkAndFreeSetAndAnim(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_00054d4c + 0x54d3a);
  if (*(int *)(param_1 * 4 + iVar1) != 0) {
    MC_knlFree();
    *(undefined4 *)(param_1 * 4 + iVar1) = 0;
  }
  return;
}

