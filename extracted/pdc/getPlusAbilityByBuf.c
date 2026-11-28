// getPlusAbilityByBuf @ 00068018

undefined4 getPlusAbilityByBuf(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = isHeroUnit();
  iVar3 = 1;
  if ((iVar1 != 0) &&
     (iVar3 = (int)*(char *)(*(int *)(DAT_00068094 + 0x68030) + param_2) +
              (int)*(char *)(*(int *)(DAT_00068098 + 0x68038) + param_2), iVar3 < 1)) {
    return 0;
  }
  if (param_2 == 0x35) {
LAB_00068060:
    iVar1 = checkActivatedSkillBuff(param_1,param_2);
    if (iVar1 == 0) {
      return 0;
    }
LAB_00068084:
    uVar2 = getSkillDetailDataValue(param_2,iVar3);
  }
  else {
    if (param_2 < 0x36) {
      if ((param_2 == 0x2c) || ((0x2b < param_2 && (param_2 - 0x2fU < 4)))) goto LAB_00068060;
    }
    else if (param_2 - 0x51U < 3) {
      iVar1 = __divsi3(*(int *)(param_1 + 0x20) * 0x28,100);
      if (iVar1 < *(int *)(param_1 + 0x1c)) {
        return 0;
      }
      goto LAB_00068084;
    }
    uVar2 = 0;
  }
  return uVar2;
}

