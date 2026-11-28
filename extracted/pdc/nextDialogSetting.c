// nextDialogSetting @ 0005a6b8

undefined4 nextDialogSetting(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  iVar2 = DAT_0005a704 + 0x5a6c2;
  piVar3 = *(int **)(iVar2 + DAT_0005a708);
  piVar4 = *(int **)(iVar2 + DAT_0005a70c);
  while( true ) {
    iVar1 = *piVar3 + *piVar4;
    if (iVar1 < **(int **)(iVar2 + DAT_0005a710)) {
      *piVar3 = iVar1;
      return 0;
    }
    iVar1 = **(int **)(iVar2 + DAT_0005a714) + 1;
    **(int **)(iVar2 + DAT_0005a714) = iVar1;
    if (**(char **)(iVar2 + DAT_0005a718) <= iVar1) break;
    iVar1 = checkDialogHeadAndEmoticon();
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

