// closeUnitBetweenPoint @ 00057cfc

uint closeUnitBetweenPoint(int param_1,int param_2,int param_3,int param_4,int param_5,uint param_6)

{
  uint uVar1;
  
  uVar1 = 0;
  if (((param_1 <= param_5) && (param_5 <= param_1 + param_3)) && (param_2 <= (int)param_6)) {
    uVar1 = ((param_2 + param_4 >> 0x1f) - ((int)param_6 >> 0x1f)) +
            (uint)(param_6 <= (uint)(param_2 + param_4)) & 0xff;
  }
  return uVar1;
}

