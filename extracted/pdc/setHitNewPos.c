// setHitNewPos @ 000673e8

void setHitNewPos(int *param_1,int *param_2,int *param_3,int *param_4,char param_5)

{
  int iVar1;
  
  if ((param_5 == '\x02') || (param_5 == '\x06')) {
    iVar1 = *param_3;
    *param_3 = *param_4;
    *param_4 = iVar1;
  }
  *param_1 = *param_1 - (*param_3 >> 1);
  *param_2 = *param_2 - (*param_4 >> 1);
  return;
}

