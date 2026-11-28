// freeSkillIconImgs @ 00070638

void freeSkillIconImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_00070664 + 0x70644);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0xc);
  **(undefined4 **)(DAT_00070668 + 0x70660) = 0;
  return;
}

