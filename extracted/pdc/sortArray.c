// sortArray @ 0007bcd6

undefined8 sortArray(short *param_1,int param_2,int param_3)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  int local_1c;
  
  iVar4 = 0;
  psVar2 = param_1;
  local_1c = param_2;
  if (param_3 == 0) {
    while (iVar4 < param_2) {
      iVar4 = iVar4 + 1;
      psVar5 = psVar2 + 1;
      for (iVar3 = iVar4; iVar3 != param_2; iVar3 = iVar3 + 1) {
        sVar1 = *psVar5;
        if (sVar1 < *psVar2) {
          *psVar5 = *psVar2;
          *psVar2 = sVar1;
        }
        psVar5 = psVar5 + 1;
      }
      psVar2 = psVar2 + 1;
      local_1c = iVar4;
    }
  }
  else {
    local_1c = param_2;
    if (param_3 == 1) {
      iVar4 = 0;
      local_1c = param_2;
      while (iVar4 < param_2) {
        iVar4 = iVar4 + 1;
        psVar5 = psVar2 + 1;
        for (iVar3 = iVar4; iVar3 != param_2; iVar3 = iVar3 + 1) {
          sVar1 = *psVar5;
          if (*psVar2 < sVar1) {
            *psVar5 = *psVar2;
            *psVar2 = sVar1;
          }
          psVar5 = psVar5 + 1;
        }
        psVar2 = psVar2 + 1;
        local_1c = iVar4;
      }
    }
  }
  return CONCAT44(local_1c,param_1);
}

