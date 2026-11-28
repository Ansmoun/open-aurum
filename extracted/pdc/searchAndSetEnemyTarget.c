// searchAndSetEnemyTarget @ 00057b80

bool searchAndSetEnemyTarget(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  int *piVar8;
  bool bVar9;
  int local_28;
  int local_24;
  int *local_20;
  
  iVar4 = DAT_00057cbc + 0x57b8e;
  piVar8 = *(int **)(iVar4 + DAT_00057cc0);
  *piVar8 = -1;
  if (*(short *)(param_1 + 0xa6) == 0) {
    local_28 = (int)*(char *)(*(int *)(iVar4 + DAT_00057cc4) + 1);
    piVar7 = (int *)(*(int *)(iVar4 + DAT_00057cc8) + 0xa0);
  }
  else if (*(short *)(param_1 + 0xa6) == 1) {
    local_28 = (int)**(char **)(iVar4 + DAT_00057cc4);
    piVar7 = *(int **)(iVar4 + DAT_00057cc8);
  }
  else {
    local_28 = 0;
    piVar7 = (int *)0x0;
  }
  uVar6 = DAT_00057ccc;
  if (param_2 == 1) {
    local_20 = piVar7;
    for (local_24 = 0; local_24 < local_28; local_24 = local_24 + 1) {
      iVar4 = *local_20;
      local_20 = local_20 + 1;
      if ((*(char *)(iVar4 + 0x96) != '\x04') &&
         (uVar2 = closeUnitBetween(param_1), (int)uVar2 < (int)uVar6)) {
        *piVar8 = local_24;
        uVar6 = uVar2;
      }
    }
  }
  else if (param_2 == 2) {
    iVar4 = -1;
    piVar3 = piVar7;
    for (iVar5 = 0; iVar5 < local_28; iVar5 = iVar5 + 1) {
      iVar1 = *piVar3;
      piVar3 = piVar3 + 1;
      if ((*(char *)(iVar1 + 0x96) != '\x04') &&
         (uVar2 = (uint)*(short *)(iVar1 + 0x90), (int)uVar2 < (int)uVar6)) {
        uVar6 = uVar2;
        iVar4 = iVar5;
      }
    }
    *piVar8 = iVar4;
  }
  else {
    if (((param_2 == 0) && (0 < local_28)) && (*(char *)(*piVar7 + 0x96) != '\x04')) {
      *piVar8 = 0;
    }
    uVar6 = DAT_00057ccc;
  }
  iVar4 = *piVar8;
  if ((((((int)param_3 >> 0x1f) - ((int)uVar6 >> 0x1f)) + (uint)(uVar6 <= param_3) & 0xff) == 0) ||
     (iVar4 < 0)) {
    bVar9 = false;
  }
  else {
    bVar9 = true;
    *(undefined2 *)(param_1 + 0xa0) = 1;
    *(short *)(param_1 + 0xa2) = (short)*(char *)piVar7[iVar4];
    *(undefined2 *)(param_1 + 0xb4) = 0;
    if (*(short *)(param_1 + 0xa6) == 1) {
      iVar4 = getEnemyType(param_1);
      bVar9 = iVar4 != 4;
    }
  }
  return bVar9;
}

