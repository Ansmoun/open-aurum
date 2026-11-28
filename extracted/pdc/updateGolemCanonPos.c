// updateGolemCanonPos @ 00067268

undefined8 updateGolemCanonPos(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_20;
  int local_1c;
  
  iVar3 = DAT_00067340 + 0x6727a;
  iVar5 = *(int *)(param_1 + 0x28) - param_2;
  iVar4 = *(int *)(param_1 + 8) * 0x1e0 + *(int *)(iVar3 + DAT_00067344);
  iVar2 = isHeroUnit(iVar4);
  local_20 = 100;
  if (iVar2 == 0) {
    local_20 = **(int **)(iVar3 + DAT_00067348);
  }
  local_1c = param_2;
  if (iVar5 == 0) {
    iVar2 = *(int *)(iVar3 + DAT_0006734c);
    *(int *)(param_1 + 0x20) = (int)*(short *)(iVar4 + 0x92) + *(char *)(iVar2 + 8) * 0x5a;
    iVar2 = (int)*(short *)(iVar4 + 0x94) + *(char *)(iVar2 + 9) * 0x5a;
    local_20 = param_1;
  }
  else {
    if (iVar5 != 6) {
      if (iVar5 == 10) {
        *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x18);
        *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x1c) - **(int **)(iVar3 + DAT_00067350);
        *(undefined1 *)(param_1 + 0xc) = 0;
        local_20 = param_1;
      }
      else {
        local_20 = param_1;
        if (iVar5 - 0xbU < 6) {
          iVar2 = __divsi3(**(undefined4 **)(iVar3 + DAT_00067350),6);
          *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + iVar2;
        }
      }
      goto LAB_0006733c;
    }
    local_1c = 1;
    iVar2 = searchCloseTargetInsideRange
                      (iVar4,(int)*(short *)(iVar4 + 0x92),(int)*(short *)(iVar4 + 0x94));
    if (iVar2 == 0) {
      iVar3 = (int)*(short *)(iVar4 + 0x92);
      *(int *)(param_1 + 0x18) = iVar3;
      sVar1 = *(short *)(iVar4 + 0x94);
    }
    else {
      iVar3 = (int)*(short *)(iVar2 + 0x92);
      *(int *)(param_1 + 0x18) = iVar3;
      sVar1 = *(short *)(iVar2 + 0x94);
    }
    iVar2 = (int)sVar1;
    *(int *)(param_1 + 0x1c) = iVar2;
    *(int *)(param_1 + 0x20) = iVar3;
  }
  *(int *)(param_1 + 0x24) = iVar2;
LAB_0006733c:
  return CONCAT44(local_1c,local_20);
}

