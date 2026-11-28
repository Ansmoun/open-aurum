// attackEnemyUsingSkill @ 00067418

void attackEnemyUsingSkill(int param_1)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  
  iVar9 = *(int *)(param_1 + 4);
  iVar8 = DAT_00067564 + 0x6742a;
  bVar1 = *(byte *)(param_1 + 0xc);
  iVar10 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(iVar8 + DAT_00067568);
  iVar7 = *(int *)(iVar8 + DAT_0006756c) + iVar9 * 0x12;
  iVar4 = (int)*(short *)(iVar7 + 6);
  cVar2 = *(char *)(iVar7 + 8);
  local_28 = (int)*(short *)(iVar7 + 10);
  local_24 = (int)*(short *)(iVar7 + 0xc);
  sVar3 = *(short *)(iVar7 + 0xe);
  iVar5 = (int)*(short *)(iVar7 + 0x10);
  local_20 = 0;
  local_1c[0] = 0;
  iVar7 = isHeroUnit(iVar10);
  cVar6 = '\x01';
  if (iVar7 != 0) {
    cVar6 = *(char *)(*(int *)(iVar8 + DAT_00067570) + iVar9) +
            *(char *)(*(int *)(iVar8 + DAT_00067574) + iVar9);
  }
  local_20 = *(int *)(param_1 + 0x20);
  if (iVar4 != 0) {
    local_20 = iVar4 * *(char *)(((int)((uint)bVar1 << 0x18) >> 0x17) +
                                *(int *)(iVar8 + DAT_00067578)) + local_20;
  }
  local_1c[0] = *(int *)(param_1 + 0x24);
  if (iVar4 != 0) {
    local_1c[0] = iVar4 * *(char *)(*(int *)(iVar8 + DAT_00067578) +
                                    ((int)((uint)bVar1 << 0x18) >> 0x17) + 1) + local_1c[0];
  }
  if (cVar2 == '\0') {
    setHitNewPos(&local_20,local_1c,&local_28,&local_24,(int)(char)bVar1);
  }
  if (sVar3 == 0) {
    iVar7 = searchCloseTargetInsideRange(iVar10,local_20,local_1c[0],local_28,local_24,(int)cVar2);
    if (iVar7 != 0) {
      skillHitUnit(iVar10,iVar9,(int)cVar6,iVar7);
      flyMeToTheMoon(iVar10,iVar7,iVar5);
    }
  }
  else if (sVar3 == 1) {
    if (cVar2 == '\0') {
      attackEnemyInRect(iVar10,local_20,local_1c[0],local_28,local_24,iVar5,iVar9);
    }
    else if (cVar2 == '\x01') {
      attackEnemyInCircle(iVar10,local_20,local_1c[0],local_28,iVar5,iVar9);
    }
  }
  return;
}

