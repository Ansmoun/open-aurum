// updateOurUnit @ 0006bacc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006bb3c) */
/* WARNING: Removing unreachable block (ram,0x0006bb3c) */

undefined8 updateOurUnit(char *param_1,undefined4 param_2)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int extraout_r1;
  undefined4 uVar4;
  char *pcVar5;
  int iVar6;
  short *psVar7;
  char *local_18;
  
  pcVar5 = (char *)**(undefined4 **)(DAT_0006bcf8 + 0x6bad6);
  updateUnitActionCount();
  sVar1 = *(short *)(param_1 + 0x1da);
  *(short *)(param_1 + 0x1da) = sVar1 + -1;
  local_18 = param_1;
  if ((short)(sVar1 + -1) < 1) {
    setDamagePrint(8,(int)*(short *)(param_1 + 0x92),
                   (int)((*(ushort *)(param_1 + 0x94) + 0x28) * 0x10000) >> 0x10,8);
    cVar2 = *param_1;
LAB_0006bcf2:
    deleteUnit(0,(int)cVar2);
    goto switchD_0006bb3c_default;
  }
  getBladeDataValue((int)**(char **)(DAT_0006bcfc + 0x6bb1c),2);
  setSummonBuff();
  param_1[0x83] = pcVar5[0x83];
  switch(param_1[0x96]) {
  case '\0':
    param_1[0xc9] = '\0';
    iVar6 = searchAndSetEnemyTarget(param_1,1,DAT_0006bd00);
    if (iVar6 == 0) {
      iVar6 = closeUnitBetweenP(param_1,pcVar5,DAT_0006bd04);
      if (iVar6 != 0) goto switchD_0006bb3c_default;
      local_18 = (char *)0x8;
      setNewTarget(param_1,1,(int)*pcVar5);
      uVar4 = 1;
    }
    else {
      uVar4 = 3;
    }
    break;
  case '\x01':
    if ((*(short *)(param_1 + 0xa0) != 1) ||
       (iVar6 = closeUnitBetweenP(param_1,pcVar5,DAT_0006bd04), iVar6 != 0)) goto LAB_0006bcb6;
    moveFieldUnitToTarget(param_1,1);
    uVar4 = 1;
    break;
  case '\x02':
    iVar6 = getMiniDirectionOld((int)param_1[0x97]);
    iVar6 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 +
                                       *(int *)(DAT_0006bd0c + 0x6bc5e)) +
                               (iVar6 + 8) * 0x42 + 0x388);
    if ((0 < iVar6) &&
       (__aeabi_idivmod((int)*(short *)(param_1 + 0xac),iVar6), extraout_r1 == iVar6 + -1)) {
      ACTION_ATTACK_commonAct(param_1);
    }
    goto switchD_0006bb3c_default;
  case '\x03':
    psVar7 = (short *)(param_1 + 0xa2);
    sVar1 = *psVar7;
    if (sVar1 == -1) {
      setUnitStatus(param_1,0);
      param_1[0xa0] = '\0';
      param_1[0xa1] = '\0';
      *psVar7 = sVar1;
      goto switchD_0006bb3c_default;
    }
    iVar6 = sVar1 * 0x1e0 + *(int *)(DAT_0006bd08 + 0x6bbde);
    if (*(char *)(iVar6 + 0x96) == '\x04') {
      setUnitStatus(param_1,0);
      param_1[0xa0] = '\0';
      param_1[0xa1] = '\0';
      *psVar7 = -1;
      goto switchD_0006bb3c_default;
    }
    iVar3 = closeUnitBetweenP(param_1,iVar6,*(undefined4 *)(param_1 + 0x14));
    if (iVar3 == 0) {
      uVar4 = 0;
      if (*(short *)(param_1 + 0xac) < 0x3c) {
        moveFieldUnitToTarget(param_1,1);
        goto switchD_0006bb3c_default;
      }
    }
    else {
      uVar4 = getTargetDirectionU(param_1,iVar6);
      setUnitDirection(param_1,uVar4);
      if (0 < *(short *)(param_1 + 0xae)) goto switchD_0006bb3c_default;
      uVar4 = 2;
    }
    break;
  case '\x04':
    if ((*(short *)(param_1 + 0xa6) != 0) || (*(short *)(param_1 + 0xac) < 6))
    goto switchD_0006bb3c_default;
    setDamagePrint(8,(int)*(short *)(param_1 + 0x92),
                   (int)((*(ushort *)(param_1 + 0x94) + 0x28) * 0x10000) >> 0x10,8);
    cVar2 = *param_1;
    goto LAB_0006bcf2;
  case '\x05':
    if (*(short *)(param_1 + 0xac) < 2) goto switchD_0006bb3c_default;
    param_1[0xc9] = param_1[0xca];
    *(undefined4 *)(param_1 + 0xcc) = *(undefined4 *)(param_1 + 0xd0);
LAB_0006bcb6:
    uVar4 = 0;
    break;
  default:
    goto switchD_0006bb3c_default;
  }
  setUnitStatus(param_1,uVar4);
switchD_0006bb3c_default:
  return CONCAT44(param_2,local_18);
}

