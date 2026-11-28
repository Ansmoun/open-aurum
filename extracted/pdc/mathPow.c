// mathPow @ 0007bc24

int mathPow(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 1;
  if (0 < param_2) {
    iVar1 = param_1;
    for (iVar2 = 0; iVar2 < param_2 + -1; iVar2 = iVar2 + 1) {
      iVar1 = param_1 * iVar1;
    }
  }
  return iVar1;
}

