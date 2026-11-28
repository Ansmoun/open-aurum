// setButtonUIBaseInfo @ 00038d00

void setButtonUIBaseInfo(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_00038d28 + 0x38d0c);
  *piVar1 = param_3;
  piVar1[3] = param_1;
  piVar1[1] = param_4;
  piVar1[2] = param_4 >> 1;
  piVar1[7] = param_6;
  piVar1[4] = param_2;
  piVar1[5] = param_1 + (param_3 >> 1);
  piVar1[6] = param_5;
  piVar1[8] = param_4 + param_6;
  return;
}

