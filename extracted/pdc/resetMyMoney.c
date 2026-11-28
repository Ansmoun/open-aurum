// resetMyMoney @ 00070e54

void resetMyMoney(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = DAT_00070e7c;
  piVar2 = *(int **)(resetMyMoney + DAT_00070e78 + 6);
  if (param_2 == 0) {
    param_1 = param_1 + *piVar2;
    *piVar2 = param_1;
    if (param_1 <= iVar1) {
      return;
    }
  }
  else {
    param_1 = *piVar2 - param_1;
    *piVar2 = param_1;
    if (-1 < param_1) {
      return;
    }
    iVar1 = 0;
  }
  *piVar2 = iVar1;
  return;
}

