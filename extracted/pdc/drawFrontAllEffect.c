// drawFrontAllEffect @ 00078e64

void drawFrontAllEffect(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = *(int **)(DAT_00078ec8 + 0x78e6e);
  for (iVar3 = 0;
      (iVar3 < *piVar2 &&
      (iVar1 = *(int *)(*(int *)(DAT_00078ecc + 0x78e78) + iVar3 * 4), iVar1 != 0));
      iVar3 = iVar3 + 1) {
    if ((*(char *)(iVar1 + 4) != '\0') && (-1 < *(int *)(iVar1 + 0x24))) {
      FUN_0007776c();
    }
  }
  piVar2 = *(int **)(DAT_00078ed4 + 0x78ebe);
  for (iVar3 = 0;
      (iVar3 < *piVar2 &&
      (iVar1 = *(int *)(*(int *)(DAT_00078ed0 + 0x78ea2) + iVar3 * 4), iVar1 != 0));
      iVar3 = iVar3 + 1) {
    if (*(char *)(iVar1 + 8) != '\0') {
      drawParticleObject();
    }
  }
  return;
}

