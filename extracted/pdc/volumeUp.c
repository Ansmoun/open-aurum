// volumeUp @ 000689f4

void volumeUp(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(DAT_00068a18 + 0x689fe);
  iVar1 = *piVar3;
  iVar2 = **(int **)(DAT_00068a1c + 0x68a02);
  *piVar3 = iVar1 + 1;
  if (iVar2 < iVar1 + 1) {
    *piVar3 = 0;
  }
  soundSetting();
  return;
}

