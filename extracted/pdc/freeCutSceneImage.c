// freeCutSceneImage @ 000571d8

void freeCutSceneImage(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_00057204 + 0x571e4);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x18);
  **(undefined4 **)(DAT_00057208 + 0x57200) = 0;
  return;
}

