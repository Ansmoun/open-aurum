// loadDialogHeadImg @ 0005a0b8

void loadDialogHeadImg(void)

{
  int iVar1;
  int *piVar2;
  char *param0;
  
  iVar1 = DAT_0005a0f0;
  freeDialogHeadImg();
  piVar2 = *(int **)(iVar1 + 0x5a0c4);
  if (*piVar2 == 0) {
    param0 = *(char **)(DAT_0005a0f4 + 0x5a0d4);
    sprintf(param0,(char *)(DAT_0005a0fc + 0x5a0de),(int)**(char **)(DAT_0005a0f8 + 0x5a0d6));
    createImage(piVar2,param0);
  }
  return;
}

