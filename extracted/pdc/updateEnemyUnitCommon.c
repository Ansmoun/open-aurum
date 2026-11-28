// updateEnemyUnitCommon @ 00064260

void updateEnemyUnitCommon(char *param_1)

{
  short sVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  short extraout_r1;
  undefined4 *puVar6;
  int *piVar7;
  int extraout_r1_00;
  byte bVar8;
  undefined4 *puVar9;
  int iVar10;
  char *pcVar11;
  int iVar12;
  short *psVar13;
  
  iVar10 = DAT_00064588 + 0x64272;
  if (((param_1[0x96] != '\x04') &&
      (__aeabi_idivmod((int)*(short *)(param_1 + 0xac),5), extraout_r1 == 0)) && (0 < param_1[0x2e])
     ) {
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) - (int)param_1[0x2e];
    setDamagePrint(0,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94));
    if (*(int *)(param_1 + 0x1c) < 1) {
      param_1[0x1c] = '\0';
      param_1[0x1d] = '\0';
      param_1[0x1e] = '\0';
      param_1[0x1f] = '\0';
      getRewardFromTarget(param_1);
      putEvent(*(undefined4 *)(iVar10 + DAT_0006458c),2,0xb,7,(int)*(short *)(param_1 + 2));
      setUnitStatus(param_1,4);
    }
  }
  if (param_1[0x96] != '\x04') {
    bVar8 = param_1[0xd5];
    if ((-1 < (int)((uint)bVar8 << 0x18)) &&
       (bVar8 = bVar8 - 1, param_1[0xd5] = bVar8, bVar8 == 0xff)) {
      resetCardEffect(param_1);
    }
  }
  cVar2 = param_1[0x96];
  if (cVar2 == '\x03') {
    psVar13 = (short *)(param_1 + 0xa2);
    sVar1 = *psVar13;
    if (sVar1 == -1) {
      setUnitStatus(param_1,0);
      param_1[0xa0] = '\0';
      param_1[0xa1] = '\0';
      *psVar13 = sVar1;
      return;
    }
    iVar12 = sVar1 * 0x1e0 + *(int *)(iVar10 + DAT_000645a4);
    if (*(char *)(iVar12 + 0x96) == '\x04') {
      setUnitStatus(param_1,0);
      param_1[0xa0] = '\0';
      param_1[0xa1] = '\0';
      *psVar13 = -1;
      return;
    }
    iVar4 = closeUnitBetweenP(param_1,iVar12,*(undefined4 *)(param_1 + 0x14));
    if (iVar4 == 0) {
      uVar5 = 0;
      if (*(short *)(**(short **)(iVar10 + DAT_00064590) * 0x24 + *(int *)(iVar10 + DAT_00064594))
          == 6) {
        if (*(short *)(param_1 + 0xac) < 0xf0) {
LAB_0006457e:
          moveFieldUnitToTarget(param_1,1);
          return;
        }
      }
      else if (*(short *)(param_1 + 0xac) < 0x3c) goto LAB_0006457e;
    }
    else {
      uVar5 = getTargetDirectionU(param_1,iVar12);
      setUnitDirection(param_1,uVar5);
      if (0 < *(short *)(param_1 + 0xae)) {
        return;
      }
      uVar5 = 2;
    }
    goto LAB_000646f2;
  }
  if (cVar2 < '\x04') {
    if (cVar2 != '\x01') {
      if ('\x01' < cVar2) {
        iVar12 = getMiniDirectionOld((int)param_1[0x97]);
        iVar10 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 +
                                            *(int *)(iVar10 + DAT_000646fc)) +
                                    (iVar12 + 8) * 0x42 + 0x388);
        if (iVar10 < 1) {
          return;
        }
        __aeabi_idivmod((int)*(short *)(param_1 + 0xac),iVar10);
        if (extraout_r1_00 == iVar10 + -1) {
          ACTION_ATTACK_commonAct(param_1);
          return;
        }
        return;
      }
      if (cVar2 != '\0') {
        return;
      }
      if (*(short *)(**(short **)(iVar10 + DAT_00064590) * 0x24 + *(int *)(iVar10 + DAT_00064594))
          == 6) {
        puVar9 = *(undefined4 **)(iVar10 + DAT_0006459c);
        if (*(short *)(param_1 + 0xa0) == 1) {
          puVar6 = puVar9;
          for (iVar12 = 0; iVar12 < **(char **)(iVar10 + DAT_00064598); iVar12 = iVar12 + 1) {
            pcVar11 = (char *)*puVar6;
            puVar6 = puVar6 + 1;
            if ((int)*pcVar11 == (int)*(short *)(param_1 + 0xa2)) goto LAB_000643d6;
          }
        }
        piVar7 = puVar9 + 0x50;
        for (iVar12 = 0; iVar12 < (*(char **)(iVar10 + DAT_00064598))[2]; iVar12 = iVar12 + 1) {
          iVar4 = *piVar7;
          piVar7 = piVar7 + 1;
          if (*(short *)(iVar4 + 2) == 0x112) {
            param_1[0xa0] = '\x01';
            param_1[0xa1] = '\0';
            *(short *)(param_1 + 0xa2) = (short)*(char *)puVar9[iVar12 + 0x50];
            param_1[0xb4] = '\0';
            param_1[0xb5] = '\0';
            goto LAB_000643d6;
          }
        }
      }
      else {
        iVar12 = searchAndSetEnemyTarget(param_1,1,**(undefined4 **)(iVar10 + DAT_000645a0));
        if (iVar12 != 0) goto LAB_000643d6;
      }
      iVar10 = setNewFreeMove(param_1,*(undefined4 *)(iVar10 + DAT_0006458c));
      if (iVar10 == 0) {
        return;
      }
      uVar5 = 1;
      goto LAB_000646f2;
    }
    uVar5 = cPtO((int)*(short *)(param_1 + 0x92));
    uVar3 = cPtO((int)*(short *)(param_1 + 0x94));
    iVar10 = checkPositionMoveO(*(undefined4 *)(iVar10 + DAT_0006458c),uVar5,uVar3,(int)*param_1,1);
    if (iVar10 == 0) {
      iVar10 = decideRunByRandomRate(0x32);
      pcVar11 = param_1 + 0x97;
      if (iVar10 == 0) {
        cVar2 = getRotateDirection((int)*pcVar11,1);
        *pcVar11 = cVar2;
        param_1[0xb4] = '\x01';
        param_1[0xb5] = '\0';
        param_1[0xb6] = -1;
        param_1[0xb7] = -1;
        return;
      }
      cVar2 = getRotateDirection((int)*pcVar11,0xffffffff);
      *pcVar11 = cVar2;
      param_1[0xb4] = '\x01';
      param_1[0xb5] = '\0';
      param_1[0xb6] = '\x01';
      param_1[0xb7] = '\0';
      return;
    }
    moveFieldUnitToTarget(param_1,0);
    if (((*(short *)(param_1 + 0xa0) == 2) &&
        ((*(short *)(param_1 + 0xa2) != *(short *)(param_1 + 0x92) ||
         (*(short *)(param_1 + 0xa4) != *(short *)(param_1 + 0x94))))) &&
       (*(short *)(param_1 + 0xac) < 0xf)) {
      return;
    }
  }
  else {
    if (cVar2 == '\x05') {
      if (*(short *)(param_1 + 0xac) < 2) {
        return;
      }
      param_1[0xc9] = param_1[0xca];
      *(undefined4 *)(param_1 + 0xcc) = *(undefined4 *)(param_1 + 0xd0);
      if (*(short *)(param_1 + 0xac) < 8) {
        return;
      }
      uVar5 = 0x2d;
      if (param_1[0xd4] == '\"') goto LAB_000646f2;
      setUnitStatus(param_1,0);
      if (*(short *)(**(short **)(iVar10 + DAT_00064700) * 0x24 + *(int *)(iVar10 + DAT_00064704))
          != 6) {
        return;
      }
      iVar10 = searchAndSetEnemyTarget(param_1,1,**(undefined4 **)(iVar10 + DAT_00064708));
      if (iVar10 == 0) {
        return;
      }
LAB_000643d6:
      uVar5 = 3;
      goto LAB_000646f2;
    }
    if (cVar2 < '\x05') {
      if (*(short *)(param_1 + 0xa6) != 1) {
        return;
      }
      if (*(short *)(param_1 + 0xac) < 6) {
        return;
      }
      iVar12 = getEnemyType(param_1);
      if (iVar12 == 4) {
        **(undefined4 **)(iVar10 + DAT_0006470c) = 0;
      }
      setDamagePrint(8,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),8);
      createParticleObject((int)*(short *)(param_1 + 0x92),*(short *)(param_1 + 0x94) + -0x28,1,3,0)
      ;
      deleteUnit(1,(int)*param_1);
      return;
    }
    if (cVar2 != '\n') {
      if (cVar2 != '-') {
        return;
      }
      if (param_1[0xd4] == '\"') {
        uVar5 = getRotateDirection((int)param_1[0x97],2);
        setUnitDirection(param_1,uVar5);
        return;
      }
      return;
    }
    if (*(short *)(param_1 + 0xac) < 5) {
      return;
    }
  }
  uVar5 = 0;
LAB_000646f2:
  setUnitStatus(param_1,uVar5);
  return;
}

