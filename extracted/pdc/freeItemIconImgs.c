// freeItemIconImgs @ 000705c0

void freeItemIconImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_000705ec + 0x705cc);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x1c);
  **(undefined4 **)(DAT_000705f0 + 0x705e8) = 0;
  return;
}

