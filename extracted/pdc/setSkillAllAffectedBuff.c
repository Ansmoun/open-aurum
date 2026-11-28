// setSkillAllAffectedBuff @ 00067958

void setSkillAllAffectedBuff(int param_1,int param_2)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  undefined4 *puVar9;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  
  bVar1 = *(byte *)(param_1 + 0x97);
  iVar8 = DAT_00067b04 + 0x67970;
  iVar5 = *(int *)(iVar8 + DAT_00067b08) + param_2 * 0x12;
  local_28 = (int)*(short *)(iVar5 + 10);
  iVar6 = (int)*(short *)(iVar5 + 6);
  cVar2 = *(char *)(iVar5 + 8);
  local_24 = (int)*(short *)(iVar5 + 0xc);
  sVar4 = *(short *)(iVar5 + 0xe);
  if (iVar6 == 0) {
    local_20 = (int)*(short *)(param_1 + 0x92);
    local_1c[0] = (int)*(short *)(param_1 + 0x94);
  }
  else {
    local_20 = (int)*(short *)(param_1 + 0x92) +
               iVar6 * *(char *)(((int)((uint)bVar1 << 0x18) >> 0x17) +
                                *(int *)(iVar8 + DAT_00067b0c));
    local_1c[0] = (int)*(short *)(param_1 + 0x94) +
                  *(char *)(((int)((uint)bVar1 << 0x18) >> 0x17) + *(int *)(iVar8 + DAT_00067b0c) +
                           1) * iVar6;
  }
  if (cVar2 == '\0') {
    setHitNewPos(&local_20,local_1c,&local_28,&local_24,(int)(char)bVar1);
  }
  if (sVar4 == 0) {
    iVar5 = searchCloseTargetInsideRange(param_1,local_20,local_1c[0],local_28,local_24,(int)cVar2);
    if (iVar5 != 0) {
      setSkillAffectedBuff(param_1,iVar5,param_2);
    }
  }
  else if (sVar4 == 1) {
    puVar9 = *(undefined4 **)(iVar8 + DAT_00067b14);
    if (*(short *)(param_1 + 0xa6) == 1) {
      cVar3 = **(char **)(iVar8 + DAT_00067b10);
    }
    else {
      cVar3 = (*(char **)(iVar8 + DAT_00067b10))[1];
      puVar9 = puVar9 + 0x28;
    }
    local_2c = (int)cVar3;
    if (cVar2 == '\0') {
      for (iVar5 = 0; iVar5 < local_2c; iVar5 = iVar5 + 1) {
        pbVar7 = (byte *)*puVar9;
        if (((*pbVar7 < 0x80) && (pbVar7[0x96] != 4)) &&
           (iVar6 = closeUnitBetweenPoint
                              (local_20,local_1c[0],local_28,local_24,(int)*(short *)(pbVar7 + 0x92)
                               ,(int)*(short *)(pbVar7 + 0x94)), iVar6 != 0)) {
          setSkillAffectedBuff(param_1,*puVar9,param_2);
        }
        puVar9 = puVar9 + 1;
      }
    }
    else {
      iVar5 = 0;
      if (cVar2 == '\x01') {
        for (; iVar5 < local_2c; iVar5 = iVar5 + 1) {
          pbVar7 = (byte *)*puVar9;
          if (((*pbVar7 < 0x80) && (pbVar7[0x96] != 4)) &&
             (iVar6 = withinRange(local_20,local_1c[0],(int)*(short *)(pbVar7 + 0x92),
                                  (int)*(short *)(pbVar7 + 0x94)), iVar6 <= local_28 * local_28)) {
            setSkillAffectedBuff(param_1,*puVar9,param_2);
          }
          puVar9 = puVar9 + 1;
        }
      }
    }
  }
  return;
}

