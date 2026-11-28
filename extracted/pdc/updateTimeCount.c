// updateTimeCount @ 00032d40

void updateTimeCount(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = DAT_00032d5c;
  piVar3 = *(int **)(DAT_00032d58 + 0x32d48);
  iVar2 = *piVar3;
  *piVar3 = iVar2 + 1;
  if (iVar1 < iVar2 + 1) {
    *piVar3 = 0;
  }
  return;
}

