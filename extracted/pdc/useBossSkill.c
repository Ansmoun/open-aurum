// useBossSkill @ 0006cd00

void useBossSkill(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  puVar3 = (undefined4 *)(DAT_0006cd60 + 0x6cd10);
  iVar2 = getBossDataValue(param_1,**(int **)(DAT_0006cd5c + 0x6cd0c) * 3 + 7);
  *(char *)(param_1 + 0x98) = (char)iVar2;
  piVar4 = (int *)*puVar3;
  if (iVar2 == 0x78) {
    spawnBossMonster();
    iVar2 = 10;
  }
  else {
    setUnitDirection(param_1,0);
    makeSkillEffect(param_1);
    iVar2 = (int)*(short *)(iVar2 * 0x12 + *(int *)(DAT_0006cd64 + 0x6cd48));
  }
  *piVar4 = iVar2;
  uVar1 = getBossDataValue(param_1,1);
  *(undefined1 *)(param_1 + 0x83) = uVar1;
  return;
}

