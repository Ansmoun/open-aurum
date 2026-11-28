// freePlayingImgs @ 00070454

void freePlayingImgs(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = *(int *)(DAT_00070484 + 0x70460);
  do {
    piVar1 = (int *)(iVar3 + iVar2);
    if (*piVar1 != 0) {
      GL_DestroyTexture();
      *piVar1 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x128);
  **(undefined4 **)(DAT_00070488 + 0x70480) = 0;
  return;
}

