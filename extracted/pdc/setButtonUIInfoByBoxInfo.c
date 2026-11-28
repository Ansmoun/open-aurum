// setButtonUIInfoByBoxInfo @ 00038d2c

void setButtonUIInfoByBoxInfo(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = *(int **)(DAT_00038d60 + 0x38d38);
  piVar2[1] = param_3;
  piVar2[8] = param_3 + param_5;
  piVar2[7] = param_5;
  piVar2[6] = param_4;
  iVar1 = *(int *)(param_1 + 0x14);
  piVar2[2] = param_3 >> 1;
  iVar3 = *(int *)(param_1 + 0x10);
  *piVar2 = param_2;
  piVar2[4] = iVar1 - (param_4 * (param_3 + param_5) - param_5 >> 1);
  piVar2[5] = iVar3;
  piVar2[3] = iVar3 - (param_2 >> 1);
  return;
}

