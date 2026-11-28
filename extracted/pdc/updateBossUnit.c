// updateBossUnit @ 0006cd68

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006cd9a) */
/* WARNING: Removing unreachable block (ram,0x0006cd9a) */

void updateBossUnit(char *param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  short *psVar11;
  short *psVar12;
  int *piVar13;
  short local_20;
  
  iVar9 = DAT_0006d064 + 0x6cd78;
  uVar10 = (uint)*(short *)(param_1 + 0xac);
  iVar3 = getBossStatusGuardOff();
  if (iVar3 != 0) {
    setBossGuardOff(0);
    setUnitStatus(param_1,0xd);
  }
  switch(param_1[0x96]) {
  case '\0':
    setBossNextPattern(param_1);
    uVar8 = 3;
    break;
  case '\x01':
    iVar3 = moveBoss2Target(param_1);
    if (iVar3 != 0) {
      setBossTargetArea(param_1);
    }
    if ((int)uVar10 < **(int **)(iVar9 + DAT_0006d068)) {
      return;
    }
LAB_0006cde6:
    uVar8 = 0;
    break;
  default:
    goto switchD_0006cd9a_caseD_2;
  case '\x03':
    iVar3 = moveBoss2Target(param_1);
    if (iVar3 == 0) {
      return;
    }
    uVar8 = getBossDataValue(param_1,3);
    **(undefined4 **)(iVar9 + DAT_0006d068) = uVar8;
LAB_0006cf36:
    uVar8 = 0xc;
    break;
  case '\x04':
    if ((int)uVar10 < 0x1e) {
      if (uVar10 == 1) {
        putEvent(*(undefined4 *)(iVar9 + DAT_0006d070),2,0xb,7,(int)*(short *)(param_1 + 2));
      }
      else if (uVar10 == 10) {
        getRewardFromTarget(param_1);
        destroyMonster();
      }
      if ((**(uint **)(iVar9 + DAT_0006d080) & 3) == 0) {
        sVar2 = *(short *)(param_1 + 0x92);
        iVar3 = getfluctuantNumber(0x3c);
        sVar1 = *(short *)(param_1 + 0x94);
        iVar9 = getRandom(0x3c);
        uVar8 = getEffectTotalFrame(0xa3);
        createEffectObject(sVar2 + iVar3,sVar1 - iVar9,1,0,0xa3,uVar8);
        return;
      }
      return;
    }
    deleteUnit(1,(int)*param_1);
    **(undefined1 **)(iVar9 + DAT_0006d0b4) = 0;
    uVar6 = 0xe;
    uVar4 = *(undefined4 *)(iVar9 + DAT_0006d0b8);
    iVar3 = (int)**(char **)(iVar9 + DAT_0006d0bc);
    uVar8 = 0xf;
    goto LAB_0006d0ac;
  case '\v':
    piVar13 = *(int **)(iVar9 + DAT_0006d068);
    if ((int)uVar10 < *piVar13) {
      if ((param_1[0x98] == '#') && ((uVar10 & 1) == 0)) {
        psVar12 = (short *)(param_1 + 0x92);
        psVar11 = (short *)(param_1 + 0x94);
        iVar5 = (int)*psVar12 + **(char **)(iVar9 + DAT_0006d06c) * 0x12;
        iVar7 = (int)*psVar11 + (*(char **)(iVar9 + DAT_0006d06c))[1] * 0x12;
        uVar8 = cPtO(iVar5);
        uVar4 = cPtO(iVar7);
        uVar6 = *(undefined4 *)(iVar9 + DAT_0006d070);
        iVar3 = checkPositionMoveO(uVar6,uVar8,uVar4,(int)*param_1,1);
        if (iVar3 == 0) {
          return;
        }
        uVar8 = cPtO((int)*psVar12);
        uVar4 = cPtO((int)*psVar11);
        removeUnitPosition(uVar6,uVar8,uVar4,(int)*param_1);
        local_20 = (short)iVar7;
        sVar2 = (short)iVar5;
        *psVar12 = sVar2;
        *psVar11 = local_20;
        uVar8 = cPtO((int)sVar2);
        uVar4 = cPtO((int)*psVar11);
        setUnitMapObjPosition(uVar6,uVar8,uVar4,(int)*param_1,0);
        return;
      }
      if (param_1[0x83] < '\x01') {
        return;
      }
      iVar3 = moveBoss2Target(param_1);
      if (iVar3 == 0) {
        return;
      }
      setBossTargetArea(param_1);
      return;
    }
    if (param_1[0x98] != 'x') {
      iVar3 = **(int **)(iVar9 + DAT_0006d074);
      if (0 < iVar3) {
        **(int **)(iVar9 + DAT_0006d074) = iVar3 + -1;
        *piVar13 = 0;
        goto LAB_0006cf36;
      }
    }
    uVar8 = 0xd;
    if (*(short *)(param_1 + 2) == 0x6f) goto LAB_0006cde6;
    break;
  case '\f':
    if ((int)uVar10 < **(int **)(iVar9 + DAT_0006d068)) {
      callBossReadyAttackEffect(param_1,uVar10);
      return;
    }
    setUnitStatus(param_1,0xb);
    useBossSkill(param_1);
    return;
  case '\r':
    setUnitStatus(param_1,0xe);
    uVar8 = getBossDataValue(param_1,4);
    **(undefined4 **)(iVar9 + DAT_0006d068) = uVar8;
    param_1[0xc9] = '\x05';
    *(undefined4 *)(param_1 + 0xcc) = DAT_0006d078;
    return;
  case '\x0e':
    piVar13 = *(int **)(iVar9 + DAT_0006d068);
    if ((int)uVar10 < *piVar13) {
      return;
    }
    iVar3 = getBossDataValue(param_1,0);
    param_1[0x83] = (char)iVar3;
    if ((iVar3 * 0x1000000 < 1) || (iVar3 = decideRunByRandomRate(0x32), iVar3 == 0)) {
      setUnitStatus(param_1,0);
    }
    else {
      setBossTargetArea();
      setUnitStatus(param_1,1);
      iVar3 = getRandom(10);
      *piVar13 = iVar3 + 0x1e + **(char **)(iVar9 + DAT_0006d07c) * -5;
    }
    uVar8 = 0;
    param_1[0xc9] = '\0';
    if (*(short *)(param_1 + 2) != 0x6f) {
      return;
    }
    uVar4 = *(undefined4 *)(iVar9 + DAT_0006d070);
    iVar3 = 0;
    uVar6 = 0x11;
LAB_0006d0ac:
    putEvent(uVar4,2,uVar6,uVar8,iVar3);
    goto switchD_0006cd9a_caseD_2;
  }
  setUnitStatus(param_1,uVar8);
switchD_0006cd9a_caseD_2:
  return;
}

