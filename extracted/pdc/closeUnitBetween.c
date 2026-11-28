// closeUnitBetween @ 00057b52

int closeUnitBetween(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)*(short *)(param_1 + 0x92) - (int)*(short *)(param_2 + 0x92);
  iVar2 = (int)*(short *)(param_1 + 0x94) - (int)*(short *)(param_2 + 0x94);
  return iVar1 * iVar1 + iVar2 * iVar2;
}

