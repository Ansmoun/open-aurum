// freeEmoticonImgs @ 00070548

void freeEmoticonImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_00070574 + 0x70554);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x24);
  **(undefined4 **)(DAT_00070578 + 0x70570) = 0;
  return;
}

