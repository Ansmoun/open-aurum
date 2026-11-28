// drawBackAllEffect @ 00078ed8

void drawBackAllEffect(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = DAT_00078f40;
  drawBackScreenEffect();
  piVar2 = *(int **)(iVar3 + 0x78ee4);
  for (iVar3 = 0;
      (iVar3 < *piVar2 &&
      (iVar1 = *(int *)(*(int *)(DAT_00078f44 + 0x78ef0) + iVar3 * 4), iVar1 != 0));
      iVar3 = iVar3 + 1) {
    if ((*(char *)(iVar1 + 4) == '\0') && (-1 < *(int *)(iVar1 + 0x24))) {
      FUN_0007776c();
    }
  }
  piVar2 = *(int **)(DAT_00078f4c + 0x78f36);
  for (iVar3 = 0;
      (iVar3 < *piVar2 &&
      (iVar1 = *(int *)(*(int *)(DAT_00078f48 + 0x78f1a) + iVar3 * 4), iVar1 != 0));
      iVar3 = iVar3 + 1) {
    if (*(char *)(iVar1 + 8) == '\0') {
      drawParticleObject();
    }
  }
  return;
}

