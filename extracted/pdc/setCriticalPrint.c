// setCriticalPrint @ 00056ba0

void setCriticalPrint(byte param_1,undefined2 param_2,undefined2 param_3,undefined4 param_4)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  
  iVar3 = 0;
  pbVar1 = *(byte **)(DAT_00056bd0 + 0x56baa);
  pbVar2 = pbVar1;
  do {
    if (0x7f < *pbVar2) {
      iVar3 = iVar3 * 0xc;
      pbVar1[iVar3] = param_1;
      *(undefined2 *)(pbVar1 + iVar3 + 4) = param_3;
      *(undefined2 *)(pbVar1 + iVar3 + 2) = param_2;
      pbVar1[iVar3 + 6] = 10;
      *(undefined4 *)(pbVar1 + iVar3 + 8) = param_4;
      return;
    }
    iVar3 = iVar3 + 1;
    pbVar2 = pbVar2 + 0xc;
  } while (iVar3 != 10);
  return;
}

