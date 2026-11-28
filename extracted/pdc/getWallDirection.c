// getWallDirection @ 00069a74

int getWallDirection(char *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  short *psVar5;
  short *psVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  uint uVar12;
  int local_28;
  int local_24;
  
  uVar12 = 1;
  do {
    uVar2 = getRotateDirection((int)param_1[0x97],(int)(char)uVar12);
    iVar8 = *(int *)(DAT_00069cc0 + 0x69a9e);
    iVar9 = uVar2 * 2;
    local_24 = (int)param_1[0x83];
    if ((uVar2 & 1) == 0) {
      local_28 = *(char *)(iVar8 + iVar9) * local_24;
      local_24 = *(char *)(iVar8 + iVar9 + 1) * local_24;
    }
    else {
      local_28 = __divsi3(local_24 * *(char *)(iVar8 + iVar9) * 7,10);
      local_24 = __divsi3(local_24 * *(char *)(iVar8 + iVar9 + 1) * 7,10);
    }
    iVar9 = DAT_00069cc4;
    psVar5 = (short *)(param_1 + 0x92);
    uVar3 = cPtO(*psVar5 + local_28);
    psVar6 = (short *)(param_1 + 0x94);
    uVar4 = cPtO(*psVar6 + local_24);
    uVar10 = *(undefined4 *)(iVar9 + 0x69b0e);
    iVar9 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
    if (iVar9 == 0) {
LAB_00069cb0:
      bVar1 = false;
    }
    else {
      uVar3 = cPtO((int)*psVar5);
      uVar4 = cPtO(*psVar6 + local_24);
      iVar9 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
      if (iVar9 == 0) {
        uVar3 = cPtO(*psVar5 + local_28);
        uVar4 = cPtO((int)*psVar6);
        iVar9 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
        if (iVar9 == 0) goto LAB_00069cb0;
      }
      bVar1 = true;
    }
    uVar2 = getRotateDirection((int)param_1[0x97],(int)(uVar12 * -0x1000000) >> 0x18);
    iVar11 = uVar2 * 2;
    iVar9 = (int)param_1[0x83];
    if ((uVar2 & 1) == 0) {
      local_24 = *(char *)(iVar8 + iVar11) * iVar9;
      iVar9 = iVar9 * *(char *)(iVar8 + iVar11 + 1);
    }
    else {
      local_24 = __divsi3(iVar9 * *(char *)(iVar8 + iVar11) * 7,10);
      iVar9 = __divsi3(iVar9 * *(char *)(iVar8 + iVar11 + 1) * 7,10);
    }
    psVar6 = (short *)(param_1 + 0x92);
    uVar3 = cPtO(*psVar6 + local_24);
    psVar5 = (short *)(param_1 + 0x94);
    uVar4 = cPtO(*psVar5 + iVar9);
    iVar8 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
    if (iVar8 == 0) {
LAB_00069cb6:
      if (bVar1) {
        cVar7 = -1;
        goto LAB_00069ca8;
      }
    }
    else {
      uVar3 = cPtO((int)*psVar6);
      uVar4 = cPtO(*psVar5 + iVar9);
      iVar8 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
      if (iVar8 == 0) {
        uVar3 = cPtO(*psVar6 + local_24);
        uVar4 = cPtO((int)*psVar5);
        iVar8 = checkPositionMoveO(uVar10,uVar3,uVar4,(int)*param_1,0);
        if (iVar8 == 0) goto LAB_00069cb6;
      }
      if (!bVar1) goto LAB_00069ca6;
    }
    uVar12 = uVar12 + 1 & 0xff;
  } while (uVar12 != 4);
  iVar8 = decideRunByRandomRate(0x32);
  cVar7 = -1;
  if (iVar8 != 0) {
LAB_00069ca6:
    cVar7 = '\x01';
  }
LAB_00069ca8:
  return (int)cVar7;
}

