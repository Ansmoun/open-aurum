// freeOpenImgs @ 00070398

void freeOpenImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_000703c4 + 0x703a4);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x1c);
  **(undefined4 **)(DAT_000703c8 + 0x703c0) = 0;
  return;
}

