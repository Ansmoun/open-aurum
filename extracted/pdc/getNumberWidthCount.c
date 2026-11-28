// getNumberWidthCount @ 0007bc90

int getNumberWidthCount(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 extraout_r2;
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = param_1 - 1 | param_1;
  iVar2 = 0;
  while( true ) {
    iVar1 = iVar2 - ((int)uVar3 >> 0x1f);
    iVar2 = iVar2 + 1;
    if ((int)param_1 < 1) break;
    param_1 = __divsi3(param_1,10,param_3,iVar1,param_4);
    param_3 = extraout_r2;
  }
  return iVar1;
}

