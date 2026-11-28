// updateChaseEnemyPos @ 000670b0

void updateChaseEnemyPos(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(DAT_00067164 + 0x670c6);
  iVar1 = isHeroUnit(iVar5);
  uVar4 = 100;
  if (iVar1 == 0) {
    uVar4 = **(undefined4 **)(DAT_00067168 + 0x670da);
  }
  iVar1 = searchCloseTargetInsideRange
                    (iVar5,*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),uVar4,
                     uVar4,1);
  if (iVar1 != 0) {
    uVar2 = getTargetDirection(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),
                               (int)*(short *)(iVar1 + 0x92),(int)*(short *)(iVar1 + 0x94));
    iVar5 = *(int *)(param_1 + 0x24);
    iVar1 = *(int *)(param_1 + 0x20);
    iVar6 = *(int *)(DAT_0006716c + 0x67114);
    if ((uVar2 & 1) == 0) {
      *(int *)(param_1 + 0x20) = iVar1 + param_3 * *(char *)(iVar6 + uVar2 * 2);
      *(int *)(param_1 + 0x24) = iVar5 + *(char *)(iVar6 + uVar2 * 2 + 1) * param_3;
    }
    else {
      iVar3 = __divsi3(param_3 * 0x46,100);
      *(int *)(param_1 + 0x20) = iVar1 + iVar3 * *(char *)(iVar6 + uVar2 * 2);
      *(int *)(param_1 + 0x24) = iVar5 + *(char *)(iVar6 + uVar2 * 2 + 1) * iVar3;
    }
  }
  deleteMovingEffectObject(param_1);
  return;
}

