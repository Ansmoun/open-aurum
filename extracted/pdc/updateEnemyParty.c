// updateEnemyParty @ 00064710

void updateEnemyParty(char *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  if ((**(char **)(DAT_000647fc + 0x6471a) != '\0') &&
     (**(char **)(DAT_00064800 + 0x64728) != *param_1)) {
    return;
  }
  updateUnitActionCount(param_1);
  bVar1 = param_1[0x12];
  if (bVar1 == 6) {
    updateBossUnit(param_1);
  }
  else if (((char)bVar1 < '\x06') || (1 < bVar1 - 9)) {
    updateSkillBuff(param_1);
    updateEnemyUnitCommon(param_1);
  }
  else if (param_1[0x96] == '\x04') {
    if (*(short *)(param_1 + 0xac) == 1) {
      setDamagePrint(9,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),8);
    }
    if (5 < *(short *)(param_1 + 0xac)) {
      if (param_1[0x12] == '\n') {
        iVar4 = *(int *)(param_1 + 0x14);
        puVar3 = *(undefined4 **)(DAT_00064804 + 0x647c6);
        iVar2 = closeUnitBetween(param_1,*puVar3);
        if (iVar2 <= iVar4) {
          normalHitUnit(param_1,*puVar3);
        }
      }
      deleteUnit(1,(int)*param_1);
    }
  }
  else if ((param_1[0x96] == '\x05') && (*(short *)(param_1 + 0xac) < 4)) {
    if ((*(short *)(param_1 + 0xac) == 3) && (param_1[0xc9] == '\x04')) {
      param_1[0xc9] = '\0';
    }
  }
  else {
    setUnitStatus(param_1,0);
  }
  return;
}

