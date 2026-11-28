// setSkillBuff @ 00067b18

ulonglong setSkillBuff(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  cVar2 = *(char *)(*(int *)(DAT_00067bb8 + 0x67b24) + param_2 * 0x1a);
  cVar1 = *(char *)(*(int *)(DAT_00067bb8 + 0x67b24) + param_2 * 0x1a + 4);
  iVar3 = getUnitUseBuffIndex((int)cVar1,param_2);
  if ((cVar2 != '\x01') && (cVar1 != '\0')) {
    iVar4 = isHeroUnit(param_1);
    iVar6 = 1;
    if (iVar4 != 0) {
      iVar6 = (int)*(char *)(*(int *)(DAT_00067bbc + 0x67b58) + param_2) +
              (int)*(char *)(*(int *)(DAT_00067bc0 + 0x67b60) + param_2);
    }
    uVar5 = getActiveSkillDetailDataTotalCounter(param_2,iVar6);
    if (cVar1 == '\x02') {
      iVar3 = param_1 + iVar3 * 0xc;
      *(undefined1 *)(iVar3 + 0xdc) = 1;
      *(undefined4 *)(iVar3 + 0xe0) = 0xffffffff;
      *(undefined4 *)(iVar3 + 0xe4) = uVar5;
    }
    else if (cVar1 == '\x03') {
      setSkillAllAffectedBuff(param_1,param_2);
    }
    else if (cVar1 == '\x01') {
      iVar3 = param_1 + iVar3 * 0xc;
      *(undefined1 *)(iVar3 + 0x160) = 1;
      *(undefined4 *)(iVar3 + 0x164) = 0xffffffff;
      *(undefined4 *)(iVar3 + 0x168) = uVar5;
    }
  }
  return (ulonglong)CONCAT14(cVar2,param_1);
}

