// freePackageItemStruct @ 0002fb2c

void freePackageItemStruct(void)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_0002fb44 + 0x2fb34);
  if (*piVar1 != 0) {
    MC_knlFree();
    *piVar1 = 0;
  }
  return;
}

