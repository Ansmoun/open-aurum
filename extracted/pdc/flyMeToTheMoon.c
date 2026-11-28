// flyMeToTheMoon @ 0005778c

void flyMeToTheMoon(int param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  short *psVar8;
  int *piVar9;
  int iVar10;
  int local_28;
  int local_24;
  
  if ((0 < param_3) && ((*(short *)(param_2 + 0xa6) != 1 || (2 < (byte)param_2[0x12] - 8)))) {
    if (param_1 == 0) {
      cVar1 = getRotateDirection((int)param_2[0x97],4);
    }
    else {
      cVar1 = getTargetDirectionU(param_1,param_2);
    }
    iVar2 = isBoss(param_2);
    if (iVar2 == 0) {
      local_24 = 1;
      if (0x12 < param_3) {
        local_24 = __divsi3(param_3,0x12);
        param_3 = 0x12;
      }
      iVar2 = cVar1 * 2;
      iVar3 = param_3 * *(char *)(iVar2 + *(int *)(DAT_0005795c + 0x577f6));
      param_3 = param_3 * *(char *)(*(int *)(DAT_0005795c + 0x577f6) + iVar2 + 1);
      iVar2 = 1;
      if (*(short *)(param_2 + 0xa6) == 0) {
        iVar4 = isBoss(param_1);
        iVar2 = 0;
        if (iVar4 != 0) {
          iVar2 = 1;
        }
      }
      psVar8 = (short *)(param_2 + 0x92);
      psVar5 = (short *)(param_2 + 0x94);
      local_28 = 0;
      while ((iVar4 = cPtO(*psVar8 + iVar3), iVar2 <= iVar4 &&
             (iVar4 = cPtO(*psVar5 + param_3), iVar2 <= iVar4))) {
        piVar9 = (int *)(DAT_00057960 + 0x57868);
        iVar4 = cPtO(*psVar8 + iVar3);
        iVar10 = *piVar9;
        if (*(char *)(iVar10 + DAT_00057964) - iVar2 <= iVar4) {
          return;
        }
        iVar4 = cPtO(*psVar5 + param_3);
        if (*(char *)(iVar10 + DAT_00057968) - iVar2 <= iVar4) {
          return;
        }
        uVar6 = cPtO(*psVar8 + iVar3);
        uVar7 = cPtO(*psVar5 + param_3);
        iVar4 = checkPositionMoveO(iVar10,uVar6,uVar7,(int)*param_2,0);
        if (iVar4 == 0) {
          return;
        }
        uVar6 = cPtO((int)*psVar8);
        uVar7 = cPtO(*psVar5 + param_3);
        iVar4 = checkPositionMoveO(iVar10,uVar6,uVar7,(int)*param_2,0);
        if (iVar4 == 0) {
          uVar6 = cPtO(*psVar8 + iVar3);
          uVar7 = cPtO((int)*psVar5);
          iVar4 = checkPositionMoveO(iVar10,uVar6,uVar7,(int)*param_2,0);
          if (iVar4 == 0) {
            return;
          }
        }
        moveMapP(param_2,(int)param_2[0x97],iVar3,param_3,0,0);
        uVar6 = getRotateDirection((int)cVar1,4);
        setUnitDirection(param_2,uVar6);
        local_28 = local_28 + 1;
        if (local_24 <= local_28) {
          return;
        }
      }
    }
  }
  return;
}

