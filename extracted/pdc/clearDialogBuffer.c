// clearDialogBuffer @ 0005a71c

void clearDialogBuffer(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  iVar2 = DAT_0005a764;
  freeDialogHeadImg();
  iVar2 = iVar2 + 0x5a72a;
  pcVar4 = *(char **)(iVar2 + DAT_0005a768);
  for (iVar3 = 0; iVar1 = DAT_0005a774, iVar3 < *pcVar4; iVar3 = iVar3 + 1) {
    MC_knlFree(*(undefined4 *)(*(int *)(iVar2 + DAT_0005a76c) + iVar3 * 4));
    *(undefined2 *)(*(int *)(iVar2 + DAT_0005a770) + iVar3 * 2) = 0xffff;
  }
  *pcVar4 = '\0';
  **(undefined1 **)(iVar2 + iVar1) = 0xff;
  **(undefined4 **)(iVar2 + DAT_0005a778) = 0;
  return;
}

