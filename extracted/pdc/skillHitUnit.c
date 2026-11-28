// skillHitUnit @ 00062818

void skillHitUnit(int param_1,int param_2,undefined4 param_3,byte *param_4)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int iVar13;
  short *psVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  bool bVar18;
  int local_40;
  int local_3c;
  int local_38;
  uint local_2c;
  uint local_28;
  
  iVar17 = DAT_000629a8 + 0x6282a;
  sVar2 = **(short **)(iVar17 + DAT_000629ac);
  if (*(short *)(param_1 + 2) < 0) {
    FUN_0006319c();
  }
  if (*(short *)(param_4 + 2) < 0) {
    FUN_0006319c();
  }
  if (*(short *)(param_4 + 0xa6) == 2) {
    FUN_0006319c();
  }
  if (param_4[0x96] == 4) {
    FUN_0006319c();
  }
  uVar7 = isHeroUnit(param_1);
  bVar18 = uVar7 == 0;
  if (bVar18) {
    local_28 = (uint)(*(short *)(param_1 + 0xa6) == 0);
    if (**(int **)(iVar17 + DAT_000629b0) < 1) {
      iVar13 = (int)*(short *)(*(int *)(iVar17 + DAT_000629b4) + 0x1a8);
      iVar8 = 0;
      if ((-1 < iVar13) && (*(char *)(iVar13 * 9 + *(int *)(iVar17 + DAT_000629b8)) == '\t')) {
        iVar8 = (int)*(short *)(param_4 + 0x80) / 2;
      }
      goto LAB_000628d0;
    }
LAB_000628d8:
    uVar3 = *(ushort *)(param_4 + 0x92);
    param_4 = param_4 + 0x94;
    sVar4 = *(short *)param_4;
    while( true ) {
      uVar9 = 7;
LAB_0006297a:
      setDamagePrint(uVar9,(int)((uVar3 - 0xf) * 0x10000) >> 0x10,(int)sVar4,0xffffffff);
      FUN_0006319c();
LAB_00062986:
      iVar8 = canBossDamage(param_4);
      if (iVar8 != 0) break;
      uVar3 = *(ushort *)(param_4 + 0x92);
      param_4 = param_4 + 0x94;
      sVar4 = *(short *)param_4;
    }
  }
  else {
    iVar8 = 0;
    local_28 = 0;
LAB_000628d0:
    iVar8 = decideRunByRandomRate(iVar8);
    if (iVar8 != 0) goto LAB_000628d8;
    local_2c = local_28 | uVar7 & 0xff;
    if ((local_2c != 0) && (iVar8 = getEnemyType(param_4), iVar8 != 3)) {
      iVar8 = (int)*(short *)(param_4 + 0x90) - (int)*(short *)(param_1 + 0x90);
      psVar14 = (short *)(param_1 + 0x78);
      if (iVar8 < 1) {
        iVar8 = (int)*psVar14;
      }
      else if (iVar8 < 4) {
        iVar8 = *psVar14 + -10;
      }
      else if (iVar8 < 7) {
        iVar8 = *psVar14 + -0x1e;
      }
      else if (iVar8 < 0xb) {
        iVar8 = *psVar14 + -0x32;
      }
      else {
        iVar8 = *psVar14 + -0x5a;
      }
      if (iVar8 < 0x60) {
        if (iVar8 < 5) {
          iVar8 = 5;
        }
      }
      else {
        iVar8 = 0x5f;
      }
      iVar8 = decideRunByRandomRate(iVar8);
      if (iVar8 != 0) goto LAB_00062986;
      uVar3 = *(ushort *)(param_4 + 0x92);
      param_4 = param_4 + 0x94;
      sVar4 = *(short *)param_4;
      uVar9 = 2;
      goto LAB_0006297a;
    }
  }
  local_40 = *(int *)(param_1 + 0x34);
  local_38 = (int)*(short *)(param_4 + 0x70);
  iVar13 = *(int *)(param_1 + 0x38);
  iVar8 = checkActivatedSkillBuff(param_1,0x2f);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (uVar7 != 0) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x2f) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x2f);
    }
    iVar8 = getSkillDetailDataValue(0x2f,iVar8);
    iVar10 = __divsi3(iVar13 * iVar8,100);
    iVar13 = iVar13 + iVar10;
    iVar8 = __divsi3(local_40 * iVar8,100);
    local_40 = local_40 + iVar8;
  }
  iVar8 = checkActivatedSkillBuff(param_1,0x31);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (uVar7 != 0) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x31) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x31);
    }
    iVar8 = getSkillDetailDataValue(0x31,iVar8);
    iVar10 = __divsi3(iVar13 * iVar8,100);
    iVar13 = iVar13 + iVar10;
    iVar8 = __divsi3(local_40 * iVar8,100);
    local_40 = local_40 + iVar8;
  }
  iVar8 = checkActivatedSkillBuff(param_1,0x35);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (uVar7 != 0) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x35) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x35);
    }
    iVar8 = getSkillDetailDataValue(0x35,iVar8);
    iVar10 = __divsi3(iVar13 * iVar8,100);
    iVar13 = iVar13 + iVar10;
    iVar8 = __divsi3(local_40 * iVar8,100);
    local_40 = local_40 + iVar8;
  }
  iVar8 = getUnitAffectedBuffIndex(0x37);
  if (*(char *)(param_1 + iVar8 * 0xc + 0x1a8) != '\0') {
    iVar8 = 1;
    if (bVar18) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x37) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x37);
    }
    iVar8 = getSkillDetailDataValue(0x37,iVar8);
    iVar10 = __divsi3(iVar13 * iVar8,0xffffff9c);
    iVar13 = iVar13 + iVar10;
    iVar8 = __divsi3(local_40 * iVar8,0xffffff9c);
    local_40 = local_40 + iVar8;
  }
  if (((uVar7 != 0) &&
      (iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x51) +
               (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x51), 0 < iVar8)) &&
     (iVar10 = __divsi3(*(int *)(param_1 + 0x20) * 0x28,100), *(int *)(param_1 + 0x1c) < iVar10)) {
    iVar8 = getSkillDetailDataValue(0x51,iVar8);
    iVar10 = __divsi3(iVar13 * iVar8,100);
    iVar13 = iVar13 + iVar10;
    iVar8 = __divsi3(local_40 * iVar8,100);
    local_40 = local_40 + iVar8;
  }
  iVar8 = checkActivatedSkillBuff(param_4,0x30);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (bVar18) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x30) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x30);
    }
    iVar8 = getSkillDetailDataValue(0x30,iVar8);
    iVar8 = __divsi3(local_38 * iVar8,100);
    local_38 = local_38 + iVar8;
  }
  iVar8 = checkActivatedSkillBuff(param_4,0x32);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (bVar18) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x32) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x32);
    }
    iVar8 = getSkillDetailDataValue(0x32,iVar8);
    iVar8 = __divsi3(local_38 * iVar8,100);
    local_38 = local_38 + iVar8;
  }
  iVar8 = getUnitAffectedBuffIndex(0x38);
  if (param_4[iVar8 * 0xc + 0x1a8] != 0) {
    iVar8 = 1;
    if (uVar7 != 0) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x38) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x38);
    }
    iVar8 = getSkillDetailDataValue(0x38,iVar8);
    iVar8 = __divsi3(local_38 * iVar8,0xffffff9c);
    local_38 = local_38 + iVar8;
  }
  iVar8 = getUnitAffectedBuffIndex(0x3c);
  if ((param_4[iVar8 * 0xc + 0x1a8] != 0) && (iVar8 = getBladeSkill(4), 0 < iVar8)) {
    iVar8 = __divsi3(local_38 * iVar8,0xffffff9c);
    local_38 = local_38 + iVar8;
  }
  if (bVar18) {
    iVar8 = isHeroUnit(param_4);
    local_3c = 1;
    if (((iVar8 == 0) ||
        (local_3c = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x52) +
                    (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x52), 0 < local_3c)) &&
       (iVar8 = __divsi3(*(int *)(param_4 + 0x20) * 0x28,100), *(int *)(param_4 + 0x1c) <= iVar8)) {
      iVar8 = getSkillDetailDataValue(0x52,local_3c);
      iVar8 = __divsi3(local_38 * iVar8,100);
      local_38 = local_38 + iVar8;
    }
  }
  iVar8 = checkActivatedSkillBuff(param_1,0x2d);
  if (iVar8 == 0) {
LAB_00062d28:
    local_3c = iVar13 + local_40 >> 1;
  }
  else {
    iVar8 = 1;
    if (uVar7 != 0) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00062d20) + 0x2d) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00062d24) + 0x2d);
    }
    getSkillDetailDataValue(0x2d,iVar8);
    iVar8 = decideRunByRandomRate();
    local_3c = iVar13;
    if (iVar8 == 0) goto LAB_00062d28;
  }
  iVar8 = getSkillDetailDataValue(param_2,param_3);
  local_40 = __divsi3(local_3c * iVar8,100);
  if (uVar7 != 0) {
    iVar13 = (int)sVar2;
    iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00063074) + 0x53) +
            (int)*(char *)(*(int *)(iVar17 + DAT_00063078) + 0x53);
    if ((0 < iVar8) &&
       (iVar10 = __divsi3(*(int *)(param_1 + 0x20) * 0x28,100), *(int *)(param_1 + 0x1c) < iVar10))
    {
      iVar8 = getSkillDetailDataValue(0x53,iVar8);
      iVar8 = __divsi3(iVar13 * iVar8,100);
      iVar13 = iVar13 + iVar8;
    }
    iVar8 = __divsi3(local_40 * iVar13,500);
    local_40 = local_40 + iVar8;
  }
  __divsi3(local_40,0x14);
  iVar8 = getfluctuantNumber();
  iVar13 = 1;
  if ((param_4[0x6c] == 0) && (iVar13 = (local_40 + iVar8) - local_38, iVar13 < 1)) {
    iVar13 = 1;
  }
  if (**(char **)(iVar17 + DAT_0006307c) == '\0') {
    uVar15 = *(undefined4 *)(param_1 + 0x50);
    uVar9 = *(undefined4 *)(param_1 + 0x48);
    uVar11 = *(undefined4 *)(param_1 + 0x44);
    sVar2 = *(short *)(param_4 + 0x66);
    sVar4 = *(short *)(param_4 + 100);
    sVar5 = *(short *)(param_4 + 0x68);
    sVar6 = *(short *)(param_4 + 0x6a);
    uVar12 = *(undefined4 *)(param_1 + 0x4c);
  }
  else {
    uVar15 = *(undefined4 *)(param_1 + 0x60);
    uVar9 = *(undefined4 *)(param_1 + 0x58);
    uVar11 = *(undefined4 *)(param_1 + 0x54);
    sVar2 = *(short *)(param_4 + 0x66);
    sVar4 = *(short *)(param_4 + 100);
    sVar5 = *(short *)(param_4 + 0x68);
    sVar6 = *(short *)(param_4 + 0x6a);
    uVar12 = *(undefined4 *)(param_1 + 0x5c);
  }
  iVar8 = elementDamage(uVar9,uVar11,uVar12,uVar15,(int)sVar2,(int)sVar4,(int)sVar5,(int)sVar6);
  iVar13 = iVar13 + iVar8;
  iVar8 = checkActivatedSkillBuff(param_4,0x34);
  if (iVar8 != 0) {
    iVar8 = 1;
    if (bVar18) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00063074) + 0x34) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00063078) + 0x34);
    }
    getSkillDetailDataValue(0x34,iVar8);
    iVar8 = decideRunByRandomRate();
    if (iVar8 != 0) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) - iVar13;
      setDamagePrint(uVar7 != 0,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),
                     iVar13);
      if ((*(int *)(param_1 + 0x1c) < 1) && (*(char *)(param_1 + 0x96) != '\x04')) {
        if (uVar7 != 0) {
          if (**(short **)(iVar17 + DAT_00063080) != 1) {
            setGameStatusGamePlaying(5);
          }
        }
        else {
          iVar8 = isBoss(param_1);
          if (iVar8 == 0) {
            getRewardFromTarget(param_1);
            putEvent(*(undefined4 *)(iVar17 + DAT_00063084),2,0xb,7,(int)*(short *)(param_1 + 2));
          }
        }
        setUnitStatus(param_1,4);
      }
      sVar2 = *(short *)(param_4 + 0x94);
      sVar4 = *(short *)(param_4 + 0x92);
      bVar1 = param_4[0x97];
      uVar9 = getEffectTotalFrame(0xb0);
      createEffectObject((int)sVar4,(int)sVar2,1,(int)(char)bVar1,0xb0,uVar9);
      FUN_0006319c();
      return;
    }
  }
  iVar8 = checkActivatedSkillBuff(param_4,0x36);
  if ((iVar8 == 0) || (*(int *)(param_4 + 0x24) < 1)) {
LAB_00062f9e:
    *(int *)(param_4 + 0x1c) = *(int *)(param_4 + 0x1c) - iVar13;
    if (uVar7 != 0) {
      iVar8 = **(char **)(iVar17 + DAT_00063088) * 4;
      if (*(int *)(iVar8 + *(int *)(iVar17 + DAT_0006308c)) < iVar13) {
        *(int *)(iVar8 + *(int *)(iVar17 + DAT_0006308c)) = iVar13;
      }
      goto LAB_00062fca;
    }
LAB_00062fd8:
    if (local_28 != 0) {
      sVar2 = *(short *)(param_4 + 0x92);
      sVar4 = *(short *)(param_4 + 0x94);
      goto LAB_00062fee;
    }
    sVar2 = *(short *)(param_4 + 0x92);
    sVar4 = *(short *)(param_4 + 0x94);
    uVar9 = 1;
  }
  else {
    iVar8 = 1;
    if (bVar18) {
      iVar8 = (int)*(char *)(*(int *)(iVar17 + DAT_00063074) + 0x36) +
              (int)*(char *)(*(int *)(iVar17 + DAT_00063078) + 0x36);
    }
    getSkillDetailDataValue(0x36,iVar8);
    local_38 = decideRunByRandomRate();
    if (local_38 == 0) goto LAB_00062f9e;
    if (iVar13 < *(int *)(param_4 + 0x24)) {
      *(int *)(param_4 + 0x24) = *(int *)(param_4 + 0x24) - iVar13;
    }
    else {
      param_4[0x24] = 0;
      param_4[0x25] = 0;
      param_4[0x26] = 0;
      param_4[0x27] = 0;
      local_38 = 0;
    }
    sVar2 = *(short *)(param_4 + 0x92);
    sVar4 = *(short *)(param_4 + 0x94);
    bVar1 = param_4[0x97];
    uVar9 = getEffectTotalFrame(0xb2);
    createEffectObject((int)sVar2,(int)sVar4,1,(int)(char)bVar1,0xb2,uVar9);
    if (local_38 == 0) goto LAB_00062f9e;
    if (uVar7 == 0) goto LAB_00062fd8;
LAB_00062fca:
    sVar2 = *(short *)(param_4 + 0x92);
    sVar4 = *(short *)(param_4 + 0x94);
LAB_00062fee:
    uVar9 = 0;
  }
  setDamagePrint(uVar9,(int)sVar2,(int)sVar4,iVar13);
  if (*(int *)(param_4 + 0x1c) < 1) {
    *(undefined2 *)(param_1 + 0xa0) = 0;
    if (local_2c == 0) {
      iVar8 = isHeroUnit(param_4);
      if ((iVar8 != 0) && (**(short **)(iVar17 + DAT_00063080) != 1)) {
        setGameStatusGamePlaying(5);
      }
      uVar9 = 4;
LAB_00063128:
      setUnitStatus(param_4,uVar9);
      FUN_0006319c();
      return;
    }
    if (param_4[0x96] != 4) {
      iVar8 = isBoss(param_4);
      if (iVar8 == 0) {
        getRewardFromTarget(param_4);
        putEvent(*(undefined4 *)(iVar17 + DAT_00063084),2,0xb,7,(int)*(short *)(param_4 + 2));
      }
      setUnitStatus(param_4,4);
    }
  }
  else {
    param_4[0xb8] = 6;
    param_4[0xb9] = 0;
    *(short *)(param_4 + 0xbe) = (short)*(char *)(param_1 + 0x11);
    if (local_2c == 0) {
      if (param_4[0x96] == 0xb) {
        return;
      }
      uVar9 = 5;
      goto LAB_00063128;
    }
    iVar8 = isBoss(param_4);
    if (iVar8 == 0) {
      iVar8 = getEnemyType(param_4);
      if (iVar8 == 0) {
        setUnitStatus(param_4,5);
      }
      if (((*(short *)(**(short **)(iVar17 + DAT_000631a0) * 0x24 + *(int *)(iVar17 + DAT_000631a4))
            == 6) && (iVar8 = getEnemyType(param_4), iVar8 == 4)) &&
         (iVar8 = searchAndSetEnemyTarget(param_4,1,**(undefined4 **)(iVar17 + DAT_000631a8)),
         iVar8 != 0)) {
        setUnitStatus(param_4,3);
      }
    }
    iVar8 = (int)*(short *)(*(int *)(iVar17 + DAT_000631ac) + param_2 * 0x1a + 10);
    if (-1 < iVar8) {
      play(iVar8,0);
    }
  }
  if (uVar7 == 0) {
    return;
  }
  pbVar16 = *(byte **)(iVar17 + DAT_000631b0);
  if ((char)*pbVar16 < 0) {
    if (param_4[0x96] == 4) goto LAB_00063176;
  }
  else if ((*(char *)(*(int *)(iVar17 + DAT_000631b4) + (char)*pbVar16 * 0x1e0 + 0x96) != '\x04') &&
          (iVar8 = getEnemyType(), iVar8 == 1)) goto LAB_00063176;
  *pbVar16 = *param_4;
LAB_00063176:
  if (*pbVar16 < 0x80) {
    **(undefined1 **)(iVar17 + DAT_000631b8) = 0x14;
    FUN_0006319c();
    return;
  }
  return;
}

