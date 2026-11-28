// GRP_ResetDrawPos @ 000792d0

undefined8
GRP_ResetDrawPos(int param_1,int param_2,int *param_3,int *param_4,int *param_5,int *param_6)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  
  piVar5 = *(int **)(DAT_00079360 + 0x792dc);
  if (param_1 < 0) {
    *param_5 = -param_1;
    *param_3 = *param_3 + param_1;
  }
  else {
    iVar4 = param_1 + *param_3;
    iVar1 = *piVar5;
    if (iVar1 < iVar4) {
      *param_3 = *param_3 + (iVar1 - iVar4);
    }
    else {
      *param_5 = 0;
    }
  }
  piVar2 = *(int **)(DAT_00079364 + 0x79312);
  if (param_2 < 0) {
    *param_6 = -param_2;
    *param_4 = *param_4 + param_2;
  }
  else {
    iVar4 = *piVar2;
    param_2 = param_2 + *param_4;
    if (iVar4 < param_2) {
      *param_4 = *param_4 + (iVar4 - param_2);
    }
    else {
      *param_6 = 0;
    }
  }
  iVar4 = *piVar5;
  if (iVar4 < *param_3) {
    *param_3 = iVar4;
  }
  iVar4 = *piVar2;
  if (iVar4 < *param_4) {
    *param_4 = iVar4;
  }
  uVar3 = 0;
  if (0 < *param_3) {
    uVar3 = (uint)((*param_4 >> 0x1f) - *param_4) >> 0x1f;
  }
  return CONCAT44(param_1,uVar3);
}

