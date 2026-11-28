// updateSkill @ 00067bc4

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00067c6c) */
/* WARNING: Removing unreachable block (ram,0x00067c6c) */

void updateSkill(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int extraout_r1;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar7 = *(int *)(param_1 + 4);
  iVar11 = *(int *)(param_1 + 0x28);
  iVar5 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(DAT_00067dc8 + 0x67bdc);
  iVar6 = *(int *)(DAT_00067dcc + 0x67bec) + iVar7 * 0x12;
  iVar8 = (int)*(short *)(iVar6 + 2);
  sVar2 = *(short *)(iVar6 + 4);
  iVar6 = getMovingSkillIndex(iVar7);
  createSkillEffect(param_1,iVar11);
  if (iVar6 < 0) {
    *(int *)(param_1 + 0x20) = (int)*(short *)(iVar5 + 0x92);
    *(int *)(param_1 + 0x24) = (int)*(short *)(iVar5 + 0x94);
  }
  else {
    iVar9 = *(int *)(DAT_00067dd0 + 0x67c3c);
    iVar3 = iVar9 + iVar6 * 5;
    iVar10 = (int)*(char *)(iVar3 + 1);
    if (iVar10 <= iVar11) {
      if ((iVar11 == iVar10) && (iVar3 = (int)*(char *)(iVar3 + 4), -1 < iVar3)) {
        play(iVar3,0);
      }
      iVar9 = iVar9 + iVar6 * 5;
      switch(*(undefined1 *)(iVar9 + 3)) {
      case 0:
        updateBaseMovingPos(param_1,(int)*(char *)(iVar9 + 2));
        break;
      case 1:
        updateStraightPauseMovingPos(param_1,iVar10);
        break;
      case 2:
        updateBoomerangPos(param_1);
        break;
      case 3:
        updateRighthandRotationMovingPos(param_1,iVar10);
        break;
      case 4:
        updateMeteorPos(param_1,iVar10);
        break;
      case 5:
        updateMovingToEnemyPos(param_1,iVar10);
        break;
      case 6:
        updateUnitMovingForward(param_1,iVar10);
        break;
      case 7:
        updateChaseEnemyPos(param_1,iVar10);
        break;
      case 8:
        updateRandomRotationMovingPos(param_1,iVar10);
        break;
      case 9:
        updateGolemCanonPos(param_1,iVar10);
        break;
      case 10:
        updateShurikenAttakPos(param_1,iVar10);
      }
    }
  }
  iVar9 = 0;
  iVar6 = param_1;
  do {
    if ((*(char *)(param_1 + 0x30) <= iVar9) || (*(int *)(iVar6 + 0x34) < 0)) {
      if ((iVar11 == *(int *)(param_1 + 0x2c)) &&
         (*(short *)(*(int *)(DAT_00067dd4 + 0x67d84) + iVar7 * 0x1a + 4) != 0)) {
        setSkillBuff(iVar5,iVar7);
      }
      if ((0 < iVar8) && (iVar8 <= iVar11)) {
        if (sVar2 < 1) {
          if (iVar11 != iVar8) {
            return;
          }
        }
        else {
          __aeabi_idivmod(iVar11 - iVar8);
          if (0 < extraout_r1) {
            return;
          }
        }
        attackEnemyUsingSkill(param_1);
      }
      return;
    }
    iVar3 = getEffectObjectUsingIndex();
    if (*(int *)(iVar3 + 8) < 0) {
      cVar1 = *(char *)(param_1 + 0x30);
      puVar4 = (undefined4 *)(param_1 + (iVar9 + 0xd) * 4);
      for (iVar3 = iVar9; iVar3 < cVar1; iVar3 = iVar3 + 1) {
        if (iVar3 == cVar1 + -1) {
          *(undefined4 *)(param_1 + (iVar3 + 0xc) * 4 + 4) = 0xffffffff;
          break;
        }
        *puVar4 = puVar4[1];
        puVar4 = puVar4 + 1;
      }
      *(char *)(param_1 + 0x30) = cVar1 + -1;
    }
    else {
      *(undefined4 *)(iVar3 + 0xc) = *(undefined4 *)(param_1 + 0x20);
      *(undefined4 *)(iVar3 + 0x10) = *(undefined4 *)(param_1 + 0x24);
      *(int *)(iVar3 + 0x1c) = (int)*(short *)(iVar5 + 0x92);
      *(int *)(iVar3 + 0x20) = (int)*(short *)(iVar5 + 0x94);
    }
    iVar9 = iVar9 + 1;
    iVar6 = iVar6 + 4;
  } while( true );
}

