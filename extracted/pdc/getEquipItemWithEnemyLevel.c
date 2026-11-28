// getEquipItemWithEnemyLevel @ 00074a34

int getEquipItemWithEnemyLevel(uint param_1,int param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  uint uVar8;
  char *pcVar9;
  ushort uVar10;
  ushort uVar11;
  short local_3c;
  short local_34;
  char *local_30;
  int local_2c;
  short *local_24;
  short *local_20;
  
  sVar2 = __divsi3(param_1,10);
  uVar8 = param_1 & 0xffff;
  sVar7 = (short)param_1;
  if (sVar2 == 0) {
    uVar8 = uVar8 - 2 & 0xffff;
    sVar2 = sVar7 + 3;
  }
  else if (sVar2 == 1) {
    uVar8 = uVar8 - 2 & 0xffff;
    sVar2 = sVar7 + 4;
  }
  else {
    iVar3 = __divsi3(param_1,0xffffffd8);
    uVar8 = (uVar8 - 1) + iVar3 & 0xffff;
    sVar2 = sVar7 + 1 + (short)((int)(((uint)((int)param_1 >> 0x1f) >> 0x1d) + param_1) >> 3);
  }
  uVar10 = (ushort)uVar8;
  if (((param_1 & 0xffff) - 100 & 0xffff) < 10) {
    sVar2 = sVar7 + 1 + (short)((int)param_1 >> 3);
    uVar8 = param_1;
  }
  else if ((short)uVar10 < 100) goto LAB_00074ab6;
  uVar10 = (short)uVar8 - 100;
LAB_00074ab6:
  if (99 < sVar2) {
    sVar2 = sVar2 + -100;
  }
  uVar10 = uVar10 & (short)~((short)uVar10 >> 0xf) >> 0xf;
  uVar11 = uVar10;
  local_34 = sVar2;
  if (sVar2 < (short)uVar10) {
    local_34 = 100;
    uVar11 = 1;
  }
  if (param_2 == 3) {
    uVar10 = sVar7 - 0x16;
    local_34 = sVar7 + 0xd;
    if ((short)uVar10 < 1) {
      uVar11 = 1;
      uVar10 = 1;
      sVar2 = local_34;
    }
    else if ((local_34 < 0x65) || ((ushort)(uVar10 < 0x65) == (short)uVar10 >> 0x1f)) {
      uVar11 = sVar7 - 0x7a;
      sVar2 = sVar7 + -0x57;
    }
    else {
      uVar11 = 1;
      local_34 = 100;
      sVar2 = sVar7 + -0x57;
    }
  }
  local_2c = 0;
  if (1 < (param_2 - 1U & 0xff)) {
    local_2c = param_2;
  }
  uVar8 = getRandom(100);
  cVar5 = (uVar8 < 0x28) - (char)((int)uVar8 >> 0x1f);
  sVar6 = 0;
  sVar7 = 0;
  pcVar9 = *(char **)(DAT_00074ce4 + 0x74b84);
  local_24 = (short *)(*(int *)(DAT_00074ce0 + 0x74b82) + 6);
  local_30 = pcVar9;
  local_20 = local_24;
  do {
    iVar3 = checkEquipItem((int)*local_30);
    if (((((iVar3 != 0) && (local_30[1] == (char)local_2c)) && (local_30[2] != -1)) &&
        (iVar3 = getWeaponItemType((int)sVar7), cVar5 == iVar3)) &&
       (((sVar1 = *local_20, (short)uVar10 <= sVar1 && (sVar1 <= local_34)) ||
        (((short)uVar11 <= sVar1 && (sVar1 <= sVar2)))))) {
      sVar6 = sVar6 + 1;
    }
    sVar7 = sVar7 + 1;
    local_30 = local_30 + 9;
    local_20 = local_20 + 0xd;
  } while (sVar7 != 0x364);
  if (sVar6 == 0) {
    local_3c = (short)DAT_00074ce8;
  }
  else {
    iVar3 = getRandom((int)sVar6);
    sVar7 = 0;
    local_3c = 0;
    do {
      iVar4 = checkEquipItem((int)*pcVar9);
      if (((iVar4 != 0) && (pcVar9[1] == local_2c)) &&
         ((pcVar9[2] != -1 && (iVar4 = getWeaponItemType((int)local_3c), cVar5 == iVar4)))) {
        sVar6 = *local_24;
        if ((((short)uVar10 <= sVar6) && (sVar6 <= local_34)) ||
           (((short)uVar11 <= sVar6 && (sVar6 <= sVar2)))) {
          sVar7 = sVar7 + 1;
        }
        if (iVar3 + 1 == (int)sVar7) goto LAB_00074cd4;
      }
      local_3c = local_3c + 1;
      local_24 = local_24 + 0xd;
      pcVar9 = pcVar9 + 9;
    } while (local_3c != 0x364);
    local_3c = (short)DAT_00074ce8;
  }
LAB_00074cd4:
  return (int)local_3c;
}

