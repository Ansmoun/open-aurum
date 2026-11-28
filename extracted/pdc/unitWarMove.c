// unitWarMove @ 00064808

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006481c) */
/* WARNING: Removing unreachable block (ram,0x0006481c) */

void unitWarMove(char *param_1,int param_2)

{
  char cVar1;
  short sVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short *psVar11;
  short *psVar12;
  char *pcVar13;
  int iVar14;
  char cVar15;
  int iVar16;
  char *pcVar17;
  int iVar18;
  int local_50;
  int local_4c;
  int local_30;
  int local_2c;
  int local_28;
  
  iVar16 = DAT_00064a74 + 0x6481a;
  switch(param_1[0x96]) {
  case '\x02':
    ACTION_ATTACK_commonAct(param_1);
    switchD_0006481c::caseD_4();
  case '\0':
  case '\x01':
    pcVar13 = *(char **)(iVar16 + DAT_00064a78);
    if (*pcVar13 != '\0') {
      iVar18 = getCurrentWeaponType();
      if (iVar18 == 2) {
        if (0 < **(int **)(iVar16 + DAT_00064a7c)) {
          *pcVar13 = '\0';
          switchD_0006481c::caseD_4();
          return;
        }
        **(int **)(iVar16 + DAT_00064a7c) = 8;
      }
      searchSwordUnitAttack(param_1);
      *pcVar13 = '\0';
      switchD_0006481c::caseD_4();
      return;
    }
    resetCombo();
    break;
  case '\x03':
    setUnitStatus(param_1,0);
    break;
  case '\x04':
    goto code_r0x00064f6a;
  }
  cVar15 = **(char **)(iVar16 + DAT_00064a80);
  if (cVar15 == '\b') {
    cVar15 = **(char **)(iVar16 + DAT_00064a84);
  }
  **(char **)(iVar16 + DAT_00064a84) = '\b';
  iVar18 = (int)cVar15;
  if (cVar15 == '\b') {
    if (param_1[0x96] != '\v') {
      setUnitStatus(param_1,0);
    }
code_r0x00064f6a:
    return;
  }
  setUnitDirection(param_1,iVar18);
  if (param_1[0x96] != '\v') {
    setUnitStatus(param_1,1);
  }
  psVar11 = (short *)(param_1 + 0x92);
  param_1[0xa0] = '\0';
  param_1[0xa1] = '\0';
  psVar12 = (short *)(param_1 + 0x94);
  pcVar13 = param_1 + 0x83;
  iVar5 = checkNextFieldMovePos
                    (param_2,(int)*psVar11,(int)*psVar12,(int)*param_1,iVar18,(int)*pcVar13,1);
  iVar14 = *(int *)(iVar16 + DAT_00064a88);
  if ((iVar5 == 0) || (iVar5 == -100)) {
    pcVar13 = param_1 + 0x83;
    psVar11 = (short *)(param_1 + 0x92);
    iVar8 = *(int *)(iVar16 + DAT_00064de0);
    iVar5 = (int)*psVar11 + (int)*pcVar13 * (int)*(char *)(iVar14 + iVar18 * 2);
    if (-1 < iVar5) {
      psVar12 = (short *)(param_1 + 0x94);
      iVar10 = iVar14 + iVar18 * 2;
      iVar9 = (int)*psVar12 + (int)*(char *)(iVar10 + 1) * (int)*pcVar13;
      if (((-1 < iVar9) && (iVar5 < *(short *)(iVar8 + DAT_00064de4))) &&
         (iVar9 < *(short *)(iVar8 + DAT_00064de8))) {
        iVar5 = cPtO();
        iVar10 = cPtO((int)*psVar12 + (int)*pcVar13 * (int)*(char *)(iVar10 + 1));
        iVar5 = (int)*(char *)(param_2 + iVar5 * 0x33 + iVar10 + DAT_00064dec + 4);
        if (((iVar5 != 0x7f) && (0 < iVar5)) &&
           (pcVar17 = (char *)(iVar5 * 0x1e0 + *(int *)(iVar16 + DAT_00064df0)),
           *(short *)(pcVar17 + 0xa6) == 0)) {
          uVar6 = cPtO((int)*(short *)(pcVar17 + 0x92));
          uVar7 = cPtO((int)*(short *)(pcVar17 + 0x94));
          removeUnitPosition(iVar8,uVar6,uVar7,(int)*pcVar17);
          uVar6 = checkNextFieldMovePos
                            (param_2,(int)*psVar11,(int)*psVar12,(int)*param_1,iVar18,(int)*pcVar13,
                             0);
          moveMap(param_1,iVar18,uVar6,0,1);
          uVar6 = cPtO((int)*psVar11);
          uVar7 = cPtO((int)*psVar12);
          putEvent(param_2,2,0,uVar6,uVar7);
          iVar16 = getRotateDirection((int)param_1[0x97],4);
          uVar6 = cPtO((int)*psVar11 + *(char *)(iVar14 + iVar16 * 2) * 0x12);
          uVar7 = cPtO((int)*psVar12 + *(char *)(iVar14 + iVar16 * 2 + 1) * 0x12);
          cVar15 = *pcVar17;
          goto LAB_00064c22;
        }
      }
    }
    iVar16 = checkNpcBox(iVar8,param_1,iVar18);
    if (iVar16 != 0) {
      switchD_0006481c::caseD_4();
      return;
    }
    local_30 = getRotateDirection(iVar18,2);
    local_2c = getRotateDirection(iVar18,0xfffffffe);
    local_50 = 1;
    local_28 = -1;
    bVar4 = true;
    bVar3 = true;
    iVar16 = 0;
    local_4c = 0;
    do {
      if (bVar3) {
        iVar8 = (int)*(short *)(param_1 + 0x92) + local_50 * *(char *)(iVar14 + local_30 * 2) * 0x12
        ;
        iVar10 = (int)*(short *)(param_1 + 0x94) +
                 local_50 * *(char *)(iVar14 + local_30 * 2 + 1) * 0x12;
        uVar6 = cPtO(iVar8);
        uVar7 = cPtO(iVar10);
        iVar5 = checkPositionMoveO(param_2,uVar6,uVar7,(int)*param_1,1);
        if (iVar5 == 0) {
          local_4c = 0;
          bVar3 = false;
        }
        else {
          cVar15 = *(char *)(iVar14 + iVar18 * 2 + 1);
          uVar6 = cPtO(iVar8 + *(char *)(iVar14 + iVar18 * 2) * 0x12);
          uVar7 = cPtO(iVar10 + cVar15 * 0x12);
          local_4c = checkPositionMoveO(param_2,uVar6,uVar7,(int)*param_1,1);
          bVar3 = true;
        }
      }
      if (bVar4) {
        iVar5 = (int)*(short *)(param_1 + 0x92) + local_50 * *(char *)(iVar14 + local_2c * 2) * 0x12
        ;
        iVar8 = (int)*(short *)(param_1 + 0x94) +
                local_50 * *(char *)(iVar14 + local_2c * 2 + 1) * 0x12;
        uVar6 = cPtO(iVar5);
        uVar7 = cPtO(iVar8);
        iVar16 = checkPositionMoveO(param_2,uVar6,uVar7,(int)*param_1,1);
        if (iVar16 == 0) {
          iVar16 = 0;
          bVar4 = false;
        }
        else {
          cVar15 = *(char *)(iVar14 + iVar18 * 2 + 1);
          uVar6 = cPtO(iVar5 + *(char *)(iVar14 + iVar18 * 2) * 0x12);
          uVar7 = cPtO(iVar8 + cVar15 * 0x12);
          iVar16 = checkPositionMoveO(param_2,uVar6,uVar7,(int)*param_1,1);
          bVar4 = true;
        }
      }
      if (iVar16 == 0) {
        if (local_4c != 0) goto LAB_00064e0a;
        if ((bool)(bVar4 | bVar3)) {
          iVar16 = 0;
          local_4c = 0;
        }
        else {
          if (local_28 == -1) {
            switchD_0006481c::caseD_4();
            return;
          }
          local_4c = 1;
          iVar16 = 0;
        }
      }
      else {
        if (local_4c == 0) goto LAB_00064e90;
        local_28 = local_50;
      }
      local_50 = local_50 + 1;
    } while (local_50 != 8);
    if (local_4c == 0) {
LAB_00064e90:
      if (iVar16 == 0) {
        return;
      }
      iVar16 = getRotateDirection(iVar18,0xffffffff);
      cVar15 = *(char *)(iVar14 + local_2c * 2 + 1);
      sVar2 = *(short *)(param_1 + 0x94);
      cVar1 = *(char *)(iVar14 + iVar18 * 2 + 1);
      iVar18 = cPtO((int)*(short *)(param_1 + 0x92) + *(char *)(iVar14 + local_2c * 2) * 0x12 +
                    *(char *)(iVar14 + iVar18 * 2) * 0x12);
      iVar5 = cPtO((int)sVar2 + cVar15 * 0x12 + cVar1 * 0x12);
      if (((-1 < iVar5) && (-1 < iVar18)) &&
         ((iVar18 < *(char *)(param_2 + DAT_00064f70) &&
          ((iVar5 < *(char *)(param_2 + DAT_00064f74) &&
           (iVar18 = checkPositionMoveO(param_2,iVar18,iVar5,(int)*param_1,0), iVar18 != 0)))))) {
        local_2c = iVar16;
      }
      cVar15 = (char)local_2c;
    }
    else {
LAB_00064e0a:
      iVar16 = getRotateDirection(iVar18,1);
      cVar15 = *(char *)(iVar14 + local_30 * 2 + 1);
      sVar2 = *(short *)(param_1 + 0x94);
      cVar1 = *(char *)(iVar14 + iVar18 * 2 + 1);
      iVar18 = cPtO((int)*(short *)(param_1 + 0x92) + *(char *)(iVar14 + local_30 * 2) * 0x12 +
                    *(char *)(iVar14 + iVar18 * 2) * 0x12);
      iVar5 = cPtO((int)sVar2 + cVar15 * 0x12 + cVar1 * 0x12);
      if ((((-1 < iVar5) && (-1 < iVar18)) && (iVar18 < *(char *)(param_2 + DAT_00064f70))) &&
         ((iVar5 < *(char *)(param_2 + DAT_00064f74) &&
          (iVar18 = checkPositionMoveO(param_2,iVar18,iVar5,(int)*param_1,0), iVar18 != 0)))) {
        local_30 = iVar16;
      }
      cVar15 = (char)local_30;
    }
    iVar16 = moveMap(param_1,(int)cVar15,(int)param_1[0x83],0,0);
    if (iVar16 == 0) {
      return;
    }
    uVar6 = cPtO((int)*(short *)(param_1 + 0x92));
    uVar7 = cPtO((int)*(short *)(param_1 + 0x94));
  }
  else {
    iVar8 = cPtO((int)*psVar11 + (int)*pcVar13 * (int)*(char *)(iVar14 + iVar18 * 2));
    iVar10 = cPtO((int)*psVar12 + (int)*pcVar13 * (int)*(char *)(iVar14 + iVar18 * 2 + 1));
    iVar8 = (int)*(char *)(param_2 + iVar8 * 0x33 + iVar10 + DAT_00064a8c + 4);
    if ((iVar8 != 0x7f) && (0 < iVar8)) {
      pcVar17 = (char *)(iVar8 * 0x1e0 + *(int *)(iVar16 + DAT_00064a90));
      if (*(short *)(pcVar17 + 0xa6) != 0) {
        switchD_0006481c::caseD_4();
        return;
      }
      uVar6 = cPtO((int)*(short *)(pcVar17 + 0x92));
      uVar7 = cPtO((int)*(short *)(pcVar17 + 0x94));
      iVar8 = *(int *)(iVar16 + DAT_00064a94);
      removeUnitPosition(iVar8,uVar6,uVar7,(int)*pcVar17);
      uVar6 = checkNextFieldMovePos
                        (param_2,(int)*psVar11,(int)*psVar12,(int)*param_1,iVar18,(int)*pcVar13,0);
      moveMap(param_1,iVar18,uVar6,0,1);
      uVar6 = cPtO((int)*psVar11);
      uVar7 = cPtO((int)*psVar12);
      putEvent(param_2,2,0,uVar6,uVar7);
      iVar16 = getRotateDirection((int)param_1[0x97],4);
      uVar6 = cPtO((int)*psVar11 + *(char *)(iVar14 + iVar16 * 2) * 0x12);
      uVar7 = cPtO((int)*psVar12 + *(char *)(iVar14 + iVar16 * 2 + 1) * 0x12);
      cVar15 = *pcVar17;
LAB_00064c22:
      dropUnit(iVar8,uVar6,uVar7,(int)cVar15,1);
      switchD_0006481c::caseD_4();
      return;
    }
    moveMap(param_1,iVar18,iVar5,0,1);
    uVar6 = cPtO((int)*(short *)(param_1 + 0x92));
    uVar7 = cPtO((int)*(short *)(param_1 + 0x94));
  }
  putEvent(param_2,2,0,uVar6,uVar7);
  switchD_0006481c::caseD_4();
  return;
}

