// freeAllEffectImages @ 00076e84

void freeAllEffectImages(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = *(int *)(DAT_00076eb4 + 0x76e90);
  do {
    piVar1 = (int *)(iVar3 + iVar2);
    if (*piVar1 != 0) {
      GL_DestroyTexture();
      *piVar1 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x638);
  **(undefined4 **)(DAT_00076eb8 + 0x76eb0) = 0;
  return;
}

