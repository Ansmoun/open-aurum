// useSkill @ 00067674

undefined4 useSkill(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = DAT_00067710 + 0x67686;
  uVar4 = 0;
  if ((param_1[0x96] != '\v') &&
     (*(short *)(*(int *)(iVar3 + DAT_00067714) + param_2 * 0x1a + 4) != 1)) {
    iVar1 = isHeroUnit();
    if (iVar1 != 0) {
      iVar1 = getActiveSkillRequireMp
                        (param_2,(int)*(char *)(*(int *)(iVar3 + DAT_00067718) + param_2) +
                                 (int)*(char *)(*(int *)(iVar3 + DAT_0006771c) + param_2));
      if (*(int *)(param_1 + 0x24) < iVar1) {
        return 0;
      }
      iVar1 = *(int *)(param_1 + 0x24) - iVar1;
      *(int *)(param_1 + 0x24) = iVar1;
      if (iVar1 < 0) {
        *(undefined4 *)(param_1 + 0x24) = 0;
      }
    }
    param_1[0x98] = (char)param_2;
    **(undefined1 **)(iVar3 + DAT_00067720) = *param_1;
    iVar1 = isHeroUnit(param_1);
    uVar4 = 0;
    if (iVar1 != 0) {
      pcVar2 = *(char **)(iVar3 + DAT_00067724);
      iVar1 = (int)*pcVar2;
      if (iVar1 != 8) {
        iVar1 = 8;
        *pcVar2 = '\b';
        pcVar2 = *(char **)(iVar3 + DAT_00067728);
        *pcVar2 = '\b';
      }
      setUnitStatus(param_1,0xb,pcVar2,iVar1,param_4);
      makeSkillEffect(param_1);
      uVar4 = 1;
    }
  }
  return uVar4;
}

