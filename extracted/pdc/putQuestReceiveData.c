// putQuestReceiveData @ 00056c58

void putQuestReceiveData(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  sVar1 = **(short **)(DAT_00056c9c + 0x56c62);
  iVar2 = *(int *)(DAT_00056ca0 + 0x56c70);
  while( true ) {
    if (sVar1 <= iVar3) {
      **(short **)(DAT_00056c9c + 0x56c62) = sVar1 + 1;
      *(short *)(iVar2 + sVar1 * 2) = (short)param_1;
      sortArray(iVar2,(int)(short)(sVar1 + 1),0,iVar2,param_4);
      return;
    }
    if (*(short *)(iVar2 + iVar3 * 2) == param_1) break;
    iVar3 = iVar3 + 1;
  }
  return;
}

