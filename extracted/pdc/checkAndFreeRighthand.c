// checkAndFreeRighthand @ 000543c8

undefined8 checkAndFreeRighthand(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = param_1 * 4;
  iVar1 = *(int *)(DAT_0005440c + 0x543d4);
  if (*(int *)(iVar3 + iVar1) != 0) {
    iVar2 = 0;
    do {
      if (*(int *)(*(int *)(iVar1 + iVar3) + iVar2 * 4 + 4) != 0) {
        GL_DestroyTexture();
        *(undefined4 *)(*(int *)(iVar1 + iVar3) + iVar2 * 4 + 4) = 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0x32);
    MC_knlFree(*(undefined4 *)(iVar1 + param_1 * 4));
    *(undefined4 *)(iVar1 + param_1 * 4) = 0;
  }
  return CONCAT44(param_1,param_1);
}

