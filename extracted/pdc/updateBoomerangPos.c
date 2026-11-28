// updateBoomerangPos @ 00066eb4

undefined8 updateBoomerangPos(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar3 = *(int *)(param_1 + 0x1c) - *(int *)(param_1 + 0x14);
  iVar5 = *(int *)(param_1 + 0x10);
  iVar7 = *(int *)(param_1 + 0x18);
  iVar1 = mathCos(0xfffffff6);
  iVar7 = iVar7 - iVar5;
  iVar1 = iVar7 * iVar1;
  iVar2 = mathSin(0xfffffff6);
  *(int *)(param_1 + 0x18) = iVar5 + (iVar1 - iVar3 * iVar2 >> 10);
  iVar6 = *(int *)(param_1 + 0x14);
  iVar2 = mathSin(0xfffffff6);
  iVar5 = mathCos(0xfffffff6);
  iVar4 = *(int *)(param_1 + 0x20);
  iVar6 = iVar6 + (iVar2 * iVar7 + iVar3 * iVar5 >> 10);
  *(int *)(param_1 + 0x1c) = iVar6;
  iVar2 = __divsi3(*(int *)(param_1 + 0x18) - iVar4,10);
  *(int *)(param_1 + 0x20) = iVar4 + iVar2;
  iVar5 = *(int *)(param_1 + 0x24);
  iVar2 = __divsi3(iVar6 - iVar5,10);
  *(int *)(param_1 + 0x24) = iVar5 + iVar2;
  return CONCAT44(iVar1,iVar3);
}

