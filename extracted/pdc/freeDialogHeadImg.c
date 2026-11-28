// freeDialogHeadImg @ 0005a09c

void freeDialogHeadImg(void)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_0005a0b4 + 0x5a0a4);
  if (*piVar1 != 0) {
    GL_DestroyTexture();
    *piVar1 = 0;
  }
  return;
}

