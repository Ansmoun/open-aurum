// normalHitUnit @ 00061634

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006225e) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061cfa) */
/* WARNING: Removing unreachable block (ram,0x0006225e) */
/* WARNING: Removing unreachable block (ram,0x00061cfa) */
/* WARNING: Removing unreachable block (ram,0x000621f6) */
/* WARNING: Removing unreachable block (ram,0x000620c6) */
/* WARNING: Removing unreachable block (ram,0x000620d2) */
/* WARNING: Removing unreachable block (ram,0x00061f26) */
/* WARNING: Removing unreachable block (ram,0x00061f68) */
/* WARNING: Removing unreachable block (ram,0x00061f8e) */
/* WARNING: Removing unreachable block (ram,0x00061f2e) */
/* WARNING: Removing unreachable block (ram,0x00061f54) */
/* WARNING: Removing unreachable block (ram,0x00061fa4) */
/* WARNING: Removing unreachable block (ram,0x00061faa) */
/* WARNING: Removing unreachable block (ram,0x00061fbe) */
/* WARNING: Removing unreachable block (ram,0x00061fc6) */
/* WARNING: Removing unreachable block (ram,0x00061fd4) */
/* WARNING: Removing unreachable block (ram,0x00061fd2) */
/* WARNING: Removing unreachable block (ram,0x00061fc4) */
/* WARNING: Removing unreachable block (ram,0x00061fbc) */
/* WARNING: Removing unreachable block (ram,0x00062502) */
/* WARNING: Removing unreachable block (ram,0x0006250e) */
/* WARNING: Removing unreachable block (ram,0x00061fe4) */
/* WARNING: Removing unreachable block (ram,0x00061fec) */
/* WARNING: Removing unreachable block (ram,0x00061ff6) */
/* WARNING: Removing unreachable block (ram,0x00061fea) */
/* WARNING: Removing unreachable block (ram,0x00061ffc) */
/* WARNING: Removing unreachable block (ram,0x00062008) */
/* WARNING: Removing unreachable block (ram,0x00062014) */
/* WARNING: Removing unreachable block (ram,0x00062016) */
/* WARNING: Removing unreachable block (ram,0x0006202a) */
/* WARNING: Removing unreachable block (ram,0x00062036) */
/* WARNING: Removing unreachable block (ram,0x00062042) */
/* WARNING: Removing unreachable block (ram,0x00062044) */
/* WARNING: Removing unreachable block (ram,0x00061e40) */
/* WARNING: Removing unreachable block (ram,0x00061e74) */
/* WARNING: Removing unreachable block (ram,0x000621c8) */
/* WARNING: Removing unreachable block (ram,0x000621de) */
/* WARNING: Removing unreachable block (ram,0x0006221a) */
/* WARNING: Removing unreachable block (ram,0x0006224e) */
/* WARNING: Removing unreachable block (ram,0x00062254) */
/* WARNING: Removing unreachable block (ram,0x0006225a) */
/* WARNING: Removing unreachable block (ram,0x00062266) */
/* WARNING: Removing unreachable block (ram,0x00062276) */
/* WARNING: Removing unreachable block (ram,0x00062292) */
/* WARNING: Removing unreachable block (ram,0x00062286) */
/* WARNING: Removing unreachable block (ram,0x000622a0) */
/* WARNING: Removing unreachable block (ram,0x00062418) */
/* WARNING: Removing unreachable block (ram,0x00062422) */
/* WARNING: Removing unreachable block (ram,0x00062438) */
/* WARNING: Removing unreachable block (ram,0x00062430) */
/* WARNING: Removing unreachable block (ram,0x00062436) */
/* WARNING: Removing unreachable block (ram,0x0006243c) */
/* WARNING: Removing unreachable block (ram,0x00062440) */
/* WARNING: Removing unreachable block (ram,0x00062446) */
/* WARNING: Removing unreachable block (ram,0x00062474) */
/* WARNING: Removing unreachable block (ram,0x00062490) */
/* WARNING: Removing unreachable block (ram,0x000624aa) */
/* WARNING: Removing unreachable block (ram,0x00062480) */
/* WARNING: Removing unreachable block (ram,0x000624b2) */
/* WARNING: Removing unreachable block (ram,0x0006248e) */
/* WARNING: Removing unreachable block (ram,0x000624b6) */
/* WARNING: Removing unreachable block (ram,0x000624be) */
/* WARNING: Recovered jumptable eliminated as dead code */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 normalHitUnit(undefined2 *param_1,short *param_2)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  undefined4 uVar10;
  undefined4 extraout_r1;
  undefined4 uVar11;
  undefined4 uVar12;
  ushort *puVar13;
  short *psVar14;
  char *pcVar15;
  uint extraout_r3;
  undefined4 uVar16;
  short *psVar17;
  short *psVar18;
  int iVar19;
  bool bVar20;
  undefined8 uVar21;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  int iStack_24;
  uint local_20;
  
  iVar19 = iRam0006181c + 0x61644;
  if ((short)param_1[1] < 0) {
    FUN_000624c6();
  }
  if (param_2[1] < 0) {
    FUN_000624c6();
  }
  if (param_2[0x53] == 2) {
    FUN_000624c6();
  }
  if ((char)param_2[0x4b] == '\x04') {
    FUN_000624c6();
  }
  iVar4 = isHeroUnit(param_1);
  bVar20 = iVar4 == 0;
  if ((bVar20) && (local_20 = 1, param_1[0x53] == 0)) {
LAB_000616b6:
    if (0 < **(int **)(iVar19 + iRam00061820)) {
      puVar13 = (ushort *)(param_2 + 0x49);
      param_2 = param_2 + 0x4a;
      FUN_000624de(0,(int)((*puVar13 - 0xf) * 0x10000) >> 0x10,(int)*param_2);
    }
    iVar5 = 0;
    iVar7 = (int)*(short *)(*(int *)(iVar19 + iRam00061824) + 0x1a8);
    if ((-1 < iVar7) && (*(char *)(iVar7 * 9 + *(int *)(iVar19 + iRam00061828)) == '\t')) {
      iVar5 = (int)param_2[0x40];
    }
  }
  else {
    if (iVar4 == 0) {
      local_20 = 0;
      goto LAB_000616b6;
    }
    iVar5 = (int)param_2[0x40];
    local_20 = 0;
  }
  iVar5 = decideRunByRandomRate(iVar5);
  if (iVar5 != 0) {
    FUN_000624cc();
  }
  iVar5 = checkActivatedSkillBuff(param_2,0x33);
  psVar17 = param_2;
  if (iVar5 != 0) {
    iVar5 = 1;
    if (bVar20) {
      iVar5 = (int)*(char *)(*(int *)(iVar19 + iRam0006182c) + 0x33) +
              (int)*(char *)(*(int *)(iVar19 + iRam00061830) + 0x33);
    }
    getSkillDetailDataValue(0x33,iVar5);
    iVar5 = decideRunByRandomRate();
    if (iVar5 != 0) {
      psVar17 = (short *)((int)param_2 + 0x97);
      cVar1 = *(char *)psVar17;
      param_1 = (undefined2 *)(int)param_2[0x49];
      iVar19 = (int)param_2[0x4a];
      uVar21 = getEffectTotalFrame(0xaf);
      FUN_00062122((int)uVar21,(int)((ulonglong)uVar21 >> 0x20),0xaf,(int)cVar1);
    }
  }
  psVar18 = psVar17;
  if (iVar4 == 0) {
    iVar5 = decideRunByRandomRate((int)(short)param_1[0x3c]);
    if (iVar5 == 0) {
      psVar18 = psVar17 + 0x4a;
      setDamagePrint(4,(int)(((ushort)psVar17[0x49] - 0xf) * 0x10000) >> 0x10,(int)*psVar18,
                     0xffffffff);
      FUN_000624c6();
      func_0xffcce822(psVar17[0x4b],extraout_r1,psVar17[0x4b]);
      func_0xfff6e826();
      func_0xffc8e82a();
      func_0xfff9a82e();
    }
    if (local_20 != 0) goto LAB_0006183a;
  }
  else {
    iVar5 = getEnemyType(psVar17);
    if (iVar5 != 3) {
      iVar5 = (int)psVar17[0x48] - (int)(short)param_1[0x48];
      psVar14 = param_1 + 0x3c;
      if (iVar5 < 1) {
        iVar5 = (int)*psVar14;
      }
      else if (iVar5 < 4) {
        iVar5 = *psVar14 + -10;
      }
      else if (iVar5 < 7) {
        iVar5 = *psVar14 + -0x1e;
      }
      else if (iVar5 < 0xb) {
        iVar5 = *psVar14 + -0x32;
      }
      else {
        iVar5 = *psVar14 + -0x5a;
      }
      if (iVar5 < 0x60) {
        if (iVar5 < 10) {
          iVar5 = 10;
        }
      }
      else {
        iVar5 = 0x5f;
      }
      iVar5 = decideRunByRandomRate(iVar5);
      if (iVar5 == 0) {
        uVar6 = FUN_0006180c(2,(int)(((ushort)psVar17[0x49] - 0xf) * 0x10000) >> 0x10,
                             (int)psVar17[0x4a]);
        return uVar6;
      }
LAB_0006183a:
      iVar5 = canBossDamage(psVar18);
      if (iVar5 == 0) {
        FUN_000624cc();
      }
    }
  }
  iStack_38 = *(int *)(param_1 + 0x20);
  iStack_40 = *(int *)(param_1 + 0x1a);
  iStack_48 = *(int *)(param_1 + 0x1e);
  iStack_3c = (int)psVar18[0x38];
  iVar5 = *(int *)(param_1 + 0x1c);
  iVar7 = checkActivatedSkillBuff(param_1,0x2f);
  if (iVar7 != 0) {
    iVar7 = 1;
    if (iVar4 != 0) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x2f) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x2f);
    }
    iVar7 = getSkillDetailDataValue(0x2f,iVar7);
    iVar8 = __divsi3(iStack_38 * iVar7,100);
    iStack_38 = iStack_38 + iVar8;
    iVar8 = __divsi3(iStack_48 * iVar7,100);
    iStack_48 = iStack_48 + iVar8;
    iVar8 = __divsi3(iVar5 * iVar7,100);
    iVar5 = iVar5 + iVar8;
    iVar7 = __divsi3(iStack_40 * iVar7,100);
    iStack_40 = iStack_40 + iVar7;
  }
  iVar7 = checkActivatedSkillBuff(param_1,0x31);
  if (iVar7 != 0) {
    iVar7 = 1;
    if (iVar4 != 0) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x31) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x31);
    }
    iVar7 = getSkillDetailDataValue(0x31,iVar7);
    iVar8 = __divsi3(iStack_38 * iVar7,100);
    iStack_38 = iStack_38 + iVar8;
    iVar8 = __divsi3(iStack_48 * iVar7,100);
    iStack_48 = iStack_48 + iVar8;
    iVar8 = __divsi3(iVar5 * iVar7,100);
    iVar5 = iVar5 + iVar8;
    iVar7 = __divsi3(iStack_40 * iVar7,100);
    iStack_40 = iStack_40 + iVar7;
  }
  iVar7 = checkActivatedSkillBuff(param_1,0x35);
  if (iVar7 != 0) {
    iVar7 = 1;
    if (iVar4 != 0) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x35) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x35);
    }
    iVar7 = getSkillDetailDataValue(0x35,iVar7);
    iVar8 = __divsi3(iStack_38 * iVar7,100);
    iStack_38 = iStack_38 + iVar8;
    iVar8 = __divsi3(iStack_48 * iVar7,100);
    iStack_48 = iStack_48 + iVar8;
    iVar8 = __divsi3(iVar5 * iVar7,100);
    iVar5 = iVar5 + iVar8;
    iVar7 = __divsi3(iStack_40 * iVar7,100);
    iStack_40 = iStack_40 + iVar7;
  }
  iVar7 = getUnitAffectedBuffIndex(0x37);
  if (*(char *)(param_1 + iVar7 * 6 + 0xd4) != '\0') {
    iVar7 = 1;
    if (bVar20) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x37) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x37);
    }
    iVar7 = getSkillDetailDataValue(0x37,iVar7);
    iVar8 = __divsi3(iStack_38 * iVar7,0xffffff9c);
    iStack_38 = iStack_38 + iVar8;
    iVar8 = __divsi3(iStack_48 * iVar7,0xffffff9c);
    iStack_48 = iStack_48 + iVar8;
    iVar8 = __divsi3(iVar5 * iVar7,0xffffff9c);
    iVar5 = iVar5 + iVar8;
    iVar7 = __divsi3(iStack_40 * iVar7,0xffffff9c);
    iStack_40 = iStack_40 + iVar7;
  }
  if (((iVar4 != 0) &&
      (iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x51) +
               (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x51), 0 < iVar7)) &&
     (iVar8 = __divsi3(*(int *)(param_1 + 0x10) * 0x28,100), *(int *)(param_1 + 0xe) < iVar8)) {
    iVar7 = getSkillDetailDataValue(0x51,iVar7);
    iVar8 = __divsi3(iStack_38 * iVar7,100);
    iStack_38 = iStack_38 + iVar8;
    iVar8 = __divsi3(iStack_48 * iVar7,100);
    iStack_48 = iStack_48 + iVar8;
    iVar8 = __divsi3(iVar5 * iVar7,100);
    iVar5 = iVar5 + iVar8;
    iVar7 = __divsi3(iStack_40 * iVar7,100);
    iStack_40 = iStack_40 + iVar7;
  }
  iVar7 = checkActivatedSkillBuff(psVar18,0x30);
  if (iVar7 != 0) {
    iVar7 = 1;
    if (bVar20) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x30) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x30);
    }
    iVar7 = getSkillDetailDataValue(0x30,iVar7);
    iVar7 = __divsi3(iStack_3c * iVar7,100);
    iStack_3c = iStack_3c + iVar7;
  }
  iVar7 = checkActivatedSkillBuff(psVar18,0x32);
  if (iVar7 != 0) {
    iVar7 = 1;
    if (bVar20) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x32) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x32);
    }
    iVar7 = getSkillDetailDataValue(0x32,iVar7);
    iVar7 = __divsi3(iStack_3c * iVar7,100);
    iStack_3c = iStack_3c + iVar7;
  }
  iVar7 = getUnitAffectedBuffIndex(0x38);
  if ((char)psVar18[iVar7 * 6 + 0xd4] != '\0') {
    iVar7 = 1;
    if (iVar4 != 0) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061bec) + 0x38) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061bf0) + 0x38);
    }
    iVar7 = getSkillDetailDataValue(0x38,iVar7);
    iVar7 = __divsi3(iStack_3c * iVar7,0xffffff9c);
    iStack_3c = iStack_3c + iVar7;
  }
  iVar7 = getUnitAffectedBuffIndex(0x3c);
  if (((char)psVar18[iVar7 * 6 + 0xd4] != '\0') && (iVar7 = getBladeSkill(4), 0 < iVar7)) {
    iVar7 = __divsi3(iStack_3c * iVar7,0xffffff9c);
    iStack_3c = iStack_3c + iVar7;
  }
  pcVar15 = *(char **)(iVar19 + DAT_00061eb0);
  if (bVar20) {
    iVar7 = isHeroUnit(psVar18);
    iStack_44 = 1;
    if ((iVar7 != 0) &&
       (iStack_44 = (int)*(char *)(*(int *)(iVar19 + DAT_00061eb4) + 0x52) +
                    (int)*(char *)(*(int *)(iVar19 + DAT_00061eb8) + 0x52), iStack_44 < 1)) {
      FUN_000624e4();
    }
    iVar7 = __divsi3(*(int *)(psVar18 + 0x10) * 0x28,100);
    if (iVar7 < *(int *)(psVar18 + 0xe)) {
      FUN_000624e4();
    }
    iVar7 = getSkillDetailDataValue(0x52,iStack_44);
    iVar7 = __divsi3(iStack_3c * iVar7,100);
    iStack_3c = iStack_3c + iVar7;
    FUN_000624e4();
  }
  if (*pcVar15 != '\0') {
    iVar5 = iStack_38;
  }
  iVar7 = checkActivatedSkillBuff(param_1,0x2d);
  if (iVar7 == 0) {
LAB_00061ca2:
    if (*pcVar15 == '\0') {
      iVar5 = getRandom((iVar5 - iStack_40) + 1);
      iVar5 = iVar5 + iStack_40;
    }
    else {
      iVar5 = getRandom((iVar5 - iStack_48) + 1);
      iVar5 = iVar5 + iStack_48;
    }
  }
  else {
    iVar7 = 1;
    if (iVar4 != 0) {
      iVar7 = (int)*(char *)(*(int *)(iVar19 + DAT_00061eb4) + 0x2d) +
              (int)*(char *)(*(int *)(iVar19 + DAT_00061eb8) + 0x2d);
    }
    getSkillDetailDataValue(0x2d,iVar7);
    iVar7 = decideRunByRandomRate();
    if (iVar7 == 0) goto LAB_00061ca2;
  }
  if (iVar4 != 0) {
    uVar9 = (uint)**(char **)(iVar19 + DAT_00061ebc);
    if ((int)uVar9 < 0) {
      uVar9 = FUN_000624ee();
    }
    if (**(char **)(iVar19 + DAT_00061ec0) < '\0') {
      uVar9 = FUN_000624ee();
    }
    if (4 < uVar9) {
      uVar9 = FUN_000624ee();
    }
                    /* WARNING: Could not recover jumptable at 0x00061cfa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar6 = (*(code *)(&UNK_00061cfe + (uint)*(ushort *)(&UNK_00061cfe + uVar9 * 2) * 2))();
    return uVar6;
  }
  iStack_48 = 1;
  if (((char)psVar18[0x36] == '\0') && (iStack_48 = iVar5 - iStack_3c, iStack_48 < 1)) {
    iStack_48 = 1;
  }
  iVar4 = (int)(short)param_1[0x3e] >> 2;
  if (iVar4 < 2) {
    iVar4 = 2;
  }
  iVar5 = checkActivatedSkillBuff(param_1,0x2c);
  if (iVar5 != 0) {
    iVar5 = getSkillDetailDataValue(0x2c,1);
    iVar4 = iVar4 + iVar5;
  }
  getBladeSkill(0);
  uVar6 = 0;
  iStack_24 = decideRunByRandomRate(iVar4);
  if (iStack_24 != 0) {
    iVar4 = __divsi3(iStack_48 * (short)param_1[0x3f],100);
    iStack_48 = iStack_48 + iVar4;
    iStack_24 = 1;
  }
  if (*pcVar15 == '\0') {
    uVar12 = *(undefined4 *)(param_1 + 0x26);
    uVar10 = *(undefined4 *)(param_1 + 0x24);
    uVar11 = *(undefined4 *)(param_1 + 0x22);
    uVar16 = *(undefined4 *)(param_1 + 0x28);
  }
  else {
    uVar12 = *(undefined4 *)(param_1 + 0x2e);
    uVar10 = *(undefined4 *)(param_1 + 0x2c);
    uVar11 = *(undefined4 *)(param_1 + 0x2a);
    uVar16 = *(undefined4 *)(param_1 + 0x30);
  }
  iVar4 = elementDamage(uVar10,uVar11,uVar12,uVar16,(int)psVar18[0x33],(int)psVar18[0x32],
                        (int)psVar18[0x34],(int)psVar18[0x35]);
  iStack_48 = iStack_48 + iVar4;
  iVar4 = checkActivatedSkillBuff(psVar18,0x34);
  psVar17 = psVar18;
  if (iVar4 != 0) {
    getSkillDetailDataValue
              (0x34,(int)*(char *)(*(int *)(iVar19 + DAT_000622dc) + 0x34) +
                    (int)*(char *)(*(int *)(iVar19 + DAT_000622e0) + 0x34));
    iVar4 = decideRunByRandomRate();
    if (iVar4 != 0) {
      *(int *)(param_1 + 0xe) = *(int *)(param_1 + 0xe) - iStack_48;
      setDamagePrint(0,(int)(short)param_1[0x49],(int)(short)param_1[0x4a],iStack_48);
      if ((*(int *)(param_1 + 0xe) < 1) && (*(char *)(param_1 + 0x4b) != '\x04')) {
        iVar4 = isBoss(param_1);
        if (iVar4 == 0) {
          getRewardFromTarget(param_1);
          putEvent(*(undefined4 *)(iVar19 + DAT_000622e8),2,0xb,7,(int)(short)param_1[1]);
        }
        setUnitStatus(param_1,4);
      }
      psVar17 = (short *)((int)psVar18 + 0x97);
      iVar19 = (int)psVar18[0x4a];
      cVar1 = *(char *)psVar17;
      param_1 = (undefined2 *)(int)psVar18[0x49];
      uVar10 = getEffectTotalFrame(0xb0);
      createEffectObject(param_1,iVar19,1,(int)cVar1,0xb0,uVar10);
      FUN_00061814();
    }
  }
  iVar4 = checkActivatedSkillBuff(psVar17,0x36);
  if ((iVar4 == 0) || (*(int *)(psVar17 + 0x12) < 1)) {
LAB_000621ba:
    *(int *)(psVar17 + 0xe) = *(int *)(psVar17 + 0xe) - iStack_48;
  }
  else {
    getSkillDetailDataValue
              (0x36,(int)*(char *)(*(int *)(iVar19 + DAT_000622dc) + 0x36) +
                    (int)*(char *)(*(int *)(iVar19 + DAT_000622e0) + 0x36));
    iStack_3c = decideRunByRandomRate();
    if (iStack_3c == 0) goto LAB_000621ba;
    if (iStack_48 < *(int *)(psVar17 + 0x12)) {
      *(int *)(psVar17 + 0x12) = *(int *)(psVar17 + 0x12) - iStack_48;
    }
    else {
      psVar17[0x12] = 0;
      psVar17[0x13] = 0;
      iStack_3c = 0;
    }
    sVar2 = psVar17[0x49];
    sVar3 = psVar17[0x4a];
    cVar1 = *(char *)((int)psVar17 + 0x97);
    uVar10 = getEffectTotalFrame(0xb2);
    createEffectObject((int)sVar2,(int)sVar3,1,(int)cVar1,0xb2,uVar10);
    if (iStack_3c == 0) goto LAB_000621ba;
  }
  if (iStack_24 == 0) {
    if (psVar17[0x53] != 1) goto LAB_000622f4;
    setBladeSkillEffect(param_1,psVar17,iStack_48);
  }
  else if (local_20 == 0) {
LAB_000622f4:
    uVar6 = 1;
    sVar2 = psVar17[0x49];
    iVar4 = (int)psVar17[0x4a];
    goto LAB_00062302;
  }
  sVar2 = psVar17[0x49];
  iVar4 = (int)(((ushort)psVar17[0x4a] - 0xf) * 0x10000) >> 0x10;
LAB_00062302:
  setDamagePrint(uVar6,(int)sVar2,iVar4,iStack_48);
  if (((*(char *)(param_1 + 9) == '\n') && (iVar4 = isHeroUnit(psVar17), iVar4 != 0)) &&
     (*(int *)(psVar17 + 0xe) < 1)) {
    psVar17[0xe] = 1;
    psVar17[0xf] = 0;
  }
  if (*(int *)(psVar17 + 0xe) < 1) {
    param_1 = param_1 + 0x50;
    *param_1 = 0;
    if (local_20 != 0) {
      if ((char)psVar17[0x4b] == '\x04') {
        return 1;
      }
      iVar4 = isBoss(psVar17);
      if (iVar4 == 0) {
        getRewardFromTarget(psVar17);
        putEvent(*(undefined4 *)(iVar19 + DAT_00062538),2,0xb,7,(int)psVar17[1]);
      }
      setUnitStatus(psVar17,4);
      return 1;
    }
    iVar4 = isHeroUnit(psVar17);
    if ((iVar4 != 0) && (**(short **)(iVar19 + DAT_0006253c) != 1)) {
      setGameStatusGamePlaying(5);
    }
    setUnitStatus(psVar17,4);
    FUN_00061814();
    local_20 = extraout_r3;
  }
  psVar17[0x5c] = 6;
  psVar17[0x5f] = (short)*(char *)((int)param_1 + 0x11);
  if ((local_20 & 0xff) == 0) {
    if ((char)psVar17[0x4b] != '\v') {
      setUnitStatus(psVar17,5);
      uVar6 = FUN_000624c6();
      return uVar6;
    }
  }
  else {
    iVar4 = isBoss(psVar17);
    if (iVar4 == 0) {
      iVar4 = getEnemyType(psVar17);
      if (iVar4 == 0) {
        iVar4 = decideRunByRandomRate(0);
        if (iVar4 == 0) {
          setUnitStatus(psVar17,5);
        }
        else {
          setBaseWeaponEffect(psVar17,0x22);
        }
      }
      if (((*(short *)(**(short **)(iVar19 + DAT_0006253c) * 0x24 + *(int *)(iVar19 + DAT_00062540))
            == 6) && (iVar4 = getEnemyType(psVar17), iVar4 == 4)) &&
         (iVar19 = searchAndSetEnemyTarget(psVar17,1,**(undefined4 **)(iVar19 + _DAT_0006255c)),
         iVar19 != 0)) {
        setUnitStatus(psVar17,3);
      }
    }
  }
  return 1;
}

