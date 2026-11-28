// freeCombatEffectImgs @ 000704d0

void freeCombatEffectImgs(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = *(int *)(DAT_000704fc + 0x704dc);
  do {
    piVar2 = (int *)(iVar3 + iVar1);
    if (*piVar2 != 0) {
      GL_DestroyTexture();
      *piVar2 = 0;
    }
    iVar3 = iVar3 + 4;
  } while (iVar3 != 0x44);
  **(undefined4 **)(DAT_00070500 + 0x704f8) = 0;
  return;
}

