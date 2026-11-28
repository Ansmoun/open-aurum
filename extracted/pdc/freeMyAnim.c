// freeMyAnim @ 000690d8

void freeMyAnim(char *param_1)

{
  char *pcVar1;
  int iVar2;
  
  if (-1 < *(short *)(param_1 + 4)) {
    iVar2 = 0;
    do {
      pcVar1 = (char *)(iVar2 + *(int *)(DAT_0006911c + 0x690ee));
      if ((*pcVar1 != *param_1) && (*(short *)(pcVar1 + 4) == *(short *)(param_1 + 4)))
      goto LAB_00069114;
      iVar2 = iVar2 + 0x1e0;
    } while (iVar2 != 0x4b00);
    checkAndFreeSetAndAnim();
  }
LAB_00069114:
  param_1[4] = -1;
  param_1[5] = -1;
  return;
}

