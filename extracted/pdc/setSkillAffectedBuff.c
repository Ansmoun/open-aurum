// setSkillAffectedBuff @ 00067838

void setSkillAffectedBuff(undefined4 param_1,int param_2,int param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  char cVar8;
  int local_24;
  
  iVar3 = getUnitAffectedBuffIndex(param_3);
  if (-1 < iVar3) {
    iVar4 = isHeroUnit(param_1);
    iVar6 = 1;
    if (iVar4 != 0) {
      iVar6 = (int)*(char *)(*(int *)(DAT_00067950 + 0x67860) + param_3) +
              (int)*(char *)(*(int *)(DAT_00067954 + 0x67868) + param_3);
    }
    uVar5 = getActiveSkillDetailDataTotalCounter(param_3,iVar6);
    iVar3 = param_2 + iVar3 * 0xc;
    *(undefined1 *)(iVar3 + 0x1a8) = 1;
    *(undefined4 *)(iVar3 + 0x1ac) = 0xffffffff;
    *(undefined4 *)(iVar3 + 0x1b0) = uVar5;
    if (param_3 == 0x37) {
      sVar1 = *(short *)(param_2 + 0x92);
      sVar2 = *(short *)(param_2 + 0x94);
      cVar8 = *(char *)(param_2 + 0x97);
      uVar5 = getEffectTotalFrame(0xb4);
      createEffectObject((int)sVar1,(int)sVar2,1,(int)cVar8,0xb4,uVar5);
      sVar1 = *(short *)(param_2 + 0x92);
      cVar8 = *(char *)(param_2 + 0x97);
      sVar2 = *(short *)(param_2 + 0x94);
      uVar5 = getEffectTotalFrame(0xb5);
      uVar7 = 0xb5;
    }
    else {
      if (param_3 != 0x38) {
        return;
      }
      sVar1 = *(short *)(param_2 + 0x92);
      sVar2 = *(short *)(param_2 + 0x94);
      cVar8 = *(char *)(param_2 + 0x97);
      uVar5 = getEffectTotalFrame(0xb4);
      createEffectObject((int)sVar1,(int)sVar2,1,(int)cVar8,0xb4,uVar5);
      sVar1 = *(short *)(param_2 + 0x92);
      cVar8 = *(char *)(param_2 + 0x97);
      sVar2 = *(short *)(param_2 + 0x94);
      uVar5 = getEffectTotalFrame(0xb6);
      uVar7 = 0xb6;
    }
    local_24 = (int)sVar1;
    createEffectObject(local_24,(int)sVar2,1,(int)cVar8,uVar7,uVar5);
  }
  return;
}

