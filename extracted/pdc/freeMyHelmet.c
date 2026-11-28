// freeMyHelmet @ 00068f28

void freeMyHelmet(char *param_1)

{
  char *pcVar1;
  int iVar2;
  
  if (-1 < param_1[6]) {
    iVar2 = 0;
    do {
      pcVar1 = (char *)(iVar2 + *(int *)(DAT_00068f6c + 0x68f3e));
      if ((*pcVar1 != *param_1) && (pcVar1[6] == param_1[6])) goto LAB_00068f66;
      iVar2 = iVar2 + 0x1e0;
    } while (iVar2 != 0x4b00);
    checkAndFreeHelmet();
LAB_00068f66:
    param_1[6] = -1;
  }
  return;
}

