// freeTmpImgs @ 0007066c

void freeTmpImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_00070698 + 0x70678);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x14);
  **(undefined4 **)(DAT_0007069c + 0x70694) = 0;
  return;
}

