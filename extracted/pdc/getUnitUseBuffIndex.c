// getUnitUseBuffIndex @ 00066a54

int getUnitUseBuffIndex(int param_1,int param_2)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = 0;
  psVar2 = (short *)(*(int *)(DAT_00066a80 + 0x66a60) + 4);
  do {
    if (*psVar2 == param_1) {
      if (iVar3 == param_2) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
    }
    iVar3 = iVar3 + 1;
    psVar2 = psVar2 + 0xd;
  } while (iVar3 != 0x62);
  return -1;
}

