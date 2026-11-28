// setSummonBuff @ 000686b8

void setSummonBuff(undefined4 param_1)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  char cVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  
  iVar8 = DAT_0006886c + 0x686c6;
  piVar10 = *(int **)(iVar8 + DAT_00068870);
  iVar9 = *piVar10;
  bVar1 = *(byte *)(iVar9 + 0x97);
  iVar6 = *(int *)(iVar8 + DAT_00068878);
  sVar2 = *(short *)(iVar6 + DAT_00068874);
  uVar3 = *(ushort *)(iVar6 + 0x3f8);
  local_28 = (int)*(short *)(iVar6 + DAT_0006887c);
  local_24 = (int)*(short *)(iVar6 + 0x3fc);
  sVar4 = *(short *)(iVar6 + DAT_00068880);
  local_20 = 0;
  local_1c[0] = 0;
  iVar6 = getBladeSkill(4);
  if (0 < iVar6) {
    iVar6 = (int)sVar2;
    local_20 = (int)*(short *)(iVar9 + 0x92);
    if (iVar6 == 0) {
      local_1c[0] = (int)*(short *)(iVar9 + 0x94);
    }
    else {
      local_20 = local_20 +
                 iVar6 * *(char *)(((int)((uint)bVar1 << 0x18) >> 0x17) +
                                  *(int *)(iVar8 + DAT_00068884));
      local_1c[0] = (int)*(short *)(iVar9 + 0x94) +
                    *(char *)(*(int *)(iVar8 + DAT_00068884) + ((int)((uint)bVar1 << 0x18) >> 0x17)
                             + 1) * iVar6;
    }
    if ((uVar3 & 0xff) == 0) {
      setHitNewPos(&local_20,local_1c,&local_28,&local_24,(int)(char)bVar1);
    }
    if (sVar4 == 0) {
      iVar6 = searchCloseTargetInsideRange
                        (iVar9,local_20,local_1c[0],local_28,local_24,(int)(char)uVar3);
      if (iVar6 != 0) {
        setSummonAffectedBuff(iVar9,iVar6,param_1);
      }
    }
    else if (sVar4 == 1) {
      if (*(short *)(iVar9 + 0xa6) == 1) {
        cVar5 = **(char **)(iVar8 + DAT_00068888);
      }
      else {
        cVar5 = (*(char **)(iVar8 + DAT_00068888))[1];
        piVar10 = piVar10 + 0x28;
      }
      iVar6 = (int)(char)uVar3;
      if ((uVar3 & 0xff) == 0) {
        for (; iVar6 < cVar5; iVar6 = iVar6 + 1) {
          pbVar7 = (byte *)*piVar10;
          if (((*pbVar7 < 0x80) && (pbVar7[0x96] != 4)) &&
             (iVar8 = closeUnitBetweenPoint
                                (local_20,local_1c[0],local_28,local_24,
                                 (int)*(short *)(pbVar7 + 0x92),(int)*(short *)(pbVar7 + 0x94)),
             iVar8 != 0)) {
            setSummonAffectedBuff(iVar9,*piVar10,param_1);
          }
          piVar10 = piVar10 + 1;
        }
      }
      else {
        iVar8 = 0;
        if (iVar6 == 1) {
          for (; iVar8 < cVar5; iVar8 = iVar8 + 1) {
            pbVar7 = (byte *)*piVar10;
            if (((*pbVar7 < 0x80) && (pbVar7[0x96] != 4)) &&
               (iVar6 = withinRange(local_20,local_1c[0],(int)*(short *)(pbVar7 + 0x92),
                                    (int)*(short *)(pbVar7 + 0x94)), iVar6 <= local_28 * local_28))
            {
              setSummonAffectedBuff(iVar9,*piVar10,param_1);
            }
            piVar10 = piVar10 + 1;
          }
        }
      }
    }
  }
  return;
}

