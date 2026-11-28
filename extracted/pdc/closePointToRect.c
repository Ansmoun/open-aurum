// closePointToRect @ 00032fac

uint closePointToRect(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  uint uVar1;
  
  uVar1 = 0;
  if (((param_3 <= param_1) && (param_1 <= param_3 + param_5)) && (param_4 <= (int)param_2)) {
    uVar1 = ((param_4 + param_6 >> 0x1f) - ((int)param_2 >> 0x1f)) +
            (uint)(param_2 <= (uint)(param_4 + param_6)) & 0xff;
  }
  return uVar1;
}

