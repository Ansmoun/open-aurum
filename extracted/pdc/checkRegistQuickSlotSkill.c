// checkRegistQuickSlotSkill @ 00039974

undefined4 checkRegistQuickSlotSkill(int param_1)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = 0;
  while ((pcVar1 = (char *)(iVar2 + *(int *)(DAT_000399a0 + 0x3997e)), *pcVar1 != '\x03' ||
         (*(short *)(pcVar1 + 2) != param_1))) {
    iVar2 = iVar2 + 10;
    if (iVar2 == 0x50) {
      return 0;
    }
  }
  return 1;
}

