// freeAllParticleImages @ 00077ce0

void freeAllParticleImages(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_00077d0c + 0x77cec);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x94);
  **(undefined4 **)(DAT_00077d10 + 0x77d08) = 0;
  return;
}

