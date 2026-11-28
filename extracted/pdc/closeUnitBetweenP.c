// closeUnitBetweenP @ 00057ae8

uint closeUnitBetweenP(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = (int)*(short *)(param_1 + 0x92) - (int)*(short *)(param_2 + 0x92);
  iVar1 = (int)*(short *)(param_1 + 0x94) - (int)*(short *)(param_2 + 0x94);
  uVar3 = iVar2 * iVar2 + iVar1 * iVar1;
  return (((int)param_3 >> 0x1f) - ((int)uVar3 >> 0x1f)) + (uint)(uVar3 <= param_3) & 0xff;
}

