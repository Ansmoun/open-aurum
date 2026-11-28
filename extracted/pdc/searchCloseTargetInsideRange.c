// searchCloseTargetInsideRange @ 0005bbe8

int searchCloseTargetInsideRange
              (char *param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined4 param_5,
              char param_6)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int local_2c;
  int local_28;
  
  iVar4 = *(int *)(DAT_0005bd24 + 0x5bc0c);
  piVar6 = *(int **)(DAT_0005bd28 + 0x5bc24);
  if (*(short *)(iVar4 + *param_1 * 0x1e0 + 0xa6) == 1) {
    cVar1 = **(char **)(DAT_0005bd2c + 0x5bc28);
  }
  else {
    cVar1 = (*(char **)(DAT_0005bd2c + 0x5bc28))[1];
    piVar6 = piVar6 + 0x28;
  }
  local_28 = (int)cVar1;
  if (param_6 == '\0') {
    iVar7 = -1;
    local_2c = DAT_0005bd30;
    for (iVar3 = 0; iVar3 < local_28; iVar3 = iVar3 + 1) {
      pbVar5 = (byte *)*piVar6;
      if ((((*pbVar5 < 0x80) && (pbVar5[0x96] != 4)) &&
          (iVar8 = closeUnitBetweenPoint
                             (param_2,param_3,param_4,param_5,(int)*(short *)(pbVar5 + 0x92),
                              (int)*(short *)(pbVar5 + 0x94)), iVar8 != 0)) &&
         (iVar8 = withinRange(param_2,param_3,(int)*(short *)(*piVar6 + 0x92),
                              (int)*(short *)(*piVar6 + 0x94)), iVar8 < local_2c)) {
        iVar7 = (int)*(char *)*piVar6;
        local_2c = iVar8;
      }
      piVar6 = piVar6 + 1;
    }
  }
  else {
    if (param_6 != '\x01') {
      return 0;
    }
    iVar7 = -1;
    iVar3 = DAT_0005bd30;
    for (iVar8 = 0; iVar8 < local_28; iVar8 = iVar8 + 1) {
      pbVar5 = (byte *)*piVar6;
      if (((*pbVar5 < 0x80) && (pbVar5[0x96] != 4)) &&
         ((iVar2 = withinRange(param_2,param_3,(int)*(short *)(pbVar5 + 0x92),
                               (int)*(short *)(pbVar5 + 0x94)), iVar2 <= param_4 * param_4 &&
          (iVar2 < iVar3)))) {
        iVar7 = (int)*(char *)*piVar6;
        iVar3 = iVar2;
      }
      piVar6 = piVar6 + 1;
    }
  }
  iVar3 = 0;
  if (-1 < iVar7) {
    iVar3 = iVar4 + iVar7 * 0x1e0;
  }
  return iVar3;
}

