// checkGatePos @ 00057364

void checkGatePos(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int local_28 [4];
  int iStack_18;
  
  local_28[0] = *(int *)(DAT_00057484 + 0x5738c);
  local_28[1] = *(undefined4 *)(DAT_00057484 + 0x57390);
  local_28[2] = *(undefined4 *)(DAT_00057484 + 0x57394);
  local_28[3] = *(undefined4 *)(DAT_00057484 + 0x57398);
  piVar10 = (int *)(DAT_00057488 + 0x57384);
  iVar2 = cPtO((int)*(short *)(param_1 + 0x92));
  iVar3 = cPtO((int)*(short *)(param_1 + 0x94));
  iVar11 = *piVar10;
  puVar9 = *(undefined4 **)(DAT_0005748c + 0x573a4);
  iVar4 = checkPositionMoveO(iVar11,iVar2,iVar3,(int)*(char *)*puVar9,1);
  if ((iVar4 == 0) || (*(short *)(iVar11 + (iVar2 * 0x33 + iVar3 + DAT_00057494) * 2 + 2) == 200)) {
    piVar10 = local_28;
    iVar4 = *(int *)(DAT_00057490 + 0x573ce);
    do {
      iVar7 = *piVar10;
      piVar10 = piVar10 + 1;
      iVar8 = iVar7 * 2;
      iVar12 = iVar2 + *(char *)(iVar8 + iVar4);
      iVar8 = iVar3 + *(char *)(iVar4 + iVar8 + 1);
      if ((((-1 < iVar8) && (-1 < iVar12)) && (iVar12 < *(char *)(iVar11 + DAT_00057498))) &&
         (((iVar8 < *(char *)(iVar11 + DAT_0005749c) &&
           (iVar5 = checkPositionMoveO(iVar11,iVar12,iVar8,(int)*(char *)*puVar9,1), iVar5 != 0)) &&
          (*(short *)(iVar11 + (iVar12 * 0x33 + iVar8 + DAT_00057494) * 2 + 2) != 200)))) {
        uVar1 = cOtP(iVar12);
        *(undefined2 *)(param_1 + 0x92) = uVar1;
        uVar1 = cOtP(iVar8);
        *(undefined2 *)(param_1 + 0x94) = uVar1;
        uVar6 = getLargeDirection(iVar7);
        setUnitDirection(param_1,uVar6);
        return;
      }
    } while (piVar10 != &iStack_18);
  }
  return;
}

