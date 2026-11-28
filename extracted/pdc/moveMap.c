// moveMap @ 00069cc8

bool moveMap(char *param_1,int param_2,int param_3,undefined4 param_4,char param_5)

{
  char cVar1;
  short sVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  short extraout_r1;
  undefined4 uVar9;
  short *psVar10;
  int iVar11;
  short *psVar12;
  int iVar13;
  undefined4 uVar14;
  char *pcVar15;
  int iVar16;
  int iVar17;
  
  iVar4 = cPtO((int)*(short *)(param_1 + 0x92));
  iVar5 = cPtO((int)*(short *)(param_1 + 0x94));
  iVar6 = isHeroUnit(param_1);
  iVar16 = DAT_00069fa8 + 0x69d06;
  if (param_2 << 0x1f < 0) {
    param_3 = __divsi3(param_3 * 7,10);
  }
  if (iVar6 != 0) {
    iVar6 = checkActivatedSkillBuff(param_1,0x31);
    if (iVar6 != 0) {
      return false;
    }
    iVar6 = checkActivatedSkillBuff(param_1,0x32);
    if (iVar6 != 0) {
      return false;
    }
    iVar6 = checkActivatedSkillBuff(param_1,0x2e);
    if (iVar6 != 0) {
      iVar6 = getSkillDetailDataValue
                        (0x2e,(int)*(char *)(*(int *)(iVar16 + DAT_00069fac) + 0x2e) +
                              (int)*(char *)(*(int *)(iVar16 + DAT_00069fb0) + 0x2e));
      param_3 = param_3 + iVar6;
      if (0x11 < param_3) {
        param_3 = 0x11;
      }
    }
  }
  iVar13 = *(int *)(iVar16 + DAT_00069fb4);
  iVar6 = cPtO((int)*(short *)(param_1 + 0x92) + param_3 * *(char *)(param_2 * 2 + iVar13));
  iVar7 = cPtO((int)*(short *)(param_1 + 0x94) + param_3 * *(char *)(iVar13 + param_2 * 2 + 1));
  bVar3 = iVar5 != iVar7 || iVar4 != iVar6;
  if (iVar5 != iVar7 || iVar4 != iVar6) {
    uVar9 = *(undefined4 *)(iVar16 + DAT_00069fb8);
    iVar6 = setUnitMapObjPosition(uVar9,iVar6,iVar7,(int)*param_1,param_4);
    if (iVar6 != 0) {
      removeUnitPosition(uVar9,iVar4,iVar5,(int)*param_1);
      goto LAB_00069de6;
    }
  }
  else {
LAB_00069de6:
    if ((param_2 == 0) || (param_2 == 4)) {
      psVar10 = (short *)(param_1 + 0x92);
      sVar2 = *psVar10;
      __aeabi_idivmod((int)sVar2,0x12);
      if (extraout_r1 < 6) {
        *psVar10 = (sVar2 + 6) - extraout_r1;
      }
      else if (0xc < extraout_r1) {
        *psVar10 = (sVar2 + 0xc) - extraout_r1;
      }
    }
    *(short *)(param_1 + 0x92) =
         (short)param_3 * (short)*(char *)(iVar13 + param_2 * 2) + *(short *)(param_1 + 0x92);
    *(short *)(param_1 + 0x94) =
         (short)*(char *)(iVar13 + param_2 * 2 + 1) * (short)param_3 + *(short *)(param_1 + 0x94);
  }
  if (param_5 != '\0') {
    return bVar3;
  }
  uVar9 = cPtO((int)*(short *)(param_1 + 0x92));
  uVar8 = cPtO((int)*(short *)(param_1 + 0x94));
  uVar14 = *(undefined4 *)(iVar16 + DAT_00069fb8);
  iVar4 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
  if (iVar4 != 0) {
    return bVar3;
  }
  pcVar15 = param_1 + 0x97;
  iVar5 = getRotateDirection((int)*pcVar15,2);
  iVar4 = getRotateDirection((int)*pcVar15,0xfffffffe);
  iVar6 = getRotateDirection((int)*pcVar15,4);
  iVar17 = iVar5 * 2;
  iVar7 = (int)*(short *)(param_1 + 0x92) + *(char *)(iVar13 + iVar17) * 0x12;
  iVar11 = (int)*(short *)(param_1 + 0x94) + *(char *)(iVar13 + iVar17 + 1) * 0x12;
  uVar9 = cPtO(iVar7);
  uVar8 = cPtO(iVar11);
  iVar16 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
  if (iVar16 != 0) {
    cVar1 = *(char *)(iVar13 + iVar6 * 2 + 1);
    uVar9 = cPtO(iVar7 + *(char *)(iVar13 + iVar6 * 2) * 0x12);
    uVar8 = cPtO(iVar11 + cVar1 * 0x12);
    iVar16 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
    if (iVar16 != 0) {
      iVar6 = 0;
      do {
        cVar1 = *(char *)(iVar13 + iVar17 + 1);
        sVar2 = *(short *)(param_1 + 0x94);
        uVar9 = cPtO((int)*(short *)(param_1 + 0x92) + iVar6 * *(char *)(iVar13 + iVar17));
        uVar8 = cPtO((int)sVar2 + iVar6 * cVar1);
        iVar4 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
        if (iVar4 != 0) goto LAB_0006a128;
        iVar6 = iVar6 + 1;
      } while (iVar6 != 0x12);
      iVar6 = 0;
LAB_0006a128:
      iVar4 = iVar5;
      goto LAB_0006a0a6;
    }
  }
  iVar16 = iVar4 * 2;
  iVar7 = (int)*(short *)(param_1 + 0x92) + *(char *)(iVar13 + iVar16) * 0x12;
  iVar11 = (int)*(short *)(param_1 + 0x94) + *(char *)(iVar13 + iVar16 + 1) * 0x12;
  uVar9 = cPtO(iVar7);
  uVar8 = cPtO(iVar11);
  iVar5 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
  if (iVar5 != 0) {
    cVar1 = *(char *)(iVar13 + iVar6 * 2 + 1);
    uVar9 = cPtO(iVar7 + *(char *)(iVar13 + iVar6 * 2) * 0x12);
    uVar8 = cPtO(iVar11 + cVar1 * 0x12);
    iVar5 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
    if (iVar5 != 0) {
      iVar6 = 0;
      do {
        cVar1 = *(char *)(iVar13 + iVar16 + 1);
        sVar2 = *(short *)(param_1 + 0x94);
        uVar9 = cPtO((int)*(short *)(param_1 + 0x92) + iVar6 * *(char *)(iVar13 + iVar16));
        uVar8 = cPtO((int)sVar2 + iVar6 * cVar1);
        iVar5 = checkPositionMoveO(uVar14,uVar9,uVar8,(int)*param_1,1);
        if (iVar5 != 0) {
          goto LAB_0006a0a6;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 != 0x12);
      iVar6 = 0;
      goto LAB_0006a0a6;
    }
  }
  iVar6 = 0;
  iVar4 = iVar6;
LAB_0006a0a6:
  psVar12 = (short *)(param_1 + 0x92);
  uVar9 = cPtO((int)*psVar12);
  psVar10 = (short *)(param_1 + 0x94);
  uVar8 = cPtO((int)*psVar10);
  iVar4 = (iVar4 << 0x18) >> 0x17;
  removeUnitPosition(uVar14,uVar9,uVar8,(int)*param_1);
  sVar2 = (short)iVar6 * (short)*(char *)(iVar13 + iVar4) + *psVar12;
  *psVar12 = sVar2;
  *psVar10 = (short)*(char *)(iVar13 + iVar4 + 1) * (short)iVar6 + *psVar10;
  uVar9 = cPtO((int)sVar2);
  uVar8 = cPtO((int)*psVar10);
  setUnitMapObjPosition(uVar14,uVar9,uVar8,(int)*param_1,param_4);
  return bVar3;
}

