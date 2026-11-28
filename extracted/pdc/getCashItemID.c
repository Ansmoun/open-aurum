// getCashItemID @ 0002fb00

int getCashItemID(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = 0;
  piVar3 = *(int **)(DAT_0002fb24 + 0x2fb08);
  do {
    iVar1 = *piVar3;
    piVar3 = piVar3 + 1;
    if (iVar1 == param_1) {
      return iVar2 * 0x10 + *(int *)(DAT_0002fb28 + 0x2fb16);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 8);
  return 0;
}

