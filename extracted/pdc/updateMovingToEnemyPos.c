// updateMovingToEnemyPos @ 00066f28

undefined8 updateMovingToEnemyPos(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_18;
  int local_14;
  
  iVar4 = *(int *)(param_1 + 0x28);
  iVar3 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(DAT_00066f80 + 0x66f3e);
  iVar1 = isHeroUnit(iVar3);
  iVar2 = 100;
  if (iVar1 == 0) {
    iVar2 = **(int **)(DAT_00066f84 + 0x66f52);
  }
  local_18 = param_1;
  local_14 = param_2;
  if (iVar4 - param_2 < 1) {
    local_14 = 1;
    iVar1 = searchCloseTargetInsideRange
                      (iVar3,*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24));
    local_18 = iVar2;
    if (iVar1 != 0) {
      *(int *)(param_1 + 0x20) = (int)*(short *)(iVar1 + 0x92);
      *(int *)(param_1 + 0x24) = (int)*(short *)(iVar1 + 0x94);
    }
  }
  return CONCAT44(local_14,local_18);
}

