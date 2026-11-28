// setBoxUIInfo @ 00038cd0

void setBoxUIInfo(int param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  
  piVar1 = *(int **)(DAT_00038cf0 + 0x38cd8);
  *piVar1 = param_3;
  piVar1[1] = param_4;
  piVar1[2] = param_1;
  piVar1[3] = param_2;
  piVar1[4] = param_1 + (param_3 >> 1);
  piVar1[5] = param_2 + (param_4 >> 1);
  return;
}

