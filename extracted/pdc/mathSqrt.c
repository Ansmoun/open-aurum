// mathSqrt @ 0007bbf2

int mathSqrt(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 * 0x4000 < 1) {
    iVar1 = -1;
  }
  else {
    iVar2 = 0x8000;
    iVar3 = 0;
    while( true ) {
      iVar1 = __divsi3(param_1 * 0x4000,iVar2);
      iVar1 = iVar2 + iVar1;
      iVar2 = iVar1 >> 1;
      if ((iVar3 == iVar2) || (iVar3 == iVar2 + -1)) break;
      iVar3 = iVar2;
    }
    iVar1 = iVar1 >> 8;
  }
  return iVar1;
}

