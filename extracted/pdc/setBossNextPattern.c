// setBossNextPattern @ 0006cb88

void setBossNextPattern(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  
  setBossDifficultiy();
  iVar1 = getBossDataValue(param_1,5);
  piVar3 = *(int **)(DAT_0006cc24 + 0x6cb9e);
  if (iVar1 == 1) {
    iVar1 = getRandom(4);
    *piVar3 = iVar1;
  }
  else {
    iVar1 = 0;
    if (*piVar3 != 3) {
      iVar1 = *piVar3 + 1;
    }
    *piVar3 = iVar1;
  }
  do {
    iVar1 = getBossDataValue(param_1,6);
    piVar3 = *(int **)(DAT_0006cc28 + 0x6cbc6);
    if (iVar1 == 1) {
      iVar1 = getRandom(4);
      *piVar3 = iVar1;
    }
    else {
      iVar1 = 0;
      if (*piVar3 != 3) {
        iVar1 = *piVar3 + 1;
      }
      *piVar3 = iVar1;
    }
    iVar1 = getBossDataValue(param_1,*piVar3 * 3 + 7);
  } while (iVar1 < 0);
  iVar1 = getBossDataValue(param_1,0);
  *(char *)(param_1 + 0x83) = (char)iVar1;
  if (0 < iVar1 * 0x1000000) {
    setBossTargetArea(param_1);
  }
  uVar2 = getBossDataValue(param_1,2);
  **(undefined4 **)(DAT_0006cc2c + 0x6cc1e) = uVar2;
  return;
}

