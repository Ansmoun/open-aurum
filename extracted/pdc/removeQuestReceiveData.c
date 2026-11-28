// removeQuestReceiveData @ 00056ca4

void removeQuestReceiveData(int param_1)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0;
  psVar4 = *(short **)(DAT_00056cec + 0x56cae);
  sVar1 = *psVar4;
  while( true ) {
    if (sVar1 <= iVar5) {
      return;
    }
    psVar3 = (short *)(iVar5 * 2 + *(int *)(DAT_00056cf0 + 0x56cbe));
    if (*psVar3 == param_1) break;
    iVar5 = iVar5 + 1;
  }
  iVar2 = 0;
  for (; iVar5 < sVar1 + -1; iVar5 = iVar5 + 1) {
    *(undefined2 *)((int)psVar3 + iVar2) = *(undefined2 *)((int)psVar3 + iVar2 + 2);
    iVar2 = iVar2 + 2;
  }
  *psVar4 = sVar1 + -1;
  return;
}

