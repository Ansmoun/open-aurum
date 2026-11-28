// callBossReadyAttackEffect @ 0006caa0

undefined8 callBossReadyAttackEffect(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  int iVar6;
  int local_18;
  int local_14;
  
  iVar3 = getBossDataValue(param_1,**(int **)(DAT_0006cb30 + 0x6caac) * 3 + 7);
  local_18 = param_1;
  local_14 = param_2;
  if (*(short *)(param_1 + 2) == 0x72) {
    if (iVar3 == 0x23) {
      if (param_2 != 1) goto LAB_0006cb2e;
      iVar3 = (int)*(short *)(param_1 + 0x92);
      sVar1 = *(short *)(param_1 + 0x94);
      cVar5 = *(char *)(param_1 + 0x97);
      local_14 = getEffectTotalFrame(0x14);
      iVar6 = sVar1 + 0x3c;
      local_18 = 0x14;
      uVar4 = 0;
    }
    else {
      if ((iVar3 != 0x24) || ((param_2 != 5 && (param_2 != 2)))) goto LAB_0006cb2e;
      sVar1 = *(short *)(param_1 + 0x92);
      sVar2 = *(short *)(param_1 + 0x94);
      cVar5 = *(char *)(param_1 + 0x97);
      local_14 = getEffectTotalFrame(0x5b);
      iVar3 = sVar1 + -0x3c;
      iVar6 = sVar2 + -0x73;
      local_18 = 0x5b;
      uVar4 = 1;
    }
    createEffectObject(iVar3,iVar6,uVar4,(int)cVar5);
  }
LAB_0006cb2e:
  return CONCAT44(local_14,local_18);
}

