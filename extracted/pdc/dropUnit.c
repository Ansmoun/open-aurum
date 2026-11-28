// dropUnit @ 000338cc

undefined4 dropUnit(undefined4 param_1,uint param_2,uint param_3,int param_4,char param_5)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  short sVar11;
  int local_4c;
  int local_40;
  uint local_38;
  uint local_34;
  uint local_24;
  
  iVar5 = param_4 * 0x1e0 + *(int *)(DAT_00033b18 + 0x338e2);
  if (param_5 != '\0') {
    setUnitStatus(iVar5,0);
  }
  iVar1 = checkPositionMoveO(param_1,param_2,param_3,param_4,0);
  if (iVar1 == 0) {
    local_38 = param_3 & 0xffff;
    local_24 = 1;
    local_34 = param_2 & 0xffff;
    do {
      uVar7 = local_34 - 1;
      uVar6 = local_38 - 1;
      local_34 = uVar7 & 0xffff;
      local_38 = uVar6 & 0xffff;
      uVar8 = (int)(((local_24 & 0xffff) + (param_2 & 0xffff)) * 0x10000) >> 0x10;
      local_40 = 0;
      uVar10 = local_34;
      while( true ) {
        sVar4 = (short)uVar7;
        sVar11 = (short)uVar6;
        if ((int)uVar8 < (int)(short)uVar10) break;
        uVar3 = local_40 + sVar4;
        uVar9 = (uint)sVar11;
        iVar1 = checkPositionMoveO(param_1,uVar3,uVar9,param_4,0);
        local_40 = local_40 + 1;
        if (iVar1 != 0) {
          setUnitObjPosition(iVar5,(int)(short)uVar10,uVar9);
          goto LAB_000339ae;
        }
        uVar10 = uVar10 + 1 & 0xffff;
      }
      local_40 = 0;
      uVar6 = (uint)(short)((short)local_24 + (short)param_3);
      for (uVar10 = local_38; (int)(short)uVar10 <= (int)uVar6; uVar10 = uVar10 + 1 & 0xffff) {
        uVar3 = (uint)sVar4;
        uVar9 = local_40 + sVar11;
        iVar1 = checkPositionMoveO(param_1,uVar3,uVar9,param_4,0);
        local_40 = local_40 + 1;
        if (iVar1 != 0) {
          setUnitObjPosition(iVar5,uVar3,(int)(short)uVar10);
          goto LAB_000339ae;
        }
      }
      local_4c = 0;
      for (uVar10 = local_34; (int)(short)uVar10 <= (int)uVar8; uVar10 = uVar10 + 1 & 0xffff) {
        uVar3 = local_4c + sVar4;
        iVar1 = checkPositionMoveO(param_1,uVar3,uVar6,param_4,0);
        local_4c = local_4c + 1;
        if (iVar1 != 0) {
          setUnitObjPosition(iVar5,(int)(short)uVar10,uVar6);
          uVar9 = uVar6;
          goto LAB_000339ae;
        }
      }
      local_4c = 0;
      for (uVar10 = local_38; (int)(short)uVar10 <= (int)uVar6; uVar10 = uVar10 + 1 & 0xffff) {
        uVar9 = local_4c + sVar11;
        iVar1 = checkPositionMoveO(param_1,uVar8,uVar9,param_4,0);
        local_4c = local_4c + 1;
        if (iVar1 != 0) {
          setUnitObjPosition(iVar5,uVar8,(int)(short)uVar10);
          uVar3 = uVar8;
          goto LAB_000339ae;
        }
      }
      local_24 = local_24 + 1;
    } while (local_24 != 5);
    uVar2 = 0;
  }
  else {
    setUnitObjPosition(iVar5,param_2,param_3);
    uVar3 = param_2;
    uVar9 = param_3;
LAB_000339ae:
    setUnitMapObjPosition(param_1,uVar3,uVar9,param_4,0);
    uVar2 = 1;
  }
  return uVar2;
}

