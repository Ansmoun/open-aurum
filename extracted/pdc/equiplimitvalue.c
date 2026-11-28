// equiplimitvalue @ 00076afc

int equiplimitvalue(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  sVar1 = 0;
  if (-1 < param_2) {
    if (param_2 < 100) {
      sVar1 = *(short *)(*(int *)(DAT_00076b50 + 0x76b12) + param_1 * 0x1a + 2);
    }
    else {
      iVar3 = (int)*(char *)(param_1 * 9 + *(int *)(DAT_00076b54 + 0x76b22));
      iVar2 = (param_2 + -1) * 4;
      if (iVar3 == 9) {
        iVar2 = __divsi3(iVar2,3,param_1 * 8,9,param_4);
        sVar1 = __divsi3(iVar2 + 10,3);
        sVar1 = sVar1 + 1;
      }
      else {
        sVar1 = __divsi3(iVar2,3,param_1 * 8,iVar3,param_4);
        sVar1 = sVar1 + 10;
      }
    }
  }
  return (int)sVar1;
}

