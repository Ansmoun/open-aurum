// closeRectBetweenRect @ 0007ba94

bool closeRectBetweenRect
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               int param_8)

{
  bool bVar1;
  
  if ((param_6 + param_8 < param_2) || (param_2 + param_4 < param_6)) {
    bVar1 = false;
  }
  else {
    bVar1 = param_5 <= param_1 + param_3 && param_1 <= param_5 + param_7;
  }
  return bVar1;
}

