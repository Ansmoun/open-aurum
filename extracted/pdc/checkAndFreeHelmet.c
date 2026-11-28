// checkAndFreeHelmet @ 00053730

undefined8 checkAndFreeHelmet(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = param_1 * 4;
  iVar1 = *(int *)(DAT_00053774 + 0x5373c);
  if (*(int *)(iVar3 + iVar1) != 0) {
    iVar2 = 0;
    do {
      if (*(int *)(*(int *)(iVar1 + iVar3) + iVar2 * 4 + 4) != 0) {
        GL_DestroyTexture();
        *(undefined4 *)(*(int *)(iVar1 + iVar3) + iVar2 * 4 + 4) = 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0xc);
    MC_knlFree(*(undefined4 *)(iVar1 + param_1 * 4));
    *(undefined4 *)(iVar1 + param_1 * 4) = 0;
  }
  return CONCAT44(param_1,param_1);
}

