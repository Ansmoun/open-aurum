// freeAttackEffectImages @ 00077038

void freeAttackEffectImages(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(DAT_0007705c + 0x77044);
  iVar2 = 0;
  do {
    if (*(short *)(param_1 * 0x52 + iVar1 + iVar2) < 0) {
      return;
    }
    iVar2 = iVar2 + 2;
    freeEffectImagesByEffectType();
  } while (iVar2 != 0x52);
  return;
}

