// moveFieldUnitToTarget @ 0006a2b4

void moveFieldUnitToTarget(char *param_1,int param_2)

{
  short sVar1;
  short sVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  short *psVar11;
  int iVar12;
  char *pcVar13;
  int iVar14;
  int iVar15;
  int local_3c;
  int local_38;
  int local_30;
  uint local_20;
  
  sVar1 = *(short *)(param_1 + 0xa0);
  iVar14 = DAT_0006a590 + 0x6a2ca;
  if (sVar1 == 1) {
    iVar15 = *(int *)(iVar14 + DAT_0006a598) + *(short *)(param_1 + 0xa2) * 0x1e0;
    sVar1 = *(short *)(iVar15 + 0x94);
    iVar15 = (int)*(short *)(iVar15 + 0x92) - (int)*(short *)(param_1 + 0x92);
    sVar2 = *(short *)(param_1 + 0x94);
LAB_0006a33e:
    iVar12 = (int)sVar1 - (int)sVar2;
  }
  else {
    if (sVar1 == 2) {
      iVar15 = (int)*(short *)(param_1 + 0xa2) - (int)*(short *)(param_1 + 0x92);
      sVar1 = *(short *)(param_1 + 0xa4);
      sVar2 = *(short *)(param_1 + 0x94);
      goto LAB_0006a33e;
    }
    if (sVar1 == 0) {
      iVar15 = *(char *)(param_1[0x97] * 2 + *(int *)(iVar14 + DAT_0006a594)) * 0x12;
      iVar12 = *(char *)(*(int *)(iVar14 + DAT_0006a594) + param_1[0x97] * 2 + 1) * 0x12;
    }
    else {
      iVar12 = 0;
      iVar15 = 0;
    }
  }
  local_20 = getTargetDirection1(iVar15,iVar12);
  if (local_20 == 8) {
    return;
  }
  if (*(short *)(param_1 + 0xb4) == 0) {
    iVar9 = local_20 * 2;
    iVar8 = *(int *)(iVar14 + DAT_0006a594);
    local_3c = (int)param_1[0x83];
    if ((int)(local_20 << 0x1f) < 0) {
      local_30 = __divsi3(local_3c * *(char *)(iVar8 + iVar9) * 7,10);
      local_3c = __divsi3(local_3c * *(char *)(iVar8 + iVar9 + 1) * 7,10);
    }
    else {
      local_30 = *(char *)(iVar8 + iVar9) * local_3c;
      local_3c = *(char *)(iVar8 + iVar9 + 1) * local_3c;
    }
    if ((local_30 != 0) &&
       ((iVar15 + (iVar15 >> 0x1f) ^ iVar15 >> 0x1f) <
        (local_30 + (local_30 >> 0x1f) ^ local_30 >> 0x1f))) {
      local_30 = iVar15;
    }
    if ((local_3c != 0) &&
       ((iVar12 + (iVar12 >> 0x1f) ^ iVar12 >> 0x1f) <
        (local_3c + (local_3c >> 0x1f) ^ local_3c >> 0x1f))) {
      local_3c = iVar12;
    }
    psVar6 = (short *)(param_1 + 0x92);
    psVar11 = (short *)(param_1 + 0x94);
    uVar10 = cPtO(*psVar6 + local_30);
    uVar4 = cPtO(*psVar11 + local_3c);
    uVar5 = *(undefined4 *)(iVar14 + DAT_0006a59c);
    iVar14 = checkPositionMoveO(uVar5,uVar10,uVar4,(int)*param_1,0);
    if (iVar14 == 0) {
LAB_0006a83c:
      if (param_2 == 0) {
        return;
      }
      setUnitDirection(param_1,local_20);
      iVar14 = getWallDirection(param_1);
      pcVar13 = param_1 + 0x97;
      if (iVar14 == 1) {
        cVar3 = getRotateDirection((int)*pcVar13,0xffffffff);
        *pcVar13 = cVar3;
        param_1[0xb4] = '\x01';
        param_1[0xb5] = '\0';
        param_1[0xb6] = '\x01';
        param_1[0xb7] = '\0';
        return;
      }
      cVar3 = getRotateDirection((int)*pcVar13,1);
      *pcVar13 = cVar3;
      param_1[0xb4] = '\x01';
      param_1[0xb5] = '\0';
      param_1[0xb6] = -1;
      param_1[0xb7] = -1;
      return;
    }
    uVar10 = cPtO((int)*psVar6);
    uVar4 = cPtO(*psVar11 + local_3c);
    iVar14 = checkPositionMoveO(uVar5,uVar10,uVar4,(int)*param_1,0);
    if (iVar14 == 0) {
      uVar10 = cPtO(*psVar6 + local_30);
      uVar4 = cPtO((int)*psVar11);
      iVar14 = checkPositionMoveO(uVar5,uVar10,uVar4,(int)*param_1,0);
      if (iVar14 == 0) goto LAB_0006a83c;
    }
    moveMapP(param_1,local_20,local_30,local_3c,0,0);
LAB_0006a6b8:
    setUnitDirection(param_1,local_20);
LAB_0006a6bc:
    param_1[0xb4] = '\0';
    param_1[0xb5] = '\0';
  }
  else {
    if (param_2 == 0) {
      *(short *)(param_1 + 0xb4) = 0;
      return;
    }
    iVar9 = *(int *)(iVar14 + DAT_0006a594);
    uVar10 = *(undefined4 *)(iVar14 + DAT_0006a59c);
    if (*(short *)(param_1 + 0xa0) == 1) {
      iVar14 = *(int *)(iVar14 + DAT_0006a598) + *(short *)(param_1 + 0xa2) * 0x1e0;
      iVar15 = (int)*(short *)(iVar14 + 0x92) - (int)*(short *)(param_1 + 0x92);
      iVar12 = (int)*(short *)(iVar14 + 0x94) - (int)*(short *)(param_1 + 0x94);
      local_20 = getTargetDirection1(iVar15,iVar12);
      iVar14 = local_20 * 2;
      if ((local_20 & 1) == 0) {
        local_3c = (int)param_1[0x83];
        iVar8 = local_3c * *(char *)(iVar9 + iVar14);
        local_3c = *(char *)(iVar9 + iVar14 + 1) * local_3c;
      }
      else {
        iVar7 = (int)param_1[0x83];
        iVar8 = __divsi3(iVar7 * *(char *)(iVar9 + iVar14) * 7,10);
        local_3c = __divsi3(iVar7 * *(char *)(iVar9 + iVar14 + 1) * 7,10);
      }
      if ((iVar8 != 0) &&
         ((iVar15 + (iVar15 >> 0x1f) ^ iVar15 >> 0x1f) < (iVar8 + (iVar8 >> 0x1f) ^ iVar8 >> 0x1f)))
      {
        iVar8 = iVar15;
      }
      if ((local_3c != 0) &&
         ((iVar12 + (iVar12 >> 0x1f) ^ iVar12 >> 0x1f) <
          (local_3c + (local_3c >> 0x1f) ^ local_3c >> 0x1f))) {
        local_3c = iVar12;
      }
      psVar6 = (short *)(param_1 + 0x92);
      uVar4 = cPtO(*psVar6 + iVar8);
      psVar11 = (short *)(param_1 + 0x94);
      uVar5 = cPtO(*psVar11 + local_3c);
      iVar14 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
      if (iVar14 != 0) {
        uVar4 = cPtO((int)*psVar6);
        uVar5 = cPtO(*psVar11 + local_3c);
        iVar14 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
        if (iVar14 == 0) {
          uVar4 = cPtO(*psVar6 + iVar8);
          uVar5 = cPtO((int)*psVar11);
          iVar14 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
          if (iVar14 == 0) goto LAB_0006a6c2;
        }
        moveMapP(param_1,local_20,iVar8,local_3c,0,0);
        goto LAB_0006a6b8;
      }
    }
LAB_0006a6c2:
    cVar3 = getRotateDirection((int)param_1[0x97],(int)param_1[0xb6]);
    param_1[0x97] = cVar3;
    local_38 = 8;
    do {
      local_3c = (int)param_1[0x83];
      if ((local_20 & 1) == 0) {
        iVar8 = param_1[0x97] * 2;
        iVar14 = local_3c * *(char *)(iVar9 + iVar8);
        local_3c = *(char *)(iVar9 + iVar8 + 1) * local_3c;
      }
      else {
        iVar8 = param_1[0x97] * 2;
        iVar14 = __divsi3(local_3c * *(char *)(iVar9 + iVar8) * 7,10);
        local_3c = __divsi3(local_3c * *(char *)(iVar9 + iVar8 + 1) * 7,10);
      }
      if ((((iVar14 != 0) &&
           ((iVar15 + (iVar15 >> 0x1f) ^ iVar15 >> 0x1f) <
            (iVar14 + (iVar14 >> 0x1f) ^ iVar14 >> 0x1f))) && (local_3c != 0)) &&
         ((iVar12 + (iVar12 >> 0x1f) ^ iVar12 >> 0x1f) <
          (local_3c + (local_3c >> 0x1f) ^ local_3c >> 0x1f))) {
        iVar14 = iVar15;
        local_3c = iVar12;
      }
      psVar6 = (short *)(param_1 + 0x92);
      uVar4 = cPtO(*psVar6 + iVar14);
      psVar11 = (short *)(param_1 + 0x94);
      uVar5 = cPtO(*psVar11 + local_3c);
      iVar8 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
      if (iVar8 != 0) {
        uVar4 = cPtO((int)*psVar6);
        uVar5 = cPtO(*psVar11 + local_3c);
        iVar8 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
        if (iVar8 == 0) {
          uVar4 = cPtO(*psVar6 + iVar14);
          uVar5 = cPtO((int)*psVar11);
          iVar8 = checkPositionMoveO(uVar10,uVar4,uVar5,(int)*param_1,0);
          if (iVar8 == 0) goto LAB_0006a844;
        }
        moveMapP(param_1,(int)(char)local_20,iVar14,local_3c,0,0);
        if ((int)param_1[0x97] != (int)(char)local_20) {
          return;
        }
        goto LAB_0006a6bc;
      }
LAB_0006a844:
      cVar3 = getRotateDirection((int)param_1[0x97],
                                 (int)((uint)(byte)param_1[0xb6] * -0x1000000) >> 0x18);
      param_1[0x97] = cVar3;
      local_38 = local_38 + -1;
    } while (local_38 != 0);
  }
  return;
}

