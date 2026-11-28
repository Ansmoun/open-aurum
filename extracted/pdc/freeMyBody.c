// freeMyBody @ 00068fd8

void freeMyBody(char *param_1)

{
  char *pcVar1;
  int iVar2;
  
  if (-1 < *(short *)(param_1 + 8)) {
    iVar2 = 0;
    do {
      pcVar1 = (char *)(iVar2 + *(int *)(DAT_0006901c + 0x68fee));
      if ((*pcVar1 != *param_1) && (*(short *)(pcVar1 + 8) == *(short *)(param_1 + 8)))
      goto LAB_00069014;
      iVar2 = iVar2 + 0x1e0;
    } while (iVar2 != 0x4b00);
    checkAndFreeBody();
LAB_00069014:
    param_1[8] = -1;
    param_1[9] = -1;
  }
  return;
}

