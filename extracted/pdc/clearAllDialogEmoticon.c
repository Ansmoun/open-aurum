// clearAllDialogEmoticon @ 0005a68c

void clearAllDialogEmoticon(void)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = *(char **)(DAT_0005a6b4 + 0x5a69a);
  for (iVar2 = **(int **)(DAT_0005a6b0 + 0x5a696); iVar2 < *pcVar1; iVar2 = iVar2 + 1) {
    checkDialogHeadAndEmoticon(iVar2);
  }
  return;
}

