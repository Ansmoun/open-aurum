// setBossTargetArea @ 0006cb34

undefined8 setBossTargetArea(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar5 = **(int **)(DAT_0006cb80 + 0x6cb3e) * 8;
  sVar1 = *(short *)(iVar5 + *(int *)(DAT_0006cb84 + 0x6cb48));
  iVar5 = *(int *)(DAT_0006cb84 + 0x6cb48) + iVar5;
  sVar2 = *(short *)(iVar5 + 6);
  sVar3 = *(short *)(iVar5 + 2);
  iVar5 = getRandom((int)*(short *)(iVar5 + 4));
  iVar4 = getRandom((int)sVar2);
  uVar6 = 0xffffffff;
  setNewTarget(param_1,2,(sVar1 + iVar5) * 0x10000 >> 0x10,(sVar3 + iVar4) * 0x10000 >> 0x10,
               0xffffffff,param_2,param_3);
  return CONCAT44(param_2,uVar6);
}

