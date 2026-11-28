// updateUnitMovingForward @ 00066f88

void updateUnitMovingForward(int param_1,undefined4 param_2,int param_3)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  undefined4 uVar8;
  char *pcVar9;
  short *psVar10;
  short local_1c;
  
  iVar5 = DAT_00067070;
  iVar6 = *(char *)(param_1 + 0xc) * 2;
  pcVar9 = (char *)(*(int *)(param_1 + 8) * 0x1e0 + *(int *)(DAT_00067068 + 0x66f9e));
  psVar7 = (short *)(pcVar9 + 0x92);
  psVar10 = (short *)(pcVar9 + 0x94);
  iVar2 = (int)*psVar7 + param_3 * *(char *)(iVar6 + *(int *)(DAT_0006706c + 0x66fb8));
  iVar6 = (int)*psVar10 + *(char *)(*(int *)(DAT_0006706c + 0x66fb8) + iVar6 + 1) * param_3;
  uVar3 = cPtO(iVar2);
  uVar4 = cPtO(iVar6);
  uVar8 = *(undefined4 *)(iVar5 + 0x66fe6);
  iVar5 = checkPositionMoveO(uVar8,uVar3,uVar4,(int)*pcVar9,0);
  if (iVar5 != 0) {
    uVar3 = cPtO((int)*psVar7);
    uVar4 = cPtO((int)*psVar10);
    removeUnitPosition(uVar8,uVar3,uVar4,(int)*pcVar9);
    local_1c = (short)iVar6;
    sVar1 = (short)iVar2;
    *psVar7 = sVar1;
    *psVar10 = local_1c;
    uVar3 = cPtO((int)sVar1);
    uVar4 = cPtO((int)*psVar10);
    setUnitMapObjPosition(uVar8,uVar3,uVar4,(int)*pcVar9,0);
    *(int *)(param_1 + 0x20) = (int)*psVar7;
    *(int *)(param_1 + 0x24) = (int)*psVar10;
  }
  return;
}

