// closeUnitBetweenUP @ 00057cd0

uint closeUnitBetweenUP(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  
  param_2 = *(short *)(param_1 + 0x92) - param_2;
  param_3 = *(short *)(param_1 + 0x94) - param_3;
  uVar1 = param_2 * param_2 + param_3 * param_3;
  return (((int)param_4 >> 0x1f) - ((int)uVar1 >> 0x1f)) + (uint)(uVar1 <= param_4) & 0xff;
}

