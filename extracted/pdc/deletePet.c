// deletePet @ 0006bd10

void deletePet(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  
  iVar3 = *(int *)(DAT_0006bd54 + 0x6bd1a);
  pcVar4 = *(char **)(param_1 * 4 + iVar3);
  uVar1 = cPtO((int)*(short *)(pcVar4 + 0x92));
  uVar2 = cPtO((int)*(short *)(pcVar4 + 0x94));
  removeUnitPosition(*(undefined4 *)(DAT_0006bd58 + 0x6bd42),uVar1,uVar2,(int)*pcVar4,param_4);
  returnUnitToPool(pcVar4);
  *(undefined4 *)(param_1 * 4 + iVar3) = 0;
  return;
}

