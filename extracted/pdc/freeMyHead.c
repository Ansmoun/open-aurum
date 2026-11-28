// freeMyHead @ 00068f80

void freeMyHead(char *param_1)

{
  char *pcVar1;
  int iVar2;
  
  if (-1 < param_1[7]) {
    iVar2 = 0;
    do {
      pcVar1 = (char *)(iVar2 + *(int *)(DAT_00068fc4 + 0x68f96));
      if ((*pcVar1 != *param_1) && (pcVar1[7] == param_1[7])) goto LAB_00068fbe;
      iVar2 = iVar2 + 0x1e0;
    } while (iVar2 != 0x4b00);
    checkAndFreeHead();
LAB_00068fbe:
    param_1[7] = -1;
  }
  return;
}

