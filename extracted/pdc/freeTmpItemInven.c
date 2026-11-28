// freeTmpItemInven @ 000738dc

void freeTmpItemInven(void)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_0007391c + 0x738e4);
  if (*piVar1 != 0) {
    *piVar1 = **(int **)(DAT_00073920 + 0x738f0);
    MC_knlFree();
    *piVar1 = 0;
  }
  piVar1 = *(int **)(DAT_00073924 + 0x73902);
  if (*piVar1 != 0) {
    *piVar1 = **(int **)(DAT_00073928 + 0x7390e);
    MC_knlFree();
    *piVar1 = 0;
  }
  return;
}

