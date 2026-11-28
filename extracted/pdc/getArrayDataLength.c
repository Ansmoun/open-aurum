// getArrayDataLength @ 00055d30

int getArrayDataLength(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (param_2 <= iVar1) {
      return param_2;
    }
    if (*(char *)(param_1 + iVar1) == -1) break;
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

